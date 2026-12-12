#include "VaultSentinel.h"
#include "VaultCharacter.h"
#include "VaultDoor.h"
#include "Engine/World.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"
#include "VaultVitality.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"

AVaultSentinel::AVaultSentinel()
{
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Hull"));
	// Leave 2 cm under the capsule so a horizontal sweep clears the flagstones.
	Hull->InitCapsuleSize(46, 94);
	Hull->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Hull->CanCharacterStepUpOn = ECB_No;
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->RewardXP = 40;
	Life->Label = TEXT("Oathbound sentinel");
	Life->Health = 60;
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent, const TCHAR* Asset, FVector Position) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Armoury/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetRelativeLocation(Position);
		return Mesh;
	};
	Body = Part(TEXT("Harness"), Hull, TEXT("Harness"), FVector::ZeroVector);
	Part(TEXT("Sallet"), Body, TEXT("Sallet"), FVector::ZeroVector);
	ShieldArm = Part(TEXT("ShieldArm"), Body, TEXT("Vambrace"), {0, -34, 31});
	MaceArm = Part(TEXT("MaceArm"), Body, TEXT("Vambrace"), {0, 34, 31});
	Shield = Part(TEXT("Shield"), ShieldArm, TEXT("WatchShield"), {15, 0, -44});
	Mace = Part(TEXT("Mace"), MaceArm, TEXT("FlangedMace"), {14, 0, -50});
	ShieldArm->SetRelativeRotation(FRotator(62, 20, 0));
	Shield->SetRelativeRotation(FRotator(-62, 0, 0));
	MaceArm->SetRelativeRotation(FRotator(33, 0, 0));
}
void AVaultSentinel::BeginPlay()
{
	Super::BeginPlay();
	Life->Deflect.BindUObject(this, &AVaultSentinel::Deflect);
	Life->OnCheckpointRestore.AddUObject(this, &AVaultSentinel::RestorePost);
	Life->OnHit.AddUObject(this, &AVaultSentinel::React);
	Pursuit.Home = GetActorTransform();
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(360, 0, 0);
	Range->Attenuation.FalloffDistance = 1230;
	Watch = LoadObject<USoundWave>(nullptr, TEXT("/Game/Armoury/IronWatch.IronWatch"));
	Draw = LoadObject<USoundWave>(nullptr, TEXT("/Game/Armoury/IronDraw.IronDraw"));
	Pose();
}
bool AVaultSentinel::Deflect(int32 Stagger, const FVector& Attacker)
{
	bool Held =
	    Posture != EPosture::Recover && Stagger < 3 &&
	    FVector::DotProduct(GetActorForwardVector(), (Attacker - GetActorLocation()).GetSafeNormal2D()) > .25;
	if (Held)
	{
		Pursuit.bEngaged = true;
		Recoil = .26f;
	}
	return Held;
}
void AVaultSentinel::Sound(USoundWave* Cue, float Pitch)
{
	UGameplayStatics::PlaySoundAtLocation(this, Cue, GetActorLocation(), 1, Pitch, 0, Range);
}
void AVaultSentinel::React(int32 Remaining, int32 Stagger)
{
	if (Remaining)
	{
		Pursuit.bEngaged = true;
		Recoil = .36f;
		if (Stagger >= 3 && Posture != EPosture::Recover)
		{
			Posture = EPosture::Recover;
			Age = 0;
			Sound(Watch, .72f);
		}
		return;
	}
	Posture = EPosture::Fallen;
	Age = 0;
	SetActorEnableCollision(false);
	Sound(Draw, .47f);
	if (RackGate)
	{
		RackGate->Unlock();
		RackGate->Open();
	}
}
void AVaultSentinel::RestorePost(int32 Health)
{
	Posture = Health > 0 ? EPosture::Guard : EPosture::Fallen;
	Age = Health > 0 ? 0 : 1;
	RattleIn = Recoil = 0;
	Pursuit.Restore(*this);
	SetActorEnableCollision(Health > 0);
	SetActorTickEnabled(Health > 0);
	Pose();
}
void AVaultSentinel::Pose()
{
	const float Breath = FMath::Sin(GetWorld()->GetTimeSeconds() * 2.0f);
	const float Raise = Posture == EPosture::Raise ? FMath::SmoothStep(0.f, .87f, Age) : 0.f;
	const float Swing = Posture == EPosture::Recover ? 1.f - FMath::SmoothStep(.58f, 1.46f, Age) : 0.f;
	const float Fall = Posture == EPosture::Fallen ? FMath::SmoothStep(0.f, .88f, Age) : 0.f;
	const float Jolt = FMath::Sin(Recoil / .36f * PI);
	const float Step = Posture == EPosture::Guard ? FMath::Sin(Pursuit.Stride / 18) : 0;
	Body->SetRelativeLocation({0, 2 * Step, 3 * FMath::Abs(Step) - 74 * Fall});
	Body->SetRelativeRotation(
	    FRotator(4 * Raise - 12 * Swing + 7 * Jolt, -14 * Raise + 22 * Swing, 74 * Fall));
	const float Lift = 62 + 4 * Breath - 49 * Swing + 10 * Jolt;
	ShieldArm->SetRelativeRotation(FRotator(Lift, 20 - 31 * Swing, 0));
	Shield->SetRelativeRotation(FRotator(-Lift, 8 * Swing, -16 * Swing));
	const float ArmPitch = 33 + 104 * Raise + 29 * Swing + 2 * Breath;
	MaceArm->SetRelativeRotation(FRotator(ArmPitch, 18 * Raise - 20 * Swing, -24 * Raise));
	Mace->SetRelativeRotation(FRotator(-25 + 56 * Raise - 68 * Swing - ArmPitch, 0, 0));
}
void AVaultSentinel::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Recoil = FMath::Max(0.f, Recoil - Delta);
	Pose();
	if (Posture == EPosture::Fallen)
	{
		if (Age >= 1)
			SetActorTickEnabled(false);
		return;
	}
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero || Hero->IsDefeated())
		return;
	const FVector Offset = Hero->GetActorLocation() - GetActorLocation();
	const double Distance = Offset.Size();
	RattleIn -= Delta;
	if (Distance < 1590 && RattleIn <= 0 && Posture == EPosture::Guard)
	{
		Sound(Watch, 1);
		RattleIn = 3.25f;
	}
	switch (Posture)
	{
	case EPosture::Guard:
		if (Pursuit.ReadyToAttack(*this, *Hero, FMath::Abs(Offset.Z) < 110, 460, 186, 165 * Delta))
		{
			Hero->MeetEnemy(*this);
			Posture = EPosture::Raise;
			Age = 0;
			Sound(Draw, 1);
		}
		break;
	case EPosture::Raise:
		if (Age >= 1.14f)
		{
			if (Distance < 199 &&
			    FVector::DotProduct(GetActorForwardVector(), Offset.GetSafeNormal2D()) > .4 &&
			    Pursuit.HasSight(*this, *Hero))
				Hero->ReceiveImpact(24);
			Posture = EPosture::Recover;
			Age = 0;
			Sound(Watch, .69f);
		}
		break;
	case EPosture::Recover:
		if (Age >= 1.48f)
		{
			Posture = EPosture::Guard;
			Age = 0;
		}
		break;
	default:
		break;
	}
}
