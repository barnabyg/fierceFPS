#pragma once
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "VaultPlate.generated.h"

// The cap shares the shoulder pin with the upper plate. The cuff pivots on
// the upper plate, the hand on the cuff. Express pitches in the torso frame.
USTRUCT()
struct FVaultPlateArm
{
	GENERATED_BODY()
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Cap;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Upper;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Cuff;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Hand;

	void Pose(float Yaw, float Shoulder, float Forearm, float Wrist, float Roll = 0) const
	{
		Cap->SetRelativeRotation(FRotator(.48f * Shoulder, Yaw, 0));
		Upper->SetRelativeRotation(FRotator(Shoulder, Yaw, 0));
		Cuff->SetRelativeRotation(FRotator(Forearm - Shoulder, 0, 0));
		Hand->SetRelativeRotation(FRotator(Wrist - Forearm, 0, Roll));
	}
};
