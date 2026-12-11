#include "VaultCamp.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundWave.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const FVector Hearth(850, -195, 0);
template <class T> T* Asset(const TCHAR* Directory, const TCHAR* Name)
{
	ConstructorHelpers::FObjectFinder<T> Found(*FString::Printf(TEXT("%s/%s.%s"), Directory, Name, Name));
	return Found.Object;
}
} // namespace

AVaultCamp::AVaultCamp()
{
	PrimaryActorTick.bCanEverTick = true;
	for (const TCHAR* Name : {TEXT("Crate"), TEXT("Bucket"), TEXT("Billet"), TEXT("Hearth"), TEXT("Lantern"),
	                          TEXT("Rubble0"), TEXT("Rubble1"), TEXT("Rubble2")})
		Meshes.Add(Name, Asset<UStaticMesh>(TEXT("/Game/Camp"), Name));
	for (const TCHAR* Name : {TEXT("Sphere"), TEXT("Plane")})
		Meshes.Add(Name, Asset<UStaticMesh>(TEXT("/Engine/BasicShapes"), Name));
	for (const TCHAR* Name : {TEXT("M_Flame"), TEXT("M_Dust"), TEXT("M_Ember")})
		Finishes.Add(Name, Asset<UMaterialInterface>(TEXT("/Game/Camp"), Name));

	for (const TCHAR* Name : {TEXT("Crackle"), TEXT("Draught"), TEXT("Gallery"), TEXT("Step0"), TEXT("Step1"),
	                          TEXT("Step2"), TEXT("Step3"), TEXT("Step4"), TEXT("Step5")})
		Sounds.Add(Name, Asset<USoundWave>(TEXT("/Game/Camp"), Name));
}

void AVaultCamp::Ambience(FName Name, FVector Position, float Radius, float Falloff, float Volume)
{
	auto* Source = NewObject<UAudioComponent>(this);
	Source->bAutoActivate = false;
	Source->SetSound(Sounds.FindChecked(Name));
	Source->SetWorldLocation(Position);
	Source->bOverrideAttenuation = true;
	auto& Attenuation = Source->AttenuationOverrides;
	Attenuation.bSpatialize = true;
	Attenuation.AttenuationShapeExtents = FVector(Radius, 0, 0);
	Attenuation.FalloffDistance = Falloff;
	Attenuation.DistanceAlgorithm = EAttenuationDistanceModel::NaturalSound;
	Attenuation.dBAttenuationAtMax = -38;
	Source->SetVolumeMultiplier(Volume);
	Source->RegisterComponent();
	Source->Play();
}

