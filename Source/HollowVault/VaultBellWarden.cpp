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
	auto* Casing = CreateDefaultSubobject<UBoxComponent>(TEXT("Bronze casing"));
	Casing->SetBoxExtent({43, 52, 109});
	Casing->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Casing->CanCharacterStepUpOn = ECB_No;
	SetRootComponent(Casing);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Bell Warden");
	Life->Health = 60;
	Life->Deflection = TEXT("Bronze casing closed");
	Life->RewardSource = TEXT("Belfry.Warden");
	Life->RewardXP = 25;

	auto CastPart = [this](const TCHAR* Name, const TCHAR* Path, FVector Offset) {
		auto* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Part->SetupAttachment(RootComponent);
		Part->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, Path));
		Part->SetRelativeLocation(Offset);
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Part;
	};
	Armour = CastPart(TEXT("Riveted bell armour"), TEXT("/Game/Belfry/BellWarden.BellWarden"), {0, 0, -109});
	Hammer = CastPart(TEXT("Striker arm"), TEXT("/Game/Belfry/TollHammer.TollHammer"), {0, -55, 45});
	Wave = CastPart(TEXT("Floor resonance"), TEXT("/Game/Belfry/TollWave.TollWave"), {0, 0, -106});
	Hammer->SetupAttachment(Armour);
	Hammer->SetRelativeLocation({0, -55, 154});
	Wave->SetCastShadow(false);
	Wave->ComponentTags.Add(TEXT("FloorPulse"));
	Call = LoadObject<USoundBase>(nullptr, TEXT("/Game/Belfry/HammerCall.HammerCall"));
	Impact = LoadObject<USoundBase>(nullptr, TEXT("/Game/Belfry/BurialPeal.BurialPeal"));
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
	Hammer->SetRelativeRotation(FRotator::ZeroRotator);
	Wave->SetVisibility(false);
	Armour->SetRelativeRotation(FRotator(Health > 0 ? 0 : 84, 0, 0));
	Armour->SetRelativeLocation({0, 0, Health > 0 ? -109. : -72.});
	SetActorEnableCollision(Health > 0);
	SetActorTickEnabled(Health > 0);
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
	if (!Hero || Hero->IsDefeated() || Hero->HasMenu())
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
		Hammer->SetRelativeRotation(FRotator(-108 * T, 0, 0));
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
		Hammer->SetRelativeRotation(FRotator(FMath::Lerp(-108.f, 18.f, FMath::Min(1.f, Age / .18f)), 0, 0));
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
		Hammer->SetRelativeRotation(FRotator(FMath::Max(0.f, 18.f - Age * 4), 0, 0));
		if (Age < 6)
			return;
		Stroke = EStroke::Waiting;
		break;
	}
	Age = 0;
}
