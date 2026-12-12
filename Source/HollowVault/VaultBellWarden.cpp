#include "VaultBellWarden.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

AVaultBellWarden::AVaultBellWarden()
{
	Tags.Add(TEXT("BellWarden"));
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Bronze casing"));
	Hull->SetBoxExtent({43, 52, 109});
	Hull->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Hull->CanCharacterStepUpOn = ECB_No;
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Bell Warden");
	Life->Health = 60;
	Life->Deflection = TEXT("Bronze casing closed");
	Life->RewardSource = TEXT("Belfry.Warden");
	Life->RewardXP = 25;

	auto CastPart = [this](const TCHAR* Name, USceneComponent* Parent, FVector Offset, int32 Index = 0) {
		const FString PartName = FString::Printf(TEXT("%s%d"), Name, Index);
		auto* Part = CreateDefaultSubobject<UStaticMeshComponent>(*PartName);
		Part->SetupAttachment(Parent);
		Part->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Belfry/Warden/%s"), Name)));
		Part->SetRelativeLocation(Offset);
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Part;
	};
	Pedestal = CastPart(TEXT("Pedestal"), Hull, {0, 0, -109});
	Casing = CastPart(TEXT("Carillon"), Pedestal, {0, 0, 86});
	Crown = CastPart(TEXT("Mourner"), Casing, {0, 0, 85});
	for (int32 I = 0; I < 2; ++I)
	{
		const FVector Pin(0, I ? -59 : 59, 69);
		auto& Arm = Arms[I];
		Arm.Cap = CastPart(TEXT("Canopy"), Casing, Pin, I);
		Arm.Upper = CastPart(TEXT("Hinge"), Casing, Pin, I);
		Arm.Cuff = CastPart(TEXT("Bracer"), Arm.Upper, {0, 0, -40}, I);
		Arm.Hand = CastPart(TEXT("Knuckles"), Arm.Cuff, {0, 0, -37}, I);
	}
	CastPart(TEXT("Clapper"), Arms[0].Hand, FVector::ZeroVector);
	Wave = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Floor resonance"));
	Wave->SetupAttachment(Hull);
	Wave->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Belfry/TollWave.TollWave")));
	Wave->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Wave->SetRelativeLocation({0, 0, -106});
	Wave->SetCastShadow(false);
	Wave->ComponentTags.Add(TEXT("FloorPulse"));
	Call = LoadObject<USoundBase>(nullptr, TEXT("/Game/Belfry/HammerCall.HammerCall"));
	Impact = LoadObject<USoundBase>(nullptr, TEXT("/Game/Belfry/BurialPeal.BurialPeal"));
}
double AVaultBellWarden::WaveRadius() const
{
	return Wave->IsVisible() ? Wave->Bounds.BoxExtent.X : 0;
}
bool AVaultBellWarden::IsStanding() const
{
	return Life->Health > 0;
}
void AVaultBellWarden::BeginPlay()
{
	Super::BeginPlay();
	Life->OnHit.AddUObject(this, &AVaultBellWarden::Hit);
	Life->OnCheckpointRestore.AddUObject(this, &AVaultBellWarden::Restore);
	Life->Deflect.BindLambda([this](int32, const FVector&) { return Stroke != EStroke::Recover; });
	Restore(Life->Health);
}
void AVaultBellWarden::Restore(int32 Health)
{
	Stroke = EStroke::Waiting;
	Age = 0;
	bWavePassed = false;
	Wave->SetVisibility(false);
	Pedestal->SetRelativeLocationAndRotation({0, 0, Health > 0 ? -109. : -65.},
	                                         FRotator(Health > 0 ? 0 : 90, 164, 0));
	Pose(0, 0);
	if (Health <= 0)
	{
		Arms[0].Pose(15, -8, 21, 5);
		Arms[1].Pose(-12, 6, 9, 5);
	}
	SetActorEnableCollision(Health > 0);
	SetActorTickEnabled(Health > 0);
}
void AVaultBellWarden::Pose(float Raise, float StrokeDepth)
{
	// The outer bell stays on the flags. Drop the shoulder pin with the inner
	// drum so the clapper lip (82 cm below the hand) lands flat at the peal.
	Casing->SetRelativeLocationAndRotation({0, 0, 86 + 5 * (Raise - StrokeDepth)},
	                                       FRotator(6 * Raise - 10 * StrokeDepth, 0, 0));
	Crown->SetRelativeRotation(FRotator(-5 - 7 * Raise - 5 * StrokeDepth, 8 * Raise - 4 * StrokeDepth, 0));
	Arms[0].Pose(21 + 7 * Raise - 7 * StrokeDepth, 13 + 74 * Raise - 5 * StrokeDepth,
	             73 + 64 * Raise - 20 * StrokeDepth, 18 + 96 * Raise - 8 * StrokeDepth);
	Arms[1].Pose(-19 - 20 * StrokeDepth, 5 - 22 * Raise + 17 * StrokeDepth,
	             52 + 30 * Raise - 21 * StrokeDepth, 13 + 28 * Raise - 17 * StrokeDepth);
}
void AVaultBellWarden::Hit(int32 Remaining, int32)
{
	if (Remaining <= 0)
	{
		Restore(0);
		UGameplayStatics::PlaySoundAtLocation(this, Call, GetActorLocation(), .8f, .62f);
	}
}
void AVaultBellWarden::Tick(float Delta)
{
	Super::Tick(Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero || Hero->IsDefeated())
		return;
	const FVector Player = Hero->GetActorLocation();
	// Only the bell floor resonates. Leaving the room resets the swing and preserves wounds.
	if (Player.X < 4720 || Player.X > 6250 || Player.Y < -2290 || Player.Y > -990)
	{
		if (Stroke != EStroke::Waiting)
			Restore(Life->Health);
		return;
	}
	Age += Delta;
	switch (Stroke)
	{
	case EStroke::Waiting:
		Stroke = EStroke::Lift;
		Wave->SetRelativeScale3D({.65, .65, 1});
		Wave->SetVisibility(true);
		UGameplayStatics::PlaySoundAtLocation(this, Call, GetActorLocation());
		break;
	case EStroke::Lift: {
		const float T = FMath::Min(1.f, Age / 1.65f);
		const float Drop = FMath::Square(FMath::Clamp((Age - 1.4f) / .25f, 0.f, 1.f));
		Pose(FMath::SmoothStep(0.f, 1.34f, Age) - Drop, Drop);
		const double Radius = .65 + .18 * FMath::Sin(T * PI);
		Wave->SetRelativeScale3D({Radius, Radius, 1});
		if (T < 1)
			return;
		UGameplayStatics::PlaySoundAtLocation(this, Impact, GetActorLocation(), .8f, .75f);
		Stroke = EStroke::Pulse;
		bWavePassed = false;
		break;
	}
	case EStroke::Pulse: {
		const float Rebound = FMath::Clamp(Age / .34f, 0.f, 1.f);
		Pose(0, 1 - .34f * FMath::Sin(PI * Rebound));
		const double Radius = 65 + 640 * Age;
		Wave->SetRelativeScale3D({Radius / 100., Radius / 100., 1});
		if (!bWavePassed && FVector::Dist2D(Player, GetActorLocation()) <= Radius)
		{
			bWavePassed = true;
			const FVector Floor(0, 0, 30);
			const FVector Centre = GetActorLocation();
			FCollisionQueryParams Cover(NAME_None, false, this);
			Cover.AddIgnoredActor(Hero);
			const bool bCovered = GetWorld()->LineTraceTestByChannel(FVector(Centre.X, Centre.Y, 0) + Floor,
			                                                         FVector(Player.X, Player.Y, 0) + Floor,
			                                                         ECC_Visibility, Cover);
			if (!bCovered)
			{
				Hero->MeetEnemy(*this);
				Hero->ReceiveImpact(24);
			}
		}
		if (Radius < 1540)
			return;
		Wave->SetVisibility(false);
		Stroke = EStroke::Recover;
		break;
	}
	case EStroke::Recover:
		Pose(0, 1 - FMath::SmoothStep(.2f, 5.6f, Age));
		if (Age < 6)
			return;
		Stroke = EStroke::Waiting;
		break;
	}
	Age = 0;
}
