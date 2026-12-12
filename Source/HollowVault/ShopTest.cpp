#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace
{
using S = VaultWalk::EStep;
}

void VaultWalk::QueueEnterShop(FAutomationTestBase& Test)
{
	static const FStep Visit[] = {
	    {S::View},
	    {S::X, -2700},
	    {S::Turn, -90},
	    {S::Capture, 0, TEXT("Shop.png")},
	    {S::View},
	    {S::Y, -546},
	    {S::AimAt, 0, TEXT(""), {-2700, -720, 413}, TEXT("Shop")},
	    {S::Capture, 0, TEXT("Cottage.png")},
	    {S::Prompt, 0, TEXT("[E] Open door")},
	    {S::Use},
	    {S::Prompt},
	    {S::Use},
	    {S::Capture, 0, TEXT("CottageSwing.png")},
	    {S::Wait, .66},
	    {S::Prompt, 0, TEXT("[E] Close door")},
	    {S::View},
	    {S::Y, -890},
	    {S::Turn, -90},
	    {S::Capture, 0, TEXT("Provisions.png")},
	    {S::View},
	    {S::Y, -1155},
	    {S::AimAt, 0, TEXT(""), {-2700, -1340, 437}},
	    {S::Capture, 0, TEXT("Halvar.png")},
	};
	QueueSteps(Test, Visit);
}

void VaultWalk::QueueLeaveShop(FAutomationTestBase& Test)
{
	static const FStep Leave[] = {
	    {S::View},
	    {S::Y, -890},
	    {S::Turn, 90},
	    {S::Prompt, 0, TEXT("[E] Close door")},
	    {S::Use},
	    {S::Wait, 1.2},
	    {S::Prompt, 0, TEXT("[E] Open door")},
	    {S::Use},
	    {S::Wait, 1.2},
	    {S::View},
	    {S::Y, -546},
	    {S::Turn, 90},
	    {S::Capture, 0, TEXT("ShopExit.png")},
	    {S::Turn, -90},
	    {S::Prompt, 0, TEXT("[E] Close door")},
	    {S::Use},
	    {S::Wait, 1.2},
	    {S::Prompt, 0, TEXT("[E] Open door")},
	    {S::View},
	    {S::Y, 0},
	};
	QueueSteps(Test, Leave);
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShopTest, "HollowVault.Shop",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FShopTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	static const FStep Greet[] = {
	    {S::Prompt, 0, TEXT("[E] Talk to Halvar")},
	    {S::Use},
	    {S::Wait, .7},
	    {S::ReadText, 0, TEXT("Hollowmere")},
	    {S::ReadText, 0, TEXT("bronze pan")},
	    {S::Portrait, 0, TEXT(""), {-2700, -1340, 444}},
	    {S::Capture, 0, TEXT("HalvarGreeting.png")},
	    {S::Dismiss},
	    {S::ViewRestored},
	    {S::AimAt, 0, TEXT(""), {-2700, -1240, 394}},
	    {S::Prompt, 0, TEXT("[E] Trade with Halvar")},
	    {S::Capture, 0, TEXT("Trade.png")},
	    {S::Use},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   10 marks")},
	    {S::Capture, 0, TEXT("Offers.png")},
	    {S::Dismiss},
	    {S::Dismiss},
	};
	for (int Visit = 0; Visit < 2; ++Visit)
	{
		QueueEnterShop(*this);
		QueueSteps(*this, Greet);
		QueueLeaveShop(*this);
	}
	return true;
}
#endif