void AVaultCamp::BeginPlay()
{
	Super::BeginPlay();
	auto Place = [this](FName Name, FVector Position, FVector Scale = FVector::OneVector,
	                    FRotator Rotation = FRotator::ZeroRotator, FName Finish = NAME_None) {
		auto* Part = NewObject<UStaticMeshComponent>(this);
		Part->SetStaticMesh(Meshes.FindChecked(Name));
		if (!Finish.IsNone())
			Part->SetMaterial(0, Finishes.FindChecked(Finish));
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Part->SetWorldTransform(FTransform(Rotation, Position, Scale));
		Part->RegisterComponent();
		return Part;
	};
	auto Light = [this](FVector Position, float Power, float Radius) {
		auto* Lamp = NewObject<UPointLightComponent>(this);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(Position);
		Lamp->SetIntensity(Power);
		Lamp->SetSourceRadius(16);
		Lamp->SetAttenuationRadius(Radius);
		Lamp->SetLightColor({1, .31f, .065f});
		Lamp->RegisterComponent();
		return Lamp;
	};
	Place(TEXT("Hearth"), Hearth - FVector(0, 0, 5));
	auto Block = [this](FVector Centre, FVector Extent, float Yaw = 0) {
		auto* Guard = NewObject<UBoxComponent>(this);
		Guard->SetBoxExtent(Extent);
		Guard->SetWorldLocationAndRotation(Centre, FRotator(0, Yaw, 0));
		Guard->SetCollisionProfileName(TEXT("BlockAll"));
		Guard->CanCharacterStepUpOn = ECB_No;
		Guard->RegisterComponent();
	};
	Block(Hearth + FVector(0, 0, 33), {48, 48, 34});
	Fire = Light(Hearth + FVector(0, 0, 83), 4200, 950);
	Flames = Place(TEXT("Plane"), Hearth + FVector(0, 0, 48), {.86, 1.01, 1}, {0, 0, 90}, TEXT("M_Flame"));
	Flames->SetCastShadow(false);
	FRandomStream Random(41);
	for (int i = 0; i < 8; ++i)
	{
		double Angle = i * 2.4;
		Place(TEXT("Billet"), Hearth + FVector(17 * cos(Angle), 17 * sin(Angle), 15 + i * 1.4),
		      {1, .93, Random.FRandRange(.76, 1.07)},
		      {Random.FRandRange(54, 75), FMath::RadiansToDegrees(Angle) + 18, Random.FRandRange(0, 360)});
	}
	for (int i = 0; i < 42; ++i)
	{
		Place(TEXT("Sphere"),
		      Hearth +
		          FVector(Random.FRandRange(-21, 21), Random.FRandRange(-21, 21), Random.FRandRange(11, 19)),
		      {.054, .032, .015}, FRotator::ZeroRotator, TEXT("M_Ember"))
		    ->SetCastShadow(false);
	}
	Place(TEXT("Crate"), {1030, -320, 0}, FVector::OneVector, {0, -13, 0});
	Block({1030, -320, 15}, {35, 17, 15}, -13);
	Block({974, -287, 22}, {15, 15, 22});
	Place(TEXT("Bucket"), {974, -287, 0}, FVector::OneVector, {0, 37, 0});
	for (FVector Position : {FVector(1460, 188, 0), FVector(340, -210, 0), FVector(1045, -323, 30)})
	{
		Place(TEXT("Lantern"), Position, FVector::OneVector, {0, Random.FRandRange(-60, 60), 0})
		    ->SetCastShadow(false);
		Block(Position + FVector(0, 0, 22), {10, 10, 22});
		Light(Position + FVector(0, 0, 29), 360, 425);
	}
	for (double X : {550., 900., 1250.})
		for (int Side : {-1, 1})
		{
			if (Side < 0 && X <= 900)
				continue;
			for (int i = 0; i < 33; ++i)
			{
				double Size = i < 3 ? Random.FRandRange(.22, .52) : Random.FRandRange(.025, .16);
				Place(*FString::Printf(TEXT("Rubble%d"), i % 3),
				      {X + Random.FRandRange(-106, 106), Side * Random.FRandRange(245, 460), -Size * 13},
				      FVector(Size), {0, Random.FRandRange(-180, 180), 0});
			}
		}
	auto* Fog = NewObject<UExponentialHeightFogComponent>(this);
	Fog->SetFogDensity(.042f);
	Fog->SetFogInscatteringColor({.085f, .12f, .18f});
	Fog->SetVolumetricFog(true);
	Fog->SetVolumetricFogDistance(3200);
	Fog->SetVolumetricFogExtinctionScale(1.9f);
	Fog->RegisterComponent();
	auto* Shaft = NewObject<USpotLightComponent>(this);
	Shaft->SetMobility(EComponentMobility::Movable);
	Shaft->SetWorldLocationAndRotation({760, 315, 630}, FRotator(-58, -68, 0));
	Shaft->SetInnerConeAngle(9);
	Shaft->SetOuterConeAngle(22);
	Shaft->SetIntensity(44000);
	Shaft->SetAttenuationRadius(1400);
	Shaft->SetLightColor({.48f, .72f, 1});
	Shaft->SetVolumetricScatteringIntensity(4);
	Shaft->RegisterComponent();
	auto Motes = [this](FName Finish, int Count) {
		auto* Part = NewObject<UInstancedStaticMeshComponent>(this);
		Part->SetMobility(EComponentMobility::Movable);
		Part->SetStaticMesh(Meshes.FindChecked(TEXT("Sphere")));
		Part->SetMaterial(0, Finishes.FindChecked(Finish));
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Part->SetCastShadow(false);
		Part->RegisterComponent();
		for (int i = 0; i < Count; ++i)
			Part->AddInstance(FTransform(FRotator::ZeroRotator, FVector::ZeroVector, FVector::ZeroVector));
		return Part;
	};
	Sparks = Motes(TEXT("M_Ember"), 23);
	Dust = Motes(TEXT("M_Dust"), 110);
	Ambience(TEXT("Crackle"), Hearth + FVector(0, 0, 42), 160, 1250, .95f);
	Ambience(TEXT("Draught"), {700, 385, 470}, 380, 2300, .21f);
	Ambience(TEXT("Gallery"), {1780, 90, 160}, 210, 2200, .52f);
}

