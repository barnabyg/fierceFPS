#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultVitality.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FVaultHit, int32, int32);

DECLARE_MULTICAST_DELEGATE_OneParam(FVaultCheckpointRestore, int32);
DECLARE_DELEGATE_RetVal_TwoParams(bool, FVaultDeflect, int32, const FVector&);

UCLASS(ClassGroup = Vault, meta = (BlueprintSpawnableComponent))
class UVaultVitality : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString Label;
	UPROPERTY(EditAnywhere)
	int32 Health = 100;
	UPROPERTY(EditAnywhere, Category = "Experience")
	FName RewardSource;
	UPROPERTY(EditAnywhere, Category = "Experience")
	int32 RewardXP = 0;
	FVaultHit OnHit;
	FVaultCheckpointRestore OnCheckpointRestore;
	FVaultDeflect Deflect;
	FString Deflection = TEXT("Shield held");
	bool Hit(int32 Amount, int32 Stagger, class AVaultCharacter& Attacker);
	int32 MaxHealth() const
	{
		return StartingHealth;
	}

protected:
	void BeginPlay() override;

private:
	int32 StartingHealth = 0;
};

UCLASS()
class AVaultEffigy : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultEffigy();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	void BeginPlay() override;
	void Tick(float Delta) override;

private:
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Glow;
	double EchoAt = 0;
	void Answer(int32 Remaining, int32 Stagger);
};
