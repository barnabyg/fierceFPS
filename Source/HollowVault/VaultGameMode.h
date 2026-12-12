#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VaultGameMode.generated.h"

enum class EVaultLandingWhen : uint8
{
	Always,
	ReturnBeforeRite,
	AfterRite
};
struct FVaultLanding
{
	FVector Floor;
	FString Name;
	EVaultLandingWhen When = EVaultLandingWhen::Always;
};

UCLASS(Config = Game)
class HOLLOWVAULT_API AVaultGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVaultGameMode();
	bool bAdventure = false;
	TArray<FVaultLanding> Checkpoints;
	void EnterBridge(FVector Position, const TSet<UClass*>& Introductions);
	bool HasBridgeEncounter() const
	{
		return !BridgeEnemies.IsEmpty();
	}
	void ResetBridge();
	void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
	UPROPERTY()
	TObjectPtr<class APlayerStart> Start;

	UPROPERTY()
	TObjectPtr<UStaticMesh> Block;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Kit;
	TArray<TWeakObjectPtr<AActor>> BridgeEnemies;
	void BuildAntechamber(bool WithVillage);
	void BuildHollowmere();
	void BuildShop();
	void BuildTreasury(double EntranceX, bool Standalone = false);
	void BuildRoutes();
	void BuildRegistry();
	void BuildTraversalRoom();
	void BuildInteractionRoom();
};
