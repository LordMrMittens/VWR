// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameplayTagContainer.h"
#include "BaseMover.generated.h"

class UAudioPlayerComponent;

UCLASS()
class VW_API ABaseMover : public APawn
{
	GENERATED_BODY()
	
public:	
	
	ABaseMover();

	UFUNCTION()
	virtual void Move(float HorizontalDir, float VerticalDir, float DeltaSeconds);

	virtual void Tick(float DeltaTime) override;

	void SetInitialPosition(float InitialRotation, float InitialAltitude);
	void UpdateInitialPositionVariable(float InitialRotation, float InitialAltitude);

protected:

	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr<UAudioPlayerComponent> AudioPlayerComponent;

	UPROPERTY(EditAnywhere, Category = "Default Variables")
	float VerticalSpeed{ 0.0f };
	UPROPERTY(EditAnywhere, Category = "Default Variables")
	float HorizontalSpeed{ 5.0f };
	UPROPERTY(EditAnywhere, Category = "Default Variables")
	float DefaultVerticalSpeed{ 0.0f };
	UPROPERTY(EditAnywhere, Category = "Default Variables")
	float DefaultHorizontalSpeed{ 5.0f };

	UPROPERTY(VisibleAnywhere, Category = "Movement Variables")
	float Altitude{ 0.0f };
	UPROPERTY(VisibleAnywhere, Category = "Movement Variables")
	float Rotation{ 0.0f };

	UPROPERTY(EditAnywhere, Category = "Default Variables")
	float DistanceFromCenter{ 2000.0f }; //MUST GET FROM GAME SETTINGS DELETE MESSAGE WHEN IMPLEMENTED

	const FVector CenterPoint{ 0.0f };

	UPROPERTY(EditAnywhere, Category = "Audio")
	FGameplayTag Hit;
	UPROPERTY(EditAnywhere, Category = "Audio")
	FGameplayTag Death;
};
