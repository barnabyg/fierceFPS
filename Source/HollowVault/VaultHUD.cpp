#include "VaultHUD.h"
#include "VaultInteraction.h"
#include "VaultCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

FVaultPage AVaultHUD::MenuPage() const
{
	auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	return Hero ? Hero->MenuPage() : FVaultPage{};
}
FString AVaultHUD::InteractionPrompt() const
{
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->HasMenu())
		return {};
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
	const auto Page = MenuPage();
	if (!Page.Title.IsEmpty())
	{
		DrawPage(Page);
		return;
	}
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
void AVaultHUD::DrawPage(const FVaultPage& Page)
{
	UFont* Font = GEngine->GetMediumFont();
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	const float X = Canvas->ClipX * .06f, W = 416 * S;
	const FLinearColor Gold(.9f, .58f, .21f), Ivory(1, .92f, .76f);
	auto Width = [&](const FString& Text) {
		float A, B;
		GetTextSize(Text, A, B, Font, S);
		return A;
	};
	TArray<FString> Words, Lines;
	Page.Body.ParseIntoArrayWS(Words);
	FString Line;
	for (const FString& Word : Words)
	{
		const FString Candidate = Line.IsEmpty() ? Word : Line + TEXT(" ") + Word;
		if (!Line.IsEmpty() && Width(Candidate) > W - 44 * S)
		{
			Lines.Add(Line);
			Line = Word;
		}
		else
			Line = Candidate;
	}
	if (!Line.IsEmpty())
		Lines.Add(Line);
	const int32 Count = FMath::Min(6, Page.Rows.Num());
	const int32 First = FMath::Clamp(Page.Selected - Count + 1, 0, Page.Rows.Num() - Count);
	const float H = (110 + 24 * Lines.Num() + 29 * Count) * S;
	float Y = Canvas->ClipY * .92f - H;
	DrawRect(FLinearColor(.012f, .016f, .019f, .94f), X, Y, W, H);
	DrawRect(Gold, X, Y, W, S);
	DrawText(Page.Title, Gold, X + 20 * S, Y + 13 * S, Font, S * 1.55f);
	Y += 53 * S;
	for (const FString& Text : Lines)
	{
		DrawText(Text, Ivory, X + 20 * S, Y, Font, S);
		Y += 24 * S;
	}
	Y += 9 * S;
	for (int32 I = First; I < First + Count; ++I)
	{
		const bool Chosen = I == Page.Selected;
		if (Chosen)
		{
			DrawRect(FLinearColor(.12f, .075f, .033f), X + 10 * S, Y, W - 20 * S, 27 * S);
			DrawRect(Gold, X + 10 * S, Y, 2 * S, 27 * S);
		}
		const auto& Row = Page.Rows[I];
		DrawText(Row, Chosen ? Gold : Ivory, X + 21 * S, Y + 5 * S, Font,
		         S * FMath::Min(1.f, (W - 44 * S) / FMath::Max(1.f, Width(Row))));
		Y += 29 * S;
	}
	DrawText(Page.Help, Gold, X + 20 * S, Y + 14 * S, Font, S * .9f);
}