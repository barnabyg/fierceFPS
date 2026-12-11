#include "VaultPuzzle.h"
#include "VaultDoor.h"
#include "VaultCharacter.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundWave.h"
#include "Sound/SoundAttenuation.h"

namespace
{
void PlayStone(AActor* Source, USoundWave* Sound, FVector Position, float Volume)
{
	auto* Range = NewObject<USoundAttenuation>(Source);
	Range->Attenuation.bSpatialize = true;
	Range->Attenuation.AttenuationShapeExtents = FVector(350, 0, 0);
	Range->Attenuation.FalloffDistance = 1400;
	UGameplayStatics::PlaySoundAtLocation(Source, Sound, Position, Volume, 1, 0, Range);
}
} // namespace
AVaultPillar::AVaultPillar()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	auto* Stand = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Stand"));
	SetRootComponent(Stand);
	Stand->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Drum = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Drum"));
	Drum->SetupAttachment(Stand);
	Drum->SetMobility(EComponentMobility::Movable);
	Drum->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultPillar::Configure(AVaultPuzzle* Room, EMark Initial, EMark Goal)
{
	CastChecked<UStaticMeshComponent>(GetRootComponent())
	    ->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/Stand.Stand")));
	Drum->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/Drum.Drum")));
	Grind = LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/Grind.Grind"));
	Puzzle = Room;
	Mark = Initial;
	Target = Goal;
	Drum->SetRelativeRotation(FRotator(0, 90. * static_cast<int>(Mark), 0));
}
FVaultOffer AVaultPillar::Offer() const
{
	if (!Puzzle.IsValid() || Puzzle->Solved() || IsActorTickEnabled())
		return {};
	static const TCHAR* Names[] = {TEXT("Pine"), TEXT("Sun"), TEXT("Waves"), TEXT("Peak")};
	return {FString::Printf(TEXT("Turn stone - %s"), Names[static_cast<int>(Mark)]), true};
}
void AVaultPillar::Use(APawn& User)
{
	if (!Offer().bAvailable)
		return;
	Progress = 0;
	SetActorTickEnabled(true);
	PlayStone(this, Grind, GetActorLocation() + FVector(0, 0, 148), .65f);
}
void AVaultPillar::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Progress = FMath::Min(1.f, Progress + DeltaSeconds / .42f);
	const int Face = static_cast<int>(Mark);
	Drum->SetRelativeRotation(FRotator(0, 90. * (Face + FMath::SmoothStep(0.f, 1.f, Progress)), 0));
	if (Progress >= 1.f)
	{
		Mark = static_cast<EMark>((Face + 1) % 4);
		SetActorTickEnabled(false);
		if (Puzzle.IsValid())
			Puzzle->CheckMarks();
	}
}

AVaultPuzzle::AVaultPuzzle()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	auto* Mural = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mural"));
	SetRootComponent(Mural);
	Mural->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Dust = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Dust"));
	Dust->SetupAttachment(Mural);
	Dust->SetMobility(EComponentMobility::Movable);
	Dust->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")));
	Dust->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Dust->SetCastShadow(false);
}
void AVaultPuzzle::Build()
{
	CastChecked<UStaticMeshComponent>(GetRootComponent())
	    ->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/Mural.Mural")));
	Dust->SetMaterial(0, LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Puzzle/M_Powder.M_Powder")));
	Lift = LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/Lift.Lift"));
	const FVector Origin = GetActorLocation();
	Passage = GetWorld()->SpawnActor<AVaultDoor>(Origin, FRotator::ZeroRotator);
	Passage->Configure(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/Seal.Seal")), 290,
	                   TEXT("Sealed - match the stones to the mural"));
	auto Place = [this, Origin](double Y, EMark Initial, EMark Goal) {
		auto* Pillar =
		    GetWorld()->SpawnActor<AVaultPillar>(Origin + FVector(-570, Y, 0), FRotator::ZeroRotator);
		Pillar->Configure(this, Initial, Goal);
		Pillars.Add(Pillar);
	};
	Place(-150, EMark::Peak, EMark::Pine);
	Place(0, EMark::Waves, EMark::Sun);
	Place(150, EMark::Sun, EMark::Waves);
}
void AVaultPuzzle::CheckMarks()
{
	if (bSolved)
		return;
	for (const auto& Pillar : Pillars)
		if (!Pillar->Matches())
			return;
	bSolved = true;
	if (auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
		Hero->AwardExperience(TEXT("Mural"), 100);
	Passage->Unlock();
	Passage->Open();
	PlayStone(this, Lift, GetActorLocation() + FVector(-40, 0, 150), 1.5f);
	for (int i = 0; i < 90; ++i)
		Dust->AddInstance(FTransform(FRotator::ZeroRotator, FVector(-100, 0, 284), FVector(.001)));
	SetActorTickEnabled(true);
}
void AVaultPuzzle::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Elapsed += DeltaSeconds;
	if (Elapsed > 2.6f)
	{
		Dust->ClearInstances();
		SetActorTickEnabled(false);
		return;
	}
	FRandomStream Random(478);
	for (int i = 0; i < Dust->GetInstanceCount(); ++i)
	{
		const float Age = Elapsed - Random.FRandRange(0, .95f);
		const double Y = Random.FRandRange(-122, 122);
		const double X = -100 - Random.FRandRange(10, 84) * Age;
		const double Z = 284 - Random.FRandRange(25, 120) * Age - 60 * Age * Age;
		const float Size = Random.FRandRange(.19f, .48f) * FMath::Clamp((1.6f - Age) * 2, 0.f, 1.f);
		Dust->UpdateInstanceTransform(
		    i,
		    FTransform(
		        FRotator::ZeroRotator, FVector(X, Y, Z),
		        FVector(Age >= 0 && Z > 1 ? FMath::Max(.001f, Size * FMath::Min(1.f, Age * 6.f)) : .001f)),
		    false, i + 1 == Dust->GetInstanceCount(), true);
	}
}
