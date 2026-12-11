#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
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
                      {S::Capture, 0, TEXT("BelfryMara.png")},
                      {S::Use},
                      {S::ReadText, 0, TEXT("Ivar")},
                      {S::Dismiss},
                      {S::View},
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
		QueueSteps(*this, Rite);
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
	}
	QueueBell(*this);
	QueueSteps(*this, Rite);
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
	                                   {S::X, 7000},
	                                   {S::X, 4000},
	                                   {S::Y, -1390}};
	QueueSteps(*this, RelicFirst);
	QueueRegistry(*this);
	QueueThreshold(*this);
	static const FStep MissingRoll[] = {{S::Prompt, 0, TEXT("Find the passenger roll in the Ferry Grave")}};
	QueueSteps(*this, MissingRoll);
	QueueSteps(*this, Return);
	QueueFerry(*this);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	// The old keeper landing is already behind us. Bank the relic and both leads before the Warden.
	static const FStep Fall[] = {{S::X, 4050},
	                             {S::Y, -1390},
	                             {S::X, 4000},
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
	QueueSteps(*this, Rite);
	static const FStep Leave[] = {{S::X, 9680},
	                              {S::Pack},
	                              {S::SelectItem, 0, TEXT("Namesake relic")},
	                              {S::ReadText, 0, TEXT("Ivar")},
	                              {S::Pack},
	                              {S::Prompt, 0, TEXT("[E] Leave the Hollow Vault")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("Ivar")}};
	QueueSteps(*this, Leave);
	return true;
}

#endif
