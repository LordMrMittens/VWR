// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Player/VoidWingPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraActor.h"
#include "Gameplay/Interfaces/GameModeInterface.h"
#include "GameFramework/GameModeBase.h"
#include "InputMappingContext.h"
#include "Structs/ProjectileCollision.h"
#include "Characters/BaseMover.h"

void AVoidWingPlayerController::BeginPlay()
{
	Super::BeginPlay();
	checkf(InputMappingContext, TEXT("AVoidWingPlayerController: No InputMappingContext found"));
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		Subsystem->AddMappingContext(InputMappingContext, 0);
	}
}

void AVoidWingPlayerController::FindControlledPawn(APawn* PossessedPawn)
{
	if(PossessedPawn && PossessedPawn->GetClass()->ImplementsInterface(UCharacterInterface::StaticClass()))
	{
		ControlledPawn = PossessedPawn;
	}
	checkf(ControlledPawn, TEXT("VoidWingPlayerController: Controlled Pawn Interface Not Found"));
}



void AVoidWingPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);
	EnhancedInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &AVoidWingPlayerController::Move);
	EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AVoidWingPlayerController::Shoot);
	EnhancedInputComponent->BindAction(DebugDamageAction, ETriggerEvent::Started, this, &AVoidWingPlayerController::DebugDamagePlayer);
}

void AVoidWingPlayerController::OnPossess(APawn* PossessedPawn)
{
	Super::OnPossess(PossessedPawn);
	FindControlledPawn(PossessedPawn);
	ControlledPawn->GetOnPlayerDeathDelegate()->RemoveAll(this);
	ControlledPawn->GetOnPlayerDeathDelegate()->AddUObject(this, &AVoidWingPlayerController::OnPlayerDied);
	if (DeathCameraActor.IsValid())
	{
		DeathCameraActor->Destroy();
		DeathCameraActor = nullptr;
	}

}

void AVoidWingPlayerController::OnPlayerDied(float LastRotation, float LastAltitude, FTransform CameraDeathTransform)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (IGameModeInterface* VWGameMode = Cast<IGameModeInterface>(World->GetAuthGameMode()))
	{
		VWGameMode->OnPlayerDeath(LastRotation, LastAltitude);
	}

	if (DeathCameraActorClass)
	{
		DeathCameraActor = World->SpawnActor<ACameraActor>(DeathCameraActorClass, CameraDeathTransform);
		if (DeathCameraActor.IsValid())
		{
			SetViewTargetWithBlend(DeathCameraActor.Get(), 0.0f);
		}
	}
}

void AVoidWingPlayerController::Move(const FInputActionValue& InputActionValue)
{
	FVector2D MovementInputValue = InputActionValue.Get<FVector2D>();
	ControlledPawn->Move(MovementInputValue.Y, MovementInputValue.X);

}

void AVoidWingPlayerController::Shoot()
{
	ControlledPawn->Shoot();
}


void AVoidWingPlayerController::DebugDamagePlayer()
{
	FProjectileCollision Collision;
	Collision.Damage = DebugDamage;
	ControlledPawn->GetHit(Collision);
}