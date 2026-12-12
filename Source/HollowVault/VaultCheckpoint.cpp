#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "VaultPickup.h"
#include "VaultBelfry.h"
#include "VaultFloodedLock.h"
#include "VaultVitality.h"
#include "Components/CapsuleComponent.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"

void AVaultCharacter::CheckLanding()
{
	auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	if (Mode)
		Mode->EnterBridge(GetActorLocation(), Introductions);
	if (!Mode || Checkpoint.Index + 1 >= Mode->Checkpoints.Num())
		return;
	const FVector Feet = GetCharacterMovement()->GetActorFeetLocation();
	for (int32 Index = Mode->Checkpoints.Num() - 1; Index > Checkpoint.Index; --Index)
	{
		const FVaultLanding& Landing = Mode->Checkpoints[Index];
		// Crossing the doorway in a jump saves the same standing return point as walking through it.
		const FVector Offset = Feet - Landing.Floor;
		if (Offset.X >= -55 && Offset.X <= 260 && FMath::Abs(Offset.Y) <= 260 && Offset.Z >= -12 &&
		    Offset.Z <= 180)
		{
			if (Landing.When == EVaultLandingWhen::ReturnBeforeRite &&
			    (Checkpoint.Index != Index - 1 || HasDiscovered(VaultBelfry::Rite)))
				continue;
			if (Landing.When == EVaultLandingWhen::AfterRite && !HasDiscovered(VaultBelfry::Rite))
				continue;
			CaptureCheckpoint(Index, Landing);
			return;
		}
	}
}
void AVaultCharacter::CaptureCheckpoint(int32 Index, const FVaultLanding& Landing)
{
	FCheckpoint Next;
	Next.Index = Index;
	Next.Name = Landing.Name;
	const auto* Standing = GetClass()->GetDefaultObject<AVaultCharacter>()->GetCapsuleComponent();
	Next.ReturnPoint = Landing.Floor + FVector(0, 0, Standing->GetScaledCapsuleHalfHeight() + 2);
	Next.Pack = Inventory->Snapshot();
	Next.Experience = Progression;
	Next.Introductions = Introductions;
	Next.bBridgePopulated = GetWorld()->GetAuthGameMode<AVaultGameMode>()->HasBridgeEncounter();
	Next.Health = HitPoints;
	Next.Energy = Energy;
	Next.RecoveryDelay = RecoveryDelay;
	Next.bExhausted = bExhausted;
	for (TActorIterator<AActor> Actor(GetWorld()); Actor; ++Actor)
	{
		if (auto* Pickup = Cast<AVaultPickup>(*Actor))
			Next.Taken.Add(Pickup, Pickup->IsHidden());
		if (auto* Counter = Cast<AVaultFareCounter>(*Actor))
			Next.Counters.Add(Counter, Counter->Snapshot());
		if (auto* Door = Cast<AVaultDoor>(*Actor))
			Next.Doors.Add(Door, Door->Snapshot());
		if (auto* Lock = Cast<AVaultFloodedLock>(*Actor))
			Next.FloodLevels.Add(Lock, Lock->Level());
		if (auto* Lift = Cast<AVaultRegistryLift>(*Actor))
			Next.Lifts.Add(Lift, Lift->Snapshot());
		if (auto* Life = Actor->FindComponentByClass<UVaultVitality>())
			Next.EnemyHealth.Add(Life, Life->Health);
	}
	Checkpoint = MoveTemp(Next);
	Notice = TEXT("Checkpoint   /   ") + Checkpoint.Name;
	NoticeTime = 4;
}
void AVaultCharacter::Retry()
{
	Inventory->Restore(Checkpoint.Pack);
	Progression = Checkpoint.Experience;
	Introductions = Checkpoint.Introductions;
	if (!Checkpoint.bBridgePopulated)
		GetWorld()->GetAuthGameMode<AVaultGameMode>()->ResetBridge();
	HitPoints = Checkpoint.Health;
	Energy = Checkpoint.Energy;
	RecoveryDelay = Checkpoint.RecoveryDelay;
	bExhausted = Checkpoint.bExhausted;
	NoticeLevelUntil = 0;
	for (const auto& Pickup : Checkpoint.Taken)
		if (Pickup.Key.IsValid())
			Pickup.Key->SetTaken(Pickup.Value);
	for (const auto& Counter : Checkpoint.Counters)
		if (Counter.Key.IsValid())
			Counter.Key->Restore(Counter.Value);
	for (const auto& Door : Checkpoint.Doors)
		if (Door.Key.IsValid())
			Door.Key->Restore(Door.Value);
	for (TActorIterator<AVaultSwitch> Switch(GetWorld()); Switch; ++Switch)
		Switch->Restore();
	for (const auto& Lock : Checkpoint.FloodLevels)
		if (Lock.Key.IsValid())
			Lock.Key->Restore(Lock.Value);
	for (const auto& Lift : Checkpoint.Lifts)
		if (Lift.Key.IsValid())
			Lift.Key->Restore(Lift.Value);
	for (const auto& Enemy : Checkpoint.EnemyHealth)
		if (auto* Life = Enemy.Key.Get())
		{
			Life->Health = Enemy.Value;
			Life->OnCheckpointRestore.Broadcast(Enemy.Value);
		}
	for (TActorIterator<AVaultMourningBell> Bell(GetWorld()); Bell; ++Bell)
		Bell->Restore(HasDiscovered(VaultBelfry::Rite));
	SetActorLocationAndRotation(Checkpoint.ReturnPoint, FRotator::ZeroRotator, false, nullptr,
	                            ETeleportType::TeleportPhysics);
	GetController()->SetControlRotation(FRotator::ZeroRotator);
	GetController()->SetIgnoreLookInput(false);
	Walk();
	Stand();
	ConsumeMovementInputVector();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	Notice = TEXT("Checkpoint restored");
	NoticeTime = 1.5f;
}
