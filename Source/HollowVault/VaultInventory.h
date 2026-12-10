#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VaultMenu.h"
#include "VaultInventory.generated.h"

USTRUCT()
struct FVaultItem
{
	GENERATED_BODY()
	UPROPERTY()
	FName Id;
	UPROPERTY()
	FString Label;
	UPROPERTY()
	FString Description;
	UPROPERTY()
	FString Mesh;
	UPROPERTY()
	TArray<FString> Pages;
	UPROPERTY()
	int32 Healing = 0;
};

USTRUCT()
struct FVaultStack
{
	GENERATED_BODY()
	UPROPERTY()
	FName Instance;
	UPROPERTY()
	FName Item;
	UPROPERTY()
	int32 Quantity = 1;
};

UCLASS(Config = Game)
class UVaultInventory : public UActorComponent, public IVaultMenu
{
	GENERATED_BODY()
public:
	static const FVaultItem* FindItem(FName Id);
	bool Collect(const FVaultStack& Stack);
	bool Has(FName Item) const;
	bool Consume(FName Item);
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;

private:
	UPROPERTY(Config)
	TArray<FVaultItem> Items;
	TArray<FVaultStack> Owned;
	int32 Selected = 0;
	int32 Leaf = INDEX_NONE;
	void ConsumeAt(int32 Index);
};
