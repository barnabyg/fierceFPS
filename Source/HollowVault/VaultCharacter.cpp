#include "VaultCharacter.h"
#include "VaultInteraction.h"
#include "Kismet/KismetSystemLibrary.h"
#include "VaultInventory.h"
#include "VaultSpeaker.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AVaultCharacter::AVaultCharacter()
{
	Dialogue = CreateDefaultSubobject<UVaultDialogue>(TEXT("Dialogue"));
	CreateHands();
	CreateSounds();
	Inventory = CreateDefaultSubobject<UVaultInventory>(TEXT("Inventory"));
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->MaxWalkSpeedCrouched = 120;
	Walk();
}

void AVaultCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
	Super::SetupPlayerInputComponent(Input);
	if (FParse::Param(FCommandLine::Get(), TEXT("ResourceRoom")) ||
	    FParse::Param(FCommandLine::Get(), TEXT("InteractionRoom")))
		Input->BindKey(EKeys::H, IE_Pressed, this, &AVaultCharacter::FixtureDamage);
	Input->BindAction("Primary", IE_Pressed, this, &AVaultCharacter::StartCharge);
	Input->BindAction("Secondary", IE_Pressed, this, &AVaultCharacter::StartBlock);
	Input->BindAction("Secondary", IE_Released, this, &AVaultCharacter::EndBlock).bExecuteWhenPaused = true;
	Input->BindAction("Primary", IE_Released, this, &AVaultCharacter::Strike);
	Input->BindAction("Draw", IE_Pressed, this, &AVaultCharacter::ToggleDraw);
	Input->BindAction("Inventory", IE_Pressed, this, &AVaultCharacter::ToggleInventory);
	Input->BindKey(EKeys::One, IE_Pressed, this, &AVaultCharacter::ChooseIncrease);
	Input->BindKey(EKeys::Two, IE_Pressed, this, &AVaultCharacter::ChooseIncrease);
	Input->BindKey(EKeys::Left, IE_Pressed, this, &AVaultCharacter::PreviousCategory);
	Input->BindKey(EKeys::Right, IE_Pressed, this, &AVaultCharacter::NextCategory);
	Input->BindAction("Previous", IE_Pressed, this, &AVaultCharacter::Previous);
	Input->BindAction("Next", IE_Pressed, this, &AVaultCharacter::Next);
	Input->BindAction("Confirm", IE_Pressed, this, &AVaultCharacter::Confirm);
	Input->BindAction("Dismiss", IE_Pressed, this, &AVaultCharacter::Cancel).bExecuteWhenPaused = true;
	Input->BindKey(EKeys::Q, IE_Pressed, this, &AVaultCharacter::QuitPaused).bExecuteWhenPaused = true;
	Input->BindAction("Interact", IE_Pressed, this, &AVaultCharacter::Interact);
	Input->BindAxis("Forward", this, &AVaultCharacter::Forward);
	Input->BindAxis("Right", this, &AVaultCharacter::Right);
	Input->BindAxis("Turn", static_cast<APawn*>(this), &APawn::AddControllerYawInput);
	Input->BindAxis("Look", static_cast<APawn*>(this), &APawn::AddControllerPitchInput);
	Input->BindAction("Jump", IE_Pressed, this, &AVaultCharacter::StartJump);
	Input->BindAction("Jump", IE_Released, static_cast<ACharacter*>(this), &ACharacter::StopJumping);
	Input->BindAction("Sprint", IE_Pressed, this, &AVaultCharacter::Sprint);
	Input->BindAction("Sprint", IE_Released, this, &AVaultCharacter::Walk).bExecuteWhenPaused = true;
	Input->BindAction("Crouch", IE_Pressed, this, &AVaultCharacter::Duck);
	Input->BindAction("Crouch", IE_Released, this, &AVaultCharacter::Stand).bExecuteWhenPaused = true;
}

void AVaultCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (FParse::Param(FCommandLine::Get(), TEXT("ChapelRoom")))
		Inventory->Collect({TEXT("Fixture.Sunbrand"), TEXT("Sword"), 1});
	if (FParse::Param(FCommandLine::Get(), TEXT("ResourceRoom")))
		Inventory->Collect({TEXT("Fixture.Tonics"), TEXT("Potion"), 2});
}
FString FVaultExperience::Description() const
{
	const FString Points =
	    Level() == Cap ? TEXT("XP capped") : FString::Printf(TEXT("%d / %d XP"), XP % Threshold, Threshold);
	return FString::Printf(TEXT("Level %d    %s"), Level(), *Points);
}
void AVaultCharacter::AwardExperience(FName Source, int32 Amount)
{
	if (Amount <= 0 || Source.IsNone() || Progression.Awards.Contains(Source))
		return;
	Progression.Awards.Add(Source);
	const int32 Before = Progression.Level();
	const int32 Remaining = (FVaultExperience::Cap - 1) * FVaultExperience::Threshold - Progression.XP;
	Progression.XP += FMath::Min(Amount, Remaining);
	if (Progression.Level() > Before)
	{
		Progression.Pending += Progression.Level() - Before;
		NoticeLevelUntil = GetWorld()->GetTimeSeconds() + 3;
	}
}
FString AVaultCharacter::LevelNotice() const
{
	return GetWorld()->GetTimeSeconds() < NoticeLevelUntil
	           ? FString::Printf(TEXT("Level %d reached"), Progression.Level())
	           : FString();
}
bool AVaultCharacter::Heal(int32 Amount)
{
	if (Amount <= 0 || IsDefeated() || HitPoints >= Progression.MaxHealth)
		return false;
	HitPoints += FMath::Min(Amount, Progression.MaxHealth - HitPoints);
	return true;
}
bool AVaultCharacter::RestoreStamina(int32 Amount)
{
	if (Amount <= 0 || IsDefeated() || Energy >= Progression.MaxStamina)
		return false;
	Energy = FMath::Min(Energy + Amount, static_cast<float>(Progression.MaxStamina));
	if (Energy >= 30)
		bExhausted = false;
	return true;
}
void AVaultCharacter::FixtureDamage()
{
	if (!HasMenu())
		ReceiveImpact(30);
}
void AVaultCharacter::Hurt(int32 Amount)
{
	if (Amount <= 0 || IsDefeated())
		return;
	HitPoints = FMath::Max(0, HitPoints - Amount);
	if (IsDefeated())
	{
		CancelCombat();
		CloseMenu();
		StopJumping();
		GetCharacterMovement()->DisableMovement();
		if (CanRetry())
			GetController()->SetIgnoreLookInput(true);
	}
}
void AVaultCharacter::Forward(float Value)
{
	AddMovementInput(GetActorForwardVector(), Value);
}
void AVaultCharacter::Right(float Value)
{
	AddMovementInput(GetActorRightVector(), Value);
}
bool AVaultCharacter::TrySpendStamina(float Cost)
{
	if (IsDefeated() || !FMath::IsFinite(Cost) || Cost <= 0 || Cost > Energy)
		return false;
	Energy -= Cost;
	RecoveryDelay = .65f;
	if (Energy <= 0)
		bExhausted = true;
	return true;
}
void AVaultCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// Movement ticks before the character. Resume next frame so the first
	// view after dismissal still has the original jump or crouch height.
	if (bMovementHeld && !IsMenuOpen(*Dialogue))
	{
		GetCharacterMovement()->SetComponentTickEnabled(true);
		bMovementHeld = false;
	}
	if (IsDefeated())
		return;
	AdvanceCombat(DeltaSeconds);
	auto* Movement = GetCharacterMovement();
	const bool Running = bSprintHeld && !HasMenu() && !bIsCrouched && !bExhausted;
	if (Running && Movement->IsMovingOnGround() && GetVelocity().SizeSquared2D() > 1 &&
	    !Movement->GetCurrentAcceleration().IsNearlyZero())
	{
		TrySpendStamina(FMath::Min(Energy, 40.f * DeltaSeconds));
	}
	else
	{
		const float Rest = FMath::Max(0.f, DeltaSeconds - RecoveryDelay);
		RecoveryDelay = FMath::Max(0.f, RecoveryDelay - DeltaSeconds);
		Energy = FMath::Min(static_cast<float>(Progression.MaxStamina), Energy + 25.f * Rest);
		if (Energy >= 30)
			bExhausted = false;
	}
	Movement->MaxWalkSpeed = Running && !bExhausted ? 550 : 280;
	CheckLanding();
}
void AVaultCharacter::Sprint()
{
	bSprintHeld = !HasMenu() && !IsDefeated();
}
void AVaultCharacter::Walk()
{
	bSprintHeld = false;
	GetCharacterMovement()->MaxWalkSpeed = 280;
}
void AVaultCharacter::Duck()
{
	if (!HasMenu() && !IsDefeated())
		Crouch();
}
void AVaultCharacter::Stand()
{
	UnCrouch();
}
bool AVaultCharacter::OpenMenu(IVaultMenu& Menu)
{
	if (IsDefeated() || HasMenu() || !GetController())
		return false;
	CancelCombat();
	ActiveMenu = &Menu;
	Walk();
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
	PortraitEnd = -1;
	if (auto* OwnerController = GetController())
	{
		OwnerController->SetIgnoreMoveInput(false);
		OwnerController->SetIgnoreLookInput(false);
	}
}
void AVaultCharacter::ToggleDraw()
{
	if (!HasMenu() && !IsDefeated())
	{
		CancelCombat();
		Inventory->ToggleDraw();
	}
}
void AVaultCharacter::ChooseIncrease(FKey Key)
{
	if (ActiveMenu != Inventory.Get() || Inventory->IsReading() || Progression.Pending <= 0)
		return;
	if (Key == EKeys::One)
	{
		Progression.MaxHealth += 10;
		Heal(Progression.MaxHealth);
	}
	else
	{
		Progression.MaxStamina += 10;
		RestoreStamina(Progression.MaxStamina);
	}
	--Progression.Pending;
}
void AVaultCharacter::ToggleInventory()
{
	if (ActiveMenu == Inventory.Get())
		Inventory->Cancel();
	else
		OpenMenu(*Inventory);
}
void AVaultCharacter::PreviousCategory()
{
	if (ActiveMenu == Inventory.Get())
		Inventory->ChangeCategory(-1);
}
void AVaultCharacter::NextCategory()
{
	if (ActiveMenu == Inventory.Get())
		Inventory->ChangeCategory(1);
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
	if (CanRetry())
		Retry();
	else if (ActiveMenu)
		ActiveMenu->Confirm();
}
FVaultPage AVaultCharacter::MenuPage() const
{
	if (!bPaused)
		return ActiveMenu ? ActiveMenu->Page() : FVaultPage{};
	FVaultPage Page;
	if (bConfirmQuit)
	{
		Page.Kind = EVaultPage::Notice;
		Page.Title = TEXT("Leave the vault?");
		Page.Body = TEXT("Quitting ends this run. Your gear, progress and checkpoint will be lost.");
		Page.Help = {{TEXT("Esc"), TEXT("Back to pause")}, {TEXT("Q"), TEXT("Quit game")}};
		return Page;
	}
	Page.Kind = EVaultPage::Pause;
	Page.Title = TEXT("Paused");
	Page.Body =
	    Inventory->Has(TEXT("Namesake"))
	        ? TEXT("Return the Namesake at the well in Hollowmere. The double gate by the shrine leads home.")
	        : TEXT("From Hollowmere, follow the road down to Runa's fire for supplies. "
	               "Find the Namesake beyond the mural and the keeper.");
	Page.Exploration = {{TEXT("WASD"), TEXT("Walk")},         {TEXT("Mouse"), TEXT("Look")},
	                    {TEXT("Left Shift"), TEXT("Sprint")}, {TEXT("Left Ctrl"), TEXT("Crouch")},
	                    {TEXT("Space"), TEXT("Jump")},        {TEXT("E"), TEXT("Interact")},
	                    {TEXT("Tab"), TEXT("Open pack")}};
	Page.Combat = {{TEXT("R"), TEXT("Draw or stow weapon")},
	               {TEXT("Left click"), TEXT("Strike")},
	               {TEXT("Hold left, release"), TEXT("Power strike")},
	               {TEXT("Right click"), TEXT("Block just before impact")}};
	Page.Help = {{TEXT("Esc"), TEXT("Resume")}, {TEXT("Q"), TEXT("Quit game")}};
	return Page;
}
void AVaultCharacter::QuitPaused()
{
	if (!bPaused)
		return;
	if (bConfirmQuit)
		UKismetSystemLibrary::QuitGame(this, Cast<APlayerController>(GetController()), EQuitPreference::Quit,
		                               false);
	else
		bConfirmQuit = true;
}
void AVaultCharacter::Cancel()
{
	if (bConfirmQuit)
	{
		bConfirmQuit = false;
		return;
	}
	if (ActiveMenu)
	{
		ActiveMenu->Cancel();
		return;
	}
	auto* Player = Cast<APlayerController>(GetController());
	if (!IsDefeated() && Player && Player->SetPause(!bPaused))
	{
		bPaused = !bPaused;
		// A mouse release while paused must not leave a charged strike armed.
		Charge = -1;
		StopJumping();
	}
}
void AVaultCharacter::StartJump()
{
	if (!HasMenu() && !IsDefeated())
		Jump();
}
void AVaultCharacter::Interact()
{
	if (IsDefeated())
		return;
	if (HasMenu())
	{
		Confirm();
		return;
	}
	if (auto* Player = Cast<APlayerController>(GetController()))
	{
		auto* Target = IVaultInteraction::Focus(*Player);
		if (Target && Target->Offer().bAvailable)
		{
			Target->Use(*this);
			if (Cast<AVaultPosedSpeaker>(Dialogue->ActiveSpeaker()))
			{
				// Stop coasting on foot. In midair retain velocity for the rest
				// of the jump. Crouch releases take effect when movement resumes.
				auto* Movement = GetCharacterMovement();
				if (Movement->IsMovingOnGround())
					Movement->StopMovementImmediately();
				Movement->SetComponentTickEnabled(false);
				bMovementHeld = true;
			}
		}
	}
}
