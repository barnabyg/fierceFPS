#pragma once
#include "CoreMinimal.h"

struct FVaultPackDetails
{
	FString Filter, Category, Item, Portrait, Attribute, Action;
	FString MainHand, OffHand, Comparison;
	FString Progress, Purse, Appraisal;
	int32 UnspentPoints = 0;
	int32 TotalStacks = 0;
};

enum class EVaultPage
{
	Dialogue,
	Pack,
	Reading,
	Pause,
	Notice,
	Ending
};

struct FVaultBinding
{
	FString Key, Action;
	bool operator==(const FVaultBinding& Other) const = default;
};

struct FVaultPage
{
	EVaultPage Kind = EVaultPage::Dialogue;
	FString Title, Body;
	TArray<FString> Rows;
	int32 Selected = 0;
	TArray<FVaultBinding> Help;
	TArray<FVaultBinding> Exploration, Combat;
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
