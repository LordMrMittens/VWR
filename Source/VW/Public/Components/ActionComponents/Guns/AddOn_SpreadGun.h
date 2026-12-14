// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AddOn_SpreadGun.generated.h"

class ABaseProjectile;

//////////***********TODO**************/////////////
//***********Make this and all other gun addons inherit from a base ADDOn-Gun, then inherit the shoot and setup logic, or make it a fragment and completely data based//////
//////////////////

UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class VW_API UAddOn_SpreadGun : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAddOn_SpreadGun();
	/// <TODO>
	/// Have Look at TODO above
	/// </TODO>
	void Shoot(float Rotation, float Altitude, FVector2D Offset = FVector2D(0.0f));

private:

	UPROPERTY(EditAnywhere, Category = "Combat", meta = (AllowPrivateAccess = true))
	TSubclassOf<ABaseProjectile> ProjectileClass;
	UPROPERTY(EditAnywhere, Category = "Combat")
	float HorizontalSpread{ 10.0f };
	UPROPERTY(EditAnywhere, Category = "Combat")
	float HorizontalDirection{ 10.0f };
	UPROPERTY(EditAnywhere, Category = "Combat")
	float VerticalDirection { 10.0f };

};
