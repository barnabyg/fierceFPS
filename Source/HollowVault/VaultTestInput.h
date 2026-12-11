#pragma once
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"

inline void SendVaultKey(APlayerController* Player, FKey Button, bool Down)
{
	Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, Button, Down ? IE_Pressed : IE_Released,
	                                    Down ? 1.f : 0.f, false, FPlatformTime::Cycles64()));
}
