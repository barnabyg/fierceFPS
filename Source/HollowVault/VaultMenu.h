#pragma once
#include "CoreMinimal.h"

struct FVaultPackDetails
{
	FString Filter, Category, Item, Portrait, Attribute, Action;
	FString MainHand, OffHand, Comparison;
	FString Progress;
	int32 UnspentPoints = 0;
	int32 TotalStacks = 0;
};

struct FVaultPage
{
	FString Title, Body;
	TArray<FString> Rows;
	int32 Selected = 0;
	FString Help;
	FString Folio;
	TOptional<FVaultPackDetails> Pack;
};

class IVaultMenu
{
public:
	virtual ~IVaultMenu() = default;
	virtual FVaultPage Page() const = 0;
	virtual void Select(int32 Delta) = 0;
	virtual void Confirm() = 0;
	virtual void Cancel() = 0;
};
