#include "VaultInkMoth.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

AVaultInkMoth::AVaultInkMoth()
{
	Tags.Add(TEXT("InkMoth"));
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Thorax"));
	Hull->SetBoxExtent({38, 44, 20});
	Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Ink moth");
	Life->Health = 40;
	Life->RewardXP = 25;
	Life->RewardSource = TEXT("Registry.InkMoth");
	auto Part = [this](const TCHAR* Name, const TCHAR* Path) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(RootComponent);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, Path));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Part(TEXT("Body"), TEXT("/Game/Registry/MothBody.MothBody"));
	WingL = Part(TEXT("Left forewing and hindwing"), TEXT("/Game/Registry/MothWing.MothWing"));
	WingL->SetRelativeScale3D({1, -1, 1});
	WingR = Part(TEXT("Right forewing and hindwing"), TEXT("/Game/Registry/MothWing.MothWing"));
	Shadow = Part(TEXT("Ink shadow"), TEXT("/Game/Registry/DiveShadow.DiveShadow"));
	Shadow->ComponentTags.Add(TEXT("DiveShadow"));
	Shadow->SetAbsolute(true, true, true);
	Shadow->SetCastShadow(false);
	Shadow->SetVisibility(false);
	Wingbeat = LoadObject<USoundBase>(nullptr, TEXT("/Game/Registry/WingRattle.WingRattle"));
	Swoop = LoadObject<USoundBase>(nullptr, TEXT("/Game/Supplies/Rush.Rush"));
	Thud = LoadObject<USoundBase>(nullptr, TEXT("/Game/Supplies/Bruise.Bruise"));
}

void AVaultInkMoth::BeginPlay()
{
	Super::BeginPlay();
	Home = GetActorLocation();
	Life->OnHit.AddUObject(this, &AVaultInkMoth::Hit);
	Life->OnCheckpointRestore.AddUObject(this, &AVaultInkMoth::Restore);
	Restore(Life->Health);
}
void AVaultInkMoth::Fold(float Angle)
{
	WingL->SetRelativeRotation(FRotator(0, 0, Angle));
	WingR->SetRelativeRotation(FRotator(0, 0, -Angle));
}
void AVaultInkMoth::Restore(int32 Health)
{
	Flight = EFlight::Roost;
	Age = Beat = 0;
	SetActorLocationAndRotation(Home, FRotator(0, 90, 0));
	Fold(32);
	Shadow->SetVisibility(false);
	SetActorHiddenInGame(Health <= 0);
	SetActorEnableCollision(Health > 0);
	SetActorTickEnabled(Health > 0);
}
void AVaultInkMoth::Hit(int32 Remaining, int32)
{
	if (!Remaining)
		Restore(0);
}
void AVaultInkMoth::Tick(float Delta)
{
	Super::Tick(Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero || Hero->IsDefeated() || Hero->HasMenu())
		return;
	const FVector Player = Hero->GetActorLocation();
	const bool InGallery = Player.X > 4050 && Player.X < 4730 && Player.Y < -2670 && Player.Y > -3560;
	if (Flight == EFlight::Roost && !InGallery)
	{
		Age = 0;
		return;
	}
	Age += Delta;
	Beat += Delta;
	switch (Flight)
	{
	case EFlight::Roost:
		Fold(22 + 16 * FMath::Sin(Beat * 12));
		if (Age < 1.4f)
			return;
		Landing = {Player.X, Player.Y, 26};
		SetActorRotation(FRotator(0, (Landing - Home).Rotation().Yaw, 0));
		Shadow->SetWorldLocationAndRotation(FVector(Player.X, Player.Y, 1.5), GetActorRotation());
		Shadow->SetWorldScale3D(FVector(1.65, 1.65, 1));
		Shadow->SetVisibility(true);
		UGameplayStatics::PlaySoundAtLocation(this, Wingbeat, Landing);
		Flight = EFlight::Mark;
		break;
	case EFlight::Mark:
		Fold(38 + 27 * FMath::Sin(Beat * 28));
		Shadow->SetWorldScale3D(FVector(1.65 + Age * .32, 1.65 + Age * .32, 1));
		if (Age < 1.45f)
			return;
		UGameplayStatics::PlaySoundAtLocation(this, Swoop, GetActorLocation(), .8f, 1.45f);
		Flight = EFlight::Dive;
		break;
	case EFlight::Dive: {
		const float T = FMath::Min(1.f, Age / .42f);
		SetActorLocation(FMath::Lerp(Home, Landing, T * T));
		Fold(72);
		if (T < 1)
			return;
		Shadow->SetVisibility(false);
		if (FVector::Dist2D(Player, Landing) < 76 && Player.Z < 170)
		{
			Hero->MeetEnemy(*this);
			Hero->ReceiveImpact(24);
		}
		UGameplayStatics::PlaySoundAtLocation(this, Thud, Landing, .55f, 1.4f);
		Fold(8);
		Flight = EFlight::Landed;
		break;
	}
	case EFlight::Landed:
		Fold(8 + 3 * FMath::Sin(Beat * 4));
		if (Age < 2.2f)
			return;
		Flight = EFlight::Rise;
		break;
	case EFlight::Rise: {
		const float T = FMath::Min(1.f, Age / .8f);
		Fold(28 + 27 * FMath::Sin(Beat * 23));
		SetActorLocation(FMath::Lerp(Landing, Home, T));
		if (T < 1)
			return;
		Flight = EFlight::Roost;
		break;
	}
	}
	Age = 0;
}
