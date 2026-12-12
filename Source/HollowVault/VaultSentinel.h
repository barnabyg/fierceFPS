#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultPursuit.h"
#include "VaultSentinel.generated.h"

// Place the capsule centre 96 cm above the floor of a clear aisle.
UCLASS()
class AVaultSentinel : public AActor
{
	GENERATED_BODY()
public:
	AVaultSentinel();
	void BeginPlay() override;
	void Tick(float Delta) override;
	UPROPERTY(EditInstanceOnly)
	TObjectPtr<class AVaultDoor> RackGate;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> ShieldArm;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> MaceArm;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Shield;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Mace;
	enum class EPosture
	{
		Guard,
		Raise,
		Recover,
		Fallen
	};
	EPosture Posture = EPosture::Guard;
	float Age = 0, RattleIn = 0, Recoil = 0;
	FVaultPursuit Pursuit;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	UPROPERTY()
	TObjectPtr<class USoundWave> Watch;
	UPROPERTY()
	TObjectPtr<USoundWave> Draw;
	void Pose();
	void React(int32 Remaining, int32 Stagger);
	void RestorePost(int32 Health);
	void Sound(USoundWave* Cue, float Pitch);
	bool Deflect(int32 Stagger, const FVector& Attacker);
};
