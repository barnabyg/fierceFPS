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
#include "VaultTake.h"
#include "VaultWalkSteps.h"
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
		// The performance report groups all frames following the first E as stage 2.
		Frames.Sample(Stage > 4 ? 2 : 1);
		Take.Sample(Player);
		if (World->TimeSeconds < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		switch (Stage++)
		{
		case 0:
			SendVaultKey(Player, EKeys::W, true);
			Next = World->TimeSeconds + 3;
			break;
		case 1:
			Take.Begin(TEXT("Oak"), 9);
			Next = World->TimeSeconds + 3;
			break;
		case 2:
			Test.TestTrue(TEXT("Closed gate stops forward movement"), Eye.X > 1450 && Eye.X < 1600);
			SendVaultKey(Player, EKeys::W, false);
			SendVaultKey(Player, EKeys::S, true);
			Next = World->TimeSeconds + .47;
			break;
		case 3:
			SendVaultKey(Player, EKeys::S, false);
			Next = World->TimeSeconds + .22;
			break;
		case 4:
			Test.TestEqual(TEXT("Gate offers use"), HUD->InteractionPrompt(), FString(TEXT("[E] Open door")));
			SendVaultKey(Player, EKeys::E, true);
			SendVaultKey(Player, EKeys::E, false);
			Next = World->TimeSeconds + .28;
			break;
		case 5:
			Test.TestTrue(TEXT("No second command during the swing"), HUD->InteractionPrompt().IsEmpty());
			SendVaultKey(Player, EKeys::E, true);
			SendVaultKey(Player, EKeys::E, false);
			Next = World->TimeSeconds + 1.02;
			break;
		case 6:
			Test.TestEqual(TEXT("Aim through the open gate to close it"), HUD->InteractionPrompt(),
			               FString(TEXT("[E] Close door")));
			SendVaultKey(Player, EKeys::W, true);
			Next = World->TimeSeconds + .85;
			break;
		case 7:
			SendVaultKey(Player, EKeys::W, false);
			Player->SetControlRotation({0, 180, 0});
			Next = World->TimeSeconds + .4;
			break;
		case 8:
			Standing = Eye;
			Test.TestTrue(TEXT("Standing inside the swing"), Eye.X > 1600 && Eye.X < 1710);
			Test.TestEqual(TEXT("Facing back towards camp"), HUD->InteractionPrompt(),
			               FString(TEXT("[E] Close door")));
			SendVaultKey(Player, EKeys::E, true);
			SendVaultKey(Player, EKeys::E, false);
			Next = World->TimeSeconds + 3;
			break;
		default:
			Frames.Report(Test);
			Test.TestTrue(TEXT("Obstruction never pushes the player"), Eye.Equals(Standing, 1));
			Test.TestEqual(TEXT("Occupied gate returns to open"), HUD->InteractionPrompt(),
			               FString(TEXT("[E] Close door")));
			return true;
		}
		return false;
	}

private:
	FVector Standing;
	FVaultTake Take;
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
	using S = VaultWalk::EStep;
	static const VaultWalk::FStep Return[] = {{S::View},
	                                          {S::X, 1870},
	                                          {S::AimAt, 0, TEXT(""), {1790, -110, 145}},
	                                          {S::Prompt, 0, TEXT("[E] Close door")},
	                                          {S::Use},
	                                          {S::Wait, 1.1},
	                                          {S::View},
	                                          {S::X, 1740},
	                                          {S::Turn, 180},
	                                          {S::Prompt, 0, TEXT("[E] Open door")},
	                                          {S::Use},
	                                          {S::Wait, 1.1},
	                                          {S::Prompt, 0, TEXT("[E] Close door")},
	                                          {S::View},
	                                          {S::X, 1320},
	                                          {S::AimAt, 0, TEXT(""), {1410, -110, 145}},
	                                          {S::Prompt, 0, TEXT("[E] Close door")},
	                                          {S::Use},
	                                          {S::Wait, 1.1},
	                                          {S::View},
	                                          {S::X, 1470},
	                                          {S::Prompt, 0, TEXT("[E] Open door")},
	                                          {S::Use},
	                                          {S::Wait, 1.1},
	                                          {S::X, 1920}};
	VaultWalk::QueueSteps(*this, Return);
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
