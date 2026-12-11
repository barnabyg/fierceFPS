#include "VaultInteraction.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

IVaultInteraction* IVaultInteraction::Focus(APlayerController& Player)
{
	FVector Eye;
	FRotator Look;
	Player.GetPlayerViewPoint(Eye, Look);
	FHitResult Hit;
	FCollisionQueryParams Query(SCENE_QUERY_STAT(VaultFocus), false, Player.GetPawn());
	Player.GetWorld()->LineTraceSingleByChannel(Hit, Eye, Eye + Look.Vector() * 200., ECC_Visibility, Query);
	return Cast<IVaultInteraction>(Hit.GetActor());
}
