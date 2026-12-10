#include "VaultGameMode.h"
#include "VaultCharacter.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "UObject/ConstructorHelpers.h"

AVaultGameMode::AVaultGameMode()
{
	DefaultPawnClass = AVaultCharacter::StaticClass();
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	Block = Cube.Object;
}

void AVaultGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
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