void AVaultCamp::Footfalls()
{
	auto* Player = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (!Player)
		return;
	FVector Here = Player->GetActorLocation();
	float Travel = FVector::Dist2D(Here, Previous);
	Previous = Here;
	if (!Player->GetCharacterMovement()->IsMovingOnGround() || Travel > 100 || Travel < .001f)
	{
		StepProgress = .5f;
		return;
	}
	float Speed = Player->GetVelocity().Size2D();
	// Count fractions of a step so slowing down cannot trigger an extra footfall.
	float Stride = FMath::Clamp(60.f + Speed * .23f, 75.f, 185.f);
	StepProgress += Travel / Stride;
	if (StepProgress < 1)
		return;
	StepProgress -= 1;
	// Recordings are paired L/R. Avoid the last take on each foot.
	int& Take = LastTake[Foot];
	Take = Take < 0 ? FMath::RandRange(0, 2) : (Take + FMath::RandRange(1, 2)) % 3;
	auto* Sound = Sounds.FindChecked(*FString::Printf(TEXT("Step%d"), 2 * Take + Foot)).Get();
	Foot = 1 - Foot;
	const float Pace = FMath::Clamp(Speed / 550.f, 0.f, 1.f);
	UGameplayStatics::PlaySound2D(this, Sound, .09f + .59f * Pace,
	                              .91f + .13f * Pace + FMath::FRandRange(-.025f, .025f));
}

void AVaultCamp::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Footfalls();
	double T = GetWorld()->TimeSeconds;
	Fire->SetIntensity(4200 + 250 * sin(8 * T) + 250 * sin(13 * T) + 160 * sin(22 * T));
	Fire->SetWorldLocation(Hearth + FVector(2 * sin(T * 4), 2 * cos(T * 3), 81 + 3 * sin(T * 9)));
	if (auto* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		double Yaw = (Hearth - Camera->GetCameraLocation()).Rotation().Yaw;
		Flames->SetWorldRotation(FRotator(0, Yaw + 90, 90));
	}
	for (int i = 0; i < Sparks->GetInstanceCount(); ++i)
	{
		double Age = FMath::Frac(i * .618 + T * (.26 + .05 * (i % 5)));
		FVector P =
		    Hearth + FVector(18 * sin(i * 4 + Age * 4), 13 * cos(i + Age * 5), 26 + Age * (96 + i * 4));
		Sparks->UpdateInstanceTransform(
		    i, FTransform(FRotator::ZeroRotator, P, FVector(.003, .003, .009) * sin(UE_PI * Age)), false,
		    i + 1 == Sparks->GetInstanceCount(), true);
	}
	for (int i = 0; i < Dust->GetInstanceCount(); ++i)
	{
		FVector P(770 + 220 * sin(43 * i) + 15 * cos(T * .4 + i),
		          120 + 195 * cos(17 * i) + 17 * sin(T * .5 + i),
		          265 + 210 * sin(13 * i) + 11 * sin(T * .31 + i));
		Dust->UpdateInstanceTransform(i, FTransform(FRotator::ZeroRotator, P, FVector(.0026)), false,
		                              i + 1 == Dust->GetInstanceCount(), true);
	}
}
