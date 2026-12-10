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
		default:
			Test.TestTrue(TEXT("Escape dismisses"), Page.Title.IsEmpty());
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
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryTest, "HollowVault.Inventory",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FInventoryTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FCollectSupplies(*this));
	return true;
}
#endif
