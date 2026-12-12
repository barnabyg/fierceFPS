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
#include "Materials/MaterialInterface.h"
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
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Armoury/%s"), Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetRelativeLocation(Position);
		return Mesh;
	};
	Suit = CreateDefaultSubobject<USceneComponent>(TEXT("Suit"));
	Suit->SetupAttachment(Hull);
	Body = Part(TEXT("Cuirass"), Suit, TEXT("Sentinel/Cuirass"), FVector::ZeroVector);
	Helm = Part(TEXT("Helm"), Body, TEXT("Sentinel/Helm"), {0, 0, 49});
	for (int32 I = 0; I < 2; ++I)
	{
		auto Plate = [&](const TCHAR* Name, USceneComponent* Parent, FVector Position) {
			return Part(*FString::Printf(TEXT("%s%d"), Name, I), Parent,
			            *FString::Printf(TEXT("Sentinel/%s"), Name), Position);
		};
		FVaultPlateArm& Arm = Arms[I];
		const FVector Shoulder(0, I ? 32 : -32, 39);
		Arm.Cap = Plate(TEXT("Mantle"), Body, Shoulder);
		Arm.Upper = Plate(TEXT("Sleeve"), Body, Shoulder);
		Arm.Cuff = Plate(TEXT("Cuff"), Arm.Upper, {0, 0, -29});
		Arm.Hand = Plate(TEXT("Fist"), Arm.Cuff, {0, 0, -30});
		Thighs[I] = Plate(TEXT("Thigh"), Suit, {0, I ? 15. : -15., -7});
		Greaves[I] = Plate(TEXT("Greave"), Thighs[I], {0, 0, -41});
		Boots[I] = Plate(TEXT("Boot"), Greaves[I], {0, 0, -39});
	}
	auto* Shield = Part(TEXT("Shield"), Arms[0].Hand, TEXT("WatchShield"), {10, 0, 0});
	auto* Mace = Part(TEXT("Mace"), Arms[1].Hand, TEXT("FlangedMace"), FVector::ZeroVector);
	// Keep the original props and match their fittings to this suit only.
	auto* Steel = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Armoury/Sentinel/M_Steel"));
	auto* Brass = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Armoury/Sentinel/M_Brass"));
	for (auto* Held : {Shield, Mace})
	{
		Held->SetMaterialByName(TEXT("Iron"), Steel);
		Held->SetMaterialByName(TEXT("Bronze"), Brass);
	}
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
			bStaggered = true;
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
	bStaggered = false;
	Travel = LastStride = Walking = 0;
	Pursuit.Restore(*this);
	SetActorEnableCollision(Health > 0);
	SetActorTickEnabled(Health > 0);
	Pose();
}
float AVaultSentinel::Downswing() const
{
	return Posture == EPosture::Raise ? FMath::SmoothStep(.88f, 1.14f, Age) : 0.f;
}
float AVaultSentinel::RaiseFraction() const
{
	return Posture == EPosture::Raise ? FMath::SmoothStep(0.f, .82f, Age) - Downswing() : 0.f;
}
void AVaultSentinel::Pose()
{
	const float Breath = FMath::Sin(GetWorld()->GetTimeSeconds() * 2.f);
	const float Fall = Posture == EPosture::Fallen ? FMath::SmoothStep(0.f, .88f, Age) : 0.f;
	const float Jolt = FMath::Sin(Recoil / .36f * PI);
	// Complete the wind-up, then drive the arc to the existing contact frame.
	const float Arc = Downswing();
	const float Raise = RaiseFraction();
	const float Recover = Posture == EPosture::Recover ? 1.f - FMath::SmoothStep(.56f, 1.46f, Age) : 0.f;
	const float Break = bStaggered ? Recover * FMath::SmoothStep(0.f, .17f, Age) : 0.f;
	const float Swing = bStaggered ? 0.f : Recover + Arc;
	const float Open = Swing + Break;
	const float Bend = 2.5f + 6.f * Swing + 4.f * Break;

	Suit->SetRelativeLocationAndRotation({0, 0, -61 * Fall}, FRotator(0, 0, 85 * Fall));
	Body->SetRelativeLocationAndRotation(
	    {0, 0, -Bend},
	    FRotator(4 * Raise - 13 * Swing + 9 * Jolt, -8 * Raise + 15 * Swing - 24 * Break, 12 * Break));
	Helm->SetRelativeRotation(
	    FRotator(-3 * Raise - 6 * Swing + 7 * Jolt + Breath, 6 * Raise - 10 * Swing, -7 * Break));
	Arms[0].Pose(23 - 47 * Open, 17 - 10 * Open - 8 * Jolt, 109 + 2 * Breath - 52 * Open, -8 * Open,
	             -17 * Open);
	Arms[1].Pose(10 + 23 * Raise - 24 * Swing + 27 * Break, -1 + 86 * Raise + 47 * Swing - 17 * Break,
	             61 + 78 * Raise + 15 * Swing - 18 * Break + 2 * Breath,
	             -19 + 54 * Raise - 78 * Swing - 18 * Break);

	// Track distance across pursuit resets. Each planted foot travels backwards
	// at ground speed, and the opposite greave folds up for the return step.
	const float Delta = FMath::Max(0.f, Pursuit.Stride - LastStride);
	LastStride = Pursuit.Stride;
	Travel += Delta;
	Walking = FMath::FInterpConstantTo(Walking, Delta > 0 ? 1.f : 0.f, GetWorld()->GetDeltaSeconds(), 7.f);
	for (int32 I = 0; I < 2; ++I)
	{
		const float Phase = FMath::Fmod(Travel / 72 + I * .5f, 1.f);
		const float Reach = (72 * FMath::Abs(Phase - .5f) - 18) * Walking;
		const float Lift = FMath::Max(0.f, -FMath::Sin(2 * PI * Phase)) * 10 * Walking;
		const float Drop = 80 - Bend - Lift;
		const float Length = FMath::Sqrt(Reach * Reach + Drop * Drop);
		const float Knee = FMath::Acos((Length * Length - 41 * 41 - 39 * 39) / (2.f * 41 * 39));
		const float Hip = FMath::Atan2(Reach, Drop) + FMath::Asin(39 * FMath::Sin(Knee) / Length);
		Thighs[I]->SetRelativeLocationAndRotation({0, I ? 15. : -15., -7 - Bend},
		                                          FRotator(FMath::RadiansToDegrees(Hip), 0, 0));
		Greaves[I]->SetRelativeRotation(FRotator(-FMath::RadiansToDegrees(Knee), 0, 0));
		Boots[I]->SetRelativeRotation(FRotator(FMath::RadiansToDegrees(Knee - Hip), 0, 0));
	}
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
			bStaggered = false;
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
