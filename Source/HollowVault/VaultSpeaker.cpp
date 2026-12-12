#include "VaultSpeaker.h"
#include "Presentation/Runa.h"
#include "VaultCharacter.h"
#include "VaultBelfry.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const FName Greeting(TEXT("Greeting"));
}

AVaultSpeaker::AVaultSpeaker()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Feet")));
	auto* Body = CreateDefaultSubobject<UBoxComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);
	Body->SetRelativeLocation({0, 0, 63});
	Body->SetBoxExtent({26, 29, 63});
	Body->SetCollisionProfileName(TEXT("BlockAll"));
	auto* Legs = CreateDefaultSubobject<UBoxComponent>(TEXT("Legs"));
	Legs->SetupAttachment(RootComponent);
	Legs->SetRelativeLocation({39, 0, 24});
	Legs->SetBoxExtent({24, 26, 24});
	Legs->SetCollisionProfileName(TEXT("BlockAll"));
	Legs->CanCharacterStepUpOn = ECB_No;
}

AVaultSeatedSpeaker::AVaultSeatedSpeaker()
{
	PrimaryActorTick.bCanEverTick = true;
	Chest = CreateDefaultSubobject<USceneComponent>(TEXT("Chest"));
	Chest->SetupAttachment(RootComponent);
	Chest->SetRelativeLocation({0, 0, 49});
	Neck = CreateDefaultSubobject<USceneComponent>(TEXT("Neck"));
	Neck->SetupAttachment(Chest);
	Neck->SetRelativeLocation({0, 0, 46});
	// Blender exports a common floor origin and faces local +Y. Rotate about the seated waist and neck.
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent, double Height) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetRelativeLocation({0, 0, -Height});
		Mesh->SetRelativeRotation(FRotator(0, -90, 0));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		ConstructorHelpers::FObjectFinder<UStaticMesh> Asset(
		    *FString::Printf(TEXT("/Game/Explorer/%s.%s"), Name, Name));
		Mesh->SetStaticMesh(Asset.Object);
		return Mesh;
	};
	Part(TEXT("Seat"), RootComponent, 0);
	MantleMesh = Part(TEXT("Mantle"), Chest, 49);
	HeadMesh = Part(TEXT("Hood"), Neck, 95);
}

AVaultRuna::AVaultRuna()
{
	Dress(TEXT("Runa"), VaultPresentation::Runa());
	Conversation.Speaker = TEXT("Runa");
	Conversation.Lines.Add(Greeting,
	                       FVaultLine{TEXT("Mind the blood. I can still read the old marks, but I "
	                                       "can't turn those stones with one good arm. Take my sword from "
	                                       "the table. You will need it to get past the keeper."),
	                                  {{TEXT("How do I open the passage?"), TEXT("Mural")},
	                                   {TEXT("Why risk coming here?"), TEXT("Relic")}}});
	Conversation.Lines.Add(TEXT("Mural"),
	                       FVaultLine{TEXT("Look for the mural beyond the gate. Match the three turning "
	                                       "stones to its marks, in the order you see them."),
	                                  {{TEXT("Ask something else"), Greeting}}});
	Conversation.Lines.Add(
	    TEXT("Relic"),
	    FVaultLine{TEXT("My mother carved the names of our lost on that relic, the Namesake. My brother Ivar "
	                    "died on the last ferry. Look for his stone on the Bridge of Names. Mara kept the "
	                    "boarding tally at the Tollhouse, on the left as you enter the Bell Cistern."),
	               {{TEXT("Ask something else"), Greeting}}});
}
void AVaultSeatedSpeaker::SetUpMara()
{
	Conversation.Speaker = TEXT("Mara");
	Conversation.RevisitAfter = TEXT("Tollhouse.Tally");
	Conversation.OutcomeGreeting = VaultBelfry::Rite;
	Conversation.Lines.Add(Greeting,
	                       FVaultLine{TEXT("I was the ferry clerk. I cut a notch for each passenger. Look at "
	                                       "the boarding tally on my counter. I can still count them."),
	                                  {{TEXT("Where are their names?"), TEXT("Leads")}}});
	Conversation.Lines.Add(
	    TEXT("Revisit"),
	    FVaultLine{TEXT("You counted twelve fares on my tally. I can tell you where their names went."),
	               {{TEXT("Where are their names?"), TEXT("Leads")}}});
	Conversation.Lines.Add(TEXT("Leads"),
	                       FVaultLine{TEXT("The passenger roll went down with the ferry beyond the Flooded "
	                                       "Lock. The Registry kept the burial tablets. Ask there why the "
	                                       "stone was left blank."),
	                                  {{TEXT("Back to the tally"), Greeting}}});

	Conversation.Lines.Add(
	    VaultBelfry::Rite,
	    FVaultLine{TEXT("I heard you count them. Ivar had no mark of his own, so he drew a little boat. "
	                    "I remember his hand now. Pull this rope and listen. It answers from the far wall."),
	               {}});

	MantleMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Belfry/ClerkCoat.ClerkCoat")));
	HeadMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Belfry/MaraHead.MaraHead")));
}

