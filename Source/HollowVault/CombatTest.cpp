#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "VaultVitality.h"
#include "AudioMixerBlueprintLibrary.h"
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
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		const auto Bars = HUD->Resources();
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCombat")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Aim = [&](FVector Point) { Player->SetControlRotation((Point - Eye).Rotation()); };
		switch (Stage++)
		{
		case 0:
			Aim({70, -103, 81});
			break;
		case 1:
			if (!Test.TestEqual(TEXT("Practice sword can be taken"), HUD->InteractionPrompt(),
			                    FString(TEXT("[E] Take Sunbrand"))))
				return true;
			Tap(EKeys::E);
			break;
		case 2:
			Aim({70, -137, 81});
			break;
		case 3:
			if (!Test.TestEqual(TEXT("Practice dagger can be taken"), HUD->InteractionPrompt(),
			                    FString(TEXT("[E] Take Cistern dagger"))))
				return true;
			Tap(EKeys::E);
			break;
		case 4:
			Tap(EKeys::Tab);
			break;
		case 5: {
			Test.TestEqual(TEXT("Two weapons in practice pack"), HUD->MenuPage().Rows.Num(), 2);
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Sword has an illustrated study"), Pack && !Pack->Portrait.IsEmpty());
			if (Pack)
				SwordPortrait = Pack->Portrait;
			Tap(EKeys::Enter);
			break;
		}
		case 6:
			Tap(EKeys::Down);
			break;
		case 7: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Dagger portrait and comparison against the main hand"),
			              Page.Pack && !Page.Pack->Portrait.IsEmpty() &&
			                  Page.Pack->Portrait != SwordPortrait &&
			                  Page.Pack->Attribute.Contains(TEXT("1.15 m")) &&
			                  Page.Pack->Attribute.Contains(TEXT("12 stamina")) &&
			                  Page.Pack->Attribute.Contains(TEXT("1 stagger")) &&
			                  Page.Pack->MainHand == TEXT("Sunbrand") &&
			                  Page.Pack->Comparison.Contains(TEXT("2.15 m")) &&
			                  Page.Pack->Comparison.Contains(TEXT("20 stamina")) &&
			                  Page.Pack->Comparison.Contains(TEXT("2 stagger")) &&
			                  Page.Rows.IsValidIndex(0) && Page.Rows[0].Contains(TEXT("Equipped")));
			Capture(TEXT("DaggerComparison.png"));
			break;
		}
		case 8:
			Tap(EKeys::Enter);
			break;
		case 9:
			Test.TestTrue(TEXT("Dagger starts stowed"), HUD->MenuPage().Body.Contains(TEXT("Stowed")));
			Tap(EKeys::Escape);
			Player->SetControlRotation(FRotator::ZeroRotator);
			break;
		case 10: {
			const auto* Foe = HUD->FocusedFoe();
			Test.TestTrue(TEXT("Aiming at the effigy shows its name and full health"),
			              Foe && Foe->Label == TEXT("Echo stone") && Foe->Health == 100 &&
			                  Foe->MaxHealth() == 100);
			Tap(EKeys::R);
			Next += .65;
			break;
		}
		case 11:
			Tap(EKeys::LeftMouseButton);
			Next += .06;
			break;
		case 12:
			Test.TestTrue(TEXT("Dagger misses at Sunbrand distance but still costs 12 stamina"),
			              HUD->CombatPrompt() == TEXT("Miss") && Bars.Stamina == 88);
			Key(EKeys::W, true);
			Next += .07;
			break;
		case 13:
			Key(EKeys::W, false);
			Next += 2;
			break;
		case 14:
			Tap(EKeys::LeftMouseButton);
			Next += .16;
			break;
		case 15:
			Test.TestTrue(TEXT("First close thrust lands"), HUD->CombatPrompt().Contains(TEXT("Hit   86")));
			Tap(EKeys::LeftMouseButton);
			Next += .04;
			break;
		case 16: {
			const auto* Foe = HUD->FocusedFoe();
			Test.TestTrue(TEXT("The foe meter tracks both thrusts against the original maximum"),
			              Foe && Foe->Health == 72 && Foe->MaxHealth() == 100);
			Capture(TEXT("DaggerThrust.png"));
			Test.TestTrue(TEXT("Dagger recovers in time for a second thrust"),
			              Bars.Stamina == 76 && HUD->CombatPrompt().Contains(TEXT("Hit   72")));
			Next += .18;
			break;
		}
		case 17:
			Tap(EKeys::RightMouseButton);
			Next += .28;
			break;
		case 18:
			Test.TestTrue(TEXT("Dagger blocks the echo"),
			              Bars.Health == 100 && HUD->CombatPrompt() == TEXT("Blocked"));
			Tap(EKeys::R);
			Key(EKeys::S, true);
			Next += .07;
			break;
		case 19:
			Key(EKeys::S, false);
			Next += 2.5;
			break;
		case 20:
			Tap(EKeys::Tab);
			break;
		case 21:
			Test.TestNull(TEXT("The pack hides the foe meter"), HUD->FocusedFoe());
			Test.TestTrue(TEXT("Dagger can be stowed"), HUD->MenuPage().Body.Contains(TEXT("Stowed")));
			Tap(EKeys::Up);
			break;
		case 22:
			Tap(EKeys::Enter);
			Tap(EKeys::Escape);
			break;
		case 23:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCombat")))
				UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 10);
			Tap(EKeys::R);
			Next += .8;
			break;
		case 24:
			Tap(EKeys::LeftMouseButton);
			Next += .045;
			break;
		case 25:
			Capture(TEXT("Quick.png"));
			Test.TestTrue(TEXT("Quick hit costs stamina and lands once"),
			              Bars.Stamina == 80 && HUD->CombatPrompt().Contains(TEXT("Hit   52")));
			Next += .56;
			break;
		case 26:
			Key(EKeys::RightMouseButton, true);
			Next += .2;
			break;
		case 27:
			Test.TestTrue(TEXT("Block absorbs the echo for stamina"),
			              Bars.Health == 100 && Bars.Stamina < 90 &&
			                  HUD->CombatPrompt().Contains(TEXT("Blocked")));
			Capture(TEXT("Block.png"));
			break;
		case 28:
			Key(EKeys::RightMouseButton, false);
			Key(EKeys::LeftMouseButton, true);
			Next += .52;
			break;
		case 29:
			Test.TestTrue(TEXT("Hold signals power"), HUD->CombatPrompt().Contains(TEXT("Power")));
			Capture(TEXT("Power.png"));
			break;
		case 30:
			Key(EKeys::LeftMouseButton, false);
			Next += .19;
			break;
		case 31:
			Test.TestTrue(TEXT("Power lands once"), HUD->CombatPrompt().Contains(TEXT("Hit   7")));
			Capture(TEXT("PowerStrike.png"));
			Next += 1;
			break;
		case 32:
			Test.TestEqual(TEXT("Unblocked echo hurts"), Bars.Health, 80);
			Capture(TEXT("Wound.png"));
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCombat")))
				UAudioMixerBlueprintLibrary::StopRecordingOutput(World, EAudioRecordingExportType::WavFile,
				                                                 TEXT("EchoStone"), TEXT(""));
			Next += 5;
			break;
		case 33:
			Key(EKeys::LeftMouseButton, true);
			break;
		case 34:
			Tap(EKeys::Tab);
			break;
		case 35:
			Tap(EKeys::RightMouseButton);
			Tap(EKeys::Escape);
			break;
		case 36:
			Key(EKeys::LeftMouseButton, false);
			Next += .2;
			break;
		case 37:
			Test.TestTrue(TEXT("Menu cancels held input"),
			              Bars.Stamina == 100 && HUD->CombatPrompt().IsEmpty());
			Tap(EKeys::R);
			break;
		case 38:
			Tap(EKeys::LeftMouseButton);
			Key(EKeys::S, true);
			Next += .55;
			break;
		case 39:
			Test.TestEqual(TEXT("Stowing prevents action"), Bars.Stamina, 100.f);
			Key(EKeys::S, false);
			Player->SetControlRotation(FRotator(0, 180, 0));
			Tap(EKeys::R);
			Next += .65;
			break;
		case 40:
		case 41:
		case 42:
		case 43:
		case 44:
			Tap(EKeys::LeftMouseButton);
			Next += .33;
			break;
		case 45:
			Test.TestNull(TEXT("Looking away clears the foe meter"), HUD->FocusedFoe());
			Test.TestTrue(TEXT("Misses spend down to exhaustion"),
			              Bars.bExhausted && Bars.Stamina == 0 && HUD->CombatPrompt().Contains(TEXT("Miss")));
			Tap(EKeys::LeftMouseButton);
			break;
		case 46:
			Test.TestTrue(TEXT("Exhaustion rejects another action"),
			              HUD->CombatPrompt().Contains(TEXT("Recover stamina")));
			Next += 5;
			break;
		case 47:
			Test.TestTrue(TEXT("Rest restores stamina"), !Bars.bExhausted && Bars.Stamina == 100);
			Tap(EKeys::LeftMouseButton);
			Next += .18;
			break;
		case 48:
			Test.TestTrue(TEXT("Can act again"),
			              Bars.Stamina == 80 && HUD->CombatPrompt().Contains(TEXT("Miss")));
			Player->SetControlRotation(FRotator::ZeroRotator);
			Key(EKeys::W, true);
			ReturnDeadline = World->GetTimeSeconds() + 5;
			break;
		case 49:
			// The route to Hollowmere is open behind us. Walk back to the
			// starting line instead of relying on a wall to limit the retreat.
			if (Eye.X < 0 && World->GetTimeSeconds() < ReturnDeadline)
			{
				Stage = 49;
				Next = World->GetTimeSeconds();
				break;
			}
			Key(EKeys::W, false);
			if (!Test.TestTrue(TEXT("Walk back into Sunbrand reach"), Eye.X >= 0))
				return true;
			Aim({168, 0, 130});
			break;
		case 50:
			Tap(EKeys::LeftMouseButton);
			Next += .18;
			break;
		case 51:
			Test.TestNull(TEXT("Defeating the target clears the foe meter"), HUD->FocusedFoe());
			Test.TestEqual(
			    *FString::Printf(TEXT("Sunbrand breaks the practice effigy from %s"), *Eye.ToString()),
			    HUD->CombatPrompt(), FString(TEXT("Echo stone   Hit   0 health")));
			Tap(EKeys::Tab);
			break;
		default: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("The practice effigy grants no XP"),
			              Pack && Pack->Progress == TEXT("Level 1    0 / 100 XP") &&
			                  Pack->UnspentPoints == 0);
			return true;
		}
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	FString SwordPortrait;
	int Stage = 0;
	double Next = 0;
	double ReturnDeadline = 0;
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
