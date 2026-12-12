#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/BoxComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTestInput.h"
#include "VaultWalk.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

namespace
{
struct FVisitView
{
	FVector Eye;
	FRotator Look;
	float FOV;
	FVector Body;

	bool Matches(const FVisitView& Other) const
	{
		return Eye.Equals(Other.Eye, .1) && Look.Equals(Other.Look, .1) &&
		       FMath::IsNearlyEqual(FOV, Other.FOV, .1f) && Body.Equals(Other.Body, .1);
	}
};

class FVisitCamp final : public IAutomationLatentCommand
{
public:
	FVisitCamp(FAutomationTestBase& InTest, bool InCamp) : Test(InTest), bCamp(InCamp), Stage(InCamp ? -3 : 0)
	{
		bRecord = bCamp && FParse::Param(FCommandLine::Get(), TEXT("CaptureRunaMotion"));
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn() || !Player->PlayerCameraManager)
		{
			Test.AddError(TEXT("Missing playable HUD"));
			return true;
		}
		// Save every other fixed 60 Hz game frame, including the waits between inputs.
		if (bRecord)
		{
			if (Stage == 1)
			{
				const float Alpha = FMath::SmoothStep(0., .6, World->GetTimeSeconds() - Next + .75);
				Player->SetControlRotation(FMath::Lerp(FRotator::ZeroRotator, TowardsRuna, Alpha));
			}
			if (Ticks++ % 2 == 0)
				FScreenshotRequest::RequestScreenshot(
				    FPaths::ScreenShotDir() / FString::Printf(TEXT("RunaMotion/Runa%04d.png"), Ticks / 2),
				    false, false);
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
		const FVisitView View{Eye, Look, Player->PlayerCameraManager->GetFOVAngle(),
		                      Player->GetPawn()->GetActorLocation()};
		auto Capture = [&](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureDialogue")))
			{
				Test.AddInfo(FString::Printf(TEXT("%s %s %s"), Name, *Eye.ToString(), *Look.ToString()));
				FScreenshotRequest::RequestScreenshot(Name, false, false);
			}
		};
		const auto Page = HUD->MenuPage();
		auto CheckExit = [&]() {
			Test.TestTrue(TEXT("Dismissal restores the view and player position"), View.Matches(Before));
			Test.TestTrue(TEXT("Dismissal restores talk and controls"),
			              Page.Title.IsEmpty() && HUD->InteractionPrompt() == TEXT("[E] Talk to Runa") &&
			                  !Player->IsLookInputIgnored() && !Player->IsMoveInputIgnored());
		};
		auto Turn = [&]() {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, EKeys::MouseX, 60.f,
			                                    World->DeltaTimeSeconds, 1, FPlatformTime::Cycles64()));
		};
		auto PlaceScreen = [&](FVector Position, FVector Extent) {
			Screen = NewObject<UBoxComponent>(World->GetWorldSettings());
			Screen->SetBoxExtent(Extent);
			Screen->SetWorldLocation(Position);
			Screen->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
			Screen->SetCollisionResponseToAllChannels(ECR_Ignore);
			Screen->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
			Screen->RegisterComponent();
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
			TowardsRuna = bCamp ? (FVector(795, -345, 94) - Eye).Rotation() : FRotator(-23, 0, 0);
			if (!bRecord)
				Player->SetControlRotation(TowardsRuna);
			Next += .6;
			break;
		case 1:
			Test.TestEqual(TEXT("Camp speaker offers conversation"), HUD->InteractionPrompt(),
			               FString(TEXT("[E] Talk to Runa")));
			Before = View;
			Capture(bCamp ? TEXT("CampExplorer.png") : TEXT("Explorer.png"));
			if (bRecord)
				Next += 6;
			break;
		case 2:
			Tap(EKeys::E);
			Next += .5;
			break;
		case 3:
			Test.TestTrue(TEXT("Opening view moves in for a close conversation"),
			              FVector::Dist(Eye, Before.Eye) > 25 && View.FOV < Before.FOV);
			Test.TestTrue(TEXT("Player stays put"), View.Body.Equals(Before.Body, .1));
			Reading = View;
			Test.TestEqual(TEXT("Speaker named"), Page.Title, FString(TEXT("Runa")));
			Test.TestTrue(TEXT("Offers a question"), Page.Rows.Contains(TEXT("How do I open the passage?")));
			Capture(bCamp ? TEXT("CampDialogue.png") : TEXT("Dialogue.png"));
			if (bRecord || !bCamp)
				Next += 7;
			break;
		case 4:
			Test.TestTrue(TEXT("Reading keeps the greeting, choices and settled view"),
			              Page.Title == TEXT("Runa") && Page.Selected == 0 &&
			                  Page.Rows.Contains(TEXT("Why risk coming here?")) && View.Matches(Reading));
			if (bCamp && !bRecord)
			{
				Tap(EKeys::Escape);
				Stage = AcrossFire;
				break;
			}
			Tap(EKeys::E);
			if (bRecord)
				Next += 3;
			break;
		case 5:
			Test.TestTrue(TEXT("Clue points to mural"), Page.Body.Contains(TEXT("mural")));
			Test.TestTrue(TEXT("Leave is always offered"), Page.Rows.Contains(TEXT("Leave")));
			Test.TestTrue(TEXT("Mural clue keeps the opening view"), View.Matches(Reading));
			Capture(TEXT("MuralReply.png"));
			Key(EKeys::W, true);
			Tap(EKeys::SpaceBar);
			Tap(EKeys::Tab);
			Turn();
			break;
		case 6:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Movement and look stay still"), View.Matches(Reading));
			Test.TestTrue(TEXT("Inventory did not replace the clue"), Page.Body.Contains(TEXT("mural")));
			Test.TestTrue(TEXT("World prompt hidden"), HUD->InteractionPrompt().IsEmpty());
			Tap(EKeys::Escape);
			break;
		case 7:
			CheckExit();
			if (bRecord)
			{
				Key(EKeys::S, true);
				Next += .8;
				Stage = WalkAway;
				break;
			}
			Tap(EKeys::E);
			break;
		case 8:
			Test.TestTrue(TEXT("Early Escape interrupts an opening conversation"),
			              Page.Title == TEXT("Runa") && !View.Matches(Reading) && !View.Matches(Before));
			Tap(EKeys::Escape);
			break;
		case 9:
			CheckExit();
			Tap(EKeys::E);
			Next += .5;
			break;
		case 10:
			Test.TestTrue(TEXT("Reopening settles without drift"), View.Matches(Reading));
			Test.TestTrue(TEXT("Repeat starts with both questions"),
			              Page.Rows.Contains(TEXT("Why risk coming here?")) && Page.Selected == 0);
			Tap(EKeys::Down);
			break;
		case 11:
			Test.TestEqual(TEXT("Second response selected"), Page.Selected, 1);
			Tap(EKeys::Enter);
			Capture(TEXT("RelicReply.png"));
			break;
		case 12:
			Test.TestTrue(TEXT("Relic answer keeps the opening view"), View.Matches(Reading));
			Test.TestTrue(TEXT("Different answer explains the relic"), Page.Body.Contains(TEXT("relic")));
			Tap(EKeys::E);
			break;
		case 13:
			Test.TestTrue(TEXT("Return keeps the opening view"), View.Matches(Reading));
			Test.TestTrue(TEXT("Return link restores questions"),
			              Page.Rows.Contains(TEXT("How do I open the passage?")));
			Tap(EKeys::E);
			break;
		case 14:
			Test.TestTrue(TEXT("Can recover the clue"), Page.Body.Contains(TEXT("mural")));
			Tap(EKeys::Down);
			break;
		case 15:
			Tap(EKeys::E);
			break;
		case 16:
			CheckExit();
			// A low screen hides the injured arm from all close angles but
			// leaves the standing player's interaction ray clear.
			PlaceScreen({90, 0, 96}, {3, 90, 5});
			Tap(EKeys::E);
			Next += .6;
			Stage = Obstructed;
			break;
		case Obstructed:
			Test.TestTrue(TEXT("No clear close angle keeps the gameplay view"),
			              Page.Title == TEXT("Runa") && View.Matches(Before));
			Screen->DestroyComponent();
			Tap(EKeys::Escape);
			break;
		case Obstructed + 1:
			CheckExit();
			Key(EKeys::LeftControl, true);
			Stage = Crouched;
			break;
		case Crouched:
			Test.TestTrue(TEXT("Crouching lowers the view"), Eye.Z < Before.Eye.Z - 10);
			Before = View;
			Tap(EKeys::E);
			break;
		case Crouched + 1:
			Key(EKeys::LeftControl, false);
			Next += .6;
			break;
		case Crouched + 2:
			Test.TestTrue(TEXT("Releasing crouch while reading keeps the player crouched"),
			              Page.Title == TEXT("Runa") && View.Body.Equals(Before.Body, .1));
			Tap(EKeys::Escape);
			Next = 0;
			break;
		case Crouched + 3:
			CheckExit();
			break;
		case Crouched + 4:
			Test.TestTrue(TEXT("Released crouch stands after exit"), Eye.Z > Before.Eye.Z + 10);
			Before = View;
			Key(EKeys::SpaceBar, true);
			Next = World->GetTimeSeconds() + .05;
			Stage = Jumping;
			break;
		case Jumping:
			Key(EKeys::SpaceBar, false);
			Test.TestTrue(TEXT("Jump lifts the view"), Eye.Z > Before.Eye.Z + 5);
			Before = View;
			Tap(EKeys::E);
			Next += 1.;
			break;
		case Jumping + 1:
			Test.TestTrue(TEXT("Reading in midair suspends the jump"),
			              Page.Title == TEXT("Runa") && View.Body.Equals(Before.Body, .1));
			Tap(EKeys::Escape);
			Next = 0;
			break;
		case Jumping + 2:
			CheckExit();
			break;
		case Jumping + 3:
			Test.TestTrue(TEXT("Jump resumes upwards after exit"), Eye.Z > Before.Eye.Z + 10);
			Next += 1.;
			break;
		case Jumping + 4:
			Test.TestTrue(TEXT("Player lands"), Eye.Z < Before.Eye.Z - 5);
			Before = View;
			Key(EKeys::W, true);
			Next = World->GetTimeSeconds() + .10;
			Stage = WalkUp;
			break;
		case WalkUp:
			Test.TestTrue(TEXT("Can talk while walking up to Runa"),
			              HUD->InteractionPrompt().Contains(TEXT("Runa")) &&
			                  FVector::Dist(Eye, Before.Eye) > 5);
			Before = View;
			Tap(EKeys::E);
			break;
		case WalkUp + 1:
			Test.TestTrue(TEXT("Opening stops forward momentum"),
			              View.Body.Equals(Before.Body, .1) && Page.Title == TEXT("Runa"));
			Key(EKeys::W, false);
			Tap(EKeys::Escape);
			break;
		case WalkUp + 2:
			CheckExit();
			Turn();
			Key(EKeys::W, true);
			break;
		case WalkUp + 3:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Walk and mouse restored"),
			              FVector::Dist(Eye, Before.Eye) > 5 && !Look.Equals(Before.Look, .1));
			Player->SetControlRotation((FVector(0, 150, 102) - Eye).Rotation());
			Next += .4;
			break;
		case WalkUp + 4:
			Before = View;
			Capture(TEXT("Tor.png"));
			break;
		case WalkUp + 5:
			Test.TestTrue(TEXT("Second speaker offers talk"), HUD->InteractionPrompt().Contains(TEXT("Tor")));
			Tap(EKeys::E);
			Next += .6;
			break;
		case WalkUp + 6:
			Test.TestTrue(TEXT("Tor gets a close portrait without moving the player"),
			              FVector::Dist(Eye, Before.Eye) > 25 && View.FOV < Before.FOV &&
			                  View.Body.Equals(Before.Body, .1));
			Reading = View;
			Capture(TEXT("TorGreeting.png"));
			Test.TestEqual(TEXT("Different speaker"), Page.Title, FString(TEXT("Tor")));
			break;
		case WalkUp + 7:
			Tap(EKeys::E);
			break;
		case WalkUp + 8:
			Test.TestTrue(TEXT("Tor keeps his portrait for the reply"), View.Matches(Reading));
			Test.TestTrue(TEXT("Different conversation"), Page.Body.Contains(TEXT("ferry")));
			Tap(EKeys::Escape);
			break;
		case WalkUp + 9:
			Test.TestTrue(TEXT("Leaving Tor restores aim and controls"),
			              Page.Title.IsEmpty() && View.Matches(Before) && !Player->IsLookInputIgnored() &&
			                  !Player->IsMoveInputIgnored());
			Player->SetControlRotation(FRotator::ZeroRotator);
			Key(EKeys::A, true);
			Next += .14;
			Stage = SideView;
			break;
		case SideView:
			Key(EKeys::A, false);
			break;
		case SideView + 1:
			// Block only the central portrait. A clear view on our side avoids
			// crossing the obstacle to reach the opposite side of the seat.
			PlaceScreen({35, 0, 131}, {3, 6, 5});
			Player->SetControlRotation((FVector(160, 0, 99) - Eye).Rotation());
			break;
		case SideView + 2:
			Test.TestTrue(TEXT("Back at Runa from the left"),
			              Eye.Y < -25 && HUD->InteractionPrompt().Contains(TEXT("Runa")));
			Before = View;
			Tap(EKeys::E);
			Next += .6;
			break;
		case SideView + 3:
			Test.TestTrue(TEXT("Blocked centre keeps the clear close view on the approach side"),
			              Page.Title == TEXT("Runa") && View.FOV < Before.FOV && Eye.Y < -10);
			Capture(TEXT("ClearSide.png"));
			break;
		case SideView + 4:
			Screen->DestroyComponent();
			Tap(EKeys::Escape);
			break;
		case SideView + 5:
			CheckExit();
			return true;
		// Approach from the far side of the fire.
		case AcrossFire:
			CheckExit();
			Player->SetControlRotation({0, 0, 0});
			Key(EKeys::D, true);
			Next += .4;
			break;
		case AcrossFire + 1:
			Key(EKeys::D, false);
			Key(EKeys::W, true);
			Next += .53;
			break;
		case AcrossFire + 2:
			Key(EKeys::W, false);
			Key(EKeys::A, true);
			Next += .26;
			break;
		case AcrossFire + 3:
			Key(EKeys::A, false);
			break;
		case AcrossFire + 4:
			Test.TestFalse(TEXT("Looking past Runa clears her prompt"),
			               HUD->InteractionPrompt().Contains(TEXT("Runa")));
			Player->SetControlRotation((FVector(795, -345, 113) - Eye).Rotation());
			Next += .6;
			break;
		case AcrossFire + 5:
			Test.TestTrue(TEXT("Second approach views Runa from the side"),
			              FMath::Abs((Look - Before.Look).GetNormalized().Yaw) > 30);
			Test.TestEqual(TEXT("Oblique approach offers conversation"), HUD->InteractionPrompt(),
			               FString(TEXT("[E] Talk to Runa")));
			Capture(TEXT("CampOblique.png"));
			Before = View;
			break;
		case AcrossFire + 6:
			Tap(EKeys::E);
			Next += .5;
			break;
		case AcrossFire + 7:
			Test.TestTrue(TEXT("Angled approach frames Runa without moving the player"),
			              View.FOV < Before.FOV && View.Body.Equals(Before.Body, .1));
			Capture(TEXT("CampObliqueDialogue.png"));
			Test.TestEqual(TEXT("Oblique approach starts fresh"), Page.Title, FString(TEXT("Runa")));
			break;
		case AcrossFire + 8:
			Tap(EKeys::Escape);
			break;
		case AcrossFire + 9:
			CheckExit();
			if (!FParse::Param(FCommandLine::Get(), TEXT("CaptureDialogue")))
				return true;
			// Return around the fire to the aisle. Look below the hands so
			// neither the reticle nor the interaction prompt covers the grip.
			Stage = ReturnToAisle;
			Player->SetControlRotation({0, 0, 0});
			Key(EKeys::D, true);
			Next += .26;
			break;
		case ReturnToAisle:
			Key(EKeys::D, false);
			Key(EKeys::S, true);
			Next += .53;
			break;
		case ReturnToAisle + 1:
			Key(EKeys::S, false);
			Key(EKeys::A, true);
			Next += .71;
			break;
		case ReturnToAisle + 2:
			Key(EKeys::A, false);
			break;
		case ReturnToAisle + 3:
			Player->SetControlRotation((FVector(785, -322, 44) - Eye).Rotation());
			Next += .4;
			break;
		case ReturnToAisle + 4:
			Capture(TEXT("CampHands.png"));
			return true;
		case WalkAway:
			Key(EKeys::S, false);
			Test.TestTrue(TEXT("Walking away clears talk"),
			              HUD->InteractionPrompt().IsEmpty() && FVector::Dist(Eye, Before.Eye) > 50);
			break;
		case WalkAway + 1:
			Test.AddInfo(FString::Printf(TEXT("Recorded %d frames at 30 fps"), (Ticks + 1) / 2));
			return true;
		}
		return false;
	}

private:
	static constexpr int Obstructed = 20;
	static constexpr int Crouched = 30;
	static constexpr int Jumping = 40;
	static constexpr int WalkUp = 50;
	static constexpr int AcrossFire = 60;
	static constexpr int ReturnToAisle = 70;
	static constexpr int WalkAway = 80;
	static constexpr int SideView = 90;
	TWeakObjectPtr<UBoxComponent> Screen;
	FAutomationTestBase& Test;
	FVisitView Before{};
	FVisitView Reading{};
	bool bCamp;
	bool bRecord;
	FRotator TowardsRuna = FRotator::ZeroRotator;
	int Ticks = 0;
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
	VaultWalk::QueueDescent(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FVisitCamp(*this, true));
	return true;
}
#endif
