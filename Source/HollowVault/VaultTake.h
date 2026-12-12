#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "Misc/App.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

// Sample a continuous stretch of one playable scenario, including waits between inputs.
class FVaultTake
{
public:
	void Begin(const TCHAR* Subject, int Seconds)
	{
		FString Token;
		if (!FParse::Value(FCommandLine::Get(), *FString::Printf(TEXT("-Cast%s="), Subject), Token))
			return;
		FGuid Id;
		if (!FGuid::Parse(Token, Id))
			return;
		const FString Path = FPaths::ScreenShotDir() / TEXT("Cast") / Token;
		// A route can repeat after a checkpoint. Keep the first take.
		if (FPaths::DirectoryExists(Path))
			return;
		Folder = Path;
		Name = Subject;
		const double Step = FApp::GetFixedDeltaTime();
		if (!FApp::UseFixedTimeStep() || Step <= 0)
		{
			UE_LOG(LogTemp, Error, TEXT("Cast capture needs a fixed timestep"));
			return;
		}
		const int TickRate = FMath::RoundToInt(1. / Step);
		if (TickRate < TicksPerFrame || TickRate % TicksPerFrame != 0 ||
		    !FMath::IsNearlyEqual(TickRate * Step, 1., 1.e-5))
		{
			UE_LOG(LogTemp, Error, TEXT("Cast capture needs a whole frame rate"));
			return;
		}
		Duration = Seconds * TickRate;
		UE_LOG(LogTemp, Display, TEXT("CastRate %s %d"), *Name, TickRate / TicksPerFrame);
	}

	bool Recording() const
	{
		return Ticks < Duration;
	}

	void Sample(APlayerController* Player)
	{
		if (!Recording())
			return;
		const int Tick = Ticks++;
		if (Tick % TicksPerFrame != 0)
			return;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		const int Frame = Tick / TicksPerFrame;
		UE_LOG(LogTemp, Display, TEXT("CastFrame %s %04d %s %s FOV %.3f"), *Name, Frame, *Eye.ToString(),
		       *Look.ToString(), Player->PlayerCameraManager->GetFOVAngle());
		FScreenshotRequest::RequestScreenshot(Folder / FString::Printf(TEXT("%04d.png"), Frame), false,
		                                      false);
	}

private:
	static constexpr int TicksPerFrame = 2;
	FString Name;
	FString Folder;
	int Ticks = 0;
	int Duration = 0;
};
#endif
