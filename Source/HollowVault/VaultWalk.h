#pragma once
#if WITH_DEV_AUTOMATION_TESTS
class FAutomationTestBase;
namespace VaultWalk
{
// Fall to the first sentinel in the practice room and retry at its entrance.
void QueueArmouryRetry(FAutomationTestBase& Test);
// Visit Halvar from the village start or square. Return after dismissing his menu.
void QueueEnterShop(FAutomationTestBase& Test);
void QueueLeaveShop(FAutomationTestBase& Test);
// Follow the road from Hollowmere down to the camp entrance.
void QueueDescent(FAutomationTestBase& Test);
// Descend from Hollowmere, visit Runa and return to the centre aisle.
void QueueGreeting(FAutomationTestBase& Test);
// Fresh camp through two deaths, backtracking and victory. Ends inside the treasury facing +X.
void QueueRetryVictory(FAutomationTestBase& Test);
// Between the Bell Cistern aisle and the centre of the square, via the solved mural.
void QueueToSquare(FAutomationTestBase& Test);
void QueueToCistern(FAutomationTestBase& Test);
// From the Tollhouse entrance aisle (4000, -1390), recover the passenger roll and return there via the hatch.
void QueueFerry(FAutomationTestBase& Test, bool bGuardSnap = false);
// Stand in the attack path and compare a held guard with a fresh tap on the next strike.
void QueueSnapGuards(FAutomationTestBase& Test);
void QueueDiveGuards(FAutomationTestBase& Test);
void QueuePulseGuards(FAutomationTestBase& Test);
// From the intake marks with Sunbrand drawn, evade the pincer and cut the flank.
void QueueCrab(FAutomationTestBase& Test, bool bReviewSnap);
// Fresh approach from camp, facing +X. Ends inside the solved seal.
void QueueApproach(FAutomationTestBase& Test);
// From the cistern landing with Sunbrand drawn. Evade, counterattack and inspect the award.
void QueueHound(FAutomationTestBase& Test);
void QueueDaggerHound(FAutomationTestBase& Test);
// From the seal with an empty pack. Tests the lock and retrieves Sunbrand before victory.
void QueueEncounter(FAutomationTestBase& Test);
// Dodge the marked dive in the Registry gallery and counterattack.
void QueueInkMoth(FAutomationTestBase& Test, bool WatchRise);
// Enter the bell floor, shelter against the pulse and defeat its guardian.
void QueueBellWarden(FAutomationTestBase& Test);
// From the Tollhouse entrance aisle. Learn the rite and ride the lift back to the same aisle.
void QueueRegistry(FAutomationTestBase& Test, bool WatchRise = false, bool bGuardDive = false);
// From the keeper landing with Sunbrand drawn. Ends inside the treasury facing +X.
void QueueVictory(FAutomationTestBase& Test);
// Compare axe and dagger guard costs at the restored sparring checkpoint.
void QueueGuardPairs(FAutomationTestBase& Test);
// Take the double gate from the treasury and return the Namesake at the well.
void QueueDeparture(FAutomationTestBase& Test, bool bRestored = false);
} // namespace VaultWalk
#endif
