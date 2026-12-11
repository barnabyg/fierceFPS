#include "VaultInscription.h"
#include "VaultCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AVaultInscription::AVaultInscription()
{
	auto* Plaque = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plaque"));
	SetRootComponent(Plaque);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	Plaque->SetStaticMesh(Cube.Object);
	Plaque->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultInscription::Carve(FString Name, FString Words, FVector Size, UMaterialInterface* Material,
                              FName OnRead)
{
	Discovery = OnRead;
	Title = MoveTemp(Name);
	Inscription = MoveTemp(Words);
	SetActorScale3D(Size / 100.);
	CastChecked<UStaticMeshComponent>(GetRootComponent())->SetMaterial(0, Material);
}
FVaultOffer AVaultInscription::Offer() const
{
	return {TEXT("Read ") + Title, true};
}
void AVaultInscription::Use(APawn& User)
{
	if (auto* Hero = Cast<AVaultCharacter>(&User); Hero && Hero->OpenMenu(*this))
	{
		Reader = Hero;
		Hero->Discover(Discovery);
	}
}
FVaultPage AVaultInscription::Page() const
{
	FVaultPage Page;
	Page.Kind = EVaultPage::Reading;
	Page.Title = Title;
	Page.Body = Inscription;
	Page.Help = {{TEXT("E / Esc"), TEXT("Close")}};
	return Page;
}
void AVaultInscription::Cancel()
{
	if (Reader.IsValid())
		Reader->CloseMenu();
	Reader.Reset();
}
