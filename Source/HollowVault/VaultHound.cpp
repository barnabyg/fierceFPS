#include "VaultHound.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

namespace
{
constexpr float Warning = .78f;
constexpr float Spring = .35f;
constexpr float Recovery = 1.75f;
constexpr float BellyHeight = 43;
} // namespace

AVaultHound::AVaultHound()
{
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Hull"));
	Hull->SetBoxExtent({64, 23, 34});
	Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->RewardXP = 50;
	Life->Label = TEXT("Vault hound");
	Life->Health = 55;
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent, const TCHAR* MeshName, FVector Pivot) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetRelativeLocation(Pivot);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/Hound/%s.%s"), MeshName, MeshName)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Body = Part(TEXT("Body"), Hull, TEXT("Flank"), FVector::ZeroVector);
	Head = Part(TEXT("Head"), Body, TEXT("Mask"), {37, 0, 20});
	Jaw = Part(TEXT("Jaw"), Head, TEXT("Jaw"), {7, 0, -5});
	Tail = Part(TEXT("Tail"), Body, TEXT("Tail"), {-48, 0, 15});
	for (int i = 0; i < 4; ++i)
	{
		auto Limb = [&](const TCHAR* Name) {
			return Part(*FString::Printf(TEXT("%s_%d"), Name, i), Hull, Name, FVector::ZeroVector);
		};
		auto& Leg = Legs.AddDefaulted_GetRef();
		Leg.Upper = Limb(i < 2 ? TEXT("Foreleg") : TEXT("Haunch"));
		Leg.Lower = Limb(i < 2 ? TEXT("Shank") : TEXT("Hock"));
		Leg.Paw = Limb(TEXT("Paw"));
	}
	Scrape = LoadObject<USoundWave>(nullptr, TEXT("/Game/Hound/ClawScrape.ClawScrape"));
}
void AVaultHound::BeginPlay()
{
	Super::BeginPlay();
	Home = GetActorTransform();
	Pose();
	Life->OnHit.AddUObject(this, &AVaultHound::React);
	Life->OnCheckpointRestore.AddUObject(this, &AVaultHound::RestoreEncounter);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.AttenuationShapeExtents = FVector(190, 0, 0);
	Range->Attenuation.FalloffDistance = 650;
}
void AVaultHound::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	if (Next == EPhase::Fallen)
		Head->SetMaterialByName(TEXT("Amber"), Head->GetMaterial(Head->GetMaterialIndex(TEXT("Sable"))));
	else if (Next == EPhase::Watch)
		Head->EmptyOverrideMaterials();
	if (Next == EPhase::Scrape)
	{
		PlantedGait = Gait;
		UGameplayStatics::PlaySoundAtLocation(this, Scrape, GetActorLocation(), 1, 1, 0, Range);
	}
	if (Next == EPhase::Lunge)
		bConnected = false;
}
void AVaultHound::React(int32 Remaining, int32 Stagger)
{
	Flinch = FMath::Clamp(.15f * Stagger, .1f, .45f);
	if (Remaining)
		return;
	Enter(EPhase::Fallen);
	SetActorEnableCollision(false);
}
void AVaultHound::RestoreEncounter(int32 Health)
{
	SetActorTickEnabled(Health > 0);
	SetActorEnableCollision(Health > 0);
	if (Health > 0)
		SetActorTransform(Home);
	Flinch = Stride = Gait = PlantedGait = 0;
	Enter(Health > 0 ? EPhase::Watch : EPhase::Fallen);
	if (Health <= 0)
		Age = 1;
	Pose();
}
bool AVaultHound::Advance(FVector Direction, float Travel)
{
	const FVector Position = GetActorLocation();
	const FVector Next = Position + Direction * Travel;
	const FCollisionQueryParams Params(NAME_None, false, this);
	const FCollisionObjectQueryParams Stone(ECC_WorldStatic);
	FHitResult Hit;
	// Steps and the lower basin are walkable. A wall or a sheer drop ends the spring.
	if (GetWorld()->LineTraceSingleByObjectType(Hit, Position, Next, Stone, Params) ||
	    !GetWorld()->LineTraceSingleByObjectType(Hit, Next + FVector(0, 0, 48), Next - FVector(0, 0, 143),
	                                             Stone, Params))
		return false;
	SetActorLocation({Next.X, Next.Y, Hit.ImpactPoint.Z + BellyHeight});
	if (Phase != EPhase::Lunge)
		Stride += Travel / 88.f;
	return true;
}
void AVaultHound::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero)
		return;
	const FVector Position = GetActorLocation();
	const FVector Target = Hero->GetActorLocation();
	const FVector ToHero = Target - Position;
	const double Distance = ToHero.Size2D();
	const double HomeDistance = FVector::Dist2D(Target, Home.GetLocation());
	const bool Engaged = Phase != EPhase::Watch && Phase != EPhase::Return && Phase != EPhase::Fallen;
	if (Engaged && (HomeDistance > 630 || Hero->IsDefeated()))
		Enter(EPhase::Return);
	const float PreviousStride = Stride;
	switch (Phase)
	{
	case EPhase::Watch:
	case EPhase::Return: {
		FHitResult Sight;
		const bool Seen =
		    !Hero->IsDefeated() && HomeDistance < 505 &&
		    (!GetWorld()->LineTraceSingleByChannel(Sight, Position, Target, ECC_Visibility,
		                                           FCollisionQueryParams(NAME_None, false, this)) ||
		     Sight.GetActor() == Hero);
		if (Seen)
		{
			Hero->MeetEnemy(*this);
			Enter(EPhase::Close);
		}
		else if (Phase == EPhase::Return)
		{
			const FVector ToHome = Home.GetLocation() - Position;
			SetActorRotation(ToHome.GetSafeNormal2D().Rotation());
			if (ToHome.Size2D() <= Delta * 190 || !Advance(ToHome.GetSafeNormal2D(), Delta * 190))
			{
				SetActorTransform(Home);
				Enter(EPhase::Watch);
			}
		}
		break;
	}
	case EPhase::Close:
		SetActorRotation(ToHero.GetSafeNormal2D().Rotation());
		if (Distance <= 205)
			Enter(EPhase::Scrape);
		else
			Advance(ToHero.GetSafeNormal2D(), FMath::Min<float>(205 * Delta, Distance - 200));
		break;
	case EPhase::Scrape:
		if (Age >= Warning)
			Enter(EPhase::Lunge);
		break;
	case EPhase::Lunge: {
		// Keep the heading locked. Sweep the travelled segment even on a slow frame.
		const float Duration = FMath::Clamp(Spring - (Age - Delta), 0.f, Delta);
		const bool Moved = Advance(GetActorForwardVector(), 740 * Duration);
		const FVector Nearest = FMath::ClosestPointOnSegment(Target, Position, GetActorLocation());
		if (!bConnected && FVector::Dist2D(Nearest, Target) < 68 && FMath::Abs(Nearest.Z - Target.Z) < 98)
		{
			bConnected = true;
			Hero->ReceiveImpact(12);
		}
		if (!Moved || Age >= Spring)
			Enter(EPhase::Recover);
		break;
	}
	case EPhase::Recover:
		if (Age >= Recovery)
			Enter(EPhase::Close);
		break;
	case EPhase::Fallen:
		if (Age > .8f)
			SetActorTickEnabled(false);
		break;
	}
	// Shorten the last step as the hound closes. Ease in and out even when
	// the target moves abruptly or a wall interrupts the return.
	float Drive = 0;
	if (Stride != PreviousStride)
	{
		const double Remaining = Phase == EPhase::Return
		                             ? FVector::Dist2D(GetActorLocation(), Home.GetLocation())
		                             : FVector::Dist2D(GetActorLocation(), Target) - 205;
		Drive = FMath::Clamp(Remaining / 36., 0., 1.);
	}
	Gait = FMath::FInterpConstantTo(Gait, Drive, Delta, 8.f);
	Pose();
}
namespace
{
// The paw target is fixed in the hull frame. Bend the elbow back and the stifle forward.
// Both links are modelled down -Z. Small stretches at full reach keep the toes on the floor.
void PlaceLink(USceneComponent& Link, FVector Start, FVector End, double Length)
{
	const FVector Span = End - Start;
	Link.SetRelativeLocationAndRotation(Start,
	                                    FQuat::FindBetweenNormals(-FVector::UpVector, Span.GetSafeNormal()));
	Link.SetRelativeScale3D({1, 1, Span.Size() / Length});
}

void BendLeg(USceneComponent& Upper, USceneComponent& Lower, FVector Hip, FVector Ankle, FVector Right,
             bool Front)
{
	const double Thigh = Front ? 22 : 24;
	const double Shin = Front ? 28 : 30;
	const FVector Span = Ankle - Hip;
	const double Reach = Span.Size();
	const double Along = (Thigh * Thigh - Shin * Shin + Reach * Reach) / (2 * Reach);
	const double Bend = FMath::Sqrt(FMath::Max(0., Thigh * Thigh - Along * Along));
	const FVector Forward = FVector::CrossProduct(Span, Right).GetSafeNormal();
	const FVector Joint = Hip + Span * (Along / Reach) + Forward * (Front ? -Bend : Bend);
	PlaceLink(Upper, Hip, Joint, Thigh);
	PlaceLink(Lower, Joint, Ankle, Shin);
}

float Stroke(float Age, float Start, float Duration)
{
	const float Pulse = FMath::Sin(PI * FMath::Clamp((Age - Start) / Duration, 0.f, 1.f));
	return Pulse * Pulse;
}
} // namespace

