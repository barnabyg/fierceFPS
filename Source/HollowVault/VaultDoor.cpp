#include "VaultDoor.h"
#include "Engine/World.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Components/StaticMeshComponent.h"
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
	Voice = CreateDefaultSubobject<UAudioComponent>(TEXT("Door voice"));
	Voice->SetupAttachment(Panel);
	Voice->bAutoActivate = false;
	Voice->bOverrideAttenuation = true;
	Voice->AttenuationOverrides.bSpatialize = true;
	Voice->AttenuationOverrides.AttenuationShapeExtents = FVector(350, 0, 0);
	Voice->AttenuationOverrides.FalloffDistance = 1400;
}
void AVaultDoor::Configure(UStaticMesh* Mesh, float Height, FString LockedReason)
{
	Panel->SetStaticMesh(Mesh);
	MotionSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/Lift.Lift"));
	ClosedZ = GetActorLocation().Z;
	Travel = Height;
	State.LockReason = MoveTemp(LockedReason);
}
void AVaultDoor::ConfigureLiftSounds(USoundWave* Movement, USoundWave* Stop)
{
	// The final chain link and stop coincide even after resuming mid-lift.
	MotionSound = Movement;
	LatchSound = Stop;
	MotionSeconds = Movement && Movement->GetDuration() > 0 ? Movement->GetDuration() : 1.f;
}
void AVaultDoor::ConfigureHinge(const FVaultHinge& Hinge, FString LockedReason)
{
	State.LockReason = MoveTemp(LockedReason);
	MotionSound = Hinge.Creak;
	LatchSound = Hinge.Latch;
	Panel->SetStaticMesh(Hinge.Frame);
	Panel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	for (UStaticMesh* Mesh : {Hinge.Leaf, Hinge.RightLeaf})
	{
		if (!Mesh)
			break;
		auto* Leaf = NewObject<UBoxComponent>(this);
		Leaf->SetupAttachment(Panel);
		Leaf->InitBoxExtent(Hinge.Size * .5);
		Leaf->SetCollisionProfileName(TEXT("BlockAllDynamic"));
		Leaf->RegisterComponent();
		Leaves.Add(Leaf);
		auto* Face = NewObject<UStaticMeshComponent>(this);
		Face->SetupAttachment(Leaf);
		Face->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Face->SetStaticMesh(Mesh);
		Face->SetRelativeLocation({0, 0, -.5 * Hinge.Size.Z});
		Face->RegisterComponent();
	}
	Voice->SetRelativeLocation({0, 0, Hinge.Size.Z * .5});
	Threshold = NewObject<UBoxComponent>(this);
	Threshold->SetupAttachment(Panel);
	Threshold->InitBoxExtent({2, Hinge.Size.Y * .5 * Leaves.Num(), Hinge.Size.Z * .5});
	Threshold->SetRelativeLocation({0, 0, Hinge.Size.Z * .5});
	Threshold->SetCollisionResponseToAllChannels(ECR_Ignore);
	Threshold->SetCollisionResponseToChannel(ECC_Visibility, ECR_Overlap);
	Threshold->RegisterComponent();
	PositionPanel();
}
void AVaultDoor::Restore(const FVaultDoorState& Saved)
{
	State = Saved;
	PositionPanel();
	Voice->Stop();
	if (State.Motion == EVaultDoorMotion::Idle)
		SetActorTickEnabled(false);
	else
		StartMotion(State.Motion);
}
FVaultOffer AVaultDoor::Offer() const
{
	if (State.Motion != EVaultDoorMotion::Idle)
		return {};
	if (State.Progress == 1)
		return Threshold ? FVaultOffer{TEXT("Close door"), true} : FVaultOffer{};
	return IsLocked() ? FVaultOffer{State.LockReason, false} : FVaultOffer{TEXT("Open door"), true};
}
void AVaultDoor::Use(APawn& User)
{
	if (!Offer().bAvailable)
		return;
	if (State.Progress == 1)
		StartMotion(EVaultDoorMotion::Closing);
	else
	{
		// Swing away from the player, whichever side they approach from.
		State.Swing = GetActorTransform().InverseTransformPosition(User.GetActorLocation()).X > 0 ? -1 : 1;
		StartMotion(EVaultDoorMotion::Opening);
	}
}
void AVaultDoor::Open()
{
	if (State.Progress == 0 && Offer().bAvailable)
		StartMotion(EVaultDoorMotion::Opening);
}
void AVaultDoor::StartMotion(EVaultDoorMotion Motion)
{
	State.Motion = Motion;
	SetActorTickEnabled(true);
	Voice->SetSound(MotionSound);
	Voice->Play(MotionSeconds *
	            (Motion == EVaultDoorMotion::Opening ? State.Progress : 1.f - State.Progress));
}
void AVaultDoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const float Target = State.Motion == EVaultDoorMotion::Opening ? 1.f : 0.f;
	const float Next = FMath::FInterpConstantTo(State.Progress, Target, DeltaSeconds, 1.f / MotionSeconds);
	if (Threshold && Obstructed(Next))
	{
		// Reopen on a blocked close. Wait for clearance on a blocked opening.
		if (State.Motion == EVaultDoorMotion::Closing)
			StartMotion(EVaultDoorMotion::Opening);
		Voice->SetPaused(true);
		return;
	}
	Voice->SetPaused(false);
	State.Progress = Next;
	if (State.Progress == Target)
	{
		State.Motion = EVaultDoorMotion::Idle;
		SetActorTickEnabled(false);
		if (LatchSound)
		{
			Voice->SetSound(LatchSound);
			Voice->Play();
		}
	}
	PositionPanel();
}
void AVaultDoor::PositionPanel()
{
	const double Fraction = FMath::SmoothStep(0.f, 1.f, State.Progress);
	if (!Threshold)
	{
		FVector Position = GetActorLocation();
		Position.Z = ClosedZ + Travel * Fraction;
		SetActorLocation(Position);
		return;
	}
	Threshold->SetCollisionEnabled(State.Progress == 1 ? ECollisionEnabled::QueryOnly
	                                                   : ECollisionEnabled::NoCollision);
	for (int32 Index = 0; Index < Leaves.Num(); ++Index)
		Leaves[Index]->SetRelativeTransform(LeafPose(Index, Fraction));
}
FTransform AVaultDoor::LeafPose(int32 Index, double Fraction) const
{
	const int Side = Index == 0 ? 1 : -1;
	const FVector Half = Leaves[Index]->GetUnscaledBoxExtent();
	const FVector Pivot(0, -Side * Half.Y * Leaves.Num(), Half.Z);
	const FRotator Angle(0, -90 * Fraction * Side * State.Swing, 0);
	return FTransform(Angle, Pivot + Angle.RotateVector({0, Side * Half.Y, 0}));
}
bool AVaultDoor::Obstructed(float NextProgress) const
{
	// A UE translation sweep skips rotation. Sample the swept arc in <= 1 degree
	// steps, including after a long frame, before moving either leaf.
	const double Start = FMath::SmoothStep(0.f, 1.f, State.Progress);
	const double End = FMath::SmoothStep(0.f, 1.f, NextProgress);
	const int32 Steps = FMath::CeilToInt(90 * FMath::Abs(End - Start));
	for (int32 Step = 1; Step <= Steps; ++Step)
		for (int32 Index = 0; Index < Leaves.Num(); ++Index)
		{
			const FTransform Pose =
			    LeafPose(Index, FMath::Lerp(Start, End, double(Step) / Steps)) * GetActorTransform();
			if (GetWorld()->OverlapAnyTestByObjectType(
			        Pose.GetLocation(), Pose.GetRotation(), FCollisionObjectQueryParams(ECC_Pawn),
			        FCollisionShape::MakeBox(Leaves[Index]->GetScaledBoxExtent())))
				return true;
		}
	return false;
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
	Raised = GetActorLocation();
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
	Restore();
}
void AVaultSwitch::Restore()
{
	SetActorLocation(Offer().bAvailable ? Raised : Raised + FVector(0, 16, 0));
}
