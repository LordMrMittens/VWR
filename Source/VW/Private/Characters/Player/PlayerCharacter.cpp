#include "Characters/Player/PlayerCharacter.h"
#include "Components/HealthComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AudioPlayerComponent.h"
#include "Components/BillboardComponent.h"
#include "Components/AutoSizeCamera.h"
#include "Components/GunComponent.h"
#include "Components/InventoryComponent.h"
#include "Components/ActionComponents/Guns/AddOn_SpreadGun.h"
#include "GameFramework/SpringArmComponent.h"
#include "Projectiles/BaseProjectile.h"

APlayerCharacter::APlayerCharacter()
{
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Component"));
	SetRootComponent(CapsuleComponent);
	MainMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Main Mesh"));
	MainMesh->SetupAttachment(CapsuleComponent);
	GunMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Gun Mesh"));
	GunMesh->SetupAttachment(MainMesh);
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(CapsuleComponent);
	Camera = CreateDefaultSubobject<UAutoSizeCamera>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	GunComponent = CreateDefaultSubobject<UGunComponent>(TEXT("Gun"));
	GunComponent->SetupAttachment(GunMesh);
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("Health Component"));
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory Component"));

}

void APlayerCharacter::UpdateHealth(int Value)
{
	HealthComponent->UpdateHealth(Value);

}

void APlayerCharacter::Shoot()
{
	GunComponent->Shoot(Rotation, Altitude, ShootingOffset);
	AudioPlayerComponent->PlaySoundOnce(Gunshot);
	for (UAddOn_SpreadGun* Gun : GunAddOns)
	{
		if (IsValid(Gun)) Gun->Shoot(Rotation, Altitude, ShootingOffset);
	}
}

void APlayerCharacter::Move(float HorizontalDir, float VerticalDir, float DeltaSeconds)
{
	ABaseMover::Move(HorizontalDir, VerticalDir, GetWorld()->GetDeltaSeconds());
}

void APlayerCharacter::Move(float HorizontalDir, float VerticalDir)
{
	Move(HorizontalDir, VerticalDir = 0.0f, GetWorld()->GetDeltaSeconds());
}

void APlayerCharacter::GetHit(FProjectileCollision CollisionData)
{
	UpdateHealth(CollisionData.Damage);
	AudioPlayerComponent->PlaySoundOnce(Hit);
	//Audio Visual Feedback
}

float APlayerCharacter::GetRotation()
{
	return Rotation;
}

void APlayerCharacter::AddModule(UActorComponent* Component)
{
}

void APlayerCharacter::AddGunModule(TSubclassOf<UAddOn_SpreadGun> ComponentClass)
{
	if (!IsValid(ComponentClass)) return;
	UAddOn_SpreadGun* GunModule = NewObject<UAddOn_SpreadGun>(this, ComponentClass);
	if (!GunModule) return;
	GunModule->RegisterComponent();
	GunAddOns.Emplace(GunModule);
}

FOnPlayerDeath* APlayerCharacter::GetOnPlayerDeathDelegate()
{
	return &OnPlayerDeath;
}

void APlayerCharacter::PickUpItem(ABaseItem* Item)
{
	if (!IsValid(InventoryComponent)) return;
	InventoryComponent->PickUpItem(Item);
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(HealthComponent)) return;
	HealthComponent->OnDeath.AddDynamic(this, &APlayerCharacter::DeathSequence);
	SetInitialPosition(FMath::RandRange(0, 360), IntialAltitude);
}

void APlayerCharacter::DeathSequence()
{
	FTransform CameraTransform = Camera->GetComponentTransform();
	OnPlayerDeath.Broadcast(Rotation, Altitude, CameraTransform);
	if (IsValid(AudioPlayerComponent)) AudioPlayerComponent->PlaySoundOnce(Death);
	//Other Death Logic
	this->Destroy();
}
