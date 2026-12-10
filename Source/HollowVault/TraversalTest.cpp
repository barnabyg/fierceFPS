#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "Misc/AutomationTest.h"

namespace
{
class FWalkRoom final : public IAutomationLatentCommand
{
public:
	explicit FWalkRoom(FAutomationTestBase& InTest) : Test(InTest)
	{
	}

	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player || !Player->GetPawn())
		{
			Test.AddError(TEXT("No playable pawn"));
			return true;
		}
		if (World->GetTimeSeconds() < Next)
			return false;

		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Key = [Player](FKey Button, bool Down) {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, Button,
			                                    Down ? IE_Pressed : IE_Released, Down ? 1.f : 0.f, false,
			                                    FPlatformTime::Cycles64()));
		};
		auto Wait = [this, World](double Seconds) { Next = World->GetTimeSeconds() + Seconds; };
		Test.AddInfo(FString::Printf(TEXT("Stage %d eye %s"), Stage, *Eye.ToString()));
		switch (Stage++)
		{
		case 0:
			Test.TestTrue(TEXT("Start at standing eye height"), Eye.Z > 145 && Eye.Z < 180);
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureTraversal")))
				FScreenshotRequest::RequestScreenshot(TEXT("Traversal.png"), false, false);
			Key(EKeys::W, true);
			Wait(2);
			break;
		case 1:
			Test.TestTrue(TEXT("Walk up to the lintel but cannot pass standing"), Eye.X > 290 && Eye.X < 325);
			Key(EKeys::LeftControl, true);
			Wait(1.2);
			break;
		case 2:
			Key(EKeys::LeftControl, false);
			Wait(.35);
			break;
		case 3:
			Test.TestTrue(TEXT("Releasing crouch inside keeps eyes below the ceiling"),
			              Eye.X > 410 && Eye.X < 630 && Eye.Z < 120);
			Wait(4);
			break;
		case 4:
			Test.TestTrue(TEXT("Stand again outside and stop at the wall"),
			              Eye.X > 1040 && Eye.X < 1080 && Eye.Z > 145);
			Key(EKeys::W, false);
			Key(EKeys::SpaceBar, true);
			Wait(.3);
			break;
		case 5:
			Test.TestTrue(TEXT("Jump lifts the view"), Eye.Z > 210);
			Key(EKeys::SpaceBar, false);
			Key(EKeys::A, true);
			Wait(1.55);
			break;
		case 6:
			Key(EKeys::A, false);
			Test.TestTrue(TEXT("Strafe to the stair lane"), Eye.Y < -200 && Eye.Y > -430);
			Key(EKeys::S, true);
			Key(EKeys::LeftShift, true);
			Wait(1);
			break;
		case 7:
			Test.TestTrue(TEXT("Sprint backwards faster than walking"), Eye.X < 640 && Eye.X > 390);
			Key(EKeys::LeftShift, false);
			Wait(2.5);
			break;
		case 8:
			Key(EKeys::S, false);
			Key(EKeys::W, true);
			Wait(1.9);
			break;
		case 9:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Climb successive steps"), Eye.Z > 205 && Eye.Z < 270);
			BeforeRight = Eye.Y;
			Key(EKeys::D, true);
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, EKeys::MouseX, 60.f,
			                                    World->DeltaTimeSeconds, 1, FPlatformTime::Cycles64()));
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, EKeys::MouseY, 35.f,
			                                    World->DeltaTimeSeconds, 1, FPlatformTime::Cycles64()));
			Wait(.45);
			break;
		default:
			Key(EKeys::D, false);
			Test.TestTrue(TEXT("Mouse changes yaw and pitch"), Look.Yaw > 0 && Look.Pitch != 0);
			Test.TestTrue(TEXT("Strafe right"), Eye.Y > BeforeRight + 45);
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
	double BeforeRight = 0;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTraversalTest, "HollowVault.Traversal",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FTraversalTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkRoom(*this));
	return true;
}
#endif
