#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "VaultVitality.h"
#include "VaultSentinel.h"
#include "AudioMixerBlueprintLibrary.h"
#include "VaultTestInput.h"
#include "VaultWalk.h"
#include "VaultTake.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

namespace
{
class FArmouryFight final : public IAutomationLatentCommand
{
public:
	explicit FArmouryFight(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing playable armoury"));
			return true;
		}
		Take.Sample(Player);
		const double Now = World->GetTimeSeconds();
		if (Now < Next)
			return false;
		if (!Deadline)
			Deadline = Now + 100;
		if (Now > Deadline)
		{
			Test.AddError(FString::Printf(TEXT("Armoury walk stopped at step %d: %s"), Stage,
			                              *Player->GetPawn()->GetActorLocation().ToString()));
			return true;
		}
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Aim = [&](FVector Point) { Player->SetControlRotation((Point - Eye).Rotation()); };
		auto Walk = [&](double X, double Y) {
			FVector Offset(X - Eye.X, Y - Eye.Y, 0);
			const bool Walking = Offset.Size2D() > 12;
			if (Walking)
				Player->SetControlRotation(Offset.Rotation());
			SendVaultKey(Player, EKeys::W, Walking);
			return !Walking;
		};
		auto Tap = [&](FKey Key) {
			SendVaultKey(Player, Key, true);
			SendVaultKey(Player, Key, false);
		};
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureArmoury")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		auto Swinging = [&]() {
			const auto* Foe = HUD->FocusedFoe();
			const auto* Sentinel = Foe ? Cast<AVaultSentinel>(Foe->GetOwner()) : nullptr;
			return Sentinel && Sentinel->Downswing() > 0;
		};
		switch (Stage)
		{
		case 0:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureArmoury")))
			{
				UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 5);
				Next = Now + 4;
			}
			else
				Next = Now + .2;
			Aim({3900, 1130, 84});
			++Stage;
			break;
		case 1:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureArmoury")))
				UAudioMixerBlueprintLibrary::StopRecordingOutput(World, EAudioRecordingExportType::WavFile,
				                                                 TEXT("ArmouryEntrance"), TEXT(""));
			if (!Test.TestEqual(TEXT("Sunbrand on the entrance bench"), HUD->InteractionPrompt(),
			                    FString(TEXT("[E] Take Sunbrand"))))
				return true;
			Tap(EKeys::E);
			++Stage;
			break;
		case 2:
			Tap(EKeys::R);
			++Stage;
			break;
		case 3:
			if (Walk(4000, 1730))
				++Stage;
			break;
		case 4:
			if (Walk(5090, 1755))
				++Stage;
			break;
		case 5:
			Aim({5090, 1940, 85});
			SendVaultKey(Player, EKeys::W, true);
			Next = Now + .25;
			++Stage;
			break;
		case 6:
			SendVaultKey(Player, EKeys::W, false);
			Tap(EKeys::E);
			if (!Test.TestTrue(TEXT("After an entrance retry the portcullis still blocks the rack"),
			                   Eye.Y < 1800 &&
			                       HUD->InteractionPrompt().Contains(TEXT("Defeat the Oathbound sentinel"))))
				return true;
			++Stage;
			break;
		case 7:
			if (Walk(5000, 1620))
			{
				Take.Begin(TEXT("Sentinel"), 5);
				Aim({4770, 1620, 133});
				Next = Now + .4;
				++Stage;
			}
			break;
		case 8:
			Capture(TEXT("SentinelGuard.png"));
			Tap(EKeys::LeftMouseButton);
			Next = Now + .3;
			++Stage;
			break;
		case 9:
			if (!Test.TestTrue(TEXT("Sunbrand rings against the raised shield"),
			                   HUD->CombatPrompt().Contains(TEXT("Shield held"))))
				return true;
			++Stage;
			break;
		case 10:
			// Stay outside mace reach. The deflected cut must bring the sentinel to us.
			if (!Swinging())
				break;
			if (Openings == 2)
			{
				Take.Begin(TEXT("Portcullis"), 4);
				if (FParse::Param(FCommandLine::Get(), TEXT("CaptureArmoury")))
					UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 5);
			}
			Tap(EKeys::RightMouseButton);
			++Stage;
			break;
		case 11:
			if (HUD->CombatPrompt() == TEXT("Blocked"))
			{
				Tap(EKeys::LeftMouseButton);
				Next = Now + .32;
				++Stage;
			}
			break;
		case 12:
			if (!Test.TestTrue(TEXT("Sunbrand lands during heavy recovery"),
			                   HUD->CombatPrompt().Contains(TEXT("Hit"))))
				return true;
			if (Openings == 0)
				Capture(TEXT("SentinelRecovery.png"));
			if (++Openings < 3)
			{
				Stage = 10;
			}
			else
			{
				Test.TestTrue(TEXT("Third riposte defeats the sentinel"),
				              HUD->CombatPrompt().EndsWith(TEXT("   0 health")));
				Test.TestEqual(TEXT("Blocking the heavy swings keeps the player unwounded"),
				               HUD->Resources().Health, 100);
				TurnStart = Now;
				++Stage;
			}
			break;
		case 13: {
			const double Elapsed = Now - TurnStart;
			const FRotator Target = (FVector(5150, 1812, 110) - Eye).Rotation();
			Player->SetControlRotation(FMath::RInterpConstantTo(Look, Target, World->GetDeltaSeconds(), 375));
			if (Elapsed > .58)
			{
				Tap(EKeys::E);
				++Stage;
			}
			break;
		}
		case 14:
			if (Now - TurnStart < 1.45)
			{
				Walk(5150, 1865);
				if (Now - TurnStart < 1.1)
					Tap(EKeys::E);
				break;
			}
			if (!Test.TestTrue(TEXT("The rising iron still stops a standing player at the sill"),
			                   Eye.Y > 1730 && Eye.Y < 1800))
				return true;
			++Stage;
			break;
		case 15:
			if (Walk(5150, 1865))
			{
				Test.TestTrue(TEXT("Repeated use cannot restart the lift"), Now - TurnStart < 2.65);
				Aim({5090, 1940, 85});
				Next = Now + 1.5;
				++Stage;
			}
			break;
		case 16:
			if (Walk(5150, 1695))
			{
				if (FParse::Param(FCommandLine::Get(), TEXT("CaptureArmoury")))
					UAudioMixerBlueprintLibrary::StopRecordingOutput(
					    World, EAudioRecordingExportType::WavFile, TEXT("RackRelease"), TEXT(""));
				Tap(EKeys::Tab);
				++Stage;
			}
			break;
		case 17:
			if (const auto Pack = HUD->MenuPage().Pack)
			{
				Test.TestTrue(TEXT("The pack shows the 40 XP reward"),
				              Pack->Progress.Contains(TEXT("40 / 100 XP")));
				Tap(EKeys::Tab);
				break;
			}
			if (Walk(4000, 1695))
				++Stage;
			break;
		case 18:
			if (Walk(5150, 1695))
				++Stage;
			break;
		case 19:
			if (Walk(5150, 1865))
			{
				Tap(EKeys::Tab);
				++Stage;
			}
			break;
		case 20: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Re-entry preserves rack access and a single reward"),
			              Pack && Pack->Progress.Contains(TEXT("40 / 100 XP")));
			Tap(EKeys::Tab);
			Aim({5090, 1940, 85});
			Next = Now + .2;
			++Stage;
			break;
		}
		case 21:
			if (!Test.TestEqual(TEXT("The unlocked rack offers the hand axe"), HUD->InteractionPrompt(),
			                    FString(TEXT("[E] Take Hand axe"))))
				return true;
			Tap(EKeys::E);
			++Stage;
			break;
		case 22:
			Aim({5190, 1940, 82});
			Next = Now + .2;
			++Stage;
			break;
		case 23:
			if (!Test.TestEqual(TEXT("The unlocked rack offers the round shield"), HUD->InteractionPrompt(),
			                    FString(TEXT("[E] Take Round shield"))))
				return true;
			Tap(EKeys::E);
			++Stage;
			break;
		case 24:
			Aim({5250, 1940, 85});
			Next = Now + .16;
			++Stage;
			break;
		case 25:
			if (!Test.TestEqual(TEXT("The sparring rack offers a dagger for the hand swap"),
			                    HUD->InteractionPrompt(), FString(TEXT("[E] Take Cistern dagger"))))
				return true;
			Tap(EKeys::E);
			++Stage;
			break;
		case 26:
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 27:
			Tap(EKeys::Down);
			Next = Now + .6;
			++Stage;
			break;
		case 28: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Inspect the axe portrait and compare stagger against equipped Sunbrand"),
			              Pack && Pack->Item == TEXT("Hand axe") && Pack->Portrait.Contains(TEXT("Axe")) &&
			                  Pack->Attribute.Contains(TEXT("3 stagger")) &&
			                  Pack->Comparison.Contains(TEXT("Sunbrand")) &&
			                  Pack->Comparison.Contains(TEXT("2 stagger")));
			Capture(TEXT("AxeComparison.png"));
			Next = Now + .15;
			++Stage;
			break;
		}
		case 29:
			if (HUD->MenuPage().Pack)
				Tap(EKeys::Tab);
			if (Walk(5150, 1740))
				++Stage;
			break;
		case 30:
			if (Walk(5440, 1760))
			{
				Aim({5640, 1760, 137});
				Next = Now + .2;
				++Stage;
			}
			break;
		case 31:
			Tap(EKeys::LeftMouseButton);
			Next = Now + .22;
			++Stage;
			break;
		case 32:
			if (!Test.TestTrue(TEXT("Fresh sentinel deflects Sunbrand before it swings"),
			                   HUD->CombatPrompt().Contains(TEXT("Shield held"))))
				return true;
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 33:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 34:
			Test.TestTrue(TEXT("Equipped axe starts stowed"), HUD->MenuPage().Body.Contains(TEXT("Stowed")));
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 35:
			Tap(EKeys::R);
			Next = Now + .72;
			++Stage;
			break;
		case 36:
			Capture(TEXT("AxeReady.png"));
			Tap(EKeys::LeftMouseButton);
			Next = Now + .20;
			++Stage;
			break;
		case 37:
			Test.TestTrue(TEXT("Axe is still winding up at Sunbrand contact time"),
			              HUD->CombatPrompt().IsEmpty());
			Next = Now + .24;
			++Stage;
			break;
		case 38:
			if (!Test.TestTrue(TEXT("Axe breaks the raised shield from the same position"),
			                   HUD->CombatPrompt().Contains(TEXT("Hit   34 health"))))
				return true;
			Next = Now + .09;
			++Stage;
			break;
		case 39:
			Capture(TEXT("AxeOpening.png"));
			Tap(EKeys::LeftMouseButton);
			Next = Now + .08;
			++Stage;
			break;
		case 40:
			Test.TestTrue(TEXT("Axe is still recovering when Sunbrand could swing again"),
			              HUD->CombatPrompt().Contains(TEXT("Hit   34 health")));
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 41:
			Tap(EKeys::Up);
			++Stage;
			break;
		case 42:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 43:
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 44:
			Tap(EKeys::R);
			Next = Now + .68;
			++Stage;
			break;
		case 45:
			Tap(EKeys::LeftMouseButton);
			Next = Now + .24;
			++Stage;
			break;
		case 46:
			if (!Test.TestTrue(TEXT("Sunbrand lands through the opening created by the axe"),
			                   HUD->CombatPrompt().Contains(TEXT("Hit   14 health"))))
				return true;
			++Stage;
			break;
		case 47:
			// Withdraw past the rack before changing equipment in the live pack.
			if (!Walk(4950, 1760))
				break;
			Tap(EKeys::Tab);
			Tap(EKeys::Down);
			++Stage;
			break;
		case 48:
			Tap(EKeys::Down);
			++Stage;
			break;
		case 49:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 50: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Equip the round shield beside drawn Sunbrand"),
			              Pack && Pack->Item == TEXT("Round shield") && Pack->MainHand == TEXT("Sunbrand") &&
			                  Pack->OffHand == TEXT("Round shield") &&
			                  Pack->Portrait.Contains(TEXT("RoundShield")) &&
			                  Pack->Action == TEXT("Unequip") && Pack->Attribute.Contains(TEXT("450 ms")) &&
			                  Pack->Comparison.Contains(TEXT("300 ms")) &&
			                  HUD->MenuPage().Body.Contains(TEXT("400 ms")));
			Capture(TEXT("RoundShieldPack.png"));
			Next = Now + .18;
			++Stage;
			break;
		}
		case 51:
			Tap(EKeys::Down);
			++Stage;
			break;
		case 52:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 53: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("The dagger swap preserves the shield"),
			              Pack && Pack->MainHand == TEXT("Cistern dagger") &&
			                  Pack->OffHand == TEXT("Round shield"));
			Tap(EKeys::Up);
			++Stage;
			break;
		}
		case 54:
		case 55:
			Tap(EKeys::Up);
			++Stage;
			break;
		case 56:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 57: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Sunbrand swap keeps the shield equipped"),
			              Pack && Pack->MainHand == TEXT("Sunbrand") &&
			                  Pack->OffHand == TEXT("Round shield"));
			Tap(EKeys::Down);
			++Stage;
			break;
		}
		case 58:
			Tap(EKeys::Down);
			++Stage;
			break;
		case 59:
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 60:
			Tap(EKeys::R);
			Next = Now + 2;
			++Stage;
			break;
		case 61:
			if (Walk(5505, 1760))
			{
				Aim({5640, 1760, 145});
				if (!Swinging())
					break;
				Tap(EKeys::RightMouseButton);
				Next = Now + .15;
				++Stage;
			}
			break;
		case 62:
			Capture(TEXT("RoundShieldGuard.png"));
			++Stage;
			break;
		case 63:
			if (HUD->CombatPrompt() == TEXT("Blocked"))
			{
				if (!Test.TestEqual(TEXT("Shield stops the mace for six stamina"), HUD->Resources().Stamina,
				                    94.f))
					return true;
				Test.TestEqual(TEXT("Shield guards health"), HUD->Resources().Health, 100);
				Next = Now + .075;
				++Stage;
			}
			break;
		case 64:
			Capture(TEXT("RoundShieldRecoil.png"));
			Next = Now + .15;
			++Stage;
			break;
		case 65:
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 66:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 67: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Removing only the shield leaves Sunbrand ready"),
			              Pack && Pack->MainHand == TEXT("Sunbrand") && Pack->OffHand == TEXT("Empty"));
			Tap(EKeys::Tab);
			++Stage;
			break;
		}
		case 68:
			if (!Swinging())
				break;
			// Hold through the remaining blows, defeat and retry.
			SendVaultKey(Player, EKeys::RightMouseButton, true);
			++Stage;
			break;
		case 69:
			if (HUD->CombatPrompt() != TEXT("Blocked"))
				break;
			Test.TestEqual(TEXT("Sunbrand alone stops the same mace for fifteen stamina"),
			               HUD->Resources().Stamina, 85.f);
			Test.TestEqual(TEXT("The weapon block still guards health"), HUD->Resources().Health, 100);
			++Stage;
			break;
		case 70:
			if (HUD->Resources().Health != 0)
				break;
			if (!Test.TestTrue(TEXT("The practice landing offers a retry"),
			                   HUD->InteractionPrompt().Contains(TEXT("the sparring floor"))))
				return true;
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 71:
			Test.TestEqual(TEXT("Retry leaves no active guard or stale block"), HUD->CombatPrompt(),
			               FString(TEXT("Checkpoint restored")));
			SendVaultKey(Player, EKeys::RightMouseButton, false);
			Tap(EKeys::Tab);
			++Stage;
			break;
		default: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Retry restores both equipment slots and full resources"),
			              Pack && Pack->OffHand == TEXT("Round shield") &&
			                  Pack->MainHand == TEXT("Sunbrand") && HUD->Resources().Health == 100 &&
			                  HUD->Resources().Stamina == 100);
			return true;
		}
		}
		return false;
	}

private:
	FVaultTake Take;
	FAutomationTestBase& Test;
	int32 Stage = 0;
	double TurnStart = 0;
	double Deadline = 0;
	int32 Openings = 0;
	double Next = .5;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSentinelTest, "HollowVault.Sentinel",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSentinelTest::RunTest(const FString&)
{
	VaultWalk::QueueArmouryRetry(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FArmouryFight(*this));
	VaultWalk::QueueGuardPairs(*this);
	return true;
}
#endif
