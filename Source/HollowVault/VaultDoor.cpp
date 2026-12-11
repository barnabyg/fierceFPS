#include "VaultDoor.h"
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
	InitialLockReason = MoveTemp(LockedReason);
	LockReason = InitialLockReason;
}
void AVaultDoor::RestoreClosed()
{
	bOpening = false;
	Progress = 0;
	LockReason = InitialLockReason;
	FVector Position = GetActorLocation();
	Position.Z = ClosedZ;
	SetActorLocation(Position);
	SetActorTickEnabled(false);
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
	FVector Position = GetActorLocation();
	Position.Z = ClosedZ + Travel * FMath::SmoothStep(0.f, 1.f, Progress);
	SetActorLocation(Position);
	if (Progress >= 1.f)
		SetActorTickEnabled(false);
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
