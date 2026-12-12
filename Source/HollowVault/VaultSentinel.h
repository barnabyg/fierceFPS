#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultPursuit.h"
#include "VaultPlate.h"
#include "VaultSentinel.generated.h"

// Place the capsule centre 96 cm above the floor of a clear aisle.
UCLASS()
class AVaultSentinel : public AActor
{
	GENERATED_BODY()
public:
	AVaultSentinel();
	void BeginPlay() override;
	float Downswing() const;
	float RaiseFraction() const;
	void Tick(float Delta) override;
	UPROPERTY(EditInstanceOnly)
	TObjectPtr<class AVaultDoor> RackGate;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	UPROPERTY()
	TObjectPtr<USceneComponent> Suit;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Helm;
	UPROPERTY()
	FVaultPlateArm Arms[2];
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Thighs[2];
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Greaves[2];
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Boots[2];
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
	bool bStaggered = false;
	float Travel = 0, LastStride = 0, Walking = 0;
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
