#include "VaultDoor.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Components/StaticMeshComponent.h"

AVaultDoor::AVaultDoor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	Panel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Panel"));
	SetRootComponent(Panel);
	Panel->SetMobility(EComponentMobility::Movable);
	Panel->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultDoor::Configure(UStaticMesh* Mesh, float Height, FString LockedReason)
{
	Panel->SetStaticMesh(Mesh);
	ClosedZ = GetActorLocation().Z;
	Travel = Height;
	LockReason = MoveTemp(LockedReason);
}
void AVaultDoor::Restore(const FVaultDoorState& State)
{
	LockReason = State.LockReason;
	Progress = State.Progress;
	bOpening = State.bOpening;
	PositionPanel();
	SetActorTickEnabled(bOpening && Progress < 1);
}
FVaultOffer AVaultDoor::Offer() const
{
	if (bOpening)
		return {};
	return !LockReason.IsEmpty() ? FVaultOffer{LockReason, false} : FVaultOffer{TEXT("Open door"), true};
}
void AVaultDoor::Use(APawn& User)
{
	Open();
}
void AVaultDoor::Open()
{
	if (!Offer().bAvailable)
		return;
	bOpening = true;
	SetActorTickEnabled(true);
}
void AVaultDoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Progress = FMath::Min(1.f, Progress + DeltaSeconds);
	PositionPanel();
	if (Progress >= 1.f)
		SetActorTickEnabled(false);
}
void AVaultDoor::PositionPanel()
{
	FVector Position = GetActorLocation();
	Position.Z = ClosedZ + Travel * FMath::SmoothStep(0.f, 1.f, Progress);
	SetActorLocation(Position);
}
bool AVaultChapelGate::OnChapelSide(const APawn& User) const
{
	return FVector::DotProduct(User.GetActorLocation() - GetActorLocation(), GetActorForwardVector()) > 0;
}

FVaultOffer AVaultChapelGate::Offer() const
{
	if (!AVaultDoor::Offer().bAvailable)
		return {};
	const auto* Player = GetWorld()->GetFirstPlayerController();
	const APawn* Pawn = Player ? Player->GetPawn() : nullptr;
	return Pawn && OnChapelSide(*Pawn) ? FVaultOffer{TEXT("Lift chapel bar"), true}
	                                   : FVaultOffer{TEXT("Barred from the chapel"), false};
}

void AVaultChapelGate::Use(APawn& User)
{
	if (OnChapelSide(User))
		Open();
}

AVaultSwitch::AVaultSwitch()
{
	Button = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button"));
	SetRootComponent(Button);
	Button->SetMobility(EComponentMobility::Movable);
	Button->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultSwitch::Configure(UStaticMesh* Mesh, AVaultDoor* Door)
{
	Button->SetStaticMesh(Mesh);
	Target = Door;
}
FVaultOffer AVaultSwitch::Offer() const
{
	return Target.IsValid() && Target->IsLocked() ? FVaultOffer{TEXT("Unlock door"), true} : FVaultOffer{};
}
void AVaultSwitch::Use(APawn& User)
{
	if (!Offer().bAvailable)
		return;
	Target->Unlock();
	AddActorWorldOffset({0, 16, 0});
}
