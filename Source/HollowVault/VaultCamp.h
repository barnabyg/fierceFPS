#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultCamp.generated.h"

class UPointLightComponent;
class UInstancedStaticMeshComponent;
class USoundWave;

UCLASS()
class AVaultCamp final : public AActor
{
	GENERATED_BODY()
public:
	AVaultCamp();
	void BeginPlay() override;
	void Tick(float DeltaSeconds) override;

private:
	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Meshes;
	UPROPERTY()
	TMap<FName, TObjectPtr<UMaterialInterface>> Finishes;
	UPROPERTY()
	TMap<FName, TObjectPtr<USoundWave>> Sounds;
	UPROPERTY()
	TObjectPtr<UPointLightComponent> Fire;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Flames;
	UPROPERTY()
	TObjectPtr<UInstancedStaticMeshComponent> Sparks;
	UPROPERTY()
	TObjectPtr<UInstancedStaticMeshComponent> Dust;
	FVector Previous = FVector::ZeroVector;
	float StepProgress = .5f;
	int Foot = 0;
	int LastTake[2] = {-1, -1};
	void Footfalls();
	void Ambience(FName Name, FVector Position, float Radius, float Falloff, float Volume);
};
