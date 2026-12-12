#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultDoor.generated.h"

// Leaf mesh origins are bottom centre, actor origin is the centre of the sill.
// Size is the collision envelope of ONE leaf (thickness, width, height in cm).
struct FVaultHinge
{
	UStaticMesh* Leaf;
	FVector Size;
	class USoundWave* Creak;
	USoundWave* Latch;
	UStaticMesh* Frame = nullptr;
	UStaticMesh* RightLeaf = nullptr;
};

enum class EVaultDoorMotion
{
	Idle,
	Opening,
	Closing
};

struct FVaultDoorState
{
	FString LockReason;
	float Progress = 0;
	EVaultDoorMotion Motion = EVaultDoorMotion::Idle;
	int Swing = 1;
};

UCLASS(Blueprintable)
class AVaultDoor : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultDoor();
	void ConfigureLiftSounds(USoundWave* Movement, USoundWave* Stop);
	void ConfigureHinge(const FVaultHinge& Hinge, FString LockedReason = {});
	void Open();
	FVaultDoorState Snapshot() const
	{
		return State;
	}
	void Restore(const FVaultDoorState& Saved);
	void Unlock()
	{
		State.LockReason.Reset();
	}
	bool IsLocked() const
	{
		return !State.LockReason.IsEmpty();
	}
	UFUNCTION(BlueprintCallable, Category = "Vault")
	void Configure(UStaticMesh* Mesh, float Height, FString LockedReason = FString());
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Panel;
	UPROPERTY()
	TObjectPtr<USoundWave> MotionSound;
	UPROPERTY()
	TObjectPtr<USoundWave> LatchSound;
	UPROPERTY()
	TArray<TObjectPtr<class UBoxComponent>> Leaves;
	UPROPERTY()
	TObjectPtr<UBoxComponent> Threshold;
	void StartMotion(EVaultDoorMotion Motion);
	UPROPERTY()
	TObjectPtr<class UAudioComponent> Voice;
	void Tick(float DeltaSeconds) override;
	void PositionPanel();
	FTransform LeafPose(int32 Index, double Fraction) const;
	bool Obstructed(float NextProgress) const;
	FVaultDoorState State;
	double ClosedZ = 0;
	float Travel = 0;
	float MotionSeconds = 1;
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
	void Restore();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Button;
	TWeakObjectPtr<AVaultDoor> Target;
	FVector Raised;
};
