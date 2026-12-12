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
	Life->RewardSource = TEXT("Keeper");
	Life->RewardXP = 100;
	auto Part = [this](const TCHAR* Asset, USceneComponent* Parent, const TCHAR* Suffix = TEXT("")) {
		auto* Mesh =
		    CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("%s%s"), Asset, Suffix));
		Mesh->SetupAttachment(Parent);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		const FString Path = FString::Printf(TEXT("/Game/Keeper/Raiment/%s.%s"), Asset, Asset);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, *Path));
		return Mesh;
	};
	Body = Part(TEXT("Shroud"), Hull);
	Train = Part(TEXT("Train"), Body);
	Head = Part(TEXT("Crown"), Body);
	Head->SetRelativeLocation({-4, 0, 58});
	for (int Side : {-1, 1})
	{
		const TCHAR* Name = Side < 0 ? TEXT("Left") : TEXT("Right");
		auto* Sleeve = Part(TEXT("Sleeve"), Body, Name);
		Sleeve->SetRelativeLocation({0, Side * 41., 30});
		auto* Cuff = Part(TEXT("Cuff"), Sleeve, Name);
		Cuff->SetRelativeLocation({0, 0, -34});
		auto* Hand = Part(TEXT("Hand"), Cuff, Name);
		Hand->SetRelativeLocation({0, 0, -29});
		Hand->SetRelativeScale3D({1, double(Side), 1});
		auto& Arm = ShroudArms[Side < 0 ? 0 : 1];
		Arm.Sleeve = Sleeve;
		Arm.Cuff = Cuff;
		Arm.Hand = Hand;
	}
	Ember = CreateDefaultSubobject<UPointLightComponent>(TEXT("Ember"));
	Ember->SetupAttachment(Body);
	Ember->SetRelativeLocation({-63, 0, 41});
	Ember->SetAttenuationRadius(240);
	Ember->SetCastShadows(false);
}
void AVaultKeeper::BeginPlay()
{
	Life->Health = Form.Health;
	Super::BeginPlay();
	WakeSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Wake.Wake"));
	WarningSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Call.Call"));
	FallSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Fall.Fall"));
	BreathSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Keeper/Breath.Breath"));
	Home = GetActorLocation();
	Approach = -GetActorForwardVector();
	Life->Label = Form.Label;
	Life->OnCheckpointRestore.AddUObject(this, &AVaultKeeper::RestoreEncounter);
	Life->OnHit.AddUObject(this, &AVaultKeeper::React);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(180, 0, 0);
	Range->Attenuation.FalloffDistance = 1150;
	Ember->SetLightColor(Form.Glow);
	Pose(0);
}
void AVaultKeeper::RestoreEncounter(int32 RestoredHealth)
{
	const bool Alive = RestoredHealth > 0;
	SetActorHiddenInGame(!Alive);
	SetActorTickEnabled(Alive);
	SetActorEnableCollision(Alive);
	SetActorLocationAndRotation(Home, (-Approach).Rotation());
	Lift = Flinch = Breath = 0;
	Enter(Alive ? EPhase::Sleep : EPhase::Fallen);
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
	SetActorEnableCollision(false);
	Call(FallSound);
	if (Gate)
	{
		Gate->Unlock();
		Gate->Open();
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
float AVaultKeeper::Downswing() const
{
	return Phase == EPhase::Warn ? FMath::SmoothStep(.8f * Form.Warning, Form.Warning, Age) : 0.f;
}
float AVaultKeeper::RaiseFraction() const
{
	const float Wind =
	    Phase == EPhase::Warn ? FMath::Clamp(Age / FMath::Max(Form.Warning, .01f), 0.f, 1.f) : 0;
	return FMath::SmoothStep(0.f, .72f, Wind) * (1 - Downswing());
}
void AVaultKeeper::Pose(float Delta)
{
	const float Wave = FMath::Sin(GetWorld()->GetTimeSeconds() * 2.7f);
	Lift = FMath::FInterpConstantTo(Lift, Phase == EPhase::Sleep || Phase == EPhase::Return ? 0.f : 1.f,
	                                Delta, 1.f);
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, 1.4f, Age) : 0;
	const float Recoil = FMath::Sin(PI * Flinch / .34f) * RecoilStrength;
	const float Swing = Phase == EPhase::Recover ? 1 - FMath::SmoothStep(0.f, .68f, Age) : Downswing();
	const float Raise = RaiseFraction();
	const float Rise = FMath::SmoothStep(0.f, 1.f, Lift);
	Body->SetRelativeLocation({12 * Recoil - 12 * Swing, 0, 8 + 16 * Rise + 3 * Wave - 420 * Fall});
	Body->SetRelativeRotation(
	    FRotator(9 * (1 - Rise) - 19 * Recoil + 10 * Swing + 35 * Fall, 0, 4 * Wave + 65 * Fall));
	// The bowed head uncurls. The train drifts behind the waist through the sweep.
	Head->SetRelativeRotation(
	    FRotator(20 - 12 * Rise - 4 * Raise - 15 * Recoil + 11 * Fall, 5 * Wave, -2 * Wave));
	Train->SetRelativeRotation(FRotator(6 * Rise + 9 * Swing + 13 * Recoil, -5 * Wave, -4 * Wave));
	for (int i = 0; i < 2; ++i)
	{
		const float Side = i ? 1.f : -1.f;
		const float Drift = Side * 5 * Wave * (1 - Raise);
		ShroudArms[i].Sleeve->SetRelativeRotation(FRotator(-8 * Rise + Drift - 57 * Raise - 38 * Swing,
		                                                   Side * (9 * Raise + 24 * Swing),
		                                                   Side * (-11 - 10 * Raise - 23 * Fall)));
		ShroudArms[i].Cuff->SetRelativeRotation(
		    FRotator(-11 - 12 * Rise - 41 * Raise - 7 * Swing - Drift - 12 * Recoil,
		             Side * (6 * Raise + 11 * Swing), Side * 12 * Raise));
		ShroudArms[i].Hand->SetRelativeRotation(FRotator(9 - 19 * Rise + 23 * Raise + 26 * Swing + 24 * Fall,
		                                                 Side * (14 * Raise + 9 * Wave),
		                                                 Side * (6 + 7 * Raise)));
	}
	Ember->SetIntensity((1 - Fall) * (15 + 67 * Lift + 245 * Raise + 170 * Recoil));
}
