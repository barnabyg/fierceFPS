#include "VaultGameMode.h"
#include "VaultInscription.h"
#include "VaultSpeaker.h"
#include "Components/TextRenderComponent.h"
#include "VaultDoor.h"
#include "VaultHound.h"
#include "VaultSentinel.h"
#include "VaultChapel.h"
#include "VaultPickup.h"
#include "VaultWisp.h"
#include "VaultVitality.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"

namespace
{
// Dimensions are centimetres. The causeways meet the mural and burial hall at floor level.
struct FRouteStonework
{
	AActor& Room;
	UStaticMesh* Cube;
	UStaticMesh* Cylinder;
	UStaticMesh* Cone;
	UMaterialInterface* Stone = Finish(TEXT("Ashlar"));
	UMaterialInterface* Floor = Finish(TEXT("Flagstone"));
	UMaterialInterface* Bronze = Finish(TEXT("Bronze"));
	UMaterialInterface* Timber = Finish(TEXT("Oak"));
	UMaterialInterface* Iron = Finish(TEXT("Iron"));

	static UMaterialInterface* Finish(const TCHAR* Name)
	{
		return LoadObject<UMaterialInterface>(nullptr,
		                                      *FString::Printf(TEXT("/Game/Vault/M_%s.M_%s"), Name, Name));
	}

