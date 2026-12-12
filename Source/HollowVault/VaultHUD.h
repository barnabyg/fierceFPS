#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "VaultMenu.h"
#include "VaultHUD.generated.h"

struct FVaultMeters
{
	int32 Health = 100;
	float Stamina = 100;
	bool bExhausted = false;
	int32 MaxHealth = 100, MaxStamina = 100;
};
UCLASS()
class AVaultHUD : public AHUD
{
	GENERATED_BODY()
public:
	FVaultMeters Resources() const;
	FVaultPage MenuPage() const;
	FString ArrivalObjective() const;
	FString LevelNotice() const;
	FString CombatPrompt() const;
	const class UVaultVitality* FocusedFoe() const;
	FString InteractionPrompt() const;
	void DrawHUD() override;

private:
	struct FInteractionHint
	{
		FVaultBinding Binding;
		float TopFraction = .57f;
	};
	FInteractionHint InteractionHint() const;
	void DrawPack(const FVaultPage& Page);
	FString PortraitPath;
	UPROPERTY()
	TObjectPtr<class UTexture2D> Portrait;
	void DrawPage(const FVaultPage& Page);
};
