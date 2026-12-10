#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "VaultMenu.h"
#include "VaultHUD.generated.h"

UCLASS()
class AVaultHUD : public AHUD
{
	GENERATED_BODY()
public:
	FVaultPage MenuPage() const;
	FString InteractionPrompt() const;
	void DrawHUD() override;

private:
	void DrawPage(const FVaultPage& Page);
};
