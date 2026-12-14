// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Characters/Interfaces/CharacterInterface.h"
#include "VoidWingPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class ABaseMover;
struct FInputActionValue;
/**
 * 
 */
UCLASS()
class VW_API AVoidWingPlayerController : public APlayerController
{
	GENERATED_BODY()

public:

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	virtual void OnPossess(APawn* Pawn) override;
private:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MovementAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> ShootAction;

	UPROPERTY(EditAnywhere, Category = "Death")
	TSubclassOf<ACameraActor> DeathCameraActorClass;

	UPROPERTY(VisibleAnywhere, Category = "Death")
	TWeakObjectPtr<ACameraActor> DeathCameraActor;

	UPROPERTY()
	TScriptInterface<ICharacterInterface> ControlledPawn;

	UFUNCTION()
	void OnPlayerDied(float LastRotation, float LastAltitude, FTransform CameraDeathTransform);

	void Move(const FInputActionValue& InputActionValue);
	void Shoot();
	void FindControlledCharacterInterface(APawn* PossessedPawn);

	//****** Debug *******

	UPROPERTY(EditAnywhere, Category = "Debug")
	TObjectPtr<UInputAction> DebugDamageAction;
	UPROPERTY(EditAnywhere, Category = "Debug")
	int32 DebugDamage{ -1 };
	UFUNCTION()
	void DebugDamagePlayer();

	//****** Debug *******
};
