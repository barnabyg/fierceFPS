#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultInventory.h"
#include "VaultPickup.generated.h"

UCLASS()
class AVaultPickup : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultPickup();
	void Configure(const FVaultStack& Stack);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	void SetTaken(bool Taken);

private:
	UPROPERTY()
	TObjectPtr<class UBoxComponent> Target;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Model;
	FVaultStack Contents;
};
