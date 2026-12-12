#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalkSteps.h"
#include "VaultWalk.h"

namespace
{
using namespace VaultWalk;
void QueueIntake(FAutomationTestBase& Test, bool bStandGround, bool bGuardSnap = false)
{
	using S = EStep;
	static const FStep Outside[] = {{S::X, 3750},
	                                {S::Y, -2160},
	                                {S::X, 3600},
	                                {S::AimAt, 0, TEXT(""), {3490, -2160, 132}},
	                                {S::Prompt, 0, TEXT("Barred from the Ferry Grave")},
	                                {S::Use},
	                                {S::Prompt, 0, TEXT("Barred from the Ferry Grave")},
	                                {S::View},
	                                {S::X, 3750}};
	QueueSteps(Test, Outside);
	static const FStep Marks[] = {{S::X, 3750},
	                              {S::Y, -2460},
	                              {S::AimAt, 0, TEXT(""), {3870, -2460, 140}},
	                              {S::Prompt, 0, TEXT("[E] Read lock marks")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("intake")},
	                              {S::ReadText, 0, TEXT("outfall")},
	                              {S::Dismiss},
	                              {S::AimAt, 0, TEXT(""), {3680, -2800, 170}},
	                              {S::Capture, 0, TEXT("FerryLock.png")},
	                              {S::View}};
	QueueSteps(Test, Marks);
	if (bGuardSnap)
	{
		static const FStep Approach[] = {{S::Y, -2658}};
		QueueSteps(Test, Approach);
		QueueSnapGuards(Test);
		static const FStep Return[] = {{S::View}, {S::Y, -2160}, {S::Wait, 3}, {S::Y, -2460}};
		QueueSteps(Test, Return);
	}
	if (bStandGround)
	{
		// Let it catch us at the marks, then leave the bank before trying the flank.
		static const FStep FaceClaw[] = {
		    {S::RememberHealth},
		    {S::Y, -2658},
		    {S::Exposed, 0, TEXT("The intake claw reaches a stationary player")},
		    {S::Y, -2460},
		    {S::RememberHealth},
		    {S::Exposed, 0, TEXT("The crab pursues and snaps again at the marks")},
		    {S::Y, -2160},
		    {S::Wait, 3},
		    {S::Y, -2460}};
		QueueSteps(Test, FaceClaw);
	}
	QueueCrab(Test, bStandGround);
}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCrabTest, "HollowVault.Crab",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCrabTest::RunTest(const FString&)
{
	VaultWalk::QueueTollhouse(*this);
	QueueIntake(*this, true);
	return true;
}
void VaultWalk::QueueFerry(FAutomationTestBase& Test, bool bGuardSnap)
{
	using S = EStep;
	QueueIntake(Test, false, bGuardSnap);
	static const FStep Drain[] = {{S::View},
	                              {S::X, 3750},
	                              {S::Y, -3530},
	                              {S::X, 3520},
	                              {S::Turn, 180},
	                              {S::Blocked, 3453},
	                              {S::View},
	                              {S::X, 3750},
	                              {S::Y, -3420},
	                              {S::AimAt, 0, TEXT(""), {3860, -3420, 125}},
	                              {S::Prompt, 0, TEXT("Shut the intake before opening the outfall")},
	                              {S::Use},
	                              {S::View},
	                              {S::Y, -2800},
	                              {S::AimAt, 0, TEXT(""), {3860, -2800, 125}},
	                              {S::Prompt, 0, TEXT("[E] Shut intake sluice")},
	                              {S::Capture, 0, TEXT("FerryIntake.png")},
	                              {S::Use},
	                              {S::Prompt, 0, TEXT("Intake shut - water at middle mark")},
	                              {S::View},
	                              {S::Y, -3420},
	                              {S::AimAt, 0, TEXT(""), {3860, -3420, 125}},
	                              {S::Prompt, 0, TEXT("[E] Open outfall sluice")},
	                              {S::Use},
	                              {S::Prompt, 0, TEXT("Outfall open - lower towpath clear")},
	                              {S::View},
	                              {S::Y, -3530},
	                              {S::X, 3110},
	                              {S::EyeHeight, 75},
	                              {S::X, 2850},
	                              {S::AimAt, 0, TEXT(""), {2250, -3100, 40}},
	                              {S::Capture, 0, TEXT("FerryWreck.png")},
	                              {S::View}};
	QueueSteps(Test, Drain);
	static const FStep Wreck[] = {{S::X, 2250},
	                              {S::AimAt, 0, TEXT(""), {2250, -3680, 18}},
	                              {S::Prompt, 0, TEXT("[E] Talk to Tor"), {}, TEXT("Tor")},
	                              {S::Capture, 0, TEXT("FerryTor.png")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("ferryman")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("bow seat")},
	                              {S::Dismiss},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("ferryman")},
	                              {S::Dismiss},
	                              {S::View},
	                              {S::Y, -2750},
	                              {S::AimAt, 0, TEXT(""), {2250, -2635, 1}},
	                              {S::Prompt, 0, TEXT("[E] Take Passenger roll")},
	                              {S::Use},
	                              {S::Prompt},
	                              {S::AimAt, 0, TEXT(""), {2330, -2635, 4}},
	                              {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")},
	                              {S::Use},
	                              {S::Pack},
	                              {S::SelectItem, 0, TEXT("Passenger roll")},
	                              {S::ItemCategory, 0, TEXT("Writings   /   Quest item")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("Twelve")},
	                              {S::ReadText, 0, TEXT("Ivar")},
	                              {S::Dismiss},
	                              {S::Pack},
	                              {S::View}};
	QueueSteps(Test, Wreck);
	static const FStep Return[] = {{S::X, 2090},
	                               {S::Y, -2160},
	                               {S::X, 3370},
	                               {S::AimAt, 0, TEXT(""), {3490, -2160, 132}},
	                               {S::Prompt, 0, TEXT("[E] Lift freight hatch bar")},
	                               {S::Use},
	                               {S::View},
	                               {S::Wait, 1.2},
	                               {S::X, 3750},
	                               {S::X, 3300},
	                               {S::X, 3750},
	                               {S::Y, -1390},
	                               {S::X, 4000}};
	QueueSteps(Test, Return);
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFerryTest, "HollowVault.Ferry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FFerryTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	VaultWalk::QueueTollhouse(*this);
	VaultWalk::QueueFerry(*this);
	static const FStep Fall[] = {{S::Y, 1730},
	                             {S::X, 4670},
	                             {S::AwaitRetry, 0, TEXT("[Enter] Retry from Bell Cistern")},
	                             {S::Enter},
	                             {S::Wait, 1},
	                             {S::Pack},
	                             {S::MissingItem, 0, TEXT("Passenger roll")},
	                             {S::Pack}};
	VaultWalk::QueueSteps(*this, Fall);
	VaultWalk::QueueHound(*this);
	static const FStep Reenter[] = {{S::Y, 0}, {S::X, 4000}, {S::Y, -1390}};
	VaultWalk::QueueSteps(*this, Reenter);
	VaultWalk::QueueFerry(*this);
	return true;
}
#endif
