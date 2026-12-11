#pragma once
#include "VaultDoor.h"
#include "VaultBelfry.generated.h"

struct FVaultStonework;
class AVaultCharacter;

namespace VaultBelfry
{
inline const FName Rite(TEXT("Belfry.LastCrossing"));
bool HasBothLeads(const AVaultCharacter& Hero);
void Build(const FVaultStonework& Room);
} // namespace VaultBelfry
UCLASS()
class AVaultBelfryDoor : public AVaultDoor
{
	GENERATED_BODY()
public:
	FVaultOffer Offer() const override;
};

UCLASS()
class AVaultTollRope : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultTollRope();
	void Tick(float Delta) override;
	void Pluck();
	void Build(const FVaultStonework& Room);
	void Restore(bool bRestored);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Knot;
	bool bTaut = false;
	float Sway = 0;
};

UCLASS()
class AVaultMourningBell : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultMourningBell();
	void Build(const FVaultStonework& Room);
	void Restore(bool bRestored);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	TWeakObjectPtr<class AVaultBellWarden> Warden;
	TWeakObjectPtr<AVaultTollRope> Rope;
	TWeakObjectPtr<AVaultDoor> Stair;
	TWeakObjectPtr<class AVaultInscription> Stone;
	TWeakObjectPtr<class UTextRenderComponent> Letters;
	TWeakObjectPtr<UStaticMeshComponent> Bell;
	UPROPERTY()
	TObjectPtr<class UAudioComponent> Voice;
	FTimerHandle Peal;
	int32 Strokes = 0;
	void Toll();
};
