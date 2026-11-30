#include "Tags/SoundTags.h"

namespace SFXTags
{
	namespace Combat
	{
		namespace Weapons
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Gunshot, "SFXTags.Combat.Weapons.Gunshot", "Gunshot")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(BombDrop, "SFXTags.Combat.Weapons.BombDrop", "BombDrop")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(MissileLaunch, "SFXTags.Combat.Weapons.MissileLaunch", "MissileLaunch")
		}
		namespace Hits
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Explosion, "SFXTags.Combat.Hits.Explosion", "Explosion")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(BulletHit, "SFXTags.Combat.Hits.BulletHit", "BulletHit")
		}
		namespace Deaths
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(DeathExplosion, "SFXTags.Combat.Deaths.DeathExplosion", "DeathExplosion")
		}
	}
}