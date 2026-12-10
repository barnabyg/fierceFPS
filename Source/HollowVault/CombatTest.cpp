#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "AudioMixerBlueprintLibrary.h"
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
class FCombatRun final : public IAutomationLatentCommand
{
public:
	explicit FCombatRun(FAutomationTestBase& InTest) : Test(InTest)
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
		const auto Bars = HUD->Resources();
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCombat")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		switch (Stage++)
		{
		case 0:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCombat")))
				UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 10);
			Tap(EKeys::R);
			Next += .8;
			break;
		case 1:
			Tap(EKeys::LeftMouseButton);
			Next += .045;
			break;
		case 2:
			Capture(TEXT("Quick.png"));
			Test.TestTrue(TEXT("Quick hit costs stamina and lands once"),
			              Bars.Stamina == 80 && HUD->CombatPrompt().Contains(TEXT("Hit   80")));
			Next += .06;
			break;
		case 3:
			Key(EKeys::RightMouseButton, true);
			Next += .88;
			break;
		case 4:
			Test.TestTrue(TEXT("Block absorbs the echo for stamina"),
			              Bars.Health == 100 && Bars.Stamina < 90 &&
			                  HUD->CombatPrompt().Contains(TEXT("Blocked")));
			Capture(TEXT("Block.png"));
			break;
		case 5:
			Key(EKeys::RightMouseButton, false);
			Key(EKeys::LeftMouseButton, true);
			Next += .52;
			break;
		case 6:
			Test.TestTrue(TEXT("Hold signals power"), HUD->CombatPrompt().Contains(TEXT("Power")));
			Capture(TEXT("Power.png"));
			break;
		case 7:
			Key(EKeys::LeftMouseButton, false);
			Next += .19;
			break;
		case 8:
			Test.TestTrue(TEXT("Power lands once"), HUD->CombatPrompt().Contains(TEXT("Hit   35")));
			Next += 1;
			break;
		case 9:
			Test.TestEqual(TEXT("Unblocked echo hurts"), Bars.Health, 80);
			Capture(TEXT("Wound.png"));
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCombat")))
				UAudioMixerBlueprintLibrary::StopRecordingOutput(World, EAudioRecordingExportType::WavFile,
				                                                 TEXT("EchoStone"), TEXT(""));
			Next += 5;
			break;
		case 10:
			Key(EKeys::LeftMouseButton, true);
			break;
		case 11:
			Tap(EKeys::Tab);
			break;
		case 12:
			Tap(EKeys::RightMouseButton);
			Tap(EKeys::Escape);
			break;
		case 13:
			Key(EKeys::LeftMouseButton, false);
			Next += .2;
			break;
		case 14:
			Test.TestTrue(TEXT("Menu cancels held input"),
			              Bars.Stamina == 100 && HUD->CombatPrompt().IsEmpty());
			Tap(EKeys::R);
			break;
		case 15:
			Tap(EKeys::LeftMouseButton);
			Key(EKeys::S, true);
			Next += .55;
			break;
		case 16:
			Test.TestEqual(TEXT("Stowing prevents action"), Bars.Stamina, 100.f);
			Key(EKeys::S, false);
			Tap(EKeys::R);
			Next += .65;
			break;
		case 17:
		case 18:
		case 19:
		case 20:
		case 21:
			Tap(EKeys::LeftMouseButton);
			Next += .33;
			break;
		case 22:
			Test.TestTrue(TEXT("Out of range misses spend down to exhaustion"),
			              Bars.bExhausted && Bars.Stamina == 0 && HUD->CombatPrompt().Contains(TEXT("Miss")));
			Tap(EKeys::LeftMouseButton);
			break;
		case 23:
			Test.TestTrue(TEXT("Exhaustion rejects another action"),
			              HUD->CombatPrompt().Contains(TEXT("Recover stamina")));
			Next += 5;
			break;
		case 24:
			Test.TestTrue(TEXT("Rest restores stamina"), !Bars.bExhausted && Bars.Stamina == 100);
			Tap(EKeys::LeftMouseButton);
			Next += .18;
			break;
		default:
			Test.TestTrue(TEXT("Can act again"),
			              Bars.Stamina == 80 && HUD->CombatPrompt().Contains(TEXT("Miss")));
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
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatTest, "HollowVault.Combat",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCombatTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FCombatRun(*this));
	return true;
}
#endif
