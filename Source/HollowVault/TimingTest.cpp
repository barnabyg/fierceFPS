#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "VaultVitality.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "VaultTestInput.h"
#include "Misc/App.h"
#include "Misc/AutomationTest.h"

namespace
{
class FGuardTimingRun final : public IAutomationLatentCommand
{
public:
	FGuardTimingRun(FAutomationTestBase& InTest, bool bCheckBoundaries)
	    : Test(InTest), Boundaries(bCheckBoundaries)
	{
	}
	~FGuardTimingRun() override
	{
		FApp::SetFixedDeltaTime(OriginalStep);
	}

	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn() || World->GetRealTimeSeconds() > 180)
		{
			Test.AddError(FString::Printf(TEXT("Guard drill stalled at step %d"), Stage));
			return true;
		}
		const double Now = World->GetTimeSeconds();
		if (Now + .000001 < Next)
			return false;
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		auto Aim = [&](FVector Point) {
			FVector Eye;
			FRotator Look;
			Player->GetPlayerViewPoint(Eye, Look);
			Player->SetControlRotation((Point - Eye).Rotation());
		};
		const auto Bars = HUD->Resources();
		const FString Prompt = HUD->CombatPrompt();
		const double Frame = World->GetDeltaSeconds();
		const double Window = Shield ? .45 : .30;
		const double Lead = Boundaries ? Window - (AtExpiry ? 0 : Frame) : .35;
		const bool Caught = Boundaries ? !AtExpiry : Shield;
		Next = 0;
		switch (Stage++)
		{
		case 0:
			Aim({70, -103, 81});
			break;
		case 1:
			Tap(EKeys::E);
			break;
		case 2:
			Aim({70, 120, 81});
			break;
		case 3:
			if (!Test.TestEqual(TEXT("The practice room offers a shield"), HUD->InteractionPrompt(),
			                    FString(TEXT("[E] Take Round shield"))))
				return true;
			Tap(EKeys::E);
			break;
		case 4:
			Tap(EKeys::R);
			Player->SetControlRotation(FRotator::ZeroRotator);
			Next = Now + 1;
			break;
		case 5:
			Test.TestTrue(TEXT("The requested simulation rate is active"),
			              FMath::IsNearlyEqual(World->GetDeltaSeconds(), 1.f / Rate));
			Test.TestTrue(TEXT("The stone teaches a timed tap"),
			              HUD->InteractionPrompt().Contains(TEXT("Right click")));
			Tap(EKeys::E);
			break;
		case 6:
			Test.TestEqual(TEXT("The stone is charging"), HUD->InteractionPrompt(),
			               FString(TEXT("Right click at the flash")));
			Test.TestTrue(TEXT("Practice leaves the stone intact"),
			              HUD->FocusedFoe() && HUD->FocusedFoe()->Health == 100);
			// The echo follows the call by 950 ms. Submit the press one frame before processing.
			Test.AddInfo(FString::Printf(TEXT("%s at %d Hz, %.3f ms before impact"),
			                             Shield ? TEXT("Shield") : TEXT("Weapon"), Rate, Lead * 1000));
			Next = Now + .95 - Lead - Frame;
			break;
		case 7:
			Key(EKeys::RightMouseButton, true);
			Next = Now + Lead;
			break;
		case 8:
			Test.TestEqual(TEXT("Guard just before contact"), Prompt,
			               FString(Boundaries || Shield ? TEXT("Blocking") : TEXT("Guard expired")));
			Test.TestEqual(TEXT("Raising guard spends nothing"), Bars.Stamina, 100.f);
			break;
		case 9:
			Key(EKeys::RightMouseButton, false);
			Test.TestEqual(TEXT("Impact feedback"), Prompt,
			               FString(Caught ? TEXT("Blocked") : TEXT("Too early")));
			if (!Caught)
				Health -= 20;
			Test.TestEqual(TEXT("Only a miss costs health"), Bars.Health, Health);
			Test.TestEqual(TEXT("Only success costs stamina"), Bars.Stamina,
			               Caught ? (Shield ? 94.f : 85.f) : 100.f);
			if (Boundaries && !AtExpiry)
			{
				AtExpiry = true;
				Next = Now + 2;
				Stage = 5;
				break;
			}
			AtExpiry = false;
			if (Shield)
			{
				if (Rate == 120)
				{
					if (Boundaries)
						return true;
					Stage = 13;
					Next = Now + .4 - World->GetDeltaSeconds();
					break;
				}
				Rate = 120;
				FApp::SetFixedDeltaTime(1. / Rate);
			}
			Tap(EKeys::Tab);
			break;
		case 10:
			if (HUD->MenuPage().Pack && HUD->MenuPage().Pack->Item != TEXT("Round shield"))
				Tap(EKeys::Down);
			break;
		case 11:
			Tap(EKeys::Enter);
			break;
		case 12:
			Shield = !Shield;
			Test.TestTrue(TEXT("Shield swap keeps weapon drawn"),
			              HUD->MenuPage().Pack && HUD->MenuPage().Pack->OffHand ==
			                                          (Shield ? TEXT("Round shield") : TEXT("Empty")));
			Tap(EKeys::Tab);
			Next = Now + 2;
			Stage = 5;
			break;
		case 13:
			Tap(EKeys::RightMouseButton);
			break;
		case 14:
			Test.TestEqual(TEXT("Fresh tap exactly at the end of recovery"), Prompt,
			               FString(TEXT("Blocking")));
			Tap(EKeys::Escape);
			PauseEnd = World->GetRealTimeSeconds() + 1;
			break;
		case 15:
			if (World->GetRealTimeSeconds() < PauseEnd)
			{
				--Stage;
				break;
			}
			Test.TestEqual(TEXT("Paused during guard"), HUD->MenuPage().Title, FString(TEXT("Paused")));
			Tap(EKeys::Escape);
			break;
		case 16:
			Test.TestEqual(TEXT("A paused second does not expire the shield"), Prompt,
			               FString(TEXT("Blocking")));
			Tap(EKeys::Tab);
			break;
		case 17:
			Tap(EKeys::Enter);
			break;
		case 18:
			Tap(EKeys::Tab);
			break;
		case 19:
			Key(EKeys::RightMouseButton, true);
			break;
		case 20:
			Test.TestTrue(TEXT("The pack and a shield swap interrupt guard without skipping recovery"),
			              Prompt.IsEmpty());
			Next = Now + 1;
			break;
		case 21:
			Test.TestTrue(TEXT("A held recovery press never rearms"), Prompt.IsEmpty());
			Key(EKeys::RightMouseButton, false);
			break;
		case 22:
			Key(EKeys::RightMouseButton, true);
			break;
		case 23:
			Test.TestEqual(TEXT("Fresh press after recovery"), Prompt, FString(TEXT("Blocking")));
			Tap(EKeys::R);
			break;
		case 24:
			Tap(EKeys::R);
			break;
		case 25:
			Test.TestTrue(TEXT("Stowing clears the guard"), Prompt.IsEmpty());
			Key(EKeys::RightMouseButton, false);
			Next = Now + 1;
			break;
		case 26:
			Tap(EKeys::LeftMouseButton);
			break;
		case 27:
			Key(EKeys::RightMouseButton, true);
			Next = Now + .5;
			break;
		case 28:
			Key(EKeys::RightMouseButton, false);
			Test.TestNotEqual(TEXT("Press during a committed strike cannot arm after it"), Prompt,
			                  FString(TEXT("Blocking")));
			// That strike set the echo in motion.
			Next = Now + 1;
			break;
		case 29:
			Test.TestEqual(TEXT("An unguarded echo lands"), Bars.Health, 40);
			Tap(EKeys::RightMouseButton);
			break;
		case 30:
			Test.TestEqual(TEXT("A late tap cannot undo the hit"), Bars.Health, 40);
			Tap(EKeys::Tab);
			break;
		case 31:
			Tap(EKeys::Enter);
			break;
		case 32:
			Tap(EKeys::Tab);
			Next = Now + 2;
			break;
		case 33:
			Tap(EKeys::E);
			Next = Now + .50;
			break;
		case 34:
			Tap(EKeys::RightMouseButton);
			Next = Now + .20;
			break;
		case 35:
			Tap(EKeys::RightMouseButton);
			Next = Now + .25;
			break;
		case 36:
			Test.TestEqual(TEXT("Shield protects through the frame before expiry"), Prompt,
			               FString(TEXT("Blocking")));
			break;
		case 37:
			Test.TestTrue(TEXT("Contact at exactly 450 ms misses the shield"),
			              Prompt == TEXT("Too early") && Bars.Health == 20 && Bars.Stamina == 100);
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	const double OriginalStep = FApp::GetFixedDeltaTime();
	int Stage = 0, Rate = 60, Health = 100;
	const bool Boundaries;
	bool Shield = false, AtExpiry = false;
	double Next = 0, PauseEnd = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGuardTimingTest, "HollowVault.Timing",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FGuardTimingTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FGuardTimingRun(*this, false));
	return true;
}
// Start with full health so the fourth exact-expiry hit still has visible combat feedback.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGuardEdgesTest, "HollowVault.GuardEdges",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FGuardEdgesTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FGuardTimingRun(*this, true));
	return true;
}
#endif
