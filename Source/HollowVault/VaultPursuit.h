#pragma once
#include "CoreMinimal.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

// Melee guards move only between attacks. Their post, not the moving guard, bounds the encounter.
struct FVaultPursuit
{
	FTransform Home;
	bool bEngaged = false;
	float Stride = 0;

	void Restore(AActor& Guard)
	{
		bEngaged = false;
		Stride = 0;
		Guard.SetActorTransform(Home);
	}

	static bool HasSight(const AActor& Guard, const AActor& Hero)
	{
		FCollisionQueryParams Sight(NAME_None, false, &Guard);
		Sight.AddIgnoredActor(&Hero);
		return !Guard.GetWorld()->LineTraceTestByChannel(Guard.GetActorLocation(), Hero.GetActorLocation(),
		                                                 ECC_Visibility, Sight);
	}

	bool ReadyToAttack(AActor& Guard, const AActor& Hero, bool InRoom, double WatchRange, double Reach,
	                   double Travel)
	{
		const FVector Position = Guard.GetActorLocation();
		const FVector Player = Hero.GetActorLocation();
		const FVector Offset = Player - Position;
		const FVector Back = Home.GetLocation() - Position;
		const double Distance = Offset.Size2D();
		// Finish returning even if the player reappears at a safe distance.
		const bool Watching = Back.IsNearlyZero() && Distance < WatchRange;
		if (InRoom && (bEngaged || Watching || Distance < Reach) &&
		    FVector::Dist2D(Player, Home.GetLocation()) < 600 && HasSight(Guard, Hero))
		{
			const FVector Direction = Offset.GetSafeNormal2D();
			Guard.SetActorRotation(Direction.Rotation());
			if (Distance < Reach)
			{
				bEngaged = true;
				Stride = 0;
				return true;
			}
			if (bEngaged)
				Move(Guard, Direction * FMath::Min(Travel, Distance - Reach + 5));
		}
		else
		{
			bEngaged = false;
			if (!Back.IsNearlyZero())
			{
				Guard.SetActorRotation(Back.GetSafeNormal2D().Rotation());
				Move(Guard, Back.GetClampedToMaxSize(Travel));
				if (Guard.GetActorLocation().Equals(Home.GetLocation()))
				{
					Stride = 0;
					Guard.SetActorRotation(Home.GetRotation());
				}
			}
		}
		return false;
	}

private:
	void Move(AActor& Guard, const FVector& Step)
	{
		// Keep the guard on its level, including at the edge of the bridge and its stairs.
		const FVector Start = Guard.GetActorLocation();
		const FVector Next = Start + Step;
		if (Guard.GetWorld()->LineTraceTestByObjectType(Next, Next - FVector(0, 0, 105),
		                                                FCollisionObjectQueryParams(ECC_WorldStatic),
		                                                FCollisionQueryParams(NAME_None, false, &Guard)))
		{
			Guard.AddActorWorldOffset(Step, true);
			Stride += FVector::Dist2D(Start, Guard.GetActorLocation());
		}
	}
};
