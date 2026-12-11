#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalkSteps.h"
#include "VaultWalk.h"

void VaultWalk::QueueFerry(FAutomationTestBase& Test)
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
	                              {S::View}};
	QueueSteps(Test, Marks);
	static const FStep Drain[] = {{S::Y, -3530},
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
	                              {S::EyeHeight, 75}};
	QueueSteps(Test, Drain);
	static const FStep Wreck[] = {{S::X, 2250},
	                              {S::AimAt, 0, TEXT(""), {2250, -3680, 18}},
	                              {S::Prompt, 0, TEXT("[E] Talk to Tor")},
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
