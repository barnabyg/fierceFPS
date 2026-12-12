#include "VaultFerry.h"
#include "VaultSiltCrab.h"
#include "VaultStonework.h"
#include "VaultFloodedLock.h"
#include "VaultDoor.h"
#include "VaultPickup.h"
#include "VaultSpeaker.h"

namespace
{
void BuildFerryGrave(const FVaultStonework& Stonework)
{
	Stonework.Box({1700, -3890, -150}, {2980, -2290, -80}, Stonework.Stone);
	Stonework.Box({1680, -3910, -150}, {1700, -2290, 410}, Stonework.Stone);
	Stonework.Box({1700, -3910, -150}, {2980, -3890, 410}, Stonework.Stone);
	Stonework.Box({1680, -3910, 410}, {2980, -2290, 435}, Stonework.Stone);
	Stonework.Box({2960, -3890, -150}, {2980, -3670, 410}, Stonework.Stone);
	Stonework.Box({2960, -3390, -150}, {2980, -2290, 410}, Stonework.Stone);
	Stonework.Box({2960, -3670, 185}, {2980, -3390, 410}, Stonework.Timber);
	// The ferry lies on its keel. Snapped ribs rise either side of the surviving deck planks.
	for (int Rib = 0; Rib < 8; ++Rib)
	{
		const double Y = -3610. + 131. * Rib;
		const double Beam = 182. - 17. * FMath::Abs(Rib - 3);
		Stonework.Box({2250. - Beam, Y - 7, -80}, {2250. + Beam, Y + 7, -65}, Stonework.Timber);
		for (int Side : {-1, 1})
			Stonework.Piece(Stonework.Cube, {2250. + Side * Beam, Y, -32}, {15, 15, 103}, Stonework.Timber,
			                FRotator(-21. * Side, 0, 0));
	}
	auto* Strakes = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Crab/WreckStrakes.WreckStrakes"));
	auto* Hull = Stonework.Piece(Strakes, {2250, -3100, -67}, {100, 100, 100}, Stonework.Timber);
	// The surviving ribs carry the collision. Splintered planks do not catch the capsule.
	Hull->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	for (int Board = -2; Board <= 2; ++Board)
		Stonework.Box({2236. + Board * 29, -3630, -65}, {2263. + Board * 29, -2585, -57}, Stonework.Timber);
	Stonework.Box({2133, -2660, -57}, {2144, -2610, -8}, Stonework.Timber);
	Stonework.Box({2356, -2660, -57}, {2367, -2610, -8}, Stonework.Timber);
	Stonework.Box({2115, -2660, -8}, {2385, -2610, 0}, Stonework.Timber);
	Stonework.Piece(Stonework.Cylinder, {2346, -2645, 2}, {7, 7, 4}, Stonework.Bronze);
	Stonework.Sign({2470, -3882, 187}, TEXT("FERRY GRAVE"), 29);
	Stonework.Light({2340, -3440, 108}, {1, .65f, .36f}, 4800, 970);
	Stonework.Light({2230, -2730, 151}, {.60f, .78f, .89f}, 4200, 800);
	auto& World = *Stonework.Room.GetWorld();
	auto* Tor = World.SpawnActor<AVaultSeatedSpeaker>(FVector(2250, -3680, -80), FRotator(0, 90, 0));
	Tor->DressFerryman();
	Tor->Conversation = {TEXT("Tor"),
	                     {{TEXT("Greeting"),
	                       {TEXT("I was the ferryman. The bell never answered our last crossing. Ivar tied "
	                             "the roll in oilskin before he went over."),
	                        {{TEXT("Where did the roll come to rest?"), TEXT("Bow")}}}},
	                      {TEXT("Bow"),
	                       {TEXT("Walk the ribs to the bow seat with the bronze nail. The roll caught there. "
	                             "The freight hatch past the bow opens back to Mara."),
	                        {{TEXT("Ask about the crossing"), TEXT("Greeting")}}}}}};
	// His split oar rests against the stern, its long blade visible from the lock.
	Stonework.Piece(Stonework.Cylinder, {2322, -3693, 28}, {7, 7, 208}, Stonework.Timber, FRotator(17, 0, 0));
	Stonework.Piece(Stonework.Cube, {2284, -3693, 149}, {24, 5, 66}, Stonework.Timber, FRotator(17, 0, 0));
	auto* Roll = World.SpawnActor<AVaultPickup>(FVector(2250, -2635, 1), FRotator::ZeroRotator);
	Roll->Configure({TEXT("FerryGrave.Roll"), TEXT("PassengerRoll"), 1});
	auto* Fitting = World.SpawnActor<AVaultPickup>(FVector(2330, -2635, 1), FRotator::ZeroRotator);
	Fitting->Configure({TEXT("FerryGrave.Cleat"), TEXT("FerryFitting"), 1});
}
void BuildFreightPassage(const FVaultStonework& Stonework)
{
	// A former cargo ramp climbs from the bow into the freight corridor west of the Tollhouse.
	Stonework.Box({1680, -2310, -150}, {1960, -2290, 410}, Stonework.Stone);
	Stonework.Box({2220, -2310, -150}, {2980, -2290, 410}, Stonework.Stone);
	Stonework.Box({1960, -2310, 310}, {2220, -2290, 410}, Stonework.Timber);
	for (int Tread = 0; Tread < 4; ++Tread)
	{
		const double Y = -2490. + 45 * Tread;
		Stonework.Box({1960, Y, -80}, {2220, Y + 45, -60. + 20 * Tread}, Stonework.Floor);
	}
	Stonework.Box({1960, -2310, -70}, {3500, -2050, 0}, Stonework.Floor);
	Stonework.Box({1940, -2310, -70}, {1960, -2030, 310}, Stonework.Stone);
	Stonework.Box({1960, -2050, 0}, {3500, -2030, 310}, Stonework.Stone);
	Stonework.Box({2220, -2310, 0}, {3500, -2290, 310}, Stonework.Stone);
	Stonework.Box({1940, -2310, 310}, {3500, -2030, 333}, Stonework.Timber);
	Stonework.Light({2250, -2160, 208}, {1, .71f, .36f}, 2600, 690);
	Stonework.Light({3250, -2160, 208}, {1, .71f, .36f}, 2900, 690);
	auto* Hatch = Stonework.Room.GetWorld()->SpawnActor<AVaultBarredDoor>(FVector(3490, -2160, 130),
	                                                                      FRotator(0, 180, 0));
	Hatch->ConfigureBar(Stonework.Cube, 280, TEXT("Lift freight hatch bar"),
	                    TEXT("Barred from the Ferry Grave"));
	Hatch->SetActorScale3D({.20, 1.96, 2.60});
	CastChecked<UStaticMeshComponent>(Hatch->GetRootComponent())->SetMaterial(0, Stonework.Timber);
	auto* Bar = NewObject<UStaticMeshComponent>(Hatch);
	Bar->SetupAttachment(Hatch->GetRootComponent());
	Bar->SetStaticMesh(Stonework.Cube);
	Bar->SetMaterial(0, Stonework.Iron);
	Bar->SetWorldScale3D({.12, 2.09, .13});
	Bar->SetWorldLocation({3477, -2160, 125});
	Bar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Bar->RegisterComponent();
}
} // namespace

