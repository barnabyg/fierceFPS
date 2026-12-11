#pragma once
#include "VaultInscription.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"

// All positions and dimensions are in world centimetres.
struct FVaultStonework
{
	AActor& Room;
	UStaticMesh* Cube;
	UStaticMesh* Cylinder;
	UStaticMesh* Cone;
	UMaterialInterface* Stone = Finish(TEXT("Ashlar"));
	UMaterialInterface* Floor = Finish(TEXT("Flagstone"));
	UMaterialInterface* Bronze = Finish(TEXT("Bronze"));
	UMaterialInterface* Timber = Finish(TEXT("Oak"));
	UMaterialInterface* Iron = Finish(TEXT("Iron"));

	static UMaterialInterface* Finish(const TCHAR* Name)
	{
		return LoadObject<UMaterialInterface>(nullptr,
		                                      *FString::Printf(TEXT("/Game/Vault/M_%s.M_%s"), Name, Name));
	}

	UStaticMeshComponent* Piece(UStaticMesh* Shape, FVector Centre, FVector Size,
	                            UMaterialInterface* Material, FRotator Rotation = FRotator::ZeroRotator) const
	{
		auto* Mesh = NewObject<UStaticMeshComponent>(&Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(Shape);
		Mesh->SetMaterial(0, Material);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldTransform(FTransform(Rotation, Centre, Size / 100.));
		Mesh->RegisterComponent();
		return Mesh;
	}
	void Box(FVector Min, FVector Max, UMaterialInterface* Material) const
	{
		Piece(Cube, (Min + Max) / 2, Max - Min, Material);
	}
	void Light(FVector Position, FLinearColor Tint, float Power, float Radius) const
	{
		auto* Lamp = NewObject<UPointLightComponent>(&Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(Position);
		Lamp->SetIntensity(Power);
		Lamp->SetLightColor(Tint);
		Lamp->SetAttenuationRadius(Radius);
		Lamp->RegisterComponent();
	}

	void Sign(FVector Position, const TCHAR* Name, float LetterHeight, double Yaw = 90.) const
	{
		auto* Letters = NewObject<UTextRenderComponent>(&Room);
		Letters->SetMobility(EComponentMobility::Static);
		Letters->SetWorldLocationAndRotation(Position, FRotator(0, Yaw, 0));
		Letters->SetHorizontalAlignment(EHTA_Center);
		Letters->SetWorldSize(LetterHeight);
		Letters->SetTextRenderColor(FColor(240, 212, 157));
		Letters->SetText(FText::FromString(Name));
		Letters->RegisterComponent();
	}
	void Inscription(FVector Position, FVector Size, UMaterialInterface* Finish, const TCHAR* Title,
	                 const TCHAR* Words, FName OnRead = NAME_None) const
	{
		auto* Plaque = Room.GetWorld()->SpawnActor<AVaultInscription>(Position, FRotator::ZeroRotator);
		Plaque->Carve(Title, Words, Size, Finish, OnRead);
	}
};
