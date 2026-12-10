#include "VaultInventory.h"
#include "VaultCharacter.h"

FVaultPage UVaultInventory::Page() const
{
	return {TEXT("Inventory"), TEXT("Your pack is empty."), {}, 0, TEXT("Esc   Close")};
}
void UVaultInventory::Cancel()
{
	CastChecked<AVaultCharacter>(GetOwner())->CloseMenu();
}
