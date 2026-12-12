#pragma once
#include "VaultPresentation.h"

namespace VaultPresentation
{
inline FVaultPresentation Tor()
{
	FVaultPresentation Pose;
	Pose.Eyes = {21, 0, 115.2};
	Pose.Rest = {-8, 24, 0};
	Pose.BindPitch = 6;
	Pose.HeadBias = {1, 2, -2};
	Pose.Slouch = -4.f;
	Pose.Phase = 2.6f;
	Pose.Tempo = .86f;
	Pose.BreathRate = .8f;
	Pose.BlinkRate = .83f;
	Pose.MotionRange = .9f;
	Pose.ChestRange = 1.13f;
	// Stay low enough to see beneath the sou'wester as he raises his head.
	Pose.Lens = {130, 12, 132};
	Pose.Target = {31, 0, 88};
	Pose.YawOffset = -18;
	Pose.FieldOfView = 69;
	Pose.Details = {{33, 0, 122}, {47, -17, 58}, {40, 17, 58}};
	return Pose;
}
} // namespace VaultPresentation
