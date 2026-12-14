#pragma once


#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "StructUtils/InstancedStruct.h"
#include "ItemFragment.generated.h"

class ICharacterInterface;
class UActorComponent;
class UAddOn_SpreadGun;

USTRUCT(BlueprintType)
struct FItemFragment
{
	GENERATED_BODY()

	FItemFragment() {}
	FItemFragment(const FItemFragment&) = default;
	FItemFragment& operator = (const FItemFragment&) = default;
	FItemFragment(FItemFragment&&) = default;
	FItemFragment& operator = (FItemFragment&&) = default;
	virtual ~FItemFragment() {}

private:
	UPROPERTY(EditAnywhere, Category = "Items", meta = (Categories = "Fragments"))
	FGameplayTag FragmentTag = FGameplayTag::EmptyTag;

public:
	virtual void OnConsume(ICharacterInterface* CharacterInterface) {}
	FGameplayTag GetFragmentTag() const { return FragmentTag; }
	void SetFragmentTag(FGameplayTag Tag) { FragmentTag = Tag; }
};

USTRUCT(BlueprintType)
struct FInventoryItemFragment : public FItemFragment
{
	GENERATED_BODY()

};

USTRUCT(BlueprintType)
struct FStatItem : public FInventoryItemFragment
{
	GENERATED_BODY()

public:

	virtual void OnConsume(ICharacterInterface* CharacterInterface) override;

protected:

	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (ExcludeBaseStruct))
	TArray<TInstancedStruct<FStatModifier>> StatModifiers;

};

USTRUCT(BlueprintType)
struct FActionItem : public FInventoryItemFragment
{
	GENERATED_BODY()

public:

	virtual void OnConsume(ICharacterInterface* CharacterInterface) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Inventory", meta = (ExcludeBaseStruct))
	TArray<TInstancedStruct<FActionModifier>> ActionModifiers;

};
///////////////////////*********************STATS********************/////////////////////////
USTRUCT(BlueprintType)
struct FStatModifier : public FInventoryItemFragment
{
	GENERATED_BODY()

public:

	virtual void OnConsume(ICharacterInterface* CharacterInterface) {};

protected:

	UPROPERTY(EditAnywhere, Category = "Inventory")
	float Value{ 0.f };


public:
	float GetValue() const { return Value; }
	void SetValue(const float InValue) { Value = InValue; }
};


USTRUCT(BlueprintType)
struct FHealthPotionFragment : public FStatModifier
{
	GENERATED_BODY()

public:

	virtual void OnConsume(ICharacterInterface* CharacterInterface) override;
};



///////////////////////*********************ACTIONS********************/////////////////////////
USTRUCT(BlueprintType)
struct FActionModifier : public FInventoryItemFragment
{
	GENERATED_BODY()

public:

	virtual void OnConsume(ICharacterInterface* CharacterInterface) {};

protected:

	UPROPERTY(EditAnywhere, Category = "Inventory")
	float Value{ 0.f };

	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UActorComponent> ActionModule; //rename to add on module

public:
	float GetValue() const { return Value; }
	void SetValue(const float InValue) { Value = InValue; }
	TSubclassOf<UActorComponent> GetActionModule() const { return ActionModule; }
	void SetActionModule(const TSubclassOf<UActorComponent> InActionModule) { ActionModule = InActionModule; }

};

USTRUCT(BlueprintType)
struct FWaveGunModifier : public FActionModifier
{
	GENERATED_BODY()

public:
	virtual void OnConsume(ICharacterInterface* CharacterInterface) override;
};



