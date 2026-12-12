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
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Crab/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Abdomen = Part(TEXT("Gills and feet"), Hull, TEXT("GillBed"));
	Shell = Part(TEXT("Shell"), Abdomen, TEXT("Carapace"));
	for (int Side : {-1, 1})
	{
		auto* Claw = Part(Side < 0 ? TEXT("Left claw") : TEXT("Right claw"), Abdomen, TEXT("Pincer"));
		Claw->SetRelativeScale3D({1., static_cast<double>(Side), 1.});
		Claws.Add(Claw);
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
	const FVector Offset = Hero->GetActorLocation() - GetActorLocation();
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
	Pose();
}
void AVaultSiltCrab::Pose()
{
	const float Raise = Phase == EPhase::Raise ? FMath::SmoothStep(0.f, .38f, Age) : 0;
	const float SnapAmount = Phase == EPhase::Snap ? FMath::SmoothStep(0.f, .09f, Age) : 0;
	const float LoweringClaw =
	    Phase == EPhase::Recover ? 1 - FMath::SmoothStep(.35f, bMissed ? MissDuration : .75f, Age) : 0;
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, .63f, Age) : 0;
	const float Open = bMissed ? LoweringClaw : 0;
	const float Step = Phase == EPhase::Guard ? FMath::Sin(Pursuit.Stride / 7) : 0;
	Abdomen->SetRelativeLocation(
	    {24 * SnapAmount + 22 * LoweringClaw, 3 * Step, 2 * FMath::Abs(Step) - 9 * Fall});
	Abdomen->SetRelativeRotation(FRotator(-4 * SnapAmount, 0, 104 * Fall));
	Shell->SetRelativeLocation({-4 * Open, 0, 19 * Open});
	Shell->SetRelativeRotation(FRotator(9 * Open - 6 * Raise, 0, 0));
	for (int32 Index = 0; Index < Claws.Num(); ++Index)
	{
		const int Side = Index == 0 ? -1 : 1;
		const bool Lead = Side == 1;
		const float Extension = Lead ? SnapAmount + LoweringClaw : 0;
		Claws[Index]->SetRelativeLocation({15 + 37 * Extension, Side * 23., -4 + 3 * Raise});
		Claws[Index]->SetRelativeRotation(FRotator((Lead ? 63 : 12) * Raise - 14 * Extension + 16 * Fall,
		                                           Side * (-28 + 25 * Raise - 7 * Extension + 28 * Open), 0));
	}
}
