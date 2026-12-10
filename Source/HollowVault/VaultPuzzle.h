#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultPuzzle.generated.h"

class AVaultPuzzle;
enum class EMark : uint8
{
	Pine,
	Sun,
	Waves,
	Peak
};

UCLASS()
class AVaultPillar : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultPillar();
	void Configure(AVaultPuzzle* Room, EMark Initial, EMark Goal);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	bool Matches() const
	{
		return !IsActorTickEnabled() && Mark == Target;
	}

private:
	void Tick(float DeltaSeconds) override;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Drum;
	UPROPERTY()
	TObjectPtr<class USoundWave> Grind;
	TWeakObjectPtr<AVaultPuzzle> Puzzle;
	EMark Mark = EMark::Pine;
	EMark Target = EMark::Pine;
	float Progress = 0;
};

UCLASS()
class AVaultPuzzle : public AActor
{
	GENERATED_BODY()
public:
	AVaultPuzzle();
	void Build();
	void CheckMarks();
	bool Solved() const
	{
		return bSolved;
	}

private:
	void Tick(float DeltaSeconds) override;
	UPROPERTY()
	TArray<TObjectPtr<AVaultPillar>> Pillars;
	UPROPERTY()
	TObjectPtr<class AVaultDoor> Passage;
	UPROPERTY()
	TObjectPtr<class UInstancedStaticMeshComponent> Dust;
	UPROPERTY()
	TObjectPtr<USoundWave> Lift;
	bool bSolved = false;
	float Elapsed = 0;
};
