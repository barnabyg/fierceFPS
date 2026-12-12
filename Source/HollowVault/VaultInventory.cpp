#include "VaultInventory.h"
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "Engine/StaticMesh.h"

namespace
{
FString ItemCategory(const FVaultItem& Item)
{
	if (!Item.Pages.IsEmpty())
		return TEXT("Writings");
	if (Item.IsProvision())
		return TEXT("Provisions");
	if (!Item.HeldMesh.IsEmpty())
		return TEXT("Equipment");
	return TEXT("Curios");
}
} // namespace

UVaultInventory::UVaultInventory()
{
	PrimaryComponentTick.bCanEverTick = true;
}
void UVaultInventory::TickComponent(float Delta, ELevelTick TickType, FActorComponentTickFunction* Tick)
{
	Super::TickComponent(Delta, TickType, Tick);
	Progress = FMath::Clamp(Progress + (bDraw ? Delta : -Delta) / .64f, 0.f, 1.f);
}
const FVaultItem* UVaultInventory::ItemForInstance(FName Instance) const
{
	const auto* Stack =
	    Owned.FindByPredicate([Instance](const FVaultStack& Entry) { return Entry.Instance == Instance; });
	return Stack ? FindItem(Stack->Item) : nullptr;
}
void UVaultInventory::Equip(FName Instance)
{
	if (Equipped == Instance)
		return;
	const auto* Item = ItemForInstance(Instance);
	Model = Item && !Item->bOffHand && !Item->HeldMesh.IsEmpty()
	            ? LoadObject<UStaticMesh>(nullptr, *Item->HeldMesh)
	            : nullptr;
	Equipped = Model ? Instance : NAME_None;
	bDraw = false;
	Progress = 0;
}
void UVaultInventory::EquipOffHand(FName Instance)
{
	const auto* Item = ItemForInstance(Instance);
	ShieldModel = Item && Item->bOffHand ? LoadObject<UStaticMesh>(nullptr, *Item->HeldMesh) : nullptr;
	OffHand = ShieldModel ? Instance : NAME_None;
}
void UVaultInventory::Restore(const FVaultPackSnapshot& Pack)
{
	Owned = Pack.Owned;
	Marks = Pack.Marks;
	Selected = Pack.Selected;
	CategoryFilter.Reset();
	Leaf = INDEX_NONE;
	Equip(Pack.Equipped);
	EquipOffHand(Pack.OffHand);
	bDraw = Pack.bDraw && Model != nullptr;
	Progress = bDraw ? 1.f : 0.f;
}
void UVaultInventory::ToggleDraw()
{
	if (Equipped.IsNone())
	{
		for (const auto& Stack : Owned)
		{
			const auto* Item = FindItem(Stack.Item);
			if (Item->bOffHand || Item->HeldMesh.IsEmpty())
				continue;
			Equip(Stack.Instance);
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
	const auto* Item = FindItem(Stack.Item);
	if (Stack.Instance.IsNone() || Stack.Quantity <= 0 || !Item ||
	    Owned.ContainsByPredicate([&](const FVaultStack& Entry) {
		    return Entry.Instance == Stack.Instance || Entry.AdditionalInstances.Contains(Stack.Instance);
	    }))
		return false;
	if (Item->bStackable)
	{
		if (auto* Existing =
		        Owned.FindByPredicate([&](const FVaultStack& Entry) { return Entry.Item == Stack.Item; }))
		{
			if (Stack.Quantity > MAX_int32 - Existing->Quantity)
				return false;
			Existing->AdditionalInstances.Add(Stack.Instance);
			Existing->Quantity += Stack.Quantity;
			return true;
		}
	}
	Owned.Add(Stack);
	return true;
}
bool UVaultInventory::BuyUnit(FName Id, FName Instance)
{
	const auto* Item = FindItem(Id);
	if (!Item || Item->BaseValue <= 0 || Marks < Item->BaseValue || !Collect({Instance, Id, 1}))
		return false;
	Marks -= Item->BaseValue;
	return true;
}
const TCHAR* UVaultInventory::SaleRestriction(int32 Index) const
{
	if (!Owned.IsValidIndex(Index))
		return TEXT("Your pack is empty.");
	const auto& Stack = Owned[Index];
	const auto& Item = *FindItem(Stack.Item);
	if (Item.bQuestItem)
		return TEXT("Quest item. Keep it for your journey.");
	if (IsEquipped(Stack.Instance))
		return TEXT("Equipped. Change equipment in your pack to sell this item.");
	if (Item.SalePrice() <= 0)
		return TEXT("Halvar makes no offer for this item.");
	if (Marks > MAX_int32 - Item.SalePrice())
		return TEXT("Your purse is full.");
	return nullptr;
}
bool UVaultInventory::SellUnit(int32 Index)
{
	if (SaleRestriction(Index))
		return false;
	Marks += FindItem(Owned[Index].Item)->SalePrice();
	ConsumeAt(Index);
	return true;
}
FString UVaultInventory::RowLabel(int32 Index) const
{
	const auto& Stack = Owned[Index];
	return FString::Printf(TEXT("%s   x%d%s"), *FindItem(Stack.Item)->Label, Stack.Quantity,
	                       IsEquipped(Stack.Instance) ? TEXT("   Equipped") : TEXT(""));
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
		const FName Removed = Owned[Index].Instance;
		Owned.RemoveAt(Index);
		if (Removed == Equipped)
			Equip(NAME_None);
		if (Removed == OffHand)
			EquipOffHand(NAME_None);
		if (Selected > Index || Selected == Owned.Num())
			Selected = FMath::Max(0, Selected - 1);
		if (!CategoryFilter.IsEmpty())
		{
			const auto Visible = VisibleStacks();
			if (Visible.IsEmpty())
				CategoryFilter.Reset();
			else if (!Visible.Contains(Selected))
				Selected = Visible[0];
		}
	}
}
TArray<int32> UVaultInventory::VisibleStacks() const
{
	TArray<int32> Visible;
	for (int32 I = 0; I < Owned.Num(); ++I)
		if (CategoryFilter.IsEmpty() || CategoryFilter == ItemCategory(*FindItem(Owned[I].Item)))
			Visible.Add(I);
	return Visible;
}
void UVaultInventory::ChangeCategory(int32 Delta)
{
	if (Leaf != INDEX_NONE || Owned.IsEmpty())
		return;
	TArray<FString> Filters = {FString()};
	for (const auto& Stack : Owned)
		Filters.AddUnique(ItemCategory(*FindItem(Stack.Item)));
	const int32 Index = Filters.IndexOfByKey(CategoryFilter);
	CategoryFilter = Filters[(Index + Delta + Filters.Num()) % Filters.Num()];
	const auto Visible = VisibleStacks();
	if (!Visible.Contains(Selected))
		Selected = Visible[0];
}
FVaultPage UVaultInventory::Page() const
{
	FVaultPage View;
	View.Title = TEXT("Inventory");
	View.Kind = EVaultPage::Pack;
	View.Help = {{TEXT("Tab / Esc"), TEXT("Close")}};
	auto& Details = View.Pack.Emplace();
	const auto* MainHand = ItemForInstance(Equipped);
	Details.MainHand = MainHand ? MainHand->Label : TEXT("Empty");
	const auto* Shield = ItemForInstance(OffHand);
	Details.OffHand = Shield ? Shield->Label : TEXT("Empty");
	Details.TotalStacks = Owned.Num();
	const auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
	Details.Progress = Hero->Experience().Description();
	Details.Purse = FString::Printf(TEXT("%d %s"), Marks, Marks == 1 ? TEXT("mark") : TEXT("marks"));
	Details.UnspentPoints = Hero->Experience().Pending;
	Details.Filter = CategoryFilter.IsEmpty() ? TEXT("All items") : CategoryFilter;
	if (Owned.IsEmpty())
	{
		View.Body = TEXT("Your pack is empty.");
		return View;
	}
	const auto& Item = *FindItem(Owned[Selected].Item);
	if (Item.Pages.IsValidIndex(Leaf))
	{
		View.Pack.Reset();
		View.Title = Item.Label;
		View.Body = Item.Pages[Leaf];
		View.Folio = FString::Printf(TEXT("%d   /   %d"), Leaf + 1, Item.Pages.Num());
		View.Kind = EVaultPage::Reading;
		View.Help = {{TEXT("Esc / Tab"), TEXT("Back to pack")}};
		if (Item.Pages.Num() > 1)
			View.Help.Insert(FVaultBinding{TEXT("Up / Down"), TEXT("Turn page")}, 0);
		return View;
	}
	Details.Item = Item.Label;
	Details.Appraisal = FString::Printf(TEXT("%d marks each"), Item.BaseValue);
	Details.Category = ItemCategory(Item);
	if (Item.bQuestItem)
		Details.Category += TEXT("   /   Quest item");
	Details.Portrait = Item.Portrait;
	const auto Visible = VisibleStacks();
	View.Selected = Visible.IndexOfByKey(Selected);
	for (int32 Index : Visible)
		View.Rows.Add(RowLabel(Index));
	View.Body = Item.Description;
	if (Item.Id == TEXT("Namesake") && Hero->HasDiscovered(VaultBelfry::Rite))
		View.Body = TEXT("Twelve new names circle the silver rim beneath the valley's lost. Runa's brother "
		                 "Ivar is the last of them.");
	if (!Item.Pages.IsEmpty())
	{
		Details.Attribute = FString::Printf(TEXT("%d %s"), Item.Pages.Num(),
		                                    Item.Pages.Num() == 1 ? TEXT("page") : TEXT("pages"));
		Details.Action = TEXT("Read");
	}
	else if (Item.IsProvision())
	{
		const bool Healing = Item.Healing > 0;
		const TCHAR* Resource = Healing ? TEXT("health") : TEXT("stamina");
		const int32 Amount = Healing ? Item.Healing : Item.StaminaRestore;
		Details.Attribute = FString::Printf(TEXT("+%d %s per dose"), Amount, Resource);
		View.Body += FString::Printf(TEXT(" Restores up to %d %s."), Amount, Resource);
		if (Healing ? Hero->Health() >= Hero->Experience().MaxHealth
		            : Hero->Stamina() >= Hero->Experience().MaxStamina)
			View.Body += FString::Printf(TEXT(" Your %s is full."), Resource);
		else
			Details.Action = TEXT("Drink");
	}
	else if (Item.bOffHand)
	{
		View.Body += FString::Printf(
		    TEXT(" With a weapon drawn, right click just before impact. Allow %d ms to recover."),
		    FVaultItem::GuardRecoveryMs);
		Details.Attribute = FString::Printf(TEXT("Off hand    /    %d ms    /    %.0f stamina per block"),
		                                    Item.GuardWindowMs(), Item.BlockCost);
		if (MainHand)
			Details.Comparison =
			    FString::Printf(TEXT("%s alone    /    %d ms    /    %.0f stamina per block"),
			                    *MainHand->Label, MainHand->GuardWindowMs(), MainHand->BlockCost);
		Details.Action = Owned[Selected].Instance == OffHand ? TEXT("Unequip") : TEXT("Equip");
	}
	else if (!Item.HeldMesh.IsEmpty())
	{
		auto Handling = [](const FVaultItem& Weapon) {
			return FString::Printf(TEXT("%.2f m reach    /    %.0f stamina    /    %d stagger"),
			                       Weapon.ActionReach / 100.f, Weapon.QuickCost, Weapon.Stagger);
		};
		Details.Attribute = Handling(Item);
		if (MainHand && MainHand->Id != Item.Id)
			Details.Comparison = MainHand->Label + TEXT("    ") + Handling(*MainHand);
		View.Body += FString::Printf(
		    TEXT(" %d quick damage, %d power damage. Block for %d ms, %.0f stamina per catch."),
		    Item.QuickDamage, Item.PowerDamage, Item.GuardWindowMs(), Item.BlockCost);
		if (Equipped == Owned[Selected].Instance)
		{
			const TCHAR* State = bDraw ? (Progress == 1 ? TEXT("Drawn") : TEXT("Drawing"))
			                           : (Progress == 0 ? TEXT("Stowed") : TEXT("Stowing"));
			View.Body +=
			    FString::Printf(TEXT(" Equipped. %s. Press R outside menus to draw or stow."), State);
		}
		else
			Details.Action = TEXT("Equip");
	}
	View.Help = {{TEXT("Left / Right"), TEXT("Category")}, {TEXT("Up / Down"), TEXT("Inspect")}};
	if (!Details.Action.IsEmpty())
		View.Help.Add({TEXT("E / Enter"), Details.Action});
	View.Help.Add({TEXT("Tab / Esc"), TEXT("Close")});
	return View;
}
void UVaultInventory::Select(int32 Delta)
{
	if (Leaf != INDEX_NONE)
		Leaf = FMath::Clamp(Leaf + Delta, 0, FindItem(Owned[Selected].Item)->Pages.Num() - 1);
	else if (!Owned.IsEmpty())
	{
		const auto Visible = VisibleStacks();
		Selected = Visible[FMath::Clamp(Visible.IndexOfByKey(Selected) + Delta, 0, Visible.Num() - 1)];
	}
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
	if (Item.IsProvision())
	{
		auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
		if (Item.Healing > 0 ? Hero->Heal(Item.Healing) : Hero->RestoreStamina(Item.StaminaRestore))
			ConsumeAt(Selected);
	}
	else if (Item.bOffHand)
		EquipOffHand(OffHand == Owned[Selected].Instance ? NAME_None : Owned[Selected].Instance);
	else if (!Item.HeldMesh.IsEmpty())
		Equip(Owned[Selected].Instance);
}
void UVaultInventory::Cancel()
{
	if (Leaf != INDEX_NONE)
	{
		Leaf = INDEX_NONE;
		return;
	}
	CategoryFilter.Reset();
	CastChecked<AVaultCharacter>(GetOwner())->CloseMenu();
}
