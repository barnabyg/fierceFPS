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
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, Path));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Body = Part(TEXT("Body"), TEXT("/Game/Registry/Moth/Body.Body"));
	Body->SetupAttachment(RootComponent);
	WingL = Part(TEXT("Left forewing and hindwing"), TEXT("/Game/Registry/Moth/Wing.Wing"));
	WingL->SetupAttachment(Body);
	WingL->SetRelativeLocation({0, -6, 4});
	WingL->SetRelativeScale3D({1, -1, 1});
	WingR = Part(TEXT("Right forewing and hindwing"), TEXT("/Game/Registry/Moth/Wing.Wing"));
	WingR->SetupAttachment(Body);
	WingR->SetRelativeLocation({0, 6, 4});
	Shadow = Part(TEXT("Ink shadow"), TEXT("/Game/Registry/Moth/Shadow.Shadow"));
	Shadow->SetupAttachment(RootComponent);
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
void AVaultInkMoth::Pose(float Fold, float Pitch)
{
	// Pitch only the fitted figure. The aim box stays level throughout the dive.
	Body->SetRelativeRotation(FRotator(Pitch, 0, 0));
	WingL->SetRelativeRotation(FRotator(0, 0, Fold));
	WingR->SetRelativeRotation(FRotator(0, 0, -Fold));
}
double AVaultInkMoth::InkSpread() const
{
	return Shadow->IsVisible() ? Shadow->GetComponentScale().Y : 0;
}
void AVaultInkMoth::Restore(int32 Health)
{
	Flight = EFlight::Roost;
	Age = Beat = 0;
	SetActorLocationAndRotation(Home, FRotator(0, 90, 0));
	Pose(72, -12);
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
	if (!Hero || Hero->IsDefeated())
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
	case EFlight::Roost: {
		const float Open = FMath::SmoothStep(.58f, 1.28f, Age);
		Pose(72 - 48 * Open + 4 * FMath::Sin(Age * 11), -12 + 18 * Open);
		if (Age < 1.4f)
			return;
		Landing = {Player.X, Player.Y, 26};
		SetActorRotation(FRotator(0, (Landing - Home).Rotation().Yaw, 0));
		Shadow->SetWorldLocationAndRotation(FVector(Player.X, Player.Y, 1.5), GetActorRotation());
		Shadow->SetWorldScale3D(FVector(1.1, 1.1, 1));
		Shadow->SetVisibility(true);
		UGameplayStatics::PlaySoundAtLocation(this, Wingbeat, Landing);
		Flight = EFlight::Mark;
		break;
	}
	case EFlight::Mark: {
		const float Stroke = FMath::Sin(Age * (15 + 6 * Age) - .5f);
		const float Brace = FMath::SmoothStep(1.25f, 1.45f, Age);
		Pose(FMath::Lerp(34 + 29 * Stroke, 72.f, Brace), 6 - 3 * Stroke - 24 * Brace);
		const float Spread = 1.1f + .18f * Age;
		Shadow->SetWorldScale3D(FVector(Spread, Spread, 1));
		if (Age < 1.45f)
			return;
		Flight = EFlight::Dive;
		break;
	}
	case EFlight::Dive: {
		const float T = FMath::Min(1.f, Age / .42f);
		SetActorLocation(FMath::Lerp(Home, Landing, T * T));
		// The gold outline folds in with the rush. Keep its centre fixed
		// until the feet touch down, even if the player steps clear.
		constexpr float RushAt = .15f;
		if (Age >= RushAt && Age - Delta < RushAt)
			UGameplayStatics::PlaySoundAtLocation(this, Swoop, GetActorLocation(), .8f, 1.45f);
		const float Fold = FMath::SmoothStep(RushAt, .27f, Age);
		Shadow->SetWorldScale3D({1.36, 1.36 - .82 * Fold, 1});
		const float Flare = FMath::SmoothStep(.74f, 1.f, T);
		Pose(72 - 75 * Flare, (-18 - 19 * FMath::Sin(PI * T)) * (1 - Flare));
		if (T < 1)
			return;
		Shadow->SetVisibility(false);
		if (FVector::Dist2D(Player, Landing) < 76 && Player.Z < 170)
		{
			Hero->MeetEnemy(*this);
			Hero->ReceiveImpact(24);
		}
		UGameplayStatics::PlaySoundAtLocation(this, Thud, Landing, .55f, 1.4f);
		Flight = EFlight::Landed;
		break;
	}
	case EFlight::Landed:
		Pose(7 + 3 * FMath::Sin(Beat * 4) - 10 * FMath::Exp(-Age * 8) * FMath::Cos(Age * 24), 0);
		if (Age < 2.2f)
			return;
		Flight = EFlight::Rise;
		break;
	case EFlight::Rise: {
		const float T = FMath::Min(1.f, Age / .8f);
		const float Close = FMath::SmoothStep(.75f, 1.f, T);
		Pose(FMath::Lerp(31 - 27 * FMath::Cos(Age * 23), 72.f, Close), -12 * Close);
		SetActorLocation(FMath::Lerp(Landing, Home, T));
		if (T < 1)
			return;
		Flight = EFlight::Roost;
		break;
	}
	}
	Age = 0;
}
