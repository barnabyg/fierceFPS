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
	void SetupPlayerInputComponent(UInputComponent* Input) override;

	// Menus are owned by components that live as long as this character.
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
	UPROPERTY()
	TObjectPtr<class UVaultInventory> Inventory;
	IVaultMenu* ActiveMenu = nullptr;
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
