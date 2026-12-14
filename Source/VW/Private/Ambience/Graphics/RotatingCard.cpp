// Fill out your copyright notice in the Description page of Project Settings.


#include "Ambience/Graphics/RotatingCard.h"
#include "Kismet/GameplayStatics.h"
#include "Utils/MovementUtils.h"

// Sets default values
ARotatingCard::ARotatingCard()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootC = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RootComponent"));
	SetRootComponent(RootC);
	Card = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FogCard"));
	Card->SetupAttachment(RootC);
}

// Called when the game starts or when spawned
void ARotatingCard::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARotatingCard::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	RotateWithPlayer();
}

void ARotatingCard::RotateWithPlayer()
{
	if (!PlayerCharacter) {
		AssignPlayerCharacter();
		return;
	}
	float DesiredRotation = PlayerCharacter->GetRotation();
	FRotator UpdatedLookAt = MovementUtils::GetUpdatedLookAt(GetActorLocation(), FVector(0));
	FVector UpdatedPosition = MovementUtils::CalculateUpdatedPosition(DesiredRotation, 0.0f, DistanceFromCenter, CenterPoint);
	SetActorLocationAndRotation(UpdatedPosition, UpdatedLookAt, false, nullptr, ETeleportType::TeleportPhysics);
}

void ARotatingCard::AssignPlayerCharacter()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this,0);
	if (PlayerPawn && PlayerPawn->GetClass()->ImplementsInterface(UCharacterInterface::StaticClass())) {

		PlayerCharacter = PlayerPawn;
		PlayerCharacter->GetOnPlayerDeathDelegate()->RemoveAll(this);
		PlayerCharacter->GetOnPlayerDeathDelegate()->AddUObject(this, &ARotatingCard::OnPlayerDied);
	}
}

void ARotatingCard::OnPlayerDied(float LastRotation, float LastAltitude, FTransform DeathCameraTransform)
{
	PlayerCharacter = nullptr;
}

