#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "AudioMixerBlueprintLibrary.h"
#include "VaultTestInput.h"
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
		const double Now = World->GetTimeSeconds();
		if (Now < Next)
			return false;
		if (Now > 100)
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
			Next = Now + .2;
			++Stage;
			break;
		case 6:
			if (!Test.TestTrue(TEXT("Steel grille guards the rack"),
			                   HUD->InteractionPrompt().Contains(TEXT("Bound to the sentinel"))))
				return true;
			++Stage;
			break;
		case 7:
			if (Walk(5000, 1620))
			{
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
			if (Walk(4910, 1620))
			{
				Aim({4770, 1620, 132});
				SendVaultKey(Player, EKeys::RightMouseButton, true);
				++Stage;
			}
			break;
		case 11:
			if (HUD->CombatPrompt() == TEXT("Blocked"))
			{
				SendVaultKey(Player, EKeys::RightMouseButton, false);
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
				SendVaultKey(Player, EKeys::RightMouseButton, true);
				Stage = 11;
			}
			else
			{
				Test.TestTrue(TEXT("Third riposte defeats the sentinel"),
				              HUD->CombatPrompt().EndsWith(TEXT("   0 health")));
				Test.TestEqual(TEXT("Blocking the heavy swings keeps the player unwounded"),
				               HUD->Resources().Health, 100);
				Tap(EKeys::Tab);
				++Stage;
			}
			break;
		case 13: {
			const auto Pack = HUD->MenuPage().Pack;
			if (!Test.TestTrue(TEXT("The pack shows the 40 XP reward"),
			                   Pack && Pack->Progress.Contains(TEXT("40 / 100 XP"))))
				return true;
			Tap(EKeys::Tab);
			++Stage;
			break;
		}
		case 14:
			if (Walk(5150, 1695))
				++Stage;
			break;
		case 15:
			if (Walk(5150, 1865))
				++Stage;
			break;
		case 16:
			if (Walk(5150, 1695))
				++Stage;
			break;
		case 17:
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
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 23:
			Tap(EKeys::Down);
			Next = Now + .6;
			++Stage;
			break;
		case 24: {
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
		case 25:
			if (HUD->MenuPage().Pack)
				Tap(EKeys::Tab);
			if (Walk(5150, 1740))
				++Stage;
			break;
		case 26:
			if (Walk(5440, 1760))
			{
				Aim({5640, 1760, 137});
				Next = Now + .2;
				++Stage;
			}
			break;
		case 27:
			Tap(EKeys::LeftMouseButton);
			Next = Now + .22;
			++Stage;
			break;
		case 28:
			if (!Test.TestTrue(TEXT("Fresh sentinel deflects Sunbrand before it swings"),
			                   HUD->CombatPrompt().Contains(TEXT("Shield held"))))
				return true;
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 29:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 30:
			Test.TestTrue(TEXT("Equipped axe starts stowed"), HUD->MenuPage().Body.Contains(TEXT("Stowed")));
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 31:
			Tap(EKeys::R);
			Next = Now + .72;
			++Stage;
			break;
		case 32:
			Capture(TEXT("AxeReady.png"));
			Tap(EKeys::LeftMouseButton);
			Next = Now + .20;
			++Stage;
			break;
		case 33:
			Test.TestTrue(TEXT("Axe is still winding up at Sunbrand contact time"),
			              HUD->CombatPrompt().IsEmpty());
			Next = Now + .24;
			++Stage;
			break;
		case 34:
			if (!Test.TestTrue(TEXT("Axe breaks the raised shield from the same position"),
			                   HUD->CombatPrompt().Contains(TEXT("Hit   34 health"))))
				return true;
			Next = Now + .09;
			++Stage;
			break;
		case 35:
			Capture(TEXT("AxeOpening.png"));
			Tap(EKeys::LeftMouseButton);
			Next = Now + .08;
			++Stage;
			break;
		case 36:
			Test.TestTrue(TEXT("Axe is still recovering when Sunbrand could swing again"),
			              HUD->CombatPrompt().Contains(TEXT("Hit   34 health")));
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 37:
			Tap(EKeys::Up);
			++Stage;
			break;
		case 38:
			Tap(EKeys::Enter);
			++Stage;
			break;
		case 39:
			Tap(EKeys::Tab);
			++Stage;
			break;
		case 40:
			Tap(EKeys::R);
			Next = Now + .68;
			++Stage;
			break;
		case 41:
			Tap(EKeys::LeftMouseButton);
			Next = Now + .24;
			++Stage;
			break;
		default:
			Test.TestTrue(TEXT("Sunbrand lands through the opening created by the axe"),
			              HUD->CombatPrompt().Contains(TEXT("Hit   14 health")));
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	int32 Stage = 0;
	int32 Openings = 0;
	double Next = .5;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSentinelTest, "HollowVault.Sentinel",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSentinelTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FArmouryFight(*this));
	return true;
}
#endif
