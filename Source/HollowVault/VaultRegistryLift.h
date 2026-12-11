#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultRegistryLift.generated.h"

struct FVaultLiftState
{
	float Height = 360;
	bool bReleased = false;
	bool bDescending = false;
};

UCLASS()
class AVaultRegistryLift : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultRegistryLift();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	FVaultLiftState Snapshot() const
	{
		return State;
	}
	void Restore(const FVaultLiftState& Saved);

private:
	void Tick(float DeltaSeconds) override;
	void PositionCage();
	bool IsAboard(const APawn* User) const;
	float Destination() const;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Deck;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Weight;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Chain;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Sheave;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Rope;
	UPROPERTY()
	TObjectPtr<class USoundBase> BrakeSound;
	FVaultLiftState State;
};
