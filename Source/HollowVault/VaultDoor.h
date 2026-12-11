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
	UPROPERTY()
	TObjectPtr<class USoundWave> LiftSound;
	void Tick(float DeltaSeconds) override;
	void PositionPanel();
	FString LockReason;
	double ClosedZ = 0;
	float Travel = 0;
	float Progress = 0;
	bool bOpening = false;
};

// The forward face carries the bar, accessible from one side of the door.
UCLASS()
class AVaultBarredDoor : public AVaultDoor
{
	GENERATED_BODY()
public:
	void ConfigureBar(UStaticMesh* Mesh, float Height, FString Lift, FString Barred);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	bool OnBarSide(const APawn& User) const;

protected:
	FString LiftLabel;
	FString BarredLabel;
};

UCLASS()
class AVaultChapelGate : public AVaultBarredDoor
{
	GENERATED_BODY()
public:
	AVaultChapelGate();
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
