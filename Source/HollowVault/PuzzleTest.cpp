#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "VaultFrameTimes.h"
#include "VaultTake.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTestInput.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "VaultHUD.h"
#include "VaultVitality.h"
#include "VaultHound.h"
#include "VaultWisp.h"
#include "VaultSentinel.h"
#include "VaultKeeper.h"
#include "EngineUtils.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace
{
using VaultWalk::EStep;
using VaultWalk::FStep;
using S = EStep;
const FStep MeetRuna[] = {{S::Wait, 1}, {S::Capture, 0, TEXT("Arrival.png")},
                          {S::X, 710},  {S::Y, -220},
                          {S::Speaker}, {S::Prompt, 0, TEXT("[E] Talk to Runa")},
                          {S::Use},     {S::Capture, 0, TEXT("Runa.png")},
                          {S::Use},     {S::Clue},
                          {S::Dismiss}, {S::Prompt, 0, TEXT("[E] Talk to Runa")},
                          {S::View},    {S::Y, 0}};
const FStep Approach[] = {
    {S::X, 1470},
    {S::Capture, 0, TEXT("Gate.png")},
    {S::Use},
    {S::Wait, 1.2},
    {S::X, 1880},
    {S::View, 12},
    {S::Capture, 0, TEXT("Chamber.png")},
    {S::View},
    {S::X, 2270},
    {S::Prompt, 0, TEXT("[E] Turn stone - Waves")},
    // Cycle through a full revolution and retry. Two presses during one turn advance once.
    {S::Use},
    {S::Wait, .12},
    {S::Use},
    {S::Wait, .6},
    {S::Prompt, 0, TEXT("[E] Turn stone - Peak")},
    {S::Use},
    {S::Wait, .5},
    {S::Use},
    {S::Wait, .5},
    {S::Use},
    {S::Wait, .5},
    {S::Prompt, 0, TEXT("[E] Turn stone - Waves")},
    {S::Y, -150},
    {S::Prompt, 0, TEXT("[E] Turn stone - Peak")},
    {S::Use},
    {S::Wait, .55},
    {S::Prompt, 0, TEXT("[E] Turn stone - Pine")},
    {S::Y, 0},
    {S::Use},
    {S::Wait, .55},
    {S::Use},
    {S::Wait, .55},
    {S::Use},
    {S::Wait, .55},
    {S::Prompt, 0, TEXT("[E] Turn stone - Sun")},
    // Two correct marks must leave a solid seal.
    {S::Y, 270},
    {S::X, 2730},
    {S::Y, 0},
    {S::X, 2850},
    {S::Prompt, 0, TEXT("Sealed - match the stones to the mural")},
    {S::Use},
    {S::Use},
    {S::Blocked},
    {S::Prompt, 0, TEXT("Sealed - match the stones to the mural")},
    {S::X, 2730},
    {S::Y, 270},
    {S::X, 2270},
    {S::Y, 150},
    {S::Prompt, 0, TEXT("[E] Turn stone - Sun")},
    {S::Capture, 0, TEXT("TurningStone.png")},
    {S::Y, 295, TEXT(""), {}, TEXT("Seal")},
    {S::X, 2340},
    {S::WatchSeal},
    {S::Wait, .65},
    {S::Capture, 0, TEXT("StoneSeal.png")},
    {S::AimRight},
    {S::Use},
    {S::Use},
    {S::WatchSeal},
    {S::Wait, .6},
    {S::SealGap},
    {S::Capture, 0, TEXT("Lifting.png")},
    {S::Wait, .4},
    {S::Capture, 0, TEXT("Dust.png")},
    {S::View},
    {S::X, 2730},
    {S::Y, 0},
    {S::Capture, 0, TEXT("Passage.png")},
};
const FStep WalkThroughSeal[] = {{S::X, 3100}, {S::Across}};
const FStep CentreAisle[] = {{S::Y, 0}};
const FStep CrossBridge[] = {
    {S::X, 3190},        {S::Capture, 0, TEXT("Cistern.png")},
    {S::X, 4600},        {S::X, 5550},
    {S::EyeHeight, 280}, {S::Capture, 0, TEXT("Bridge.png")},
    {S::X, 6750},        {S::EyeHeight, 280},
    {S::X, 7500},        {S::EyeHeight, 160},
};
const FStep CheckBridgeBar[] = {
    {S::X, 6250},
    {S::Y, 565},
    {S::EyeHeight, 480},
    {S::Turn, 90},
    {S::Prompt, 0, TEXT("Barred from the chapel")},
    {S::Use},
    {S::BarBlocked},
    {S::Prompt, 0, TEXT("Barred from the chapel")},
    {S::Capture, 0, TEXT("BarOutside.png")},
    {S::View},
    {S::Y, 0},
};
const FStep OpenOverlook[] = {
    {S::X, 4000},
    {S::Y, 1750},
    {S::Capture, 0, TEXT("Armoury.png")},
    {S::X, 5620},
    {S::EyeHeight, 160},
    {S::X, 6250},
    {S::Turn, -60},
    {S::Capture, 0, TEXT("Chapel.png")},
    {S::View},
    {S::Y, 845},
    {S::EyeHeight, 480},
    {S::Turn, -90},
    {S::Prompt, 0, TEXT("[E] Lift chapel bar")},
    {S::Use},
    {S::Wait, 1.15},
    {S::View},
    {S::Y, 540},
    {S::EyeHeight, 480},
    {S::Turn, -33},
    {S::Capture, 0, TEXT("Overlook.png")},
    {S::View},
    {S::Y, 0},
    {S::EyeHeight, 280},
};
const FStep BacktrackChapel[] = {
    // Backtrack across the opened shortcut and back down the optional wing to the bell.
    {S::Y, 845},  {S::Y, 1750}, {S::X, 4000}, {S::Y, 0}, {S::EyeHeight, 160}, {S::X, 3100},
    {S::X, 4000}, {S::Y, 1750}, {S::X, 6250}, {S::Y, 0}, {S::X, 7500},
};
const FStep BackToCamp[] = {
    // Return for missed supplies and cross again without another interaction.
    {S::X, 2730}, {S::Y, 270}, {S::X, 2270}, {S::Y, 0}, {S::Prompt},
    {S::Use},     {S::X, 590}, {S::Y, -90},  {S::Camp}, {S::Prompt, 0, TEXT("[E] Take Field journal")},
};
const FStep ToSeal[] = {{S::View},    {S::Y, 0}, {S::X, 2270}, {S::Y, 270},
                        {S::X, 2730}, {S::Y, 0}, {S::X, 3100}, {S::Across}};
const FStep Retreat[] = {{S::Capture, 0, TEXT("Burial.png")},
                         {S::X, 7580},
                         {S::Y, 235},
                         {S::X, 8600},
                         {S::Y, 0},
                         {S::X, 8660},
                         {S::Prompt, 0, TEXT("Bound to the keeper")},
                         {S::Use},
                         {S::GateBlocked},
                         {S::X, 8600},
                         {S::Y, -235},
                         {S::X, 7580},
                         {S::Y, 0},
                         {S::Wait, 6},
                         {S::X, 7750},
                         {S::Damage},
                         // Retrace the bridge and solved passage for the missed item.
                         {S::X, 5250},
                         {S::X, 2730},
                         {S::Y, 270},
                         {S::X, 2270},
                         {S::Y, 0},
                         {S::X, 590},
                         {S::Y, -90},
                         {S::Blade},
                         {S::Prompt, 0, TEXT("[E] Take Sunbrand")},
                         {S::Use},
                         {S::Pack},
                         {S::Enter},
                         {S::Pack},
                         {S::Draw},
                         {S::View},
                         {S::Y, 0},
                         {S::X, 2270},
                         {S::Y, 270},
                         {S::X, 2730},
                         {S::Y, 0},
                         {S::X, 3100}};
const FStep EmptyRetry[] = {{S::X, 7750}, {S::Walk}, {S::Wait, 16}, {S::Enter}, {S::Spent}, {S::Wait, 2}};
const FStep Supplies[] = {{S::X, 590}, {S::Y, -90}, {S::Tonic}, {S::Prompt, 0, TEXT("[E] Take Rowan tonic")},
                          {S::Use},    {S::Blade},  {S::Use},   {S::Draw},
                          {S::View},   {S::Y, 0}};
const FStep Failure[] = {{S::X, 7750},
                         {S::Damage},
                         {S::Pause},
                         {S::Power},
                         {S::Wait, .55},
                         {S::Release},
                         {S::Wait, .32},
                         {S::Hit, 1},
                         {S::Pack},
                         {S::FirstItem},
                         {S::Use},
                         {S::Drank},
                         {S::Pack},
                         {S::Draw},
                         {S::Pack},
                         {S::Wait, 16},
                         {S::Prompt, 0, TEXT("[Enter] Retry from the keeper approach")},
                         {S::Capture, 0, TEXT("Fallen.png")},
                         {S::Enter},
                         {S::Restored},
                         {S::Pack},
                         {S::NextItem},
                         {S::CheckPack},
                         {S::Capture, 0, TEXT("Restored.png")},
                         {S::Pack}};
const FStep CollectJournal[] = {{S::Use},     {S::Pack},      {S::NextItem}, {S::Use},    {S::ReadJournal},
                                {S::Dismiss}, {S::FirstItem}, {S::Dismiss},  {S::Prompt}, {S::Tonic},
                                {S::Prompt},  {S::Blade},     {S::Prompt}};
const FStep Victory[] = {{S::Pack},
                         {S::RememberLevel},
                         {S::Pack},
                         {S::X, 7750, TEXT(""), {}, TEXT("Keeper")},
                         {S::Wait, .65},
                         {S::Capture, 0, TEXT("Awake.png")},
                         {S::Wait, 1.25},
                         {S::Capture, 0, TEXT("Pursuit.png")},
                         {S::Wait, 1.6},
                         {S::Capture, 0, TEXT("Warning.png")},
                         {S::Guard},
                         {S::BlockedHit},
                         {S::Power},
                         {S::Wait, .55},
                         {S::Release},
                         {S::Wait, .32},
                         {S::Hit, 1},
                         {S::Capture, 0, TEXT("Recoil.png")},
                         // Crossing the retreat line preserves the wound.
                         {S::X, 7500},
                         {S::Wait, 5},
                         {S::X, 7750},
                         {S::Guard},
                         {S::BlockedHit},
                         {S::Power},
                         {S::Wait, .55},
                         {S::Release},
                         {S::Wait, .35},
                         {S::Hit},
                         {S::LevelNotice},
                         {S::Capture, 0, TEXT("Fall.png")},
                         {S::Wait, 1.4},
                         {S::Capture, 0, TEXT("Released.png")},
                         {S::X, 8950},
                         {S::X, 8500},
                         {S::X, 8950}};
class FWalkVault final : public IAutomationLatentCommand
{
public:
	FWalkVault(FAutomationTestBase& InTest, TConstArrayView<FStep> Steps, bool bMeasureBridge = false)
	    : Walk(Steps),
	      bProfileBridge(bMeasureBridge && FParse::Param(FCommandLine::Get(), TEXT("ProfileVault"))),
	      Test(InTest)
	{
	}
	bool Update() override
	{
		// A failed prerequisite can make the next Esc open Pause and freeze the route clock.
		if (Test.HasAnyErrors())
			return true;
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing player or HUD"));
			return true;
		}
		if (bProfileBridge)
		{
			const FVector Position = Player->GetPawn()->GetActorLocation();
			if (Position.X >= 5040 && Position.X <= 7400 && Position.Y < 700)
				BridgeFrames.Sample(Stage);
		}
		Take.Sample(Player);
		if (World->TimeSeconds < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		auto Use = [&]() {
			Key(EKeys::E, true);
			Key(EKeys::E, false);
		};
		const FStep& Step = Walk[Stage];
		Next = World->TimeSeconds + .22;
		if (Step.BeginTake && !Take.Recording())
			Take.Begin(Step.BeginTake, 9);
		switch (Step.Action)
		{
		case S::X:
		case S::ForwardToX:
		case S::JumpAtX:
		case S::Y: {
			const bool Forward = Step.Action != S::Y;
			const double Distance = Step.Value - (Forward ? Eye.X : Eye.Y);
			if (!Moving.IsValid())
			{
				// Going through the treasury turns us west on the village road. Hold W across the transition.
				Moving = Forward ? (Distance > 0 || Step.Action == S::ForwardToX ? EKeys::W : EKeys::S)
				                 : (Distance > 0 ? EKeys::D : EKeys::A);
				Deadline = World->TimeSeconds + 20;
				Key(Moving, true);
			}
			if (FMath::Abs(Distance) > 13)
			{
				if (World->TimeSeconds > Deadline)
				{
					Key(Moving, false);
					Test.AddError(FString::Printf(TEXT("Route stalled at step %d, eye %s, target %.0f"),
					                              Stage, *Eye.ToString(), Step.Value));
					return true;
				}
				Next = 0;
				return false;
			}
			if (Step.Action == S::JumpAtX)
			{
				Key(EKeys::SpaceBar, true);
				Next = 0;
				break;
			}
			Key(Moving, false);
			Moving = FKey();
			break;
		}
		case S::AwaitRetry:
			if (HUD->InteractionPrompt() != Step.Text)
			{
				if (!DeadlineDamage)
					DeadlineDamage = World->TimeSeconds + 90;
				if (World->TimeSeconds < DeadlineDamage)
				{
					Next = 0;
					return false;
				}
				Test.AddError(FString::Printf(TEXT("Expected defeat at %s, health %d"), *Eye.ToString(),
				                              HUD->Resources().Health));
				return true;
			}
			DeadlineDamage = 0;
			break;
		case S::BridgeParty: {
			int Hounds = 0, Sentinels = 0, Wisps = 0;
			for (TActorIterator<AActor> It(World); It; ++It)
			{
				const FVector Position = It->GetActorLocation();
				if (Position.X < 5000 || Position.X > 7400 || FMath::Abs(Position.Y) > 300 || It->IsHidden())
					continue;
				Hounds += It->IsA<AVaultHound>();
				Sentinels += It->IsA<AVaultSentinel>();
				Wisps += It->IsA<AVaultWisp>();
			}
			Test.TestEqual(TEXT("Hound on the direct crossing"), Hounds, Step.Value ? 0 : 1);
			Test.TestEqual(TEXT("A familiar sentinel can guard the bridge"), Sentinels, Step.Value ? 1 : 0);
			Test.TestEqual(TEXT("A familiar wisp can guard the bridge"), Wisps, Step.Value ? 1 : 0);
			break;
		}
		case S::Fight: {
			const FString Enemy(Step.Text);
			if (HUD->CombatPrompt() == Enemy + TEXT("   Hit   0 health"))
			{
				Key(EKeys::W, false);
				Player->SetControlRotation(FRotator::ZeroRotator);
				Opponent.Reset();
				FightDeadline = 0;
				break;
			}
			if (!FightDeadline)
			{
				bCapturedApproach = false;
				FightDeadline = World->TimeSeconds + 35;
				const UClass* Species = Enemy == TEXT("Vault hound") ? AVaultHound::StaticClass()
				                        : Enemy == TEXT("Root wisp") ? AVaultWisp::StaticClass()
				                                                     : AVaultSentinel::StaticClass();
				double Nearest = 700;
				for (TActorIterator<AActor> It(World); It; ++It)
				{
					const double Distance = FVector::Dist2D(It->GetActorLocation(), Eye);
					if (It->IsA(Species) && !It->IsHidden() && Distance < Nearest)
					{
						Opponent = *It;
						Nearest = Distance;
					}
				}
			}
			if (!Opponent.IsValid() || World->TimeSeconds > FightDeadline)
			{
				Key(EKeys::W, false);
				Test.AddError(FString::Printf(TEXT("Unable to defeat %s at %s: %s"), *Enemy, *Eye.ToString(),
				                              *HUD->CombatPrompt()));
				return true;
			}
			Player->SetControlRotation((Opponent->GetActorLocation() - Eye).Rotation());
			const double Distance = FVector::Dist2D(Opponent->GetActorLocation(), Eye);
			Key(EKeys::W, Distance > 130);
			// A positive distance requests one approach view as we cross it.
			if (Step.Value > 0 && !bCapturedApproach && Distance < Step.Value &&
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
			{
				const TCHAR* Shot = Opponent->IsA<AVaultHound>()  ? TEXT("BridgeHound.png")
				                    : Opponent->IsA<AVaultWisp>() ? TEXT("BridgeWisp.png")
				                                                  : TEXT("BridgeSentinel.png");
				FScreenshotRequest::RequestScreenshot(Shot, false, false);
				bCapturedApproach = true;
			}
			const bool Parry = Opponent->IsA<AVaultSentinel>();
			const bool Opening = !Parry || HUD->CombatPrompt() == TEXT("Blocked");
			if (Parry && World->TimeSeconds >= SwingAt &&
			    CastChecked<AVaultSentinel>(Opponent.Get())->Downswing() > 0)
			{
				Tap(EKeys::RightMouseButton);
				SwingAt = World->TimeSeconds + .27;
			}
			if (Opening && Distance < 170 && World->TimeSeconds >= SwingAt)
			{
				Tap(EKeys::LeftMouseButton);
				SwingAt = World->TimeSeconds + .51;
			}
			Next = 0;
			return false;
		}
		case S::Wait:
			Next = World->TimeSeconds + Step.Value;
			break;
		case S::Use:
			Use();
			Next = World->TimeSeconds + (bHoldGreeting ? 4.25 : .03);
			bHoldGreeting = false;
			break;
		case S::Portrait:
			Test.TestTrue(TEXT("Conversation moves closer to the speaker"),
			              FVector::Dist(Eye, Step.Target) < FVector::Dist(Approach, Step.Target) - 20);
			break;
		case S::ViewRestored:
			Test.TestTrue(TEXT("Leaving restores the original eye and aim"),
			              Approach.Equals(Eye, 1) && Aim.Equals(Look, .5));
			break;
		case S::Prompt:
			Approach = Eye;
			Aim = Look;
			if (Step.BeginTake && Take.Recording())
			{
				Next += 2;
				bHoldGreeting = true;
			}
			if (!Test.TestEqual(*FString::Printf(TEXT("Prompt at step %d, eye %s"), Stage, *Eye.ToString()),
			                    HUD->InteractionPrompt(), FString(Step.Text)))
				return true;
			break;
		case S::AimAt:
			Player->SetControlRotation((Step.Target - Eye).Rotation());
			break;
		case S::HealthAtCover:
			Test.TestEqual(TEXT("The chapel pillar shields the player"), HUD->Resources().Health, 100);
			break;
		case S::Exposed:
			if (!DeadlineDamage)
				DeadlineDamage = World->TimeSeconds + 12;
			if (HUD->Resources().Health == Health && World->TimeSeconds < DeadlineDamage)
			{
				Next = 0;
				return false;
			}
			Test.TestTrue(*Step.Text ? Step.Text : TEXT("A wisp projectile reaches the exposed player"),
			              HUD->Resources().Health < Health);
			DeadlineDamage = 0;
			Next = 0;
			break;
		case S::TonicDoses: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("The healed player sees one stack of banked Rowan tonic doses"),
			              HUD->Resources().Health == 100 && Page.Pack &&
			                  Page.Pack->Item == TEXT("Rowan tonic") &&
			                  Page.Rows.IsValidIndex(Page.Selected) &&
			                  Page.Rows[Page.Selected] ==
			                      FString::Printf(TEXT("Rowan tonic   x%d"), static_cast<int>(Step.Value)));
			break;
		}
		case S::Doses: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Both vials share one stack and full stamina preserves it"),
			              Page.Pack && Page.Pack->Item == TEXT("Stamina draught") &&
			                  Page.Pack->Attribute == TEXT("+40 stamina per dose") &&
			                  Page.Pack->Appraisal == TEXT("6 marks each") &&
			                  Page.Body.Contains(TEXT("full")) && Page.Rows.IsValidIndex(Page.Selected) &&
			                  Page.Rows[Page.Selected] == TEXT("Stamina draught   x2"));
			break;
		}
		case S::DrinkDraught:
			Energy = HUD->Resources().Stamina;
			Health = HUD->Resources().Health;
			Use();
			break;
		case S::DrankDraught:
			Test.TestTrue(TEXT("One dose restores depleted stamina and preserves health"),
			              HUD->Resources().Stamina > Energy + 15 && HUD->Resources().Health == Health &&
			                  HUD->MenuPage().Rows.Contains(TEXT("Stamina draught   x1")));
			break;
		case S::BankedDraught:
			Test.TestTrue(TEXT("Retry restores the last banked dose"),
			              HUD->MenuPage().Rows.Contains(TEXT("Stamina draught   x1")));
			break;
		case S::RememberHealth:
			Health = HUD->Resources().Health;
			break;
		case S::Sidestep:
			Key(EKeys::D, true);
			break;
		case S::StopSidestep:
			Key(EKeys::D, false);
			break;
		case S::StillSafe:
			Test.TestEqual(*Step.Text ? Step.Text
			                          : TEXT("Banked enemies stay defeated on returning after retry"),
			               HUD->Resources().Health, Health);
			break;
		case S::EarlySeedGuard:
		case S::BlockSeed: {
			Next = 0;
			const bool Early = Step.Action == S::EarlySeedGuard;
			if (World->TimeSeconds >= Deadline)
			{
				Test.AddError(TEXT("No guard result from the approaching seedlight"));
				return true;
			}
			if (!bPressedGuard)
			{
				const auto* Foe = HUD->FocusedFoe();
				const auto* Wisp = Foe ? Cast<AVaultWisp>(Foe->GetOwner()) : nullptr;
				const auto Seed = Wisp ? Wisp->Seedlight() : TOptional<FVector>();
				if (!Seed || FVector::Distance(*Seed, Eye) > Step.Value)
					return false;
				Test.TestEqual(TEXT("The seed must travel before it can hit"), HUD->Resources().Health,
				               Health);
				Key(EKeys::RightMouseButton, true);
				bPressedGuard = true;
				return false;
			}
			if (HUD->Resources().Health == Health && HUD->CombatPrompt() != TEXT("Blocked"))
				return false;
			Key(EKeys::RightMouseButton, false);
			Test.TestEqual(TEXT("Block the seed on approach"), HUD->CombatPrompt(),
			               FString(Early ? TEXT("Too early") : TEXT("Blocked")));
			Test.TestEqual(TEXT("Only the early hold takes damage"), HUD->Resources().Health,
			               Early ? Health - 12 : Health);
			Test.TestEqual(TEXT("Only the caught seed costs stamina"), HUD->Resources().Stamina,
			               Early ? 100.f : 85.f);
			bPressedGuard = false;
			break;
		}
		case S::WispFallen:
			Test.TestEqual(TEXT("Sunbrand reaches the hovering wisp from the steps"), HUD->CombatPrompt(),
			               FString(TEXT("Root wisp   Hit   0 health")));
			break;
		case S::OffHand: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Pack shows the expected off hand"), Pack && Pack->OffHand == Step.Text);
			break;
		}
		case S::ItemCategory: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Pack identifies the selected item's category"),
			              Pack && Pack->Category == Step.Text);
			break;
		}
		case S::MissingItem: {
			const auto Page = HUD->MenuPage();
			const FString Prefix = FString(Step.Text) + TEXT("   x");
			Test.TestTrue(*FString::Printf(TEXT("%s is absent from the pack"), Step.Text),
			              Page.Pack && !Page.Rows.ContainsByPredicate(
			                               [&](const FString& Row) { return Row.StartsWith(Prefix); }));
			break;
		}
		case S::Purse: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(*FString::Printf(TEXT("Purse shows %s"), Step.Text),
			              Pack && Pack->Purse == Step.Text);
			break;
		}
		case S::Appraisal: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("Selected item shows its value per unit"),
			              Pack && Pack->Appraisal == Step.Text);
			break;
		}
		case S::ChooseRow: {
			const auto Page = HUD->MenuPage();
			const int32 Row = Page.Rows.IndexOfByKey(FString(Step.Text));
			if (!Test.TestTrue(*FString::Printf(TEXT("Can choose '%s' in '%s'"), Step.Text, *Page.Title),
			                   Row != INDEX_NONE))
				return true;
			if (Page.Selected != Row)
			{
				Tap(Row > Page.Selected ? EKeys::Down : EKeys::Up);
				return false;
			}
			break;
		}
		case S::MenuRow: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(*FString::Printf(TEXT("Visible row '%s'"), Step.Text),
			              Page.Rows.Contains(Step.Text));
			if (Step.Value)
				Test.TestTrue(TEXT("The chosen row stays selected"),
				              Page.Rows.IsValidIndex(Page.Selected) && Page.Rows[Page.Selected] == Step.Text);
			break;
		}
		case S::MissingRow:
			Test.TestFalse(*FString::Printf(TEXT("Removed row '%s'"), Step.Text),
			               HUD->MenuPage().Rows.Contains(Step.Text));
			break;
		case S::SelectItem: {
			const auto Page = HUD->MenuPage();
			const int32 Row = Page.Rows.IndexOfByPredicate(
			    [&](const FString& Label) { return Label.StartsWith(FString(Step.Text) + TEXT("   x")); });
			if (!Test.TestTrue(*FString::Printf(TEXT("Can select %s in the open pack"), Step.Text),
			                   Page.Pack && Row != INDEX_NONE))
				return true;
			if (Page.Selected != Row)
			{
				Tap(Page.Selected < Row ? EKeys::Down : EKeys::Up);
				return false;
			}
			Test.TestEqual(TEXT("Selected item has matching details"), Page.Pack->Item, FString(Step.Text));
			break;
		}
		case S::ExhaustOnBridge:
			if (!Moving.IsValid())
			{
				Moving = EKeys::S;
				Key(EKeys::LeftShift, true);
				Key(Moving, true);
				Deadline = World->TimeSeconds + 8;
			}
			if (HUD->Resources().Stamina > 0 && World->TimeSeconds < Deadline)
			{
				Next = 0;
				return false;
			}
			Key(Moving, false);
			Key(EKeys::LeftShift, false);
			Moving = FKey();
			Test.TestTrue(TEXT("Sprinting back across the cleared bridge exhausts the player"),
			              HUD->Resources().Stamina == 0 && HUD->Resources().bExhausted);
			Tap(EKeys::Tab);
			Next = World->TimeSeconds + .03;
			break;
		case S::NoDraught:
			Test.TestTrue(TEXT("The last draught replenishes 40 stamina from empty and clears exhaustion"),
			              Energy == 0 && HUD->Resources().Stamina == 40 && !HUD->Resources().bExhausted &&
			                  HUD->Resources().Health == Health);
			Test.TestFalse(TEXT("Drinking the last dose clears its row"),
			               HUD->MenuPage().Rows.ContainsByPredicate(
			                   [](const FString& Row) { return Row.StartsWith(TEXT("Stamina draught")); }));
			break;
		case S::Hand: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Pack shows the selected main hand"),
			              Page.Pack && Page.Pack->MainHand == Step.Text);
			Test.TestEqual(TEXT("Checkpoint stack count"), Page.Rows.Num(), static_cast<int32>(Step.Value));
			break;
		}
		case S::AimRight:
			Player->SetControlRotation((FVector(2385, 150, 148) - Eye).Rotation());
			break;
		case S::SealGap: {
			// From the player's eye the floor beyond comes into view before the lintel.
			const FCollisionQueryParams Query(SCENE_QUERY_STAT(SealGap), false, Player->GetPawn());
			Test.TestFalse(TEXT("Can see under the rising slab"),
			               World->LineTraceTestByChannel(Eye, {3100, 0, 35}, ECC_Visibility, Query));
			Test.TestTrue(TEXT("The top of the passage is still blocked"),
			              World->LineTraceTestByChannel(Eye, {3100, 0, 260}, ECC_Visibility, Query));
			Next = 0;
			break;
		}
		case S::WatchSeal:
			Player->SetControlRotation((FVector(3000, 0, 213) - Eye).Rotation());
			break;
		case S::View:
			Player->SetControlRotation(FRotator(Step.Value, 0, 0));
			Next += .5;
			break;
		case S::Speaker:
			Player->SetControlRotation((FVector(795, -345, 94) - Eye).Rotation());
			Next += .6;
			break;
		case S::Clue:
			Test.TestTrue(TEXT("Runa explains the mural"), HUD->MenuPage().Body.Contains(TEXT("mural")));
			break;
		case S::ReadText: {
			const FString Body = HUD->MenuPage().Body;
			if (!Test.TestTrue(*FString::Printf(TEXT("Can read '%s' in '%s'"), Step.Text, *Body),
			                   Body.Contains(Step.Text)))
				return true;
			break;
		}
		case S::ReadJournal:
			Test.TestTrue(TEXT("Journal explains the order"),
			              HUD->MenuPage().Body.Contains(TEXT("left to right")));
			break;
		case S::Dismiss:
			if (Take.Recording())
				Next += 2.5;
			Tap(EKeys::Escape);
			break;
		case S::Camp:
			Player->SetControlRotation((FVector(572, -220, 81) - Eye).Rotation());
			Next += .5;
			break;
		case S::Capture:
			if ((FParse::Param(FCommandLine::Get(), TEXT("CaptureBelfry")) &&
			     FStringView(Step.Text).StartsWith(TEXT("Belfry"))) ||
			    (FParse::Param(FCommandLine::Get(), TEXT("CaptureCrab")) &&
			     FStringView(Step.Text).StartsWith(TEXT("Ferry"))) ||
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureChapel")) ||
			    (FParse::Param(FCommandLine::Get(), TEXT("CaptureCistern")) &&
			     FStringView(Step.Text).StartsWith(TEXT("Cistern"))) ||
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")) ||
			    (FParse::Param(FCommandLine::Get(), TEXT("CaptureRegistry")) &&
			     FStringView(Step.Text).StartsWith(TEXT("Registry"))) ||
			    FParse::Param(FCommandLine::Get(), TEXT("CapturePuzzle")) ||
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureGuardian")))
				FScreenshotRequest::RequestScreenshot(Step.Text, false, false);
			break;
		case S::Tonic:
			Player->SetControlRotation((FVector(629, -220, 86) - Eye).Rotation());
			break;
		case S::FirstItem:
			Tap(EKeys::Up);
			Next = World->TimeSeconds + .03;
			break;
		case S::NextItem:
			Tap(EKeys::Down);
			break;
		case S::Drank:
			Test.TestTrue(TEXT("Drinking heals and consumes the only tonic"),
			              HUD->Resources().Health == 100 &&
			                  !HUD->MenuPage().Rows.Contains(TEXT("Rowan tonic   x1")));
			break;
		case S::CheckPack: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Only checkpoint items return, equipped and drawn"),
			              Page.Rows.Num() == 2 && Page.Rows[0] == TEXT("Rowan tonic   x1") &&
			                  Page.Rows[1] == TEXT("Sunbrand   x1   Equipped") &&
			                  Page.Body.Contains(TEXT("Drawn")));
			break;
		}
		case S::Blade:
			Player->SetControlRotation((FVector(610, -254, 81) - Eye).Rotation());
			break;
		case S::HealthChoice:
			Tap(EKeys::One);
			break;
		case S::StaminaChoice:
			Tap(EKeys::Two);
			break;
		case S::Maxima:
			Test.TestEqual(TEXT("Maximum health shown in the pack"), HUD->Resources().MaxHealth,
			               static_cast<int32>(Step.Value));
			Test.TestEqual(TEXT("Maximum stamina shown in the pack"), HUD->Resources().MaxStamina,
			               FCString::Atoi(Step.Text));
			break;
		case S::FixtureWound:
			Tap(EKeys::H);
			break;
		case S::FullHealth:
			Test.TestEqual(TEXT("Health fills to the increased maximum"), HUD->Resources().Health,
			               HUD->Resources().MaxHealth);
			break;
		case S::FullStamina:
			Test.TestEqual(TEXT("Stamina fills to the increased maximum"), HUD->Resources().Stamina,
			               static_cast<float>(HUD->Resources().MaxStamina));
			Test.TestFalse(TEXT("Full stamina clears exhaustion"), HUD->Resources().bExhausted);
			Test.TestEqual(TEXT("Choosing stamina preserves the wound"), HUD->Resources().Health, 80);
			break;
		case S::RememberLevel: {
			const auto Pack = HUD->MenuPage().Pack;
			Test.TestTrue(TEXT("The pack shows the character level before the keeper"), Pack.IsSet());
			bCanLevel = Pack && !Pack->Progress.Contains(TEXT("XP capped"));
			break;
		}
		case S::LevelNotice:
			Test.TestTrue(
			    TEXT("Level notice leaves the player in control"),
			    (bCanLevel ? HUD->LevelNotice().Contains(TEXT("Level 3")) : HUD->LevelNotice().IsEmpty()) &&
			        HUD->MenuPage().Title.IsEmpty());
			break;
		case S::Progress: {
			const auto Page = HUD->MenuPage();
			Test.TestEqual(TEXT("Experience shown in the open pack"),
			               Page.Pack ? Page.Pack->Progress : FString(), FString(Step.Text));
			Test.TestEqual(TEXT("Level points available to spend in the pack"),
			               Page.Pack ? Page.Pack->UnspentPoints : INDEX_NONE, static_cast<int32>(Step.Value));
			break;
		}
		case S::Pack:
			Tap(EKeys::Tab);
			break;
		case S::Enter:
			Tap(EKeys::Enter);
			break;
		case S::Draw:
			Tap(EKeys::R);
			break;
		case S::Guard:
			// Exercise both directions across the normal and alternate encounters.
			if (Frost)
				Player->SetControlRotation(FRotator(0, 180, 0));
			Health = HUD->Resources().Health;
			Deadline = World->TimeSeconds + 12;
			Next = 0;
			break;
		case S::EarlySwing:
		case S::BlockedHit: {
			const bool Early = Step.Action == S::EarlySwing;
			if (HUD->CombatPrompt() != TEXT("Blocked") && HUD->Resources().Health == Health &&
			    World->TimeSeconds < Deadline)
			{
				if (!bPressedGuard)
				{
					auto Watch = [&](auto* Enemy) {
						const bool Cue = Early ? Enemy->RaiseFraction() >= .65f : Enemy->Downswing() > 0;
						if (Cue && FVector::Dist2D(Enemy->GetActorLocation(), Eye) < 200)
						{
							if (Early)
								Key(EKeys::RightMouseButton, true);
							else
								Tap(EKeys::RightMouseButton);
							bPressedGuard = true;
						}
					};
					for (TActorIterator<AVaultKeeper> It(World); It; ++It)
						Watch(*It);
					for (TActorIterator<AVaultSentinel> It(World); It; ++It)
						Watch(*It);
				}
				Next = 0;
				return false;
			}
			if (Early)
			{
				Key(EKeys::RightMouseButton, false);
				Test.TestEqual(TEXT("Holding from the lift expires before contact"), HUD->CombatPrompt(),
				               FString(TEXT("Too early")));
				Test.TestEqual(TEXT("An early guard takes the full blow"), HUD->Resources().Health,
				               Health - int32(Step.Value));
				Test.TestEqual(TEXT("The expired guard costs nothing"), HUD->Resources().Stamina, 100.f);
				bPressedGuard = false;
				break;
			}
			Test.TestTrue(TEXT("Blocking an incoming blow preserves health"),
			              HUD->CombatPrompt().Contains(TEXT("Blocked")) && HUD->Resources().Health == Health);
			if (Step.Value)
				Test.TestEqual(TEXT("The equipped guard spends the indicated stamina on contact"),
				               HUD->Resources().Stamina, static_cast<float>(100 - Step.Value));
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureGuardian")))
				FScreenshotRequest::RequestScreenshot(TEXT("Guard.png"), false, false);
			bPressedGuard = false;
			if (Frost)
				Player->SetControlRotation(FRotator::ZeroRotator);
			break;
		}
		case S::Power:
			Key(EKeys::LeftMouseButton, true);
			break;
		case S::Release:
			Key(EKeys::LeftMouseButton, false);
			Next = World->TimeSeconds + .03;
			break;
		case S::Hit:
			Next = 0;
			Test.TestEqual(TEXT("Keeper health after contact"), HUD->CombatPrompt(),
			               FString::Printf(TEXT("%s   Hit   %d health"),
			                               Frost ? TEXT("Frost keeper") : TEXT("Barrow keeper"),
			                               Step.Value > 0 ? (Frost ? 20 : 45) : 0));
			break;
		case S::Damage:
			if (!DeadlineDamage)
			{
				Health = HUD->Resources().Health;
				DeadlineDamage = World->TimeSeconds + 12;
			}
			if (HUD->Resources().Health == Health && World->TimeSeconds < DeadlineDamage)
			{
				Next = 0;
				return false;
			}
			Test.TestEqual(TEXT("First keeper impact"), HUD->Resources().Health, Health - (Frost ? 12 : 20));
			DeadlineDamage = 0;
			break;
		case S::Pause:
			// Only real time advances while the keeper is frozen.
			Next = 0;
			if (!PauseUntil)
			{
				Health = HUD->Resources().Health;
				PauseUntil = World->RealTimeSeconds + 4;
				Tap(EKeys::Escape);
				return false;
			}
			if (bCheckingQuit)
			{
				Test.TestTrue(TEXT("Quit asks before ending the session"),
				              HUD->MenuPage().Kind == EVaultPage::Notice && Player->IsPaused());
				Tap(EKeys::Escape);
				bCheckingQuit = false;
				return false;
			}
			if (World->RealTimeSeconds < PauseUntil)
			{
				if (!bTriedInput)
				{
					bTriedInput = true;
					Tap(EKeys::Tab);
					Tap(EKeys::E);
					if (FParse::Param(FCommandLine::Get(), TEXT("CaptureGuardian")))
						FScreenshotRequest::RequestScreenshot(TEXT("Pause.png"), false, false);
				}
				if (!bTestedQuit && World->RealTimeSeconds > PauseUntil - 2)
				{
					Tap(EKeys::Q);
					bCheckingQuit = bTestedQuit = true;
				}
				return false;
			}
			Test.TestTrue(
			    TEXT("Pause identifies draw and stow for all three main hands"),
			    HUD->MenuPage().Combat.Contains(FVaultBinding{TEXT("R"), TEXT("Draw or stow weapon")}));
			Test.TestTrue(TEXT("Controls describe a timed tap"),
			              HUD->MenuPage().Combat.Contains(
			                  FVaultBinding{TEXT("Right click"), TEXT("Block just before impact")}));
			if (*Step.Text)
				Test.TestTrue(TEXT("Pause gives directions from the village"),
				              HUD->MenuPage().Body.Contains(Step.Text));
			Test.TestTrue(TEXT("Escape shows controls and freezes incoming damage despite menu input"),
			              HUD->MenuPage().Title == TEXT("Paused") &&
			                  HUD->MenuPage().Help.Contains(FVaultBinding{TEXT("Esc"), TEXT("Resume")}) &&
			                  HUD->Resources().Health == Health);
			Tap(EKeys::Escape);
			break;
		case S::Sprint:
			Key(EKeys::LeftShift, true);
			break;
		case S::Walk:
			Key(EKeys::SpaceBar, false);
			Key(EKeys::LeftShift, false);
			break;
		case S::Spent:
			Test.TestTrue(TEXT("Retry restores the sprint cost at the seal"),
			              FMath::Abs(Eye.X - 7500) < 10 && HUD->Resources().Stamina > 75 &&
			                  HUD->Resources().Stamina < 100);
			break;
		case S::RecordLandingHealth:
			LandingHealth = HUD->Resources().Health;
			break;
		case S::Restored:
			Test.TestTrue(TEXT("Retry returns to the active safe landing"),
			              FMath::Abs(Eye.X - (Step.Value ? Step.Value : 7500)) < 10 &&
			                  FMath::Abs(Eye.Y - Step.Target.Y) < 10 &&
			                  Look.Equals(FRotator::ZeroRotator, 1) &&
			                  HUD->Resources().Health == LandingHealth && HUD->Resources().Stamina == 100 &&
			                  HUD->MenuPage().Title.IsEmpty());
			break;
		case S::GateBlocked:
		case S::Blocked:
			if (!Moving.IsValid())
			{
				Moving = EKeys::W;
				Key(Moving, true);
				Next += 1;
				return false;
			}
			Key(Moving, false);
			Moving = FKey();
			if (Step.Value)
				Test.TestTrue(TEXT("The closed gate stops the player at its face"),
				              FMath::Abs(Eye.X - Step.Value) < 18);
			else
				Test.TestTrue(TEXT("Locked passage blocks movement"), Step.Action == S::GateBlocked
				                                                          ? Eye.X > 8700 && Eye.X < 8800
				                                                          : Eye.X > 2870 && Eye.X < 3000);
			break;
		case S::Turn:
			Player->SetControlRotation(FRotator(0, Step.Value, 0));
			Next += .5;
			break;
		case S::BarBlocked:
			if (!Moving.IsValid())
			{
				Moving = EKeys::W;
				Key(Moving, true);
				Next += 1;
				return false;
			}
			Key(Moving, false);
			Moving = FKey();
			Test.TestTrue(TEXT("Overlook face cannot open or cross the chapel bar"),
			              Eye.Y > 590 && Eye.Y < 700);
			break;
		case S::EyeHeight:
			Test.TestTrue(*FString::Printf(TEXT("Walk to floor below eye height %.0f, eye %s"), Step.Value,
			                               *Eye.ToString()),
			              FMath::Abs(Eye.Z - Step.Value) < 25);
			break;
		case S::Across:
			Test.TestTrue(TEXT("Walk through raised seal"), Eye.X > 3050 && Eye.Z > 140);
			break;
		}
		if (++Stage != Walk.Num())
			return false;
		if (bProfileBridge)
			BridgeFrames.Report(Test, TEXT("BridgeFrame"));
		return true;
	}

