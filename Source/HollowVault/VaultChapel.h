#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultChapel.generated.h"

UCLASS()
class AVaultRootShrine : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultRootShrine();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
};
