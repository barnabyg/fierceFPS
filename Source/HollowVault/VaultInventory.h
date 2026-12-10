#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VaultMenu.h"
#include "VaultInventory.generated.h"

UCLASS()
class UVaultInventory : public UActorComponent, public IVaultMenu
{
	GENERATED_BODY()
public:
	FVaultPage Page() const override;
	void Select(int32 Delta) override
	{
	}
	void Confirm() override
	{
	}
	void Cancel() override;
};
