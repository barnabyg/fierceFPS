#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultPlate.h"
#include "VaultBellWarden.generated.h"

UCLASS()
class AVaultBellWarden : public AActor
{
	GENERATED_BODY()
public:
	AVaultBellWarden();
	void BeginPlay() override;
	void Tick(float Delta) override;
	bool IsStanding() const;
	double WaveRadius() const;

private:
	enum class EStroke
	{
		Waiting,
		Lift,
		Pulse,
		Recover
	};
	EStroke Stroke = EStroke::Waiting;
	float Age = 0;
	bool bWavePassed = false;
	UPROPERTY()
	TObjectPtr<class UVaultVitality> Life;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Pedestal;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Casing;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Crown;
	UPROPERTY()
	FVaultPlateArm Arms[2];
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Wave;
	UPROPERTY()
	TObjectPtr<class USoundBase> Call;
	UPROPERTY()
	TObjectPtr<USoundBase> Impact;
	void Restore(int32 Health);
	void Pose(float Raise, float StrokeDepth);
	void Hit(int32 Remaining, int32 Stagger);
};
