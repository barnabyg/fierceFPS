#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultStonework.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWave.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

namespace
{
FVaultOffer GateOffer(const AVaultCharacter& Hero)
{
	const bool Roll = Hero.FindComponentByClass<UVaultInventory>()->Has(TEXT("PassengerRoll"));
	const bool Lesson = Hero.HasDiscovered(TEXT("Edda.Rite"));
	if (!Roll && !Lesson)
		return {TEXT("Bring the ferry roll and learn Edda's burial rite"), false};
	if (!Roll)
		return {TEXT("Find the passenger roll in the Ferry Grave"), false};
	if (!Lesson)
		return {TEXT("Learn the burial rite from Edda in the Counterweight Shaft"), false};
	return {TEXT("Enter the Mourning Belfry"), true};
}
} // namespace
bool VaultBelfry::HasBothLeads(const AVaultCharacter& Hero)
{
	return GateOffer(Hero).bAvailable;
}
FVaultOffer AVaultBelfryDoor::Offer() const
{
	if (!AVaultDoor::Offer().bAvailable)
		return {};
	const auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	return Hero ? GateOffer(*Hero) : FVaultOffer{};
}

void VaultBelfry::Build(const FVaultStonework& Room)
{
	auto* Gate =
	    Room.Room.GetWorld()->SpawnActor<AVaultBelfryDoor>(FVector(4510, -1750, 130), FRotator::ZeroRotator);
	Gate->Configure(Room.Cube, 275);
	Gate->SetActorScale3D({.20, 2.60, 2.60});
	CastChecked<UStaticMeshComponent>(Gate->GetRootComponent())->SetMaterial(0, Room.Timber);

	Room.Sign({4497, -1750, 306}, TEXT("MOURNING BELFRY"), 20, 180);
	// A low vestibule opens onto the bell floor. Two pairs of piers support the yoke above the aisle.
	Room.Box({4500, -1880, -35}, {4700, -1620, 0}, Room.Floor);
	Room.Box({4520, -1900, -35}, {4700, -1880, 355}, Room.Stone);
	Room.Box({4520, -1620, -35}, {4700, -1600, 355}, Room.Stone);
	Room.Box({4520, -1900, 355}, {4700, -1600, 375}, Room.Timber);
	Room.Box({4700, -2290, -35}, {6250, -990, 0}, Room.Floor);
	Room.Box({4680, -2290, -35}, {4700, -1880, 550}, Room.Stone);
	Room.Box({4680, -1620, -35}, {4700, -990, 550}, Room.Stone);
	Room.Box({4680, -1880, 355}, {4700, -1620, 550}, Room.Stone);
	Room.Box({4700, -2310, -35}, {6270, -2290, 550}, Room.Stone);
	Room.Box({6250, -2290, -35}, {6270, -990, 550}, Room.Stone);
	Room.Box({4680, -990, -35}, {5010, -970, 550}, Room.Stone);
	Room.Box({5190, -990, -35}, {6270, -970, 550}, Room.Stone);
	Room.Box({5010, -990, 310}, {5190, -970, 550}, Room.Stone);
	Room.Box({4680, -2310, 550}, {6270, -970, 575}, Room.Timber);
	for (double X : {5100., 5550.})
		for (double Y : {-1940., -1480.})
		{
			Room.Box({X - 54, Y - 54, 0}, {X + 54, Y + 54, 42}, Room.Floor);
			Room.Box({X - 47, Y - 47, 42}, {X + 47, Y + 47, 550}, Room.Stone);
		}
	Room.Light({4760, -1750, 260}, {.88f, .65f, .40f}, 3600, 740);
	Room.Light({5370, -1660, 380}, {.51f, .69f, .81f}, 6200, 1110);
	Room.Light({6060, -1820, 305}, {1, .68f, .36f}, 4100, 755);
	Room.Sign({5100, -992, 350}, TEXT("BRIDGE OF NAMES"), 16, -90);
	// Pass beneath the carved tablets on the bridge wall, then climb to the parapet gap.
	for (int Tread = 0; Tread < 5; ++Tread)
	{
		const double Y = -990. + 34. * Tread;
		Room.Box({5010, Y, -145}, {5190, Y + 34, -18. * (Tread + 1)}, Room.Floor);
	}
	Room.Box({5010, -820, -145}, {5190, -582, -90}, Room.Floor);
	for (int Tread = 0; Tread < 6; ++Tread)
	{
		const double Y = -582. + 27. * Tread;
		Room.Box({5010, Y, -145}, {5190, Y + 27, -90. + 25. * (Tread + 1)}, Room.Floor);
	}
	Room.Box({5010, -420, -145}, {5190, -294, 60}, Room.Floor);
	for (double X : {4990., 5190.})
	{
		Room.Box({X, -990, -60}, {X + 20, -660, 310}, Room.Stone);
		Room.Box({X, -630, -60}, {X + 16, -306, 129}, Room.Stone);
	}
	Room.Box({4990, -990, 310}, {5210, -660, 330}, Room.Timber);
	Room.Light({5100, -790, 237}, {.81f, .82f, .66f}, 1900, 480);
	auto* Bell = Room.Room.GetWorld()->SpawnActor<AVaultMourningBell>(FVector(6070, -1750, 145),
	                                                                  FRotator::ZeroRotator);
	Bell->Build(Room);
}

