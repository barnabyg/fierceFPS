#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultPursuit.h"
#include "VaultSiltCrab.generated.h"

USTRUCT()
struct FVaultCrabArm
{
	GENERATED_BODY()
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Carpus;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Claw;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Thumb;
};

USTRUCT()
struct FVaultCrabLeg
{
	GENERATED_BODY()
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Upper;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lower;
};

UCLASS()
class AVaultSiltCrab : public AActor
{
	GENERATED_BODY()
public:
	AVaultSiltCrab();
	void BeginPlay() override;
	void Tick(float Delta) override;
	float PincerLift() const
	{
		return Lift;
	}
	float PincerReach() const
	{
		return Reach;
	}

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
	float Stride = 0, Gait = 0;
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
	TArray<FVaultCrabArm> Pincers;
	UPROPERTY()
	TArray<FVaultCrabLeg> Legs;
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
