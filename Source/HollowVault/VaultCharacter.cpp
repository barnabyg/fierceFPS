#include "VaultCharacter.h"
#include "VaultInteraction.h"
#include "VaultInventory.h"
#include "VaultSpeaker.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AVaultCharacter::AVaultCharacter()
{
	CreateDefaultSubobject<UVaultDialogue>(TEXT("Dialogue"));
	Inventory = CreateDefaultSubobject<UVaultInventory>(TEXT("Inventory"));
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->MaxWalkSpeedCrouched = 120;
	Walk();
}

void AVaultCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
	Super::SetupPlayerInputComponent(Input);
	Input->BindAction("Inventory", IE_Pressed, this, &AVaultCharacter::ToggleInventory);
	Input->BindAction("Previous", IE_Pressed, this, &AVaultCharacter::Previous);
	Input->BindAction("Next", IE_Pressed, this, &AVaultCharacter::Next);
	Input->BindAction("Confirm", IE_Pressed, this, &AVaultCharacter::Confirm);
	Input->BindAction("Dismiss", IE_Pressed, this, &AVaultCharacter::Cancel);
	Input->BindAction("Interact", IE_Pressed, this, &AVaultCharacter::Interact);
	Input->BindAxis("Forward", this, &AVaultCharacter::Forward);
	Input->BindAxis("Right", this, &AVaultCharacter::Right);
	Input->BindAxis("Turn", static_cast<APawn*>(this), &APawn::AddControllerYawInput);
	Input->BindAxis("Look", static_cast<APawn*>(this), &APawn::AddControllerPitchInput);
	Input->BindAction("Jump", IE_Pressed, this, &AVaultCharacter::StartJump);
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
	if (!HasMenu())
		GetCharacterMovement()->MaxWalkSpeed = 550;
}
void AVaultCharacter::Walk()
{
	GetCharacterMovement()->MaxWalkSpeed = 280;
}
void AVaultCharacter::Duck()
{
	if (!HasMenu())
		Crouch();
}
void AVaultCharacter::Stand()
{
	UnCrouch();
}
bool AVaultCharacter::OpenMenu(IVaultMenu& Menu)
{
	if (HasMenu() || !GetController())
		return false;
	ActiveMenu = &Menu;
	GetController()->SetIgnoreMoveInput(true);
	GetController()->SetIgnoreLookInput(true);
	StopJumping();
	ConsumeMovementInputVector();
	return true;
}
void AVaultCharacter::CloseMenu()
{
	if (!HasMenu())
		return;
	ActiveMenu = nullptr;
	if (auto* OwnerController = GetController())
	{
		OwnerController->SetIgnoreMoveInput(false);
		OwnerController->SetIgnoreLookInput(false);
	}
}
void AVaultCharacter::ToggleInventory()
{
	if (ActiveMenu == Inventory.Get())
		Inventory->Cancel();
	else
		OpenMenu(*Inventory);
}
void AVaultCharacter::Previous()
{
	if (ActiveMenu)
		ActiveMenu->Select(-1);
}
void AVaultCharacter::Next()
{
	if (ActiveMenu)
		ActiveMenu->Select(1);
}
void AVaultCharacter::Confirm()
{
	if (ActiveMenu)
		ActiveMenu->Confirm();
}
void AVaultCharacter::Cancel()
{
	if (ActiveMenu)
		ActiveMenu->Cancel();
}
void AVaultCharacter::StartJump()
{
	if (!HasMenu())
		Jump();
}
void AVaultCharacter::Interact()
{
	if (HasMenu())
	{
		Confirm();
		return;
	}
	if (auto* Player = Cast<APlayerController>(GetController()))
	{
		auto* Target = IVaultInteraction::Focus(*Player);
		if (Target && Target->Offer().bAvailable)
			Target->Use(*this);
	}
}
