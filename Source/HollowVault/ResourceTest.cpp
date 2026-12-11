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
		case 17:
		case 18:
		case 19:
		case 20:
			Tap(EKeys::H);
			break;
		case 21:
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
