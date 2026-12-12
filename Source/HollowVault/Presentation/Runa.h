// Generated from Scripts/Humans/Runa.json by Rebuild.ps1.
#pragma once
#include "VaultPresentation.h"

namespace VaultPresentation
{
inline FVaultPresentation ForRuna()
{
	FVaultPresentation Pose;
	Pose.Eyes = {20.0, 0.0, 112.0};
	Pose.BindPitch = 10.0f;
	Pose.Rest = {-11.0, 5.0, 0.0};
	Pose.HeadBias = {-5.0, 0.0, -3.0};
	Pose.Slouch = -1.6f;
	Pose.Phase = 0.0f;
	Pose.Tempo = 1.0f;
	Pose.BreathRate = 1.0f;
	Pose.BlinkRate = 1.0f;
	Pose.MotionRange = 1.0f;
	Pose.ChestRange = 1.0f;
	Pose.Lens = {128.0, 0.0, 133.0};
	Pose.Target = {21.0, 0.0, 93.0};
	Pose.YawOffset = -16.0f;
	Pose.FieldOfView = 57.0f;
	Pose.Details = {{25.0, 4.0, 71.0}};
	return Pose;
}
} // namespace VaultPresentation
