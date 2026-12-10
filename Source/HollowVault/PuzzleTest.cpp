#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "VaultHUD.h"

namespace
{
enum class EStep
{
	X,
	Y,
	Wait,
	Use,
	Prompt,
	View,
	AimRight,
	WatchSeal,
	Capture,
	Blocked,
	Across,
	Camp
};
struct FStep
{
	EStep Action;
	double Value = 0;
	const TCHAR* Text = TEXT("");
};
using S = EStep;
const FStep Walk[] = {{S::X, 1470},
                      {S::Use},
                      {S::Wait, 1.2},
                      {S::X, 1880},
                      {S::View, 12},
                      {S::Capture, 0, TEXT("Chamber.png")},
                      {S::View},
                      {S::X, 2270},
                      {S::Prompt, 0, TEXT("[E] Turn stone - Waves")},
                      // Cycle through a full revolution and retry. Two presses during one turn advance once.
                      {S::Use},
                      {S::Wait, .12},
                      {S::Use},
                      {S::Wait, .6},
                      {S::Prompt, 0, TEXT("[E] Turn stone - Peak")},
                      {S::Use},
                      {S::Wait, .5},
                      {S::Use},
                      {S::Wait, .5},
                      {S::Use},
                      {S::Wait, .5},
                      {S::Prompt, 0, TEXT("[E] Turn stone - Waves")},
                      {S::Y, -150},
                      {S::Prompt, 0, TEXT("[E] Turn stone - Peak")},
                      {S::Use},
                      {S::Wait, .55},
                      {S::Prompt, 0, TEXT("[E] Turn stone - Pine")},
                      {S::Y, 0},
                      {S::Use},
                      {S::Wait, .55},
                      {S::Use},
                      {S::Wait, .55},
                      {S::Use},
                      {S::Wait, .55},
                      {S::Prompt, 0, TEXT("[E] Turn stone - Sun")},
                      // Two correct marks must leave a solid seal.
                      {S::Y, 270},
                      {S::X, 2730},
                      {S::Y, 0},
                      {S::X, 2850},
                      {S::Prompt, 0, TEXT("Sealed - match the stones to the mural")},
                      {S::Use},
                      {S::Blocked},
                      {S::X, 2730},
                      {S::Y, 270},
                      {S::X, 2270},
                      {S::Y, 150},
                      {S::Prompt, 0, TEXT("[E] Turn stone - Sun")},
                      {S::Capture, 0, TEXT("TurningStone.png")},
                      {S::Y, 270},
                      {S::X, 2470},
                      {S::AimRight},
                      {S::Use},
                      {S::WatchSeal},
                      {S::Wait, .56},
                      {S::Capture, 0, TEXT("Lifting.png")},
                      {S::Wait, .4},
                      {S::Capture, 0, TEXT("Dust.png")},
                      {S::View},
                      {S::X, 2730},
                      {S::Y, 0},
                      {S::Capture, 0, TEXT("Passage.png")},
                      {S::X, 3100},
                      {S::Across},
                      // Return for missed supplies and cross again without another interaction.
                      {S::X, 2730},
                      {S::Y, 270},
                      {S::X, 2270},
                      {S::Y, 0},
                      {S::Prompt},
                      {S::X, 590},
                      {S::Y, -90},
                      {S::Camp},
                      {S::Prompt, 0, TEXT("[E] Take Field journal")},
                      {S::View},
                      {S::Y, 0},
                      {S::X, 2270},
                      {S::Y, 270},
                      {S::X, 2730},
                      {S::Y, 0},
                      {S::X, 3100},
                      {S::Across}};
class FWalkPuzzle final : public IAutomationLatentCommand
{
public:
	explicit FWalkPuzzle(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing player or HUD"));
			return true;
		}
		if (World->TimeSeconds < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Key = [Player](FKey Button, bool Down) {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, Button,
			                                    Down ? IE_Pressed : IE_Released, Down ? 1.f : 0.f, false,
			                                    FPlatformTime::Cycles64()));
		};
		auto Use = [&]() {
			Key(EKeys::E, true);
			Key(EKeys::E, false);
		};
		const FStep& Step = Walk[Stage];
		Next = World->TimeSeconds + .22;
		switch (Step.Action)
		{
		case S::X:
		case S::Y: {
			const bool Forward = Step.Action == S::X;
			const double Distance = Step.Value - (Forward ? Eye.X : Eye.Y);
			if (!Moving.IsValid())
			{
				Moving =
				    Forward ? (Distance > 0 ? EKeys::W : EKeys::S) : (Distance > 0 ? EKeys::D : EKeys::A);
				Deadline = World->TimeSeconds + 20;
				Key(Moving, true);
			}
			if (FMath::Abs(Distance) > 13)
			{
				if (World->TimeSeconds > Deadline)
				{
					Key(Moving, false);
					Test.AddError(FString::Printf(TEXT("Route stalled at step %d, eye %s, target %.0f"),
					                              Stage, *Eye.ToString(), Step.Value));
					return true;
				}
				Next = 0;
				return false;
			}
			Key(Moving, false);
			Moving = FKey();
			break;
		}
		case S::Wait:
			Next = World->TimeSeconds + Step.Value;
			break;
		case S::Use:
			Use();
			Next = World->TimeSeconds + .03;
			break;
		case S::Prompt:
			Test.TestEqual(*FString::Printf(TEXT("Prompt at step %d, eye %s"), Stage, *Eye.ToString()),
			               HUD->InteractionPrompt(), FString(Step.Text));
			break;
		case S::AimRight:
			Player->SetControlRotation((FVector(2430, 150, 148) - Eye).Rotation());
			break;
		case S::WatchSeal:
			Player->SetControlRotation((FVector(3000, 0, 213) - Eye).Rotation());
			break;
		case S::View:
			Player->SetControlRotation(FRotator(Step.Value, 0, 0));
			Next += .5;
			break;
		case S::Camp:
			Player->SetControlRotation((FVector(572, -220, 81) - Eye).Rotation());
			Next += .5;
			break;
		case S::Capture:
			if (FParse::Param(FCommandLine::Get(), TEXT("CapturePuzzle")))
				FScreenshotRequest::RequestScreenshot(Step.Text, false, false);
			break;
		case S::Blocked:
			if (!Moving.IsValid())
			{
				Moving = EKeys::W;
				Key(Moving, true);
				Next += 1;
				return false;
			}
			Key(Moving, false);
			Moving = FKey();
			Test.TestTrue(TEXT("Incorrect arrangement blocks passage"), Eye.X > 2870 && Eye.X < 3000);
			break;
		case S::Across:
			Test.TestTrue(TEXT("Walk through raised seal"), Eye.X > 3050 && Eye.Z > 140);
			break;
		}
		return ++Stage == UE_ARRAY_COUNT(Walk);
	}

private:
	FKey Moving;
	double Deadline = 0;
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleTest, "HollowVault.Puzzle",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FPuzzleTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkPuzzle(*this));
	return true;
}
#endif
