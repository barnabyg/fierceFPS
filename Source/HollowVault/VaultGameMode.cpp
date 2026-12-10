#include "VaultGameMode.h"
#include "VaultCharacter.h"
#include "VaultHUD.h"
#include "VaultDoor.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "UObject/ConstructorHelpers.h"

AVaultGameMode::AVaultGameMode()
{
	HUDClass = AVaultHUD::StaticClass();
	DefaultPawnClass = AVaultCharacter::StaticClass();
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	Block = Cube.Object;
}

void AVaultGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	if (FParse::Param(FCommandLine::Get(), TEXT("InteractionRoom")))
		BuildInteractionRoom();
	else
		BuildTraversalRoom();
	Start = GetWorld()->SpawnActor<APlayerStart>(FVector(0, 0, 100), FRotator::ZeroRotator);
}

AActor* AVaultGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	return Start;
}

void AVaultGameMode::BuildTraversalRoom()
{
	AActor* Room = GetWorld()->SpawnActor<AActor>();
	auto Box = [this, Room](FVector Centre, FVector Size) {
		auto* Mesh = NewObject<UStaticMeshComponent>(Room);
		Mesh->SetStaticMesh(Block);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldLocation(Centre);
		Mesh->SetWorldScale3D(Size / 100.);
		Mesh->SetVisibility(true);
		Mesh->RegisterComponent();
	};
	Box({300, 0, -10}, {1600, 1000, 20});
	Box({300, 0, 410}, {1600, 1000, 20});
	for (int Side : {-1, 1})
	{
		Box({300, Side * 510., 200}, {1600, 20, 400});
		Box({300 + Side * 810., 0, 200}, {20, 1000, 400});
	}
	// A 120 cm passage over the centre line, with an open landing beyond.
	Box({500, 0, 180}, {300, 360, 120});
	for (int Side : {-1, 1})
		Box({500, Side * 170., 60}, {300, 20, 120});
	for (int Step = 1; Step <= 5; ++Step)
	{
		Box({100. + Step * 75., -335, Step * 10.}, {75, 220, Step * 20.});
		if (Step < 5)
			Box({850. - Step * 75., -335, Step * 10.}, {75, 220, Step * 20.});
	}

	auto Light = [Room](FVector Position, FLinearColor Colour) {
		auto* Lamp = NewObject<UPointLightComponent>(Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(Position);
		Lamp->SetIntensity(4500);
		Lamp->SetAttenuationRadius(1100);
		Lamp->SetLightColor(Colour);
		Lamp->RegisterComponent();
	};
	Light({50, -160, 320}, {1, .67f, .38f});
	Light({840, 120, 300}, {.4f, .65f, 1});
}
void AVaultGameMode::BuildInteractionRoom()
{
	auto* World = GetWorld();
	auto* Room = World->SpawnActor<AActor>();
	auto Box = [this, Room](FVector Centre, FVector Size) {
		auto* Mesh = NewObject<UStaticMeshComponent>(Room);
		Mesh->SetStaticMesh(Block);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldLocation(Centre);
		Mesh->SetWorldScale3D(Size / 100.);
		Mesh->RegisterComponent();
	};
	Box({250, 0, -10}, {900, 400, 20});
	Box({250, 0, 310}, {900, 400, 20});
	for (int Side : {-1, 1})
	{
		Box({250, Side * 210., 150}, {900, 20, 300});
		Box({250 + Side * 460., 0, 150}, {20, 400, 300});
	}
	for (double X : {300., 430.})
	{
		for (int Side : {-1, 1})
			Box({X, Side * 145., 120}, {28, 110, 240});
		Box({X, 0, 270}, {28, 400, 60});
		auto* Door = World->SpawnActor<AVaultDoor>(FVector(X, 0, 120), FRotator::ZeroRotator);
		Door->SetActorScale3D({.16, 1.8, 2.4});
		if (X == 430.)
		{
			Door->Configure(Block, 240, TEXT("Locked - use the wall switch"));
			auto* Switch = World->SpawnActor<AVaultSwitch>(FVector(375, 184, 150), FRotator::ZeroRotator);
			Switch->SetActorScale3D({.65, .32, .56});
			Switch->Configure(Block, Door);
		}
		else
			Door->Configure(Block, 240);
	}
	// A partial screen masks the left edge of the first door.
	Box({230, -85, 120}, {14, 110, 240});
	for (double X : {120., 365., 560.})
	{
		auto* Lamp = NewObject<UPointLightComponent>(Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation({X, 40, 245});
		Lamp->SetIntensity(1700);
		Lamp->SetAttenuationRadius(550);
		Lamp->SetLightColor(X < 300 ? FLinearColor(1, .64f, .35f) : FLinearColor(.48f, .73f, 1));
		Lamp->RegisterComponent();
	}
}
