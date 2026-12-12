#include "VaultInteraction.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

IVaultInteraction* IVaultInteraction::Focus(APlayerController& Player)
{
	FVector Eye;
	FRotator Look;
	Player.GetPlayerViewPoint(Eye, Look);
	TArray<FHitResult> Hits;
	FCollisionQueryParams Query(SCENE_QUERY_STAT(VaultFocus), false, Player.GetPawn());
	// Open thresholds overlap the ray without providing cover or blocking a strike.
	Player.GetWorld()->LineTraceMultiByChannel(Hits, Eye, Eye + Look.Vector() * 200., ECC_Visibility, Query);
	for (const auto& Hit : Hits)
		if (auto* Target = Cast<IVaultInteraction>(Hit.GetActor()))
			return Target;
	return nullptr;
}
