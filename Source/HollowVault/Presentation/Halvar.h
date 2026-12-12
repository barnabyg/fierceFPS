// Generated from Scripts/Humans/Halvar.json by Rebuild.ps1.
#pragma once
#include "VaultPresentation.h"

namespace VaultPresentation
{
inline FVaultPresentation ForHalvar()
{
	FVaultPresentation Pose;
	Pose.Eyes = {26.1, 0.0, 115.8};
	Pose.BindPitch = 4.0f;
	Pose.Rest = {-15.0, -26.0, 2.0};
	Pose.HeadBias = {-2.0, 1.0, 2.0};
	Pose.Slouch = -1.0f;
	Pose.Phase = 5.9f;
	Pose.Tempo = 1.06f;
	Pose.BreathRate = 0.9f;
	Pose.BlinkRate = 1.1f;
	Pose.MotionRange = 1.0f;
	Pose.ChestRange = 1.23f;
	Pose.Lens = {114.0, -8.0, 127.0};
	Pose.Target = {27.0, 0.0, 95.0};
	Pose.YawOffset = -19.0f;
	Pose.FieldOfView = 58.0f;
	Pose.Details = {{38.0, -15.0, 61.0}, {40.0, 16.0, 62.0}};
	return Pose;
}
} // namespace VaultPresentation
