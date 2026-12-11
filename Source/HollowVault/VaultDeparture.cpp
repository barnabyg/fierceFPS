#include "VaultDeparture.h"
#include "VaultBelfry.h"
#include "VaultGameMode.h"
#include "VaultPickup.h"
#include "VaultCharacter.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

AVaultDeparture::AVaultDeparture()
{
	auto* Gate = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OuterGate"));
	SetRootComponent(Gate);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Door(TEXT("/Game/Vault/Gate.Gate"));
	Gate->SetStaticMesh(Door.Object);
	Gate->SetCollisionProfileName(TEXT("BlockAll"));
}
namespace
{
bool CarriesRelic(const APawn* User)
{
	const auto* Pack = User ? User->FindComponentByClass<UVaultInventory>() : nullptr;
	return Pack && Pack->Has(TEXT("Namesake"));
}
} // namespace
FVaultOffer AVaultDeparture::Offer() const
{
	const auto* Player = GetWorld()->GetFirstPlayerController();
	if (Player && CarriesRelic(Player->GetPawn()))
		return {TEXT("Leave the Hollow Vault"), true};
	return {TEXT("Exit    Need the Namesake relic from the shrine"), false};
}

void AVaultDeparture::Use(APawn& User)
{
	if (auto* Hero = Cast<AVaultCharacter>(&User); Hero && CarriesRelic(Hero))
		Hero->OpenMenu(*this);
}

FVaultPage AVaultDeparture::Page() const
{
	FVaultPage Ending;
	Ending.Title = TEXT("Adventure complete");
	Ending.Body = TEXT("You step into the morning with the Namesake relic. For the first time since the "
	                   "vault was sealed, the families in the valley can read the names of their lost.");
	const auto* Player = GetWorld()->GetFirstPlayerController();
	const auto* Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
	if (Hero && Hero->HasDiscovered(VaultBelfry::Rite))
		Ending.Body =
		    TEXT("At the fire, Runa turns the Namesake in her hands. She finds Ivar among the twelve from "
		         "the last ferry, and speaks her brother's name aloud. No fare is missing now.");
	Ending.Kind = EVaultPage::Ending;
	Ending.Help = {{TEXT("Esc"), TEXT("Quit game")}};
	return Ending;
}

void AVaultDeparture::Cancel()
{
	UKismetSystemLibrary::QuitGame(this, GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit,
	                               false);
}

void AVaultGameMode::BuildTreasury(double EntranceX, bool Standalone)
{
	auto* Room = GetWorld()->SpawnActor<AActor>();
	auto Place = [Room, EntranceX](UStaticMesh* Asset, double X, double Y = 0, double Yaw = 0) {
		auto* Mesh = NewObject<UStaticMeshComponent>(Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(Asset);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldLocationAndRotation(FVector(EntranceX + X, Y, 0), FRotator(0, Yaw, 0));
		Mesh->RegisterComponent();
	};
	if (Standalone)
	{
		Place(Kit.FindChecked(TEXT("EndWall")), 0);
		auto* Exposure = GetWorld()->SpawnActor<APostProcessVolume>();
		Exposure->bUnbound = true;
		Exposure->Settings.bOverride_AutoExposureBias = true;
		Exposure->Settings.AutoExposureBias = -1.7f;
		Exposure->Settings.bOverride_MotionBlurAmount = true;
		Exposure->Settings.MotionBlurAmount = 0;
	}
	Place(Kit.FindChecked(TEXT("Bay0")), 0);
	Place(Kit.FindChecked(TEXT("Bay1")), 350);
	Place(Kit.FindChecked(TEXT("Bay0")), 700);
	Place(Kit.FindChecked(TEXT("Rib")), 350);
	Place(Kit.FindChecked(TEXT("Rib")), 700);
	Place(Kit.FindChecked(TEXT("Portal")), 1050);
	GetWorld()->SpawnActor<AVaultDeparture>(FVector(EntranceX + 1050, 0, 0), FRotator::ZeroRotator);

	Place(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/SunSeat.SunSeat")), 875, -148, -62);
	auto* Relic =
	    GetWorld()->SpawnActor<AVaultPickup>(FVector(EntranceX + 875, -148, 106.5), FRotator(0, -62, 0));
	Relic->Configure({TEXT("Treasury.Namesake"), TEXT("Namesake"), 1});
	auto* Standard = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/Standard.Standard"));
	auto Light = [Room, EntranceX](FVector Offset, FLinearColor Colour, float Power, float Radius) {
		auto* Lamp = NewObject<UPointLightComponent>(Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(FVector(EntranceX, 0, 0) + Offset);
		Lamp->SetIntensity(Power);
		Lamp->SetAttenuationRadius(Radius);
		Lamp->SetLightColor(Colour);
		Lamp->RegisterComponent();
	};
	for (double Side : {-1., 1.})
	{
		Light({550, Side * 480, 296}, {.23f, .47f, .74f}, 1250, 630);
		for (double X : {310., 650.})
		{
			Place(Standard, X, Side * 253, Side * 13);
			Light({X - 62, Side * 202, 203}, {1, .39f, .12f}, 740, 360);
		}
	}
	Light({265, 35, 405}, {.31f, .48f, 1}, 4100, 980);
	Light({825, 90, 420}, {.32f, .55f, 1}, 4500, 970);
	Light({875, -62, 235}, {1, .49f, .16f}, 1100, 375);
	Light({927, 23, 202}, {1, .69f, .34f}, 280, 300);
}
