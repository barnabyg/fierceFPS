#pragma once

#include "CoreGlobals.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

// Buffer wall-clock samples until the route ends so logging cannot introduce stalls.
class FVaultFrameTimes
{
public:
	void Sample(int32 Stage)
	{
		if (!bEnabled)
			return;
		const double Now = FPlatformTime::Seconds();
		if (Previous != 0)
		{
			bContinuous &= GFrameCounter == Frame + 1;
			Samples.Add({Stage, (Now - Previous) * 1000.});
		}
		Frame = GFrameCounter;
		Previous = Now;
	}

	void Report(FAutomationTestBase& Test, const TCHAR* Series = TEXT("VaultFrame")) const
	{
		if (!bEnabled)
			return;
		Test.TestTrue(TEXT("One wall-clock interval per consecutive game frame"),
		              bContinuous && !Samples.IsEmpty());
		for (const auto& Interval : Samples)
			UE_LOG(LogTemp, Display, TEXT("%s %d %.6f"), Series, Interval.Stage, Interval.Milliseconds);
	}

private:
	struct FInterval
	{
		int32 Stage;
		double Milliseconds;
	};
	TArray<FInterval> Samples;
	uint64 Frame = 0;
	double Previous = 0;
	bool bContinuous = true;
	const bool bEnabled = FParse::Param(FCommandLine::Get(), TEXT("ProfileVault"));
};
