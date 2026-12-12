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
	// Cancel an active guard, but keep the recovery deadline and any expiry feedback.
	GuardUntil = 0;
}
void AVaultCharacter::StartCharge()
{
	const auto* Item = Inventory->ReadyItem();
	if (!HasMenu() && !IsDefeated() && Item && Elapsed < 0 && GetWorld()->GetTimeSeconds() >= GuardUntil)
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
	if (bGuardHeld)
		return;
	bGuardHeld = true;
	const auto* Guard = Inventory->ReadyGuard();
	const double Now = GetWorld()->GetTimeSeconds();
	if (!HasMenu() && !IsDefeated() && Guard && Elapsed < 0 && Now >= RecoverUntil)
	{
		Charge = -1;
		NoticeTime = 0;
		bGuardExpired = false;
		GuardUntil = Now + Guard->GuardWindowMs() / 1000.;
		RecoverUntil = GuardUntil + FVaultItem::GuardRecoverySeconds;
		Cue(Rush, 1.6f);
	}
}
void AVaultCharacter::EndBlock()
{
	bGuardHeld = false;
}
void AVaultCharacter::CheckGuardExpiry()
{
	// Foes can tick before the player. Always resolve at contact, regardless of tick order.
	if (GuardUntil > 0 && GetWorld()->GetTimeSeconds() >= GuardUntil)
	{
		GuardUntil = 0;
		bGuardExpired = true;
		Cue(Rush, .72f);
	}
}
void AVaultCharacter::ReceiveImpact(int32 Amount)
{
	if (Amount <= 0 || IsDefeated())
		return;
	CheckGuardExpiry();
	const double Now = GetWorld()->GetTimeSeconds();
	NoticeTime = .78f;
	if (GuardUntil > 0)
	{
		GuardUntil = 0;
		RecoverUntil = Now + FVaultItem::GuardRecoverySeconds;
		const auto* Guard = Inventory->ReadyGuard();
		if (Guard && !IsExhausted() && TrySpendStamina(Guard->BlockCost))
		{
			Notice = TEXT("Blocked");
			GuardImpact = 1;
			Cue(Chime);
			return;
		}
		Notice = TEXT("Guard exhausted");
		Cue(Bruise, .65f);
	}
	else
	{
		Notice = bGuardExpired && Now < RecoverUntil ? TEXT("Too early") : TEXT("Wounded");
		Cue(Bruise);
	}
	Hurt(Amount);
}
void AVaultCharacter::AdvanceCombat(float Delta)
{
	CheckGuardExpiry();
	NoticeTime = FMath::Max(0.f, NoticeTime - Delta);
	GuardImpact = FMath::Max(0.f, GuardImpact - Delta / .26f);
	if (Charge >= 0)
		Charge += Delta;
	GuardPose = FMath::FInterpConstantTo(GuardPose, GuardUntil > 0 ? 1.f : 0.f, Delta, 11.f);
	Windup = FMath::FInterpTo(Windup, FMath::Clamp(Charge / PowerTime, 0.f, 1.f), Delta, 12.f);
	if (Elapsed < 0)
		return;
	const float Before = Elapsed;
	Elapsed += Delta;
	// Crossing once also handles a frame spanning the entire action.
	if (Before < ImpactTime && Elapsed >= ImpactTime)
		Contact();
	if (Elapsed >= FinishTime)
		Elapsed = -1;
}
FString AVaultCharacter::CombatPrompt() const
{
	if (NoticeTime > 0)
		return Notice;
	if (GetWorld()->GetTimeSeconds() < GuardUntil)
	{
		const auto* Guard = Inventory->ReadyGuard();
		return Guard && !IsExhausted() && Stamina() >= Guard->BlockCost ? TEXT("Blocking")
		                                                                : TEXT("Guard exhausted");
	}
	if (bGuardExpired && GetWorld()->GetTimeSeconds() < RecoverUntil)
		return TEXT("Guard expired");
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
