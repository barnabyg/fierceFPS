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
};
UCLASS()
class AVaultHUD : public AHUD
{
	GENERATED_BODY()
public:
	FVaultMeters Resources() const;
	FVaultPage MenuPage() const;
	FString CombatPrompt() const;
	FString InteractionPrompt() const;
	void DrawHUD() override;

private:
	void DrawPrompt(const FString& Prompt, float HeightFraction);
	void DrawMeters(bool ShowFull);
	void DrawPage(const FVaultPage& Page);
};
