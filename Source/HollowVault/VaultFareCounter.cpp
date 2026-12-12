#include "VaultFareCounter.h"
#include "VaultCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const TPair<FName, int32> OpeningStock[] = {
    {TEXT("Potion"), 1}, {TEXT("RootDraught"), 1}, {TEXT("Dagger"), 1}};
}

FVaultStockSnapshot::FVaultStockSnapshot()
{
	for (const auto& Ware : OpeningStock)
		Quantities.Add(Ware.Key, Ware.Value);
}

AVaultFareCounter::AVaultFareCounter()
{
	auto* Scales = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Trade pan"));
	SetRootComponent(Scales);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Pan(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Finish(
	    TEXT("/Game/Vault/M_Bronze.M_Bronze"));
	Scales->SetStaticMesh(Pan.Object);
	Scales->SetMaterial(0, Finish.Object);
	Scales->SetRelativeScale3D({.46, .37, .12});
	Scales->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
FVaultOffer AVaultFareCounter::Offer() const
{
	return {TEXT("Trade with Halvar"), true};
}
void AVaultFareCounter::Use(APawn& User)
{
	auto* Hero = Cast<AVaultCharacter>(&User);
	auto* Pack = User.FindComponentByClass<UVaultInventory>();
	if (Hero && Pack && Hero->OpenMenu(*this))
	{
		Customer = Pack;
		List = EList::Counter;
		Selected = 0;
	}
}
FVaultPage AVaultFareCounter::Page() const
{
	FVaultPage View;
	View.Title = TEXT("Halvar's provisions");
	View.Body = FString::Printf(TEXT("Purse   %d %s."), Customer->Balance(),
	                            Customer->Balance() == 1 ? TEXT("mark") : TEXT("marks"));
	if (List == EList::Counter)
		View.Rows = {TEXT("Buy"), TEXT("Sell")};
	else if (List == EList::Buy)
	{
		View.Title = TEXT("Buy from Halvar");
		for (const auto& Ware : OpeningStock)
		{
			const FName Id = Ware.Key;
			const auto& Item = *UVaultInventory::FindItem(Id);
			View.Rows.Add(FString::Printf(TEXT("%s   x%d"), *Item.Label, Stock.Quantities.FindRef(Id)));
		}
		const FName Id = OpeningStock[Selected].Key;
		const int32 Price = UVaultInventory::FindItem(Id)->BaseValue;
		const int32 Count = Stock.Quantities.FindRef(Id);
		View.Body += FString::Printf(TEXT("\n%d marks each   /   %d in stock."), Price, Count);
		if (Count == 0)
			View.Body += TEXT("\nSold out.");
		else if (Customer->Balance() < Price)
			View.Body += TEXT("\nNeed more marks.");
	}
	else
	{
		View.Title = TEXT("Sell to Halvar");
		const auto Stacks = Customer->Stacks();
		for (int32 I = 0; I < Stacks.Num(); ++I)
			View.Rows.Add(Customer->RowLabel(I));
		if (Stacks.IsValidIndex(Selected))
		{
			const FName Id = Stacks[Selected].Item;
			const int32 Count = Stock.Quantities.FindRef(Id);
			View.Body += FString::Printf(TEXT("\nHalvar has %d in stock."), Count);
			if (const TCHAR* Reason = Customer->SaleRestriction(Selected))
				View.Body += FString(TEXT(" ")) + Reason;
			else
				View.Body += FString::Printf(TEXT(" Offers %d marks each."),
				                             UVaultInventory::FindItem(Id)->SalePrice());
		}
		else
			View.Body += TEXT(" Your pack is empty.");
	}
	View.Selected = Selected;
	View.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	             {TEXT("E"), List == EList::Counter ? TEXT("Open")
	                         : List == EList::Buy   ? TEXT("Buy one")
	                                                : TEXT("Sell one")},
	             {TEXT("Esc"), List == EList::Counter ? TEXT("Leave") : TEXT("Back")}};
	return View;
}
void AVaultFareCounter::Select(int32 Delta)
{
	const int32 Rows = List == EList::Buy    ? UE_ARRAY_COUNT(OpeningStock)
	                   : List == EList::Sell ? Customer->Stacks().Num()
	                                         : 2;
	Selected = FMath::Clamp(Selected + Delta, 0, FMath::Max(0, Rows - 1));
}
void AVaultFareCounter::Confirm()
{
	if (List == EList::Counter)
	{
		List = Selected == 0 ? EList::Buy : EList::Sell;
		Selected = 0;
		return;
	}
	if (List == EList::Buy)
	{
		const FName Id = OpeningStock[Selected].Key;
		int32* Quantity = Stock.Quantities.Find(Id);
		if (!Quantity || *Quantity <= 0 || Stock.Purchased == MAX_int32)
			return;
		const FName Instance(TEXT("Halvar.Purchase"), Stock.Purchased + 1);
		if (Customer->BuyUnit(Id, Instance))
		{
			--*Quantity;
			++Stock.Purchased;
		}
	}
	else if (Customer->Stacks().IsValidIndex(Selected))
	{
		const FName Id = Customer->Stacks()[Selected].Item;
		if (Stock.Quantities.FindRef(Id) < MAX_int32 && Customer->SellUnit(Selected))
		{
			++Stock.Quantities.FindOrAdd(Id);
			Select(0);
		}
	}
}
void AVaultFareCounter::Cancel()
{
	if (List != EList::Counter)
	{
		Selected = List == EList::Sell ? 1 : 0;
		List = EList::Counter;
		return;
	}
	if (Customer.IsValid())
		CastChecked<AVaultCharacter>(Customer->GetOwner())->CloseMenu();
	Customer.Reset();
}
