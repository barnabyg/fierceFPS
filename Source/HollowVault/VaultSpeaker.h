#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultSpeaker.generated.h"

USTRUCT(BlueprintType)
struct FVaultReply
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FString Label;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName Next;
};

USTRUCT(BlueprintType)
struct FVaultLine
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation", meta = (MultiLine = true))
	FString Text;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	TArray<FVaultReply> Replies;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName Discovery = NAME_None;
};

USTRUCT(BlueprintType)
struct FVaultConversation
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FString Speaker;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	TMap<FName, FVaultLine> Lines;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName RevisitAfter = NAME_None;
	// When discovered, open on the line with this key ahead of the usual revisit.
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName OutcomeGreeting = NAME_None;
};

class AVaultSpeaker;

UCLASS()
class UVaultDialogue : public UActorComponent, public IVaultMenu
{
	GENERATED_BODY()
public:
	void BeginConversation(AVaultSpeaker& Speaker);
	AVaultSpeaker* ActiveSpeaker() const;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;

private:
	TWeakObjectPtr<AVaultSpeaker> Participant;
	FVaultConversation Conversation;
	FName Current;
	int32 Selected = 0;
};

UCLASS(Abstract, Blueprintable)
class AVaultSpeaker : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultSpeaker();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FVaultConversation Conversation;
};

UCLASS()
class AVaultSeatedSpeaker : public AVaultSpeaker
{
	GENERATED_BODY()
public:
	AVaultSeatedSpeaker();
	void SetUpMara();
	void DressBellTender();
	void DressFerryman();
	void Tick(float DeltaSeconds) override;

private:
	UPROPERTY()
	TObjectPtr<USceneComponent> Chest;
	UPROPERTY()
	TObjectPtr<USceneComponent> Neck;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> MantleMesh;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> HeadMesh;
};

UCLASS()
class AVaultRuna : public AVaultSpeaker
{
	GENERATED_BODY()
public:
	AVaultRuna();
	inline static const FVector EyeAnchor{20, 0, 112};
	void Tick(float DeltaSeconds) override;

private:
	void Dress();
	float Attention = 0;
	FRotator Gaze = FRotator::ZeroRotator;
	FRotator Turn = FRotator::ZeroRotator;
	UPROPERTY()
	TObjectPtr<class UPoseableMeshComponent> BodyPose;
};
