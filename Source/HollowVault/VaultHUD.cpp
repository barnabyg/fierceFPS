#include "VaultHUD.h"
#include "VaultInteraction.h"
#include "VaultGameMode.h"
#include "VaultVitality.h"
#include "Engine/World.h"
#include "VaultCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

FVaultPage AVaultHUD::MenuPage() const
{
	auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	return Hero ? Hero->MenuPage() : FVaultPage{};
}
FVaultMeters AVaultHUD::Resources() const
{
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()))
		return {Hero->Health(), Hero->Stamina(), Hero->IsExhausted(), Hero->Experience().MaxHealth,
		        Hero->Experience().MaxStamina};
	return {};
}
FString AVaultHUD::InteractionPrompt() const
{
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->CanRetry())
		return TEXT("[Enter] Retry from ") + Hero->CheckpointName();
	if (Resources().Health == 0)
		return TEXT("You have fallen");
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->HasMenu())
		return {};
	if (auto* Target = IVaultInteraction::Focus(*PlayerOwner))
	{
		const auto Offer = Target->Offer();
		return Offer.bAvailable ? TEXT("[E] ") + Offer.Label : Offer.Label;
	}
	return {};
}

FString AVaultHUD::LevelNotice() const
{
	const auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	return Hero && !Hero->HasMenu() && !Hero->IsDefeated() ? Hero->LevelNotice() : FString();
}
FString AVaultHUD::CombatPrompt() const
{
	auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	return Hero && !Hero->HasMenu() && !Hero->IsDefeated() ? Hero->CombatPrompt() : FString();
}
const UVaultVitality* AVaultHUD::FocusedFoe() const
{
	const auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	if (!Hero || Hero->HasMenu() || Hero->IsDefeated())
		return nullptr;
	FVector Eye;
	FRotator Look;
	PlayerOwner->GetPlayerViewPoint(Eye, Look);
	FHitResult Hit;
	GetWorld()->LineTraceSingleByChannel(
	    Hit, Eye, Eye + Look.Vector() * 2000., ECC_Visibility,
	    FCollisionQueryParams(SCENE_QUERY_STAT(VaultFoeHealth), false, Hero));
	const auto* Actor = Hit.GetActor();
	const auto* Life = Actor && !Actor->IsHidden() ? Actor->FindComponentByClass<UVaultVitality>() : nullptr;
	return Life && Life->Health > 0 && Life->MaxHealth() > 0 ? Life : nullptr;
}
void AVaultHUD::DrawHUD()
{
	Super::DrawHUD();
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->CanRetry())
	{
		DrawRect(FLinearColor(.012f, .006f, .009f, .68f), 0, 0, Canvas->ClipX, Canvas->ClipY);
		const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
		const float X = Canvas->ClipX * .5f, Y = Canvas->ClipY * .5f;
		const FLinearColor Gold(.95f, .63f, .24f), Ivory(1, .92f, .78f);
		auto Center = [&](const FString& Text, float Offset, float Scale, FLinearColor Color) {
			auto* Font = GEngine->GetMediumFont();
			float Width, Height;
			GetTextSize(Text, Width, Height, Font, S * Scale);
			DrawText(Text, Color, X - Width * .5f, Y + Offset * S - Height * .5f, Font, S * Scale);
		};
		DrawRect(FLinearColor(.015f, .012f, .01f, .90f), X - 236 * S, Y - 85 * S, 472 * S, 170 * S);
		DrawRect(Gold, X - 236 * S, Y - 85 * S, 472 * S, S);
		Center(TEXT("You have fallen"), -43, 2, Gold);
		Center(TEXT("Retry restores the gear and progress you had here."), 1, 1, Ivory);
		Center(InteractionPrompt(), 46, 1.25f, Gold);
		return;
	}
	const auto Page = MenuPage();
	if (Page.Pack)
	{
		DrawPack(Page);
		return;
	}
	if (Page.Folio.IsEmpty())
		DrawMeters();
	if (!Page.Title.IsEmpty())
	{
		DrawPage(Page);
		return;
	}
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	const FLinearColor Ivory(1, .92f, .76f), Ink(.012f, .016f, .019f, .82f), Gold(.9f, .58f, .21f);
	// The interaction ray and the centre of the view coincide.
	DrawRect(Ink, Canvas->ClipX * .5f - 1.7f * S, Canvas->ClipY * .5f - 1.7f * S, 3.4f * S, 3.4f * S);
	DrawRect(Ivory, Canvas->ClipX * .5f - S, Canvas->ClipY * .5f - S, 2 * S, 2 * S);
	auto* Font = GEngine->GetMediumFont();
	const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	const APawn* Pawn = PlayerOwner->GetPawn();
	if (Mode && Mode->bAdventure && Pawn && Pawn->GetActorLocation().X < 350)
	{
		DrawRect(Ink, 28 * S, 31 * S, 370 * S, 105 * S);
		DrawRect(Gold, 28 * S, 31 * S, 2 * S, 105 * S);
		DrawText(TEXT("The Hollow Vault"), Gold, 44 * S, 41 * S, Font, 1.65f * S);
		DrawText(TEXT("Find Runa by the fire. Bring the Namesake home."), Ivory, 44 * S, 82 * S, Font, S);
		DrawText(TEXT("WASD   Walk       Mouse   Look       E   Interact"), Gold, 44 * S, 108 * S, Font, S);
	}
	DrawRect(Ink, 28 * S, Canvas->ClipY - 43 * S, 216 * S, 27 * S);
	DrawText(TEXT("Tab   Pack       Esc   Pause / controls"), Ivory, 36 * S, Canvas->ClipY - 38 * S, Font,
	         .9f * S);
	DrawPrompt(InteractionPrompt(), .59f);
	DrawPrompt(CombatPrompt(), .69f);
	DrawPrompt(LevelNotice(), .22f);
	if (const auto* Foe = FocusedFoe())
		DrawFoeHealth(*Foe);
}
void AVaultHUD::DrawFoeHealth(const UVaultVitality& Foe)
{
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	const float W = 272 * S, X = (Canvas->ClipX - W) * .5f, Y = 18 * S;
	const FLinearColor Gold(.84f, .62f, .34f), Paper(.94f, .89f, .77f);
	auto* Font = GEngine->GetMediumFont();
	const FString Amount = FString::Printf(TEXT("%d / %d"), Foe.Health, Foe.MaxHealth());
	float ValueWidth, TextHeight, NameWidth;
	GetTextSize(Amount, ValueWidth, TextHeight, Font, S);
	GetTextSize(Foe.Label, NameWidth, TextHeight, Font, S);
	const float NameScale = S * FMath::Min(1.f, (W - ValueWidth - 12 * S) / FMath::Max(1.f, NameWidth));
	DrawRect(FLinearColor(.012f, .016f, .019f, .9f), X - 10 * S, Y - 4 * S, W + 20 * S, 37 * S);
	DrawText(Foe.Label, Paper, X, Y, Font, NameScale);
	DrawText(Amount, Gold, X + W - ValueWidth, Y, Font, S);
	DrawRect(Gold, X - S, Y + 21 * S, W + 2 * S, 8 * S);
	DrawRect(FLinearColor(.12f, .065f, .06f), X, Y + 22 * S, W, 6 * S);
	DrawRect(FLinearColor(.68f, .10f, .065f), X, Y + 22 * S, W * Foe.Health / Foe.MaxHealth(), 6 * S);
}
void AVaultHUD::DrawPrompt(const FString& Prompt, float HeightFraction)
{
	if (Prompt.IsEmpty())
		return;
	UFont* Font = GEngine->GetMediumFont();
	const float Scale = FMath::Max(1.f, Canvas->ClipY / 540.f);
	float Width, Height;
	GetTextSize(Prompt, Width, Height, Font, Scale);
	const float X = (Canvas->ClipX - Width) * .5f, Y = Canvas->ClipY * HeightFraction;
	DrawRect(FLinearColor(0.015f, .012f, .01f, .76f), X - 10, Y - 5, Width + 20, Height + 10);
	DrawText(Prompt, FLinearColor(1, .89f, .69f), X, Y, Font, Scale);
}
void AVaultHUD::DrawMeters()
{
	const auto Bars = Resources();
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	const float X = Canvas->ClipX - 178 * S;
	float Y = Canvas->ClipY - 53 * S;
	auto Meter = [&](const TCHAR* Label, float Value, int32 Maximum, FLinearColor Color) {
		if (Value >= Maximum)
			return;
		const FLinearColor Gold(.86f, .62f, .32f), Ink(.009f, .012f, .016f, .86f);
		DrawRect(Ink, X - 8 * S, Y - 5 * S, 160 * S, 34 * S);
		DrawText(Label, Gold, X, Y, GEngine->GetMediumFont(), S);
		DrawText(FString::FromInt(FMath::CeilToInt(Value)), FLinearColor::White, X + 117 * S, Y,
		         GEngine->GetMediumFont(), S);
		DrawRect(FLinearColor(.12f, .1f, .085f), X, Y + 18 * S, 144 * S, 6 * S);
		DrawRect(Color, X, Y + 18 * S, 144 * S * Value / Maximum, 6 * S);
		DrawRect(Color * 1.45f, X, Y + 18 * S, 144 * S * Value / Maximum, S);
		for (float End : {X - 2 * S, X + 145 * S})
			DrawRect(Gold, End, Y + 16 * S, S, 10 * S);
		Y -= 37 * S;
	};
	Meter(TEXT("Health"), Bars.Health, Bars.MaxHealth, FLinearColor(.69f, .055f, .043f));
	Meter(Bars.bExhausted ? TEXT("Exhausted") : TEXT("Stamina"), Bars.Stamina, Bars.MaxStamina,
	      FLinearColor(.12f, .49f, .27f));
}
void AVaultHUD::DrawPage(const FVaultPage& Page)
{
	UFont* Font = GEngine->GetMediumFont();
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	const float X = Canvas->ClipX * .025f, W = 400 * S;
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
	if (!Page.Folio.IsEmpty())
	{
		const float Left = Canvas->ClipX * .5f - 256 * S, Top = Canvas->ClipY * .5f - 198 * S;
		const float Margin = Left + 38 * S;
		const FLinearColor Rule(.34f, .19f, .07f);
		DrawRect(FLinearColor(0, 0, 0, .43f), 0, 0, Canvas->ClipX, Canvas->ClipY);
		DrawRect(FLinearColor(.031f, .021f, .015f, .98f), Left, Top, 512 * S, 396 * S);
		DrawRect(Gold, Left, Top, 512 * S, 1.5f * S);
		DrawRect(Rule, Left + 12 * S, Top + 2 * S, S, 394 * S);
		DrawText(Page.Title, Gold, Margin, Top + 24 * S, Font, 1.8f * S);
		DrawText(Page.Folio, Gold, Left + 474 * S - Width(Page.Folio), Top + 35 * S, Font, S);
		DrawRect(Rule, Margin, Top + 72 * S, 436 * S, S);
		const float BodyScale = FMath::Min(1.16f, 242.f / (24.f * FMath::Max(1, Lines.Num())));
		float Baseline = Top + 94 * S;
		for (const auto& Text : Lines)
		{
			DrawText(Text, Ivory, Margin, Baseline, Font, S * BodyScale);
			Baseline += 24 * S * BodyScale;
		}
		DrawRect(Rule, Margin, Top + 340 * S, 436 * S, S);
		DrawText(Page.Help, Gold, Margin, Top + 358 * S, Font, S);
		return;
	}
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
