#include "VaultCharacter.h"
#include "VaultInventory.h"
#include "VaultVitality.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

void AVaultCharacter::CreateSounds()
{
	static ConstructorHelpers::FObjectFinder<USoundBase> Air(TEXT("/Game/Supplies/Rush.Rush"));
	static ConstructorHelpers::FObjectFinder<USoundBase> Ring(TEXT("/Game/Supplies/Resound.Resound"));
	static ConstructorHelpers::FObjectFinder<USoundBase> Bell(TEXT("/Game/Supplies/Chime.Chime"));
	static ConstructorHelpers::FObjectFinder<USoundBase> HurtSound(TEXT("/Game/Supplies/Bruise.Bruise"));
	Rush = Air.Object;
	Resound = Ring.Object;
	Chime = Bell.Object;
	Bruise = HurtSound.Object;
}
void AVaultCharacter::Cue(USoundBase* Sound, float Pitch)
{
	const auto* Item = Inventory->ReadyItem();
	const float Variation = FMath::FRandRange(.965f, 1.035f);
	UGameplayStatics::PlaySound2D(this, Sound, 1, Pitch * (Item ? Item->ActionPitch : 1) * Variation);
}
void AVaultCharacter::CancelCombat()
{
	Charge = Elapsed = -1;
	Windup = GuardPose = NoticeTime = 0;
	GuardImpact = 0;
	bNextBackhand = false;
	bBlocking = false;
}
void AVaultCharacter::StartCharge()
{
	const auto* Item = Inventory->ReadyItem();
	if (!HasMenu() && !IsDefeated() && Item && Elapsed < 0 && !bBlocking)
	{
		PowerTime = Item->ChargeTime;
		Charge = 0;
		NoticeTime = 0;
	}
}
void AVaultCharacter::Strike()
{
	const auto* Item = Inventory->ReadyItem();
	if (Charge < 0 || !Item)
		return;
	bPower = Charge >= PowerTime;
	Charge = -1;
	if (IsExhausted() || !TrySpendStamina(bPower ? Item->PowerCost : Item->QuickCost))
	{
		Notice = TEXT("Recover stamina");
		NoticeTime = .85f;
		return;
	}
	ImpactTime = bPower ? Item->PowerImpact : Item->QuickImpact;
	FinishTime = ImpactTime + (bPower ? Item->PowerRecovery : Item->QuickRecovery);
	Elapsed = 0;
	bBackhand = !bPower && bNextBackhand;
	bNextBackhand = !bPower && !bBackhand;
	Cue(Rush, bPower ? .68f : 1.12f);
}
void AVaultCharacter::StartBlock()
{
	if (!HasMenu() && !IsDefeated() && Inventory->ReadyItem())
	{
		Charge = -1;
		bBlocking = true;
		if (Elapsed < 0)
			Cue(Rush, 1.6f);
	}
}
void AVaultCharacter::EndBlock()
{
	bBlocking = false;
}
void AVaultCharacter::ReceiveImpact(int32 Amount)
{
	if (Amount <= 0 || IsDefeated())
		return;
	const auto* Guard = Inventory->ReadyGuard();
	NoticeTime = .78f;
	if (bBlocking && Elapsed < 0 && Guard && !IsExhausted() && TrySpendStamina(Guard->BlockCost))
	{
		Notice = TEXT("Blocked");
		GuardImpact = 1;
		Cue(Chime);
		return;
	}
	Notice = bBlocking && Elapsed < 0 ? TEXT("Guard exhausted") : TEXT("Wounded");
	Cue(Bruise);
	Hurt(Amount);
}
void AVaultCharacter::AdvanceCombat(float Delta)
{
	NoticeTime = FMath::Max(0.f, NoticeTime - Delta);
	GuardImpact = FMath::Max(0.f, GuardImpact - Delta / .26f);
	if (Charge >= 0)
		Charge += Delta;
	GuardPose = FMath::FInterpConstantTo(GuardPose, bBlocking && Elapsed < 0 ? 1.f : 0.f, Delta, 7.f);
	Windup = FMath::FInterpTo(Windup, FMath::Clamp(Charge / PowerTime, 0.f, 1.f), Delta, 12.f);
	if (Elapsed < 0)
		return;
	const float Before = Elapsed;
	Elapsed += Delta;
	// Crossing once also handles a frame spanning the entire action.
	if (Before < ImpactTime && Elapsed >= ImpactTime)
		Contact();
	if (Elapsed >= FinishTime)
	{
		Elapsed = -1;
		if (bBlocking)
			Cue(Rush, 1.6f);
	}
}
FString AVaultCharacter::CombatPrompt() const
{
	if (NoticeTime > 0)
		return Notice;
	if (bBlocking && Elapsed < 0)
	{
		const auto* Guard = Inventory->ReadyGuard();
		return Guard && !IsExhausted() && Stamina() >= Guard->BlockCost ? TEXT("Blocking")
		                                                                : TEXT("Recover stamina");
	}
	return Charge >= PowerTime ? TEXT("Power   Release") : TEXT("");
}
void AVaultCharacter::Contact()
{
	const auto* Item = Inventory->ReadyItem();
	if (!Item)
		return;
	FVector Eye;
	FRotator Aim;
	GetActorEyesViewPoint(Eye, Aim);
	FHitResult Result;
	GetWorld()->LineTraceSingleByChannel(Result, Eye, Eye + Aim.Vector() * Item->ActionReach, ECC_Visibility,
	                                     FCollisionQueryParams(NAME_None, false, this));
	auto* Target = Result.GetActor() ? Result.GetActor()->FindComponentByClass<UVaultVitality>() : nullptr;
	NoticeTime = .85f;
	if (Target)
		MeetEnemy(*Result.GetActor());
	if (Target && Target->Deflect.IsBound() && Target->Deflect.Execute(Item->Stagger, GetActorLocation()))
	{
		Notice = FString::Printf(TEXT("%s   %s"), *Target->Label, *Target->Deflection);
		Cue(Chime, .78f);
	}
	else if (Target && Target->Hit(bPower ? Item->PowerDamage : Item->QuickDamage, Item->Stagger, *this))
	{
		Notice = FString::Printf(TEXT("%s   Hit   %d health"), *Target->Label, Target->Health);
		Cue(Resound, bPower ? .74f : 1);
	}
	else
		Notice = TEXT("Miss");
}
