#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultDoor.h"
#include "VaultMenu.h"
#include "VaultDeparture.generated.h"

UCLASS()
class AVaultWell : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultWell();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override
	{
	}
	void Confirm() override
	{
	}
	void Cancel() override;
};

UCLASS()
class AVaultHomeGate : public AVaultDoor
{
	GENERATED_BODY()
public:
	AVaultHomeGate();
	FVaultOffer Offer() const override;
	void NotifyActorBeginOverlap(AActor* Other) override;
};
