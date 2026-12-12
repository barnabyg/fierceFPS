#include "VaultSiltCrab.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

AVaultSiltCrab::AVaultSiltCrab()
{
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Body target"));
	Hull->SetBoxExtent({48, 57, 31});
	Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Hull->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	Hull->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	Hull->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	Hull->CanCharacterStepUpOn = ECB_No;
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Silt Crab");
	Life->Deflection = TEXT("Shell held");
	Life->Health = 50;
	Life->RewardSource = TEXT("FloodedLock.Crab");
	Life->RewardXP = 25;
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent, const TCHAR* Asset) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Crab/Silt/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Abdomen = Part(TEXT("Gill bed"), Hull, TEXT("GillBed"));
	Shell = Part(TEXT("Shell"), Abdomen, TEXT("Carapace"));
	for (int Side : {-1, 1})
	{
		auto* Claw = Part(Side < 0 ? TEXT("Left claw") : TEXT("Right claw"), Abdomen, TEXT("Pincer"));
		Claw->SetRelativeScale3D({1., static_cast<double>(Side), 1.});
		auto& Pincer = Pincers.AddDefaulted_GetRef();
		Pincer.Claw = Claw;
		auto* Thumb = Part(Side < 0 ? TEXT("Left finger") : TEXT("Right finger"), Claw, TEXT("Thumb"));
		Thumb->SetRelativeLocation({20, -7, 0});
		Pincer.Thumb = Thumb;
		Pincer.Carpus = Part(Side < 0 ? TEXT("Left arm") : TEXT("Right arm"), Abdomen, TEXT("Carpus"));
	}
	for (int i = 0; i < 8; ++i)
	{
		auto& Leg = Legs.AddDefaulted_GetRef();
		Leg.Upper = Part(*FString::Printf(TEXT("Hip_%d"), i), Hull, TEXT("Merus"));
		Leg.Lower = Part(*FString::Printf(TEXT("Foot_%d"), i), Hull, TEXT("Dactyl"));
	}
	Knock = LoadObject<USoundWave>(nullptr, TEXT("/Game/Crab/ShellKnock.ShellKnock"));
	Snap = LoadObject<USoundWave>(nullptr, TEXT("/Game/Crab/ClawSnap.ClawSnap"));
	Pose();
}
void AVaultSiltCrab::BeginPlay()
{
	Super::BeginPlay();
	Pursuit.Home = GetActorTransform();
	Life->Deflect.BindUObject(this, &AVaultSiltCrab::GuardFront);
	Life->OnHit.AddUObject(this, &AVaultSiltCrab::React);
	Life->OnCheckpointRestore.AddUObject(this, &AVaultSiltCrab::RestoreEncounter);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(180, 0, 0);
	Range->Attenuation.FalloffDistance = 520;
}
bool AVaultSiltCrab::GuardFront(int32, const FVector& Attacker)
{
	Pursuit.bEngaged = true;
	return Life->Health > 0 && FVector::DotProduct(GetActorForwardVector(),
	                                               (Attacker - GetActorLocation()).GetSafeNormal2D()) > .55;
}
void AVaultSiltCrab::React(int32 Remaining, int32)
{
	Pursuit.bEngaged = Remaining > 0;
	if (!Remaining)
	{
		SetActorEnableCollision(false);
		Enter(EPhase::Fallen);
	}
}
void AVaultSiltCrab::RestoreEncounter(int32 Health)
{
	Pursuit.Restore(*this);
	Stride = Gait = 0;
	SetActorEnableCollision(Health > 0);
	SetActorTickEnabled(Health > 0);
	bMissed = false;
	Enter(Health > 0 ? EPhase::Guard : EPhase::Fallen);
	if (Health <= 0)
		Age = 1;
	Pose();
}
void AVaultSiltCrab::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	if (Next == EPhase::Raise || Next == EPhase::Snap)
		UGameplayStatics::PlaySoundAtLocation(this, Next == EPhase::Raise ? Knock : Snap, GetActorLocation(),
		                                      .85f, 1, 0, Range);
}
void AVaultSiltCrab::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero)
		return;
	const FVector Start = GetActorLocation();
	const FVector Offset = Hero->GetActorLocation() - Start;
	const bool OnBank = !Hero->IsDefeated() && FMath::Abs(Offset.Z) < 110 &&
	                    Hero->GetActorLocation().X > 3420 && Hero->GetActorLocation().Y < -2300;
	switch (Phase)
	{
	case EPhase::Guard:
		if (Pursuit.ReadyToAttack(*this, *Hero, OnBank, 330, 174, 135 * Delta))
		{
			Hero->MeetEnemy(*this);
			Enter(EPhase::Raise);
		}
		break;
	case EPhase::Raise:
		if (Age >= WindupDuration)
		{
			Enter(EPhase::Snap);
			// The pincer closes along the line where the player stood when it rose.
			const double Forward = FVector::DotProduct(GetActorForwardVector(), Offset);
			const double Across = FVector::DotProduct(GetActorRightVector(), Offset);
			bMissed = !OnBank || Forward < 0 || Forward > 181 || FMath::Abs(Across) > 61 ||
			          !Pursuit.HasSight(*this, *Hero);
			if (!bMissed)
				Hero->ReceiveImpact(16);
		}
		break;
	case EPhase::Snap:
		if (Age >= SnapDuration)
			Enter(EPhase::Recover);
		break;
	case EPhase::Recover:
		if (Age >= (bMissed ? MissDuration : .75f))
			Enter(EPhase::Guard);
		break;
	case EPhase::Fallen:
		if (Age >= .65f)
			SetActorTickEnabled(false);
		break;
	}
	// Pursuit clears its stride on arrival. Hold the last step phase
	// while the gait eases back to centred, grounded toes over 125 ms.
	const float Distance = FVector::Dist2D(Start, GetActorLocation());
	Gait = FMath::FInterpConstantTo(Gait, Distance > 0 ? 1.f : 0.f, Delta, 8.f);
	Stride = Gait > 0 ? Stride + Distance : 0;
	Pose();
}
namespace
{
// Each shell link is modelled along +X. Its two end rings follow the joint centres.
void FitLink(USceneComponent& Link, FVector From, FVector To)
{
	const FVector Span = To - From;
	Link.SetRelativeLocationAndRotation(From, Span.Rotation());
	Link.SetRelativeScale3D({Span.Size() / 40, 1, 1});
}
} // namespace

