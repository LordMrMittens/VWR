// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

class ABaseItem;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VW_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventoryComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void PickUpItem(ABaseItem* Item);
		//absorb items
		//Drop items
		//Evaluate possessed items and alter player and enemy properties
			//Are we bound to other components to achieve this
		//make new abilities available (shield for example)
			//Do we attach new components? or modify existing ones(i.e. shield component, dash component, different guns that shoot in different ways? etc)
			//if so do we create separate components for each main gun style? (spread, machine gun, sniper, missiles)
		//UI connection to visualise what the inventory has
		// Permanent unlocks??
};
