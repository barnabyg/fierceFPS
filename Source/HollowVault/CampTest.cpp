#if WITH_DEV_AUTOMATION_TESTS
#include "AudioMixerBlueprintLibrary.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "VaultFrameTimes.h"

namespace
{
class FVisitFire final : public IAutomationLatentCommand
{
public:
	explicit FVisitFire(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing player"));
			return true;
		}
		// Sample moving views as well as the three landmarks for exposure and clipping review.
		if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")) && World->TimeSeconds >= NextFrame &&
		    World->TimeSeconds < Next - .05)
		{
			FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Walk%03d.png"), Frame++), false,
			                                      false);
			NextFrame = World->TimeSeconds + .25;
		}
		Frames.Sample(Stage);
		if (World->TimeSeconds < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Key = [Player](FKey Button, bool Down) {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, Button,
			                                    Down ? IE_Pressed : IE_Released, Down ? 1.f : 0.f, false,
			                                    FPlatformTime::Cycles64()));
		};
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")) ||
			    FParse::Param(FCommandLine::Get(), TEXT("ReviewViews")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		Next = World->TimeSeconds;
		switch (Stage++)
		{
		case 0:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")))
				UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 25);
			Next += 2;
			break;
		case 1:
			Capture(TEXT("Arrival.png"));
			Key(EKeys::W, true);
			Next += 3.08;
			break;
		case 2:
			Key(EKeys::W, false);
			Player->SetControlRotation({-26, -90, 0});
			Next += 1;
			break;
		case 3:
			Capture(TEXT("Hearth.png"));
			Key(EKeys::W, true);
			Next += 1;
			break;
		case 4:
			Key(EKeys::W, false);
			Test.AddInfo(Eye.ToString());
			Test.TestTrue(TEXT("Walk up to the fire and stop outside the burning logs"),
			              Eye.Y < -60 && Eye.Y > -140 && Eye.Z < 165);
			Capture(TEXT("Near.png"));
			Next += 1;
			break;
		case 5:
			Key(EKeys::S, true);
			Next += .38;
			break;
		case 6:
			Key(EKeys::S, false);
			Player->SetControlRotation({5, 0, 0});
			Next += 2;
			break;
		case 7:
			Key(EKeys::W, true);
			Next += 1.4;
			break;
		case 8:
			Key(EKeys::W, false);
			Capture(TEXT("Exit.png"));
			Test.TestTrue(TEXT("Back away and continue to the exit"), Eye.X > 1100);
			Next += 2;
			break;
		case 9:
			Key(EKeys::S, true);
			Next += 1.4;
			break;
		case 10:
			Key(EKeys::S, false);
			Next += 2;
			break;
		case 11:
			Player->SetControlRotation({0, 180, 0});
			Next += 2;
			break;
		case 12:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")))
				UAudioMixerBlueprintLibrary::StopRecordingOutput(World, EAudioRecordingExportType::WavFile,
				                                                 TEXT("CampWalk"), TEXT(""));
			Next += 1;
			break;
		default:
			Frames.Report(Test);
			return true;
		}
		return false;
	}

private:
	FVaultFrameTimes Frames;
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
	double NextFrame = 0;
	int Frame = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCampTest, "HollowVault.Camp",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCampTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FVisitFire(*this));
	return true;
}
#endif
