#include "VaultRegistryLift.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AVaultRegistryLift::AVaultRegistryLift()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Carriage")));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Oak(TEXT("/Game/Vault/M_Oak.M_Oak"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Iron(TEXT("/Game/Vault/M_Iron.M_Iron"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Brass(TEXT("/Game/Vault/M_Bronze.M_Bronze"));
	auto Part = [this](const TCHAR* Name, FVector Position, FVector Size, UMaterialInterface* Finish) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(RootComponent);
		Mesh->SetStaticMesh(Cube.Object);
		Mesh->SetMaterial(0, Finish);
		Mesh->SetRelativeLocation(Position);
		Mesh->SetRelativeScale3D(Size / 100.);
		Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
		return Mesh;
	};
	Deck = Part(TEXT("Lift deck"), {0, 0, -10}, {240, 250, 20}, Oak.Object);
	Part(TEXT("Brake stand"), {-65, 91, 54}, {16, 16, 108}, Iron.Object);
	Part(TEXT("Brake grip"), {-65, 80, 106}, {38, 30, 10}, Brass.Object);
	Weight = Part(TEXT("Counterweight"), {-98, 107, -80}, {23, 21, 58}, Iron.Object);
	Chain = Part(TEXT("Weight chain"), {-98, 107, 145}, {4, 4, 392}, Brass.Object);
}
float AVaultRegistryLift::Destination() const
{
	return State.bDescending ? 8.f : 360.f;
}
void AVaultRegistryLift::PositionCage()
{
	FVector Position = GetActorLocation();
	Position.Z = State.Height;
	SetActorLocation(Position);
	const float WeightZ = 640 - State.Height;
	Weight->SetRelativeLocation({-98, 107, WeightZ - State.Height});
	const float Length = 700 - WeightZ - 29;
	Chain->SetRelativeLocation({-98, 107, 700 - Length / 2 - State.Height});
	Chain->SetRelativeScale3D({.04, .04, Length / 100});
}
void AVaultRegistryLift::Restore(const FVaultLiftState& Saved)
{
	State = Saved;
	PositionCage();
	SetActorTickEnabled(State.Height != Destination());
}
bool AVaultRegistryLift::IsAboard(const APawn* User) const
{
	return User && User->GetMovementBaseObject() == Deck;
}
FVaultOffer AVaultRegistryLift::Offer() const
{
	if (State.Height != Destination())
		return {TEXT("Counterweight in motion"), false};
	const auto* Controller = GetWorld()->GetFirstPlayerController();
	if (!IsAboard(Controller ? Controller->GetPawn() : nullptr))
		return {TEXT("Board the lift to work the brake"), false};
	if (!State.bReleased)
		return {TEXT("Release counterweight"), true};
	return {State.bDescending ? TEXT("Raise lift") : TEXT("Lower lift"), true};
}
void AVaultRegistryLift::Use(APawn& User)
{
	if (State.Height != Destination() || !IsAboard(&User))
		return;
	State.bReleased = true;
	State.bDescending = !State.bDescending;
	SetActorTickEnabled(true);
}
void AVaultRegistryLift::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	State.Height = FMath::FInterpConstantTo(State.Height, Destination(), DeltaSeconds, 130.f);
	PositionCage();
	if (State.Height == Destination())
		SetActorTickEnabled(false);
}
