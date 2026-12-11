#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultDoor.generated.h"

struct FVaultDoorState
{
	FString LockReason;
	float Progress = 0;
	bool bOpening = false;
};

UCLASS(Blueprintable)
class AVaultDoor : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultDoor();
	void Open();
	FVaultDoorState Snapshot() const
	{
		return {LockReason, Progress, bOpening};
	}
	void Restore(const FVaultDoorState& State);
	void Unlock()
	{
		LockReason.Reset();
	}
	bool IsLocked() const
	{
		return !LockReason.IsEmpty();
	}
	UFUNCTION(BlueprintCallable, Category = "Vault")
	void Configure(UStaticMesh* Mesh, float Height, FString LockedReason = FString());
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Panel;
	void Tick(float DeltaSeconds) override;
	void PositionPanel();
	FString LockReason;
	double ClosedZ = 0;
	float Travel = 0;
	float Progress = 0;
	bool bOpening = false;
};

// Its forward face carries the wooden bar on the upper chapel landing.
UCLASS()
class AVaultChapelGate : public AVaultDoor
{
	GENERATED_BODY()
public:
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	bool OnChapelSide(const APawn& User) const;
};

UCLASS()
class AVaultSwitch : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultSwitch();
	void Configure(UStaticMesh* Mesh, AVaultDoor* Door);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Button;
	TWeakObjectPtr<AVaultDoor> Target;
};