AVaultMourningBell::AVaultMourningBell()
{
	auto* Handle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Bell pull"));
	SetRootComponent(Handle);
	Voice = CreateDefaultSubobject<UAudioComponent>(TEXT("Burial bell voice"));
	Voice->SetupAttachment(Handle);
	Voice->bAutoActivate = false;
	Handle->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultMourningBell::Build(const FVaultStonework& Room)
{
	auto* Handle = CastChecked<UStaticMeshComponent>(GetRootComponent());
	Handle->SetStaticMesh(Room.Cylinder);
	Handle->SetMaterial(0, Room.Bronze);
	Handle->SetWorldScale3D({.30, .30, .65});
	Room.Box({5970, -1840, 458}, {6160, -1660, 490}, Room.Timber);
	Bell = Room.Piece(Room.Cone, {6070, -1750, 375}, {148, 148, 177}, Room.Bronze);
	Bell->SetMobility(EComponentMobility::Movable);
	Room.Piece(Room.Cylinder, {6070, -1750, 230}, {5, 5, 124}, Room.Timber);

	Rope = GetWorld()->SpawnActor<AVaultTollRope>(FVector(4410, -1550, 138), FRotator::ZeroRotator);
	Rope->Build(Room);
	Stair = GetWorld()->SpawnActor<AVaultDoor>(FVector(5100, -980, 140), FRotator::ZeroRotator);
	Stair->Configure(Room.Cube, 295, TEXT("The bridge stair opens when the last crossing is tolled"));
	Stair->SetActorScale3D({1.80, .20, 2.80});
	CastChecked<UStaticMeshComponent>(Stair->GetRootComponent())->SetMaterial(0, Room.Iron);
	Stone = GetWorld()->SpawnActor<AVaultInscription>(FVector(5500, -254, 190), FRotator::ZeroRotator);
	Stone->Carve(TEXT("ferry stone"), {}, {134, 18, 67}, Room.Stone);
	auto* Names = NewObject<UTextRenderComponent>(&Room.Room);
	Names->SetWorldLocationAndRotation({5500, -244, 198}, FRotator(0, 90, 0));
	Names->SetWorldSize(5.5f);
	Names->SetHorizontalAlignment(EHTA_Center);
	Names->SetTextRenderColor(FColor(240, 212, 157));
	Names->SetText(
	    FText::FromString(TEXT("Signe  Bera  Njal  Una  Falk  Liv\nKetil  Orri  Asta  Bo  Ylva  Ivar")));
	Names->RegisterComponent();
	Letters = Names;
	Voice->SetSound(LoadObject<USoundWave>(nullptr, TEXT("/Game/Supplies/Chime.Chime")));
	Voice->SetPitchMultiplier(.56f);
	Restore(false);
}

void AVaultMourningBell::Restore(bool bRestored)
{
	GetWorldTimerManager().ClearTimer(Peal);
	Voice->Stop();
	Strokes = 0;
	Bell->SetWorldRotation(FRotator(bRestored ? -12. : 0., 0, 0));
	Rope->Restore(bRestored);
	Stair->SetActorHiddenInGame(bRestored);
	Stair->SetActorEnableCollision(!bRestored);
	Stone->SetWords(bRestored ? TEXT("Last ferry. Signe, Bera, Njal, Una, Falk, Liv, Ketil, Orri, Asta, Bo, "
	                                 "Ylva, Ivar. All twelve are named.")
	                          : TEXT("The lintel reads 'Last ferry'. Below it the stone is blank. Every "
	                                 "other stone on the Bridge of Names carries a line of names."));
	Letters->SetVisibility(bRestored);
}
FVaultOffer AVaultMourningBell::Offer() const
{
	const auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Hero)
		return {};
	if (Hero->HasDiscovered(VaultBelfry::Rite))
		return {TEXT("The last crossing has been tolled"), false};
	return VaultBelfry::HasBothLeads(*Hero)
	           ? FVaultOffer{TEXT("Read the roll and toll the burial bell"), true}
	           : GateOffer(*Hero);
}
void AVaultMourningBell::Use(APawn& User)
{
	auto* Hero = Cast<AVaultCharacter>(&User);
	if (!Hero || !Offer().bAvailable)
		return;
	Hero->Discover(VaultBelfry::Rite);
	Restore(true);
	// Twelve strokes for the roll, one for the crossing, as Edda taught.
	Strokes = 13;
	Toll();
	GetWorldTimerManager().SetTimer(Peal, this, &AVaultMourningBell::Toll, .9f, true);
}
void AVaultMourningBell::Toll()
{
	Voice->Play();
	Bell->SetWorldRotation(FRotator(Strokes % 2 ? -12. : 12., 0, 0));
	if (--Strokes == 0)
		GetWorldTimerManager().ClearTimer(Peal);
}

AVaultTollRope::AVaultTollRope()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Fare counter rope")));
	Knot = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Rope knot"));
	Knot->SetupAttachment(RootComponent);
	Knot->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultTollRope::Build(const FVaultStonework& Room)
{
	Room.Piece(Room.Cylinder, {4410, -1550, 285}, {5, 5, 250}, Room.Timber);
	Knot->SetStaticMesh(Room.Cylinder);
	Knot->SetMaterial(0, Room.Timber);
	Knot->SetWorldScale3D({.11, .11, .49});
	Restore(false);
}
void AVaultTollRope::Restore(bool bRestored)
{
	bTaut = bRestored;
	Knot->SetRelativeLocationAndRotation(bTaut ? FVector(0, 0, 0) : FVector(-10, 0, 0),
	                                     FRotator(bTaut ? 0 : 27., 0, 0));
}
FVaultOffer AVaultTollRope::Offer() const
{
	return bTaut ? FVaultOffer{TEXT("Sound the restored bell rope"), true}
	             : FVaultOffer{TEXT("The bell rope hangs slack"), false};
}
void AVaultTollRope::Use(APawn& User)
{
	if (bTaut)
	{
		auto* Sound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Supplies/Chime.Chime"));
		UGameplayStatics::PlaySoundAtLocation(this, Sound, GetActorLocation(), .75f, .56f);
	}
}
