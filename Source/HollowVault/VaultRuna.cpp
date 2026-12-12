#include "VaultSpeaker.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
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

void AVaultRuna::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// A four-second breath. Both arms descend from the same chest transform so the support holds.
	const float Breath = FMath::Sin(GetWorld()->GetTimeSeconds() * UE_HALF_PI);
	static const FName Chest(TEXT("chest"));
	BodyPose->ResetBoneTransformByName(Chest);
	FTransform Pose = BodyPose->GetBoneTransformByName(Chest, EBoneSpaces::ComponentSpace);
	Pose.AddToTranslation(FVector(0, .32, .39) * Breath);
	Pose.SetRotation(FQuat(FVector::ForwardVector, FMath::DegreesToRadians(.76f * Breath)) *
	                 Pose.GetRotation());
	BodyPose->SetBoneTransformByName(Chest, Pose, EBoneSpaces::ComponentSpace);
}
