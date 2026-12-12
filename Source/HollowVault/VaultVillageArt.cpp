#include "VaultVillageArt.h"
#include "VaultDeparture.h"
#include "Engine/World.h"
#include "VaultStonework.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Sound/SoundWave.h"

namespace
{
struct FEnvirons : FVaultStonework
{
	UStaticMeshComponent* SetPiece(const TCHAR* Name, FVector Centre, double Yaw = 0,
	                               FVector Scale = FVector::OneVector, bool Solid = false,
	                               const TCHAR* Folder = TEXT("Village")) const
	{
		const FString Path = FString::Printf(TEXT("/Game/%s/%s.%s"), Folder, Name, Name);
		auto* Mesh = NewObject<UStaticMeshComponent>(&Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, *Path));
		Mesh->SetWorldTransform(FTransform(FRotator(0, Yaw, 0), Centre, Scale));
		if (Solid)
			Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		else
			Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->RegisterComponent();
		return Mesh;
	}

	void Drift(FVector Base, double Width) const
	{
		auto* Smoke = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Village/M_Smoke.M_Smoke"));
		auto* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
		for (double Angle : {23., 113.})
		{
			auto* Plume =
			    Piece(Plane, Base + FVector(0, 0, Width * .5), {Width, Width, 100}, Smoke, {0, Angle, 90});
			Plume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Plume->SetCastShadow(false);
		}
	}

	void Lantern(FVector Base) const
	{
		SetPiece(TEXT("Lantern"), Base, 34, FVector(1.2), false, TEXT("Camp"))->SetCastShadow(false);
		Light(Base + FVector(0, 0, 30), {1, .38f, .09f}, 680, 420);
	}

	void Market() const
	{
		auto House = [this](FVector Site, double Yaw, bool Tall) {
			SetPiece(Tall ? TEXT("Manor") : TEXT("Cottage"), Site, Yaw, FVector::OneVector, true);
			Drift(Site + FRotator(0, Yaw, 0).RotateVector({-166, 117, Tall ? 746. : 583.}), 465);
		};
		House({-3870, -971, 300}, 0, false);
		House({-3850, 1160, 300}, -90, true);
		House({-2820, 1450, 300}, -90, false);
		House({-1740, 1480, 300}, -86, true);
		House({-1660, -1330, 300}, 89, false);
		House({-5280, 423, 295}, 12, true);
		House({-2710, -2460, 295}, 75, true);

		SetPiece(TEXT("Stall"), {-2330, 893, 300}, 91, FVector::OneVector, true);
		SetPiece(TEXT("Stall"), {-1550, -667, 300}, -71, FVector::OneVector, true);
		Lantern({-2270, 818, 395});
		Lantern({-1550, -595, 395});
		SetPiece(TEXT("Wagon"), {-3200, 835, 300}, 167, FVector::OneVector, true);
		SetPiece(TEXT("Wagon"), {-3930, 443, 300}, 8, FVector::OneVector, true);
		SetPiece(TEXT("Crate"), {-3190, 835, 365}, -9, FVector(.95), false, TEXT("Camp"));
		SetPiece(TEXT("Crate"), {-3945, 443, 365}, 4, FVector(.92), false, TEXT("Camp"));
		SetPiece(TEXT("Bench"), {-2110, 400, 302}, -14, FVector::OneVector, true);
		SetPiece(TEXT("Bench"), {-3700, -385, 300}, 3, FVector::OneVector, true);
		Lantern({-3750, -390, 354});
		Room.GetWorld()->SpawnActor<AVaultWell>(FVector(-2650, 255, 302), FRotator::ZeroRotator);
		SetPiece(TEXT("Bucket"), {-2551, 209, 302}, -21, FVector(.87), false, TEXT("Camp"));
		Drift({-2300, -280, 370}, 249);
	}

