#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "VaultHUD.generated.h"

UCLASS()
class AVaultHUD : public AHUD
{
	GENERATED_BODY()
public:
	FString InteractionPrompt() const;
	void DrawHUD() override;
};
