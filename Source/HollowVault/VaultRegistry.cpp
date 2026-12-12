#include "VaultGameMode.h"
#include "VaultBelfry.h"
#include "VaultStonework.h"
#include "VaultInkMoth.h"
#include "VaultSpeaker.h"
#include "VaultRegistryLift.h"

void AVaultGameMode::BuildRegistry()
{
	auto* Room = GetWorld()->SpawnActor<AActor>();
	const FVaultStonework Stonework{*Room, Block, Kit.FindChecked(TEXT("Cylinder")),
	                                Kit.FindChecked(TEXT("Cone"))};
	auto Box = [&](FVector Min, FVector Max, UMaterialInterface* Finish) { Stonework.Box(Min, Max, Finish); };

	// Tablet gallery. The doorway in the east wall leads around the lift.
	Box({4050, -3580, -34}, {4750, -2310, 0}, Stonework.Floor);
	Box({4030, -3580, 0}, {4050, -2290, 510}, Stonework.Stone);
	Box({4050, -3580, 0}, {4750, -3560, 510}, Stonework.Stone);
	Box({4500, -2330, 0}, {4750, -2310, 510}, Stonework.Stone);
	Box({4050, -3580, 510}, {4750, -2310, 535}, Stonework.Stone);
	Box({4050, -2310, 410}, {4500, -2290, 510}, Stonework.Stone);
	Stonework.Inscription(
	    {4250, -3550, 150}, {200, 18, 96}, Stonework.Floor, TEXT("burial tablets"),
	    TEXT("Last ferry. Spaces ruled for twelve fares, every name uncut. Compare the blank lines "
	         "with the notches on Mara's tally. The barrow was sealed before the roll arrived. "
	         "The bell tender kept vigil up the Counterweight Shaft."));
	GetWorld()->SpawnActor<AVaultInkMoth>(FVector(4310, -3110, 335), FRotator(0, 90, 0));
	// The preceding entries have bronze name strips. The final tablet has only ruled spaces.
	for (int Line = 0; Line < 12; ++Line)
	{
		const double Z = 110. + 7 * Line;
		Stonework.Piece(Stonework.Cube, {4250, -3539, Z}, {164, 1.5, 1.5}, Stonework.Iron)
		    ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	for (double X : {4470., 4640.})
	{
		Box({X - 69, -3560, 105}, {X + 69, -3540, 197}, Stonework.Floor);
		for (double Z : {121., 138., 155., 172.})
			Box({X - 46, -3540, Z}, {X + 46, -3537, Z + 4}, Stonework.Bronze);
	}
	// Earlier sailings line the west wall. Repeated arched entries lead the eye to the missing one.
	auto* Niche = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Registry/TabletNiche.TabletNiche"));
	for (double Y : {-2480., -2770., -3060., -3350.})
	{
		auto* Panel = NewObject<UStaticMeshComponent>(Room);
		Panel->SetMobility(EComponentMobility::Static);
		Panel->SetStaticMesh(Niche);
		Panel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Panel->SetWorldLocation({4050, Y, 28});
		Panel->RegisterComponent();
	}
	Stonework.Sign({4250, -3540, 232}, TEXT("BURIAL TABLETS"), 20);
	Stonework.Light({4290, -3240, 280}, {.60f, .70f, .84f}, 4300, 850);
	Stonework.Light({4320, -2470, 230}, {1, .73f, .40f}, 2800, 700);
	// The gallery opens into the shaft at the foot of the long stair. Its other door
	// meets the lift at the low landing, one turn from the fare hall.
	Box({4730, -3350, 0}, {4750, -2580, 510}, Stonework.Stone);
	Box({4730, -2580, 240}, {4750, -2330, 510}, Stonework.Stone);
	Box({4750, -3580, -34}, {5250, -2310, 0}, Stonework.Floor);
	Box({4750, -3580, 0}, {5270, -3560, 720}, Stonework.Stone);
	Box({5250, -3560, 0}, {5270, -2310, 720}, Stonework.Stone);
	Box({4750, -2330, 0}, {5270, -2310, 720}, Stonework.Stone);
	Box({4730, -3560, 510}, {4750, -2310, 720}, Stonework.Stone);
	Box({4750, -3580, 720}, {5270, -2310, 742}, Stonework.Timber);
	for (int Tread = 0; Tread < 18; ++Tread)
	{
		const double StartY = -3350. + Tread * 38;
		Box({4990, StartY, 0}, {5250, StartY + 38, (Tread + 1.) * 20}, Stonework.Floor);
	}
	Box({4990, -2666, 0}, {5250, -2330, 360}, Stonework.Floor);
	Box({4750, -3350, 0}, {4990, -2580, 360}, Stonework.Stone);
	Box({4750, -3350, 360}, {4990, -2630, 415}, Stonework.Iron);
	Stonework.Light({5120, -3330, 350}, {.82f, .67f, .44f}, 3400, 800);
	Stonework.Light({5090, -2500, 595}, {1, .71f, .39f}, 3650, 660);
	auto* Edda = GetWorld()->SpawnActor<AVaultSeatedSpeaker>(FVector(5180, -2370, 360), FRotator(0, -110, 0));
	Edda->DressBellTender();
	Edda->Conversation.Speaker = TEXT("Edda");
	Edda->Conversation.RevisitAfter = TEXT("Edda.Rite");
	Edda->Conversation.OutcomeGreeting = VaultBelfry::Rite;
	Edda->Conversation.Lines = {
	    {TEXT("Greeting"),
	     {TEXT("I am Edda, the bell tender. I waited with my hand on the rope until the barrow doors closed. "
	           "No one brought me the names. Shall I teach you what I would have done?"),
	      {{TEXT("Teach me the burial rite."), TEXT("Instructions")}}}},
	    {TEXT("Revisit"),
	     {TEXT("You know the rite. Shall we go over it once more before you take the roll to the Belfry?"),
	      {{TEXT("Repeat the burial rite."), TEXT("Instructions")}}}},
	    {VaultBelfry::Rite,
	     {TEXT("I heard the last stroke from here. Twelve for the passengers and one for the crossing. "
	           "I can leave the rope now."),
	      {}}},
	    {TEXT("Instructions"),
	     {TEXT("Take the passenger roll to the Mourning Belfry. Read each name aloud, then toll the bell. "
	           "A stroke for each life. One last stroke for the crossing."),
	      {},
	      TEXT("Edda.Rite")}}};
	// Edda keeps a bronze handbell beside her seat.
	Stonework.Piece(Stonework.Cone, {5222, -2413, 395}, {34, 34, 49}, Stonework.Bronze);
	Stonework.Piece(Stonework.Cylinder, {5222, -2413, 425}, {6, 6, 17}, Stonework.Timber);
	Stonework.Sign({5055, -3549, 244}, TEXT("COUNTERWEIGHT SHAFT"), 17);
	Stonework.Box({4752, -2520, 685}, {5225, -2380, 710}, Stonework.Timber);
	auto* Lift = GetWorld()->SpawnActor<AVaultRegistryLift>(FVector(4870, -2455, 360), FRotator::ZeroRotator);
	Lift->Restore({});
}
