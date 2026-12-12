#include "VaultWisp.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AVaultWisp::AVaultWisp()
{
	PrimaryActorTick.bCanEverTick = true;
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->RewardXP = 25;
	Life->Health = 40;
	Life->Label = TEXT("Root wisp");
	auto* Heart = CreateDefaultSubobject<USphereComponent>(TEXT("Heart"));
	SetRootComponent(Heart);
	Heart->SetSphereRadius(33);
	Heart->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Crown = CreateDefaultSubobject<USceneComponent>(TEXT("Crown"));
	Crown->SetupAttachment(Heart);
	auto Part = [this](FName Name, const TCHAR* Asset) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Crown);
		Mesh->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Supplies/Wisp/%s"), Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetCastShadow(false);
		return Mesh;
	};
	Core = Part(TEXT("Core"), TEXT("Heart"));
	Roots = Part(TEXT("Calyx"), TEXT("Root"));
	for (int32 I = 0; I < UE_ARRAY_COUNT(Sepals); ++I)
	{
		Sepals[I] = Part(*FString::Printf(TEXT("Sepal%d"), I), TEXT("Sepal"));
		Sepals[I]->SetRelativeLocation({0, 0, -19});
	}
	Bolt = Part(TEXT("Seedlight"), TEXT("Seed"));
	Bolt->SetAbsolute(true, true, true);
	Bolt->SetVisibility(false);
	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Lumen"));
	Glow->SetupAttachment(Crown);
	Glow->SetLightColor(FLinearColor(.38f, .9f, 1.f));
	Glow->SetAttenuationRadius(250);
	Pose(0);
	Glow->SetCastShadows(false);
	static ConstructorHelpers::FObjectFinder<USoundBase> Tone(TEXT("/Game/Supplies/RootCall.RootCall"));
	static ConstructorHelpers::FObjectFinder<USoundBase> Air(TEXT("/Game/Supplies/Rush.Rush"));
	Chime = Tone.Object;
	Rush = Air.Object;
}
void AVaultWisp::BeginPlay()
{
	Super::BeginPlay();
	Life->OnHit.AddUObject(this, &AVaultWisp::Hit);
	Life->OnCheckpointRestore.AddUObject(this, &AVaultWisp::Restore);
}
void AVaultWisp::Hit(int32 Remaining, int32 Stagger)
{
	if (!Remaining)
		Restore(0);
	else
	{
		Windup = 0;
		Rest = .35f * Stagger;
	}
}
void AVaultWisp::Restore(int32 Remaining)
{
	Windup = Flight = Phase = 0;
	Bloom = 0;
	Rest = 1;
	Bolt->SetVisibility(false);
	Pose(0);
	SetActorHiddenInGame(!Remaining);
	SetActorEnableCollision(Remaining > 0);
	SetActorTickEnabled(Remaining > 0);
}
void AVaultWisp::Fly(float Delta)
{
	const FVector Start = Bolt->GetComponentLocation();
	const FVector End = Start + Direction * (490.f * FMath::Min(Delta, Flight));
	FCollisionObjectQueryParams Objects;
	Objects.AddObjectTypesToQuery(ECC_WorldStatic);
	Objects.AddObjectTypesToQuery(ECC_WorldDynamic);
	Objects.AddObjectTypesToQuery(ECC_Pawn);
	FHitResult Impact;
	if (GetWorld()->SweepSingleByObjectType(Impact, Start, End, FQuat::Identity, Objects,
	                                        FCollisionShape::MakeSphere(9),
	                                        FCollisionQueryParams(NAME_None, false, this)))
	{
		if (auto* Hero = Cast<AVaultCharacter>(Impact.GetActor()))
			Hero->ReceiveImpact(12);
		Flight = 0;
	}
	else
	{
		Bolt->SetWorldLocation(End);
		Flight -= Delta;
	}
	if (Flight <= 0)
		Bolt->SetVisibility(false);
}
TOptional<FVector> AVaultWisp::Seedlight() const
{
	return Bolt->IsVisible() ? TOptional<FVector>(Bolt->GetComponentLocation()) : TOptional<FVector>();
}
void AVaultWisp::Pose(float Delta)
{
	// Open in time with the glass call. The sepals fold back more slowly than the light fades.
	const float Charge = FMath::Min(1.f, Windup / 1.4f);
	Bloom = FMath::Max(Charge, Bloom - 1.8f * Delta);
	const float Open = FMath::SmoothStep(0.f, 1.f, Bloom);
	// Pass the blue light to the seed until it reaches the player or cover.
	const auto Seed = Seedlight();
	Glow->SetWorldLocation(Seed.Get(Crown->GetComponentLocation()));
	Glow->SetIntensity(Seed ? 125 : 90 + 700 * Charge * Charge);
	Core->SetRelativeScale3D(FVector(1 + .52f * Open));
	Core->SetRelativeRotation(FRotator(0, -Phase * 42 - Open * 36, 0));
	Roots->SetRelativeRotation(FRotator(0, 12 * FMath::Sin(Phase * 2), 0));
	for (int32 I = 0; I < UE_ARRAY_COUNT(Sepals); ++I)
	{
		const float Angle = 360.f * I / UE_ARRAY_COUNT(Sepals);
		const float Sway = FMath::Sin(Phase * 2.4f + FMath::DegreesToRadians(Angle));
		Sepals[I]->SetRelativeRotation(FRotator(3 + 2 * Sway - 21 * Open, Angle, 5 * Sway));
	}
}
void AVaultWisp::Tick(float Delta)
{
	Super::Tick(Delta);
	Phase += Delta;
	Advance(Delta);
	Pose(Delta);
}
void AVaultWisp::Advance(float Delta)
{
	Crown->SetRelativeLocation({0, 0, 8 * FMath::Sin(Phase * 2.4f)});
	Crown->SetRelativeRotation(FRotator(0, Phase * 26, 7 * FMath::Sin(Phase)));
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (Flight > 0)
		Fly(Delta);
	Rest = FMath::Max(0.f, Rest - Delta);
	const FVector Origin = Crown->GetComponentLocation();
	if (!Hero || Hero->IsDefeated() || Rest > 0 || Flight > 0)
		return;
	const FVector Target = Hero->GetActorLocation() + FVector(0, 0, 28);
	if (!Windup)
	{
		if (FVector::DistSquared(Origin, Target) > FMath::Square(930.))
			return;
		FCollisionQueryParams Sight(NAME_None, false, this);
		Sight.AddIgnoredActor(Hero);
		if (GetWorld()->LineTraceTestByChannel(Origin, Target, ECC_Visibility, Sight))
			return;
		Hero->MeetEnemy(*this);
		UGameplayStatics::PlaySoundAtLocation(this, Chime, Origin, .85f, 1.f);
	}
	if (Windup < 1.f)
		Direction = (Target - Origin).GetSafeNormal();
	Windup += Delta;
	if (Windup < 1.4f)
		return;
	Bolt->SetWorldLocation(Origin);
	Bolt->SetWorldRotation(FRotationMatrix::MakeFromZ(Direction).Rotator());
	Bolt->SetVisibility(true);
	UGameplayStatics::PlaySoundAtLocation(this, Rush, Origin, .6f, 1.55f);
	Flight = 2.1f;
	Windup = 0;
	Rest = 2.8f;
}
