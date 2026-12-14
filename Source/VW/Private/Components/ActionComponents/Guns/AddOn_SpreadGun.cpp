// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ActionComponents/Guns/AddOn_SpreadGun.h"
#include "Projectiles/BaseProjectile.h"
#include "Utils/MovementUtils.h"

// Sets default values for this component's properties
UAddOn_SpreadGun::UAddOn_SpreadGun()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UAddOn_SpreadGun::Shoot(float Rotation, float Altitude, FVector2D Offset)
{
	if (!IsValid(ProjectileClass)) return;
	FTransform SpawnTransform = MovementUtils::CalculateInitialTransform(Rotation + Offset.X, Altitude + Offset.Y, 2000, FVector::ZeroVector);
	if (ABaseProjectile* LastProjectileLeft = GetWorld()->SpawnActorDeferred<ABaseProjectile>(ProjectileClass, SpawnTransform))
	{
		LastProjectileLeft->SetupProjectile(Rotation + Offset.X, Altitude + Offset.Y, HorizontalDirection*HorizontalSpread, VerticalDirection);
		LastProjectileLeft->FinishSpawning(SpawnTransform);
	}
	if (ABaseProjectile* LastProjectileRight = GetWorld()->SpawnActorDeferred<ABaseProjectile>(ProjectileClass, SpawnTransform))
	{
		LastProjectileRight->SetupProjectile(Rotation + Offset.X, Altitude + Offset.Y, HorizontalDirection* -HorizontalSpread, VerticalDirection);
		LastProjectileRight->FinishSpawning(SpawnTransform);
	}
}

