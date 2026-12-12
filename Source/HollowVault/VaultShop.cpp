#include "VaultGameMode.h"
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultStonework.h"
#include "Sound/SoundWave.h"

#include "Presentation/Halvar.h"
#include "VaultSpeaker.h"

AVaultHalvar::AVaultHalvar()
{
	Dress(TEXT("Halvar"), VaultPresentation::ForHalvar());
	Conversation.Speaker = TEXT("Halvar");
	Conversation.Lines.Add(
	    TEXT("Greeting"),
	    FVaultLine{TEXT("Welcome to Hollowmere. Put your marks or salvage on the bronze pan. "
	                    "The road leads to the barrow. Runa keeps a fire just inside."),
	               {}});
}

void AVaultGameMode::BuildShop()
{
	const FVector Sill(-2700, -720, 300);
	const FRotator FacingSquare(0, 90, 0);
	auto* Door = GetWorld()->SpawnActor<AVaultDoor>(Sill, FacingSquare);
	Door->ConfigureHinge({LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/CottageLeaf.CottageLeaf")),
	                      {10, 144, 228},
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/CottageSwing.CottageSwing")),
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/CottageLatch.CottageLatch")),
	                      LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/CottageFrame.CottageFrame"))});

	auto* Store = GetWorld()->SpawnActor<AActor>();
	const FVaultStonework Shop{*Store, Block, Kit.FindChecked(TEXT("Cylinder")),
	                           Kit.FindChecked(TEXT("Cone"))};
	auto* Building = NewObject<UStaticMeshComponent>(Store);
	Building->SetMobility(EComponentMobility::Static);
	Building->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/Provisions.Provisions")));
	Building->SetCollisionProfileName(TEXT("BlockAll"));
	Building->SetWorldLocationAndRotation({-2700, -1080, 300}, FacingSquare);
	Building->RegisterComponent();
	Shop.Sign({-2700, -641, 572}, TEXT("PROVISIONS"), 39);
	Shop.Light({-2700, -519, 514}, {1, .62f, .32f}, 7500, 525);
	Shop.Light({-2660, -1204, 505}, {1, .83f, .68f}, 8400, 430);
	Shop.Light({-2880, -1035, 515}, {1, .57f, .3f}, 4800, 620);
	GetWorld()->SpawnActor<AVaultFareCounter>(FVector(-2700, -1240, 394), FRotator::ZeroRotator);
	GetWorld()->SpawnActor<AVaultHalvar>(FVector(-2700, -1340, 334), FacingSquare);
}
