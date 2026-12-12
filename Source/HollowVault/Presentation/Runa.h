#pragma once
#include "VaultPresentation.h"

namespace VaultPresentation
{
inline FVaultPresentation Runa()
{
	FVaultPresentation Pose;
	Pose.Eyes = {20, 0, 112};
	Pose.Rest = {-11, 5, 0};
	Pose.BindPitch = 10;
	Pose.HeadBias = {-5, 0, -3};
	Pose.Slouch = -1.6f;
	Pose.Details = {{25, 4, 71}}; // Supported forearm
	return Pose;
}
} // namespace VaultPresentation
