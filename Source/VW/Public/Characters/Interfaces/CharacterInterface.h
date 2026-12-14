// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CharacterInterface.generated.h"

class ABaseItem;
class UAddOn_SpreadGun;
struct FProjectileCollision;

DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnPlayerDeath, float, float, FTransform);

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UCharacterInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class VW_API ICharacterInterface
{
	GENERATED_BODY()

public:
	
	virtual void UpdateHealth(int Value);

	virtual void Die();

	virtual void GetHit(FProjectileCollision CollisionData);

	virtual void Shoot();

	virtual void Move(float HorizontalDir, float VerticalDir);

	virtual float GetRotation();

	virtual void PickUpItem(ABaseItem* Item);

	virtual void AddModule(UActorComponent* Component);
	virtual void AddGunModule(TSubclassOf<UAddOn_SpreadGun> ComponentClass); //can this be done on the same function using tags instead of a function per module type?

	virtual FOnPlayerDeath* GetOnPlayerDeathDelegate() { return nullptr; }

};
