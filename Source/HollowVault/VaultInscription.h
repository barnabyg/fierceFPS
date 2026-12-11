#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultInscription.generated.h"

UCLASS()
class AVaultInscription : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultInscription();
	void Carve(FString Name, FString Words, FVector Size, UMaterialInterface* Material,
	           FName OnRead = NAME_None);
	void SetWords(FString Words)
	{
		Inscription = MoveTemp(Words);
	}
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	FVaultPage Page() const override;
	void Select(int32) override
	{
	}
	void Confirm() override
	{
		Cancel();
	}
	void Cancel() override;

private:
	FString Title, Inscription;
	FName Discovery;
	TWeakObjectPtr<class AVaultCharacter> Reader;
};
