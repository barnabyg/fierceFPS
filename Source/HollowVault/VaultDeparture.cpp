#include "VaultDeparture.h"
#include "VaultBelfry.h"
#include "VaultGameMode.h"
#include "VaultPickup.h"
#include "VaultCharacter.h"
#include "Sound/SoundWave.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

AVaultHomeGate::AVaultHomeGate()
{
	// Past the full swing of both leaves. The player can still turn back in the doorway.
	auto* Passage = CreateDefaultSubobject<UBoxComponent>(TEXT("Passage"));
	Passage->SetupAttachment(GetRootComponent());
	Passage->SetRelativeLocation({180, 0, 160});
	Passage->InitBoxExtent({20, 160, 165});
	Passage->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Passage->SetCollisionResponseToAllChannels(ECR_Ignore);
	Passage->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}
namespace
{
bool CarriesRelic(const APawn* User)
{
	const auto* Pack = User ? User->FindComponentByClass<UVaultInventory>() : nullptr;
	return Pack && Pack->Has(TEXT("Namesake"));
}
} // namespace
AVaultWell::AVaultWell()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Game/Village/Well.Well"));
	auto* Well = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Well"));
	SetRootComponent(Well);
	Well->SetStaticMesh(Mesh.Object);
	Well->SetCollisionProfileName(TEXT("BlockAll"));
}

FVaultOffer AVaultWell::Offer() const
{
	const auto* Player = GetWorld()->GetFirstPlayerController();
	if (Player && CarriesRelic(Player->GetPawn()))
		return {TEXT("Return the Namesake"), true};
	return {TEXT("Bring the Namesake"), false};
}

FVaultOffer AVaultHomeGate::Offer() const
{
	const auto* Player = GetWorld()->GetFirstPlayerController();
	if (!Player || !CarriesRelic(Player->GetPawn()))
		return {TEXT("Need the Namesake relic from the shrine"), false};
	FVaultOffer Action = AVaultDoor::Offer();
	if (Action.bAvailable && Snapshot().Progress == 0)
		Action.Label = TEXT("Open gate to Hollowmere");
	return Action;
}

void AVaultHomeGate::NotifyActorBeginOverlap(AActor* Other)
{
	Super::NotifyActorBeginOverlap(Other);
	auto* Hero = Cast<AVaultCharacter>(Other);
	if (!Hero || !CarriesRelic(Hero) || Hero->GetActorLocation().X <= GetActorLocation().X)
		return;
	// The passage comes out on the road facing the square. Keep the live adventure and checkpoint.
	const FRotator Home(0, 180, 0);
	Hero->GetCharacterMovement()->StopMovementImmediately();
	Hero->SetActorLocationAndRotation({-1570, 0, 400}, Home, false, nullptr, ETeleportType::TeleportPhysics);
	Hero->GetController()->SetControlRotation(Home);
}

void AVaultWell::Use(APawn& User)
{
	if (auto* Hero = Cast<AVaultCharacter>(&User); Hero && CarriesRelic(Hero))
		Hero->OpenMenu(*this);
}

FVaultPage AVaultWell::Page() const
{
	FVaultPage Ending;
	Ending.Title = TEXT("Adventure complete");
	Ending.Body = TEXT("You set the Namesake on the rim of Hollowmere's well. For the first time since the "
	                   "vault was sealed, the families in the valley can read the names of their lost.");
	const auto* Player = GetWorld()->GetFirstPlayerController();
	const auto* Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
	if (Hero && Hero->HasDiscovered(VaultBelfry::Rite))
		Ending.Body = TEXT("Beside the well in Hollowmere, Runa turns the Namesake in her hands. She finds "
		                   "Ivar among the twelve from the last ferry, and speaks her brother's name aloud. "
		                   "No fare is missing now.");
	Ending.Kind = EVaultPage::Ending;
	Ending.Help = {{TEXT("Esc"), TEXT("Quit game")}};
	return Ending;
}

void AVaultWell::Cancel()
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
		BuildHollowmere();
		Place(Kit.FindChecked(TEXT("EndWall")), -150 - EntranceX);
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
	Place(Kit.FindChecked(TEXT("Bay0")), 1050);
	Place(Kit.FindChecked(TEXT("Bay1")), 1400);
	Place(Kit.FindChecked(TEXT("EndWall")), 1750);
	auto* Gate =
	    GetWorld()->SpawnActor<AVaultHomeGate>(FVector(EntranceX + 1050, 0, 0), FRotator::ZeroRotator);
	Gate->ConfigureHinge({LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/SunLeft.SunLeft")),
	                      {26, 110, 276},
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/SunSwing.SunSwing")),
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/SunLatch.SunLatch")),
	                      LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/SunFrame.SunFrame")),
	                      LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/SunRight.SunRight"))});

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
	Light({927, 23, 202}, {1, .69f, .34f}, 360, 300);
	Light({1380, -82, 302}, {.69f, .85f, 1}, 6800, 435);
	Light({1550, 0, 416}, {1, .83f, .51f}, 42000, 360);
}
