#include "VaultInventory.h"
#include "VaultCharacter.h"

const FVaultItem* UVaultInventory::FindItem(FName Id)
{
	return GetDefault<UVaultInventory>()->Items.FindByPredicate(
	    [Id](const FVaultItem& Item) { return Item.Id == Id; });
}
bool UVaultInventory::Collect(const FVaultStack& Stack)
{
	if (Stack.Instance.IsNone() || Stack.Quantity <= 0 || !FindItem(Stack.Item) ||
	    Owned.ContainsByPredicate([&](const FVaultStack& Entry) { return Entry.Instance == Stack.Instance; }))
		return false;
	Owned.Add(Stack);
	return true;
}
bool UVaultInventory::Has(FName Item) const
{
	return Owned.ContainsByPredicate([Item](const FVaultStack& Stack) { return Stack.Item == Item; });
}
bool UVaultInventory::Consume(FName Item)
{
	const int32 Index =
	    Owned.IndexOfByPredicate([Item](const FVaultStack& Stack) { return Stack.Item == Item; });
	if (Index == INDEX_NONE)
		return false;
	ConsumeAt(Index);
	return true;
}
void UVaultInventory::ConsumeAt(int32 Index)
{
	if (--Owned[Index].Quantity == 0)
	{
		if (Index == Selected)
			Leaf = INDEX_NONE;
		Owned.RemoveAt(Index);
		if (Selected > Index || Selected == Owned.Num())
			Selected = FMath::Max(0, Selected - 1);
	}
}
FVaultPage UVaultInventory::Page() const
{
	FVaultPage View;
	View.Title = TEXT("Inventory");
	View.bShowFullMeters = true;
	View.Help = TEXT("Esc   Close");
	if (Owned.IsEmpty())
	{
		View.Body = TEXT("Your pack is empty.");
		return View;
	}
	const auto& Item = *FindItem(Owned[Selected].Item);
	if (Item.Pages.IsValidIndex(Leaf))
	{
		View.Title = Item.Label;
		View.Body = Item.Pages[Leaf];
		View.Folio = FString::Printf(TEXT("%d   /   %d"), Leaf + 1, Item.Pages.Num());
		View.Help = Item.Pages.Num() > 1 ? TEXT("Up / Down   Turn page       Esc / Tab   Back to pack")
		                                 : TEXT("Esc / Tab   Back to pack");
		return View;
	}
	View.Selected = Selected;
	View.Help = TEXT("Up / Down   Inspect      Esc   Close");
	for (const auto& Stack : Owned)
	{
		View.Rows.Add(FString::Printf(TEXT("%s   x%d"), *FindItem(Stack.Item)->Label, Stack.Quantity));
	}
	View.Body = Item.Description;
	if (!Item.Pages.IsEmpty())
		View.Help = TEXT("Up / Down   Inspect      E   Read      Esc   Close");
	else if (Item.Healing > 0)
	{
		View.Body += FString::Printf(TEXT(" Restores up to %d health."), Item.Healing);
		if (CastChecked<AVaultCharacter>(GetOwner())->Health() == 100)
			View.Body += TEXT(" Your health is full.");
		else
			View.Help = TEXT("Up / Down   Inspect      E   Drink      Esc   Close");
	}
	return View;
}
void UVaultInventory::Select(int32 Delta)
{
	if (Leaf != INDEX_NONE)
		Leaf = FMath::Clamp(Leaf + Delta, 0, FindItem(Owned[Selected].Item)->Pages.Num() - 1);
	else if (!Owned.IsEmpty())
		Selected = FMath::Clamp(Selected + Delta, 0, Owned.Num() - 1);
}
void UVaultInventory::Confirm()
{
	if (!Owned.IsValidIndex(Selected) || Leaf != INDEX_NONE)
		return;
	const auto& Item = *FindItem(Owned[Selected].Item);
	if (!Item.Pages.IsEmpty())
	{
		Leaf = 0;
		return;
	}
	if (Item.Healing > 0 && CastChecked<AVaultCharacter>(GetOwner())->Heal(Item.Healing))
		ConsumeAt(Selected);
}
void UVaultInventory::Cancel()
{
	if (Leaf != INDEX_NONE)
	{
		Leaf = INDEX_NONE;
		return;
	}
	CastChecked<AVaultCharacter>(GetOwner())->CloseMenu();
}
