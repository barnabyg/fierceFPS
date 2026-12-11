#include "VaultWisp.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AVaultWisp::AVaultWisp()
{
	PrimaryActorTick.bCanEverTick = true;
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Health = 40;
	Life->Label = TEXT("Root wisp");
	auto* Heart = CreateDefaultSubobject<USphereComponent>(TEXT("Heart"));
	SetRootComponent(Heart);
	Heart->SetSphereRadius(33);
	Heart->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Crown = CreateDefaultSubobject<USceneComponent>(TEXT("Crown"));
	Crown->SetupAttachment(Heart);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Calyx(TEXT("/Game/Supplies/WispCalyx.WispCalyx"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Pearl(TEXT("/Game/Supplies/M_Ice.M_Ice"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Bone(TEXT("/Game/Puzzle/M_Ivory.M_Ivory"));
	auto Part = [this](FName Name, UStaticMesh* Shape, UMaterialInterface* Finish, FVector Offset,
	                   FVector Size, FRotator Tilt) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Crown);
		Mesh->SetStaticMesh(Shape);
		Mesh->SetMaterial(0, Finish);
		Mesh->SetRelativeTransform(FTransform(Tilt, Offset, Size / 100));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Part(TEXT("Seed"), Sphere.Object, Pearl.Object, FVector::ZeroVector, {32, 32, 49}, FRotator::ZeroRotator);
	Part(TEXT("Calyx"), Calyx.Object, Bone.Object, FVector::ZeroVector, {100, 100, 100},
	     FRotator::ZeroRotator);
	Bolt = Part(TEXT("Seedlight"), Sphere.Object, Pearl.Object, FVector::ZeroVector, {20, 20, 32},
	            FRotator::ZeroRotator);
	Bolt->SetAbsolute(true, true, true);
	Bolt->SetVisibility(false);
	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Lumen"));
	Glow->SetupAttachment(Crown);
	Glow->SetLightColor(FLinearColor(.38f, .9f, 1.f));
	Glow->SetIntensity(450);
	Glow->SetAttenuationRadius(450);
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
	{
		if (auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
			Hero->AwardExperience(RewardSource, 25);
		Restore(0);
	}
	else
	{
		Windup = 0;
		Rest = .35f * Stagger;
		Glow->SetIntensity(450);
		Crown->SetRelativeScale3D(FVector::OneVector);
	}
}
void AVaultWisp::Restore(int32 Remaining)
{
	Windup = Flight = Phase = 0;
	Crown->SetRelativeScale3D(FVector::OneVector);
	Rest = 1;
	Bolt->SetVisibility(false);
	Glow->SetIntensity(450);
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
void AVaultWisp::Tick(float Delta)
{
	Super::Tick(Delta);
	Phase += Delta;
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
	const float Charge = FMath::Min(1.f, Windup / 1.4f);
	Glow->SetIntensity(450 + 4400 * Charge * Charge);
	Crown->SetRelativeScale3D(FVector(1 + .55f * Charge));
	if (Charge < 1)
		return;
	Bolt->SetWorldLocation(Origin);
	Bolt->SetWorldRotation(FRotationMatrix::MakeFromZ(Direction).Rotator());
	Bolt->SetVisibility(true);
	UGameplayStatics::PlaySoundAtLocation(this, Rush, Origin, .6f, 1.55f);
	Flight = 2.1f;
	Windup = 0;
	Rest = 2.8f;
	Glow->SetIntensity(450);
	Crown->SetRelativeScale3D(FVector::OneVector);
}
