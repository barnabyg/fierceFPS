#include "VaultHound.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

namespace
{
constexpr float Warning = .78f;
constexpr float Spring = .35f;
constexpr float Recovery = 1.75f;
constexpr float BellyHeight = 43;
} // namespace

AVaultHound::AVaultHound()
{
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Hull"));
	Hull->SetBoxExtent({64, 23, 34});
	Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Vault hound");
	Life->Health = 55;
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent, const TCHAR* MeshName, FVector Pivot) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetRelativeLocation(Pivot);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/Hound/%s.%s"), MeshName, MeshName)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Body = Part(TEXT("Body"), Hull, TEXT("Flank"), FVector::ZeroVector);
	Head = Part(TEXT("Head"), Body, TEXT("Mask"), {40, 0, 18});
	for (int End : {1, -1})
		for (int Side : {-1, 1})
		{
			const FString Name = FString::Printf(TEXT("Leg_%d_%d"), End, Side);
			Legs.Add(Part(*Name, Body, End > 0 ? TEXT("Foreleg") : TEXT("Haunch"),
			              {End > 0 ? 25. : -37., Side * 14., 0}));
		}
	Scrape = LoadObject<USoundWave>(nullptr, TEXT("/Game/Hound/ClawScrape.ClawScrape"));
}
void AVaultHound::BeginPlay()
{
	Super::BeginPlay();
	Home = GetActorTransform();
	Life->OnHit.AddUObject(this, &AVaultHound::React);
	Life->OnCheckpointRestore.AddUObject(this, &AVaultHound::RestoreEncounter);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.AttenuationShapeExtents = FVector(190, 0, 0);
	Range->Attenuation.FalloffDistance = 650;
}
void AVaultHound::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	if (Next == EPhase::Scrape)
		UGameplayStatics::PlaySoundAtLocation(this, Scrape, GetActorLocation(), 1, 1, 0, Range);
	if (Next == EPhase::Lunge)
		bConnected = false;
}
void AVaultHound::React(int32 Remaining, int32 Stagger)
{
	Flinch = FMath::Clamp(.15f * Stagger, .1f, .45f);
	if (Remaining)
		return;
	Enter(EPhase::Fallen);
	SetActorEnableCollision(false);
	if (auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
		Hero->AwardExperience(AwardId, RewardXP);
}
void AVaultHound::RestoreEncounter(int32 Health)
{
	SetActorTickEnabled(Health > 0);
	SetActorEnableCollision(Health > 0);
	if (Health > 0)
		SetActorTransform(Home);
	Flinch = Stride = 0;
	Enter(Health > 0 ? EPhase::Watch : EPhase::Fallen);
	if (Health <= 0)
		Age = 1;
	Pose();
}
bool AVaultHound::Advance(FVector Direction, float Travel)
{
	const FVector Position = GetActorLocation();
	const FVector Next = Position + Direction * Travel;
	const FCollisionQueryParams Params(NAME_None, false, this);
	const FCollisionObjectQueryParams Stone(ECC_WorldStatic);
	FHitResult Hit;
	// Steps and the lower basin are walkable. A wall or a sheer drop ends the spring.
	if (GetWorld()->LineTraceSingleByObjectType(Hit, Position, Next, Stone, Params) ||
	    !GetWorld()->LineTraceSingleByObjectType(Hit, Next + FVector(0, 0, 48), Next - FVector(0, 0, 143),
	                                             Stone, Params))
		return false;
	SetActorLocation({Next.X, Next.Y, Hit.ImpactPoint.Z + BellyHeight});
	Stride += Travel / 19.f;
	return true;
}
void AVaultHound::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero)
		return;
	const FVector Position = GetActorLocation();
	const FVector Target = Hero->GetActorLocation();
	const FVector ToHero = Target - Position;
	const double Distance = ToHero.Size2D();
	const double HomeDistance = FVector::Dist2D(Target, Home.GetLocation());
	const bool Engaged = Phase != EPhase::Watch && Phase != EPhase::Return && Phase != EPhase::Fallen;
	if (Engaged && (HomeDistance > 630 || Hero->IsDefeated()))
		Enter(EPhase::Return);
	switch (Phase)
	{
	case EPhase::Watch:
	case EPhase::Return: {
		FHitResult Sight;
		const bool Seen =
		    !Hero->IsDefeated() && HomeDistance < 505 &&
		    (!GetWorld()->LineTraceSingleByChannel(Sight, Position, Target, ECC_Visibility,
		                                           FCollisionQueryParams(NAME_None, false, this)) ||
		     Sight.GetActor() == Hero);
		if (Seen)
		{
			Hero->MeetEnemy(*this);
			Enter(EPhase::Close);
		}
		else if (Phase == EPhase::Return)
		{
			const FVector ToHome = Home.GetLocation() - Position;
			SetActorRotation(ToHome.GetSafeNormal2D().Rotation());
			if (ToHome.Size2D() <= Delta * 190 || !Advance(ToHome.GetSafeNormal2D(), Delta * 190))
			{
				SetActorTransform(Home);
				Enter(EPhase::Watch);
			}
		}
		break;
	}
	case EPhase::Close:
		SetActorRotation(ToHero.GetSafeNormal2D().Rotation());
		if (Distance <= 205)
			Enter(EPhase::Scrape);
		else
			Advance(ToHero.GetSafeNormal2D(), FMath::Min<float>(205 * Delta, Distance - 200));
		break;
	case EPhase::Scrape:
		if (Age >= Warning)
			Enter(EPhase::Lunge);
		break;
	case EPhase::Lunge: {
		// Keep the heading locked. Sweep the travelled segment even on a slow frame.
		const float Duration = FMath::Clamp(Spring - (Age - Delta), 0.f, Delta);
		const bool Moved = Advance(GetActorForwardVector(), 740 * Duration);
		const FVector Nearest = FMath::ClosestPointOnSegment(Target, Position, GetActorLocation());
		if (!bConnected && FVector::Dist2D(Nearest, Target) < 68 && FMath::Abs(Nearest.Z - Target.Z) < 98)
		{
			bConnected = true;
			Hero->ReceiveImpact(12);
		}
		if (!Moved || Age >= Spring)
			Enter(EPhase::Recover);
		break;
	}
	case EPhase::Recover:
		if (Age >= Recovery)
			Enter(EPhase::Close);
		break;
	case EPhase::Fallen:
		if (Age > .8f)
			SetActorTickEnabled(false);
		break;
	}
	Pose();
}
void AVaultHound::Pose()
{
	const bool Running = Phase == EPhase::Close || Phase == EPhase::Return;
	const float Gallop = Running ? FMath::Sin(Stride) : 0;
	const float Brace = Phase == EPhase::Scrape ? FMath::SmoothStep(0.f, .3f, Age) : 0;
	const float Leap = Phase == EPhase::Lunge ? FMath::Sin(PI * FMath::Clamp(Age / Spring, 0.f, 1.f)) : 0;
	const float Skid = Phase == EPhase::Recover ? 1 - FMath::SmoothStep(.65f, Recovery, Age) : 0;
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, .75f, Age) : 0;
	Body->SetRelativeLocation({0, 0, 3 * FMath::Abs(Gallop) - 10 * Brace + 22 * Leap - 9 * Skid - 24 * Fall});
	Body->SetRelativeRotation(
	    FRotator(4 * Gallop - 12 * Brace + 12 * Leap - 11 * Skid + 20 * Flinch, 0, 80 * Fall));
	Head->SetRelativeRotation(FRotator(5 * Gallop - 12 * Brace + 8 * Leap + 8 * Skid, 0, 0));
	for (int i = 0; i < Legs.Num(); ++i)
	{
		const bool Front = i < 2;
		const float Beat = Running ? FMath::Sin(Stride + (i % 2) * 1.3f + (Front ? 0.f : PI)) : 0;
		const float Paw = Brace * (i == 0 ? 14 * FMath::Sin(Age * 23) : -6);
		Legs[i]->SetRelativeRotation(
		    FRotator(26 * Beat + Paw + (Front ? 1 : -1) * (35 * Leap + 19 * Skid), 0, 0));
	}
}