private:
	double PauseUntil = 0;
	bool bCheckingQuit = false, bTestedQuit = false;
	bool bTriedInput = false;
	bool bCanLevel = false;
	bool bPressedGuard = false;
	bool bCapturedApproach = false;
	int32 Health = 0;
	float Energy = 0;
	const bool Frost = FParse::Param(FCommandLine::Get(), TEXT("FrostKeeper"));
	TConstArrayView<FStep> Walk;
	bool bProfileBridge;
	FVaultFrameTimes BridgeFrames;
	FVaultTake Take;
	bool bHoldGreeting = false;
	FVector Approach = FVector::ZeroVector;
	FRotator Aim = FRotator::ZeroRotator;
	FKey Moving;
	int32 LandingHealth = 100;
	TWeakObjectPtr<AActor> Opponent;
	double FightDeadline = 0, SwingAt = 0;
	double DeadlineDamage = 0;
	double Deadline = 0;
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
};
} // namespace
void VaultWalk::QueueSteps(FAutomationTestBase& Test, TConstArrayView<FStep> Steps)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Steps));
}
void VaultWalk::QueueToSquare(FAutomationTestBase& Test)
{
	static const FStep Out[] = {{S::View}, {S::Y, 0}, {S::X, 2730},  {S::Y, 270},        {S::X, 2270},
	                            {S::Y, 0}, {S::X, 0}, {S::X, -2700}, {S::EyeHeight, 455}};
	QueueSteps(Test, Out);
}
void VaultWalk::QueueToCistern(FAutomationTestBase& Test)
{
	static const FStep In[] = {{S::View}, {S::Y, 0}, {S::X, 0}, {S::EyeHeight, 155}};
	QueueSteps(Test, In);
	QueueSteps(Test, ToSeal);
}
void VaultWalk::QueueCisternWithSupplies(FAutomationTestBase& Test)
{
	QueueSteps(Test, Supplies);
	QueueApproach(Test);
	QueueHound(Test);
}
void VaultWalk::QueueTollhouse(FAutomationTestBase& Test)
{
	QueueGreeting(Test);
	QueueCisternWithSupplies(Test);
	static const FStep Enter[] = {{S::Y, 0}, {S::X, 4000}, {S::Y, -1390}};
	QueueSteps(Test, Enter);
}
void VaultWalk::QueueArmouryRetry(FAutomationTestBase& Test)
{
	static const FStep Fall[] = {
	    {S::View},
	    {S::Y, 1730},
	    {S::X, 4750},
	    {S::RememberHealth},
	    {S::Exposed, 0, TEXT("The sentinel strikes at the forge")},
	    {S::X, 4270},
	    {S::RememberHealth},
	    {S::Exposed, 0, TEXT("The sentinel follows beyond its watch range and strikes again")},
	    {S::X, 4090},
	    {S::Wait, 5},
	    {S::X, 4470},
	    {S::RememberHealth},
	    {S::Wait, 3},
	    {S::StillSafe, 0, TEXT("Withdrawing past the aisle ends pursuit on the next approach")},
	    {S::X, 4750},
	    {S::AwaitRetry, 0, TEXT("[Enter] Retry from the armoury entrance")},
	    {S::Enter},
	    {S::Restored, 4000, TEXT(""), {0, 1070, 0}}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Fall));
}
void VaultWalk::QueueGreeting(FAutomationTestBase& Test)
{
	QueueDescent(Test);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, MeetRuna));
}
void VaultWalk::QueueApproach(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Approach));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, WalkThroughSeal));
}
void VaultWalk::QueueVictory(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Victory));
}
void VaultWalk::QueueEncounter(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Retreat));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, CrossBridge));
	static const FStep Sweeps[] = {{S::X, 7750},        {S::Guard},   {S::EarlySwing, 20}, {S::Guard},
	                               {S::BlockedHit, 15}, {S::X, 7500}, {S::Wait, 5}};
	if (!FParse::Param(FCommandLine::Get(), TEXT("FrostKeeper")))
		QueueSteps(Test, Sweeps);
	QueueVictory(Test);
}
void VaultWalk::QueueGuardPairs(FAutomationTestBase& Test)
{
	// The sparring-floor retry leaves the pack open with Sunbrand and shield restored.
	// Revisit the defeated sentinel and cross the restored grille in both directions.
	static const FStep RetreatToPack[] = {
	    {S::Pack},
	    {S::X, 4770},
	    {S::RememberHealth},
	    {S::Wait, 3},
	    {S::StillSafe, 0, TEXT("Sparring-floor retry leaves the rack sentinel defeated")},
	    {S::X, 5150},
	    {S::Y, 1860},
	    {S::Y, 1750},
	    {S::X, 4950},
	    {S::Pack},
	    {S::Wait, .1}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, RetreatToPack));
	static const FStep Axe[] = {
	    {S::SelectItem, 0, TEXT("Hand axe")}, {S::Use}, {S::Hand, 4, TEXT("Hand axe")}};
	static const FStep Dagger[] = {
	    {S::SelectItem, 0, TEXT("Cistern dagger")}, {S::Use}, {S::Hand, 4, TEXT("Cistern dagger")}};
	static const FStep RemoveShield[] = {
	    {S::SelectItem, 0, TEXT("Round shield")}, {S::Use}, {S::OffHand, 0, TEXT("Empty")}};
	static const FStep Shield[] = {{S::OffHand, 0, TEXT("Round shield")}};
	static const FStep Empty[] = {{S::OffHand, 0, TEXT("Empty")}};
	static const FStep ShieldCost[] = {{S::Pack},    {S::Draw},  {S::Wait, .8},
	                                   {S::X, 5505}, {S::Guard}, {S::BlockedHit, 6}};
	static const FStep BladeCost[] = {{S::Pack},    {S::Draw},  {S::Wait, .8},
	                                  {S::X, 5505}, {S::Guard}, {S::BlockedHit, 15}};
	static const FStep Recover[] = {{S::X, 4950}, {S::Wait, 3}, {S::Pack}, {S::Wait, .1}};
	for (bool WithShield : {true, false})
	{
		if (!WithShield)
			ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, RemoveShield));
		for (TConstArrayView<FStep> Weapon : {MakeArrayView(Axe), MakeArrayView(Dagger)})
		{
			ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Weapon));
			ADD_LATENT_AUTOMATION_COMMAND(
			    FWalkVault(Test, WithShield ? MakeArrayView(Shield) : MakeArrayView(Empty)));
			ADD_LATENT_AUTOMATION_COMMAND(
			    FWalkVault(Test, WithShield ? MakeArrayView(ShieldCost) : MakeArrayView(BladeCost)));
			ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Recover));
		}
	}
	// End with the same dagger against two successive blows from the practice sentinel.
	static const FStep Mace[] = {{S::Pack},           {S::Wait, .8}, {S::X, 5505},       {S::Guard},
	                             {S::EarlySwing, 24}, {S::Guard},    {S::BlockedHit, 15}};
	QueueSteps(Test, Mace);
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTollhouseTest, "HollowVault.Tollhouse",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTollhouseTest::RunTest(const FString&)
{
	VaultWalk::QueueGreeting(*this);
	static const FStep RevisitRuna[] = {{S::Y, -220},
	                                    {S::Speaker},
	                                    {S::Use},
	                                    {S::NextItem},
	                                    {S::Use},
	                                    {S::ReadText, 0, TEXT("my brother")},
	                                    {S::ReadText, 0, TEXT("last ferry")},
	                                    {S::Dismiss},
	                                    {S::View},
	                                    {S::Y, 0}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, RevisitRuna));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Supplies));
	VaultWalk::QueueApproach(*this);
	VaultWalk::QueueHound(*this);
	static const FStep Visit[] = {{S::Y, 0},
	                              {S::X, 4000},
	                              {S::Y, -1390},
	                              {S::X, 4320},
	                              {S::AimAt, 0, TEXT(""), {4320, -1490, 99}},
	                              {S::Prompt},
	                              {S::View},
	                              {S::X, 4210},
	                              {S::AimAt, 0, TEXT(""), {4210, -1490, 95}},
	                              {S::Prompt, 0, TEXT("[E] Read boarding tally")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("twelve")},
	                              {S::ReadText, 0, TEXT("passenger roll")},
	                              {S::Dismiss},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("twelve")},
	                              {S::Dismiss},
	                              {S::View},
	                              {S::X, 4050},
	                              {S::Y, -1600},
	                              {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
	                              {S::Prompt, 0, TEXT("[E] Talk to Mara"), {}, TEXT("Mara")},
	                              {S::Use},
	                              {S::Wait, .45},
	                              {S::Portrait, 0, TEXT(""), {4210, -1580, 112}},
	                              {S::ReadText, 0, TEXT("twelve fares")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("Flooded Lock")},
	                              {S::ReadText, 0, TEXT("Registry")},
	                              {S::Dismiss},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("twelve fares")},
	                              {S::Dismiss},
	                              {S::ViewRestored},
	                              {S::View},
	                              {S::Y, -1870},
	                              {S::X, 3580},
	                              {S::AimAt, 0, TEXT(""), {3580, -1980, 150}},
	                              {S::Prompt, 0, TEXT("[E] Read Flooded Lock sign")},
	                              {S::View},
	                              {S::X, 4090},
	                              {S::AimAt, 0, TEXT(""), {4090, -1980, 150}},
	                              {S::Prompt, 0, TEXT("[E] Read Registry sign")},
	                              {S::View},
	                              {S::X, 4000},
	                              {S::Y, 0},
	                              {S::X, 5500},
	                              {S::Y, -152},
	                              {S::AimAt, 0, TEXT(""), {5500, -254, 190}},
	                              {S::Prompt, 0, TEXT("[E] Read ferry stone")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("blank")},
	                              {S::Dismiss}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Visit));
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDirectRouteTest, "HollowVault.RouteDirect",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FDirectRouteTest::RunTest(const FString&)
{
	VaultWalk::QueueGreeting(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Supplies));
	VaultWalk::QueueApproach(*this);
	VaultWalk::QueueHound(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CentreAisle));
	static const FStep Span[] = {{S::X, 6080},
	                             {S::BridgeParty},
	                             {S::Fight, 245, TEXT("Vault hound")},
	                             {S::Y, 0},
	                             {S::Pack},
	                             {S::Hand, 2, TEXT("Sunbrand")},
	                             {S::Progress, 1, TEXT("Level 2    75 / 100 XP")},
	                             {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Span));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CheckBridgeBar));
	// Return from the barred overlook across the bridge, then finish on the direct route.
	static const FStep ReturnToBell[] = {{S::X, 3100}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, ReturnToBell));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CrossBridge));
	VaultWalk::QueueVictory(*this);
	VaultWalk::QueueDeparture(*this);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChapelEncounterTest, "HollowVault.Chapel",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FChapelEncounterTest::RunTest(const FString&)
{
	static const FStep Visit[] = {
	    {S::X, 5630},
	    {S::Y, 1625},
	    {S::X, 6150},
	    {S::AwaitRetry, 0, TEXT("[Enter] Retry from the chapel entrance")},
	    {S::Enter},
	    {S::Restored, 5500, TEXT(""), {0, 1750, 0}},
	    {S::Wait, .5},
	    {S::Draw},
	    {S::X, 5630},
	    {S::Y, 1625},
	    {S::Wait, 5},
	    {S::HealthAtCover},
	    {S::X, 6150},
	    {S::AimAt, 0, TEXT(""), {6150, 1100, 400}},
	    // The first shot may miss a moving player. Stand still for two identical lines of flight.
	    {S::RememberHealth},
	    {S::Exposed},
	    {S::Guard, 0, TEXT(""), {}, TEXT("Wisp")},
	    {S::EarlySeedGuard, 300},
	    {S::Guard},
	    {S::BlockSeed, 140},
	    {S::Wait, 2.78},
	    {S::Capture, 0, TEXT("WispLight.png")},
	    {S::Wait, .20},
	    {S::Sidestep},
	    {S::Capture, 0, TEXT("WispFlight.png")},
	    {S::StopSidestep},
	    {S::View},
	    {S::X, 6150},
	    {S::Y, 1220},
	    {S::AimAt, 0, TEXT(""), {6150, 1100, 400}},
	    {S::Power},
	    {S::Wait, .6},
	    {S::Release},
	    {S::Wait, .32},
	    {S::WispFallen},
	    {S::Pack},
	    {S::Progress, 0, TEXT("Level 1    25 / 100 XP")},
	    {S::Pack},
	    {S::View},
	    {S::X, 6450},
	    {S::Y, 850},
	    {S::AimAt, 0, TEXT(""), {6830, 850, 480}},
	    {S::Capture, 0, TEXT("RootApse.png")},
	    {S::View},
	    {S::X, 6650},
	    {S::Prompt, 0, TEXT("[E] Discover the root shrine")},
	    {S::Use},
	    {S::Prompt, 0, TEXT("Root shrine remembered")},
	    {S::Use},
	    {S::Pack},
	    {S::Progress, 0, TEXT("Level 1    50 / 100 XP")},
	    {S::Pack},
	    {S::AimAt, 0, TEXT(""), {6756, 795, 398}},
	    {S::Prompt, 0, TEXT("[E] Take Stamina draught")},
	    {S::Use},
	    {S::AimAt, 0, TEXT(""), {6756, 830, 398}},
	    {S::Prompt, 0, TEXT("[E] Take Stamina draught")},
	    {S::Use},
	    {S::Pack},
	    {S::NextItem},
	    {S::Use},
	    {S::Doses},
	    {S::Pack},
	    {S::View},
	    {S::Sprint},
	    {S::X, 6250},
	    {S::Walk},
	    {S::Pack},
	    {S::DrinkDraught},
	    {S::DrankDraught},
	    {S::Pack},
	    {S::Turn, -90},
	    {S::Prompt, 0, TEXT("[E] Lift chapel bar")},
	    {S::Capture, 0, TEXT("ChapelBar.png")},
	    {S::Use},
	    {S::Prompt},
	    {S::Use},
	    {S::Wait, 1.2},
	    {S::View},
	    {S::Y, 530},
	    {S::Turn, 90},
	    {S::Prompt},
	    {S::View},
	    {S::EyeHeight, 480},
	    {S::Y, 0},
	    {S::EyeHeight, 280},
	};
	static const FStep BankAndReturn[] = {
	    {S::X, 7500},
	    {S::Sprint},
	    {S::X, 7750},
	    {S::Walk},
	    {S::Pack},
	    {S::Use},
	    {S::Pack},
	    {S::Wait, 24},
	    {S::Prompt, 0, TEXT("[Enter] Retry from the keeper approach")},
	    {S::Enter},
	    {S::Pack},
	    {S::Progress, 0, TEXT("Level 1    50 / 100 XP")},
	    {S::BankedDraught},
	    {S::Pack},
	    {S::X, 6250},
	    {S::Y, 850},
	    {S::EyeHeight, 480},
	    {S::X, 6450},
	    {S::RememberHealth},
	    {S::Wait, 8},
	    {S::StillSafe},
	    {S::X, 6650},
	    {S::Prompt, 0, TEXT("Root shrine remembered")},
	    {S::AimAt, 0, TEXT(""), {6756, 795, 398}},
	    {S::Prompt},
	    {S::AimAt, 0, TEXT(""), {6756, 830, 398}},
	    {S::Prompt},
	};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Visit));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, BankAndReturn));
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FChapelRouteTest, "HollowVault.RouteChapel",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FChapelRouteTest::RunTest(const FString&)
{
	if (FParse::Param(FCommandLine::Get(), TEXT("ProfileVault")) &&
	    !TestEqual(TEXT("Profile viewport is native 2560 by 1440"),
	               GEngine->GameViewport->Viewport->GetSizeXY(), FIntPoint(2560, 1440)))
		return false;
	VaultWalk::QueueGreeting(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Supplies));
	VaultWalk::QueueApproach(*this);
	VaultWalk::QueueHound(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CentreAisle));
	static const FStep Wing[] = {{S::X, 3200},
	                             {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                             {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	                             {S::Use},
	                             {S::View},
	                             {S::X, 4000},
	                             {S::Y, 1730},
	                             {S::X, 4520},
	                             {S::Fight, 0, TEXT("Oathbound sentinel")},
	                             {S::Y, 1730},
	                             {S::X, 5150},
	                             {S::Y, 1855},
	                             {S::AimAt, 0, TEXT(""), {5090, 1940, 90}},
	                             {S::Prompt, 0, TEXT("[E] Take Hand axe")},
	                             {S::Use},
	                             {S::AimAt, 0, TEXT(""), {5190, 1940, 85}},
	                             {S::Prompt, 0, TEXT("[E] Take Round shield")},
	                             {S::Use},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Round shield")},
	                             {S::Use},
	                             {S::OffHand, 0, TEXT("Round shield")},
	                             {S::Pack},
	                             {S::View},
	                             {S::Y, 1750},
	                             {S::X, 6150},
	                             {S::Y, 1260},
	                             {S::Fight, 0, TEXT("Root wisp")},
	                             {S::X, 6450},
	                             {S::Y, 850},
	                             {S::X, 6650},
	                             {S::Prompt, 0, TEXT("[E] Discover the root shrine")},
	                             {S::Use},
	                             {S::Prompt, 0, TEXT("Root shrine remembered")},
	                             {S::Use},
	                             {S::AimAt, 0, TEXT(""), {6756, 795, 398}},
	                             {S::Prompt, 0, TEXT("[E] Take Stamina draught")},
	                             {S::Use},
	                             {S::View},
	                             {S::X, 6250},
	                             {S::Turn, -90},
	                             {S::Prompt, 0, TEXT("[E] Lift chapel bar")},
	                             {S::Use},
	                             {S::Wait, 1.15},
	                             {S::View},
	                             {S::Y, 540},
	                             {S::EyeHeight, 480},
	                             {S::Turn, -33},
	                             {S::Capture, 0, TEXT("Overlook.png")},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::BridgeParty, 1},
	                             {S::Fight, 245, TEXT("Root wisp")},
	                             {S::Fight, 245, TEXT("Oathbound sentinel")},
	                             {S::Y, 0},
	                             {S::X, 6250},
	                             {S::Pack},
	                             {S::Progress, 2, TEXT("Level 3    XP capped")},
	                             {S::HealthChoice},
	                             {S::Maxima, 110, TEXT("100")},
	                             {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Wing, true));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, BacktrackChapel));
	static const FStep RetryAtKeeper[] = {{S::RecordLandingHealth},
	                                      {S::Pack},
	                                      {S::SelectItem, 0, TEXT("Stamina draught")},
	                                      {S::StaminaChoice},
	                                      {S::Maxima, 110, TEXT("110")},
	                                      {S::Pack},
	                                      {S::ExhaustOnBridge},
	                                      {S::DrinkDraught},
	                                      {S::NoDraught},
	                                      {S::Pack},
	                                      {S::X, 7750},
	                                      {S::AwaitRetry, 0, TEXT("[Enter] Retry from the keeper approach")},
	                                      {S::Enter},
	                                      {S::Restored, 7500},
	                                      {S::Pack},
	                                      {S::Progress, 1, TEXT("Level 3    XP capped")},
	                                      {S::Maxima, 110, TEXT("100")},
	                                      {S::BankedDraught},
	                                      {S::Hand, 6, TEXT("Sunbrand")},
	                                      {S::OffHand, 0, TEXT("Round shield")},
	                                      {S::Pack}};
	for (int32 Attempt = 0; Attempt < 2; ++Attempt)
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, RetryAtKeeper));
	VaultWalk::QueueVictory(*this);
	VaultWalk::QueueDeparture(*this);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleTest, "HollowVault.Puzzle",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FPuzzleTest::RunTest(const FString&)
{
	VaultWalk::QueueDescent(*this);
	static const FStep NewCharacter[] = {
	    {S::Pack}, {S::Progress, 0, TEXT("Level 1    0 / 100 XP")}, {S::Pack}};
	static const FStep Solved[] = {{S::Pack}, {S::Progress, 1, TEXT("Level 2    0 / 100 XP")}, {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, NewCharacter));
	VaultWalk::QueueApproach(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Solved));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, BackToCamp));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, ToSeal));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Solved));
	return true;
}
void VaultWalk::QueueRetryVictory(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Supplies));
	QueueApproach(Test);
	QueueHound(Test);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, CentreAisle));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, CrossBridge));
	for (int Attempt = 0; Attempt < 2; ++Attempt)
	{
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, Failure));
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, BackToCamp));
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, CollectJournal));
		// Close the gate after banking the keeper approach. The next retry must
		// reopen it for the second trip back to the journal without another E.
		if (Attempt == 0)
		{
			static const FStep ShutGate[] = {{S::View},
			                                 {S::Y, 0},
			                                 {S::X, 1870},
			                                 {S::AimAt, 0, TEXT(""), {1790, -110, 145}},
			                                 {S::Prompt, 0, TEXT("[E] Close door")},
			                                 {S::Use},
			                                 {S::Wait, 1.1},
			                                 {S::View},
			                                 {S::X, 1740},
			                                 {S::Turn, 180},
			                                 {S::Prompt, 0, TEXT("[E] Open door")}};
			ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, ShutGate));
		}
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, ToSeal));
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(Test, CrossBridge));
	}
	QueueVictory(Test);
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FProgressionTest, "HollowVault.Progression",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FProgressionTest::RunTest(const FString&)
{
	static const FStep Deferred[] = {{S::FixtureWound},
	                                 {S::Pack},
	                                 {S::Progress, 2, TEXT("Level 3    XP capped")},
	                                 {S::Maxima, 100, TEXT("100")},
	                                 {S::Capture, 0, TEXT("LevelChoices.png")},
	                                 {S::HealthChoice},
	                                 {S::Progress, 1, TEXT("Level 3    XP capped")},
	                                 {S::Maxima, 110, TEXT("100")},
	                                 {S::FullHealth},
	                                 {S::Pack},
	                                 {S::FixtureWound},
	                                 {S::X, 7500},
	                                 {S::ExhaustOnBridge},
	                                 {S::StaminaChoice},
	                                 {S::FullStamina},
	                                 {S::Maxima, 110, TEXT("110")},
	                                 {S::Use},
	                                 {S::FullHealth},
	                                 {S::Pack},
	                                 {S::Pack},
	                                 {S::HealthChoice},
	                                 {S::StaminaChoice},
	                                 {S::Maxima, 110, TEXT("110")},
	                                 {S::Progress, 0, TEXT("Level 3    XP capped")},
	                                 {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Supplies));
	VaultWalk::QueueApproach(*this);
	VaultWalk::QueueHound(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CentreAisle));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CrossBridge));
	VaultWalk::QueueVictory(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Deferred));
	// The resource fixture's wound key permits defeat after the vault's last enemy has fallen.
	static const FStep RetryAfterVictory[] = {{S::FixtureWound},
	                                          {S::FixtureWound},
	                                          {S::FixtureWound},
	                                          {S::FixtureWound},
	                                          {S::Prompt, 0, TEXT("[Enter] Retry from the keeper approach")},
	                                          {S::Enter},
	                                          {S::Restored},
	                                          {S::Pack},
	                                          {S::Maxima, 100, TEXT("100")},
	                                          {S::Progress, 1, TEXT("Level 2    50 / 100 XP")},
	                                          {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, RetryAfterVictory));
	VaultWalk::QueueVictory(*this);
	static const FStep Reclaimed[] = {{S::Pack}, {S::Progress, 2, TEXT("Level 3    XP capped")}, {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Reclaimed));
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCisternTest, "HollowVault.Cistern",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCisternTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Supplies));
	VaultWalk::QueueApproach(*this);
	static const FStep DrinkTonic[] = {{S::Pack}, {S::Use}, {S::TonicDoses, 3}, {S::Pack}, {S::FixtureWound},
	                                   {S::Pack}, {S::Use}, {S::TonicDoses, 2}, {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, DrinkTonic));
	static const FStep Dagger[] = {{S::View},
	                               {S::X, 3200},
	                               {S::AimAt, 0, TEXT(""), {3990, -195, 300}},
	                               {S::Capture, 0, TEXT("CisternArrival.png")},
	                               {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                               {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	                               {S::Capture, 0, TEXT("CisternDagger.png")},
	                               {S::Use},
	                               {S::Pack},
	                               {S::NextItem},
	                               {S::NextItem},
	                               {S::Enter},
	                               {S::Hand, 3, TEXT("Cistern dagger")},
	                               {S::Appraisal, 0, TEXT("20 marks each")},
	                               {S::Pack},
	                               {S::Draw},
	                               {S::View}};
	static const FStep Spend[] = {{S::Pack},
	                              {S::Progress, 1, TEXT("Level 2    50 / 100 XP")},
	                              {S::StaminaChoice},
	                              {S::Progress, 0, TEXT("Level 2    50 / 100 XP")},
	                              {S::Maxima, 100, TEXT("110")},
	                              {S::Pack}};
	static const FStep Fall[] = {{S::FixtureWound},
	                             {S::FixtureWound},
	                             {S::FixtureWound},
	                             {S::FixtureWound},
	                             {S::Prompt, 0, TEXT("[Enter] Retry from Bell Cistern")},
	                             {S::Enter},
	                             {S::Restored, 3100},
	                             {S::Pack},
	                             {S::TonicDoses, 3},
	                             {S::Hand, 2, TEXT("Sunbrand")},
	                             {S::Progress, 1, TEXT("Level 2    0 / 100 XP")},
	                             {S::Maxima, 100, TEXT("100")},
	                             {S::Pack}};
	static const FStep WalkAround[] = {{S::View},
	                                   {S::Y, 0},
	                                   {S::X, 4600},
	                                   {S::AimAt, 0, TEXT(""), {3990, -195, 300}},
	                                   {S::Capture, 0, TEXT("CisternReturn.png")},
	                                   {S::View},
	                                   {S::X, 4450},
	                                   {S::Y, -350},
	                                   {S::EyeHeight, 76},
	                                   {S::Y, -780},
	                                   {S::EyeHeight, 154},
	                                   {S::Y, 0},
	                                   {S::EyeHeight, 154},
	                                   {S::View},
	                                   {S::X, 4000},
	                                   {S::Y, 400},
	                                   {S::AimAt, 0, TEXT(""), {3990, 970, 213}},
	                                   {S::Capture, 0, TEXT("CisternFork.png")},
	                                   {S::Wait, .4}};
	for (int Attempt = 0; Attempt < 2; ++Attempt)
	{
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Dagger));
		VaultWalk::QueueDaggerHound(*this);
		const TConstArrayView<FStep> BeforeFall =
		    Attempt == 0 ? MakeArrayView(WalkAround) : MakeArrayView(Spend);
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, BeforeFall));
		ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Fall));
	}
	static const FStep ReturnedBlade[] = {{S::View},
	                                      {S::X, 3200},
	                                      {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                                      {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	                                      {S::View}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, ReturnedBlade));
	// The checkpoint's drawn Sunbrand must work immediately after the second retry.
	VaultWalk::QueueHound(*this);
	static const FStep Salvage[] = {{S::View},
	                                {S::Y, 0},
	                                {S::X, 3200},
	                                {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")},
	                                {S::Use},
	                                {S::Prompt},
	                                {S::Pack},
	                                {S::SelectItem, 0, TEXT("Salvaged ferry fitting")},
	                                {S::Appraisal, 0, TEXT("10 marks each")},
	                                {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Salvage));

	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCheckpointTest, "HollowVault.Checkpoints",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCheckpointTest::RunTest(const FString&)
{
	VaultWalk::QueueDescent(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Supplies));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, Approach));
	static const FStep LeapThroughSeal[] = {
	    {S::Sprint}, {S::JumpAtX, 3010}, {S::X, 3350}, {S::Walk}, {S::Across}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, LeapThroughSeal));
	// Leaving the hound alive must keep the square safe and the cistern checkpoint banked.
	VaultWalk::QueueToSquare(*this);
	static const FStep Rest[] = {{S::RememberHealth},
	                             {S::Pack},
	                             {S::Wait, 6},
	                             {S::Purse, 0, TEXT("10 marks")},
	                             {S::StillSafe, 0, TEXT("The square stays safe with the pack open")},
	                             {S::Pack}};
	VaultWalk::QueueSteps(*this, Rest);
	// The cottage was closed when we entered the cistern. Leave it open after
	// stopping the leaf with the explorer's shoulder on the way home.
	static const FStep AtShop[] = {
	    {S::View}, {S::Y, -546}, {S::Turn, -90}, {S::Prompt, 0, TEXT("[E] Open door")}};
	static const FStep Obstruct[] = {{S::Use},     {S::Wait, 1.2}, {S::View},
	                                 {S::Y, -705}, {S::Turn, -90}, {S::Prompt, 0, TEXT("[E] Close door")},
	                                 {S::Use},     {S::Wait, 2.2}, {S::Prompt, 0, TEXT("[E] Close door")},
	                                 {S::View},    {S::Y, -860},   {S::Y, 0}};
	VaultWalk::QueueSteps(*this, AtShop);
	VaultWalk::QueueSteps(*this, Obstruct);
	VaultWalk::QueueToCistern(*this);
	// Evade the original creatures, lift the bar, kill the bridge wisp, then fall to its guard.
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, OpenOverlook));
	static const FStep FallOnSpan[] = {{S::BridgeParty, 1},
	                                   {S::Fight, 0, TEXT("Root wisp")},
	                                   {S::Y, -108},
	                                   {S::X, 6590},
	                                   {S::AwaitRetry, 0, TEXT("[Enter] Retry from Bell Cistern")},
	                                   {S::Enter},
	                                   {S::Wait, 4},
	                                   {S::Restored, 3100},
	                                   {S::Pack},
	                                   {S::Progress, 1, TEXT("Level 2    0 / 100 XP")},
	                                   {S::Pack}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, FallOnSpan));
	// Retry faces into the cistern. E from the far side must not reseal the passage.
	static const FStep RevisitSeal[] = {{S::Turn, 180}, {S::Prompt}, {S::Use},       {S::View},
	                                    {S::X, 2730},   {S::Y, 270}, {S::X, 2270},   {S::Y, 150},
	                                    {S::Prompt},    {S::Use},    {S::Wait, .55}, {S::Prompt}};
	VaultWalk::QueueSteps(*this, RevisitSeal);
	VaultWalk::QueueSteps(*this, ToSeal);
	VaultWalk::QueueHound(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CentreAisle));
	static const FStep Recover[] = {{S::X, 3200},
	                                {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")},
	                                {S::Use}};
	VaultWalk::QueueSteps(*this, Recover);
	VaultWalk::QueueToSquare(*this);
	VaultWalk::QueueSteps(*this, AtShop);
	static const FStep Salvage[] = {{S::Pack},
	                                {S::Purse, 0, TEXT("10 marks")},
	                                {S::SelectItem, 0, TEXT("Salvaged ferry fitting")},
	                                {S::Progress, 1, TEXT("Level 2    50 / 100 XP")},
	                                {S::Pack}};
	VaultWalk::QueueSteps(*this, Salvage);
	VaultWalk::QueueToCistern(*this);
	static const FStep Revisit[] = {{S::X, 3200},        {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt},         {S::View},
	                                {S::RememberHealth}, {S::X, 4000},
	                                {S::Wait, 5},        {S::StillSafe}};
	VaultWalk::QueueSteps(*this, Revisit);
	VaultWalk::QueueSteps(*this, Salvage);
	static const FStep DirectAgain[] = {
	    {S::X, 6080}, {S::BridgeParty}, {S::Fight, 0, TEXT("Vault hound")}, {S::Y, 0}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, DirectAgain));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CheckBridgeBar));
	static const FStep BackToBell[] = {{S::X, 3100}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, BackToBell));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, OpenOverlook));
	static const FStep Bank[] = {{S::X, 7170}, {S::Sprint}, {S::JumpAtX, 7410},
	                             {S::X, 7690}, {S::Walk},   {S::X, 4000}};
	VaultWalk::QueueSteps(*this, Bank);
	VaultWalk::QueueToSquare(*this);
	VaultWalk::QueueToCistern(*this);
	// The shortcut stays open on the way back, and defeat still restores the keeper approach.
	static const FStep BankAndBacktrack[] = {
	    {S::X, 6250},
	    {S::Y, 845},
	    {S::EyeHeight, 480},
	    {S::Y, 0},
	    {S::RecordLandingHealth},
	    {S::X, 7750},
	    {S::AwaitRetry, 0, TEXT("[Enter] Retry from the keeper approach")},
	    {S::Enter},
	    {S::Wait, 4},
	    {S::Restored, 7500},
	    {S::Pack},
	    {S::Progress, 1, TEXT("Level 2    75 / 100 XP")},
	    {S::Pack},
	    {S::X, 6560},
	    {S::RememberHealth},
	    {S::Wait, 8},
	    {S::StillSafe},
	    {S::X, 6250},
	    {S::Y, 845},
	    {S::EyeHeight, 480}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, BankAndBacktrack));
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRetryTest, "HollowVault.Retry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRetryTest::RunTest(const FString&)
{
	VaultWalk::QueueDescent(*this);
	VaultWalk::QueueRetryVictory(*this);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGuardianTest, "HollowVault.Guardian",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FGuardianTest::RunTest(const FString&)
{
	VaultWalk::QueueDescent(*this);
	VaultWalk::QueueApproach(*this);
	static const FStep SprintToLanding[] = {{S::X, 7300}, {S::Sprint}, {S::X, 7500}};
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, SprintToLanding));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, EmptyRetry));
	VaultWalk::QueueEncounter(*this);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FKeeperTest, "HollowVault.Keeper",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FKeeperTest::RunTest(const FString&)
{
	if (!TestTrue(TEXT("Launch the alternate encounter with -FrostKeeper"),
	              FParse::Param(FCommandLine::Get(), TEXT("FrostKeeper"))))
		return false;
	VaultWalk::QueueApproach(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkVault(*this, CrossBridge));
	VaultWalk::QueueEncounter(*this);
	return true;
}
#endif
