#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VaultInventory.h"
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultRegistryLift.h"
#include "VaultCharacter.generated.h"

enum class EFloodLevel : uint8;

struct FVaultExperience
{
	static constexpr int32 Threshold = 100;
	static constexpr int32 Cap = 3;
	TSet<FName> Awards;
	int32 XP = 0;
	int32 Pending = 0;
	int32 MaxHealth = 100, MaxStamina = 100;

	int32 Level() const
	{
		return 1 + XP / Threshold;
	}
	FString Description() const;
};

UCLASS()
class HOLLOWVAULT_API AVaultCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVaultCharacter();
	void MeetEnemy(const AActor& Enemy)
	{
		Introductions.Add(Enemy.GetClass());
	}
	void AwardExperience(FName Source, int32 Amount);
	void Discover(FName Source)
	{
		if (!Source.IsNone())
			Progression.Awards.Add(Source);
	}
	bool HasDiscovered(FName Source) const
	{
		return Progression.Awards.Contains(Source);
	}
	FString LevelNotice() const;
	const FVaultExperience& Experience() const
	{
		return Progression;
	}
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
	FString CombatPrompt() const;
	void ReceiveImpact(int32 Amount);
	void CancelCombat();
	void Hurt(int32 Amount);
	const FString& CheckpointName() const
	{
		return Checkpoint.Name;
	}
	bool CanRetry() const
	{
		return IsDefeated() && Checkpoint.Index != INDEX_NONE;
	}
	bool IsExhausted() const
	{
		return bExhausted;
	}
	bool Heal(int32 Amount);
	bool RestoreStamina(int32 Amount);
	void BeginPlay() override;
	void CalcCamera(float Delta, FMinimalViewInfo& View) override;
	void SetupPlayerInputComponent(UInputComponent* Input) override;

	// Menu owners must outlive the open menu. The departure gate lasts for the level.
	bool OpenMenu(IVaultMenu& Menu);
	void CloseMenu();
	bool IsMenuOpen(const IVaultMenu& Menu) const
	{
		return ActiveMenu == &Menu;
	}
	bool HasMenu() const
	{
		return bPaused || ActiveMenu != nullptr;
	}
	FVaultPage MenuPage() const;

private:
	struct FCheckpoint
	{
		int32 Index = INDEX_NONE;
		FString Name;
		FVector ReturnPoint = FVector::ZeroVector;
		FVaultExperience Experience;
		FVaultPackSnapshot Pack;
		TSet<UClass*> Introductions;
		bool bBridgePopulated = false;
		int32 Health = 0;
		float Energy = 0, RecoveryDelay = 0;
		bool bExhausted = false;
		TMap<TWeakObjectPtr<class AVaultPickup>, bool> Taken;
		TMap<TWeakObjectPtr<class UVaultVitality>, int32> EnemyHealth;
		TMap<TWeakObjectPtr<AVaultDoor>, FVaultDoorState> Doors;
		TMap<TWeakObjectPtr<AVaultFareCounter>, FVaultStockSnapshot> Counters;
		TMap<TWeakObjectPtr<class AVaultFloodedLock>, EFloodLevel> FloodLevels;
		TMap<TWeakObjectPtr<AVaultRegistryLift>, FVaultLiftState> Lifts;
	};
	FVaultExperience Progression;
	TSet<UClass*> Introductions;
	double NoticeLevelUntil = 0;
	FCheckpoint Checkpoint;
	void CheckLanding();
	void CaptureCheckpoint(int32 Index, const struct FVaultLanding& Landing);
	void Retry();
	int32 HitPoints = 100;
	float Energy = 100;
	float RecoveryDelay = 0;
	bool bExhausted = false;
	bool bSprintHeld = false;
	void FixtureDamage();
	void StartCharge();
	void StartBlock();
	void EndBlock();
	void AdvanceCombat(float Delta);
	void CreateSounds();
	void Cue(class USoundBase* Sound, float Pitch = 1);
	UPROPERTY()
	TObjectPtr<USoundBase> Rush;
	UPROPERTY()
	TObjectPtr<USoundBase> Resound;
	UPROPERTY()
	TObjectPtr<USoundBase> Chime;
	UPROPERTY()
	TObjectPtr<USoundBase> Bruise;
	float PowerTime = .48f;
	float Charge = -1;
	bool bGuardHeld = false;
	double GuardUntil = 0;
	double RecoverUntil = 0;
	bool bGuardExpired = false;
	void CheckGuardExpiry();
	bool bPower = false;
	bool bBackhand = false;
	bool bNextBackhand = false;
	float GuardImpact = 0;
	float GuardPose = 0;
	float Windup = 0;
	float ImpactTime = 0;
	float FinishTime = 0;
	void Strike();
	void Contact();
	float Elapsed = -1;
	FString Notice;
	float NoticeTime = 0;
	UPROPERTY()
	TObjectPtr<class UVaultInventory> Inventory;
	IVaultMenu* ActiveMenu = nullptr;
	UPROPERTY()
	TObjectPtr<class UVaultDialogue> Dialogue;
	bool bMovementHeld = false;
	double PortraitEnd = -1;
	TOptional<FTransform> Portrait;
	bool FrameSpeaker(FMinimalViewInfo& View);
	void CreateHands();
	void ToggleDraw();
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Grip;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Reach;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Held;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> HeldShield;
	UPROPERTY()
	TObjectPtr<class UStaticMesh> OpenGlove;
	float Stride = 0;
	float Motion = 0;
	void ChooseIncrease(FKey Key);
	void ToggleInventory();
	void PreviousCategory();
	void NextCategory();
	void Previous();
	void Next();
	void Confirm();
	bool bPaused = false;
	bool bConfirmQuit = false;
	void QuitPaused();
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
