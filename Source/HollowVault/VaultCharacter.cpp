#include "VaultCharacter.h"
#include "VaultInteraction.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AVaultCharacter::AVaultCharacter()
{
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->MaxWalkSpeedCrouched = 120;
	Walk();
}

void AVaultCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
	Super::SetupPlayerInputComponent(Input);
	Input->BindAction("Interact", IE_Pressed, this, &AVaultCharacter::Interact);
	Input->BindAxis("Forward", this, &AVaultCharacter::Forward);
	Input->BindAxis("Right", this, &AVaultCharacter::Right);
	Input->BindAxis("Turn", static_cast<APawn*>(this), &APawn::AddControllerYawInput);
	Input->BindAxis("Look", static_cast<APawn*>(this), &APawn::AddControllerPitchInput);
	Input->BindAction("Jump", IE_Pressed, static_cast<ACharacter*>(this), &ACharacter::Jump);
	Input->BindAction("Jump", IE_Released, static_cast<ACharacter*>(this), &ACharacter::StopJumping);
	Input->BindAction("Sprint", IE_Pressed, this, &AVaultCharacter::Sprint);
	Input->BindAction("Sprint", IE_Released, this, &AVaultCharacter::Walk);
	Input->BindAction("Crouch", IE_Pressed, this, &AVaultCharacter::Duck);
	Input->BindAction("Crouch", IE_Released, this, &AVaultCharacter::Stand);
}

void AVaultCharacter::Forward(float Value)
{
	AddMovementInput(GetActorForwardVector(), Value);
}
void AVaultCharacter::Right(float Value)
{
	AddMovementInput(GetActorRightVector(), Value);
}
void AVaultCharacter::Sprint()
{
	GetCharacterMovement()->MaxWalkSpeed = 550;
}
void AVaultCharacter::Walk()
{
	GetCharacterMovement()->MaxWalkSpeed = 280;
}
void AVaultCharacter::Duck()
{
	Crouch();
}
void AVaultCharacter::Stand()
{
	UnCrouch();
}
void AVaultCharacter::Interact()
{
	if (auto* Player = Cast<APlayerController>(GetController()))
	{
		auto* Target = IVaultInteraction::Focus(*Player);
		if (Target && Target->Offer().bAvailable)
			Target->Use(*this);
	}
}
