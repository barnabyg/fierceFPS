#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VaultCharacter.generated.h"

UCLASS()
class HOLLOWVAULT_API AVaultCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVaultCharacter();
	void SetupPlayerInputComponent(UInputComponent* Input) override;

private:
	void Interact();
	void Forward(float Value);
	void Right(float Value);
	void Sprint();
	void Walk();
	void Duck();
	void Stand();
};
