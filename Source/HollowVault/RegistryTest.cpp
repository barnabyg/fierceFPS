#if WITH_DEV_AUTOMATION_TESTS
#include "VaultWalkSteps.h"
#include "VaultWalk.h"
#include "Misc/AutomationTest.h"

void VaultWalk::QueueRegistry(FAutomationTestBase& Test, bool WatchRise, bool bGuardDive)
{
	using S = EStep;
	static const FStep ReadRegistry[] = {{S::X, 4210}, {S::AimAt, 0, TEXT(""), {4210, -1490, 95}},
	                                     {S::Use},     {S::ReadText, 0, TEXT("Twelve")},
	                                     {S::Dismiss}, {S::View},
	                                     {S::X, 4050}, {S::Y, -1870},
	                                     {S::X, 4250}, {S::Y, -2790}};
	QueueSteps(Test, ReadRegistry);
	if (bGuardDive)
		QueueDiveGuards(Test);
	QueueInkMoth(Test, WatchRise);
	static const FStep ReadTablets[] = {{S::AimAt, 0, TEXT(""), {4140, -3440, 150}},
	                                    {S::Capture, 0, TEXT("RegistryGallery.png")},
	                                    {S::View},
	                                    {S::X, 4250},
	                                    {S::Y, -3410},
	                                    {S::AimAt, 0, TEXT(""), {4250, -3550, 150}},
	                                    {S::Capture, 0, TEXT("RegistryTablets.png")},
	                                    {S::Prompt, 0, TEXT("[E] Read burial tablets")},
	                                    {S::Use},
	                                    {S::ReadText, 0, TEXT("twelve fares")},
	                                    {S::ReadText, 0, TEXT("sealed")},
	                                    {S::Dismiss},
	                                    {S::View}};
	QueueSteps(Test, ReadTablets);
	static const FStep LearnRite[] = {{S::X, 5100},
	                                  {S::Y, -2490},
	                                  {S::EyeHeight, 520},
	                                  {S::AimAt, 0, TEXT(""), {4800, -2380, 635}},
	                                  {S::Capture, 0, TEXT("RegistryShaft.png")},
	                                  {S::View},
	                                  {S::AimAt, 0, TEXT(""), {5180, -2370, 458}},
	                                  {S::Capture, 0, TEXT("RegistryEdda.png")},
	                                  {S::Prompt, 0, TEXT("[E] Talk to Edda"), {}, TEXT("Edda")},
	                                  {S::Use},
	                                  {S::Wait, .45},
	                                  {S::Portrait, 0, TEXT(""), {5172, -2392, 468}},
	                                  {S::ReadText, 0, TEXT("bell tender")},
	                                  {S::Dismiss},
	                                  {S::ViewRestored},
	                                  {S::Use},
	                                  {S::ReadText, 0, TEXT("bell tender")},
	                                  {S::Use},
	                                  {S::ReadText, 0, TEXT("name aloud")},
	                                  {S::Dismiss},
	                                  {S::Use},
	                                  {S::ReadText, 0, TEXT("You know the rite")},
	                                  {S::Use},
	                                  {S::ReadText, 0, TEXT("name aloud")},
	                                  {S::Dismiss},
	                                  {S::View}};
	QueueSteps(Test, LearnRite);
	static const FStep RideLift[] = {{S::X, 4870},
	                                 {S::AimAt, 0, TEXT(""), {4805, -2375, 466}},
	                                 {S::Capture, 0, TEXT("RegistryBrake.png")},
	                                 {S::Prompt, 0, TEXT("[E] Release counterweight")},
	                                 {S::Use},
	                                 {S::Wait, 3.3},
	                                 {S::EyeHeight, 168},
	                                 {S::AimAt, 0, TEXT(""), {4805, -2375, 114}},
	                                 {S::Prompt, 0, TEXT("[E] Raise lift")},
	                                 {S::View},
	                                 {S::X, 4250},
	                                 {S::Y, -1870},
	                                 {S::X, 4050},
	                                 {S::Y, -1600},
	                                 {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
	                                 {S::Prompt, 0, TEXT("[E] Talk to Mara")},
	                                 {S::Capture, 0, TEXT("RegistryMara.png")},
	                                 {S::View},
	                                 {S::Y, -1390},
	                                 {S::X, 4000}};
	QueueSteps(Test, RideLift);
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRegistryTest, "HollowVault.Registry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRegistryTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	QueueTollhouse(*this);
	static const FStep FaceDive[] = {{S::X, 4050},
	                                 {S::Y, -1870},
	                                 {S::X, 4250},
	                                 {S::Y, -2790},
	                                 {S::Pause},
	                                 {S::Pack},
	                                 {S::SelectItem, 0, TEXT("Sunbrand")},
	                                 {S::AwaitRetry, 0, TEXT("[Enter] Retry from Bell Cistern")},
	                                 {S::Enter},
	                                 {S::Wait, .3}};
	QueueSteps(*this, FaceDive);
	QueueHound(*this);
	static const FStep ReturnToToll[] = {{S::Y, 0}, {S::X, 4000}, {S::Y, -1390}};
	QueueSteps(*this, ReturnToToll);
	QueueRegistry(*this, true);
	// The mural awards 100, the cistern hound 50 and the moth 25, including on a fresh retry.
	static const FStep CheckAward[] = {
	    {S::Pack}, {S::Progress, 1, TEXT("Level 2    75 / 100 XP")}, {S::Pack}};
	QueueSteps(*this, CheckAward);
	static const FStep FallOnBridge[] = {{S::Y, 0},
	                                     {S::X, 6370},
	                                     {S::AwaitRetry, 0, TEXT("[Enter] Retry from Bell Cistern")},
	                                     {S::Enter},
	                                     {S::Wait, .3}};
	QueueSteps(*this, FallOnBridge);
	QueueHound(*this);
	QueueSteps(*this, ReturnToToll);
	// The earlier checkpoint restores Edda's first greeting and the brake pinned upstairs.
	QueueRegistry(*this);
	QueueSteps(*this, CheckAward);
	// A later checkpoint must also preserve both the lowered deck and the remembered lesson.
	static const FStep FallAtKeeper[] = {{S::Y, 0},
	                                     {S::X, 7500},
	                                     {S::X, 7750},
	                                     {S::AwaitRetry, 0, TEXT("[Enter] Retry from the keeper approach")},
	                                     {S::Enter},
	                                     {S::Wait, .3},
	                                     {S::X, 4000},
	                                     {S::Y, -1870},
	                                     {S::X, 4250},
	                                     {S::Y, -2490},
	                                     {S::X, 4870},
	                                     {S::AimAt, 0, TEXT(""), {4805, -2375, 114}},
	                                     {S::Prompt, 0, TEXT("[E] Raise lift")},
	                                     {S::Use},
	                                     {S::Wait, 3.3},
	                                     {S::EyeHeight, 520},
	                                     {S::AimAt, 0, TEXT(""), {4800, -2380, 635}},
	                                     {S::Capture, 0, TEXT("RegistryShaft.png")},
	                                     {S::View},
	                                     {S::View},
	                                     {S::X, 5100},
	                                     {S::AimAt, 0, TEXT(""), {5180, -2370, 458}},
	                                     {S::Capture, 0, TEXT("RegistryEdda.png")},
	                                     {S::Prompt, 0, TEXT("[E] Talk to Edda")},
	                                     {S::Use},
	                                     {S::ReadText, 0, TEXT("You know the rite")},
	                                     {S::Dismiss}};
	QueueSteps(*this, FallAtKeeper);
	return true;
}
#endif