	void Countryside() const
	{
		SetPiece(TEXT("Hills"), FVector::ZeroVector);
		SetPiece(TEXT("Meadow"), FVector::ZeroVector);
		// Continuous collision under the dressed road. The bank stops jumps past the last boulders.
		auto Bank = [this](FVector Centre, FVector Extent) {
			auto* Wall = NewObject<UBoxComponent>(&Room);
			Wall->SetBoxExtent(Extent);
			Wall->SetWorldLocation(Centre);
			Wall->SetCollisionProfileName(TEXT("BlockAll"));
			Wall->RegisterComponent();
		};
		Bank({-2800, 0, 276}, {1600, 1800, 25});
		Bank({-4460, 0, 490}, {65, 1840, 230});
		FRandomStream Field(493);
		auto Rock = [&](FVector Centre, double Size) {
			const TCHAR* Boulder = Field.RandRange(0, 1) ? TEXT("Rubble2") : TEXT("Rubble0");
			SetPiece(Boulder, Centre, Field.FRandRange(0, 360), {Size, Size, Size * 1.26}, false,
			         TEXT("Camp"));
		};
		for (double Side : {-1., 1.})
		{
			Bank({-2800, Side * 1840, 490}, {1600, 60, 230});
			Bank({-1110, Side * 1190, 490}, {95, 650, 230});
			for (int I = 0; I < 15; ++I)
			{
				Rock({-4310. + 215 * I, Side * 1880, 229}, Field.FRandRange(3, 5));
				Rock({-4520, Side * (48 + 121. * I), 217}, Field.FRandRange(3.5, 5));
				if (I > 3)
					Rock({-1060, Side * 121 * I, 230}, Field.FRandRange(4, 6));
			}
			for (int I = 0; I < 30; ++I)
			{
				const double X = Field.FRandRange(-5500, 850);
				double Z = X > -1050 ? 1250. : 280.;
				SetPiece(TEXT("Fir"), {X, Side * Field.FRandRange(1910, 3170), Z}, Field.FRandRange(0, 360),
				         FVector(Field.FRandRange(.83, 1.56)));
			}
			for (int I = 0; I < 12; ++I)
				SetPiece(TEXT("Fir"),
				         {-4720 - Field.FRandRange(0, 530), Side * Field.FRandRange(50, 1960), 276},
				         Field.FRandRange(0, 360), FVector(Field.FRandRange(.72, 1.32)));
			for (int I = 0; I < 8; ++I)
				SetPiece(TEXT("Fir"), {Field.FRandRange(-800, 450), Side * Field.FRandRange(280, 1800), 1120},
				         Field.FRandRange(0, 360), FVector(Field.FRandRange(.55, 1.02)));

			for (int I = 0; I < 6; ++I)
				Rock({-1160., Side * (542 + 75. * I), 262. + I * 59}, Field.FRandRange(3, 5));
			for (int X = -4270; X < -1250; X += 163)
			{
				const bool Square = X > -3430 && X < -1880;
				const double Start = Square ? 813 : 224;
				for (double Y = Start; Y < 1190; Y += 162)
				{
					if (Side < 0 && Square)
						continue;
					FVector Position(X + Field.FRandRange(-28, 28), Side * (Y + Field.FRandRange(-39, 39)),
					                 299);
					SetPiece(TEXT("Turf"), Position, Field.FRandRange(0, 360),
					         FVector(Field.FRandRange(.77, 1.15)))
					    ->SetCastShadow(false);
					if (!Square && Field.FRand() < .42)
						Rock(Position, Field.FRandRange(.21, .63));
				}
			}
			for (FVector Site : {FVector(-4240, Side * 510, 290), FVector(-3330, Side * 1530, 290),
			                     FVector(-1310, Side * 721, 290), FVector(-1950, Side * 840, 290)})
			{
				if (Site.X == -1950. && Side < 0)
					continue;
				const double Scale = Field.FRandRange(.72, 1.04);
				SetPiece(TEXT("Fir"), Site, Field.FRandRange(0, 360), FVector(Scale));
				Bank(Site + FVector(0, 0, 172), {21 * Scale, 21 * Scale, 169});
			}
		}
	}

	void Barrow() const
	{
		SetPiece(TEXT("Steps"), FVector::ZeroVector, 0, FVector::OneVector, true);
		Lantern({-1110, -108, 300});
		Lantern({-1320, 243, 300});
		Lantern({-1320, -243, 300});
		Lantern({-522, 102, 120});
		Light({-640, 50, 388}, {1, .6f, .26f}, 2340, 620);
		Light({-202, 20, 222}, {.65f, .8f, 1}, 920, 490);
	}

	void Evening() const
	{
		auto* Sun = NewObject<UDirectionalLightComponent>(&Room);
		Sun->SetMobility(EComponentMobility::Movable);
		Sun->SetWorldRotation(FRotator(-29, 28, 0));
		Sun->SetAtmosphereSunLight(true);
		Sun->SetIntensity(12);
		Sun->SetLightColor({1, .88f, .73f});
		Sun->RegisterComponent();
		auto* Sky = NewObject<USkyAtmosphereComponent>(&Room);
		Sky->SetSkyAndAerialPerspectiveLuminanceFactor({3.1f, 4.0f, 5.2f});
		Sky->RegisterComponent();
		Light({-2880, 200, 1520}, {.57f, .74f, 1}, 1450000, 2650);
		// Cool diffuse light reaches both sides of the road under the eaves.
		for (FVector Centre : {FVector(-3570, -5, 858), FVector(-1900, 0, 830)})
		{
			auto* Bounce = NewObject<UPointLightComponent>(&Room);
			Bounce->SetMobility(EComponentMobility::Movable);
			Bounce->SetWorldLocation(Centre);
			Bounce->SetCastShadows(false);
			Bounce->SetIntensity(433000);
			Bounce->SetAttenuationRadius(1430);
			Bounce->SetLightColor({.64f, .81f, 1});
			Bounce->RegisterComponent();
		}
		// Blend back to the vault's dimmer exposure before reaching Runa.
		auto* Outside = NewObject<UBoxComponent>(&Room);
		Outside->SetBoxExtent({1800, 2200, 770});
		Outside->SetWorldLocation({-3000, 0, 470});
		Outside->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Outside->RegisterComponent();
		auto* Daylight = NewObject<UPostProcessComponent>(&Room);
		Daylight->SetupAttachment(Outside);
		Daylight->Priority = 2;
		Daylight->bUnbound = false;
		Daylight->BlendRadius = 910;
		Daylight->Settings.bOverride_AutoExposureBias = true;
		Daylight->Settings.AutoExposureBias = .4f;
		Daylight->RegisterComponent();

		auto* Breeze = NewObject<UAudioComponent>(&Room);
		Breeze->SetSound(LoadObject<USoundWave>(nullptr, TEXT("/Game/Village/Breeze.Breeze")));
		Breeze->bOverrideAttenuation = true;
		Breeze->AttenuationOverrides.AttenuationShapeExtents = {1430, 0, 0};
		Breeze->AttenuationOverrides.FalloffDistance = 924;
		Breeze->SetWorldLocation({-2890, 466, 630});
		Breeze->RegisterComponent();
		Breeze->Play();
	}
};
} // namespace

void DressHollowmere(const FVaultStonework& Stonework)
{
	const FEnvirons Village{Stonework};
	Village.Countryside();
	Village.Market();
	Village.Barrow();
	Village.Evening();
}
