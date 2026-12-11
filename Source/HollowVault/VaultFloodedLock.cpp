#include "VaultFloodedLock.h"
#include "VaultStonework.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"
#include "Sound/SoundAttenuation.h"

AVaultFloodedLock::AVaultFloodedLock()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Lock")));
	Water = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Water"));
	Water->SetupAttachment(RootComponent);
	Water->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Water->SetCastShadow(false);
	Gate = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Towpath gate"));
	Gate->SetupAttachment(RootComponent);
	Gate->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultFloodedLock::Build(const FVaultStonework& Stonework)
{
	Water->SetStaticMesh(Stonework.Cube);
	Water->SetMaterial(
	    0, LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Cistern/M_StillWater.M_StillWater")));
	Water->SetWorldScale3D({4.16, 15.7, .08});
	Gate->SetStaticMesh(Stonework.Cube);
	Gate->SetMaterial(0, Stonework.Timber);
	Gate->SetWorldScale3D({.18, 2.90, 2.54});
	Intake = GetWorld()->SpawnActor<AVaultSluice>(FVector(3860, -2800, 125), FRotator::ZeroRotator);
	Outfall = GetWorld()->SpawnActor<AVaultSluice>(FVector(3860, -3420, 125), FRotator::ZeroRotator);
	Intake->Build(Stonework, this, false);
	Outfall->Build(Stonework, this, true);
	Restore(EFloodLevel::High);
}
void AVaultFloodedLock::Restore(EFloodLevel Level)
{
	FloodLevel = Level;
	Position = static_cast<float>(Level);
	PositionWorks();
	SetActorTickEnabled(false);
}
void AVaultFloodedLock::Work(bool bOutfall)
{
	if (FloodLevel != (bOutfall ? EFloodLevel::Middle : EFloodLevel::High))
		return;
	FloodLevel = bOutfall ? EFloodLevel::Low : EFloodLevel::Middle;
	auto* Sound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/Grind.Grind"));
	auto* Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(250, 0, 0);
	Range->Attenuation.FalloffDistance = 800;
	UGameplayStatics::PlaySoundAtLocation(this, Sound, (bOutfall ? Outfall : Intake)->GetActorLocation(),
	                                      .65f, 1, 0, Range);
	SetActorTickEnabled(true);
}
void AVaultFloodedLock::Tick(float Delta)
{
	Super::Tick(Delta);
	const float Target = static_cast<float>(FloodLevel);
	Position = FMath::Min(Target, Position + Delta * .9f);
	PositionWorks();
	if (Position == Target)
		SetActorTickEnabled(false);
}
void AVaultFloodedLock::PositionWorks()
{
	const float First = FMath::Clamp(Position, 0.f, 1.f);
	const float Second = FMath::Clamp(Position - 1, 0.f, 1.f);
	Water->SetRelativeLocation({3209, -3100, -8. - 44. * First - 73. * Second});
	Gate->SetRelativeLocation({3410, -3530, 121. + 267. * Second});
	Intake->Turn(First);
	Outfall->Turn(Second);
}
AVaultSluice::AVaultSluice()
{
	Wheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel"));
	SetRootComponent(Wheel);
	Wheel->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultSluice::Build(const FVaultStonework& Stonework, AVaultFloodedLock* InLock, bool IsOutfall)
{
	Lock = InLock;
	bOutfall = IsOutfall;
	Wheel->SetStaticMesh(Stonework.Cylinder);
	Wheel->SetMaterial(0, Stonework.Iron);
	Wheel->SetWorldScale3D({.72, .72, .11});
	for (int Bar = 0; Bar < 2; ++Bar)
	{
		auto* Spoke = NewObject<UStaticMeshComponent>(this);
		Spoke->SetupAttachment(Wheel);
		Spoke->SetStaticMesh(Stonework.Cube);
		Spoke->SetMaterial(0, Stonework.Bronze);
		Spoke->SetRelativeTransform(
		    FTransform(FRotator(0, 90. * Bar, 0), FVector(0, 0, 65), FVector(.93, .10, .34)));
		Spoke->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Spoke->RegisterComponent();
	}
	const FVector P = GetActorLocation();
	Stonework.Box(P + FVector(8, -16, -125), P + FVector(28, 16, 22), Stonework.Timber);
}
void AVaultSluice::Turn(float Amount)
{
	Wheel->SetWorldRotation(FQuat(FVector::ForwardVector, FMath::DegreesToRadians(135. * Amount)) *
	                        FQuat(FVector::RightVector, -UE_DOUBLE_HALF_PI));
}
FVaultOffer AVaultSluice::Offer() const
{
	if (!Lock.IsValid())
		return {};
	const EFloodLevel Level = Lock->Level();
	if (!bOutfall)
	{
		if (Level == EFloodLevel::High)
			return {TEXT("Shut intake sluice"), true};
		return {Level == EFloodLevel::Middle ? TEXT("Intake shut - water at middle mark")
		                                     : TEXT("Intake shut"),
		        false};
	}
	if (Level == EFloodLevel::High)
		return {TEXT("Shut the intake before opening the outfall"), false};
	return Level == EFloodLevel::Middle ? FVaultOffer{TEXT("Open outfall sluice"), true}
	                                    : FVaultOffer{TEXT("Outfall open - lower towpath clear"), false};
}
void AVaultSluice::Use(APawn& User)
{
	if (Offer().bAvailable)
		Lock->Work(bOutfall);
}
