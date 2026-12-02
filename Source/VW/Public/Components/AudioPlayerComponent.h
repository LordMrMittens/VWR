// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "Data/SFXData.h"
#include "AudioPlayerComponent.generated.h"

/**
 * 
 */
UCLASS()
class VW_API UAudioPlayerComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	void PlaySoundLoopingAttached(const FGameplayTag& AudioTag);
	void PlaySoundLoopingDetached(const FGameplayTag& AudioTag);
	void PlaySoundOnce(const FGameplayTag& AudioTag);

	void StopAttachedLoopSound();
	void StopDetachedLoopSound();
protected:
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
private:

	USoundBase* FindSound(const FGameplayTag& AudioTag) const;


	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr <USFXData> SFXDataAsset;
	UPROPERTY(EditAnywhere, Category = "Audio")
	float MaxDurationForDetachedLoops{ 5.0f };
	TObjectPtr<UAudioComponent> ActiveAttachedLoopComponent;
	TObjectPtr<UAudioComponent> ActiveDetachedLoopComponent;

	TObjectPtr<AActor> OwnerActor;
	
};
