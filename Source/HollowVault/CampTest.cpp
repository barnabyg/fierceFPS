#if WITH_DEV_AUTOMATION_TESTS
#include "AudioMixerBlueprintLibrary.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTestInput.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "VaultFrameTimes.h"
#include "VaultWalkSteps.h"
#include "VaultWalk.h"

namespace
{
class FWalkBarrow final : public IAutomationLatentCommand
{
public:
	FWalkBarrow(FAutomationTestBase& InTest, bool Return) : Test(InTest), bReturn(Return)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing explorer"));
			return true;
		}
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		if (!Deadline)
		{
			if (bCapture)
				UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 30);
			if (!bReturn)
				Test.TestTrue(TEXT("Start on the high approach to Hollowmere"), Eye.X < -3500 && Eye.Z > 440);
			Player->SetControlRotation({0, bReturn ? 180. : 0., 0});
			Deadline = World->TimeSeconds + 60;
			SendVaultKey(Player, EKeys::W, true);
		}
		Frames.Sample(Eye.X < -1200 ? 0 : bReturn ? 2 : 1);
		if (bCapture && Eye.X >= -3800 && Eye.X <= 100 && World->TimeSeconds >= NextFrame)
		{
			FScreenshotRequest::RequestScreenshot(
			    FString::Printf(TEXT("%s%03d.png"), bReturn ? TEXT("Climb") : TEXT("Descent"), Frame++),
			    false, false);
			NextFrame = World->TimeSeconds + .25;
		}
		if (bReview)
		{
			auto View = [&](double X, const TCHAR* Name) {
				if (!Taken.Contains(Name) && (bReturn ? Eye.X < X : Eye.X > X))
				{
					FScreenshotRequest::RequestScreenshot(Name, false, false);
					Taken.Add(Name);
				}
			};
			if (bReturn)
			{
				View(-580, TEXT("Climb.png"));
				View(-1430, TEXT("Home.png"));
			}
			else
			{
				View(-3950, TEXT("Hollowmere.png"));
				View(-3170, TEXT("Square.png"));
				View(-1830, TEXT("Barrow.png"));
				View(-730, TEXT("Descent.png"));
			}
		}
		if ((bReturn ? Eye.X > -2700 : Eye.X < -12) && World->TimeSeconds < Deadline)
			return false;
		SendVaultKey(Player, EKeys::W, false);
		if (bCapture)
			UAudioMixerBlueprintLibrary::StopRecordingOutput(
			    World, EAudioRecordingExportType::WavFile,
			    bReturn ? TEXT("VillageClimb") : TEXT("VillageApproach"), TEXT(""));
		Test.TestTrue(
		    *FString::Printf(TEXT("Walk between the square and Runa's camp at %s"), *Eye.ToString()),
		    bReturn ? Eye.X <= -2700 && Eye.Z > 440 : FMath::Abs(Eye.X) < 40 && Eye.Z < 170);
		Frames.Report(Test, TEXT("HollowmereFrame"));
		return true;
	}

private:
	FAutomationTestBase& Test;
	bool bReturn;
	const bool bCapture = FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp"));
	const bool bReview = bCapture || FParse::Param(FCommandLine::Get(), TEXT("ReviewViews"));
	FVaultFrameTimes Frames;
	TSet<FString> Taken;
	double Deadline = 0;
	double NextFrame = 0;
	int Frame = 0;
};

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
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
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
			Test.AddInfo(FString::Printf(TEXT("Hearth.png %s %s"), *Eye.ToString(), *Look.ToString()));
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
void VaultWalk::QueueDescent(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkBarrow(Test, false));
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCampTest, "HollowVault.Camp",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCampTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	static const FStep Arrival[] = {{EStep::Pack},
	                                {EStep::Purse, 0, TEXT("10 marks")},
	                                {EStep::Pack},
	                                {EStep::Pause, 0, TEXT("Hollowmere")}};
	QueueSteps(*this, Arrival);
	QueueDescent(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FVisitFire(*this));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkBarrow(*this, true));
	static const FStep Well[] = {{EStep::View},
	                             {EStep::Y, 75},
	                             {EStep::AimAt, 0, TEXT(""), {-2650, 180, 369}},
	                             {EStep::Prompt, 0, TEXT("Bring the Namesake")},
	                             {EStep::Use},
	                             {EStep::Prompt, 0, TEXT("Bring the Namesake")},
	                             {EStep::View},
	                             {EStep::Y, 0}};
	QueueSteps(*this, Well);
	// Circle behind the well, between the stalls and barrow, then past the shop to the boarded cottage.
	static const FStep Market[] = {
	    {EStep::View},           {EStep::X, -3450},       {EStep::Y, 565},   {EStep::X, -1840},
	    {EStep::EyeHeight, 455}, {EStep::Y, -485},        {EStep::X, -3380}, {EStep::Y, -870},
	    {EStep::Turn, 180},      {EStep::Blocked, -3438}, {EStep::View},     {EStep::Y, 0},
	    {EStep::X, -2700},       {EStep::EyeHeight, 455},
	};
	QueueSteps(*this, Market);
	return true;
}
#endif
