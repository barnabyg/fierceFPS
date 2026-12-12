#include "VaultGameMode.h"
#include "VaultStonework.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"

namespace
{
struct FHollowmere : FVaultStonework
{
	void Barrow() const
	{
		auto* Moss = Finish(TEXT("Moss"));
		// The road descends 3 m between two open portals. Keep a level landing under each lintel.
		Box({-1200, -140, 270}, {-1100, 140, 300}, Floor);
		for (int Step = 1; Step <= 19; ++Step)
		{
			double X = -1100 + 50. * (Step - 1);
			Box({X, -140, -15}, {X + 50, 140, 300. - Step * 15}, Floor);
		}
		Box({-1200, -140, 630}, {-150, 140, 700}, Stone);
		for (double Side : {-1., 1.})
		{
			Piece(Cube, {-630, Side * 230, 340}, {980, 200, 720}, Moss);
			Piece(Cube, {-1100, Side * 1190, 470}, {200, 1260, 360}, Moss);
		}
		Light({-640, 50, 388}, {1, .6f, .26f}, 1450, 620);
	}

	void Square() const
	{
		auto* Moss = Finish(TEXT("Moss"));
		Box({-4400, -1800, 250}, {-1200, 1800, 300}, Moss);
		Box({-4400, -128, 298}, {-1200, 128, 301}, Floor);
		Box({-3250, -720, 299}, {-2000, 585, 302}, Floor);
		for (double Side : {-1., 1.})
			Piece(Cube, {-2800, Side * 1820, 390}, {3200, 40, 184}, Stone);
		Box({-4440, -1840, 270}, {-4400, 1840, 480}, Stone);

		const FVector Well(-2650, 255, 300);
		Piece(Cylinder, Well + FVector(0, 0, 32), {168, 168, 64}, Stone);
		Piece(Cylinder, Well + FVector(0, 0, 65), {151, 151, 3}, Iron);
		for (int I = 0; I < 16; ++I)
		{
			FRotator Angle(0, I * 22.5, 0);
			Piece(Cube, Well + Angle.RotateVector({76, 0, 72}), {27, 31, 16}, Floor, Angle);
		}
		for (double Side : {-1., 1.})
			Piece(Cube, Well + FVector(0, Side * 89, 114), {16, 16, 228}, Timber);
		Piece(Cylinder, Well + FVector(0, 0, 165), {21, 21, 212}, Timber, {0, 0, 90});
		Piece(Cylinder, Well + FVector(0, 0, 110), {3, 3, 96}, Bronze);
		for (double Side : {-1., 1.})
			Piece(Cube, Well + FVector(Side * 54, 0, 231), {128, 235, 12}, Timber, {-Side * 28, 0, 0});

		const FVector Fire(-2300, -280, 300);
		Piece(Cylinder, Fire + FVector(0, 0, 16), {100, 100, 34}, Iron)->SetVisibility(false);
		auto* HearthMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Hearth.Hearth"));
		auto* Ring = NewObject<UStaticMeshComponent>(&Room);
		Ring->SetStaticMesh(HearthMesh);
		Ring->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Ring->SetWorldLocation(Fire);
		Ring->RegisterComponent();
		for (int I = 0; I < 5; ++I)
			Piece(Cylinder, Fire + FVector(0, 0, 13 + I * 4.), {10, 10, 68}, Timber, {90, I * 71., 0});
		auto* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
		auto* Flame = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Camp/M_Flame.M_Flame"));
		for (double Yaw : {0., 90.})
		{
			auto* Sheet = Piece(Plane, Fire + FVector(0, 0, 57), {96, 118, 100}, Flame, {0, Yaw, 90});
			Sheet->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Sheet->SetCastShadow(false);
		}
		Light(Fire + FVector(0, 0, 90), {1, .35f, .08f}, 4200, 820);

		// Shop frontage faces the square. Keep the centre of the road clear in both directions.
		Box({-3200, -1500, 280}, {-2200, -720, 312}, Timber);
		for (double X : {-2860., -2540.})
			Piece(Cube, {X, -750, 420}, {16, 16, 230}, Timber);
		Piece(Cube, {-2700, -750, 510}, {350, 17, 72}, Timber);
		Sign({-2700, -740, 493}, TEXT("PROVISIONS"), 34);
	}
};
} // namespace

void AVaultGameMode::BuildHollowmere()
{
	auto* Village = GetWorld()->SpawnActor<AActor>();
	const FHollowmere Town{
	    {*Village, Block, Kit.FindChecked(TEXT("Cylinder")), Kit.FindChecked(TEXT("Cone"))}};
	Town.Square();
	Town.Barrow();
	auto* Arch = NewObject<UStaticMeshComponent>(Village);
	Arch->SetStaticMesh(Kit.FindChecked(TEXT("Portal")));
	Arch->SetCollisionProfileName(TEXT("BlockAll"));
	Arch->SetWorldLocation({-1200, 0, 300});
	Arch->RegisterComponent();

	auto* Sun = NewObject<UDirectionalLightComponent>(Village);
	Sun->SetMobility(EComponentMobility::Movable);
	Sun->SetWorldRotation(FRotator(-32, 52, 0));
	Sun->SetAtmosphereSunLight(true);
	Sun->SetIntensity(5);
	Sun->SetLightColor({1, .81f, .62f});
	Sun->RegisterComponent();
	NewObject<USkyAtmosphereComponent>(Village)->RegisterComponent();
	Town.Light({-2700, 120, 920}, {.57f, .74f, 1}, 27000, 2300);
}
