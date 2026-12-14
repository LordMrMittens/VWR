// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters\BaseMover.h"
#include "Characters/Interfaces/CharacterInterface.h"
#include "RotatingCard.generated.h"


UCLASS()
class VW_API ARotatingCard : public ABaseMover
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARotatingCard();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void RotateWithPlayer();

private:
	TScriptInterface<ICharacterInterface> PlayerCharacter;

	void AssignPlayerCharacter();
	UPROPERTY(EditAnywhere)
	TObjectPtr<USceneComponent> RootC;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Card;

	UFUNCTION()
	void OnPlayerDied(float LastRotation, float LastAltitude, FTransform DeathCameraTransform);

};
