#if WITH_DEV_AUTOMATION_TESTS
#include "VaultWalk.h"
#include "VaultTake.h"
#include "VaultHUD.h"
#include "VaultFrameTimes.h"
#include "VaultTestInput.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "UnrealClient.h"

namespace
{
class FFaceCrab final : public IAutomationLatentCommand
{
public:
	explicit FFaceCrab(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing player at the intake"));
			return true;
		}
		Take.Sample(Player);
		Frames.Sample(Step);
		const double Now = World->GetTimeSeconds();
		if (Start < 0)
			Start = Now;
		if (Now - Start > 15)
		{
			Test.AddError(
			    FString::Printf(TEXT("Intake encounter stalled in step %d: %s"), Step, *HUD->CombatPrompt()));
			return true;
		}
		if (Now < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		const FVector Shell(3750, -2800, 60);
		auto Aim = [&] { Player->SetControlRotation((Shell - Eye).Rotation()); };
		auto Cut = [&] {
			Aim();
			SendVaultKey(Player, EKeys::LeftMouseButton, true);
			SendVaultKey(Player, EKeys::LeftMouseButton, false);
		};
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCrab")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		switch (Step)
		{
		case 0:
			Take.Begin(TEXT("Crab"), 6);
			Health = HUD->Resources().Health;
			Aim();
			SendVaultKey(Player, EKeys::W, true);
			break;
		case 1:
			if (Eye.Y > -2665)
				return false;
			SendVaultKey(Player, EKeys::W, false);
			Cut();
			Next = Now + .22;
			break;
		case 2:
			if (!Test.TestTrue(
			        *FString::Printf(TEXT("Forward blow meets the shell: %s"), *HUD->CombatPrompt()),
			        HUD->CombatPrompt().Contains(TEXT("Silt Crab   Shell held"))))
				return true;
			Capture(TEXT("CrabRaised"));
			// Walking projects the view onto the bank, so the pincer stays in sight as we dodge.
			SendVaultKey(Player, EKeys::A, true);
			SendVaultKey(Player, EKeys::W, true);
			break;
		case 3:
			if (Eye.Y > -2800)
				return false;
			SendVaultKey(Player, EKeys::A, false);
			SendVaultKey(Player, EKeys::W, false);
			Aim();
			Next = Now + .5;
			break;
		case 4:
			Test.TestEqual(TEXT("Sidestep clears the claw"), HUD->Resources().Health, Health);
			Capture(TEXT("CrabFlank"));
			Cut();
			Next = Now + .23;
			break;
		case 5:
			if (!Test.TestTrue(*FString::Printf(TEXT("Flank cut wounds the crab: %s"), *HUD->CombatPrompt()),
			                   HUD->CombatPrompt().Contains(TEXT("Silt Crab   Hit"))))
				return true;
			break;
		default:
			if (HUD->CombatPrompt().Contains(TEXT("Silt Crab   Hit   0 health")))
			{
				Frames.Report(Test, TEXT("CrabFrame"));
				return true;
			}
			Cut();
			Next = Now + .48;
			return false;
		}
		++Step;
		return false;
	}

private:
	FVaultTake Take;
	FAutomationTestBase& Test;
	FVaultFrameTimes Frames;
	int32 Step = 0, Health = 0;
	double Start = -1, Next = 0;
};
} // namespace
void VaultWalk::QueueCrab(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FFaceCrab(Test));
}
#endif
