#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VaultMenu.h"
#include "VaultInventory.generated.h"

UENUM()
enum class EVaultGesture : uint8
{
	Cut,
	Thrust
};

USTRUCT()
struct FVaultItem
{
	GENERATED_BODY()
	UPROPERTY()
	FName Id;
	UPROPERTY()
	FString Label;
	UPROPERTY()
	int32 BaseValue = 0;
	UPROPERTY()
	bool bQuestItem = false;
	UPROPERTY()
	FString Description;
	UPROPERTY()
	FString Portrait;
	UPROPERTY()
	FString Mesh;
	UPROPERTY()
	FString HeldMesh;
	UPROPERTY()
	bool bOffHand = false;
	UPROPERTY()
	int32 QuickDamage = 20;
	UPROPERTY()
	int32 PowerDamage = 45;
	UPROPERTY()
	float QuickCost = 20;
	UPROPERTY()
	float PowerCost = 45;
	UPROPERTY()
	float BlockCost = 15;
	UPROPERTY()
	float ActionPitch = 1;
	UPROPERTY()
	float GestureScale = 1;
	UPROPERTY()
	float ActionReach = 215;
	UPROPERTY()
	EVaultGesture Gesture = EVaultGesture::Cut;
	UPROPERTY()
	float ChargeTime = .48f;
	UPROPERTY()
	float QuickImpact = .16f;
	UPROPERTY()
	float QuickRecovery = .28f;
	UPROPERTY()
	float PowerImpact = .25f;
	UPROPERTY()
	float PowerRecovery = .43f;
	UPROPERTY()
	int32 Stagger = 2;
	UPROPERTY()
	TArray<FString> Pages;
	UPROPERTY()
	int32 Healing = 0;
	UPROPERTY()
	int32 StaminaRestore = 0;
	UPROPERTY()
	bool bStackable = false;
	static constexpr int32 GuardRecoveryMs = 400;
	static constexpr double GuardRecoverySeconds = GuardRecoveryMs / 1000.;
	int32 GuardWindowMs() const
	{
		return bOffHand ? 450 : 300;
	}
	int32 SalePrice() const
	{
		return BaseValue / 2;
	}
	bool IsProvision() const
	{
		return Healing > 0 || StaminaRestore > 0;
	}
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
	// Keep pickup identities when provisions from different shelves share a row.
	UPROPERTY()
	TArray<FName> AdditionalInstances;
};

struct FVaultPackSnapshot
{
	TArray<FVaultStack> Owned;
	FName Equipped, OffHand;
	bool bDraw = false;
	int32 Selected = 0;
	int32 Marks = 0;
};
UCLASS(Config = Game)
class UVaultInventory : public UActorComponent, public IVaultMenu
{
	GENERATED_BODY()
public:
	UVaultInventory();
	void TickComponent(float Delta, ELevelTick TickType, FActorComponentTickFunction* Tick) override;
	void ToggleDraw();
	int32 Balance() const
	{
		return Marks;
	}
	const FVaultItem* ReadyItem() const
	{
		return bDraw && Progress >= 1 ? ItemForInstance(Equipped) : nullptr;
	}
	float DrawAmount() const
	{
		return Progress;
	}
	UStaticMesh* HeldModel() const
	{
		return Model.Get();
	}
	const FVaultItem* ReadyGuard() const
	{
		const auto* Weapon = ReadyItem();
		return Weapon && !OffHand.IsNone() ? ItemForInstance(OffHand) : Weapon;
	}
	UStaticMesh* OffHandModel() const
	{
		return ShieldModel.Get();
	}
	static const FVaultItem* FindItem(FName Id);
	FVaultPackSnapshot Snapshot() const
	{
		return {Owned, Equipped, OffHand, bDraw, Selected, Marks};
	}
	void Restore(const FVaultPackSnapshot& Pack);
	bool Collect(const FVaultStack& Stack);
	bool Has(FName Item) const;
	bool BuyUnit(FName Item, FName Instance);
	TConstArrayView<FVaultStack> Stacks() const
	{
		return Owned;
	}
	FString RowLabel(int32 Index) const;
	const TCHAR* SaleRestriction(int32 Index) const;
	bool SellUnit(int32 Index);
	bool Consume(FName Item);
	bool IsReading() const
	{
		return Leaf != INDEX_NONE;
	}
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void ChangeCategory(int32 Delta);
	void Confirm() override;
	void Cancel() override;

private:
	UPROPERTY(Config)
	TArray<FVaultItem> Items;
	TArray<FVaultStack> Owned;
	const FVaultItem* ItemForInstance(FName Instance) const;
	bool IsEquipped(FName Instance) const
	{
		return Equipped == Instance || OffHand == Instance;
	}
	void Equip(FName Instance);
	void EquipOffHand(FName Instance);
	FName Equipped, OffHand;
	UPROPERTY()
	TObjectPtr<UStaticMesh> ShieldModel;
	UPROPERTY()
	TObjectPtr<UStaticMesh> Model;
	bool bDraw = false;
	float Progress = 0;
	int32 Selected = 0;
	int32 Marks = 10;
	int32 Leaf = INDEX_NONE;
	FString CategoryFilter;
	TArray<int32> VisibleStacks() const;
	void ConsumeAt(int32 Index);
};
