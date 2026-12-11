#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalkSteps.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeBuyTest, "HollowVault.TradeBuy",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeBuyTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	QueueTollhouse(*this);
	// Use every camp and fixture dose so the last drink must come from the counter.
	static const FStep DrinkCampDose[] = {
	    {S::FixtureWound}, {S::Pack},       {S::SelectItem, 0, TEXT("Rowan tonic")},
	    {S::Use},          {S::FullHealth}, {S::Pack}};
	for (int32 Dose = 0; Dose < 3; ++Dose)
		QueueSteps(*this, DrinkCampDose);
	static const FStep Counter[] = {{S::X, 4320},
	                                {S::AimAt, 0, TEXT(""), {4320, -1490, 99}},
	                                {S::Prompt, 0, TEXT("[E] Trade with Mara")},
	                                {S::Use},
	                                {S::ReadText, 0, TEXT("10 marks")},
	                                {S::Use},
	                                {S::ReadText, 0, TEXT("8 marks each")},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Dismiss},
	                                {S::Dismiss},
	                                {S::Use},
	                                {S::Use},
	                                {S::ReadText, 0, TEXT("Purse   10 marks")},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("0 in stock")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("0 in stock")},
	                                {S::NextItem},
	                                {S::ReadText, 0, TEXT("Need more marks")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Dismiss},
	                                {S::Dismiss},
	                                {S::Use},
	                                {S::Use},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("0 in stock")},
	                                {S::Dismiss},
	                                {S::Dismiss},
	                                {S::FixtureWound},
	                                {S::Pack},
	                                {S::SelectItem, 0, TEXT("Rowan tonic")},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                {S::MissingRow, 0, TEXT("Stamina draught   x1")},
	                                {S::Use},
	                                {S::Drank}};
	QueueSteps(*this, Counter);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeSaleTest, "HollowVault.TradeSale",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeSaleTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	QueueTollhouse(*this, true);
	static const FStep Sell[] = {{S::X, 4320},
	                             {S::AimAt, 0, TEXT(""), {4320, -1490, 99}},
	                             {S::Use},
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
	                             {S::Hand, 4, TEXT("Cistern dagger")}};
	QueueSteps(*this, Sell);
	return true;
}
#endif
