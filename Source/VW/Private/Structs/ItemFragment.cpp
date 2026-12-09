#include "Structs/ItemFragment.h"
#include "Characters/Interfaces/CharacterInterface.h"

void FStatItem::OnConsume(ICharacterInterface* CharacterInterface)
{
	if (!CharacterInterface) return;
	for (auto& Modifier : StatModifiers) 
	{
		if (!Modifier.IsValid()) continue;
		auto& ModifierReference = Modifier.GetMutable();
		ModifierReference.OnConsume(CharacterInterface);
	}
}

void FActionItem::OnConsume(ICharacterInterface* CharacterInterface)
{
	if (!CharacterInterface) return;
	for (auto& Modifier : ActionModifiers)
	{
		if (!Modifier.IsValid()) continue;
		auto& ModifierReference = Modifier.GetMutable();
		ModifierReference.OnConsume(CharacterInterface);
	}
}

void FHealthPotionFragment::OnConsume(ICharacterInterface* CharacterInterface)
{

	CharacterInterface->UpdateHealth(Value);
}


void FWaveGunModifier::OnConsume(ICharacterInterface* CharacterInterface)
{
	//CharacterIterface->ModifyAction(FGameplayTag, TSubclassOf<UComponent>, Default = Value(in case player has component how much is the current component going to be improved))
	//CharacterInterface->New Module -> Register->Save UI Info
}
