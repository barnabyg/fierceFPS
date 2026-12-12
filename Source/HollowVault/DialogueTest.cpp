#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTestInput.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

namespace
{
class FVisitCamp final : public IAutomationLatentCommand
{
public:
	FVisitCamp(FAutomationTestBase& InTest, bool InCamp) : Test(InTest), bCamp(InCamp), Stage(InCamp ? -3 : 0)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD)
		{
			Test.AddError(TEXT("Missing playable HUD"));
			return true;
		}
		if (World->GetTimeSeconds() < Next)
			return false;
		Next = World->GetTimeSeconds() + .15;
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Capture = [&](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureDialogue")))
			{
				Test.AddInfo(FString::Printf(TEXT("%s %s %s"), Name, *Eye.ToString(), *Look.ToString()));
				FScreenshotRequest::RequestScreenshot(Name, false, false);
			}
		};
		const auto Page = HUD->MenuPage();
		auto Turn = [&]() {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, EKeys::MouseX, 60.f,
			                                    World->DeltaTimeSeconds, 1, FPlatformTime::Cycles64()));
		};
		switch (Stage++)
		{
			// Only the default room needs a walk from the entrance to the speaker.
		case -3:
			Key(EKeys::W, true);
			Next = World->GetTimeSeconds() + 2.5;
			break;
		case -2:
			Key(EKeys::W, false);
			Key(EKeys::A, true);
			Next = World->GetTimeSeconds() + .83;
			break;
		case -1:
			Key(EKeys::A, false);
			break;
		case 0:
			Player->SetControlRotation(bCamp ? (FVector(795, -345, 94) - Eye).Rotation()
			                                 : FRotator(-23, 0, 0));
			Next += .6;
			break;
		case 1:
			Test.TestEqual(TEXT("Camp speaker offers conversation"), HUD->InteractionPrompt(),
			               FString(TEXT("[E] Talk to Runa")));
			Heading = Look;
			Capture(bCamp ? TEXT("CampExplorer.png") : TEXT("Explorer.png"));
			break;
		case 2:
			Tap(EKeys::E);
			break;
		case 3:
			Test.TestEqual(TEXT("Speaker named"), Page.Title, FString(TEXT("Runa")));
			Test.TestTrue(TEXT("Offers a question"), Page.Rows.Contains(TEXT("How do I open the passage?")));
			Capture(bCamp ? TEXT("CampDialogue.png") : TEXT("Dialogue.png"));
			break;
		case 4:
			if (bCamp)
			{
				Tap(EKeys::Escape);
				Stage = 19;
				break;
			}
			Tap(EKeys::E);
			break;
		case 5:
			Test.TestTrue(TEXT("Clue points to mural"), Page.Body.Contains(TEXT("mural")));
			Test.TestTrue(TEXT("Leave is always offered"), Page.Rows.Contains(TEXT("Leave")));
			Player->GetPlayerViewPoint(Origin, Heading);
			Key(EKeys::W, true);
			Tap(EKeys::SpaceBar);
			Tap(EKeys::Tab);
			Turn();
			break;
		case 6:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Movement and look stay still"),
			              Eye.Equals(Origin, 1.) && Look.Equals(Heading, .1));
			Test.TestTrue(TEXT("Inventory did not replace the clue"), Page.Body.Contains(TEXT("mural")));
			Test.TestTrue(TEXT("World prompt hidden"), HUD->InteractionPrompt().IsEmpty());
			Tap(EKeys::Escape);
			break;
		case 7:
			Test.TestTrue(TEXT("Interrupt restores talk"),
			              Page.Title.IsEmpty() && HUD->InteractionPrompt().Contains(TEXT("Runa")));
			Tap(EKeys::E);
			break;
		case 8:
			Test.TestTrue(TEXT("Repeat starts with both questions"),
			              Page.Rows.Contains(TEXT("Why risk coming here?")) && Page.Selected == 0);
			Tap(EKeys::Down);
			break;
		case 9:
			Test.TestEqual(TEXT("Second response selected"), Page.Selected, 1);
			Tap(EKeys::Enter);
			break;
		case 10:
			Test.TestTrue(TEXT("Different answer explains the relic"), Page.Body.Contains(TEXT("relic")));
			Tap(EKeys::E);
			break;
		case 11:
			Test.TestTrue(TEXT("Return link restores questions"),
			              Page.Rows.Contains(TEXT("How do I open the passage?")));
			Tap(EKeys::E);
			break;
		case 12:
			Test.TestTrue(TEXT("Can recover the clue"), Page.Body.Contains(TEXT("mural")));
			Tap(EKeys::Down);
			break;
		case 13:
			Tap(EKeys::E);
			break;
		case 14:
			Test.TestTrue(TEXT("Leave ends dialogue"), Page.Title.IsEmpty());
			Turn();
			Key(EKeys::W, true);
			break;
		case 15:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Walk and mouse restored"),
			              FVector::Dist(Eye, Origin) > 5 && !Look.Equals(Heading, .1));
			Player->SetControlRotation((FVector(0, 150, 102) - Eye).Rotation());
			break;
		case 16:
			Test.TestTrue(TEXT("Second speaker offers talk"), HUD->InteractionPrompt().Contains(TEXT("Tor")));
			Tap(EKeys::E);
			break;
		case 17:
			Test.TestEqual(TEXT("Different speaker"), Page.Title, FString(TEXT("Tor")));
			Tap(EKeys::E);
			break;
		case 18:
			Test.TestTrue(TEXT("Different conversation"), Page.Body.Contains(TEXT("ferry")));
			Tap(EKeys::Escape);
			return true;
		// Approach from the far side of the fire.
		case 19:
			Test.TestTrue(TEXT("Dismissing Runa restores her prompt"),
			              Page.Title.IsEmpty() && HUD->InteractionPrompt().Contains(TEXT("Runa")));
			Player->SetControlRotation({0, 0, 0});
			Key(EKeys::D, true);
			Next += .4;
			break;
		case 20:
			Key(EKeys::D, false);
			Key(EKeys::W, true);
			Next += .53;
			break;
		case 21:
			Key(EKeys::W, false);
			Key(EKeys::A, true);
			Next += .26;
			break;
		case 22:
			Key(EKeys::A, false);
			break;
		case 23:
			Test.TestFalse(TEXT("Looking past Runa clears her prompt"),
			               HUD->InteractionPrompt().Contains(TEXT("Runa")));
			Player->SetControlRotation((FVector(795, -345, 113) - Eye).Rotation());
			Next += .6;
			break;
		case 24:
			Test.TestTrue(TEXT("Second approach views Runa from the side"),
			              FMath::Abs((Look - Heading).GetNormalized().Yaw) > 30);
			Test.TestEqual(TEXT("Oblique approach offers conversation"), HUD->InteractionPrompt(),
			               FString(TEXT("[E] Talk to Runa")));
			Capture(TEXT("CampOblique.png"));
			break;
		case 25:
			Tap(EKeys::E);
			break;
		case 26:
			Test.TestEqual(TEXT("Oblique approach starts fresh"), Page.Title, FString(TEXT("Runa")));
			Tap(EKeys::Escape);
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	FVector Origin = FVector::ZeroVector;
	FRotator Heading = FRotator::ZeroRotator;
	bool bCamp;
	int Stage;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDialogueTest, "HollowVault.Dialogue",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FDialogueTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FVisitCamp(*this, false));
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FExplorerTest, "HollowVault.Explorer",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FExplorerTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FVisitCamp(*this, true));
	return true;
}
#endif
