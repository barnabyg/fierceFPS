#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultSentinel.generated.h"

// A shield bearer holds its assigned post. Place the capsule centre 96 cm above the floor.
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
	UPROPERTY(EditAnywhere)
	FName RewardId;
	UPROPERTY(EditAnywhere)
	int32 RewardXP = 40;

private:
	UPROPERTY()
	TObjectPtr<class UVaultVitality> Life;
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
	FRotator Facing;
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
