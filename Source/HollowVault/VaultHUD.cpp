#include "VaultHUD.h"
#include "VaultInteraction.h"
#include "VaultSpeaker.h"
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
AVaultHUD::FInteractionHint AVaultHUD::InteractionHint() const
{
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->CanRetry())
		return {{TEXT("Enter"), TEXT("Retry from ") + Hero->CheckpointName()}};
	if (Resources().Health == 0)
		return {{{}, TEXT("You have fallen")}};
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->HasMenu())
		return {};
	if (auto* Target = IVaultInteraction::Focus(*PlayerOwner))
	{
		const auto Offer = Target->Offer();
		FInteractionHint Hint{{Offer.bAvailable ? TEXT("E") : TEXT(""), Offer.Label}};
		// Leave the hands and any held details clear of the talk prompt.
		if (Cast<AVaultPosedSpeaker>(Target))
			Hint.TopFraction = .8f;
		return Hint;
	}
	return {};
}

FString AVaultHUD::InteractionPrompt() const
{
	const auto Hint = InteractionHint().Binding;
	return Hint.Key.IsEmpty() ? Hint.Action : TEXT("[") + Hint.Key + TEXT("] ") + Hint.Action;
}
FString AVaultHUD::ArrivalObjective() const
{
	const APawn* Pawn = PlayerOwner->GetPawn();
	const auto* Pack = Pawn ? Pawn->FindComponentByClass<UVaultInventory>() : nullptr;
	return Pack && Pack->Has(TEXT("Namesake")) ? TEXT("Return the Namesake at the well.")
	                                           : TEXT("Find Runa in the barrow. Bring the Namesake home.");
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
namespace
{
void DrawMeters(const FVaultMenuCanvas& Draw, const FVaultMeters& Bars, float VW, float VH)
{
	const int32 Count = int32(Bars.Health < Bars.MaxHealth) + int32(Bars.Stamina < Bars.MaxStamina);
	if (!Count)
		return;
	const float L = VW - 190, T = VH - 18 - Count * 34 - 8;
	Draw.Plate(L, T, 172, Count * 34 + 8);
	float Y = T + 5;
	auto Meter = [&](const FString& Label, float Value, int32 Max, FLinearColor Fill) {
		if (Value >= Max)
			return;
		const FString Amount = FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Value), Max);
		const float NumberW = Draw.Width(Amount, 1.f);
		Draw.Label(Label, L + 12, Y, 1.f, VaultInk::Paper, 142 - NumberW);
		Draw.Label(Amount, L + 160 - NumberW, Y, 1.f, VaultInk::Muted, NumberW);
		Draw.Gauge(L + 12, Y + 22, 148, Value, Max, Fill);
		Y += 34;
	};
	Meter(TEXT("Health"), Bars.Health, Bars.MaxHealth, VaultInk::Garnet);
	Meter(Bars.bExhausted ? TEXT("Exhausted") : TEXT("Stamina"), Bars.Stamina, Bars.MaxStamina,
	      Bars.bExhausted ? VaultInk::Gold : VaultInk::Sage);
}

void DrawFoeHealth(const FVaultMenuCanvas& Draw, const UVaultVitality& Foe, float VW)
{
	const float W = 296, L = (VW - W) / 2;
	Draw.Plate(L, 14, W, 44);
	const FString Amount = FString::Printf(TEXT("%d / %d"), Foe.Health, Foe.MaxHealth());
	const float NumberW = Draw.Width(Amount, 1.f);
	Draw.Label(Foe.Label, L + 14, 18, 1.4f, VaultInk::Paper, W - 40 - NumberW);
	Draw.Label(Amount, L + W - 14 - NumberW, 22, 1.f, VaultInk::Muted, NumberW);
	Draw.Gauge(L + 14, 48, W - 28, Foe.Health, Foe.MaxHealth(), VaultInk::Garnet);
}