void AVaultSeatedSpeaker::DressBellTender()
{
	auto Wear = [this](USceneComponent* Joint, const TCHAR* Asset) {
		auto* Mesh = NewObject<UStaticMeshComponent>(this);
		Mesh->SetupAttachment(Joint);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, Asset));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->RegisterComponent();
	};
	MantleMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Registry/EddaGown.EddaGown")));
	HeadMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Registry/EddaHead.EddaHead")));
	Wear(Chest, TEXT("/Game/Registry/EddaVestment.EddaVestment"));
	Wear(Neck, TEXT("/Game/Registry/EddaFillet.EddaFillet"));
}
void AVaultSeatedSpeaker::DressFerryman()
{
	MantleMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Crab/Oilskin.Oilskin")));
	HeadMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Crab/FerrymanHead.FerrymanHead")));
	auto* Hat = NewObject<UStaticMeshComponent>(this);
	Hat->SetupAttachment(Neck);
	Hat->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Crab/StormHat.StormHat")));
	Hat->SetRelativeLocation({5, 0, 26});
	Hat->SetRelativeRotation(FRotator(7, 0, 0));
	Hat->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Hat->RegisterComponent();
}
void AVaultSeatedSpeaker::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const float Time = GetWorld()->GetTimeSeconds();
	const float Breath = FMath::Sin(Time * 2.1f + .25f * FMath::Sin(Time * .73f));
	Chest->SetRelativeRotation(FRotator(-3 + 1.4f * Breath, 0, -2));
	Neck->SetRelativeRotation(
	    FRotator(8 + 3 * FMath::Sin(Time * 1.2f) - Breath, 7 * FMath::Sin(Time * .74f), 2));
}
FVaultOffer AVaultSpeaker::Offer() const
{
	if (Conversation.Speaker.IsEmpty() || !Conversation.Lines.Contains(Greeting))
		return {};
	return {TEXT("Talk to ") + Conversation.Speaker, true};
}
void AVaultSpeaker::Use(APawn& User)
{
	if (auto* Dialogue = User.FindComponentByClass<UVaultDialogue>())
		Dialogue->BeginConversation(*this);
}
AVaultSpeaker* UVaultDialogue::ActiveSpeaker() const
{
	const auto* Hero = Cast<AVaultCharacter>(GetOwner());
	return Hero && Hero->IsMenuOpen(*this) ? Participant.Get() : nullptr;
}
void UVaultDialogue::BeginConversation(AVaultSpeaker& Speaker)
{
	const auto& Script = Speaker.Conversation;
	auto* Hero = Cast<AVaultCharacter>(GetOwner());
	if (!Hero || !Script.Lines.Contains(Greeting) || !Hero->OpenMenu(*this))
		return;
	Participant = &Speaker;
	Conversation = Script;
	Current = Hero->HasDiscovered(Script.RevisitAfter) && Script.Lines.Contains(TEXT("Revisit"))
	              ? FName(TEXT("Revisit"))
	              : Greeting;
	if (Hero->HasDiscovered(Script.OutcomeGreeting) && Script.Lines.Contains(Script.OutcomeGreeting))
		Current = Script.OutcomeGreeting;
	Selected = 0;
}
FVaultPage UVaultDialogue::Page() const
{
	const auto& Line = Conversation.Lines.FindChecked(Current);
	FVaultPage Result;
	Result.Title = Conversation.Speaker;
	Result.Body = Line.Text;
	for (const auto& Reply : Line.Replies)
		Result.Rows.Add(Reply.Label);
	Result.Rows.Add(TEXT("Leave"));
	Result.Selected = Selected;
	Result.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	               {TEXT("E / Enter"), TEXT("Reply")},
	               {TEXT("Esc"), TEXT("Leave")}};
	return Result;
}
void UVaultDialogue::Select(int32 Delta)
{
	Selected = FMath::Clamp(Selected + Delta, 0, Conversation.Lines.FindChecked(Current).Replies.Num());
}
void UVaultDialogue::Confirm()
{
	const auto& Replies = Conversation.Lines.FindChecked(Current).Replies;
	if (!Replies.IsValidIndex(Selected) || !Conversation.Lines.Contains(Replies[Selected].Next))
	{
		Cancel();
		return;
	}
	Current = Replies[Selected].Next;
	CastChecked<AVaultCharacter>(GetOwner())->Discover(Conversation.Lines.FindChecked(Current).Discovery);
	Selected = 0;
}
void UVaultDialogue::Cancel()
{
	CastChecked<AVaultCharacter>(GetOwner())->CloseMenu();
}
