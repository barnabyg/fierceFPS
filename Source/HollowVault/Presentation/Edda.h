#pragma once
#include "VaultPresentation.h"

namespace VaultPresentation
{
inline FVaultPresentation Edda()
{
	FVaultPresentation Pose;
	Pose.Eyes = {28.8, 0, 108.3};
	Pose.Rest = {-15, -9, 0};
	Pose.BindPitch = 10;
	Pose.HeadBias = {-1.7, -3, 1};
	Pose.Slouch = -5.1f;
	Pose.Phase = 3.9f;
	Pose.Tempo = .69f;
	Pose.BreathRate = .68f;
	Pose.BlinkRate = .73f;
	Pose.MotionRange = .84f;
	Pose.ChestRange = .73f;
	// Look back along the stair, above her knees and below the landing lamp.
	Pose.Lens = {119, -16, 141};
	Pose.Target = {34, 0, 87};
	Pose.YawOffset = -19;
	Pose.FieldOfView = 65;
	Pose.Details = {{40, -17, 58}, {44, 17, 58}};
	return Pose;
}
} // namespace VaultPresentation
