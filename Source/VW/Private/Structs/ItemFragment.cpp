#include "Structs/ItemFragment.h"
#include "Characters/Interfaces/CharacterInterface.h"
#include "Components/ActionComponents/Guns/AddOn_SpreadGun.h"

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

	if (!CharacterInterface || !ActionModule) return;
	if (ActionModule->IsChildOf(UAddOn_SpreadGun::StaticClass()))
	{
		TSubclassOf<UAddOn_SpreadGun> SpreadGunClass = ActionModule.Get();
		CharacterInterface->AddGunModule(SpreadGunClass);
	}
}
