#include "VaultSpeaker.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

void AVaultRuna::Dress()
{
	PrimaryActorTick.bCanEverTick = true;
	BodyPose = CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Outfit"));
	BodyPose->SetupAttachment(RootComponent);
	BodyPose->SetRelativeRotation(FRotator(0, -90, 0));
	auto Fit = [](USkinnedMeshComponent& Part, const TCHAR* Name) {
		ConstructorHelpers::FObjectFinder<USkeletalMesh> Asset(
		    *FString::Printf(TEXT("/Game/Runa/%s/%s.%s"), Name, Name, Name));
		Part.SetSkinnedAssetAndUpdate(Asset.Object);
		Part.SetCollisionEnabled(ECollisionEnabled::NoCollision);
	};
	Fit(*BodyPose, TEXT("Outfit"));
	for (const TCHAR* Name : {TEXT("Head"), TEXT("Hands")})
	{
		auto* Part = CreateDefaultSubobject<USkeletalMeshComponent>(Name);
		Part->SetupAttachment(BodyPose);
		Fit(*Part, Name);
		Part->SetLeaderPoseComponent(BodyPose);
	}
}

namespace
{
// Blender's seated mesh faces component +Y. Positive rotation about X lifts the chin.
FQuat Lift(double Degrees)
{
	return FQuat(FVector::ForwardVector, FMath::DegreesToRadians(Degrees));
}

FQuat TurnTowards(double Degrees)
{
	return FQuat(FVector::UpVector, FMath::DegreesToRadians(Degrees));
}

const FRotator RestingFocus(-11, 5, 0);

FRotator FocusOnPlayer(const FVector& Offset, bool Listening)
{
	FRotator Focus = RestingFocus;
	const FRotator Aim = Offset.Rotation();
	const double Near = Listening ? 1. : 1. - FMath::SmoothStep(235., 340., Offset.Size());
	const double Weight = Near * (1. - FMath::SmoothStep(74., 105., FMath::Abs(Aim.Yaw)));
	// The eyes already look up about 10 degrees in the seated bind pose.
	Focus.Pitch = FMath::Lerp(Focus.Pitch, FMath::Clamp(Aim.Pitch - 10., -16., 25.), Weight);
	Focus.Yaw = FMath::Lerp(Focus.Yaw, FMath::Clamp(Aim.Yaw, -61., 61.), Weight);
	return Focus;
}

float Blink(float Time)
{
	// A short close, brief contact and slower release. Leave uneven gaps between blinks.
	const float Phase = FMath::Fmod(Time, 13.7f);
	float Amount = 0;
	for (float Start : {1.2f, 5.9f, 9.1f, 11.35f})
	{
		const float T = Phase - Start;
		Amount += FMath::SmoothStep(0.f, .085f, T) - FMath::SmoothStep(.14f, .3f, T);
	}
	return Amount;
}
} // namespace

void AVaultRuna::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	auto* Player = GetWorld()->GetFirstPlayerController();
	APawn* Hero = Player ? Player->GetPawn() : nullptr;
	const auto* Dialogue = Hero ? Hero->FindComponentByClass<UVaultDialogue>() : nullptr;
	const bool Listening = Dialogue && Dialogue->ActiveSpeaker() == this;
	Attention =
	    FMath::FInterpConstantTo(Attention, Listening ? 1.f : 0.f, DeltaSeconds, Listening ? 2.f : 1.3f);
	const float Alert = FMath::SmoothStep(0.f, 1.f, Attention);

	// Follow the actual viewpoint, including the transition and any off-centre view.
	FRotator Focus = RestingFocus;
	if (Player && Hero)
	{
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		Focus = FocusOnPlayer(GetActorTransform().InverseTransformPosition(Eye) - EyeAnchor, Listening);
	}
	const float Time = GetWorld()->GetTimeSeconds();
	const float Breath = FMath::Sin(Time * UE_HALF_PI);
	const float Shift = FMath::Sin(.73f * Time);
	// Let the eyes lead. The chin follows more slowly, with a slight lift on greeting.
	Gaze = FMath::RInterpTo(Gaze, Focus, DeltaSeconds, 16.f);
	const FRotator Chin(.52 * Focus.Pitch - 5 + 4 * Alert + .8 * Shift, .62 * Focus.Yaw + 2 * Shift,
	                    -3 + 2 * Alert + .7 * Breath);
	Turn = FMath::RInterpTo(Turn, Chin, DeltaSeconds, 6.f);

	// Reset each local joint before adding to its newly posed parent. Both hands
	// inherit the same chest movement, leaving the supported grip and seat intact.
	auto Pose = [this](FName Bone, FQuat Rotation, FVector Offset = FVector::ZeroVector) {
		BodyPose->ResetBoneTransformByName(Bone);
		FTransform Joint = BodyPose->GetBoneTransformByName(Bone, EBoneSpaces::ComponentSpace);
		Joint.AddToTranslation(Offset);
		Joint.SetRotation(Rotation * Joint.GetRotation());
		BodyPose->SetBoneTransformByName(Bone, Joint, EBoneSpaces::ComponentSpace);
	};
	const FQuat Chest = Lift(.76 * Breath - 1.6 * (1 - Alert));
	Pose(TEXT("chest"), Chest, FVector(0, .32 * Breath, .39 * Breath + .75 * Alert));
	const FQuat Head = TurnTowards(Turn.Yaw) * Lift(Turn.Pitch) *
	                   FQuat(FVector::RightVector, FMath::DegreesToRadians(Turn.Roll));
	const FQuat Neck = FQuat::Slerp(Chest, Head, .33);
	Pose(TEXT("neck"), Neck * Chest.Inverse());
	Pose(TEXT("head"), Head * Neck.Inverse());

	// A brief glance down and back, independent of the player's choice of reply.
	const float Phase = FMath::Fmod(Time, 6.7f);
	const float Glance = FMath::SmoothStep(2.f, 2.12f, Phase) - FMath::SmoothStep(2.54f, 2.68f, Phase);
	const double Pitch = FMath::Clamp(Gaze.Pitch - Turn.Pitch - 6 * Glance, -12., 14.);
	const double Yaw = FMath::Clamp(Gaze.Yaw - Turn.Yaw + 4 * Glance, -24., 24.);
	const float Closed = Blink(Time);
	auto Eye = [&](FName Iris, FName Upper, FName Lower, double Convergence) {
		const FQuat Axis = TurnTowards(Turn.Yaw);
		auto Relative = [&](FQuat Q) { return Axis * Q * Axis.Inverse(); };
		Pose(Iris, Relative(TurnTowards(Yaw + Convergence) * Lift(Pitch)));
		Pose(Upper, Relative(Lift(FMath::Lerp(.35 * Pitch - 2., -24., Closed))));
		Pose(Lower, Relative(Lift(13. * Closed)));
	};
	Eye(TEXT("eye_L"), TEXT("upper_L"), TEXT("lower_L"), 1.4);
	Eye(TEXT("eye_R"), TEXT("upper_R"), TEXT("lower_R"), -1.4);
}
