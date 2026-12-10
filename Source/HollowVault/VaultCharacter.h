#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VaultMenu.h"
#include "VaultCharacter.generated.h"

UCLASS()
class HOLLOWVAULT_API AVaultCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVaultCharacter();
	int32 Health() const
	{
		return HitPoints;
	}
	bool IsDefeated() const
	{
		return HitPoints == 0;
	}
	float Stamina() const
	{
		return Energy;
	}
	bool TrySpendStamina(float Cost);
	void Tick(float DeltaSeconds) override;
	void Hurt(int32 Amount);
	bool IsExhausted() const
	{
		return bExhausted;
	}
	bool Heal(int32 Amount);
	void BeginPlay() override;
	void CalcCamera(float Delta, FMinimalViewInfo& View) override;
	void SetupPlayerInputComponent(UInputComponent* Input) override;

	// Menu owners must outlive the open menu. The departure gate lasts for the level.
	bool OpenMenu(IVaultMenu& Menu);
	void CloseMenu();
	bool HasMenu() const
	{
		return ActiveMenu != nullptr;
	}
	FVaultPage MenuPage() const
	{
		return ActiveMenu ? ActiveMenu->Page() : FVaultPage{};
	}

private:
	int32 HitPoints = 100;
	float Energy = 100;
	float RecoveryDelay = 0;
	bool bExhausted = false;
	bool bSprintHeld = false;
	void FixtureDamage();
	UPROPERTY()
	TObjectPtr<class UVaultInventory> Inventory;
	IVaultMenu* ActiveMenu = nullptr;
	void CreateHands();
	void ToggleDraw();
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Grip;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Reach;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Held;
	float Stride = 0;
	float Motion = 0;
	void ToggleInventory();
	void Previous();
	void Next();
	void Confirm();
	void Cancel();
	void StartJump();
	void Interact();
	void Forward(float Value);
	void Right(float Value);
	void Sprint();
	void Walk();
	void Duck();
	void Stand();
};
