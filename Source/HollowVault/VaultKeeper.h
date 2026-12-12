#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultKeeper.generated.h"

USTRUCT()
struct FVaultKeeperArm
{
	GENERATED_BODY()
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Sleeve;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Cuff;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Hand;
};

USTRUCT(BlueprintType)
struct FKeeperForm
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)
	FString Label = TEXT("Barrow keeper");
	UPROPERTY(EditAnywhere)
	int32 Health = 90;
	UPROPERTY(EditAnywhere)
	int32 Damage = 20;
	UPROPERTY(EditAnywhere)
	float Speed = 112;
	UPROPERTY(EditAnywhere)
	float Warning = 1.05f;
	UPROPERTY(EditAnywhere)
	FLinearColor Glow = FLinearColor(1, .34f, .065f);
	UPROPERTY(EditAnywhere)
	float Voice = 1;
};

// Place facing the approach. The clear aisle extends from the retreat line to the gate.
UCLASS(Blueprintable)
class AVaultKeeper : public AActor
{
	GENERATED_BODY()
public:
	AVaultKeeper();
	// Used when the adventure assembles this encounter. Hand-placed instances use their level transform.
	UPROPERTY(EditDefaultsOnly, Category = "Encounter")
	FTransform AdventurePlacement = FTransform(FVector(3800, 0, 116));
	UPROPERTY(EditAnywhere)
	FKeeperForm Form;
	UPROPERTY(EditInstanceOnly)
	TObjectPtr<class AVaultDoor> Gate;
	UPROPERTY(EditAnywhere)
	float RetreatDistance = 600;
	void BeginPlay() override;
	float Downswing() const;
	float RaiseFraction() const;
	void Tick(float Delta) override;

private:
	enum class EPhase
	{
		Sleep,
		Wake,
		Chase,
		Warn,
		Recover,
		Return,
		Fallen
	};
	EPhase Phase = EPhase::Sleep;
	float Age = 0, Flinch = 0, Breath = 0, Lift = 0;
	FVector Home = FVector::ZeroVector, Approach = FVector::ZeroVector;
	UPROPERTY()
	TObjectPtr<class UVaultVitality> Life;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Head;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Train;
	// BP_Barrow already serializes an unrelated array under the name Arms.
	UPROPERTY()
	FVaultKeeperArm ShroudArms[2];
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Ember;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	void Enter(EPhase Next);
	float RecoilStrength = 1;
	void RestoreEncounter(int32 RestoredHealth);
	void React(int32 Remaining, int32 Stagger);
	void Pose(float Delta);
	UPROPERTY()
	TObjectPtr<class USoundWave> WakeSound;
	UPROPERTY()
	TObjectPtr<USoundWave> WarningSound;
	UPROPERTY()
	TObjectPtr<USoundWave> FallSound;
	UPROPERTY()
	TObjectPtr<USoundWave> BreathSound;
	void Call(USoundWave* Sound, float Volume = 1);
};