void DrawArrival(const FVaultMenuCanvas& Draw, float Top, const FString& Objective)
{
	const float L = 18, W = 344;
	Draw.Plate(L, Top, W, 106);
	Draw.Seal(L + 24, Top + 24, 12);
	Draw.Label(TEXT("The Hollow Vault"), L + 47, Top + 6, 1.72f, VaultInk::Paper, W - 60);
	Draw.Label(Objective, L + 14, Top + 42, 1.f, VaultInk::Paper, W - 28);
	Draw.Box(L + 14, Top + 66, W - 28, 1, VaultInk::Rule);
	float X = L + 14;
	for (const FVaultBinding& Hint : {FVaultBinding{TEXT("WASD"), TEXT("Walk")},
	                                  {TEXT("Mouse"), TEXT("Look")},
	                                  {TEXT("E"), TEXT("Interact")}})
		X += Draw.Binding(X, Top + 73, Hint, VaultInk::Gold, L + W - X - 12) + 14;
}

void DrawPrompt(const FVaultMenuCanvas& Draw, const FVaultBinding& Hint, float VW, float Top)
{
	if (Hint.Action.IsEmpty())
		return;
	const float ContentW = Hint.Key.IsEmpty() ? Draw.Width(Hint.Action, 1.f) : Draw.BindingWidth(Hint);
	const float W = FMath::Min(VW - 36, ContentW + 28);
	const float L = (VW - W) / 2;
	Draw.Plate(L, Top, W, 35);
	if (Hint.Key.IsEmpty())
		Draw.Label(Hint.Action, L + 14, Top + 8, 1.f, VaultInk::Paper, W - 28);
	else
		Draw.Binding(L + 14, Top + 5, Hint, VaultInk::Gold, W - 28);
}

void DrawLevelNotice(const FVaultMenuCanvas& Draw, const FString& Notice, float VW, float Top)
{
	if (Notice.IsEmpty())
		return;
	const float W = 226;
	const float L = (VW - W) / 2;
	Draw.Plate(L, Top, W, 67);
	Draw.Seal(L + 22, Top + 20, 11);
	Draw.Label(Notice, L + 42, Top + 6, 1.45f, VaultInk::Paper, W - 56);
	Draw.Binding(L + 42, Top + 34, {TEXT("Tab"), TEXT("Choose an increase")}, VaultInk::Gold, W - 52);
}
} // namespace

void AVaultHUD::DrawHUD()
{
	Super::DrawHUD();
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	if (S <= 0)
		return;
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
	const float VW = Canvas->ClipX / S, VH = Canvas->ClipY / S;
	const FVaultMenuCanvas Draw{*this, *Canvas, 0, 0, S};
	if (Page.Title.IsEmpty() || Page.Kind == EVaultPage::Dialogue)
		DrawMeters(Draw, Resources(), VW, VH);
	if (!Page.Title.IsEmpty())
	{
		DrawPage(Page);
		return;
	}
	using namespace VaultInk;
	// Keep the centre of the interaction ray visible against both firelight and stone.
	Draw.Box(VW / 2 - 2, VH / 2 - 2, 4, 4, Inset);
	Draw.Box(VW / 2 - 1, VH / 2 - 1, 2, 2, Paper);

	const auto* Foe = FocusedFoe();
	if (Foe)
		DrawFoeHealth(Draw, *Foe, VW);
	const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	const APawn* Pawn = PlayerOwner->GetPawn();
	float NoticeTop = Foe ? 68 : 18;
	if (Mode && Mode->bAdventure && Pawn && Pawn->GetActorLocation().X < 350)
	{
		const float ArrivalTop = Foe && (VW - 296) / 2 < 374 ? 68 : 18;
		DrawArrival(Draw, ArrivalTop, ArrivalObjective());
		NoticeTop = ArrivalTop + 116;
	}
	DrawLevelNotice(Draw, LevelNotice(), VW, NoticeTop);

	const FVaultBinding Pack{TEXT("Tab"), TEXT("Pack")}, Pause{TEXT("Esc"), TEXT("Pause")};
	const float PackW = Draw.BindingWidth(Pack), PauseW = Draw.BindingWidth(Pause);
	Draw.Plate(18, VH - 53, 11 + PackW + 16 + PauseW + 11, 35);
	Draw.Binding(29, VH - 48, Pack, Gold, PackW);
	Draw.Binding(29 + PackW + 16, VH - 48, Pause, Gold, PauseW);

	const auto Hint = InteractionHint();
	DrawPrompt(Draw, Hint.Binding, VW, VH * Hint.TopFraction);
	DrawPrompt(Draw, {{}, CombatPrompt()}, VW, VH * .69f);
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
