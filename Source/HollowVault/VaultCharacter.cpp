#include "VaultCharacter.h"
#include "VaultInteraction.h"
#include "Kismet/KismetSystemLibrary.h"
#include "VaultInventory.h"
#include "VaultKeeper.h"
#include "VaultPickup.h"
#include "EngineUtils.h"
#include "VaultSpeaker.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AVaultCharacter::AVaultCharacter()
{
	CreateDefaultSubobject<UVaultDialogue>(TEXT("Dialogue"));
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
	if (FParse::Param(FCommandLine::Get(), TEXT("ResourceRoom")))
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
	if (FParse::Param(FCommandLine::Get(), TEXT("CombatRoom")))
		Inventory->Collect({TEXT("Fixture.Sun"), TEXT("Sword"), 1});
	if (FParse::Param(FCommandLine::Get(), TEXT("ResourceRoom")))
		Inventory->Collect({TEXT("Fixture.Tonics"), TEXT("Potion"), 2});
}
FString FVaultExperience::Description() const
{
	const FString Points =
	    Level() == Cap ? TEXT("XP capped") : FString::Printf(TEXT("%d / %d XP"), XP % Threshold, Threshold);
	return FString::Printf(TEXT("Level %d    %s    %d %s"), Level(), *Points, Pending,
	                       Pending == 1 ? TEXT("choice") : TEXT("choices"));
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
	           ? FString::Printf(TEXT("Level %d reached    /    Tab to choose an increase"),
	                             Progression.Level())
	           : FString();
}
bool AVaultCharacter::Heal(int32 Amount)
{
	if (Amount <= 0 || IsDefeated() || HitPoints >= Progression.MaxHealth)
		return false;
	HitPoints += FMath::Min(Amount, Progression.MaxHealth - HitPoints);
	return true;
}
void AVaultCharacter::FixtureDamage()
{
	if (!HasMenu())
		Hurt(30);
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
void AVaultCharacter::RememberSeal(AVaultKeeper& Keeper, FVector ReturnPoint)
{
	if (Encounter.IsValid())
		return;
	// The entrance and solved seal stay open permanently.
	Encounter = &Keeper;
	Seal = ReturnPoint;
	SavedPack = Inventory->Snapshot();
	SavedProgression = Progression;
	for (TActorIterator<AVaultPickup> Pickup(GetWorld()); Pickup; ++Pickup)
		if (!Pickup->IsHidden())
			Available.Add(*Pickup);
	SavedHealth = HitPoints;
	SavedEnergy = Energy;
	SavedDelay = RecoveryDelay;
	bSavedExhaustion = bExhausted;
	Notice = Inventory->Has(TEXT("Sword"))
	             ? TEXT("Checkpoint   /   The seal       R   Draw or stow")
	             : TEXT("Checkpoint   /   The seal       Find Sunbrand on the camp table");
	NoticeTime = 4;
}
void AVaultCharacter::Retry()
{
	Encounter->ResetEncounter();
	SetActorLocationAndRotation(Seal, FRotator::ZeroRotator, false, nullptr, ETeleportType::TeleportPhysics);
	GetController()->SetControlRotation(FRotator::ZeroRotator);
	GetController()->SetIgnoreLookInput(false);
	Inventory->Restore(SavedPack);
	Progression = SavedProgression;
	NoticeLevelUntil = 0;
	for (auto Pickup : Available)
		if (Pickup.IsValid())
			Pickup->SetTaken(false);
	HitPoints = SavedHealth;
	Energy = SavedEnergy;
	RecoveryDelay = SavedDelay;
	bExhausted = bSavedExhaustion;
	Walk();
	Stand();
	ConsumeMovementInputVector();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	Notice = TEXT("Checkpoint restored");
	NoticeTime = 1.5f;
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
		Progression.MaxHealth += 10;
	else
		Progression.MaxStamina += 10;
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
	Page.Title = TEXT("Paused");
	Page.Body = Inventory->Has(TEXT("Namesake"))
	                ? TEXT("Carry the Namesake through the outer gate beside the shrine.")
	                : TEXT("Bring the Namesake home. Runa and her supplies are by the campfire. Beyond the "
	                       "mural, the keeper guards the treasury.");
	Page.Rows = {TEXT("WASD   Walk       Mouse   Look       E   Use"),
	             TEXT("Shift   Sprint       Ctrl   Crouch       Space   Jump"),
	             TEXT("Tab   Pack       Up / Down   Choose       E   Use item"),
	             TEXT("R   Draw or stow Sunbrand from the camp table"),
	             TEXT("Left click   Strike       Hold and release   Power strike"),
	             TEXT("Hold right mouse   Block from any direction")};
	Page.Selected = INDEX_NONE;
	Page.Help = TEXT("Esc   Resume       Q   Quit and lose this run");
	return Page;
}
void AVaultCharacter::QuitPaused()
{
	if (bPaused)
		UKismetSystemLibrary::QuitGame(this, Cast<APlayerController>(GetController()), EQuitPreference::Quit,
		                               false);
}
void AVaultCharacter::Cancel()
{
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
			Target->Use(*this);
	}
}
