#pragma once
#include "VaultPresentation.h"

namespace VaultPresentation
{
inline FVaultPresentation Mara()
{
	FVaultPresentation Pose;
	Pose.Eyes = {18.8, 0, 112.4};
	Pose.Rest = {-16, 5, 0};
	Pose.BindPitch = 13;
	Pose.HeadBias = {1.5, 0, -1};
	Pose.Slouch = -.6f;
	Pose.Phase = 2.25f;
	Pose.BreathRate = .86f;
	Pose.BlinkRate = 1.17f;
	Pose.Tempo = 1.18f;
	Pose.MotionRange = .92f;
	Pose.ChestRange = .76f;
	// Look over the tally and keep both palms clear of the inner counter edge.
	Pose.Lens = {122, 0, 160};
	Pose.Target = {32, 0, 85};
	Pose.YawOffset = -22;
	Pose.FieldOfView = 63;
	Pose.Details = {{39, -17, 59}, {41, 17, 59}};
	return Pose;
}
} // namespace VaultPresentation
