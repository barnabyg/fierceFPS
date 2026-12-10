#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VaultKeeper.h"
#include "VaultGameMode.generated.h"

UCLASS(Config = Game)
class HOLLOWVAULT_API AVaultGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVaultGameMode();
	bool bAdventure = false;
	void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
	UPROPERTY(Config)
	FKeeperForm FrostKeeper;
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
