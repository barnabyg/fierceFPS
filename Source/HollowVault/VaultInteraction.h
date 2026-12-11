#pragma once
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VaultInteraction.generated.h"

struct FVaultOffer
{
	FString Label;
	bool bAvailable = false;
};

UINTERFACE()
class UVaultInteraction : public UInterface
{
	GENERATED_BODY()
};

class IVaultInteraction
{
	GENERATED_BODY()
public:
	static IVaultInteraction* Focus(APlayerController& Player);
	virtual FVaultOffer Offer() const = 0;
	virtual void Use(APawn& User) = 0;
};
