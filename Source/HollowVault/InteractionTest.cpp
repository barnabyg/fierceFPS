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
class FUseDoors final : public IAutomationLatentCommand
{
public:
	explicit FUseDoors(FAutomationTestBase& InTest) : Test(InTest)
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
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Wait = [this, World](double Seconds) { Next = World->GetTimeSeconds() + Seconds; };
		const FString Prompt = HUD->InteractionPrompt();
		Test.AddInfo(FString::Printf(TEXT("Stage %d eye %s prompt '%s'"), Stage, *Eye.ToString(), *Prompt));
		auto Use = [&]() {
			Key(EKeys::E, true);
			Key(EKeys::E, false);
		};
		auto Face = [Player](double Yaw) { Player->SetControlRotation(FRotator(0, Yaw, 0)); };
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureInteractions")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		switch (Stage++)
		{
		case 0:
			Test.TestTrue(TEXT("Distant door has no prompt"), Prompt.IsEmpty());
			Use();
			Key(EKeys::W, true);
			Wait(.61);
			break;
		case 1:
			Key(EKeys::W, false);
			Face(-26);
			Wait(.1);
			break;
		case 2:
			Test.TestTrue(TEXT("Screen hides reachable door"), Prompt.IsEmpty());
			Use();
			Face(0);
			Wait(.1);
			break;
		case 3:
			Test.TestEqual(TEXT("Blocked and distant presses did nothing"), Prompt,
			               FString(TEXT("[E] Open door")));
			Capture(TEXT("Door.png"));
			Wait(.1);
			break;
		case 4:
			Face(180);
			Wait(.05);
			break;
		case 5:
			Test.TestTrue(TEXT("Looking away clears prompt"), Prompt.IsEmpty());
			Face(0);
			Key(EKeys::W, true);
			Wait(.8);
			break;
		case 6:
			Key(EKeys::W, false);
			Test.TestEqual(TEXT("Nearest door wins when both are in reach"), Prompt,
			               FString(TEXT("[E] Open door")));
			Test.TestTrue(TEXT("Closed door stops walking"), Eye.X > 240 && Eye.X < 270);
			Use();
			Wait(.2);
			break;
		case 7:
			Test.TestTrue(TEXT("Moving door no longer offers use"), Prompt.IsEmpty());
			Use();
			Wait(.22);
			break;
		case 8:
			Capture(TEXT("Rising.png"));
			Wait(.8);
			break;
		case 9:
			Capture(TEXT("Locked.png"));
			Key(EKeys::W, true);
			Wait(1.2);
			break;
		case 10:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Passed first door and stopped at second"), Eye.X > 375 && Eye.X < 400);
			Test.TestEqual(TEXT("Locked door explains what to do"), Prompt,
			               FString(TEXT("Locked - use the wall switch")));
			Use();
			Key(EKeys::W, true);
			Wait(.55);
			break;
		case 11:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Using a locked door leaves it solid"), Eye.X < 400);
			Face(90);
			Wait(.1);
			break;
		case 12:
			Test.TestEqual(TEXT("Wall switch can release the lock"), Prompt,
			               FString(TEXT("[E] Unlock door")));
			Use();
			Wait(.1);
			break;
		case 13:
			Test.TestTrue(TEXT("Spent switch clears its prompt"), Prompt.IsEmpty());
			Face(0);
			Wait(.1);
			break;
		case 14:
			Test.TestEqual(TEXT("Released door can now be opened"), Prompt, FString(TEXT("[E] Open door")));
			if (Retry == 0)
			{
				Stage = 16;
				break;
			}
			Use();
			Key(EKeys::W, true);
			Wait(2);
			break;
		case 15:
			Test.TestTrue(TEXT("Can pass the unlocked door"), Eye.X > 550);
			Key(EKeys::W, false);
			break;
		case 16:
		case 17:
		case 18:
		case 19:
			Key(EKeys::H, true);
			Key(EKeys::H, false);
			Wait(.1);
			break;
		case 20:
			Test.TestEqual(TEXT("Defeat at door checkpoint"), Prompt,
			               Retry == 0 ? FString(TEXT("[Enter] Retry from the switch"))
			                          : FString(TEXT("[Enter] Retry from the doorway")));
			Key(EKeys::Enter, true);
			Key(EKeys::Enter, false);
			Wait(.05);
			break;
		case 21:
			if (Retry++ == 0)
			{
				Test.TestEqual(TEXT("Retry restores the lock"), Prompt,
				               FString(TEXT("Locked - use the wall switch")));
				Face(90);
				Stage = 12;
			}
			else
			{
				Test.TestTrue(TEXT("The saved swing leaves the landing clear"),
				              Eye.X > 574 && Eye.X < 576 && FMath::Abs(Eye.Y - 45) < 1);
				Face(180);
			}
			Wait(.05);
			break;
		case 22:
			Test.TestTrue(TEXT("Restored swing is still underway"), Prompt.IsEmpty());
			Wait(.5);
			break;
		case 23:
			Test.TestEqual(TEXT("Restored swing completes from the saved angle"), Prompt,
			               FString(TEXT("[E] Close door")));
			Key(EKeys::W, true);
			Wait(2);
			break;
		default:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Both doors stay open for return"), Eye.X < 180);
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	int Stage = 0;
	int Retry = 0;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInteractionTest, "HollowVault.Interaction",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FInteractionTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FUseDoors(*this));
	return true;
}
#endif
