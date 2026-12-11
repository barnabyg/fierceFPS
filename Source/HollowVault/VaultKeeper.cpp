#include "VaultKeeper.h"
#include "VaultCharacter.h"
#include "VaultDoor.h"
#include "VaultVitality.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

AVaultKeeper::AVaultKeeper()
{
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Hull"));
	Hull->InitCapsuleSize(47, 108);
	Hull->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Hull->CanCharacterStepUpOn = ECB_No;
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent, const TCHAR* Asset) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, Asset));
		return Mesh;
	};
	Body = Part(TEXT("Shroud"), Hull, TEXT("/Game/Keeper/Shroud.Shroud"));
	Head = Part(TEXT("Crown"), Body, TEXT("/Game/Keeper/Crown.Crown"));
	Head->SetRelativeLocation({-5, 0, 64});
	for (int Side : {-1, 1})
	{
		auto* Arm = Part(Side < 0 ? TEXT("Left") : TEXT("Right"), Body, TEXT("/Game/Keeper/Hand.Hand"));
		Arm->SetRelativeLocation({0, Side * 43., 34});
		Arms.Add(Arm);
	}
	Ember = CreateDefaultSubobject<UPointLightComponent>(TEXT("Ember"));
	Ember->SetupAttachment(Body);
	Ember->SetRelativeLocation({-63, 0, 41});
	Ember->SetAttenuationRadius(240);
	Ember->SetCastShadows(false);
}
void AVaultKeeper::BeginPlay()
{
	Super::BeginPlay();
	GateSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/Lift.Lift"));
	WakeSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Wake.Wake"));
	WarningSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Call.Call"));
	FallSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Fall.Fall"));
	BreathSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Breath.Breath"));
	Home = GetActorLocation();
	Approach = -GetActorForwardVector();
	Life->Health = Form.Health;
	Life->Label = Form.Label;
	Life->OnHit.AddUObject(this, &AVaultKeeper::React);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(180, 0, 0);
	Range->Attenuation.FalloffDistance = 1150;
	Ember->SetLightColor(Form.Glow);
	Pose(0);
}
void AVaultKeeper::ResetEncounter()
{
	if (Phase == EPhase::Fallen)
	{
		SetActorHiddenInGame(false);
		SetActorTickEnabled(true);
		SetActorEnableCollision(true);
		if (Gate)
			Gate->RestoreClosed();
	}
	SetActorLocationAndRotation(Home, (-Approach).Rotation());
	Life->Health = Form.Health;
	Lift = Flinch = Breath = 0;
	Enter(EPhase::Sleep);
	Pose(0);
}
void AVaultKeeper::Call(USoundWave* Sound, float Volume)
{
	UGameplayStatics::PlaySoundAtLocation(this, Sound, GetActorLocation(), Volume, Form.Voice, 0, Range);
}
void AVaultKeeper::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	if (Next == EPhase::Wake)
		Call(WakeSound);
	if (Next == EPhase::Warn)
		Call(WarningSound, .8f);
}
void AVaultKeeper::React(int32 Remaining, int32 Stagger)
{
	RecoilStrength = FMath::Clamp(Stagger / 2.f, 0.f, 2.f);
	Flinch = .34f;
	if (Remaining)
		return;
	Enter(EPhase::Fallen);
	if (auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
		Hero->AwardExperience(TEXT("Keeper"), 100);
	SetActorEnableCollision(false);
	Call(FallSound);
	if (Gate)
	{
		Gate->Unlock();
		Gate->Open();
		UGameplayStatics::PlaySoundAtLocation(this, GateSound, Gate->GetActorLocation(), 1, 1, 0, Range);
	}
}
void AVaultKeeper::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Flinch = FMath::Max(0.f, Flinch - Delta);
	if (Phase == EPhase::Fallen)
	{
		Pose(Delta);
		if (Age >= 1.4f)
		{
			SetActorHiddenInGame(true);
			SetActorTickEnabled(false);
		}
		return;
	}
	Breath -= Delta;
	if (Breath <= 0)
	{
		Call(BreathSound, .46f);
		Breath = 4.5f;
	}
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero || Hero->IsDefeated())
		return;
	const FVector Player = Hero->GetActorLocation();
	const bool Inside = FVector::DotProduct(Player - Home, Approach) < RetreatDistance;
	if (!Inside && Phase != EPhase::Sleep && Phase != EPhase::Return)
		Enter(EPhase::Return);
	if (Inside && (Phase == EPhase::Sleep || Phase == EPhase::Return))
	{
		Hero->RememberSeal(*this, Home + Approach * (RetreatDistance + 100));
		Enter(EPhase::Wake);
	}
	const FVector Position = GetActorLocation();
	auto Face = [this](FVector Direction) { SetActorRotation(FRotator(0, (-Direction).Rotation().Yaw, 0)); };
	auto Move = [this, Delta](FVector Direction, double Distance) {
		AddActorWorldOffset(Direction.GetSafeNormal2D() * FMath::Min(Distance, double(Form.Speed * Delta)),
		                    true);
	};
	const FVector Offset = Player - Position;
	const double Distance = Offset.Size2D();
	auto Clear = [&]() {
		FHitResult Hit;
		return !GetWorld()->LineTraceSingleByChannel(Hit, Position, Player, ECC_Visibility,
		                                             FCollisionQueryParams(NAME_None, false, this)) ||
		       Hit.GetActor() == Hero;
	};
	switch (Phase)
	{
	case EPhase::Return:
		if (FVector::Dist2D(Home, Position) < 2)
		{
			Face(Approach);
			Enter(EPhase::Sleep);
		}
		else
			Move(Home - Position, FVector::Dist2D(Home, Position));
		break;
	case EPhase::Wake:
		Face(Offset);
		if (Age >= 1.15f)
			Enter(EPhase::Chase);
		break;
	case EPhase::Chase:
		Face(Offset);
		if (Distance <= 140 && Clear())
			Enter(EPhase::Warn);
		else
			Move(Offset, FMath::Max(0., Distance - 120));
		break;
	case EPhase::Warn:
		// Commit to a direction. Stepping behind the sweep or out of reach avoids it.
		if (Age >= Form.Warning)
		{
			if (Distance < 178 &&
			    FVector::DotProduct(-GetActorForwardVector(), Offset.GetSafeNormal2D()) > .25 && Clear())
				Hero->ReceiveImpact(Form.Damage);
			Enter(EPhase::Recover);
		}
		break;
	case EPhase::Recover:
		if (Age > .94f)
			Enter(EPhase::Chase);
		break;
	default:
		break;
	}
	Pose(Delta);
}
void AVaultKeeper::Pose(float Delta)
{
	const float Wave = FMath::Sin(GetWorld()->GetTimeSeconds() * 2.7f);
	Lift = FMath::FInterpConstantTo(Lift, Phase == EPhase::Sleep || Phase == EPhase::Return ? 0.f : 1.f,
	                                Delta, 1.f);
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, 1.4f, Age) : 0;
	const float Recoil = FMath::Sin(PI * Flinch / .34f) * RecoilStrength;
	const float Wind =
	    Phase == EPhase::Warn ? FMath::Clamp(Age / FMath::Max(Form.Warning, .01f), 0.f, 1.f) : 0;
	const float Swing =
	    Phase == EPhase::Recover ? 1 - FMath::SmoothStep(0.f, .68f, Age) : FMath::SmoothStep(.8f, 1.f, Wind);
	const float Raise = FMath::SmoothStep(0.f, .72f, Wind) * (1 - Swing);
	Body->SetRelativeLocation({12 * Recoil - 22 * Swing, 0, 8 + 20 * Lift + 4 * Wave - 420 * Fall});
	Body->SetRelativeRotation(
	    FRotator(9 * (1 - Lift) - 19 * Recoil + 12 * Swing + 35 * Fall, 0, 4 * Wave + 65 * Fall));
	Head->SetRelativeRotation(FRotator(22 * (1 - Lift) - 11 * Raise - 17 * Recoil, 6 * Wave, 3 * Wave));
	for (int i = 0; i < 2; ++i)
	{
		const float Side = i ? 1.f : -1.f;
		Arms[i]->SetRelativeRotation(FRotator(-16 * Lift + Side * 8 * Wave - 120 * Raise - 70 * Swing,
		                                      Side * (19 * Swing - 14 * Raise),
		                                      Side * (-12 - 34 * Raise - 26 * Fall)));
	}
	Ember->SetIntensity((1 - Fall) * (19 + 95 * Lift + 560 * Raise + 340 * Recoil));
}
