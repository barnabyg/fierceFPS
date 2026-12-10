#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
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
class FCollectSupplies final : public IAutomationLatentCommand
{
public:
	explicit FCollectSupplies(FAutomationTestBase& InTest) : Test(InTest)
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
		const auto Page = HUD->MenuPage();
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Aim = [&](FVector Point) { Player->SetControlRotation((Point - Eye).Rotation()); };
		auto Mouse = [&]() {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, EKeys::MouseX, 60.f,
			                                    World->DeltaTimeSeconds, 1, FPlatformTime::Cycles64()));
		};
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureInventory")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		const FString Prompt = HUD->InteractionPrompt();
		Test.AddInfo(FString::Printf(TEXT("Stage %d eye %s prompt '%s' body '%s'"), Stage, *Eye.ToString(),
		                             *Prompt, *Page.Body));
		switch (Stage++)
		{
		case 0:
			Tap(EKeys::Tab);
			break;
		case 1:
			Test.TestEqual(TEXT("Tab opens inventory"), Page.Title, FString(TEXT("Inventory")));
			Test.TestTrue(TEXT("Empty pack explains itself"),
			              Page.Rows.IsEmpty() && Page.Body.Contains(TEXT("empty")));
			Tap(EKeys::Down);
			Tap(EKeys::E);
			Tap(EKeys::Escape);
			break;
		case 2:
			Test.TestTrue(TEXT("Escape dismisses"), Page.Title.IsEmpty());
			Key(EKeys::W, true);
			Next += 2.04;
			break;
		case 3:
			Key(EKeys::W, false);
			Key(EKeys::A, true);
			Next += .27;
			break;
		case 4:
			Key(EKeys::A, false);
			break;
		case 5:
			Aim({572, -220, 81});
			Next += .8;
			break;
		case 6:
			Test.TestEqual(TEXT("Journal in reach"), Prompt, FString(TEXT("[E] Take Field journal")));
			Capture(TEXT("Supplies.png"));
			break;
		case 7:
			Tap(EKeys::Tab);
			break;
		case 8:
			Start = Eye;
			Facing = Look;
			Test.TestTrue(TEXT("Menu hides prompt"), Prompt.IsEmpty());
			Key(EKeys::W, true);
			Mouse();
			Tap(EKeys::SpaceBar);
			Tap(EKeys::E);
			break;
		case 9:
			Test.TestTrue(TEXT("Menu blocks movement and look"),
			              Eye.Equals(Start, 1) && Look.Equals(Facing, .1));
			Key(EKeys::W, false);
			Tap(EKeys::Escape);
			break;
		case 10:
			Test.TestTrue(TEXT("Journal still available"), Prompt.Contains(TEXT("Field journal")));
			Tap(EKeys::E);
			break;
		case 11:
			Test.TestTrue(TEXT("Taken journal disappears"), Prompt.IsEmpty());
			Tap(EKeys::E);
			break;
		case 12:
			Tap(EKeys::Tab);
			break;
		case 13:
			Test.TestTrue(TEXT("Repeated use collected one readable journal"),
			              Page.Rows.Num() == 1 && Page.Rows[0] == TEXT("Field journal   x1") &&
			                  Page.Body.Contains(TEXT("mural")));
			Tap(EKeys::Escape);
			break;
		case 14:
			Aim({629, -220, 86});
			break;
		case 15:
			Test.TestTrue(TEXT("Tonic in reach"), Prompt.Contains(TEXT("Rowan tonic")));
			Tap(EKeys::E);
			break;
		case 16:
			Aim({610, -254, 81});
			break;
		case 17:
			Test.TestTrue(TEXT("Sword in reach"), Prompt.Contains(TEXT("Sunbrand")));
			Tap(EKeys::E);
			break;
		case 18:
			Tap(EKeys::Tab);
			break;
		case 19:
			Test.TestEqual(TEXT("Three distinct pickups"), Page.Rows.Num(), 3);
			Capture(TEXT("Inventory.png"));
			break;
		case 20:
			Tap(EKeys::Down);
			break;
		case 21:
			Test.TestTrue(TEXT("Inspect tonic"), Page.Selected == 1 && Page.Rows.IsValidIndex(1) &&
			                                         Page.Rows[1] == TEXT("Rowan tonic   x1") &&
			                                         Page.Body.Contains(TEXT("berries")));
			Tap(EKeys::Down);
			break;
		case 22:
			Test.TestTrue(TEXT("Inspect sword"), Page.Selected == 2 && Page.Rows.IsValidIndex(2) &&
			                                         Page.Rows[2] == TEXT("Sunbrand   x1") &&
			                                         Page.Body.Contains(TEXT("silvered")));
			Tap(EKeys::Up);
			break;
		case 23:
			Test.TestEqual(TEXT("Up selects previous item"), Page.Selected, 1);
			Tap(EKeys::Tab);
			break;
		case 24:
			Test.TestTrue(TEXT("Tab dismisses"), Page.Title.IsEmpty());
			Start = Eye;
			Facing = Look;
			Mouse();
			Key(EKeys::S, true);
			Next += .3;
			break;
		default:
			Key(EKeys::S, false);
			Test.TestTrue(TEXT("Movement resumes"), FVector::Dist(Eye, Start) > 30);
			Test.TestTrue(TEXT("Look resumes"), !Facing.Equals(Look, .1));
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	FVector Start = FVector::ZeroVector;
	FRotator Facing = FRotator::ZeroRotator;
	int Stage = 0;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryTest, "HollowVault.Inventory",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FInventoryTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FCollectSupplies(*this));
	return true;
}
#endif
