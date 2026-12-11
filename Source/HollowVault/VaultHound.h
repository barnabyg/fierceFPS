#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultHound.generated.h"

UCLASS()
class AVaultHound : public AActor
{
	GENERATED_BODY()
public:
	AVaultHound();
	void BeginPlay() override;
	void Tick(float Delta) override;
	UPROPERTY(EditInstanceOnly, Category = "Encounter")
	FName AwardId;
	int32 RewardXP = 50;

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
	bool bConnected = false;
	UPROPERTY()
	TObjectPtr<class UVaultVitality> Life;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Head;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Legs;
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
