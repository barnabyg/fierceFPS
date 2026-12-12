#if WITH_DEV_AUTOMATION_TESTS
#include "VaultWalk.h"
#include "VaultSiltCrab.h"
#include "VaultInkMoth.h"
#include "VaultBellWarden.h"
#include "VaultTake.h"
#include "VaultHUD.h"
#include "VaultTestInput.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Misc/AutomationTest.h"

namespace
{
struct FAttackView
{
	FRotator Aim;
	bool Warning;
	bool Strike;
	bool Contact;
};

FAttackView Watch(const AVaultSiltCrab& Crab, FVector Eye, bool)
{
	const FVector Claw = Crab.GetActorLocation() + FVector(0, 20, 24);
	return {(Claw - Eye).Rotation(), Crab.PincerLift() == 1, Crab.PincerReach() >= .1f,
	        Crab.PincerReach() == 1};
}

FAttackView Watch(const AVaultInkMoth& Moth, FVector Eye, bool Second)
{
	// Follow the folded wings on the first dive. On the second watch the mark pull in underfoot.
	const double Spread = Moth.InkSpread();
	const FVector Enemy = Moth.GetActorLocation();
	const FRotator Aim = Second ? FRotator(-85, -80, 0) : (Enemy - Eye).Rotation();
	return {Aim, Spread >= 1.34, Spread > 0 && Spread < 1, Spread == 0 && Enemy.Z < 50};
}

FAttackView Watch(const AVaultBellWarden& Warden, FVector Eye, bool)
{
	// Look down the aisle, then follow the leading edge across the flags.
	const FVector Offset = Warden.GetActorLocation() - Eye;
	const double Gap = Offset.Size2D() - Warden.WaveRadius();
	FRotator Aim = Offset.Rotation();
	Aim.Pitch -= 50 * FMath::SmoothStep(0., 410., 480. - Gap);
	return {Aim, Gap > 0 && Gap < 350, Gap > 0 && Gap < 150, Gap <= 0};
}

template <typename TFoe> class FReadGuard final : public IAutomationLatentCommand
{
public:
	FReadGuard(FAutomationTestBase& InTest, const TCHAR* InName, int32 InDamage)
	    : Test(InTest), Name(InName), Damage(InDamage)
	{
	}
	bool Update() override
	{
		if (Test.HasAnyErrors())
			return true;
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* PC = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = PC ? Cast<AVaultHUD>(PC->GetHUD()) : nullptr;
		if (!HUD || !PC->GetPawn())
		{
			Test.AddError(TEXT("No player for the guard test"));
			return true;
		}
		const double Now = World->GetTimeSeconds();
		if (Start < 0)
		{
			Start = Now;
			Health = HUD->Resources().Health;
			Take.Begin(Name, 20);
			for (TActorIterator<TFoe> It(World); It; ++It)
				Foe = *It;
		}
		if (!Foe.IsValid() || Now - Start > 45)
		{
			SendVaultKey(PC, EKeys::RightMouseButton, false);
			Test.AddError(FString::Printf(TEXT("%s stalled at %d: %s"), Name, Step, *HUD->CombatPrompt()));
			return true;
		}
		FVector Eye;
		FRotator Look;
		PC->GetPlayerViewPoint(Eye, Look);
		Take.Sample(PC);
		const FAttackView View = Watch(*Foe.Get(), Eye, Step >= 2);
		PC->SetControlRotation(View.Aim);
		switch (Step)
		{
		case 0:
			if (!View.Warning)
				return false;
			SendVaultKey(PC, EKeys::RightMouseButton, true);
			break;
		case 1:
			if (HUD->Resources().Health == Health && HUD->CombatPrompt() != TEXT("Blocked"))
				return false;
			SendVaultKey(PC, EKeys::RightMouseButton, false);
			Test.TestEqual(TEXT("Holding from the warning expires before contact"), HUD->CombatPrompt(),
			               FString(TEXT("Too early")));
			Test.TestEqual(TEXT("An expired guard takes the full blow"), HUD->Resources().Health,
			               Health - Damage);
			Test.TestEqual(TEXT("Missing costs no stamina"), HUD->Resources().Stamina, 100.f);
			Test.TestTrue(TEXT("Damage arrives at visible contact"), View.Contact);
			break;
		case 2:
			if (!View.Warning)
				return false;
			break;
		case 3:
			if (!View.Strike && HUD->Resources().Health == Health - Damage)
				return false;
			if (!Test.TestTrue(TEXT("A visible strike precedes damage"), View.Strike && !View.Contact))
				return true;
			SendVaultKey(PC, EKeys::RightMouseButton, true);
			SendVaultKey(PC, EKeys::RightMouseButton, false);
			break;
		case 4:
			if (HUD->Resources().Health == Health - Damage && HUD->CombatPrompt() != TEXT("Blocked"))
				return false;
			Test.TestTrue(TEXT("Guard resolves on visible contact"), View.Contact);
			Test.TestEqual(TEXT("The strike gives time to block"), HUD->CombatPrompt(),
			               FString(TEXT("Blocked")));
			Test.TestEqual(TEXT("Catching the attack preserves health"), HUD->Resources().Health,
			               Health - Damage);
			Test.TestEqual(TEXT("One catch costs 15 stamina"), HUD->Resources().Stamina, 85.f);
			End = Now + .55;
			break;
		default:
			return Now >= End;
		}
		++Step;
		return false;
	}

private:
	FAutomationTestBase& Test;
	const TCHAR* Name;
	int32 Damage;
	FVaultTake Take;
	TWeakObjectPtr<TFoe> Foe;
	int32 Step = 0, Health = 0;
	double Start = -1, End = 0;
};
} // namespace

void VaultWalk::QueueSnapGuards(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FReadGuard<AVaultSiltCrab>(Test, TEXT("Snap"), 16));
}
void VaultWalk::QueueDiveGuards(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FReadGuard<AVaultInkMoth>(Test, TEXT("Dive"), 24));
}
void VaultWalk::QueuePulseGuards(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FReadGuard<AVaultBellWarden>(Test, TEXT("Pulse"), 24));
}
#endif
