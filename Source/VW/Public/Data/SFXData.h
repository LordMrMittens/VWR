// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "SFXData.generated.h"

/**
 * 
 */
UCLASS()
class VW_API USFXData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TMap<FGameplayTag, TObjectPtr<USoundBase>> AvailableAudios;
	
};
