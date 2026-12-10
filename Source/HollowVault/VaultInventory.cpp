#include "VaultInventory.h"
#include "VaultCharacter.h"
#include "Engine/StaticMesh.h"

UVaultInventory::UVaultInventory()
{
	PrimaryComponentTick.bCanEverTick = true;
}
void UVaultInventory::TickComponent(float Delta, ELevelTick TickType, FActorComponentTickFunction* Tick)
{
	Super::TickComponent(Delta, TickType, Tick);
	Progress = FMath::Clamp(Progress + (bDraw ? Delta : -Delta) / .64f, 0.f, 1.f);
}
void UVaultInventory::Equip(FName Id)
{
	if (Equipped == Id)
		return;
	const auto* Item = FindItem(Id);
	Model = Item && Has(Id) && !Item->HeldMesh.IsEmpty() ? LoadObject<UStaticMesh>(nullptr, *Item->HeldMesh)
	                                                     : nullptr;
	Equipped = Model ? Id : NAME_None;
	bDraw = false;
	Progress = 0;
}
void UVaultInventory::Restore(const FVaultPackSnapshot& Pack)
{
	Owned = Pack.Owned;
	Selected = Pack.Selected;
	Leaf = INDEX_NONE;
	Equip(Pack.Equipped);
	bDraw = Pack.bDraw && Model != nullptr;
	Progress = bDraw ? 1.f : 0.f;
}
void UVaultInventory::ToggleDraw()
{
	if (Equipped.IsNone())
	{
		for (const auto& Stack : Owned)
		{
			if (FindItem(Stack.Item)->HeldMesh.IsEmpty())
				continue;
			Equip(Stack.Item);
			if (Model)
				break;
		}
	}
	if (Model)
		bDraw = !bDraw;
}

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
		if (!Equipped.IsNone() && !Has(Equipped))
			Equip(NAME_None);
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
		View.Rows.Add(FString::Printf(TEXT("%s   x%d%s"), *FindItem(Stack.Item)->Label, Stack.Quantity,
		                              Stack.Item == Equipped ? TEXT("   Equipped") : TEXT("")));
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
	else if (!Item.HeldMesh.IsEmpty())
	{
		if (Equipped == Item.Id)
		{
			const TCHAR* State = bDraw ? (Progress == 1 ? TEXT("Drawn") : TEXT("Drawing"))
			                           : (Progress == 0 ? TEXT("Stowed") : TEXT("Stowing"));
			View.Body +=
			    FString::Printf(TEXT(" Equipped. %s. Press R outside menus to draw or stow."), State);
		}
		else
			View.Help = TEXT("Up / Down   Inspect      E   Equip      Esc   Close");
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
	if (Item.Healing > 0)
	{
		if (CastChecked<AVaultCharacter>(GetOwner())->Heal(Item.Healing))
			ConsumeAt(Selected);
	}
	else if (!Item.HeldMesh.IsEmpty())
		Equip(Item.Id);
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
