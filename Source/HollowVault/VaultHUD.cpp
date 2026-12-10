#include "VaultHUD.h"
#include "VaultInteraction.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

FString AVaultHUD::InteractionPrompt() const
{
	if (auto* Target = IVaultInteraction::Focus(*PlayerOwner))
	{
		const auto Offer = Target->Offer();
		return Offer.bAvailable ? TEXT("[E] ") + Offer.Label : Offer.Label;
	}
	return {};
}

void AVaultHUD::DrawHUD()
{
	Super::DrawHUD();
	const FString Prompt = InteractionPrompt();
	if (Prompt.IsEmpty())
		return;
	UFont* Font = GEngine->GetMediumFont();
	const float Scale = FMath::Max(1.f, Canvas->ClipY / 540.f);
	float Width, Height;
	GetTextSize(Prompt, Width, Height, Font, Scale);
	const float X = (Canvas->ClipX - Width) * .5f, Y = Canvas->ClipY * .59f;
	DrawRect(FLinearColor(0.015f, .012f, .01f, .76f), X - 10, Y - 5, Width + 20, Height + 10);
	DrawText(Prompt, FLinearColor(1, .89f, .69f), X, Y, Font, Scale);
}
