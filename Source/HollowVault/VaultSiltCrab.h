#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultPursuit.h"
#include "VaultSiltCrab.generated.h"

UCLASS()
class AVaultSiltCrab : public AActor
{
	GENERATED_BODY()
public:
	AVaultSiltCrab();
	void BeginPlay() override;
	void Tick(float Delta) override;

private:
	static constexpr float WindupDuration = 1.05f, SnapDuration = .23f, MissDuration = 2.3f;
	enum class EPhase
	{
		Guard,
		Raise,
		Snap,
		Recover,
		Fallen
	};
	EPhase Phase = EPhase::Guard;
	float Age = 0;
	bool bMissed = false;
	// Hold the last moving pose as the body settles after defeat.
	float Lift = 0, Reach = 0, Exposure = 0;
	FVaultPursuit Pursuit;
	UPROPERTY()
	TObjectPtr<class UVaultVitality> Life;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Abdomen;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Shell;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Claws;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Thumbs;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Arms;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> UpperLegs;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> LowerLegs;
	UPROPERTY()
	TObjectPtr<class USoundWave> Knock;
	UPROPERTY()
	TObjectPtr<class USoundWave> Snap;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	void Enter(EPhase Next);
	void Pose();
	bool GuardFront(int32 Stagger, const FVector& Attacker);
	void React(int32 Remaining, int32 Stagger);
	void RestoreEncounter(int32 Health);
};
