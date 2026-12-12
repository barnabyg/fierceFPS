#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTestInput.h"
#include "VaultWalk.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "VaultFrameTimes.h"
#include "VaultHUD.h"

namespace
{
class FOpenGalleryGate final : public IAutomationLatentCommand
{
public:
	explicit FOpenGalleryGate(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing playable character or HUD"));
			return true;
		}
		Frames.Sample(Stage);
		if (World->TimeSeconds < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		switch (Stage++)
		{
		case 0:
			SendVaultKey(Player, EKeys::W, true);
			Next = World->TimeSeconds + 8;
			break;
		case 1:
			Test.TestTrue(TEXT("Closed gate stops forward movement"), Eye.X > 1450 && Eye.X < 1600);
			Test.TestEqual(TEXT("Gate offers use"), HUD->InteractionPrompt(), FString(TEXT("[E] Open door")));
			SendVaultKey(Player, EKeys::E, true);
			SendVaultKey(Player, EKeys::E, false);
			Next = World->TimeSeconds + 3;
			break;
		default:
			Frames.Report(Test);
			SendVaultKey(Player, EKeys::W, false);
			Test.TestTrue(TEXT("Walk through the raised gate into the gallery"), Eye.X > 1900 && Eye.Z > 140);
			return true;
		}
		return false;
	}

private:
	FVaultFrameTimes Frames;
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
};

class FWalkGallery final : public IAutomationLatentCommand
{
public:
	explicit FWalkGallery(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing playable character"));
			return true;
		}
		if (World->TimeSeconds < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		Test.AddInfo(Eye.ToString());
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureArchitecture")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		Next = World->TimeSeconds;
		switch (Stage++)
		{
		case 0:
			Next += 2;
			break;
		case 1:
			Capture(TEXT("Entrance.png"));
			Key(EKeys::W, true);
			Next += 3;
			break;
		case 2:
			Test.TestTrue(TEXT("Walk from entrance to camp"), Eye.X > 750 && Eye.X < 900);
			Capture(TEXT("Camp.png"));
			Next += 2;
			break;
		case 3:
			Capture(TEXT("Threshold.png"));
			Next += 4;
			break;
		case 4:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Cross the open threshold and stop at the gallery end"),
			              Eye.X > 2100 && Eye.X < 2450 && Eye.Z > 140);
			Key(EKeys::S, true);
			Next += 6.45;
			break;
		case 5:
			Key(EKeys::S, false);
			Test.TestTrue(TEXT("Return through the opening"), Eye.X > 300 && Eye.X < 470 && Eye.Z > 140);
			Key(EKeys::D, true);
			Next += 2.4;
			break;
		case 6:
			Key(EKeys::D, false);
			Test.TestTrue(TEXT("Reach right wall"), Eye.Y > 510 && Eye.Y < 560);
			Capture(TEXT("EastAisle.png"));
			Key(EKeys::W, true);
			Next += 3.7;
			break;
		case 7:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Clear the right piers"), Eye.X > 1335 && Eye.X < 1490);
			Key(EKeys::A, true);
			Next += 4.5;
			break;
		case 8:
			Key(EKeys::A, false);
			Test.TestTrue(TEXT("Cross to left wall"), Eye.Y < -510 && Eye.Y > -560);
			Key(EKeys::S, true);
			Next += 3.7;
			break;
		default:
			Key(EKeys::S, false);
			Test.TestTrue(TEXT("Return along left aisle"), Eye.X > 300 && Eye.X < 470 && Eye.Z > 140);
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGalleryGateTest, "HollowVault.Gate",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FGalleryGateTest::RunTest(const FString&)
{
	VaultWalk::QueueDescent(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FOpenGalleryGate(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FArchitectureTest, "HollowVault.Architecture",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FArchitectureTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkGallery(*this));
	return true;
}
#endif
