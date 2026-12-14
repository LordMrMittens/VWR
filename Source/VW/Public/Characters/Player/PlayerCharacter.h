#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseMover.h"
#include "Characters/Interfaces/CharacterInterface.h"
#include "PlayerCharacter.generated.h"

class UHealthComponent;
class UCapsuleComponent;
class UAutoSizeCamera;
class USpringArmComponent;
class UStaticMeshComponent;
class UBillboardComponent;
class ABaseProjectile;
class UGunComponent;
class UInventoryComponent;
class UAddOn_SpreadGun;

UCLASS()
class VW_API APlayerCharacter : public ABaseMover, public ICharacterInterface
{
	GENERATED_BODY()

public:
	
	FOnPlayerDeath OnPlayerDeath;

	APlayerCharacter();

	virtual void UpdateHealth(int Value) override;

	UFUNCTION()
	virtual void Shoot() override;

	//Kept separate for now as players should never have a vertical direction input, overriding vertical direction with 0.0f unless this changes in the future
	virtual void Move(float HorizontalDir, float VerticalDir, float DeltaSeconds) override; //Base Move
	virtual void Move(float HorizontalDir, float VerticalDir) override; // Interface Move

	virtual void GetHit(FProjectileCollision CollisionData) override;

	virtual float GetRotation() override;

	virtual void AddModule(UActorComponent* Component) override;
	virtual void AddGunModule(TSubclassOf<UAddOn_SpreadGun> ComponentClass) override; //can this be done on the same function using tags instead of a function per module type?

	virtual FOnPlayerDeath* GetOnPlayerDeathDelegate() override;

	UFUNCTION()
	virtual void PickUpItem(ABaseItem* Item) override;

protected:

	virtual void BeginPlay() override;


private:
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr<UCapsuleComponent> CapsuleComponent;
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr <UStaticMeshComponent> MainMesh;
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr <UStaticMeshComponent> GunMesh;
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr <USpringArmComponent> SpringArm;
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr <UAutoSizeCamera> Camera;
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr <UGunComponent> GunComponent;
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr <UHealthComponent> HealthComponent;
	UPROPERTY(EditAnywhere, Category = "Default Components")
	TObjectPtr <UInventoryComponent> InventoryComponent;

	UPROPERTY(EditAnywhere, Category = "Default Variables")
	float IntialAltitude{ 10.f };
	UPROPERTY(EditAnywhere, Category = "Default Variables")
	FVector2D ShootingOffset{ 0.0f };
	UFUNCTION()
	void DeathSequence();
	UPROPERTY(EditAnywhere, Category = "Audio")
	FGameplayTag Gunshot;

	UPROPERTY(VisibleAnywhere, Category = "AddOns")
	TArray<UAddOn_SpreadGun*> GunAddOns;

	

};
