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
	if (--Owned[Index].Quantity == 0)
	{
		Owned.RemoveAt(Index);
		if (Selected > Index || Selected == Owned.Num())
			Selected = FMath::Max(0, Selected - 1);
	}
	return true;
}
FVaultPage UVaultInventory::Page() const
{
	FVaultPage View;
	View.Title = TEXT("Inventory");
	View.Help = TEXT("Esc   Close");
	if (Owned.IsEmpty())
	{
		View.Body = TEXT("Your pack is empty.");
		return View;
	}
	View.Selected = Selected;
	View.Help = TEXT("Up / Down   Inspect      Esc   Close");
	for (const auto& Stack : Owned)
	{
		const auto& Item = *FindItem(Stack.Item);
		View.Rows.Add(FString::Printf(TEXT("%s   x%d"), *Item.Label, Stack.Quantity));
	}
	View.Body = FindItem(Owned[Selected].Item)->Description;
	return View;
}
void UVaultInventory::Select(int32 Delta)
{
	if (!Owned.IsEmpty())
		Selected = FMath::Clamp(Selected + Delta, 0, Owned.Num() - 1);
}
void UVaultInventory::Cancel()
{
	CastChecked<AVaultCharacter>(GetOwner())->CloseMenu();
}
