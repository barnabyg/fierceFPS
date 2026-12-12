#include "VaultGameMode.h"
#include "VaultStonework.h"
#include "VaultVillageArt.h"

namespace
{
struct FHollowmere : FVaultStonework
{
	void Square() const
	{
		const FVector Fire(-2300, -280, 300);
		Piece(Cylinder, Fire + FVector(0, 0, 16), {100, 100, 34}, Iron)->SetVisibility(false);
		auto* HearthMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Hearth.Hearth"));
		auto* Ring = NewObject<UStaticMeshComponent>(&Room);
		Ring->SetStaticMesh(HearthMesh);
		Ring->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Ring->SetWorldLocation(Fire);
		Ring->RegisterComponent();
		auto* Billet = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Billet.Billet"));
		for (int I = 0; I < 7; ++I)
		{
			auto* Log = NewObject<UStaticMeshComponent>(&Room);
			Log->SetStaticMesh(Billet);
			Log->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Log->SetWorldLocationAndRotation(Fire + FVector(0, 0, 14 + I * 2.), FRotator(84, I * 69., 0));
			Log->RegisterComponent();
		}
		auto* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
		auto* Flame = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Camp/M_Flame.M_Flame"));
		for (double Yaw : {0., 90.})
		{
			auto* Sheet = Piece(Plane, Fire + FVector(0, 0, 57), {96, 118, 100}, Flame, {0, Yaw, 90});
			Sheet->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Sheet->SetCastShadow(false);
		}
		Light(Fire + FVector(0, 0, 90), {1, .35f, .08f}, 4200, 820);
	}
};
} // namespace

void AVaultGameMode::BuildHollowmere()
{
	auto* Village = GetWorld()->SpawnActor<AActor>();
	const FHollowmere Town{
	    {*Village, Block, Kit.FindChecked(TEXT("Cylinder")), Kit.FindChecked(TEXT("Cone"))}};
	Town.Square();
	DressHollowmere(Town);
	BuildShop();
	auto* Arch = NewObject<UStaticMeshComponent>(Village);
	Arch->SetStaticMesh(Kit.FindChecked(TEXT("Portal")));
	Arch->SetCollisionProfileName(TEXT("BlockAll"));
	Arch->SetWorldLocation({-1200, 0, 300});
	Arch->RegisterComponent();
}
