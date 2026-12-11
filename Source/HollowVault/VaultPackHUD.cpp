#include "VaultHUD.h"
#include "Engine/Canvas.h"
#include "VaultMenuCanvas.h"
#include "Engine/Texture2D.h"

void AVaultHUD::DrawPack(const FVaultPage& Page)
{
	const FVaultPackDetails& Pack = Page.Pack.GetValue();
	const float LevelRowHeight = Pack.UnspentPoints > 0 ? 60.f : 0.f;
	const float PanelHeight = 520 + LevelRowHeight;
	const float S = FMath::Min(Canvas->ClipX / 960.f, Canvas->ClipY / (PanelHeight + 60));
	const float X = (Canvas->ClipX - 900 * S) / 2, Y = (Canvas->ClipY - PanelHeight * S) / 2;
	using namespace VaultInk;
	const FVaultMenuCanvas PageCanvas{*this, *Canvas, X, Y, S};
	DrawRect(FLinearColor(.006f, .012f, .014f, .66f), 0, 0, Canvas->ClipX, Canvas->ClipY);
	PageCanvas.Frame(900, PanelHeight);
	PageCanvas.Box(1, 87, 389, 376, Inset);
	PageCanvas.Box(0, 86, 900, 1, Rule);
	PageCanvas.Box(390, 87, 1, 376, Rule);
	PageCanvas.Box(0, 463, 900, 1, Rule);
	PageCanvas.Seal(43, 36, 17);
	PageCanvas.Label(Page.Title, 72, 10, 2.2f, Paper, 166);
	PageCanvas.Label(Pack.Progress, 73, 53, 1.f, Gold, 169);
	PageCanvas.Label(TEXT("Main hand   ") + Pack.MainHand, 258, 19, 1.f, Muted, 255);
	PageCanvas.Label(TEXT("Off hand      ") + Pack.OffHand, 258, 45, 1.f, Muted, 255);
	const auto Vitals = Resources();
	auto Meter = [&](const FString& Name, float Value, int32 Maximum, int32 L, FLinearColor Fill) {
		PageCanvas.Label(Name, L, 27, .95f, Muted, 93);
		const FString Number = FString::Printf(TEXT("%d/%d"), FMath::CeilToInt(Value), Maximum);
		PageCanvas.Label(Number, L + 150 - PageCanvas.Width(Number, 1), 25, 1, Paper, 75);
		PageCanvas.Gauge(L, 52, 150, Value, Maximum, Fill);
	};
	Meter(TEXT("HEALTH"), Vitals.Health, Vitals.MaxHealth, 535, Garnet);
	Meter(Vitals.bExhausted ? TEXT("EXHAUSTED") : TEXT("STAMINA"), Vitals.Stamina, Vitals.MaxStamina, 720,
	      Sage);

	PageCanvas.Label(Pack.Purse, 868 - PageCanvas.Width(Pack.Purse, 1.12f), 108, 1.12f, Gold, 190);
	PageCanvas.Label(Pack.Filter.ToUpper(), 32, 108, 1.12f, Gold, 245);
	const FString Count = FString::Printf(TEXT("%d / %d"), Page.Rows.Num(), Pack.TotalStacks);
	PageCanvas.Label(Count, 358 - PageCanvas.Width(Count, 1), 110, 1, Muted, 80);
	PageCanvas.Box(32, 141, 326, 1, Rule);
	const int32 CountShown = FMath::Min(7, Page.Rows.Num());
	const int32 First = FMath::Clamp(Page.Selected - CountShown + 1, 0, Page.Rows.Num() - CountShown);
	for (int32 I = First; I < First + CountShown; ++I)
	{
		const float Top = 149.f + (I - First) * 42;
		const bool Chosen = I == Page.Selected;
		if (Chosen)
		{
			PageCanvas.Selection(19, Top, 350, 39);
		}
		PageCanvas.Label(Page.Rows[I], 43, Top + 8, 1.15f, Chosen ? Paper : Muted, 312);
	}
	if (CountShown < Page.Rows.Num())
	{
		const float Track = 42.f * CountShown;
		PageCanvas.Box(377, 149, 2, Track, Rule);
		PageCanvas.Box(377, 149 + Track * First / Page.Rows.Num(), 2, Track * CountShown / Page.Rows.Num(),
		               Gold);
	}
	if (Pack.TotalStacks == 0)
	{
		PageCanvas.Label(Page.Body, 32, 164, 1.1f, Muted, 321);
		PageCanvas.Label(TEXT("Collect supplies at Runa's camp."), 459, 339, 1.32f, Paper, 384);
	}

	// Compass engraving frames the transparent object study on the facing page.
	const float CX = 646, CY = 201;
	for (int32 I = 0; I < 64; ++I)
	{
		const float Angle = UE_TWO_PI * I / 64, Next = UE_TWO_PI * (I + 1) / 64;
		const float Dx = FMath::Cos(Angle), Dy = FMath::Sin(Angle);
		PageCanvas.Line(CX + 92 * Dx, CY + 92 * Dy, CX + 92 * FMath::Cos(Next), CY + 92 * FMath::Sin(Next),
		                Etching);
		if (I % 2 == 0)
		{
			const float Outer = I % 8 == 0 ? 100 : 95;
			PageCanvas.Line(CX + 92 * Dx, CY + 92 * Dy, CX + Outer * Dx, CY + Outer * Dy, Rule);
		}
	}
	if (PortraitPath != Pack.Portrait)
	{
		PortraitPath = Pack.Portrait;
		Portrait = PortraitPath.IsEmpty() ? nullptr : LoadObject<UTexture2D>(nullptr, *PortraitPath);
	}
	if (Portrait)
		DrawTexture(Portrait, X + (CX - 106) * S, Y + (CY - 106) * S, 212 * S, 212 * S, 0, 0, 1, 1,
		            FLinearColor::White, BLEND_Translucent);
	else
	{
		for (int32 I = 0; I < 8; ++I)
		{
			const float A = UE_TWO_PI * I / 8;
			const float R = I % 2 == 0 ? 71 : 39;
			const float Dx = FMath::Cos(A), Dy = FMath::Sin(A);
			PageCanvas.Line(CX + R * Dx, CY + R * Dy, CX + 18 * Dx - 8 * Dy, CY + 18 * Dy + 8 * Dx, Gold);
			PageCanvas.Line(CX + R * Dx, CY + R * Dy, CX + 18 * Dx + 8 * Dy, CY + 18 * Dy - 8 * Dx, Rule);
		}
	}
	if (!Pack.Item.IsEmpty())
	{
		PageCanvas.Label(Pack.Category.ToUpper(), 422, 301, .91f, Gold, 245);
		PageCanvas.Label(Pack.Appraisal, 868 - PageCanvas.Width(Pack.Appraisal, 1.f), 300, 1.f, Gold, 185);
		PageCanvas.Label(Pack.Item, 420, 319, 1.98f, Paper, 446);
		PageCanvas.Box(422, 359, 446, 1, Rule);
		const auto Lines = PageCanvas.Wrap(Page.Body, 1.06f, 446);
		const float Fit =
		    FMath::Min(1.f, (Pack.Comparison.IsEmpty() ? 64.f : 43.f) / (19 * FMath::Max(1, Lines.Num())));
		for (int32 I = 0; I < Lines.Num(); ++I)
			PageCanvas.Label(Lines[I], 422, 367 + 19 * Fit * I, 1.06f * Fit, Paper, 446);
		if (!Pack.Comparison.IsEmpty())
			PageCanvas.Label(Pack.Comparison, 422, 436, .95f, Muted, 446);
		PageCanvas.Label(Pack.Attribute, 422, Pack.Comparison.IsEmpty() ? 436 : 415, 1, Gold, 446);
	}
	if (Pack.UnspentPoints > 0)
	{
		PageCanvas.Box(0, 463, 900, LevelRowHeight, FLinearColor(.10f, .12f, .10f));
		PageCanvas.Box(0, 463, 4, LevelRowHeight, Gold);
		PageCanvas.Label(TEXT("Level up"), 32, 467, 1.4f, Paper, 245);
		const FString Prompt = Pack.UnspentPoints == 1 ? TEXT("Spend your level point")
		                                               : FString::Printf(TEXT("Spend one of %d level points"),
		                                                                 Pack.UnspentPoints);
		PageCanvas.Label(Prompt, 32, 495, 1.f, Gold, 260);
		PageCanvas.Binding(330, 480, {TEXT("1"), TEXT("+10 maximum health")}, Gold, 260);
		PageCanvas.Binding(610, 480, {TEXT("2"), TEXT("+10 maximum stamina")}, Gold, 260);
		PageCanvas.Box(0, 463 + LevelRowHeight, 900, 1, Rule);
	}
	PageCanvas.Footer(Page.Help, 32, 466 + LevelRowHeight, 836);
}