void AVaultSiltCrab::Pose()
{
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, .63f, Age) : 0;
	if (Phase != EPhase::Fallen)
	{
		// Finish the lunge on the snap sound and damage frame. Hold the
		// closed pincer there while a missed snap exposes the gills.
		const float Strike = Phase == EPhase::Raise
		                         ? FMath::SmoothStep(WindupDuration - .27f, WindupDuration, Age)
		                         : (Phase == EPhase::Snap ? 1.f : 0.f);
		Lift = Phase == EPhase::Raise ? FMath::SmoothStep(0.f, .38f, Age) - Strike : 0;
		const float ShellRecovery =
		    Phase == EPhase::Recover ? 1 - FMath::SmoothStep(.35f, bMissed ? MissDuration : .75f, Age) : 0;
		Reach = Strike + ShellRecovery;
		Exposure = bMissed && Phase == EPhase::Snap ? FMath::SmoothStep(.09f, SnapDuration, Age)
		                                            : (bMissed ? ShellRecovery : 0);
	}
	const float Raise = Lift * (1 - Fall);
	const float Extension = Reach * (1 - Fall);
	const float Open = Exposure * (1 - Fall);
	const float Weight = FMath::SmoothStep(0.f, 1.f, Gait);
	const float Step = Weight * FMath::Sin(Stride / 7);
	Abdomen->SetRelativeLocationAndRotation({20 * Extension, 2 * Step, 1.5 * Step * Step - 19 * Fall},
	                                        FRotator(-4 * Extension, 0, 9 * Fall));
	Shell->SetRelativeLocationAndRotation({-4 * Open, 0, 19 * Open}, FRotator(9 * Open - 6 * Raise, 0, 0));

	for (int32 Index = 0; Index < Pincers.Num(); ++Index)
	{
		const auto& Pincer = Pincers[Index];
		const double Side = Index == 0 ? -1 : 1;
		const bool Lead = Index == 1;
		const float Thrust = Lead ? Extension : 0;
		const float Hoist = Lead ? Raise : 0;
		const FVector Wrist(51 - 9 * Hoist + 23 * Thrust, Side * (46 + 8 * Hoist - 10 * Thrust),
		                    1 + 23 * Hoist - 5 * Thrust - 9 * Fall);
		FitLink(*Pincer.Carpus, {26, Side * 30, -9}, Wrist);
		Pincer.Claw->SetRelativeLocationAndRotation(Wrist,
		                                            FRotator(84 * Hoist + 9 * Raise - 4 * Thrust - 5 * Fall,
		                                                     Side * (-29 + 17 * Hoist + 18 * Open), 0));
		Pincer.Thumb->SetRelativeRotation(FRotator(0, -11 - 27 * Hoist + 11 * Thrust, 0));
	}
	const FTransform Torso = Abdomen->GetRelativeTransform();
	for (int i = 0; i < Legs.Num(); ++i)
	{
		const double Side = i < 4 ? -1 : 1;
		const double Row = 1.5 - (i % 4);
		const double Fan = FMath::Abs(Row);
		const FVector Hip = Torso.TransformPosition({Row * 16, Side * (39 - 5 * Fan), -13});
		// Opposite sets of four: stay fixed on the bank during the support
		// half of each 44 cm stride. The wrist lunge never drags the toes.
		const float Beat = FMath::Frac(Stride / 44 + (((i + i / 4) % 2) != 0 ? .5f : 0.f));
		const float Swing = FMath::Max(0.f, 2 * Beat - 1);
		const float Travel = Weight * (11 - 44 * Beat + 44 * FMath::SmoothStep(0.f, 1.f, Swing));
		const float Clearance = Weight * 8 * FMath::Square(FMath::Sin(PI * Swing));
		const FVector Toe(Row * (34 - 9 * Fall) + Travel, Side * (95 - 7 * Fan - 19 * Fall), -43 + Clearance);
		const FVector Knee((Toe.X + Hip.X) * .5, Side * (72 - 5 * Fan + 3 * Fall),
		                   -3 + Clearance * .5 - 31 * Fall);
		FitLink(*Legs[i].Upper, Hip, Knee);
		FitLink(*Legs[i].Lower, Knee, Toe);
	}
}
