#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultFloodedLock.generated.h"

struct FVaultStonework;
class AVaultSluice;

enum class EFloodLevel : uint8
{
	High,
	Middle,
	Low
};

UCLASS()
class AVaultFloodedLock : public AActor
{
	GENERATED_BODY()
public:
	AVaultFloodedLock();
	void Build(const FVaultStonework& Stonework);
	EFloodLevel Level() const
	{
		return FloodLevel;
	}
	void Restore(EFloodLevel Level);
	void Work(bool bOutfall);
	void Tick(float Delta) override;

private:
	void PositionWorks();
	EFloodLevel FloodLevel = EFloodLevel::High;
	float Position = 0;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Water;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Gate;
	UPROPERTY()
	TObjectPtr<AVaultSluice> Intake;
	UPROPERTY()
	TObjectPtr<AVaultSluice> Outfall;
};

UCLASS()
class AVaultSluice : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultSluice();
	void Build(const FVaultStonework& Stonework, AVaultFloodedLock* InLock, bool IsOutfall);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	void Turn(float Amount);

private:
	TWeakObjectPtr<AVaultFloodedLock> Lock;
	bool bOutfall = false;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Wheel;
};
