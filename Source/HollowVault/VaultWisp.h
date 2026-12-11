#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultWisp.generated.h"

UCLASS()
class AVaultWisp : public AActor
{
	GENERATED_BODY()
public:
	AVaultWisp();
	void BeginPlay() override;
	void Tick(float Delta) override;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	UPROPERTY()
	TObjectPtr<class USceneComponent> Crown;
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Glow;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Bolt;
	UPROPERTY()
	TObjectPtr<class USoundBase> Chime;
	UPROPERTY()
	TObjectPtr<USoundBase> Rush;
	float Windup = 0, Rest = 0, Flight = 0, Phase = 0;
	FVector Direction = FVector::ForwardVector;
	void Hit(int32 Remaining, int32 Stagger);
	void Restore(int32 Remaining);
	void Fly(float Delta);
};
