#include "VaultDoor.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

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
	LiftSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/Lift.Lift"));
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
	auto* Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(350, 0, 0);
	Range->Attenuation.FalloffDistance = 1400;
	UGameplayStatics::PlaySoundAtLocation(this, LiftSound, Panel->Bounds.Origin, 1, 1, 0, Range);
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
void AVaultBarredDoor::ConfigureBar(UStaticMesh* Mesh, float Height, FString Lift, FString Barred)
{
	Configure(Mesh, Height);
	LiftLabel = MoveTemp(Lift);
	BarredLabel = MoveTemp(Barred);
}

bool AVaultBarredDoor::OnBarSide(const APawn& User) const
{
	return FVector::DotProduct(User.GetActorLocation() - GetActorLocation(), GetActorForwardVector()) > 0;
}

FVaultOffer AVaultBarredDoor::Offer() const
{
	if (!AVaultDoor::Offer().bAvailable)
		return {};
	const auto* Player = GetWorld()->GetFirstPlayerController();
	const APawn* Pawn = Player ? Player->GetPawn() : nullptr;
	return Pawn && OnBarSide(*Pawn) ? FVaultOffer{LiftLabel, true} : FVaultOffer{BarredLabel, false};
}

void AVaultBarredDoor::Use(APawn& User)
{
	if (OnBarSide(User))
		Open();
}

AVaultChapelGate::AVaultChapelGate()
{
	LiftLabel = TEXT("Lift chapel bar");
	BarredLabel = TEXT("Barred from the chapel");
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
