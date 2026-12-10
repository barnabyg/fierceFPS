#include "VaultCharacter.h"
#include "VaultInventory.h"
#include "Camera/CameraTypes.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

void AVaultCharacter::CreateHands()
{
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetGenerateOverlapEvents(false);
		Mesh->SetCanEverAffectNavigation(false);
		Mesh->SetOnlyOwnerSee(true);
		Mesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
		Mesh->SetVisibility(false);
		return Mesh;
	};
	Grip = Part(TEXT("Grip"), GetRootComponent());
	Reach = Part(TEXT("Reach"), GetRootComponent());
	Held = Part(TEXT("Held"), Grip);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> RightGlove(TEXT("/Game/Supplies/Grip.Grip"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> LeftGlove(TEXT("/Game/Supplies/Reach.Reach"));
	Grip->SetStaticMesh(RightGlove.Object);
	Reach->SetStaticMesh(LeftGlove.Object);
}

void AVaultCharacter::CalcCamera(float Delta, FMinimalViewInfo& View)
{
	Super::CalcCamera(Delta, View);
	const float Draw = Inventory->DrawAmount();
	const bool Visible = !IsDefeated() && Draw > 0 && Inventory->HeldModel();
	Grip->SetVisibility(Visible, true);
	Reach->SetVisibility(Visible);
	if (!Visible)
		return;
	if (Held->GetStaticMesh() != Inventory->HeldModel())
		Held->SetStaticMesh(Inventory->HeldModel());

	// Compress only the first-person depth into the capsule, keeping world FOV and aim unchanged.
	View.bUseFirstPersonParameters = true;
	View.FirstPersonFOV = 90;
	View.FirstPersonScale = .16f;
	View.PerspectiveNearClipPlane = 1;
	const FTransform Eye(View.Rotation, View.Location);
	const float Speed = GetVelocity().Size2D();
	Motion = FMath::FInterpTo(Motion, FMath::Min(Speed / 280.f, 1.5f), Delta, 9);
	Stride += Delta * (4 + Motion * 3);
	const float Sway = FMath::Sin(Stride) * Motion;
	const float Lift = FMath::Sin(2 * Stride) * Motion;
	const float Breath = FMath::Sin(GetWorld()->GetTimeSeconds() * 1.9f);
	// Both directions sample the same arc so a second press reverses in place.
	const float T = FMath::SmoothStep(0.f, 1.f, Draw);
	const float Arc = 4 * T * (1 - T);
	FVector RightPos(43 + 2 * Arc, 26 + 8 * Arc + Sway, -17 - 65 * (1 - T) + .35 * Breath + .65 * Lift);
	FRotator RightRot(-43 - 60 * (1 - T) + Lift, -2 + 12 * Arc + Sway, 20 + 22 * Arc + Breath);
	const auto* Item = Inventory->ReadyItem();
	const float Scale = Item ? Item->GestureScale : 1;
	const float Guard = GuardPose * Scale;
	const float Pull = Windup * Scale;
	float Sweep = 0;
	if (Elapsed >= 0)
	{
		const float Phase = Elapsed < ImpactTime()
		                        ? Elapsed / ImpactTime()
		                        : 1 - (Elapsed - ImpactTime()) / (FinishTime() - ImpactTime());
		Sweep = FMath::SmoothStep(0.f, 1.f, Phase) * Scale;
	}
	RightPos +=
	    FVector(4, -14, 8) * Guard + FVector(-3, 4, 11) * Pull + FVector(9, bPower ? -39 : -30, 5) * Sweep;
	RightRot += FRotator(26, 0, -76) * Guard + FRotator(-28, 12, 25) * Pull +
	            FRotator(bPower ? 36 : 21, -32, -53) * Sweep;
	Grip->SetWorldTransform(FTransform(RightRot, RightPos) * Eye);
	FVector LeftPos(41, -24 + 4 * Arc - Sway, -23 - 26 * (1 - T) + .32 * Breath - .56 * Lift);
	LeftPos += FVector(3, 6, 8) * Guard + FVector(-1, -2, 3) * Pull + FVector(0, -2, -3) * Sweep;
	const FRotator LeftRot(7 + 12 * Arc - Lift, 16 - Sway, -32 + 9 * Arc);
	Reach->SetWorldTransform(FTransform(LeftRot, LeftPos) * Eye);
}