void BuildFerryRoute(const FVaultStonework& Stonework)
{
	// The wheels stand on the dry east bank. The lower towpath crosses the lock to the west.
	Stonework.Box({3420, -3890, -150}, {3950, -2310, 0}, Stonework.Floor);
	Stonework.Box({3950, -3890, -150}, {3970, -2290, 410}, Stonework.Stone);
	Stonework.Box({3420, -3910, -150}, {3970, -3890, 410}, Stonework.Stone);
	Stonework.Box({3420, -3890, 410}, {3970, -2310, 435}, Stonework.Stone);
	// The intake's winding drum hangs in bearings on the overhead timber frame.
	auto* Drum = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Crab/LockWindlass.LockWindlass"));
	Stonework.Piece(Drum, {3660, -2800, 317}, {125, 125, 125}, Stonework.Iron, FRotator(0, 0, 90));
	for (double Y : {-2890., -2710.})
	{
		Stonework.Box({3425, Y - 8, 0}, {3447, Y + 8, 292}, Stonework.Timber);
		Stonework.Box({3910, Y - 8, 0}, {3932, Y + 8, 292}, Stonework.Timber);
		Stonework.Box({3424, Y - 9, 277}, {3933, Y + 9, 297}, Stonework.Timber);
		Stonework.Box({3644, Y - 11, 294}, {3676, Y + 11, 330}, Stonework.Iron);
	}
	Stonework.Inscription(
	    {3870, -2460, 140}, {15, 105, 71}, Stonework.Timber, TEXT("lock marks"),
	    TEXT("The brass stripes mark the falling water. Shut the intake first. When the middle "
	         "stripe shows, open the outfall. The gate to the lower towpath rises at low water."));
	Stonework.Box({3878, -2495, 0}, {3898, -2425, 153}, Stonework.Timber);
	Stonework.Light({3580, -2660, 185}, {.51f, .76f, .85f}, 3800, 760);
	// Coping and ferry gate keep the player on the bank until the lower towpath drains.
	Stonework.Box({2980, -3910, -160}, {3420, -2290, -145}, Stonework.Stone);
	Stonework.Box({2980, -2310, -150}, {3620, -2290, 410}, Stonework.Stone);
	Stonework.Box({2980, -3910, -150}, {3420, -3890, 410}, Stonework.Stone);
	Stonework.Box({2980, -3890, 410}, {3420, -2310, 435}, Stonework.Stone);
	for (double Z : {52., 103., 156.})
	{
		Stonework.Box({3400, -3390, Z}, {3415, -2290, Z + 10}, Stonework.Iron);
		Stonework.Box({3400, -3890, Z}, {3415, -3670, Z + 10}, Stonework.Iron);
	}
	for (double Y : {-3877., -3682., -3378., -2990., -2650., -2320.})
		Stonework.Box({3400, Y, -145}, {3420, Y + 13, 170}, Stonework.Timber);
	Stonework.Box({3100, -2815, -145}, {3130, -2785, 44}, Stonework.Timber);
	for (double Z : {-82., -43., -2.})
		Stonework.Box({3098, -2817, Z}, {3132, -2783, Z + 6}, Stonework.Bronze);
	for (int Tread = 0; Tread < 4; ++Tread)
	{
		const double X = 3385. - 35 * Tread;
		Stonework.Box({X, -3670, -145}, {X + 35, -3390, -20. * (Tread + 1)}, Stonework.Floor);
	}
	Stonework.Box({2980, -3670, -145}, {3280, -3390, -80}, Stonework.Floor);
	Stonework.Light({3600, -3420, 265}, {.60f, .75f, .86f}, 4200, 900);
	Stonework.Room.GetWorld()->SpawnActor<AVaultFloodedLock>()->Build(Stonework);
	Stonework.Room.GetWorld()->SpawnActor<AVaultSiltCrab>(FVector(3750, -2800, 43), FRotator(0, 90, 0));
	BuildFerryGrave(Stonework);
	BuildFreightPassage(Stonework);
}
