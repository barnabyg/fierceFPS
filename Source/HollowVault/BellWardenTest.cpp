#if WITH_DEV_AUTOMATION_TESTS
#include "VaultWalk.h"
#include "VaultTake.h"
#include "VaultFrameTimes.h"
#include "VaultHUD.h"
#include "VaultTestInput.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "UnrealClient.h"

namespace
{
class FReadToll final : public IAutomationLatentCommand
{
public:
	explicit FReadToll(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* PC = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = PC ? Cast<AVaultHUD>(PC->GetHUD()) : nullptr;
		if (!HUD || !PC->GetPawn())
		{
			Test.AddError(TEXT("Belfry player or HUD missing"));
			return true;
		}
		const double Now = World->GetTimeSeconds();
		FVector Eye;
		FRotator Aim;
		PC->GetPlayerViewPoint(Eye, Aim);
		Take.Sample(PC);
		Frames.Sample(Stage);
		if (Start < 0)
		{
			if (FParse::Param(FCommandLine::Get(), TEXT("ProfileVault")) &&
			    !Test.TestEqual(TEXT("Profile viewport is native 2560 by 1440"),
			                    GEngine->GameViewport->Viewport->GetSizeXY(), FIntPoint(2560, 1440)))
				return true;
			Take.Begin(TEXT("Warden"), 16);
			Start = Now;
			Health = HUD->Resources().Health;
			for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
				if (Actor->ActorHasTag(TEXT("BellWarden")) && !Actor->IsHidden())
				{
					Warden = *Actor;
					for (auto* Part :
					     Actor->GetComponentsByTag(UPrimitiveComponent::StaticClass(), TEXT("FloorPulse")))
						Wave = Cast<UPrimitiveComponent>(Part);
				}
			if (!Test.TestTrue(TEXT("A standing Warden guards the bell floor"),
			                   Warden.IsValid() && Wave.IsValid()))
				return true;
		}
		if (Now - Start > 38 || !HUD->Resources().Health)
		{
			SendVaultKey(PC, EKeys::W, false);
			Test.AddError(FString::Printf(TEXT("Warden at stage %d, eye %s, health %d, prompt %s, combat %s"),
			                              Stage, *Eye.ToString(), HUD->Resources().Health,
			                              *HUD->InteractionPrompt(), *HUD->CombatPrompt()));
			return true;
		}
		const FVector Body = Warden->GetActorLocation();
		auto WalkTo = [&](double X, double Y) {
			const FVector Offset(X - Eye.X, Y - Eye.Y, 0);
			const bool Close = Offset.Size() < 16;
			if (!Close)
				PC->SetControlRotation(Offset.Rotation());
			SendVaultKey(PC, EKeys::W, !Close);
			return Close;
		};
		switch (Stage)
		{
		case 0:
			if (!WalkTo(4920, -1966))
				return false;
			PC->SetControlRotation((Body - Eye).Rotation());
			break;
		case 1:
			if (!Wave->IsVisible() || Wave->Bounds.BoxExtent.X > 100)
				return false;
			break;
		case 2:
			if (!bPulseCaptured && Wave->IsVisible() && Wave->Bounds.BoxExtent.X > 520 &&
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureBelfry")))
			{
				PC->SetControlRotation((Body + FVector(0, 280, -100) - Eye).Rotation());
				FScreenshotRequest::RequestScreenshot(TEXT("BelfryPulse.png"), false, false);
				bPulseCaptured = true;
			}
			if (!Wave->IsVisible() || Wave->Bounds.BoxExtent.X < FVector::Dist2D(Eye, Body) + 20)
				return false;
			// The wave has swept through our position, with a stone pier between us and the striker.
			if (!Test.TestEqual(TEXT("Sheltering behind the pier preserves health"), HUD->Resources().Health,
			                    Health))
				return true;
			break;
		case 3:
			if (!WalkTo(4930, -1750))
				return false;
			break;
		case 4:
			// Wait in the open for a second peal so the pier no longer hides the lift and recovery.
			if (Take.Recording() && Eye.X > 5530 && Now - Start < 15)
			{
				SendVaultKey(PC, EKeys::W, false);
				PC->SetControlRotation((Body - Eye).Rotation());
				return false;
			}
			if (!bPortrait && Eye.X > 5530 && FParse::Param(FCommandLine::Get(), TEXT("CaptureBelfry")))
			{
				PC->SetControlRotation((Body + FVector(0, 0, 20) - Eye).Rotation());
				FScreenshotRequest::RequestScreenshot(TEXT("BelfryWarden.png"), false, false);
				bPortrait = true;
				return false;
			}
			if (!WalkTo(5920, -1750))
				return false;
			PC->SetControlRotation((FVector(6070, -1750, 145) - Eye).Rotation());
			break;
		case 5:
			if (HUD->InteractionPrompt() != TEXT("The Bell Warden guards the burial bell"))
				return false;
			SendVaultKey(PC, EKeys::E, true);
			SendVaultKey(PC, EKeys::E, false);
			break;
		case 6:
			if (!Test.TestEqual(TEXT("The guarded pull refuses the rite"), HUD->InteractionPrompt(),
			                    FString(TEXT("The Bell Warden guards the burial bell"))))
				return true;
			break;
		case 7:
			PC->SetControlRotation((Body - Eye).Rotation());
			if (HUD->CombatPrompt() == TEXT("Bell Warden   Hit   0 health"))
			{
				Frames.Report(Test, TEXT("WardenFrame"));
				PC->SetControlRotation(FRotator::ZeroRotator);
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
	FVaultFrameTimes Frames;
	TWeakObjectPtr<AActor> Warden;
	TWeakObjectPtr<UPrimitiveComponent> Wave;
	int32 Health = 0, Stage = 0;
	double Start = -1, Swing = 0;
	bool bPortrait = false, bPulseCaptured = false;
};
} // namespace

void VaultWalk::QueueBellWarden(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FReadToll(Test));
}
#endif
