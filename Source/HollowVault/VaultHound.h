#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultHound.generated.h"

USTRUCT()
struct FVaultHoundLeg
{
	GENERATED_BODY()
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Upper;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lower;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Paw;
};

UCLASS()
class AVaultHound : public AActor
{
	GENERATED_BODY()
public:
	AVaultHound();
	void BeginPlay() override;
	void Tick(float Delta) override;
	float SecondScrape() const;
	float Snarl() const;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	enum class EPhase
	{
		Watch,
		Close,
		Scrape,
		Lunge,
		Recover,
		Return,
		Fallen
	};
	EPhase Phase = EPhase::Watch;
	FTransform Home;
	float Age = 0, Stride = 0, Flinch = 0;
	float Gait = 0, PlantedGait = 0;
	bool bConnected = false;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Head;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Jaw;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Tail;
	UPROPERTY()
	TArray<FVaultHoundLeg> Legs;
	UPROPERTY()
	TObjectPtr<class USoundWave> Scrape;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	void Enter(EPhase Next);
	void React(int32 Remaining, int32 Stagger);
	void RestoreEncounter(int32 Health);
	bool Advance(FVector Direction, float Travel);
	void Pose();
};
