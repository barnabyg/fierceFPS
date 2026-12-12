#pragma once
#include "CoreMinimal.h"

// Seat-local centimetres (+X forward), angles in degrees and phase in seconds.
struct FVaultPresentation
{
	FVector Eyes{20, 0, 112};
	FRotator Rest = FRotator::ZeroRotator;
	FRotator HeadBias = FRotator::ZeroRotator;
	float BindPitch = 0;
	float Slouch = 0;
	float Phase = 0;
	float BreathRate = 1;
	float BlinkRate = 1;
	float Tempo = 1;
	float MotionRange = 1;
	float ChestRange = 1;

	FVector Lens{128, 0, 133};
	FVector Target{21, 0, 93};
	float YawOffset = -16;
	float FieldOfView = 57;
	TArray<FVector> Details;
};
