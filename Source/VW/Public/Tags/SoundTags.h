#pragma once

#include "NativeGameplayTags.h"

namespace SFXTags
{
	namespace Combat
	{
		namespace Weapons
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gunshot)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(BombDrop)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(MissileLaunch)
		}
		namespace Hits
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Explosion)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(BulletHit)
		}
		namespace Deaths
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(DeathExplosion)

		}
	}
}