	UStaticMeshComponent* Piece(UStaticMesh* Shape, FVector Centre, FVector Size,
	                            UMaterialInterface* Material, FRotator Rotation = FRotator::ZeroRotator) const
	{
		auto* Mesh = NewObject<UStaticMeshComponent>(&Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(Shape);
		Mesh->SetMaterial(0, Material);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldTransform(FTransform(Rotation, Centre, Size / 100.));
		Mesh->RegisterComponent();
		return Mesh;
	}
	void Box(FVector Min, FVector Max, UMaterialInterface* Material) const
	{
		Piece(Cube, (Min + Max) / 2, Max - Min, Material);
	}
	void Light(FVector Position, FLinearColor Tint, float Power, float Radius) const
	{
		auto* Lamp = NewObject<UPointLightComponent>(&Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(Position);
		Lamp->SetIntensity(Power);
		Lamp->SetLightColor(Tint);
		Lamp->SetAttenuationRadius(Radius);
		Lamp->RegisterComponent();
	}

	void Cistern() const
	{
		const FVector Centre(4000, 0, 0);
		auto Place = [this](const TCHAR* Name, FVector Location, double Yaw = 0.) {
			auto* Mesh = NewObject<UStaticMeshComponent>(&Room);
			Mesh->SetMobility(EComponentMobility::Static);
			Mesh->SetStaticMesh(
			    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Cistern/%s.%s"), Name, Name)));
			Mesh->SetWorldRotation(FRotator(0, Yaw, 0));
			Mesh->SetWorldLocation(Location);
			Mesh->SetCollisionProfileName(TEXT("BlockAll"));
			Mesh->RegisterComponent();
			return Mesh;
		};
		for (int Bay = 0; Bay < 12; ++Bay)
		{
			const double Yaw = Bay * 30.;
			Place(TEXT("DrumBay"), Centre, Yaw);
			if (Bay % 3 == 0)
				Place(TEXT("Causeway"), Centre, Yaw);
			else
				Place(TEXT("BlindWall"), Centre, Yaw);
		}
		auto* Water = Place(TEXT("BasinWater"), Centre);
		Water->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Water->SetCastShadow(false);
		Place(TEXT("Crossing"), Centre);
		Place(TEXT("FoundersBell"), {3990, -195, 0});
		Place(TEXT("BladeRest"), {3260, -95, 0});
		Light({3670, -310, 320}, {1, .65f, .32f}, 3800, 930);
		Light({4100, -420, 481}, {.47f, .72f, .82f}, 6300, 1070);
		Light({4390, 245, 355}, {.52f, .68f, 1}, 3800, 870);
		Light({4740, -160, 240}, {.50f, .71f, .88f}, 1850, 575);
		Light({3250, -170, 168}, {1, .67f, .33f}, 570, 325);
	}

	void Sign(FVector Position, const TCHAR* Name, float LetterHeight) const
	{
		auto* Letters = NewObject<UTextRenderComponent>(&Room);
		Letters->SetMobility(EComponentMobility::Static);
		Letters->SetWorldLocationAndRotation(Position, FRotator(0, 90, 0));
		Letters->SetHorizontalAlignment(EHTA_Center);
		Letters->SetWorldSize(LetterHeight);
		Letters->SetTextRenderColor(FColor(240, 212, 157));
		Letters->SetText(FText::FromString(Name));
		Letters->RegisterComponent();
	}
	void Inscription(FVector Position, FVector Size, UMaterialInterface* Finish, const TCHAR* Title,
	                 const TCHAR* Words) const
	{
		auto* Plaque = Room.GetWorld()->SpawnActor<AVaultInscription>(Position, FRotator::ZeroRotator);
		Plaque->Carve(Title, Words, Size, Finish);
	}
	void Tollhouse() const
	{
		// The fourth spoke ends in a 10 m fare hall. Two short doorways run south from its far wall.
		Box({3500, -2310, -34}, {4500, -985, 0}, Floor);
		Box({3480, -2310, 0}, {3500, -990, 410}, Stone);
		Box({4500, -2310, 0}, {4520, -990, 410}, Stone);
		Box({3500, -1015, 0}, {3830, -990, 410}, Stone);
		Box({4170, -1015, 0}, {4500, -990, 410}, Stone);
		Box({3830, -1015, 300}, {4170, -990, 410}, Timber);
		Sign({4000, -987, 317}, TEXT("TOLLHOUSE"), 25);
		Box({3480, -2310, 410}, {4520, -990, 435}, Timber);
		Box({3500, -2310, 0}, {4500, -2290, 410}, Stone);
		Box({3950, -2290, 0}, {4050, -1980, 410}, Stone);
		Box({3500, -2000, 0}, {3640, -1985, 410}, Stone);
		Box({3860, -2000, 0}, {4140, -1985, 410}, Stone);
		Box({4360, -2000, 0}, {4500, -1985, 410}, Stone);
		Box({3500, -2000, 245}, {4500, -1985, 310}, Timber);
		Sign({3750, -1979, 262}, TEXT("FLOODED LOCK"), 19);
		Sign({4250, -1979, 262}, TEXT("REGISTRY"), 19);
		Inscription({3580, -1980, 150}, {94, 13, 57}, Timber, TEXT("Flooded Lock sign"),
		            TEXT("Water gate. Beyond the Flooded Lock lies the wreck of the last ferry."));
		Inscription({4090, -1980, 150}, {91, 13, 57}, Timber, TEXT("Registry sign"),
		            TEXT("Registry. Take your boarding tally to the tablet keepers for a burial entry."));
		// An oak fare counter with a bronze rail and the clerk's notched board.
		Box({4140, -1520, 76}, {4470, -1465, 88}, Timber);
		for (double X : {4150., 4450.})
			Box({X, -1514, 0}, {X + 12, -1473, 76}, Timber);
		Box({4140, -1466, 72}, {4470, -1461, 77}, Bronze);
		Inscription({4210, -1490, 94}, {80, 39, 10}, Timber, TEXT("boarding tally"),
		            TEXT("Last ferry. Twelve strokes in Mara's hand, one fare for each passenger. The "
		                 "strip has no space for names. Those were written on the passenger roll."));
		for (int Mark = 0; Mark < 12; ++Mark)
		{
			const double X = 4178. + Mark * 5. + (Mark / 4) * 3.;
			Piece(Cube, {X, -1490, 99.1}, {1.7, 17, .25}, Bronze)
			    ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
		// The worn rope drops from a ceiling beam to a loose end beside the desk.
		Piece(Cylinder, {4410, -1550, 276}, {4, 4, 268}, Timber);
		Piece(Cylinder, {4402, -1549, 128}, {4, 4, 35}, Timber, {0, 0, 29});
		Light({4000, -930, 221}, {1, .70f, .36f}, 2000, 690);
		Light({4165, -1390, 267}, {1, .66f, .32f}, 4400, 750);
		Light({3750, -2040, 199}, {.36f, .68f, .84f}, 1950, 600);
		Light({4250, -2040, 199}, {.91f, .70f, .42f}, 1750, 600);
	}

	void Bridge() const
	{
		// The 24 m span climbs eight 15 cm risers, crosses the ravine, then descends.
		Box({4980, -299, -80}, {5020, 299, 0}, Floor);
		for (int Step = 0; Step < 8; ++Step)
		{
			const double Height = 15. * (Step + 1);
			Box({5000. + 50 * Step, -300, -110}, {5050. + 50 * Step, 300, Height}, Floor);
			Box({7350. - 50 * Step, -300, -110}, {7400. - 50 * Step, 300, Height}, Floor);
		}
		Box({5400, -300, 48}, {7000, 300, 120}, Floor);
		Box({4980, -650, -540}, {7410, 720, -500}, Stone);
		Box({4985, -660, -540}, {7410, -630, 690}, Stone);
		Box({4985, 695, -540}, {6125, 720, 690}, Stone);
		Box({6375, 695, -540}, {7410, 720, 690}, Stone);
		Box({6125, 695, 610}, {6375, 720, 690}, Stone);
		Box({4985, -660, 680}, {7410, 720, 710}, Stone);
		for (double X : {5000., 7390.})
		{
			Box({X, -655, -530}, {X + 20, -270, 680}, Stone);
			Box({X, 270, -530}, {X + 20, 715, 680}, Stone);
			Box({X, -275, -530}, {X + 20, 275, -10}, Stone);
		}
		auto* Masonry = NewObject<UStaticMeshComponent>(&Room);
		Masonry->SetMobility(EComponentMobility::Static);
		Masonry->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/NamesBridge.NamesBridge")));
		Masonry->SetWorldLocation({6200, 0, 0});
		Masonry->SetCollisionProfileName(TEXT("BlockAll"));
		Masonry->RegisterComponent();
		// A narrow stair returns anyone who jumps into the ravine to the west landing.
		for (int Tread = 0; Tread < 25; ++Tread)
		{
			const double X = 5050. + Tread * 30;
			Box({X, -490, -525}, {X + 30, -292, 20. - Tread * 21}, Floor);
		}
		for (double X : {5500., 6000., 6500., 7000.})
			Light({X, -390, 240}, {.38f, .59f, .83f}, 1950, 800);
		Light({5580, 50, 430}, {.48f, .61f, .77f}, 4100, 850);
		Light({7200, 125, 390}, {1, .57f, .24f}, 3400, 880);
	}
	void Armoury() const
	{
		// Two perpendicular aisles leave the armoury exit out of sight from the fork.
		Box({3600, 990, -40}, {4400, 2020, 0}, Floor);
		Box({4400, 1450, -40}, {5410, 2020, 0}, Floor);
		Box({3580, 990, -20}, {3600, 2030, 450}, Stone);
		Box({3600, 2010, -20}, {5410, 2030, 450}, Stone);
		Box({3700, 990, 440}, {4300, 1020, 690}, Stone);
		Box({3600, 990, -20}, {3830, 1010, 450}, Stone);
		Box({4170, 990, -20}, {4400, 1010, 450}, Stone);
		Box({4380, 990, -20}, {4400, 1450, 450}, Stone);
		Box({4380, 1430, -20}, {5410, 1450, 450}, Stone);
		Box({3580, 990, 440}, {4400, 2030, 470}, Stone);
		Box({4400, 1430, 440}, {5410, 2030, 470}, Stone);
		for (double Y : {1200., 1560.})
		{
			Box({3650, Y - 65, 0}, {3680, Y + 65, 30}, Timber);
			Piece(Cube, {3660, Y - 50, 115}, {20, 18, 205}, Timber, FRotator(0, 0, -10));
			Piece(Cube, {3660, Y + 55, 93}, {20, 18, 165}, Timber, FRotator(0, 0, 19));
			Piece(Cube, {3660, Y, 126}, {20, 157, 18}, Iron, FRotator(0, 0, 8));
		}
		auto* Forge = NewObject<UStaticMeshComponent>(&Room);
		Forge->SetMobility(EComponentMobility::Static);
		Forge->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Armoury/Forge.Forge")));
		Forge->SetWorldLocation({4790, 1935, 0});
		Forge->RegisterComponent();
		Box({4690, 1880, 0}, {4890, 1985, 76}, Stone);
		auto* Embers = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Camp/M_Ember.M_Ember"));
		for (int Coal = 0; Coal < 6; ++Coal)
			Piece(Cube, {4730. + 23 * Coal, 1930. + 12 * (Coal % 2), 99}, {25, 26, 15}, Embers,
			      FRotator(0, Coal * 17., 8));
		Piece(Cube, {4880, 1940, 250}, {48, 84, 440}, Timber, FRotator(0, 0, 18));
		auto* Lantern = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Lantern.Lantern"));
		auto* Marker = NewObject<UStaticMeshComponent>(&Room);
		Marker->SetMobility(EComponentMobility::Static);
		Marker->SetStaticMesh(Lantern);
		Marker->SetWorldLocation({3820, 962, 113});
		Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Marker->RegisterComponent();
		Light({3835, 927, 143}, {1, .57f, .22f}, 1350, 520);
		Light({4100, 1550, 308}, {.45f, .55f, .73f}, 3800, 830);
		Light({4790, 1890, 135}, {1, .29f, .075f}, 3100, 760);
		// Grazing cool light separates the raised mace and visor from the forge shadow.
		Light({4940, 1530, 218}, {.55f, .68f, .84f}, 720, 365);
	}

	void Rack() const
	{
		// The rear wall closes the fourth side. Players can walk inside after the grille rises.
		Box({4985, 1795, 0}, {5010, 2010, 275}, Timber);
		Box({5290, 1795, 0}, {5315, 2010, 275}, Timber);
		Box({4985, 1795, 235}, {5315, 2010, 265}, Timber);
		Box({5020, 1910, 70}, {5280, 1980, 80}, Timber);
		for (double X : {5032., 5268.})
			Box({X - 7, 1920, 0}, {X + 7, 1970, 74}, Iron);
		Light({5150, 1850, 208}, {1, .70f, .37f}, 690, 345);
		// A fallen lintel slopes towards the forge, clear of the standing approach.
		Piece(Cube, {4640, 1695, 345}, {52, 585, 45}, Timber, FRotator(0, 9, -13));
		Box({3860, 1105, 69}, {3940, 1155, 81}, Timber);
		for (double X : {3870., 3930.})
			Box({X - 5, 1110, 0}, {X + 5, 1150, 69}, Iron);
	}

	void Chapel() const
	{
		Box({5400, 1400, -45}, {7000, 2020, 0}, Floor);
		for (int Tread = 0; Tread < 16; ++Tread)
		{
			const double Y = 1375. - 25 * Tread;
			Box({5400, Y, -45}, {7000, Y + 25, (Tread + 1) * 20.}, Floor);
		}
		Box({5400, 695, -510}, {7000, 1000, 320}, Floor);
		Box({5380, 700, -20}, {5400, 1560, 700}, Stone);
		Box({5380, 1920, -20}, {5400, 2030, 700}, Stone);
		Box({5380, 2010, -20}, {7020, 2030, 700}, Stone);
		Box({7000, 700, -20}, {7020, 2030, 700}, Stone);
		Box({5380, 695, 680}, {7020, 2030, 710}, Stone);
		for (double X : {5740., 6730.})
			for (double Y : {920., 1510.})
			{
				const double Z = Y < 1000 ? 320 : 0;
				Piece(Cylinder, {X, Y, (680 + Z) / 2}, {74, 74, 680 - Z}, Stone);
				Piece(Cylinder, {X, Y, Z + 15}, {110, 110, 30}, Floor);
				Piece(Cylinder, {X, Y, Z + 35}, {89, 89, 14}, Stone);
				Piece(Cylinder, {X, Y, 632}, {92, 92, 20}, Bronze);
				Piece(Cylinder, {X, Y, 658}, {124, 124, 38}, Stone);
			}
		// The shallow transverse ribs crown the stairs and stop above the standing eye line.
		for (double X : {5550., 6030., 6520., 6930.})
		{
			FVector Previous(X, 1985, 523);
			for (int Joint = 1; Joint <= 14; ++Joint)
			{
				const double Angle = UE_DOUBLE_PI * Joint / 14;
				const FVector End(X, 1355 + 630 * FMath::Cos(Angle), 523 + 143 * FMath::Sin(Angle));
				const FVector Span = End - Previous;
				Piece(Cube, (Previous + End) / 2, {32, Span.Size() + 3, 24}, Joint == 7 ? Bronze : Floor,
				      FRotationMatrix::MakeFromYX(Span, FVector::ForwardVector).Rotator());
				Previous = End;
			}
		}
		auto* Roots = NewObject<UStaticMeshComponent>(&Room);
		Roots->SetMobility(EComponentMobility::Static);
		Roots->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/ApseRoots.ApseRoots")));
		Roots->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Roots->SetWorldLocation({6960, 980, 320});
		Roots->RegisterComponent();
		// A small offering shelf stands at the foot of the shrine.
		Box({6734, 775, 320}, {6780, 847, 381}, Stone);
		Box({6730, 771, 381}, {6784, 851, 387}, Bronze);
		Light({6662, 813, 459}, {.72f, .86f, .91f}, 650, 280);
		Light({6100, 1570, 285}, {.54f, .69f, .64f}, 3900, 750);
		Light({5550, 1730, 330}, {.39f, .64f, .71f}, 3600, 850);
		Light({6700, 1120, 500}, {.58f, .83f, .54f}, 5600, 970);
		Light({6250, 876, 555}, {1, .78f, .48f}, 2400, 675);
	}

	void Overlook() const
	{
		for (int Tread = 0; Tread < 16; ++Tread)
		{
			const double Y = 100. + 25 * Tread;
			Box({6090, Y, 30}, {6410, Y + 25, 120 + (Tread + 1) * 12.5}, Floor);
		}
		Box({6030, 500, 252}, {6470, 710, 320}, Floor);
		for (double X : {6030., 6440.})
			Box({X, 502, 320}, {X + 30, 695, 415}, Stone);
		Light({6300, 510, 560}, {.54f, .78f, .73f}, 4100, 830);
	}
};
} // namespace

void AVaultGameMode::BuildRoutes()
{
	auto* Room = GetWorld()->SpawnActor<AActor>();
	const FRouteStonework Rooms{*Room, Block, Kit.FindChecked(TEXT("Cylinder")),
	                            Kit.FindChecked(TEXT("Cone"))};
	Rooms.Cistern();
	Rooms.Tollhouse();
	auto* Clerk = GetWorld()->SpawnActor<AVaultSpeaker>(FVector(4210, -1600, 0), FRotator(0, 90, 0));
	Clerk->SetUpMara();
	auto* Hound = GetWorld()->SpawnActor<AVaultHound>(FVector(4055, 0, 43), FRotator(0, 180, 0));
	Hound->Life->RewardSource = TEXT("Cistern.Hound");
	Rooms.Bridge();
	Rooms.Inscription({5500, -254, 190}, {134, 18, 67}, Rooms.Stone, TEXT("ferry stone"),
	                  TEXT("The lintel reads 'Last ferry'. Below it the stone is blank. Every other stone "
	                       "on the Bridge of Names carries a line of names."));
	Rooms.Sign({5500, -250, 224}, TEXT("LAST FERRY"), 13);
	Rooms.Armoury();
	Rooms.Rack();
	auto* Axe = GetWorld()->SpawnActor<AVaultPickup>(FVector(5090, 1940, 82), FRotator::ZeroRotator);
	Axe->Configure({TEXT("Armoury.HandAxe"), TEXT("Axe"), 1});
	auto* Shield = GetWorld()->SpawnActor<AVaultPickup>(FVector(5190, 1940, 82), FRotator::ZeroRotator);
	Shield->Configure({TEXT("Armoury.RoundShield"), TEXT("Shield"), 1});
	auto* Grille = GetWorld()->SpawnActor<AVaultDoor>(FVector(5150, 1800, 0), FRotator::ZeroRotator);
	Grille->Configure(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Armoury/RackGrille.RackGrille")), 242,
	                  TEXT("Bound to the sentinel"));
	auto* Sentinel = GetWorld()->SpawnActor<AVaultSentinel>(FVector(4770, 1620, 96), FRotator(0, 180, 0));
	Sentinel->RackGate = Grille;
	Sentinel->Life->RewardSource = TEXT("Armoury.Sentinel");
	Rooms.Chapel();
	auto* Wisp = GetWorld()->SpawnActor<AVaultWisp>(FVector(6150, 1100, 400), FRotator::ZeroRotator);
	Wisp->Life->RewardSource = TEXT("Chapel.Wisp");
	GetWorld()->SpawnActor<AVaultRootShrine>(FVector(6830, 850, 320), FRotator::ZeroRotator);
	for (int Vial = 0; Vial < 2; ++Vial)
	{
		auto* Pickup =
		    GetWorld()->SpawnActor<AVaultPickup>(FVector(6756, 795 + 35 * Vial, 387), FRotator::ZeroRotator);
		Pickup->Configure({FName(*FString::Printf(TEXT("Chapel.Phial%d"), Vial)), TEXT("RootDraught"), 1});
	}
	Rooms.Overlook();
	Checkpoints = {{{3100, 0, 0}, TEXT("Bell Cistern")}, {{7500, 0, 0}, TEXT("the keeper approach")}};
	auto* Bar = GetWorld()->SpawnActor<AVaultChapelGate>(FVector(6250, 700, 320), FRotator(0, 90, 0));
	Bar->Configure(Kit.FindChecked(TEXT("Gate")), 290);
}

void AVaultGameMode::EnterBridge(FVector Position, const TSet<UClass*>& Introductions)
{
	// At either threshold the crossing comes into view. Fix the party on this first approach.
	if (!bAdventure || HasBridgeEncounter() || Position.X < 5040 || Position.X > 7400 || Position.Y < -315 ||
	    Position.Y > 696 || Position.Z < 0)
		return;
	const bool Sentinel = Introductions.Contains(AVaultSentinel::StaticClass());
	const bool Wisp = Introductions.Contains(AVaultWisp::StaticClass());
	if (Sentinel)
	{
		auto* Guard = GetWorld()->SpawnActor<AVaultSentinel>(FVector(6730, -108, 218), FRotator(0, 180, 0));
		Guard->Life->RewardSource = TEXT("Bridge.Sentinel");
		BridgeEnemies.Add(Guard);
	}
	if (Wisp)
	{
		auto* Calyx = GetWorld()->SpawnActor<AVaultWisp>(FVector(6510, -181, 277), FRotator::ZeroRotator);
		Calyx->Life->RewardSource = TEXT("Bridge.Wisp");
		BridgeEnemies.Add(Calyx);
	}
	// A first-time hound is always alone. A returning hound can join one familiar optional foe.
	if ((!Sentinel && !Wisp) || (Sentinel != Wisp && Introductions.Contains(AVaultHound::StaticClass())))
	{
		auto* Hound = GetWorld()->SpawnActor<AVaultHound>(FVector(6610, -120, 165), FRotator(0, 180, 0));
		Hound->Life->RewardSource = TEXT("Bridge.Hound");
		Hound->Life->RewardXP = 25;
		BridgeEnemies.Add(Hound);
	}
}

void AVaultGameMode::ResetBridge()
{
	for (const auto Enemy : BridgeEnemies)
		if (Enemy.IsValid())
			Enemy->Destroy();
	BridgeEnemies.Reset();
}
