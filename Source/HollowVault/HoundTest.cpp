#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "VaultFrameTimes.h"
#include "VaultHound.h"
#include "VaultWalk.h"
#include "VaultTake.h"
#include "VaultTestInput.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

namespace
{
class FHunt final : public IAutomationLatentCommand
{
public:
	FHunt(FAutomationTestBase& InTest, bool bArmed, bool bDagger = false)
	    : Test(InTest), bArrivedArmed(bArmed), bShortBlade(bDagger)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("No playable HUD"));
			return true;
		}
		Take.Sample(Player);
		FrameTimes.Sample(Step);
		const double Now = World->GetTimeSeconds();
		if (Start < 0)
			Start = Now;
		if (Take.Recording() && Step == 5 && Hound.IsValid())
		{
			FVector View;
			FRotator Rotation;
			Player->GetPlayerViewPoint(View, Rotation);
			Player->SetControlRotation((Hound->GetActorLocation() - View).Rotation());
		}
		if (Now < Next)
			return false;
		if (Now - Start > 25)
		{
			Test.AddError(FString::Printf(TEXT("Hound encounter timed out in step %d. Last contact: %s"),
			                              Step, *HUD->CombatPrompt()));
			Test.AddInfo(
			    FString::Printf(TEXT("Pawn %s, hound %s"), *Player->GetPawn()->GetActorLocation().ToString(),
			                    Hound.IsValid() ? *Hound->GetActorLocation().ToString() : TEXT("missing")));
			return true;
		}
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Aim = [&](FVector At) { Player->SetControlRotation((At - Eye).Rotation()); };
		if (!Hound.IsValid())
		{
			for (TActorIterator<AVaultHound> It(World); It; ++It)
			{
				if (!Hound.IsValid() || FVector::DistSquared(Eye, It->GetActorLocation()) <
				                            FVector::DistSquared(Eye, Hound->GetActorLocation()))
					Hound = *It;
			}
			if (!Test.TestTrue(TEXT("A lone hound waits beyond the cistern entrance"), Hound.IsValid()))
				return true;
		}
		auto Capture = [this](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureHound")) ||
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureCistern")))
				FScreenshotRequest::RequestScreenshot(
				    (bShortBlade ? FString(TEXT("Dagger")) : FString()) + Name, false, false);
		};
		const FVector Enemy = Hound->GetActorLocation();
		switch (Step)
		{
		case 0:
			if (bArrivedArmed)
			{
				Player->SetControlRotation(FRotator::ZeroRotator);
				Key(EKeys::W, true);
				Step = 2;
				return false;
			}
			Take.Begin(TEXT("Hound"), 11);
			Aim({3200, 0, 3});
			Next = Now + .15;
			break;
		case 1:
			if (!Test.TestTrue(TEXT("Sunbrand is within reach"),
			                   HUD->InteractionPrompt().Contains(TEXT("Take Sunbrand"))))
				return true;
			Tap(EKeys::E);
			Tap(EKeys::R);
			Player->SetControlRotation(FRotator::ZeroRotator);
			Key(EKeys::W, true);
			break;
		case 2:
			if (Eye.X < 3570)
				return false;
			Key(EKeys::W, false);
			break;
		case 3:
			if (FVector::Dist2D(Eye, Enemy) > 206)
				return false;
			// The hound plants its forefeet before springing on this line.
			ApproachY = Enemy.Y;
			Aim(Enemy);
			Key(EKeys::D, true);
			Next = Now + .41;
			break;
		case 4:
			Key(EKeys::D, false);
			Aim(Enemy);
			Capture(TEXT("HoundScrape.png"));
			Next = Now + .95;
			break;
		case 5:
			if (bShortBlade && FVector::Dist2D(Eye, Enemy) > 48)
			{
				Aim(Enemy);
				Key(EKeys::W, true);
				return false;
			}
			Key(EKeys::W, false);
			Test.AddInfo(FString::Printf(TEXT("After sidestep, eye %s, hound %s, health %d"), *Eye.ToString(),
			                             *Enemy.ToString(), HUD->Resources().Health));
			if (!bArrivedArmed &&
			    !Test.TestTrue(TEXT("Spring stays on the causeway centre line after the sidestep"),
			                   FMath::Abs(Enemy.Y - ApproachY) < 5))
				return true;
			if (!Test.TestTrue(TEXT("Lunge passed the player without a wound"),
			                   (bShortBlade || Enemy.X < Eye.X) && HUD->Resources().Health == 100))
				return true;
			Aim(Enemy);
			if (!bArrivedArmed)
			{
				Step = 20;
				return false;
			}
			Tap(EKeys::LeftMouseButton);
			Next = Now + (bShortBlade ? .15 : .32);
			break;
		case 6:
			Capture(TEXT("HoundRecovery.png"));
			if (!Test.TestTrue(TEXT("The drawn weapon catches the recovering hound"),
			                   HUD->CombatPrompt().Contains(TEXT("Vault hound   Hit"))))
				return true;
			break;
		case 7: {
			if (!HUD->CombatPrompt().EndsWith(TEXT("Hit   0 health")))
			{
				Aim(Enemy);
				Tap(EKeys::LeftMouseButton);
				Next = Now + .48;
				return false;
			}
			Tap(EKeys::Tab);
			break;
		}
		case 8: {
			const auto Page = HUD->MenuPage();
			if (!Test.TestTrue(TEXT("A single hound award appears in the pack"),
			                   Page.Pack && Page.Pack->Progress.Contains(TEXT("50 / 100 XP"))))
				return true;
			Tap(EKeys::Escape);
			if (bShortBlade)
			{
				Player->SetControlRotation(FRotator::ZeroRotator);
				FrameTimes.Report(Test);
				return true;
			}
			Aim(Enemy);
			Key(EKeys::S, true);
			Next = Now + .9;
			break;
		}
		case 9:
			Key(EKeys::S, false);
			if (!Test.TestTrue(TEXT("Player stepped away from the carcass"),
			                   FVector::Dist2D(Eye, Enemy) > 250))
				return true;
			Aim(Enemy);
			Key(EKeys::W, true);
			break;
		case 10:
			Aim(Enemy);
			if (FVector::Dist2D(Eye, Enemy) > 140)
				return false;
			Key(EKeys::W, false);
			Aim(Enemy);
			Capture(TEXT("HoundFallen.png"));
			Tap(EKeys::E);
			Tap(EKeys::LeftMouseButton);
			Next = Now + .45;
			break;
		case 11:
			Tap(EKeys::Tab);
			break;
		case 20:
			// Hold from the second claw stroke. The guard should fall before the spring.
			Aim(Enemy);
			if (Hound->SecondScrape() < .5f)
				return false;
			Key(EKeys::RightMouseButton, true);
			break;
		case 21:
			if (HUD->Resources().Health == 100)
				return false;
			Key(EKeys::RightMouseButton, false);
			Test.TestEqual(TEXT("Early guard takes the bite"), HUD->Resources().Health, 88);
			Test.TestEqual(TEXT("A missed block is free"), HUD->Resources().Stamina, 100.f);
			Test.TestEqual(TEXT("The second scrape is too soon"), HUD->CombatPrompt(),
			               FString(TEXT("Too early")));
			Next = Now + .55;
			break;
		case 22:
			Aim(Enemy);
			if (Hound->Snarl() < .5f)
				return false;
			Capture(TEXT("HoundSnarl.png"));
			Tap(EKeys::RightMouseButton);
			break;
		case 23:
			if (HUD->CombatPrompt() != TEXT("Blocked"))
				return false;
			Test.TestEqual(TEXT("Catching the spring preserves health"), HUD->Resources().Health, 88);
			Test.TestEqual(TEXT("One spring spends one block"), HUD->Resources().Stamina, 85.f);
			Next = Now + .55;
			break;
		case 24:
			Aim(Enemy);
			Tap(EKeys::LeftMouseButton);
			Next = Now + .32;
			Step = 6;
			return false;
		default: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Revisiting the carcass preserves the original XP"),
			              Page.Pack && Page.Pack->Progress.Contains(TEXT("50 / 100 XP")));
			Tap(EKeys::Escape);
			Player->SetControlRotation(FRotator::ZeroRotator);
			FrameTimes.Report(Test);
			return true;
		}
		}
		++Step;
		return false;
	}

private:
	FAutomationTestBase& Test;
	FVaultFrameTimes FrameTimes;
	FVaultTake Take;
	bool bArrivedArmed;
	bool bShortBlade;
	TWeakObjectPtr<AVaultHound> Hound;
	double Start = -1, Next = 0, ApproachY = 0;
	int Step = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHoundTest, "HollowVault.Hound",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHoundTest::RunTest(const FString&)
{
	if (FParse::Param(FCommandLine::Get(), TEXT("ProfileVault")) &&
	    !TestEqual(TEXT("Profile viewport is native 2560 by 1440"),
	               GEngine->GameViewport->Viewport->GetSizeXY(), FIntPoint(2560, 1440)))
		return false;
	ADD_LATENT_AUTOMATION_COMMAND(FHunt(*this, false));
	return true;
}
void VaultWalk::QueueHound(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FHunt(Test, true));
}
void VaultWalk::QueueDaggerHound(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FHunt(Test, true, true));
}
#endif
