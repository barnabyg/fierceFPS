#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultFareCounter.generated.h"

struct FVaultStockSnapshot
{
	TMap<FName, int32> Quantities = {{TEXT("Potion"), 1}, {TEXT("RootDraught"), 1}, {TEXT("Dagger"), 1}};
	int32 Purchased = 0;
};

UCLASS()
class AVaultFareCounter : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultFareCounter();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;

	const FVaultStockSnapshot& Snapshot() const
	{
		return Stock;
	}
	void Restore(const FVaultStockSnapshot& Saved)
	{
		Stock = Saved;
	}

private:
	enum class EList
	{
		Counter,
		Buy,
		Sell
	};
	EList List = EList::Counter;
	FVaultStockSnapshot Stock;
	TWeakObjectPtr<class UVaultInventory> Customer;
	int32 Selected = 0;
};
