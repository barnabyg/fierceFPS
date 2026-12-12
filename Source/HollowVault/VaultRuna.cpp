#include "VaultSpeaker.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

void AVaultPosedSpeaker::Dress(const TCHAR* Folder, const FVaultPresentation& Settings)
{
	PoseSettings = Settings;
	PrimaryActorTick.bCanEverTick = true;
	BodyPose = CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Outfit"));
	BodyPose->SetupAttachment(RootComponent);
	BodyPose->SetRelativeRotation(FRotator(0, -90, 0));
	auto Fit = [Folder](USkinnedMeshComponent& Part, const TCHAR* Name) {
		ConstructorHelpers::FObjectFinder<USkeletalMesh> Asset(
		    *FString::Printf(TEXT("/Game/%s/%s/%s.%s"), Folder, Name, Name, Name));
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

FRotator FocusOnPlayer(const FVaultPresentation& Settings, const FVector& Offset, bool Listening)
{
	FRotator Focus = Settings.Rest;
	const FRotator Aim = Offset.Rotation();
	const double Near = Listening ? 1. : 1. - FMath::SmoothStep(235., 340., Offset.Size());
	const double Weight = Near * (1. - FMath::SmoothStep(74., 105., FMath::Abs(Aim.Yaw)));
	const double Range = Settings.MotionRange;
	Focus.Pitch = FMath::Lerp(
	    Focus.Pitch, FMath::Clamp(Aim.Pitch - Settings.BindPitch, -16. * Range, 25. * Range), Weight);
	Focus.Yaw = FMath::Lerp(Focus.Yaw, FMath::Clamp(Aim.Yaw, -61. * Range, 61. * Range), Weight);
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

void AVaultPosedSpeaker::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	auto* Player = GetWorld()->GetFirstPlayerController();
	APawn* Hero = Player ? Player->GetPawn() : nullptr;
	const auto* Dialogue = Hero ? Hero->FindComponentByClass<UVaultDialogue>() : nullptr;
	const bool Listening = Dialogue && Dialogue->ActiveSpeaker() == this;
	const auto& Settings = Presentation();
	const float Step = DeltaSeconds * Settings.Tempo;
	Attention = FMath::FInterpConstantTo(Attention, Listening ? 1.f : 0.f, Step, Listening ? 2.f : 1.3f);
	const float Alert = FMath::SmoothStep(0.f, 1.f, Attention);

	// Follow the actual viewpoint, including the transition and any off-centre view.
	FRotator Focus = Settings.Rest;
	if (Player && Hero)
	{
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		Focus = FocusOnPlayer(Settings, GetActorTransform().InverseTransformPosition(Eye) - Settings.Eyes,
		                      Listening);
	}
	const float Time = GetWorld()->GetTimeSeconds() + Settings.Phase;
	const float Breath = FMath::Sin(Time * UE_HALF_PI * Settings.BreathRate);
	const float Shift = FMath::Sin(.73f * Time * Settings.Tempo);
	const float Range = Settings.MotionRange;
	// Let the eyes lead. The chin follows more slowly, with a slight lift on greeting.
	Gaze = FMath::RInterpTo(Gaze, Focus, Step, 16.f);
	const FRotator Chin =
	    Settings.HeadBias + FRotator(.52 * Focus.Pitch + Range * (4 * Alert + .8 * Shift),
	                                 .62 * Focus.Yaw + Range * 2 * Shift, Range * (2 * Alert + .7 * Breath));
	Turn = FMath::RInterpTo(Turn, Chin, Step, 6.f);

	// Reset each local joint before adding to its newly posed parent.
	// The pelvis, feet and any hands weighted to fixed supports stay put.
	auto Pose = [this](FName Bone, FQuat Rotation, FVector Offset = FVector::ZeroVector) {
		BodyPose->ResetBoneTransformByName(Bone);
		FTransform Joint = BodyPose->GetBoneTransformByName(Bone, EBoneSpaces::ComponentSpace);
		Joint.AddToTranslation(Offset);
		Joint.SetRotation(Rotation * Joint.GetRotation());
		BodyPose->SetBoneTransformByName(Bone, Joint, EBoneSpaces::ComponentSpace);
	};
	const FQuat Chest = Lift(Settings.ChestRange * (.76 * Breath + Settings.Slouch * (1 - Alert)));
	Pose(TEXT("chest"), Chest, FVector(0, .32 * Breath, .39 * Breath + .75 * Alert) * Settings.ChestRange);
	const FQuat Head = TurnTowards(Turn.Yaw) * Lift(Turn.Pitch) *
	                   FQuat(FVector::RightVector, FMath::DegreesToRadians(Turn.Roll));
	const FQuat Neck = FQuat::Slerp(Chest, Head, .33);
	Pose(TEXT("neck"), Neck * Chest.Inverse());
	Pose(TEXT("head"), Head * Neck.Inverse());

	// A brief glance down and back, independent of the player's choice of reply.
	const float Phase = FMath::Fmod(Time * Settings.Tempo, 6.7f);
	const float Glance =
	    Range * (FMath::SmoothStep(2.f, 2.12f, Phase) - FMath::SmoothStep(2.54f, 2.68f, Phase));
	const double Pitch = FMath::Clamp(Gaze.Pitch - Turn.Pitch - 6 * Glance, -12., 14.);
	const double Yaw = FMath::Clamp(Gaze.Yaw - Turn.Yaw + 4 * Glance, -24., 24.);
	const float Closed = Blink(Time * Settings.BlinkRate);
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
