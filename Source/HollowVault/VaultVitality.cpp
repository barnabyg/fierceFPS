#include "VaultVitality.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "VaultCharacter.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

void UVaultVitality::BeginPlay()
{
	Super::BeginPlay();
	StartingHealth = Health;
}

bool UVaultVitality::Hit(int32 Amount, int32 Stagger, AVaultCharacter& Attacker)
{
	if (Health <= 0 || Amount <= 0)
		return false;
	Health = FMath::Max(0, Health - Amount);
	if (Health == 0)
		Attacker.AwardExperience(RewardSource, RewardXP);
	OnHit.Broadcast(Health, Stagger);
	return true;
}

AVaultEffigy::AVaultEffigy()
{
	CreateDefaultSubobject<UVaultVitality>(TEXT("Life"))->Label = TEXT("Echo stone");
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Base")));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Stone(
	    TEXT("/Game/Vault/M_Granite.M_Granite"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Gold(TEXT("/Game/Vault/M_Bronze.M_Bronze"));
	auto Part = [this](const TCHAR* Name, FVector Location, FVector Size, bool Trim = false, float Roll = 0) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(RootComponent);
		Mesh->SetStaticMesh(Cube.Object);
		Mesh->SetMaterial(0, Trim ? Gold.Object : Stone.Object);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetRelativeTransform(FTransform(FRotator(0, 0, Roll), Location, Size / 100));
	};
	PrimaryActorTick.bCanEverTick = true;
	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(RootComponent);
	Glow->SetRelativeLocation({-64, 0, 164});
	Glow->SetLightColor(FLinearColor(1, .39f, .07f));
	Glow->SetAttenuationRadius(280);
	Glow->SetIntensity(220);
	Part(TEXT("Plinth"), {0, 0, 18}, {72, 94, 36});
	Part(TEXT("Pillar"), {0, 0, 109}, {48, 60, 148});
	Part(TEXT("Collar"), {0, 0, 118}, {54, 72, 9}, true);
	Part(TEXT("Crown"), {0, 0, 185}, {54, 56, 56}, false, 45);
	Part(TEXT("Seal"), {-26, 0, 160}, {7, 31, 31}, true, 45);
	Part(TEXT("Centre"), {-31, 0, 160}, {5, 20, 20}, false, 45);
}

void AVaultEffigy::BeginPlay()
{
	Super::BeginPlay();
	FindComponentByClass<UVaultVitality>()->OnHit.AddUObject(this, &AVaultEffigy::Answer);
}
void AVaultEffigy::Answer(int32 Remaining, int32)
{
	if (Remaining == 0)
	{
		Echo = 0;
		Glow->SetIntensity(0);
		SetActorEnableCollision(false);
		SetActorScale3D({1, 1, .18});
	}
	else if (Echo <= 0)
		Echo = .95f;
}
void AVaultEffigy::Tick(float Delta)
{
	Super::Tick(Delta);
	if (Echo <= 0)
		return;
	Echo -= Delta;
	Glow->SetIntensity(Echo > 0 ? 500 + 1800 * (1 - Echo) : 220);
	if (Echo <= 0)
	{
		auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
		if (Hero && GetDistanceTo(Hero) < 300)
			Hero->ReceiveImpact(20);
	}
}
