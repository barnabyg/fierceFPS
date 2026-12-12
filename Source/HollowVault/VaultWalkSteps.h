#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "CoreMinimal.h"

class FAutomationTestBase;
namespace VaultWalk
{
enum class EStep
{
	X,
	ForwardToX,
	JumpAtX,
	Y,
	Wait,
	Use,
	Prompt,
	Portrait,
	ViewRestored,
	View,
	AimRight,
	Hand,
	OffHand,
	SelectItem,
	MenuRow,
	ChooseRow,
	MissingRow,
	Appraisal,
	Purse,
	ItemCategory,
	MissingItem,
	NoDraught,
	ExhaustOnBridge,
	WatchSeal,
	SealGap,
	Capture,
	Blocked,
	Across,
	Camp,
	Damage,
	Blade,
	Pack,
	Enter,
	Tonic,
	Drank,
	CheckPack,
	FirstItem,
	NextItem,
	Draw,
	Guard,
	EarlySwing,
	BlockedHit,
	Power,
	Release,
	Hit,
	Sprint,
	Walk,
	Spent,
	RecordLandingHealth,
	Restored,
	Speaker,
	Clue,
	Dismiss,
	ReadJournal,
	Pause,
	GateBlocked,
	BarBlocked,
	Turn,
	EyeHeight,
	Progress,
	RememberLevel,
	LevelNotice,
	HealthChoice,
	StaminaChoice,
	Maxima,
	FullHealth,
	FullStamina,
	FixtureWound,
	AimAt,
	HealthAtCover,
	Exposed,
	EarlySeedGuard,
	BlockSeed,
	WispFallen,
	TonicDoses,
	Doses,
	DrinkDraught,
	DrankDraught,
	BankedDraught,
	RememberHealth,
	StillSafe,
	Sidestep,
	StopSidestep,
	Fight,
	BridgeParty,
	ReadText,
	AwaitRetry
};
struct FStep
{
	EStep Action;
	double Value = 0;
	const TCHAR* Text = TEXT("");
	FVector Target = FVector::ZeroVector;
	const TCHAR* BeginTake = nullptr;
};
// Steps must outlive the latent command (use static storage).
void QueueSteps(FAutomationTestBase& Test, TConstArrayView<FStep> Steps);
// From camp, take the free tonic and Sunbrand, solve the mural and defeat the hound.
void QueueCisternWithSupplies(FAutomationTestBase& Test);
// From Hollowmere through the hound to the middle of the Tollhouse entrance aisle, facing +X.
void QueueTollhouse(FAutomationTestBase& Test);
} // namespace VaultWalk
#endif
