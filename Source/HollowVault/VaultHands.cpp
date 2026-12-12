#include "VaultCharacter.h"
#include "VaultInventory.h"
#include "VaultSpeaker.h"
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
	HeldShield = Part(TEXT("HeldShield"), GetRootComponent());
	static ConstructorHelpers::FObjectFinder<UStaticMesh> RightGlove(TEXT("/Game/Supplies/Grip.Grip"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> LeftGlove(TEXT("/Game/Supplies/Reach.Reach"));
	Grip->SetStaticMesh(RightGlove.Object);
	OpenGlove = LeftGlove.Object;
	Reach->SetStaticMesh(OpenGlove);
}

namespace
{
bool Blocked(const UWorld& World, FVector Start, FVector End, const FCollisionQueryParams& Query)
{
	return World.SweepTestByChannel(Start, End, FQuat::Identity, ECC_Visibility,
	                                FCollisionShape::MakeSphere(12), Query);
}

TOptional<FTransform> ChoosePortrait(const AVaultPosedSpeaker& Speaker, const FVector& PortraitViewpoint,
                                     FCollisionQueryParams Query)
{
	Query.AddIgnoredActor(&Speaker);
	const FTransform& Seat = Speaker.GetActorTransform();
	const auto& Frame = Speaker.Presentation();
	const double NearSide = Seat.InverseTransformPosition(PortraitViewpoint).Y > Frame.Lens.Y ? 43. : -43.;
	for (double Side : {0., NearSide, -NearSide})
	{
		const FVector Lens = Seat.TransformPosition(Frame.Lens + FVector(0, Side, 0));
		auto Hidden = [&](const FVector& Point) {
			return Blocked(*Speaker.GetWorld(), Lens, Seat.TransformPosition(Point), Query);
		};
		if (Hidden(Frame.Eyes) || Frame.Details.ContainsByPredicate(Hidden))
			continue;
		FRotator Aim = (Seat.TransformPosition(Frame.Target) - Lens).Rotation();
		Aim.Yaw += Frame.YawOffset;
		return FTransform(Aim, Lens);
	}
	return {};
}
} // namespace

bool AVaultCharacter::FrameSpeaker(FMinimalViewInfo& View)
{
	const auto* Speaker = Cast<AVaultPosedSpeaker>(Dialogue->ActiveSpeaker());
	if (!Speaker)
		return false;

	constexpr double Duration = .38;
	const double Now = GetWorld()->GetTimeSeconds();
	if (PortraitEnd < 0)
	{
		// Choose once, including the fallback to the unmodified gameplay camera.
		FCollisionQueryParams Query(SCENE_QUERY_STAT(SpeakerPortrait), false, this);
		Portrait = ChoosePortrait(*Speaker, View.Location, Query);
		PortraitEnd = Now;
		// Cut straight to the clear angle if a blend would pass through a prop or the hood.
		if (Portrait && !Blocked(*GetWorld(), View.Location, Portrait->GetLocation(), Query))
			PortraitEnd += Duration;
	}
	if (!Portrait)
		return false;
	const float Blend = FMath::SmoothStep(PortraitEnd - Duration, PortraitEnd, Now);
	View.Location = FMath::Lerp(View.Location, Portrait->GetLocation(), Blend);
	View.Rotation = FQuat::Slerp(View.Rotation.Quaternion(), Portrait->GetRotation(), Blend).Rotator();
	View.FOV = FMath::Lerp(View.FOV, Speaker->Presentation().FieldOfView, Blend);
	return true;
}

void AVaultCharacter::CalcCamera(float Delta, FMinimalViewInfo& View)
{
	Super::CalcCamera(Delta, View);
	const float Draw = Inventory->DrawAmount();
	const bool InPortrait = FrameSpeaker(View);
	const bool Visible = !InPortrait && !IsDefeated() && Draw > 0 && Inventory->HeldModel();
	Grip->SetVisibility(Visible, true);
	Reach->SetVisibility(Visible);
	const bool Shield = Visible && Inventory->OffHandModel();
	HeldShield->SetVisibility(Shield);
	if (!Visible)
		return;
	if (Held->GetStaticMesh() != Inventory->HeldModel())
		Held->SetStaticMesh(Inventory->HeldModel());

	const auto Glove = Shield ? Grip->GetStaticMesh() : OpenGlove;
	if (Reach->GetStaticMesh() != Glove)
		Reach->SetStaticMesh(Glove);
	if (Shield && HeldShield->GetStaticMesh() != Inventory->OffHandModel())
		HeldShield->SetStaticMesh(Inventory->OffHandModel());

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
	const float Guard = GuardPose * Scale * (Shield ? .20f : 1.f);
	// Each cut travels through contact to a different exit, then settles back to ready.
	// Charge and the opening of the power cut share the same raised pose.
	const bool bThrust = Item && Item->Gesture == EVaultGesture::Thrust;
	const FVector Raised = bThrust ? FVector(-8, 2, 4) : FVector(6, -4, 11);
	const FRotator RaisedAngle = bThrust ? FRotator(-27, -9, -14) : FRotator(-21, -13, -12);
	FVector Cut = Raised * Windup;
	FRotator Wrist = RaisedAngle * Windup;
	float Balance = Windup;
	if (Elapsed >= 0 && bThrust)
	{
		const float Lead = ImpactTime * .22f;
		const float Prepare = FMath::SmoothStep(0.f, Lead, Elapsed);
		const float Extend = FMath::SmoothStep(Lead, ImpactTime, Elapsed);
		const float Return = 1.f - FMath::SmoothStep(ImpactTime, FinishTime, Elapsed);
		const float ReachAmount = bPower ? 1.22f : 1.f;
		Cut = FMath::Lerp(Raised * FMath::Max(Windup, Prepare), FVector(23, -17, 9) * ReachAmount, Extend) *
		      Return;
		Wrist =
		    (RaisedAngle * (FMath::Max(Windup, Prepare) * (1 - Extend)) + FRotator(-41, -10, -19) * Extend) *
		    Return;
		Balance = -Extend * Return;
	}
	else if (Elapsed >= 0)
	{
		const FVector Start = bPower ? Raised : bBackhand ? FVector(-2, -19, -4) : FVector(-4, 5, 5);
		const FRotator Cock = bPower      ? RaisedAngle
		                      : bBackhand ? FRotator(16, -30, -50)
		                                  : FRotator(-16, 12, 19);
		const FVector Through = bPower      ? FVector(13, -22, -4)
		                        : bBackhand ? FVector(10, -5, 7)
		                                    : FVector(11, -20, 5);
		const FRotator Edge = bPower      ? FRotator(45, -14, -43)
		                      : bBackhand ? FRotator(-12, 16, 25)
		                                  : FRotator(22, -34, -47);
		const FVector Exit = bPower      ? FVector(6, -29, -10)
		                     : bBackhand ? FVector(4, 7, 11)
		                                 : FVector(4, -31, 0);
		const FRotator End = bPower      ? FRotator(58, -28, -58)
		                     : bBackhand ? FRotator(-22, 32, 47)
		                                 : FRotator(30, -47, -67);
		const float Lead = ImpactTime * (bPower ? .16f : .31f);
		const float Follow = ImpactTime + (bPower ? .095f : .07f);
		const float Prepare = FMath::SmoothStep(0.f, Lead, Elapsed);
		const float Hit = FMath::SmoothStep(Lead, ImpactTime, Elapsed);
		const float Carry = FMath::SmoothStep(ImpactTime, Follow, Elapsed);
		const float Return = 1 - FMath::SmoothStep(Follow, FinishTime, Elapsed);
		const float A = Prepare * (1 - Hit) * Return, B = Hit * (1 - Carry) * Return, C = Carry * Return;
		Cut = Cut * (1 - Prepare) + Start * A + Through * B + Exit * C;
		Wrist = Wrist * (1 - Prepare) + Cock * A + Edge * B + End * C;
		Balance = A - B - C;
	}
	const float Recoil = FMath::Sin(PI * (1 - GuardImpact)) * GuardImpact * Scale;
	RightPos += FVector(4, -14, 8) * Guard + Cut * Scale + FVector(-9, 4, -4) * Recoil;
	RightRot += FRotator(26, 0, -76) * Guard + Wrist * Scale + FRotator(-17, 7, 19) * Recoil;
	Grip->SetWorldTransform(FTransform(RightRot, RightPos) * Eye);
	FVector LeftPos(41, -24 + 4 * Arc - Sway, -23 - 26 * (1 - T) + .32 * Breath - .56 * Lift);
	LeftPos += FVector(3, 6, 8) * Guard + FVector(3, 2, 4) * Balance * Scale + FVector(-4, -2, -2) * Recoil;
	const FRotator LeftRot = FRotator(7 + 12 * Arc - Lift, 16 - Sway, -32 + 9 * Arc) +
	                         FRotator(10, -7, 14) * (Balance * Scale) + FRotator(8, 0, 13) * Guard;
	if (Shield)
	{
		// Carry the rim below the bridge sightline until the player raises the shield.
		LeftPos += FVector(0, -5, -16) * (1 - GuardPose);
		LeftPos += FVector(3, -3, -4) + FVector(6, 8, 18) * GuardPose + FVector(-13, -4, -7) * Recoil;
		const FRotator Tilt =
		    FRotator(-58, -49, -16) + FRotator(-25, 36, 10) * GuardPose + FRotator(14, -19, 22) * Recoil;
		const FQuat Face = Tilt.Quaternion() * FQuat(FVector::UpVector, FMath::DegreesToRadians(72.f));
		const FVector Handle = LeftPos + FVector(6, -1, 0);
		HeldShield->SetWorldTransform(FTransform(Face, Handle, FVector(.92f)) * Eye);
		const FVector HandleAxis = Face.RotateVector(FVector::RightVector);
		const FQuat Fist = FRotationMatrix::MakeFromZX(HandleAxis, FVector::ForwardVector).ToQuat();
		Reach->SetWorldTransform(FTransform(Fist, Handle, FVector(1, -1, 1)) * Eye);
	}
	else
		Reach->SetWorldTransform(FTransform(LeftRot, LeftPos) * Eye);
}
