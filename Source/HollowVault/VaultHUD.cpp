#include "VaultHUD.h"
#include "VaultInteraction.h"
#include "VaultMenuCanvas.h"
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
		FVaultPage Fall;
		Fall.Kind = EVaultPage::Notice;
		Fall.Title = TEXT("You have fallen");
		Fall.Body = TEXT("Retry restores the gear and progress you had at this checkpoint.");
		Fall.Help = {{TEXT("Enter"), TEXT("Retry from ") + Hero->CheckpointName()}};
		DrawPage(Fall);
		return;
	}
	const auto Page = MenuPage();
	if (Page.Pack)
	{
		DrawPack(Page);
		return;
	}
	if (Page.Title.IsEmpty() || Page.Kind == EVaultPage::Dialogue)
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
	using namespace VaultInk;
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	const float VW = Canvas->ClipX / S, VH = Canvas->ClipY / S;
	const bool Dialogue = Page.Kind == EVaultPage::Dialogue;
	const bool Reading = Page.Kind == EVaultPage::Reading;
	const bool Paused = Page.Kind == EVaultPage::Pause;
	const bool Ending = Page.Kind == EVaultPage::Ending;
	const float W = Paused ? 640 : Reading ? 516 : Dialogue ? 430 : 460;
	const float Margin = Reading ? 38 : 25;
	const float Measure = W - 2 * Margin;
	const float BodySize = Reading ? 1.27f : 1.12f;
	FVaultMenuCanvas Draw{*this, *Canvas, 0, 0, S};
	const auto Lines = Draw.Wrap(Page.Body, BodySize, Measure);
	const float Leading = Reading ? 27.f : 22.f;
	const float BodyH = Lines.Num() * Leading;
	const int32 Count = FMath::Min(6, Page.Rows.Num());
	const float HeaderH = Reading ? 94 : Ending ? 102 : 72;
	const float ContentEnd = HeaderH + BodyH;
	float H = ContentEnd + 65;
	if (Paused)
		H += 28 + 25 * FMath::Max(Page.Exploration.Num(), Page.Combat.Num());
	else if (Dialogue)
		H += Count * 30 + 12;
	else if (Reading)
		H = FMath::Max(H + 16, 325.f);

	Draw.X = (Dialogue ? 22.f : (VW - W) * .5f) * S;
	Draw.Y = (Dialogue ? VH - H - 24 : (VH - H) * .5f) * S;
	if (!Dialogue)
		DrawRect(FLinearColor(.003f, .009f, .01f, .65f), 0, 0, Canvas->ClipX, Canvas->ClipY);
	Draw.Frame(W, H);
	if (Ending)
	{
		Draw.Seal(W / 2, 28, 17);
		const float TitleW = Draw.Width(Page.Title, 2.18f);
		Draw.Label(Page.Title, (W - TitleW) / 2, 51, 2.18f, Paper, Measure);
	}
	else
	{
		Draw.Seal(Margin + 12, 34, 13);
		const float FolioW = Reading ? Draw.Width(Page.Folio, 1.f) + 16 : 0;
		Draw.Label(Page.Title, Margin + 39, 12, 2.1f, Paper, Measure - 39 - FolioW);
		if (Reading)
			Draw.Label(Page.Folio, W - Margin - FolioW + 16, 27, 1.f, Gold, FolioW);
	}
	Draw.Box(Margin, HeaderH - (Reading ? 32 : 12), Measure, 1, Rule);
	FLinearColor BodyInk = Paper;
	if (Reading)
	{
		// A warm leaf sits inside the same dark binding as the pack.
		Draw.Box(12, 67, W - 24, H - 125, FLinearColor(.71f, .59f, .40f));
		Draw.Box(18, 67, 1, H - 125, FLinearColor(.40f, .29f, .17f));
		BodyInk = FLinearColor(.033f, .021f, .012f);
	}
	for (int32 I = 0; I < Lines.Num(); ++I)
		Draw.Label(Lines[I], Margin, HeaderH + Leading * I, BodySize, BodyInk, Measure);

	if (Paused)
	{
		const float T = ContentEnd + 9;
		const float ColW = (Measure - 26) / 2;
		auto Controls = [&](float L, const FString& Name, const TArray<FVaultBinding>& Rows) {
			Draw.Label(Name, L, T, 1.f, Gold, ColW);
			Draw.Box(L, T + 21, ColW, 1, Rule);
			for (int32 I = 0; I < Rows.Num(); ++I)
			{
				const float RowY = T + 29 + I * 25;
				const float KeyW = L == Margin ? 84 : 108;
				Draw.Label(Rows[I].Key, L, RowY, 1.f, Muted, KeyW - 6);
				Draw.Label(Rows[I].Action, L + KeyW, RowY, 1.04f, Paper, ColW - KeyW);
			}
		};
		Controls(Margin, TEXT("EXPLORATION"), Page.Exploration);
		Controls(Margin + ColW + 26, TEXT("COMBAT"), Page.Combat);
	}
	else if (Dialogue)
	{
		const int32 First = FMath::Clamp(Page.Selected - Count + 1, 0, Page.Rows.Num() - Count);
		for (int32 I = First; I < First + Count; ++I)
		{
			const float Top = ContentEnd + 8 + (I - First) * 30;
			if (I == Page.Selected)
				Draw.Selection(Margin - 4, Top, Measure + 8, 28);
			Draw.Label(Page.Rows[I], Margin + 16, Top + 4, 1.07f, I == Page.Selected ? Paper : Muted,
			           Measure - 16);
		}
	}
	Draw.Footer(Page.Help, Margin, H - 48, Measure);
}
