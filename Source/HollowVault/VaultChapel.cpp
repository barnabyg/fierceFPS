#include "VaultChapel.h"
#include "VaultCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const FName ShrineAward(TEXT("Chapel.Shrine"));
}
AVaultRootShrine::AVaultRootShrine()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Base")));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Stone(
	    TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Slate(
	    TEXT("/Game/Vault/M_Granite.M_Granite"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Rim(TEXT("/Game/Vault/M_Bronze.M_Bronze"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ivory(TEXT("/Game/Puzzle/M_Ivory.M_Ivory"));
	auto Carve = [this](const TCHAR* Name, FVector Centre, FVector Size, FRotator Tilt,
	                    UMaterialInterface* Surface) {
		auto* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Part->SetupAttachment(RootComponent);
		Part->SetStaticMesh(Stone.Object);
		Part->SetMaterial(0, Surface);
		Part->SetRelativeTransform(FTransform(Tilt, Centre, Size / 100));
		Part->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	};
	Carve(TEXT("Foot"), {0, 0, 14}, {116, 116, 28}, FRotator::ZeroRotator, Slate.Object);
	Carve(TEXT("Stem"), {0, 0, 65}, {78, 78, 80}, FRotator::ZeroRotator, Slate.Object);
	Carve(TEXT("Chalice"), {0, 0, 112}, {110, 110, 19}, FRotator::ZeroRotator, Rim.Object);
	Carve(TEXT("Halo"), {0, 0, 160}, {94, 94, 16}, {90, 0, 0}, Rim.Object);
	Carve(TEXT("Tablet"), {-9, 0, 160}, {80, 80, 12}, {90, 0, 0}, Slate.Object);
	for (int I = -1; I <= 1; ++I)
		Carve(*FString::Printf(TEXT("Graft%d"), I + 1), {-18, I * 11., 165}, {4, 4, 38}, {0, 0, I * 32.},
		      Ivory.Object);
}
FVaultOffer AVaultRootShrine::Offer() const
{
	const auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	return Hero && Hero->Experience().Awards.Contains(ShrineAward)
	           ? FVaultOffer{TEXT("Root shrine remembered"), false}
	           : FVaultOffer{TEXT("Discover the root shrine"), true};
}
void AVaultRootShrine::Use(APawn& User)
{
	if (auto* Hero = Cast<AVaultCharacter>(&User))
		Hero->AwardExperience(ShrineAward, 25);
}
