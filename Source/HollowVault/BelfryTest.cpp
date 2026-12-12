#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace BelfryWalk
{
using namespace VaultWalk;
using S = EStep;
const FStep Return[] = {{S::View}, {S::X, 4050}, {S::Y, -1390}, {S::X, 4000}};
const FStep Enter[] = {
    {S::Prompt, 0, TEXT("[E] Enter the Mourning Belfry")}, {S::Use}, {S::View}, {S::Wait, 1.2}, {S::X, 4650}};
const FStep Rite[] = {{S::Use},
                      {S::Prompt, 0, TEXT("The last crossing has been tolled")},
                      {S::Use},
                      {S::View},
                      {S::X, 4350},
                      {S::Y, -1670},
                      {S::AimAt, 0, TEXT(""), {4410, -1550, 145}},
                      {S::Prompt, 0, TEXT("[E] Sound the restored bell rope")},
                      {S::Use},
                      {S::View},
                      {S::X, 4050},
                      {S::Y, -1600},
                      {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
                      {S::Prompt, 0, TEXT("[E] Talk to Mara")},
                      {S::Capture, 0, TEXT("BelfryMara.png")},
                      {S::Use},
                      {S::ReadText, 0, TEXT("Ivar")},
                      {S::ReadText, 0, TEXT("Pull this rope")},
                      {S::Dismiss}};
const FStep Stair[] = {{S::View},
                       {S::Y, -1750},
                       {S::X, 5300},
                       {S::Y, -1170},
                       {S::X, 5100},
                       {S::Y, -150},
                       {S::X, 5500},
                       {S::AimAt, 0, TEXT(""), {5500, -254, 190}},
                       {S::Prompt, 0, TEXT("[E] Read ferry stone")},
                       {S::Use},
                       {S::ReadText, 0, TEXT("Signe, Bera")},
                       {S::ReadText, 0, TEXT("Ivar")},
                       {S::Dismiss},
                       {S::View},
                       {S::Y, 0}};

// Enter from the Tollhouse aisle with the lift lowered and return to the Belfry door.
void QueueEdda(FAutomationTestBase& Test, bool bTolled)
{
	static const FStep RideUp[] = {{S::View},
	                               {S::X, 4050},
	                               {S::Y, -1870},
	                               {S::X, 4250},
	                               {S::Y, -2490},
	                               {S::X, 4870},
	                               {S::AimAt, 0, TEXT(""), {4805, -2375, 114}},
	                               {S::Prompt, 0, TEXT("[E] Raise lift")},
	                               {S::Use},
	                               {S::Wait, 3.3},
	                               {S::View},
	                               {S::X, 5100},
	                               {S::AimAt, 0, TEXT(""), {5180, -2370, 458}},
	                               {S::Prompt, 0, TEXT("[E] Talk to Edda")}};
	QueueSteps(Test, RideUp);
	static const FStep Heard[] = {{S::Use}, {S::ReadText, 0, TEXT("I heard the last stroke")}};
	static const FStep Waiting[] = {{S::Use}, {S::ReadText, 0, TEXT("You know the rite")}};
	QueueSteps(Test, bTolled ? MakeArrayView(Heard) : MakeArrayView(Waiting));
	static const FStep RideDown[] = {{S::Dismiss},
	                                 {S::View},
	                                 {S::X, 4870},
	                                 {S::AimAt, 0, TEXT(""), {4805, -2375, 466}},
	                                 {S::Prompt, 0, TEXT("[E] Lower lift")},
	                                 {S::Use},
	                                 {S::Wait, 3.3},
	                                 {S::View},
	                                 {S::X, 4250},
	                                 {S::Y, -1870},
	                                 {S::X, 4050},
	                                 {S::Y, -1750}};
	QueueSteps(Test, RideDown);
}
void QueueRite(FAutomationTestBase& Test, bool bVisitEdda = false)
{
	if (FParse::Param(FCommandLine::Get(), TEXT("CaptureBelfry")))
	{
		// Hold the reply until Mara has finished turning back to the player.
		QueueSteps(Test, MakeArrayView(Rite).LeftChop(1));
		static const FStep Revisit[] = {
		    {S::Wait, 1.2}, {S::Capture, 0, TEXT("BelfryGreeting.png")}, {S::Dismiss}};
		QueueSteps(Test, Revisit);
	}
	else
		QueueSteps(Test, Rite);
	if (bVisitEdda)
		QueueEdda(Test, true);
	QueueSteps(Test, Stair);
}
void QueueThreshold(FAutomationTestBase& Test)
{
	static const FStep Approach[] = {
	    {S::X, 4050}, {S::Y, -1750}, {S::X, 4350}, {S::AimAt, 0, TEXT(""), {4500, -1750, 150}}};
	QueueSteps(Test, Approach);
}
void QueueBell(FAutomationTestBase& Test)
{
	QueueBellWarden(Test);
	static const FStep Approach[] = {{S::AimAt, 0, TEXT(""), {6070, -1750, 145}},
	                                 {S::Prompt, 0, TEXT("[E] Read the roll and toll the burial bell")}};
	QueueSteps(Test, Approach);
}
} // namespace BelfryWalk

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGuardCues, "HollowVault.GuardCues",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FGuardCues::RunTest(const FString&)
{
	using namespace BelfryWalk;
	QueueTollhouse(*this);
	QueueFerry(*this, true);
	QueueRegistry(*this, false, true);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	static const FStep Aisle[] = {{S::X, 5080}};
	QueueSteps(*this, Aisle);
	QueuePulseGuards(*this);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBelfryTest, "HollowVault.Belfry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FBelfryTest::RunTest(const FString&)
{
	using namespace BelfryWalk;
	QueueTollhouse(*this);
	QueueFerry(*this);
	QueueThreshold(*this);
	static const FStep MissingLesson[] = {
	    {S::Prompt, 0, TEXT("Learn the burial rite from Edda in the Counterweight Shaft")}};
	QueueSteps(*this, MissingLesson);
	QueueSteps(*this, Return);
	QueueRegistry(*this);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	static const FStep Exposed[] = {{S::X, 4900},
	                                {S::Pause},
	                                {S::Pack},
	                                {S::SelectItem, 0, TEXT("Sunbrand")},
	                                {S::AwaitRetry, 0, TEXT("[Enter] Retry from the Mourning Belfry")},
	                                {S::Enter},
	                                {S::Wait, .4}};
	QueueSteps(*this, Exposed);
	for (int Attempt = 0; Attempt < 2; ++Attempt)
	{
		QueueBell(*this);
		QueueRite(*this, Attempt == 0);
		static const FStep LoseRite[] = {
		    {S::X, 6370},
		    {S::AwaitRetry, 0, TEXT("[Enter] Retry from the Mourning Belfry")},
		    {S::Enter},
		    {S::Wait, .4},
		    {S::X, 4350},
		    {S::Y, -1670},
		    {S::AimAt, 0, TEXT(""), {4400, -1550, 138}},
		    {S::Prompt, 0, TEXT("The bell rope hangs slack")},
		    {S::View},
		    {S::Y, -1750},
		    {S::X, 5300},
		    {S::Y, -1150},
		    {S::X, 5100},
		    {S::AimAt, 0, TEXT(""), {5100, -980, 140}},
		    {S::Prompt, 0, TEXT("The bridge stair opens when the last crossing is tolled")},
		    {S::View},
		    {S::X, 5300},
		    {S::Y, -1750},
		    {S::X, 4650}};
		QueueSteps(*this, LoseRite);
		if (Attempt == 0)
		{
			QueueEdda(*this, false);
			static const FStep ReturnToWarden[] = {{S::X, 4650}};
			QueueSteps(*this, ReturnToWarden);
		}
	}
	QueueBell(*this);
	QueueRite(*this);
	static const FStep Bridge[] = {
	    {S::X, 6080}, {S::Fight, 0, TEXT("Vault hound")},
	    {S::Y, 0},    {S::X, 7500},
	    {S::X, 7750}, {S::AwaitRetry, 0, TEXT("[Enter] Retry from the keeper approach")},
	    {S::Enter},   {S::Wait, .4}};
	QueueSteps(*this, Bridge);
	QueueVictory(*this);
	QueueDeparture(*this, true);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBelfryRelicTest, "HollowVault.RelicBelfry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FBelfryRelicTest::RunTest(const FString&)
{
	using namespace BelfryWalk;
	QueueTollhouse(*this);
	static const FStep Direct[] = {
	    {S::Y, 0}, {S::X, 6080}, {S::Fight, 0, TEXT("Vault hound")}, {S::Y, 0}, {S::X, 7500}};
	QueueSteps(*this, Direct);
	QueueVictory(*this);
	static const FStep RelicFirst[] = {{S::X, 9680},
	                                   {S::AimAt, 0, TEXT(""), {9675, -148, 129}},
	                                   {S::Prompt, 0, TEXT("[E] Take Namesake relic")},
	                                   {S::Use},
	                                   {S::Pack},
	                                   {S::SelectItem, 0, TEXT("Namesake relic")},
	                                   {S::ReadText, 0, TEXT("mother's hand")},
	                                   {S::Pack},
	                                   {S::View},
	                                   {S::Pause, 0, TEXT("well in Hollowmere")},
	                                   {S::Prompt, 0, TEXT("[E] Open gate to Hollowmere")},
	                                   {S::Use},
	                                   {S::Wait, 1.2},
	                                   {S::ForwardToX, -2700},
	                                   {S::EyeHeight, 455},
	                                   {S::AimAt, 0, TEXT(""), {-2650, 180, 369}},
	                                   {S::Prompt, 0, TEXT("[E] Return the Namesake")}};
	QueueSteps(*this, RelicFirst);
	static const FStep Home[] = {{S::Pack},
	                             {S::SelectItem, 0, TEXT("Namesake relic")},
	                             {S::ReadText, 0, TEXT("mother's hand")},
	                             {S::Pack}};
	QueueSteps(*this, Home);
	QueueToCistern(*this);
	static const FStep Tollhouse[] = {{S::X, 4000}, {S::Y, -1390}};
	QueueSteps(*this, Tollhouse);
	QueueRegistry(*this);
	QueueThreshold(*this);
	static const FStep MissingRoll[] = {{S::Prompt, 0, TEXT("Find the passenger roll in the Ferry Grave")}};
	QueueSteps(*this, MissingRoll);
	QueueSteps(*this, Return);
	QueueFerry(*this);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	// The old keeper landing is already behind us. Bank the relic and both leads before the Warden.
	QueueSteps(*this, Return);
	QueueToSquare(*this);
	QueueSteps(*this, Home);
	QueueToCistern(*this);
	// Change the gate *after* the Belfry checkpoint. A retry must reopen both leaves.
	static const FStep ShutGate[] = {
	    {S::X, 7000},       {S::X, 9680},   {S::Prompt, 0, TEXT("[E] Close door")},
	    {S::Use},           {S::Wait, 1.2}, {S::Prompt, 0, TEXT("[E] Open gate to Hollowmere")},
	    {S::Blocked, 9800}, {S::X, 7000}};
	QueueSteps(*this, ShutGate);
	static const FStep Fall[] = {{S::X, 4000},
	                             {S::Y, 1730},
	                             {S::X, 4670},
	                             {S::AwaitRetry, 0, TEXT("[Enter] Retry from the Mourning Belfry")},
	                             {S::Enter},
	                             {S::Wait, .4},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Namesake relic")},
	                             {S::ReadText, 0, TEXT("mother's hand")},
	                             {S::Pack}};
	QueueSteps(*this, Fall);
	QueueBell(*this);
	QueueRite(*this);
	static const FStep Leave[] = {
	    {S::X, 9680},
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Namesake relic")},
	    {S::ReadText, 0, TEXT("Ivar")},
	    {S::Pack},
	    // Retry at the Belfry restored the open gate. Walk through without using it again.
	    {S::Prompt, 0, TEXT("[E] Close door")},
	    {S::ForwardToX, -2700},
	    {S::EyeHeight, 455},
	    {S::AimAt, 0, TEXT(""), {-2650, 180, 369}},
	    {S::Prompt, 0, TEXT("[E] Return the Namesake")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Ivar")},
	    {S::ReadText, 0, TEXT("well")}};
	QueueSteps(*this, Leave);
	return true;
}

#endif
