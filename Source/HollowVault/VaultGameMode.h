#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VaultGameMode.generated.h"

UCLASS()
class HOLLOWVAULT_API AVaultGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVaultGameMode();
	void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
	UPROPERTY()
	TObjectPtr<class APlayerStart> Start;

	UPROPERTY()
	TObjectPtr<UStaticMesh> Block;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Kit;
	void BuildAntechamber();
	void BuildTreasury(double EntranceX, bool Standalone = false);
	void BuildTraversalRoom();
	void BuildInteractionRoom();
};
