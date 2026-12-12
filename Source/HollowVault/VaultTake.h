#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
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
		Duration = Seconds * 60;
	}

	bool Recording() const
	{
		return Ticks < Duration;
	}

	void Sample(APlayerController* Player)
	{
		if (!Recording() || Ticks++ % 2 != 0)
			return;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		const int Frame = Ticks / 2;
		UE_LOG(LogTemp, Display, TEXT("CastFrame %s %04d %s %s FOV %.3f"), *Name, Frame, *Eye.ToString(),
		       *Look.ToString(), Player->PlayerCameraManager->GetFOVAngle());
		FScreenshotRequest::RequestScreenshot(Folder / FString::Printf(TEXT("%04d.png"), Frame), false,
		                                      false);
	}

private:
	FString Name;
	FString Folder;
	int Ticks = 0;
	int Duration = 0;
};
#endif
