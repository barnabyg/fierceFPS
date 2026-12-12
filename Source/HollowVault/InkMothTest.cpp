#if WITH_DEV_AUTOMATION_TESTS
#include "VaultWalk.h"
#include "VaultTake.h"
#include "VaultHUD.h"
#include "VaultFrameTimes.h"
#include "VaultTestInput.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Misc/AutomationTest.h"
#include "UnrealClient.h"

namespace
{
class FReadDive final : public IAutomationLatentCommand
{
public:
	FReadDive(FAutomationTestBase& InTest, bool InWatchRise) : Test(InTest), WatchRise(InWatchRise)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* PC = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = PC ? Cast<AVaultHUD>(PC->GetHUD()) : nullptr;
		if (!HUD || !PC->GetPawn())
		{
			Test.AddError(TEXT("Registry player or HUD missing"));
			return true;
		}
		Take.Sample(PC);
		Frames.Sample(Stage);
		const double Now = World->GetTimeSeconds();
		FVector Eye;
		FRotator Look;
		PC->GetPlayerViewPoint(Eye, Look);
		if (Start < 0)
		{
			if (FParse::Param(FCommandLine::Get(), TEXT("ProfileVault")) &&
			    !Test.TestEqual(TEXT("Profile viewport is native 2560 by 1440"),
			                    GEngine->GameViewport->Viewport->GetSizeXY(), FIntPoint(2560, 1440)))
				return true;
			Take.Begin(TEXT("Moth"), 6);
			Start = Now;
			Health = HUD->Resources().Health;
			for (TActorIterator<AActor> It(World); It; ++It)
				if (It->ActorHasTag(TEXT("InkMoth")))
				{
					Moth = *It;
					for (auto* Mesh :
					     It->GetComponentsByTag(UPrimitiveComponent::StaticClass(), TEXT("DiveShadow")))
						Shadow = Cast<UPrimitiveComponent>(Mesh);
				}
			if (!Test.TestTrue(TEXT("A moth and its floor shadow inhabit the Registry"),
			                   Moth.IsValid() && Shadow.IsValid()))
				return true;
		}
		if (Now - Start > 20)
		{
			SendVaultKey(PC, EKeys::W, false);
			Test.AddError(FString::Printf(TEXT("Dive at step %d, eye %s, moth %s, combat %s"), Stage,
			                              *Eye.ToString(), *Moth->GetActorLocation().ToString(),
			                              *HUD->CombatPrompt()));
			return true;
		}
		const FVector Enemy = Moth->GetActorLocation();
		auto Capture = [](const TCHAR* File) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRegistry")))
				FScreenshotRequest::RequestScreenshot(File, false, false);
		};
		switch (Stage)
		{
		case 0:
			PC->SetControlRotation((Enemy - Eye).Rotation());
			if (!Shadow->IsVisible())
				return false;
			Mark = Shadow->GetComponentLocation();
			if (!Test.TestTrue(TEXT("The dive shadow marks the player's feet"),
			                   FVector::Dist2D(Eye, Mark) < 45 && Mark.Z < 12))
				return true;
			PC->SetControlRotation(FRotator::ZeroRotator);
			SendVaultKey(PC, EKeys::W, true);
			break;
		case 1:
			if (Eye.X < Mark.X + 90)
				return false;
			SendVaultKey(PC, EKeys::W, false);
			PC->SetControlRotation((Mark - Eye).Rotation());
			if (!Test.TestTrue(TEXT("The floor shadow stays behind after a sidestep"),
			                   Shadow->IsVisible() &&
			                       FVector::Dist2D(Shadow->GetComponentLocation(), Mark) < 3))
				return true;
			Capture(TEXT("InkShadow.png"));
			if (Take.Recording())
				LookUp = Now + .55;
			break;
		case 2:
			if (Now < LookUp)
				return false;
			PC->SetControlRotation((Enemy - Eye).Rotation());
			if (Shadow->IsVisible() || Enemy.Z > 65)
				return false;
			if (!Test.TestTrue(TEXT("The moth lands on its shadow and misses the player"),
			                   FVector::Dist2D(Enemy, Mark) < 10 && HUD->Resources().Health == Health))
				return true;
			Capture(TEXT("InkLanding.png"));
			break;
		case 3:
			PC->SetControlRotation((Enemy - Eye).Rotation());
			if (WatchRise)
			{
				// Follow the first recovery back to the roost. Dodge again before striking.
				if (Enemy.Z > 320)
				{
					WatchRise = false;
					Stage = 0;
				}
				return false;
			}
			if (HUD->CombatPrompt().Contains(TEXT("Ink moth   Hit   0 health")))
			{
				PC->SetControlRotation(FRotator::ZeroRotator);
				Frames.Report(Test, TEXT("InkMothFrame"));
				return true;
			}
			if (Now >= Swing)
			{
				SendVaultKey(PC, EKeys::LeftMouseButton, true);
				SendVaultKey(PC, EKeys::LeftMouseButton, false);
				Swing = Now + .55;
			}
			return false;
		}
		++Stage;
		return false;
	}

private:
	FVaultTake Take;
	FAutomationTestBase& Test;
	bool WatchRise;
	FVaultFrameTimes Frames;
	TWeakObjectPtr<AActor> Moth;
	TWeakObjectPtr<UPrimitiveComponent> Shadow;
	FVector Mark;
	int32 Stage = 0, Health = 0;
	double Start = -1, Swing = 0, LookUp = 0;
};
} // namespace

void VaultWalk::QueueInkMoth(FAutomationTestBase& Test, bool WatchRise)
{
	ADD_LATENT_AUTOMATION_COMMAND(FReadDive(Test, WatchRise));
}
#endif
