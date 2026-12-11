#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VaultInventory.h"
#include "VaultCharacter.generated.h"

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
	void AwardExperience(FName Source, int32 Amount);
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
	void RememberSeal(class AVaultKeeper& Keeper, FVector ReturnPoint);
	bool CanRetry() const
	{
		return IsDefeated() && Encounter.IsValid();
	}
	bool IsExhausted() const
	{
		return bExhausted;
	}
	bool Heal(int32 Amount);
	void BeginPlay() override;
	void CalcCamera(float Delta, FMinimalViewInfo& View) override;
	void SetupPlayerInputComponent(UInputComponent* Input) override;

	// Menu owners must outlive the open menu. The departure gate lasts for the level.
	bool OpenMenu(IVaultMenu& Menu);
	void CloseMenu();
	bool HasMenu() const
	{
		return bPaused || ActiveMenu != nullptr;
	}
	FVaultPage MenuPage() const;

private:
	FVaultExperience Progression, SavedProgression;
	double NoticeLevelUntil = 0;
	TWeakObjectPtr<AVaultKeeper> Encounter;
	FVaultPackSnapshot SavedPack;
	TArray<TWeakObjectPtr<class AVaultPickup>> Available;
	FVector Seal;
	int32 SavedHealth = 0;
	float SavedEnergy = 0, SavedDelay = 0;
	bool bSavedExhaustion = false;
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
	static constexpr float PowerTime = .48f;
	float Charge = -1;
	bool bBlocking = false;
	bool bPower = false;
	bool bBackhand = false;
	bool bNextBackhand = false;
	float GuardImpact = 0;
	float GuardPose = 0;
	float Windup = 0;
	float ImpactTime() const
	{
		return bPower ? .25f : .16f;
	}
	float FinishTime() const
	{
		return bPower ? .68f : .44f;
	}
	void Strike();
	void Contact();
	float Elapsed = -1;
	FString Notice;
	float NoticeTime = 0;
	UPROPERTY()
	TObjectPtr<class UVaultInventory> Inventory;
	IVaultMenu* ActiveMenu = nullptr;
	void CreateHands();
	void ToggleDraw();
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Grip;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Reach;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Held;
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
