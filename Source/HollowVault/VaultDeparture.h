#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultDeparture.generated.h"

UCLASS()
class AVaultDeparture : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultDeparture();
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
