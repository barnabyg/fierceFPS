#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace
{
using namespace VaultWalk;
using S = EStep;

void QueueCounter(FAutomationTestBase& Test)
{
	QueueEnterShop(Test);
	static const FStep Pan[] = {{S::AimAt, 0, TEXT(""), {-2700, -1240, 394}},
	                            {S::Prompt, 0, TEXT("[E] Trade with Halvar")}};
	QueueSteps(Test, Pan);
}
void QueueFirstDescent(FAutomationTestBase& Test)
{
	QueueLeaveShop(Test);
	static const FStep Camp[] = {{S::X, 0}, {S::EyeHeight, 155}};
	QueueSteps(Test, Camp);
	QueueCisternWithSupplies(Test);
}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeBuyTest, "HollowVault.TradeBuy",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeBuyTest::RunTest(const FString&)
{
	QueueCounter(*this);
	static const FStep Counter[] = {{S::Use},
	                                {S::ReadText, 0, TEXT("Purse   10 marks")},
	                                {S::Use},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                                {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                                {S::ReadText, 0, TEXT("8 marks each")},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Dismiss},
	                                {S::Dismiss},
	                                {S::Pack},
	                                {S::Purse, 0, TEXT("10 marks")},
	                                {S::MissingItem, 0, TEXT("Rowan tonic")},
	                                {S::Pack},
	                                {S::Use},
	                                {S::Use},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("0 in stock")},
	                                {S::ReadText, 0, TEXT("Sold out")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("0 in stock")},
	                                {S::NextItem},
	                                {S::ReadText, 0, TEXT("Need more marks")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Dismiss},
	                                {S::Dismiss},
	                                {S::Pack},
	                                {S::Purse, 0, TEXT("2 marks")},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                {S::MissingItem, 0, TEXT("Stamina draught")},
	                                {S::Pack}};
	QueueSteps(*this, Counter);
	QueueFirstDescent(*this);
	// Both the purchased dose and the free camp dose can heal a wound.
	static const FStep Drink[] = {{S::Y, 0},
	                              {S::X, 4000},
	                              {S::Y, -1390},
	                              {S::X, 4050},
	                              {S::Y, -1870},
	                              {S::X, 4250},
	                              {S::Y, -2790},
	                              {S::RememberHealth},
	                              {S::Exposed, 0, TEXT("The moth wounds the explorer")},
	                              {S::Pack},
	                              {S::SelectItem, 0, TEXT("Rowan tonic")},
	                              {S::MenuRow, 0, TEXT("Rowan tonic   x2")},
	                              {S::Use},
	                              {S::TonicDoses, 1},
	                              {S::Pack},
	                              {S::RememberHealth},
	                              {S::Exposed, 0, TEXT("A second dive leaves a wound for the last tonic")},
	                              {S::Pack},
	                              {S::SelectItem, 0, TEXT("Rowan tonic")},
	                              {S::Use},
	                              {S::Drank}};
	QueueSteps(*this, Drink);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeSaleTest, "HollowVault.TradeSale",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeSaleTest::RunTest(const FString&)
{
	QueueGreeting(*this);
	static const FStep Journal[] = {{S::X, 590}, {S::Y, -90},
	                                {S::Camp},   {S::Prompt, 0, TEXT("[E] Take Field journal")},
	                                {S::Use},    {S::View}};
	QueueSteps(*this, Journal);
	QueueCisternWithSupplies(*this);
	static const FStep Salvage[] = {{S::Y, 0},
	                                {S::X, 3200},
	                                {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")},
	                                {S::Use},
	                                {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                                {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	                                {S::Use},
	                                {S::View}};
	QueueSteps(*this, Salvage);
	QueueToSquare(*this);
	QueueCounter(*this);
	static const FStep Sell[] = {{S::Use},
	                             {S::ReadText, 0, TEXT("Purse   10 marks")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                             {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Field journal   x1")},
	                             {S::ReadText, 0, TEXT("Quest item")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Field journal   x1")},
	                             {S::ChooseRow, 0, TEXT("Sunbrand   x1   Equipped")},
	                             {S::ReadText, 0, TEXT("Equipped")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Sunbrand   x1   Equipped")},
	                             {S::ReadText, 0, TEXT("Purse   10 marks")},
	                             {S::ChooseRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::ReadText, 0, TEXT("5 marks each")},
	                             {S::Dismiss},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::ReadText, 0, TEXT("0 in stock")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   15 marks")},
	                             {S::MissingRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Buy")},
	                             {S::Use},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Stamina draught   x1")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   1 mark")},
	                             {S::ReadText, 0, TEXT("0 in stock")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Rowan tonic   x2")},
	                             {S::ReadText, 0, TEXT("4 marks each")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::ReadText, 0, TEXT("Purse   5 marks")},
	                             {S::ReadText, 0, TEXT("1 in stock")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Cistern dagger")},
	                             {S::Use},
	                             {S::Pack},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Sunbrand   x1")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   21 marks")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Buy")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::ReadText, 0, TEXT("20 marks each")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   1 mark")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::ChooseRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::Use},
	                             {S::MenuRow, 1, TEXT("Cistern dagger   x1   Equipped")},
	                             {S::Pack},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::ReadText, 0, TEXT("10 marks each")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   11 marks")},
	                             {S::MenuRow, 0, TEXT("Cistern dagger   x1   Equipped")},
	                             {S::MissingRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::Hand, 4, TEXT("Cistern dagger")},
	                             {S::Pack}};
	QueueSteps(*this, Sell);
	QueueLeaveShop(*this);
	QueueToCistern(*this);
	static const FStep EmptyPlinth[] = {{S::X, 3200},
	                                    {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                    {S::Prompt},
	                                    {S::Use},
	                                    {S::Pack},
	                                    {S::Purse, 0, TEXT("11 marks")},
	                                    {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	                                    {S::MenuRow, 0, TEXT("Field journal   x1")},
	                                    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                    {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                                    {S::MenuRow, 0, TEXT("Cistern dagger   x1   Equipped")},
	                                    {S::Pack}};
	QueueSteps(*this, EmptyPlinth);
	QueueToSquare(*this);
	QueueCounter(*this);
	static const FStep Revisit[] = {{S::Use},
	                                {S::ReadText, 0, TEXT("Purse   11 marks")},
	                                {S::Use},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                {S::MenuRow, 0, TEXT("Stamina draught   x0")},
	                                {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                                {S::Dismiss},
	                                {S::Dismiss}};
	QueueSteps(*this, Revisit);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeRetryTest, "HollowVault.TradeRetry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeRetryTest::RunTest(const FString&)
{
	QueueCounter(*this);
	static const FStep Buy[] = {{S::Use},
	                            {S::Use},
	                            {S::ReadText, 0, TEXT("Purse   10 marks")},
	                            {S::Enter},
	                            {S::ReadText, 0, TEXT("Purse   2 marks")},
	                            {S::MenuRow, 0, TEXT("Rowan tonic   x0")},
	                            {S::Dismiss},
	                            {S::Dismiss}};
	QueueSteps(*this, Buy);
	QueueFirstDescent(*this);
	static const FStep ReachKeeper[] = {{S::Y, 0}, {S::X, 6080}, {S::Fight, 0, TEXT("Vault hound")},
	                                    {S::View}, {S::Y, 0},    {S::X, 7500}};
	QueueSteps(*this, ReachKeeper);

	// Compare the same landing, world pickup, clerk and counter before either death and after each retry.
	static const FStep Cistern[] = {{S::Pack},
	                                {S::Purse, 0, TEXT("2 marks")},
	                                {S::Hand, 2, TEXT("Sunbrand")},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x2")},
	                                {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	                                {S::MissingItem, 0, TEXT("Cistern dagger")},
	                                {S::Pack},
	                                {S::X, 3200},
	                                {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")}};
	static const FStep Collect[] = {{S::Use},
	                                {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                                {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	                                {S::Use},
	                                {S::Pack},
	                                {S::SelectItem, 0, TEXT("Cistern dagger")},
	                                {S::Use},
	                                {S::Hand, 4, TEXT("Cistern dagger")},
	                                {S::Pack}};
	static const FStep Visit[] = {{S::View},     {S::X, 4000},
	                              {S::Y, -1390}, {S::X, 4050},
	                              {S::Y, -1600}, {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
	                              {S::Use},      {S::ReadText, 0, TEXT("Look at the boarding tally")},
	                              {S::Dismiss},  {S::View},
	                              {S::Y, -1390}, {S::X, 4000}};
	static const FStep CheckStock[] = {{S::Use},
	                                   {S::Use},
	                                   {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                   {S::MenuRow, 0, TEXT("Rowan tonic   x0")},
	                                   {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                                   {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                                   {S::Dismiss},
	                                   {S::ChooseRow, 0, TEXT("Sell")},
	                                   {S::Use},
	                                   {S::ChooseRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                                   {S::ReadText, 0, TEXT("0 in stock")}};
	static const FStep Sell[] = {{S::Use},
	                             {S::MissingRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::ReadText, 0, TEXT("Purse   7 marks")},
	                             {S::ChooseRow, 0, TEXT("Rowan tonic   x2")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   11 marks")},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::ReadText, 0, TEXT("1 in stock")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::Purse, 0, TEXT("11 marks")},
	                             {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::Pack}};
	static const FStep ReadAndFall[] = {{S::X, 4000},
	                                    {S::Y, -1390},
	                                    {S::X, 4210},
	                                    {S::AimAt, 0, TEXT(""), {4210, -1490, 95}},
	                                    {S::Use},
	                                    {S::ReadText, 0, TEXT("Twelve strokes")},
	                                    {S::Dismiss},
	                                    {S::View},
	                                    {S::X, 4050},
	                                    {S::Y, -1600},
	                                    {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
	                                    {S::Use},
	                                    {S::ReadText, 0, TEXT("twelve fares")},
	                                    {S::Dismiss},
	                                    {S::View},
	                                    {S::Y, -1390},
	                                    {S::X, 4000},
	                                    {S::Y, 0},
	                                    {S::X, 7750},
	                                    {S::AwaitRetry, 0, TEXT("[Enter] Retry from the keeper approach")},
	                                    {S::Enter},
	                                    {S::Wait, 1}};
	for (int32 VisitNumber = 0; VisitNumber < 3; ++VisitNumber)
	{
		QueueSteps(*this, Cistern);
		QueueSteps(*this, Collect);
		QueueSteps(*this, Visit);
		QueueToSquare(*this);
		QueueCounter(*this);
		QueueSteps(*this, CheckStock);
		if (VisitNumber == 2)
			break;
		QueueSteps(*this, Sell);
		QueueLeaveShop(*this);
		QueueToCistern(*this);
		QueueSteps(*this, ReadAndFall);
	}
	return true;
}
#endif
