#include "Structs/ItemFragment.h"
#include "Characters/Interfaces/CharacterInterface.h"

void FStatModifier::OnConsume(ICharacterInterface* CharacterInterface)
{
	//CharacterIterface->ModifyStat(GameplayTag, Value)
}
void FActionModifier::OnConsume(ICharacterInterface* CharacterInterface)
{
	//CharacterIterface->ModifyAction(FGameplayTag, TSubclassOf<UComponent>, Default = Value(in case player has component how much is the current component going to be improved))

}
//Architecture should do something like this

