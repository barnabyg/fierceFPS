#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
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
class FResourceRun final : public IAutomationLatentCommand
{
public:
	explicit FResourceRun(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn() || World->GetRealTimeSeconds() > 180)
		{
			Test.AddError(TEXT("Missing HUD or stalled resource drill"));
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
		const auto Page = HUD->MenuPage();
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureResource")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		switch (Stage++)
		{
		case 0:
			Tap(EKeys::Tab);
			break;
		case 1:
			Tap(EKeys::E);
			break;
		case 2:
			Test.TestTrue(TEXT("Two tonic doses show the value of a single dose"),
			              Page.Pack && Page.Pack->Appraisal == TEXT("8 marks each"));
			Test.TestTrue(TEXT("Full health explains refusal and preserves both doses"),
			              Page.Body.Contains(TEXT("full")) && Page.Rows.Num() == 1 &&
			                  Page.Rows[0].Contains(TEXT("x2")));
			Tap(EKeys::Escape);
			break;
		case 3:
			Tap(EKeys::H);
			Key(EKeys::LeftShift, true);
			break;
		case 4:
			Test.TestEqual(TEXT("Standing still costs nothing"), Bars.Stamina, 100.f);
			Key(EKeys::W, true);
			Next += 1.25;
			break;
		case 5:
			Test.TestTrue(TEXT("Running drains stamina"),
			              Bars.Stamina > 0 && Bars.Stamina < 100 &&
			                  Player->GetPawn()->GetVelocity().Size2D() > 500);
			Capture(TEXT("Running.png"));
			Next += 1.25;
			break;
		case 6:
			Test.TestEqual(TEXT("Exhaustion"), Bars.Stamina, 0.f);
			Key(EKeys::W, false);
			Key(EKeys::S, true);
			Next += .23;
			break;
		case 7:
			Test.TestTrue(TEXT("Exhausted movement slows to a walk"),
			              Player->GetPawn()->GetVelocity().Size2D() > 250 &&
			                  Player->GetPawn()->GetVelocity().Size2D() < 300);
			Key(EKeys::S, false);
			Key(EKeys::LeftShift, false);
			Next += 5;
			break;
		case 8:
			Test.TestEqual(TEXT("Recovery caps at full"), Bars.Stamina, 100.f);
			Key(EKeys::LeftShift, true);
			Key(EKeys::S, true);
			Next += .4;
			break;
		case 9:
			Test.TestTrue(TEXT("Recovered sprint works"),
			              Player->GetPawn()->GetVelocity().Size2D() > 500 && Bars.Stamina < 100);
			Key(EKeys::S, false);
			Key(EKeys::LeftShift, false);
			break;
		case 10:
			Test.TestEqual(TEXT("Damage shown"), Bars.Health, 70);
			Tap(EKeys::H);
			break;
		case 11:
			Tap(EKeys::Tab);
			break;
		case 12:
			Test.TestTrue(TEXT("Tonic offers use"),
			              Page.Help.Contains(FVaultBinding{TEXT("E / Enter"), TEXT("Drink")}));
			Capture(TEXT("Wounded.png"));
			Tap(EKeys::Right);
			break;
		case 13:
			Tap(EKeys::Enter);
			break;
		case 14:
			Test.TestTrue(TEXT("One dose partially heals"),
			              Bars.Health == 80 && Page.Rows.Num() == 1 && Page.Rows[0].Contains(TEXT("x1")));
			Tap(EKeys::E);
			break;
		case 15:
			Test.TestTrue(TEXT("Last filtered dose caps health and restores all items"),
			              Bars.Health == 100 && Page.Rows.IsEmpty() && Page.Pack &&
			                  Page.Pack->Filter == TEXT("All items"));
			Tap(EKeys::E);
			break;
		case 16:
			Test.TestTrue(TEXT("Repeated empty use harmless"),
			              Bars.Health == 100 && Page.Body.Contains(TEXT("empty")));
			Tap(EKeys::Escape);
			break;
		case 17: {
			// Return to the camp table and take Sunbrand after using the last tonic.
			const FVector Offset = FVector(610, -105, 0) - Player->GetPawn()->GetActorLocation();
			if (Offset.Size2D() > 12)
			{
				Player->SetControlRotation(Offset.GetSafeNormal2D().Rotation());
				Key(EKeys::W, true);
				Next = 0;
				--Stage;
				break;
			}
			Key(EKeys::W, false);
			FVector Eye;
			FRotator Look;
			Player->GetPlayerViewPoint(Eye, Look);
			Player->SetControlRotation((FVector(610, -254, 80) - Eye).Rotation());
			break;
		}
		case 18:
			if (!Test.TestEqual(TEXT("A weapon for the resource drill"), HUD->InteractionPrompt(),
			                    FString(TEXT("[E] Take Sunbrand"))))
				return true;
			Tap(EKeys::E);
			break;
		case 19:
			Tap(EKeys::R);
			Next += 1;
			break;
		case 20:
			Tap(EKeys::RightMouseButton);
			Tap(EKeys::H);
			break;
		case 21:
			Test.TestTrue(TEXT("A blow on the press frame costs fifteen stamina and no health"),
			              Bars.Health == 100 && Bars.Stamina == 85 && HUD->CombatPrompt() == TEXT("Blocked"));
			Key(EKeys::RightMouseButton, true);
			Tap(EKeys::H);
			Next += .22;
			break;
		case 22:
			Test.TestTrue(TEXT("A second blow lands and a recovery press does not queue"),
			              Bars.Health == 70 && Bars.Stamina == 85 && HUD->CombatPrompt() == TEXT("Wounded"));
			Key(EKeys::RightMouseButton, false);
			Next += 1.5;
			break;
		case 23:
			Tap(EKeys::RightMouseButton);
			Next += .15 - World->GetDeltaSeconds();
			break;
		case 24:
			Tap(EKeys::H);
			Next += 2;
			break;
		case 25:
			Test.TestEqual(TEXT("Last frame before expiry is protected"), Bars.Health, 70);
			Key(EKeys::RightMouseButton, true);
			Next = World->GetTimeSeconds() + .35;
			break;
		case 26:
			Test.TestEqual(TEXT("The weapon guard has expired"), HUD->CombatPrompt(),
			               FString(TEXT("Guard expired")));
			Tap(EKeys::Tab);
			Next = 0;
			break;
		case 27:
			Test.TestTrue(TEXT("The pack opened during recovery"), Page.Pack.IsSet());
			Tap(EKeys::Tab);
			Next = World->GetTimeSeconds() + .15 - World->GetDeltaSeconds();
			break;
		case 28:
			Tap(EKeys::H);
			break;
		case 29:
			Test.TestEqual(TEXT("A hit at 500 ms after closing the pack"), HUD->CombatPrompt(),
			               FString(TEXT("Too early")));
			Test.TestTrue(TEXT("An expired guard costs health, no stamina"),
			              Bars.Health == 40 && Bars.Stamina == 100);
			Key(EKeys::RightMouseButton, false);
			Player->SetControlRotation(FRotator(30, 180, 0));
			break;
		case 30:
		case 31:
		case 32:
		case 33:
		case 34:
			Tap(EKeys::LeftMouseButton);
			Next += .35;
			break;
		case 35:
			Test.TestTrue(TEXT("Practice cuts exhaust the player"), Bars.bExhausted && Bars.Stamina == 0);
			Tap(EKeys::RightMouseButton);
			Tap(EKeys::H);
			Next = 0;
			break;
		case 36:
			Test.TestTrue(TEXT("Exhaustion allows full damage and is distinct from a timing miss"),
			              Bars.Health == 10 && Bars.Stamina == 0 &&
			                  HUD->CombatPrompt() == TEXT("Guard exhausted"));
			Tap(EKeys::H);
			break;
		case 37:
			Test.TestEqual(TEXT("Health bottoms out"), Bars.Health, 0);
			Test.TestEqual(TEXT("Defeat replaces prompt"), HUD->InteractionPrompt(),
			               FString(TEXT("You have fallen")));
			Tap(EKeys::Tab);
			Key(EKeys::W, true);
			Start = Player->GetPawn()->GetActorLocation();
			break;
		default:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Defeat blocks movement and pack"),
			              Start.Equals(Player->GetPawn()->GetActorLocation(), 1) &&
			                  HUD->MenuPage().Title.IsEmpty());
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
	FVector Start = FVector::ZeroVector;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FResourceTest, "HollowVault.Resource",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FResourceTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FResourceRun(*this));
	return true;
}
#endif
