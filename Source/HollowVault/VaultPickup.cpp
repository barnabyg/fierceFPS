#include "VaultPickup.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Pawn.h"

AVaultPickup::AVaultPickup()
{
	Target = CreateDefaultSubobject<UBoxComponent>(TEXT("Reach"));
	SetRootComponent(Target);
	Target->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Target->SetCollisionResponseToAllChannels(ECR_Ignore);
	Target->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Model"));
	Model->SetupAttachment(Target);
	Model->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
void AVaultPickup::Configure(const FVaultStack& Stack)
{
	const auto* Item = UVaultInventory::FindItem(Stack.Item);
	auto* Mesh = Item ? LoadObject<UStaticMesh>(nullptr, *Item->Mesh) : nullptr;
	if (!ensure(Mesh && Stack.Quantity > 0 && !Stack.Instance.IsNone()))
	{
		Destroy();
		return;
	}
	Contents = Stack;
	Model->SetStaticMesh(Mesh);
	const auto Bounds = Mesh->GetBounds();
	Target->SetBoxExtent(Bounds.BoxExtent + FVector(2, 2, 3));
	AddActorLocalOffset(Bounds.Origin);
	Model->SetRelativeLocation(-Bounds.Origin);
}
FVaultOffer AVaultPickup::Offer() const
{
	if (const auto* Item = UVaultInventory::FindItem(Contents.Item))
		return {TEXT("Take ") + Item->Label, !IsHidden() && !IsActorBeingDestroyed()};
	return {};
}
void AVaultPickup::Use(APawn& User)
{
	auto* Pack = User.FindComponentByClass<UVaultInventory>();
	if (!IsHidden() && !IsActorBeingDestroyed() && Pack && Pack->Collect(Contents))
		SetTaken(true);
}
void AVaultPickup::SetTaken(bool Taken)
{
	SetActorHiddenInGame(Taken);
	SetActorEnableCollision(!Taken);
}
