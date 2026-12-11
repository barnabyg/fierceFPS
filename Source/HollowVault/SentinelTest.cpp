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
			if (Walk(5150, 1695))
				++Stage;
			break;
		case 5:
			Aim({5150, 1800, 145});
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
		default: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Re-entry preserves rack access and a single reward"),
			              Pack && Pack->Progress.Contains(TEXT("40 / 100 XP")));
			return true;
		}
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
