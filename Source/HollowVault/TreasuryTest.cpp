#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

namespace
{
class FLeaveVault final : public IAutomationLatentCommand
{
public:
	explicit FLeaveVault(FAutomationTestBase& InTest) : Test(InTest)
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
		if (World->GetTimeSeconds() < Next)
			return false;
		Next = World->GetTimeSeconds() + .15;
		auto Key = [Player](FKey Button, bool Down) {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, Button,
			                                    Down ? IE_Pressed : IE_Released, Down ? 1.f : 0.f, false,
			                                    FPlatformTime::Cycles64()));
		};
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		const auto Page = HUD->MenuPage();
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);

		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureTreasury")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		const auto Prompt = HUD->InteractionPrompt();
		Test.AddInfo(FString::Printf(TEXT("Stage %d eye %s prompt '%s'"), Stage, *Eye.ToString(), *Prompt));
		switch (Stage++)
		{
		case -1:
			Capture(TEXT("Treasury.png"));
			Next += .65;
			break;
		case 0:
			Key(EKeys::W, true);
			Next += 2.52;
			break;
		case 1:
			Key(EKeys::W, false);
			break;
		case 2:
			Test.TestTrue(TEXT("Exit explains missing relic"),
			              Prompt.Contains(TEXT("Need the Namesake relic")));
			Tap(EKeys::E);
			break;
		case 3:
			Test.TestTrue(TEXT("Still free to search"),
			              Page.Title.IsEmpty() && Prompt.Contains(TEXT("Need")));
			Player->SetControlRotation((FVector(5275, -148, 129) - Eye).Rotation());
			Next += .8;
			break;
		case 4:
			Test.TestTrue(TEXT("Relic is within reach"), Prompt.Contains(TEXT("Take Namesake relic")));
			Capture(TEXT("Namesake.png"));
			break;
		case 5:
			Tap(EKeys::E);
			break;
		case 6:
			Test.TestTrue(TEXT("Pickup gone"), Prompt.IsEmpty());
			Tap(EKeys::E);
			break;
		case 7:
			Tap(EKeys::Tab);
			break;
		case 8:
			Test.TestTrue(TEXT("Exactly one relic after repeated use"),
			              Page.Rows.Num() == 1 && Page.Rows[0] == TEXT("Namesake relic   x1"));
			Tap(EKeys::Escape);
			Player->SetControlRotation(FRotator::ZeroRotator);
			break;
		case 9:
			Test.TestTrue(TEXT("Exit now offers departure"), Prompt.Contains(TEXT("[E] Leave")));
			Tap(EKeys::E);
			break;
		case 10:
			Test.TestTrue(TEXT("Ending names the recovered relic and offers quit"),
			              Page.Title == TEXT("Adventure complete") && Page.Body.Contains(TEXT("Namesake")) &&
			                  Page.Help.Contains(TEXT("Esc")));
			Tap(EKeys::E);
			Tap(EKeys::Tab);
			Key(EKeys::W, true);
			EndEye = Eye;
			Next += .7;
			break;
		default:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Repeated use stays at ending and movement stops"),
			              Page.Title == TEXT("Adventure complete") && Prompt.IsEmpty() &&
			                  Eye.Equals(EndEye, 1));
			Capture(TEXT("Departure.png"));
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	FVector EndEye = FVector::ZeroVector;
	int Stage = -1;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTreasuryTest, "HollowVault.Treasury",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTreasuryTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FLeaveVault(*this));
	return true;
}
#endif