float AVaultHound::SecondScrape() const
{
	return Phase == EPhase::Scrape ? Stroke(Age, .24f, .43f) : 0;
}

float AVaultHound::Snarl() const
{
	// Bare the teeth just before take-off, even when the next bite starts at point-blank range.
	if (Phase == EPhase::Scrape)
		return FMath::SmoothStep(Warning - .14f, Warning, Age);
	return Phase == EPhase::Lunge ? 1 - FMath::SmoothStep(0.f, Spring, Age) : 0;
}

void AVaultHound::Pose()
{
	const float Weight = FMath::SmoothStep(0.f, 1.f, Gait);
	const bool Scraping = Phase == EPhase::Scrape;
	const bool Airborne = Phase == EPhase::Lunge;
	const bool Landing = Phase == EPhase::Recover;
	const float Trot = Weight * FMath::Sin(Stride * 2 * PI);
	const float Breath = Phase == EPhase::Watch ? FMath::Sin(Age * 3) : 0;
	// Keep the two weight transfers in time with ClawScrape.wav.
	const float Rake = Scraping ? Stroke(Age, 0, .22f) + SecondScrape() : 0;
	const float Brace = Scraping ? FMath::SmoothStep(0.f, .32f, Age) : 0;
	const float Flight = Airborne ? FMath::Clamp(Age / Spring, 0.f, 1.f) : 0;
	const float Leap = FMath::Sin(PI * Flight);
	// Keep the final horizontal contacts throughout both strokes. An unfinished
	// swing can still lower to the floor. Release the contacts in flight.
	const float FootWeight = Scraping || Airborne ? FMath::SmoothStep(0.f, 1.f, PlantedGait) *
	                                                    (1 - FMath::SmoothStep(0.f, .35f, Flight))
	                                              : Weight;
	const float Load = Airborne ? 1 - FMath::SmoothStep(0.f, .3f, Flight) : Brace;
	const float Recover = Landing ? 1 - FMath::SmoothStep(.82f, Recovery, Age) : 0;
	const float Compress = Landing ? Stroke(Age, 0, .25f) : 0;
	const float Low = Landing ? Recover : FMath::SmoothStep(.7f, 1.f, Flight);
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, .62f, Age) : 0;
	const float Crouch = 10 * Load + 9 * Low + 6 * Compress;
	Body->SetRelativeLocationAndRotation(
	    {-7 * Load - 4 * Rake + 5 * Low, 2 * Rake, Breath + 3 * Trot * Trot - Crouch + 23 * Leap - 19 * Fall},
	    FRotator(10 * Leap - 11 * Load - 8 * Low - 5 * Compress + 19 * Flinch, 0,
	             4 * Trot - 6 * Rake + 86 * Fall));
	Head->SetRelativeRotation(FRotator(2 * Breath - 5 * Rake + 5 * Load - 4 * Low - 7 * Leap + 15 * Snarl(),
	                                   -5 * Rake + 7 * Fall, 0));
	Jaw->SetRelativeRotation(FRotator(-3 - 9 * Load - 16 * Leap - 4 * Low - 4 * Rake - 22 * Snarl(), 0, 0));
	Tail->SetRelativeRotation(FRotator(-8 * Trot + 6 * Low - 17 * Leap, 7 * Breath + 13 * Trot, 0));

	const FTransform Torso = Body->GetRelativeTransform();
	// Turn the bend plane with the ribs during collapse so the lower elbow cannot fold into the floor.
	const FVector Right = FRotator(0, 0, 86 * Fall).RotateVector(FVector::RightVector);
	for (int i = 0; i < Legs.Num(); ++i)
	{
		const auto& Leg = Legs[i];
		const bool Front = i < 2;
		const double Side = (i % 2) != 0 ? 1 : -1;
		const double End = Front ? 1 : -1;
		const FVector Hip = Torso.TransformPosition({Front ? 24. : -34., Side * 13, 8});
		// Diagonal pairs support the body for half of each 88 cm stride.
		// Retract during stance at the exact rate the hull moves forward.
		const float Beat = FMath::Frac(Stride + (Side == End ? 0.f : .5f));
		const float Swing = FMath::Max(2 * Beat - 1, 0.f);
		const float Travel = FootWeight * (22 - 88 * Beat + 88 * FMath::SmoothStep(0.f, 1.f, Swing));
		const float Lift = Weight * 12 * FMath::Square(FMath::Sin(PI * Swing));
		const float Reach = 24 * Leap + 10 * Low;
		FVector Foot(Front ? 32 : -41, Side * (Front ? 19 : 16), -BellyHeight);
		Foot += FVector(Travel + End * Reach, 0, Lift + 40 * Leap);
		const FVector Rest(End * (42 + Side * 10), -35 - Side * 4, -BellyHeight + 6);
		Foot = FMath::Lerp(Foot, Rest, Fall);
		// Pivot around the claws while the near shoulder bears down.
		const FRotator PawPose(-9 * Rake * (i == 0) - 24 * Leap - 16 * Lift / 12, 0, 86 * Fall);
		const FVector ToClaws(12, 0, 0);
		Foot += ToClaws - PawPose.RotateVector(ToClaws);
		Leg.Paw->SetRelativeLocationAndRotation(Foot, PawPose);
		BendLeg(*Leg.Upper, *Leg.Lower, Hip, Foot + PawPose.RotateVector({0, 0, 6}), Right, Front);
	}
}
