#include "VaultHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"

void AVaultHUD::DrawPack(const FVaultPage& Page)
{
	const FVaultPackDetails& Pack = Page.Pack.GetValue();
	const float LevelRowHeight = Pack.UnspentPoints > 0 ? 60.f : 0.f;
	const float PanelHeight = 520 + LevelRowHeight;
	const float S = FMath::Min(Canvas->ClipX / 960.f, Canvas->ClipY / (PanelHeight + 60));
	const float X = (Canvas->ClipX - 900 * S) / 2, Y = (Canvas->ClipY - PanelHeight * S) / 2;
	const FLinearColor Panel(.025f, .044f, .047f), Paper(.94f, .89f, .77f), Gold(.84f, .62f, .34f),
	    Muted(.64f, .69f, .65f), Rule(.22f, .26f, .23f), Etching(.15f, .22f, .21f);
	UFont* Font = GEngine->GetMediumFont();
	auto Box = [&](float L, float T, float W, float H, FLinearColor Color) {
		DrawRect(Color, X + L * S, Y + T * S, W * S, H * S);
	};
	auto Line = [&](float L, float T, float R, float B, FLinearColor Color) {
		DrawLine(X + L * S, Y + T * S, X + R * S, Y + B * S, Color, S);
	};
	auto Width = [&](const FString& String, float Size) {
		float W, H;
		GetTextSize(String, W, H, Font, Size);
		return W;
	};
	auto Label = [&](const FString& String, float L, float T, float Size, FLinearColor Color,
	                 float MaxWidth) {
		const float Fit = FMath::Min(1.f, MaxWidth / FMath::Max(1.f, Width(String, Size)));
		DrawText(String, Color, X + L * S, Y + T * S, Font, S * Size * Fit);
	};
	DrawRect(FLinearColor(.006f, .012f, .014f, .66f), 0, 0, Canvas->ClipX, Canvas->ClipY);
	Box(0, 0, 900, PanelHeight, Panel);
	Box(1, 87, 390, 376, FLinearColor(.015f, .03f, .033f));
	Box(0, 0, 900, 2, Gold);
	Box(0, 86, 900, 1, Rule);
	Box(390, 87, 1, 376, Rule);
	Box(0, 463, 900, 1, Rule);
	Box(0, PanelHeight - 1, 900, 1, Rule);
	for (float Edge : {0.f, 900.f})
	{
		const float Inward = Edge == 0 ? 1 : -1;
		Line(Edge, 2, Edge + 12 * Inward, 14, Gold);
		Line(Edge, PanelHeight - 2, Edge + 12 * Inward, PanelHeight - 14, Rule);
	}
	Label(Page.Title, 30, 9, 2.4f, Paper, 365);
	Label(Pack.Progress, 32, 56, 1.f, Gold, 485);
	Label(TEXT("Main hand   ") + Pack.MainHand, 246, 13, 1.f, Gold, 265);
	Label(TEXT("Off hand      ") + Pack.OffHand, 246, 36, 1.f, Gold, 265);
	const auto Vitals = Resources();
	auto Meter = [&](const FString& Name, float Value, int32 Maximum, int32 L, FLinearColor Fill) {
		Label(Name, L, 27, .95f, Muted, 93);
		const FString Number = FString::Printf(TEXT("%d/%d"), FMath::CeilToInt(Value), Maximum);
		Label(Number, L + 150 - Width(Number, 1), 25, 1, Paper, 75);
		Box(L, 52, 150, 4, Rule);
		Box(L, 52, 150 * Value / Maximum, 4, Fill);
	};
	Meter(TEXT("HEALTH"), Vitals.Health, Vitals.MaxHealth, 535, FLinearColor(.71f, .24f, .18f));
	Meter(Vitals.bExhausted ? TEXT("EXHAUSTED") : TEXT("STAMINA"), Vitals.Stamina, Vitals.MaxStamina, 720,
	      FLinearColor(.43f, .64f, .41f));

	Label(Pack.Filter.ToUpper(), 32, 108, 1.12f, Gold, 245);
	const FString Count = FString::Printf(TEXT("%d / %d"), Page.Rows.Num(), Pack.TotalStacks);
	Label(Count, 358 - Width(Count, 1), 110, 1, Muted, 80);
	Box(32, 141, 326, 1, Rule);
	const int32 CountShown = FMath::Min(7, Page.Rows.Num());
	const int32 First = FMath::Clamp(Page.Selected - CountShown + 1, 0, Page.Rows.Num() - CountShown);
	for (int32 I = First; I < First + CountShown; ++I)
	{
		const float Top = 149.f + (I - First) * 42;
		const bool Chosen = I == Page.Selected;
		if (Chosen)
		{
			Box(19, Top, 350, 39, FLinearColor(.105f, .155f, .145f));
			Box(19, Top, 3, 39, Gold);
		}
		Label(Page.Rows[I], 34, Top + 8, 1.15f, Chosen ? Paper : Muted, 312);
	}
	if (Pack.TotalStacks == 0)
	{
		Label(Page.Body, 32, 164, 1.1f, Muted, 321);
		Label(TEXT("Collect supplies at Runa's camp."), 459, 339, 1.32f, Paper, 384);
	}

	// Compass engraving frames the transparent object study on the facing page.
	const float CX = 646, CY = 201;
	for (int32 I = 0; I < 64; ++I)
	{
		const float Angle = UE_TWO_PI * I / 64, Next = UE_TWO_PI * (I + 1) / 64;
		const float Dx = FMath::Cos(Angle), Dy = FMath::Sin(Angle);
		Line(CX + 92 * Dx, CY + 92 * Dy, CX + 92 * FMath::Cos(Next), CY + 92 * FMath::Sin(Next), Etching);
		if (I % 2 == 0)
		{
			const float Outer = I % 8 == 0 ? 100 : 95;
			Line(CX + 92 * Dx, CY + 92 * Dy, CX + Outer * Dx, CY + Outer * Dy, Rule);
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
			Line(CX + R * Dx, CY + R * Dy, CX + 18 * Dx - 8 * Dy, CY + 18 * Dy + 8 * Dx, Gold);
			Line(CX + R * Dx, CY + R * Dy, CX + 18 * Dx + 8 * Dy, CY + 18 * Dy - 8 * Dx, Rule);
		}
	}
	if (!Pack.Item.IsEmpty())
	{
		Label(Pack.Category.ToUpper(), 422, 301, .91f, Gold, 420);
		Label(Pack.Item, 420, 319, 1.98f, Paper, 446);
		Box(422, 359, 446, 1, Rule);
		TArray<FString> Words, Lines;
		Page.Body.ParseIntoArrayWS(Words);
		FString Current;
		for (const FString& Word : Words)
		{
			const FString Candidate = Current.IsEmpty() ? Word : Current + TEXT(" ") + Word;
			if (!Current.IsEmpty() && Width(Candidate, 1.06f) > 446)
			{
				Lines.Add(Current);
				Current = Word;
			}
			else
				Current = Candidate;
		}
		Lines.Add(Current);
		const float Fit = FMath::Min(1.f, (Pack.Comparison.IsEmpty() ? 64.f : 43.f) / (19 * Lines.Num()));
		for (int32 I = 0; I < Lines.Num(); ++I)
			Label(Lines[I], 422, 367 + 19 * Fit * I, 1.06f * Fit, Paper, 446);
		if (!Pack.Comparison.IsEmpty())
			Label(Pack.Comparison, 422, 436, .95f, Muted, 446);
		Label(Pack.Attribute, 422, Pack.Comparison.IsEmpty() ? 436 : 415, 1, Gold, 446);
	}
	auto Binding = [&](float L, float T, const FString& Keys, const FString& Action, FLinearColor Tint,
	                   float ActionWidth = 120.f) {
		const float W = Width(Keys, .9f) + 18;
		Box(L, T, W, 27, Tint);
		Box(L + 1, T + 1, W - 2, 24, Panel);
		Label(Keys, L + 9, T + 5, .9f, Tint, W - 15);
		Label(Action, L + W + 9, T + 3, 1.08f, Paper, ActionWidth);
	};
	if (Pack.UnspentPoints > 0)
	{
		Box(0, 463, 900, LevelRowHeight, FLinearColor(.10f, .12f, .10f));
		Box(0, 463, 4, LevelRowHeight, Gold);
		Label(TEXT("Level up"), 32, 467, 1.4f, Paper, 245);
		const FString Prompt = Pack.UnspentPoints == 1 ? TEXT("Spend your level point")
		                                               : FString::Printf(TEXT("Spend one of %d level points"),
		                                                                 Pack.UnspentPoints);
		Label(Prompt, 32, 495, 1.f, Gold, 260);
		Binding(330, 480, TEXT("1"), TEXT("+10 maximum health"), Gold, 220);
		Binding(610, 480, TEXT("2"), TEXT("+10 maximum stamina"), Gold, 220);
		Box(0, 463 + LevelRowHeight, 900, 1, Rule);
	}
	const float Footer = 477 + LevelRowHeight;
	if (Pack.TotalStacks)
	{
		Binding(32, Footer, TEXT("Left / Right"), TEXT("Category"), Muted);
		Binding(247, Footer, TEXT("Up / Down"), TEXT("Inspect"), Muted);
		if (!Pack.Action.IsEmpty())
			Binding(455, Footer, TEXT("E / Enter"), Pack.Action, Gold);
	}
	Binding(711, Footer, TEXT("Tab / Esc"), TEXT("Close"), Muted);
}
