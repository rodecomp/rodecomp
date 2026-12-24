#include "Contents/Skills/SkillId.h"
#include "Contents/Items/ItemId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Window/UIEnums.h"
#include "Contents/CombatTypes.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/ClientState.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Items/WeaponType.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Messenger/EquipmentPropertyStore.h"
#include "Contents/Skills/SkillInfo.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Skills/PlayerSkillBundle.h"
#include "Contents/World/World.h"
#include "File/MapName.h"
#include "Script/LuaScript.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Skills/AMachineEffect.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Camera/Camera.h"

#include "Resource/MSGSTRINGID.h"
#include "Contents/Actors/Resources/BodyResources.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "UI/Items/UIItemParamChangeDisplayWnd.h"
#include <cstring>
#include <list>
#include <new>
#include <string>
#include <unordered_map>
#include <vector>

// GLOBAL: gl_24496
int g_screenShakeDuration;

// GLOBAL: gl_24497
char g_screenShakeMode;

// GLOBAL: gl_24702
const char g_playerNameKeyData[] = "가나다라마바사아자차카타파하가나다라마바사아자차카타파하";

// GLOBAL: gl_24649
const char* g_playerNameKey = g_playerNameKeyData;

// OFFSET: 0x00DFBAC0
// FUNCTION: fn_52041
bool CSession::IsHighJob(int job) const {
  if (job >= JT_NOVICE_H && job <= JT_CHICKEN2_H) {
    return true;
  }

  switch (job) {
  case JT_PIG_WHITESMITH:
  case JT_PIG_CREATOR:
  case JT_FOX_PROF:
  case JT_FOX_HWIZ:
  case JT_SHEEP_CHAMP:
  case JT_DOG_STALKER:
  case JT_DOG_ASSA_X:
  case JT_OSTRICH_SNIPER:
  case JT_OSTRICH_ZIPSI:
  case JT_OSTRICH_CROWN:
  case JT_SHEEP_HPRIEST:
  case JT_PORING_NOVICE_H:
  case JT_PECO_SWORD_H:
  case JT_FOX_MAGICIAN_H:
  case JT_OSTRICH_ARCHER_H:
  case JT_SHEEP_ACO_H:
  case JT_PIG_MERCHANT_H:
  case JT_DOG_THIEF_H:
  case JT_LION_KNIGHT_H:
  case JT_LION_CRUSADER_H:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00DFBB60
// FUNCTION: fn_52042
bool CSession::IsClassicJob(int job) const {
  if (job >= JT_SWORDMAN && job <= JT_DANCER) {
    return true;
  }

  return this->IsHighJob(job);
}

// OFFSET: 0x00DFBC00
// FUNCTION: fn_23585
__declspec(noinline) int CSession::IsTreeGroupTwo(int job) const {
  if (job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B) {
    return true;
  }

  switch (job) {
  case JT_PIG_GENETIC:
  case JT_SHEEP_SURA:
  case JT_SHEEP_ARCB:
  case JT_FOX_SORCERER:
  case JT_FOX_WARLOCK:
  case JT_DOG_G_CROSS:
  case JT_DOG_CHASER:
  case JT_OSTRICH_MINSTREL:
  case JT_OSTRICH_WANDER:
  case JT_FOX_WARLOCK_B:
  case JT_SHEEP_ARCB_B:
  case JT_DOG_G_CROSS_B:
  case JT_FOX_SORCERER_B:
  case JT_OSTRICH_MINSTREL_B:
  case JT_OSTRICH_WANDER_B:
  case JT_SHEEP_SURA_B:
  case JT_PIG_GENETIC_B:
  case JT_DOG_CHASER_B:
  case JT_PIG_MECHANIC:
  case JT_OSTRICH_RANGER:
  case JT_LION_ROYAL_GUARD:
  case JT_LION_RUNE_KNIGHT:
  case JT_PIG_MECHANIC_B:
  case JT_OSTRICH_RANGER_B:
  case JT_LION_ROYAL_GUARD_B:
  case JT_LION_RUNE_KNIGHT_B:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00DFBCA0
// FUNCTION: fn_23586
__declspec(noinline) bool CSession::IsTreeGroupThree(int job) const {
  if (job >= JT_DRAGON_KNIGHT && job <= JT_FOURTH_JOB_END) {
    return true;
  }
  if (job >= JT_SKY_EMPEROR && job < JT_UPPER_EXTENDED_JOB2_END) {
    return true;
  }
  if (job == JT_ALITEA || job == JT_ALITEA_RIDING) {
    return true;
  }
  return false;
}

// OFFSET: 0x00DFA600
// FUNCTION: fn_23576
bool CSession::IsNpcJob(int job) const {
  if ((job >= JT_WARPNPC && job < JT_MON_BEGIN) || (job >= JT_4_TOWER_14 && job <= JT_NPC_END)) {
    return true;
  }
  return false;
}

// OFFSET: 0x00DFA630
// FUNCTION: fn_23577
bool CSession::ValidateCharacterName(const char* name) {
  const int length = static_cast<int>(std::strlen(name));
  for (int index = 0; index < length; ++index) {
    if (name[index] < 0) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00DFA670
// FUNCTION: fn_23578
bool CSession::IsNavigationAllowed() const {
  const std::string name = ScriptMapName(this->m_navigationPlayerMap);
  for (auto it = this->m_navigationForbiddenMaps.begin(); it != this->m_navigationForbiddenMaps.end(); ++it) {
    if (std::strcmp(it->c_str(), name.c_str()) == 0) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00DFA810
// FUNCTION: fn_23579
bool CSession::IsNavigationActive() {
  if (g_windowMgr.itemShopWnd != 0) {
    return false;
  }
  if (g_windowMgr.HasNavigationBlocker() == true) {
    return false;
  }
  if (g_windowMgr.nCashWnd != 0) {
    return false;
  }
  return true;
}

// OFFSET: 0x00DFA840
// FUNCTION: fn_51579
int CSession::IsItemSlotListFull() {
  int count = 0;

  for (int i = 0; i < 10; ++i) {
    if (this->m_itemSlots[i].quantity) {
      ++count;
    }
  }

  return count == 10;
}

// OFFSET: 0x00DFA8D0
// FUNCTION: fn_23580
bool CSession::HasJobShieldSprite(int job, int shield) const {
  if (shield > 2000) {
    switch (job) {
    case JT_CHICKEN:
    case JT_CHICKEN2:
    case JT_MARRIED:
    case JT_SANTA:
    case JT_SUMMER:
    case JT_HANBOK:
    case JT_OKTOBERFEST:
    case JT_SUMMER2:
    case JT_CHICKEN_H:
    case JT_CHICKEN2_H:
    case JT_CHICKEN_B:
    case JT_CHICKEN2_B:
    case JT_GANGSI:
    case JT_DEATHKNIGHT:
    case JT_COLLECTOR:
    case JT_RUNE_CHICKEN:
    case JT_RUNE_CHICKEN_H:
    case JT_ROYAL_CHICKEN:
    case JT_ROYAL_CHICKEN_H:
    case JT_WOLF_RANGER:
    case JT_WOLF_RANGER_H:
    case JT_MADOGEAR:
    case JT_MADOGEAR_H:
    case JT_RUNE_CHICKEN2:
    case JT_RUNE_CHICKEN2_H:
    case JT_RUNE_CHICKEN3:
    case JT_RUNE_CHICKEN3_H:
    case JT_RUNE_CHICKEN4:
    case JT_RUNE_CHICKEN4_H:
    case JT_RUNE_CHICKEN5:
    case JT_RUNE_CHICKEN5_H:
    case JT_RUNE_CHICKEN_B:
    case JT_ROYAL_CHICKEN_B:
    case JT_WOLF_RANGER_B:
    case JT_MADOGEAR_B:
    case JT_DO_CART_SUMMONER:
    case JT_WOLF_WINDHAWK:
    case JT_MEISTER_MADOGEAR:
    case JT_DRAGON_KNIGHT_CHICKEN:
    case JT_IMPERIAL_GUARD_CHICKEN:
      return false;
    }

    return true;
  }

  switch (job) {
  case JT_TAEKWON:
  case JT_STAR:
  case JT_STAR2:
  case JT_LINKER:
  case JT_GANGSI:
  case JT_DEATHKNIGHT:
  case JT_COLLECTOR:
  case JT_WOLF_RANGER:
  case JT_WOLF_RANGER_H:
  case JT_MADOGEAR:
  case JT_MADOGEAR_H:
  case JT_WOLF_RANGER_B:
  case JT_MADOGEAR_B:
  case JT_TAEKWON_B:
  case JT_STAR_B:
  case JT_LINKER_B:
  case JT_STAR2_B:
  case JT_STAR_EMPEROR:
  case JT_SOUL_REAPER:
  case JT_STAR_EMPEROR_B:
  case JT_SOUL_REAPER_B:
  case JT_STAR2_EMPEROR:
  case JT_STAR2_EMPEROR_B:
  case JT_WOLF_WINDHAWK:
  case JT_MEISTER_MADOGEAR:
  case JT_SKY_EMPEROR:
  case JT_SOUL_ASCETIC:
  case JT_SKY_EMPEROR2:
    return false;
  case JT_NOVICE:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_NOVICE_B:
  case JT_SUPERNOVICE_B:
  case JT_SUPERNOVICE2:
  case JT_SUPERNOVICE2_B:
  case JT_HYPER_NOVICE:
    switch (shield) {
    case SHIELD_GUARD:
      return true;
    }
    return false;
  case JT_SWORDMAN:
  case JT_KNIGHT:
  case JT_CRUSADER:
  case JT_SWORDMAN_H:
  case JT_KNIGHT_H:
  case JT_CRUSADER_H:
  case JT_SWORDMAN_B:
  case JT_KNIGHT_B:
  case JT_CRUSADER_B:
  case JT_RUNE_KNIGHT:
  case JT_RUNE_KNIGHT_H:
  case JT_ROYAL_GUARD:
  case JT_ROYAL_GUARD_H:
  case JT_RUNE_KNIGHT_B:
  case JT_ROYAL_GUARD_B:
  case JT_DRAGON_KNIGHT:
  case JT_IMPERIAL_GUARD:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    switch (shield) {
    case SHIELD_GUARD:
    case SHIELD_BUCKLER:
    case SHIELD_SHIELD:
    case SHIELD_MIRRORSHIELD:
      return true;
    }
    return false;
  case JT_MAGICIAN:
  case JT_WIZARD:
  case JT_SAGE:
  case JT_MAGICIAN_H:
  case JT_WIZARD_H:
  case JT_SAGE_H:
  case JT_MAGICIAN_B:
  case JT_WIZARD_B:
  case JT_SAGE_B:
  case JT_WARLOCK:
  case JT_WARLOCK_H:
  case JT_SORCERER:
  case JT_SORCERER_H:
  case JT_WARLOCK_B:
  case JT_SORCERER_B:
  case JT_ARCH_MAGE:
  case JT_ELEMENTAL_MASTER:
    switch (shield) {
    case SHIELD_GUARD:
      return true;
    }
    return false;
  case JT_ARCHER:
  case JT_HUNTER:
  case JT_BARD:
  case JT_DANCER:
  case JT_ARCHER_H:
  case JT_HUNTER_H:
  case JT_BARD_H:
  case JT_DANCER_H:
  case JT_ARCHER_B:
  case JT_HUNTER_B:
  case JT_BARD_B:
  case JT_DANCER_B:
  case JT_RANGER:
  case JT_RANGER_H:
  case JT_MINSTREL:
  case JT_WANDERER:
  case JT_MINSTREL_H:
  case JT_WANDERER_H:
  case JT_RANGER_B:
  case JT_MINSTREL_B:
  case JT_WANDERER_B:
  case JT_WINDHAWK:
  case JT_TROUBADOUR:
  case JT_TROUVERE:
    switch (shield) {
    case SHIELD_GUARD:
      return true;
    }
    return false;
  case JT_ACOLYTE:
  case JT_PRIEST:
  case JT_ACOLYTE_H:
  case JT_PRIEST_H:
  case JT_ACOLYTE_B:
  case JT_PRIEST_B:
  case JT_ARCHBISHOP:
  case JT_ARCHBISHOP_H:
  case JT_ARCHBISHOP_B:
  case JT_CARDINAL:
    switch (shield) {
    case SHIELD_GUARD:
    case SHIELD_BUCKLER:
      return true;
    }
    return false;
  case JT_MERCHANT:
  case JT_BLACKSMITH:
  case JT_ALCHEMIST:
  case JT_MERCHANT_H:
  case JT_BLACKSMITH_H:
  case JT_ALCHEMIST_H:
  case JT_MERCHANT_B:
  case JT_BLACKSMITH_B:
  case JT_ALCHEMIST_B:
  case JT_MECHANIC:
  case JT_MECHANIC_H:
  case JT_GENETIC:
  case JT_GENETIC_H:
  case JT_MECHANIC_B:
  case JT_GENETIC_B:
  case JT_MEISTER:
  case JT_BIOLO:
    switch (shield) {
    case SHIELD_GUARD:
    case SHIELD_BUCKLER:
      return true;
    }
    return false;
  case JT_THIEF:
  case JT_ASSASSIN:
  case JT_ROGUE:
  case JT_THIEF_H:
  case JT_ASSASSIN_H:
  case JT_ROGUE_H:
  case JT_THIEF_B:
  case JT_ASSASSIN_B:
  case JT_ROGUE_B:
  case JT_GUILLOTINE_CROSS:
  case JT_GUILLOTINE_CROSS_H:
  case JT_SHADOW_CHASER:
  case JT_SHADOW_CHASER_H:
  case JT_GUILLOTINE_CROSS_B:
  case JT_SHADOW_CHASER_B:
  case JT_SHADOW_CROSS:
  case JT_ABYSS_CHASER:
    switch (shield) {
    case SHIELD_GUARD:
    case SHIELD_BUCKLER:
      return true;
    }
    return false;
  case JT_DO_SUMMONER:
  case JT_DO_SUMMONER_B:
  case JT_SPIRIT_HANDLER:
    switch (shield) {
    case SHIELD_GUARD:
    case SHIELD_BUCKLER:
    case SHIELD_SHIELD:
    case SHIELD_MIRRORSHIELD:
      return true;
    }
    return false;
  case JT_DRUID:
  case JT_DRUID_B:
  case JT_KARNOS:
  case JT_KARNOS_B:
  case JT_ALITEA:
    switch (shield) {
    case SHIELD_GUARD:
    case SHIELD_BUCKLER:
    case SHIELD_MIRRORSHIELD:
      return true;
    }
    return false;
  }

  return false;
}

// OFFSET: 0x00DFAC70
// FUNCTION: fn_23581
bool CSession::IsJobWeaponTypeAllowed(int job, std::int64_t weaponType) const {
  switch (job) {
  case JT_GUNSLINGER:
  case JT_GUNSLINGER_B:
    switch (weaponType) {
    case W_REVOLVER:
    case W_RIFLE:
    case W_GATLING:
    case W_SHOTGUN:
    case W_GRENADE:
      return true;
    }
    break;
  case JT_NINJA:
  case JT_NINJA_B:
    return weaponType == W_HUUMA;
  case JT_STAR:
  case JT_STAR2:
  case JT_STAR_B:
  case JT_STAR2_B:
  case JT_STAR_EMPEROR:
  case JT_STAR_EMPEROR_B:
  case JT_STAR2_EMPEROR:
  case JT_STAR2_EMPEROR_B:
  case JT_SKY_EMPEROR:
  case JT_SKY_EMPEROR2:
    return weaponType == W_BOOK;
  case JT_LINKER:
  case JT_WARLOCK:
  case JT_WARLOCK_H:
  case JT_WARLOCK_B:
  case JT_LINKER_B:
  case JT_SOUL_REAPER:
  case JT_SOUL_REAPER_B:
  case JT_ARCH_MAGE:
  case JT_SOUL_ASCETIC:
    switch (weaponType) {
    case W_DAGGER:
    case W_STAFF:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_NOVICE:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_NOVICE_B:
  case JT_SUPERNOVICE_B:
  case JT_SUPERNOVICE2:
  case JT_SUPERNOVICE2_B:
  case JT_HYPER_NOVICE:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_1HAXE:
    case W_MACE:
    case W_STAFF:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_SWORDMAN:
  case JT_SWORDMAN_H:
  case JT_SWORDMAN_B:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_2HSWORD:
    case W_1HSPEAR:
    case W_2HSPEAR:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
    case W_2HMACE:
      return true;
    }
    break;
  case JT_MAGICIAN:
  case JT_MAGICIAN_H:
  case JT_MAGICIAN_B:
    switch (weaponType) {
    case W_DAGGER:
    case W_STAFF:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_ARCHER:
  case JT_ARCHER_H:
  case JT_ARCHER_B:
    switch (weaponType) {
    case W_DAGGER:
    case W_BOW:
      return true;
    }
    break;
  case JT_ACOLYTE:
  case JT_ACOLYTE_H:
  case JT_ACOLYTE_B:
    switch (weaponType) {
    case W_MACE:
    case W_STAFF:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_MERCHANT:
  case JT_MERCHANT_H:
  case JT_MERCHANT_B:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
      return true;
    }
    break;
  case JT_THIEF:
  case JT_THIEF_H:
  case JT_THIEF_B:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_BOW:
      return true;
    }
    break;
  case JT_KNIGHT:
  case JT_CHICKEN:
  case JT_KNIGHT_H:
  case JT_CHICKEN_H:
  case JT_KNIGHT_B:
  case JT_CHICKEN_B:
  case JT_RUNE_KNIGHT:
  case JT_RUNE_KNIGHT_H:
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN_H:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5:
  case JT_RUNE_CHICKEN5_H:
  case JT_RUNE_KNIGHT_B:
  case JT_RUNE_CHICKEN_B:
  case JT_DRAGON_KNIGHT:
  case JT_DRAGON_KNIGHT_CHICKEN:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_2HSWORD:
    case W_1HSPEAR:
    case W_2HSPEAR:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
    case W_2HMACE:
      return true;
    }
    break;
  case JT_PRIEST:
  case JT_PRIEST_H:
  case JT_PRIEST_B:
  case JT_ARCHBISHOP:
  case JT_ARCHBISHOP_H:
  case JT_ARCHBISHOP_B:
  case JT_CARDINAL:
    switch (weaponType) {
    case W_MACE:
    case W_STAFF:
    case W_BOOK:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_BLACKSMITH:
  case JT_BLACKSMITH_H:
  case JT_BLACKSMITH_B:
  case JT_MECHANIC:
  case JT_MECHANIC_H:
  case JT_MADOGEAR:
  case JT_MADOGEAR_H:
  case JT_MECHANIC_B:
  case JT_MADOGEAR_B:
  case JT_MEISTER:
  case JT_MEISTER_MADOGEAR:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
      return true;
    }
    break;
  case JT_HUNTER:
  case JT_HUNTER_H:
  case JT_HUNTER_B:
  case JT_RANGER:
  case JT_RANGER_H:
  case JT_WOLF_RANGER:
  case JT_WOLF_RANGER_H:
  case JT_RANGER_B:
  case JT_WOLF_RANGER_B:
  case JT_WINDHAWK:
    switch (weaponType) {
    case W_DAGGER:
    case W_BOW:
      return true;
    }
    break;
  case JT_ASSASSIN:
  case JT_ASSASSIN_H:
  case JT_ASSASSIN_B:
  case JT_GUILLOTINE_CROSS:
  case JT_GUILLOTINE_CROSS_H:
  case JT_GUILLOTINE_CROSS_B:
  case JT_SHADOW_CROSS:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_1HAXE:
    case W_KATAR:
    case W_DOUBLE_DD:
    case W_DOUBLE_SS:
    case W_DOUBLE_AA:
    case W_DOUBLE_DS:
    case W_DOUBLE_DA:
    case W_DOUBLE_SA:
      return true;
    }
    break;
  case JT_WIZARD:
  case JT_WIZARD_H:
  case JT_WIZARD_B:
    switch (weaponType) {
    case W_DAGGER:
    case W_STAFF:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_CRUSADER:
  case JT_CHICKEN2:
  case JT_CRUSADER_H:
  case JT_CHICKEN2_H:
  case JT_CRUSADER_B:
  case JT_CHICKEN2_B:
  case JT_ROYAL_GUARD:
  case JT_ROYAL_GUARD_H:
  case JT_ROYAL_CHICKEN:
  case JT_ROYAL_CHICKEN_H:
  case JT_ROYAL_GUARD_B:
  case JT_ROYAL_CHICKEN_B:
  case JT_IMPERIAL_GUARD:
  case JT_IMPERIAL_GUARD_CHICKEN:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_2HSWORD:
    case W_1HSPEAR:
    case W_2HSPEAR:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
      return true;
    }
    break;
  case JT_ROGUE:
  case JT_ROGUE_H:
  case JT_ROGUE_B:
  case JT_SHADOW_CHASER:
  case JT_SHADOW_CHASER_H:
  case JT_SHADOW_CHASER_B:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_BOW:
      return true;
    }
    break;
  case JT_BARD:
  case JT_BARD_H:
  case JT_BARD_B:
  case JT_MINSTREL:
  case JT_MINSTREL_H:
  case JT_MINSTREL_B:
  case JT_TROUBADOUR:
    switch (weaponType) {
    case W_DAGGER:
    case W_BOW:
    case W_MUSICAL:
      return true;
    }
    break;
  case JT_ALCHEMIST:
  case JT_ALCHEMIST_H:
  case JT_ALCHEMIST_B:
  case JT_GENETIC:
  case JT_GENETIC_H:
  case JT_GENETIC_B:
  case JT_BIOLO:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
    case W_STAFF:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_MONK:
  case JT_MONK_H:
  case JT_MONK_B:
  case JT_SURA:
  case JT_SURA_H:
  case JT_SURA_B:
  case JT_INQUISITOR:
    switch (weaponType) {
    case W_MACE:
    case W_STAFF:
    case W_KNUCKLE:
    case W_2HSTAFF:
      return true;
    }
    break;
  case JT_SAGE:
  case JT_SAGE_H:
  case JT_SAGE_B:
  case JT_SORCERER:
  case JT_SORCERER_H:
  case JT_SORCERER_B:
  case JT_ELEMENTAL_MASTER:
    switch (weaponType) {
    case W_DAGGER:
    case W_1HSWORD:
    case W_STAFF:
    case W_BOOK:
    case W_2HSTAFF:
      return true;
    case JT_DANCER:
    case JT_DANCER_H:
    case JT_DANCER_B:
    case JT_WANDERER:
    case JT_WANDERER_H:
    case JT_WANDERER_B:
    case JT_TROUVERE:
      switch (weaponType) {
      case W_DAGGER:
      case W_BOW:
      case W_WHIP:
        return true;
      }
      break;
    }
    break;
  case JT_GANGSI:
  case JT_DEATHKNIGHT:
  case JT_COLLECTOR:
    return true;
  default:
    if (weaponType == W_DAGGER) {
      return true;
    }
    break;
  }

  return false;
}

// OFFSET: 0x00E19110
// FUNCTION: fn_23835
int CSession::InheritedJob(int job) {
  job = this->m_hotkeyScript->TableInteger("JobInheritTable", LUA_TABLE_KEY_INTEGER, reinterpret_cast<const void*>(job));
  const int replacement = this->m_hotkeyScript->TableInteger("JOB_INHERIT_LIST2", LUA_TABLE_KEY_INTEGER, reinterpret_cast<const void*>(job));
  return replacement != -1 ? replacement : job;
}

// OFFSET: 0x00E25B70
// FUNCTION: fn_23907
void CSession::InitializeSkillTree() {
  int count = 0;
  if (!this->m_hotkeyScript->Call("GetInheritJob", "d>d", this->m_job, &count) || count == -1) {
    return;
  }

  this->m_skillBundle.ClearGroups();
  this->m_skillBundle.ClearExtra();
  this->m_skillBundle.ClearLevelChanges();

  for (int index = count; index > 0; --index) {
    const int inherited = this->InheritedJob(index);
    int group = 1;
    if (inherited == JT_NOVICE || this->InheritedJob(index + 1) == JT_NOVICE || inherited == JT_DO_SUMMONER || inherited == JT_DO_SUMMONER_B) {
      group = 0;
    } else if (this->IsTreeGroupTwo(inherited) == 1) {
      group = 2;
    } else if (inherited == JT_STAR_EMPEROR || inherited == JT_SOUL_REAPER || inherited == JT_STAR_EMPEROR_B || inherited == JT_SOUL_REAPER_B) {
      group = 2;
    } else if (this->IsTreeGroupThree(inherited) == true) {
      group = 3;
    }

    switch (inherited) {
    case JT_SKY_EMPEROR:
    case JT_SOUL_ASCETIC:
      group = 3;
      break;
    case JT_SHINKIRO:
    case JT_SHIRANUI:
    case JT_NIGHT_WATCH:
    case JT_HYPER_NOVICE:
    case JT_ALITEA:
      group = 2;
      break;
    case JT_SPIRIT_HANDLER:
      group = 1;
      break;
    default:
      break;
    }

    this->m_hotkeyScript->Call("InitSkillTreeView", "dd", inherited, group);
  }
}

// OFFSET: 0x00DE0830
// FUNCTION: fn_23461
int CSession::GetRealWeaponId(int weapon) const {
  int real = 0;
  if (g_session.m_hotkeyScript->Call("GetRealWeaponId", "d>d", weapon, &real)) {
    return real;
  }
  return weapon;
}

// OFFSET: 0x00DFB4B0
// FUNCTION: fn_23583
bool CSession::IsJobWeaponAllowed(int job, int slot, std::int64_t weapon) const {
  if (weapon >= 105) {
    if (job == JT_ASSASSIN || job == JT_ASSASSIN_H || job == JT_ASSASSIN_B || job == JT_GUILLOTINE_CROSS || job == JT_GUILLOTINE_CROSS_H ||
      job == JT_GUILLOTINE_CROSS_B || job == JT_SHADOW_CROSS) {
      if (g_session.GetWeaponViewValue(static_cast<int>(weapon >> 32)) > 0) {
        weapon = GetDualWieldWeaponType(static_cast<int>(weapon), static_cast<int>(weapon >> 32));
      } else {
        weapon = GetWeaponViewValue(static_cast<int>(weapon));
      }
    } else {
      weapon = GetWeaponViewValue(static_cast<int>(weapon));
    }
  }

  const std::int64_t view = g_session.GetRealWeaponId(static_cast<int>(weapon));
  bool result = false;

  switch (job) {
  case JT_GUNSLINGER:
  case JT_REBELLION:
  case JT_GUNSLINGER_B:
  case JT_REBELLION_B:
  case JT_NIGHT_WATCH:
    switch (view) {
    case W_RIFLE:
    case W_GATLING:
    case W_SHOTGUN:
    case W_GRENADE:
      result = true;
      break;
    default:
      break;
    }
    break;
  case JT_NINJA:
  case JT_KAGEROU:
  case JT_OBORO:
  case JT_NINJA_B:
  case JT_KAGEROU_B:
  case JT_OBORO_B:
  case JT_SHINKIRO:
  case JT_SHIRANUI:
    if (view == W_HUUMA) {
      result = true;
    }
    break;
  case JT_WIZARD:
  case JT_WIZARD_H:
  case JT_WIZARD_B:
  case JT_LINKER:
  case JT_WARLOCK:
  case JT_WARLOCK_H:
  case JT_WARLOCK_B:
  case JT_LINKER_B:
  case JT_SOUL_REAPER:
  case JT_SOUL_REAPER_B:
  case JT_ARCH_MAGE:
  case JT_SOUL_ASCETIC:
    if (view == W_DAGGER && slot == SEX_MALE) {
      result = true;
    } else if ((view == W_STAFF || view == W_2HSTAFF) && slot == SEX_FEMALE) {
      result = true;
    }
    break;
  case JT_ARCHER:
  case JT_ARCHER_H:
  case JT_ARCHER_B:
    if (view != W_BOW) {
      result = true;
    }
    break;
  case JT_NOVICE:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_NOVICE_B:
  case JT_SUPERNOVICE_B:
  case JT_SUPERNOVICE2:
  case JT_SUPERNOVICE2_B:
  case JT_HYPER_NOVICE:
    switch (slot) {
    case SEX_FEMALE:
      if (view == W_DAGGER) {
        result = true;
      }
      break;
    case SEX_MALE:
      switch (view) {
      case W_1HSWORD:
      case W_2HSWORD:
      case W_1HAXE:
      case W_2HAXE:
      case W_MACE:
      case W_2HMACE:
      case W_STAFF:
      case W_2HSTAFF:
        result = true;
        break;
      default:
        break;
      }
      break;
    }
    break;
  case JT_MAGICIAN:
  case JT_MAGICIAN_H:
  case JT_MAGICIAN_B:
    if (view == W_DAGGER) {
      result = true;
    }
    break;
  case JT_MERCHANT:
  case JT_MERCHANT_H:
  case JT_MERCHANT_B:
    if (view == W_DAGGER) {
      result = true;
    }
    break;
  case JT_PRIEST:
  case JT_PRIEST_H:
  case JT_PRIEST_B:
  case JT_ARCHBISHOP:
  case JT_ARCHBISHOP_H:
  case JT_ARCHBISHOP_B:
  case JT_CARDINAL:
    if (view == W_BOOK) {
      result = true;
    }
    break;
  case JT_BLACKSMITH:
  case JT_BLACKSMITH_H:
  case JT_BLACKSMITH_B:
  case JT_MECHANIC:
  case JT_MECHANIC_H:
  case JT_MADOGEAR:
  case JT_MADOGEAR_H:
  case JT_MECHANIC_B:
  case JT_MADOGEAR_B:
  case JT_MEISTER:
  case JT_MEISTER_MADOGEAR:
  case JT_DRUID:
  case JT_DRUID_B:
  case JT_KARNOS:
  case JT_KARNOS_B:
  case JT_ALITEA:
    switch (view) {
    case W_1HSWORD:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
      result = true;
      break;
    default:
      break;
    }
    break;
  case JT_ASSASSIN:
  case JT_ASSASSIN_H:
  case JT_ASSASSIN_B:
  case JT_GUILLOTINE_CROSS:
  case JT_GUILLOTINE_CROSS_H:
  case JT_GUILLOTINE_CROSS_B:
  case JT_SHADOW_CROSS:
    switch (view) {
    case W_KATAR:
    case W_DOUBLE_DD:
    case W_DOUBLE_SS:
    case W_DOUBLE_AA:
    case W_DOUBLE_DS:
    case W_DOUBLE_DA:
    case W_DOUBLE_SA:
      result = true;
      break;
    default:
      break;
    }
    break;
  case JT_SAGE:
  case JT_SAGE_H:
  case JT_SAGE_B:
  case JT_SORCERER:
  case JT_SORCERER_H:
  case JT_SORCERER_B:
  case JT_ELEMENTAL_MASTER:
    switch (view) {
    case W_2HSPEAR:
    case W_STAFF:
    case W_BOOK:
    case W_2HSTAFF:
      result = true;
      break;
    default:
      break;
    }
    break;
  case JT_ALCHEMIST:
  case JT_ALCHEMIST_H:
  case JT_ALCHEMIST_B:
  case JT_GENETIC:
  case JT_GENETIC_H:
  case JT_GENETIC_B:
  case JT_BIOLO:
    switch (view) {
    case W_1HSWORD:
    case W_1HAXE:
    case W_2HAXE:
    case W_MACE:
      result = true;
      break;
    default:
      break;
    }
    break;
  case JT_SWORDMAN:
  case JT_SWORDMAN_H:
  case JT_SWORDMAN_B:
    if (view == W_1HSPEAR || view == W_2HSPEAR) {
      result = true;
    }
    break;
  case JT_KNIGHT:
  case JT_CHICKEN:
  case JT_KNIGHT_H:
  case JT_CHICKEN_H:
  case JT_KNIGHT_B:
  case JT_CHICKEN_B:
  case JT_RUNE_KNIGHT:
  case JT_RUNE_KNIGHT_H:
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN_H:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5:
  case JT_RUNE_CHICKEN5_H:
  case JT_RUNE_KNIGHT_B:
  case JT_RUNE_CHICKEN_B:
  case JT_DRAGON_KNIGHT:
  case JT_DRAGON_KNIGHT_CHICKEN:
    if (view == W_1HSPEAR || view == W_2HSPEAR) {
      result = true;
    }
    break;
  case JT_CRUSADER:
  case JT_CHICKEN2:
  case JT_CRUSADER_H:
  case JT_CHICKEN2_H:
  case JT_CRUSADER_B:
  case JT_CHICKEN2_B:
  case JT_ROYAL_GUARD:
  case JT_ROYAL_GUARD_H:
  case JT_ROYAL_CHICKEN:
  case JT_ROYAL_CHICKEN_H:
  case JT_ROYAL_GUARD_B:
  case JT_ROYAL_CHICKEN_B:
  case JT_IMPERIAL_GUARD:
  case JT_IMPERIAL_GUARD_CHICKEN:
    if (view == W_1HSPEAR || view == W_2HSPEAR) {
      result = true;
    }
    break;
  case JT_MONK:
  case JT_MONK_H:
  case JT_MONK_B:
  case JT_SURA:
  case JT_SURA_H:
  case JT_SURA_B:
  case JT_INQUISITOR:
    if (view == W_FIST || view == W_KNUCKLE) {
      result = true;
    }
    break;
  case JT_THIEF:
  case JT_THIEF_H:
  case JT_THIEF_B:
    if (view == W_BOW) {
      result = true;
    }
    break;
  case JT_HUNTER:
  case JT_HUNTER_H:
  case JT_HUNTER_B:
  case JT_RANGER:
  case JT_RANGER_H:
  case JT_WOLF_RANGER:
  case JT_WOLF_RANGER_H:
  case JT_RANGER_B:
  case JT_WOLF_RANGER_B:
  case JT_WINDHAWK:
  case JT_WOLF_WINDHAWK:
    if (view == W_BOW) {
      result = true;
    }
    break;
  case JT_ROGUE:
  case JT_ROGUE_H:
  case JT_ROGUE_B:
  case JT_SHADOW_CHASER:
  case JT_SHADOW_CHASER_H:
  case JT_SHADOW_CHASER_B:
  case JT_ABYSS_CHASER:
    if (view == W_BOW) {
      result = true;
    }
    break;
  case JT_BARD:
  case JT_DANCER:
  case JT_BARD_H:
  case JT_DANCER_H:
  case JT_BARD_B:
  case JT_DANCER_B:
  case JT_MINSTREL:
  case JT_WANDERER:
  case JT_MINSTREL_H:
  case JT_WANDERER_H:
  case JT_MINSTREL_B:
  case JT_WANDERER_B:
  case JT_TROUBADOUR:
  case JT_TROUVERE:
    if (view == W_BOW) {
      result = true;
    }
    break;
  default:
    break;
  }

  return result;
}


// OFFSET: 0x00E0AB60
// FUNCTION: fn_23803
std::string CSession::GetWeaponName(int weapon) {
  const unsigned index = GetRealWeaponId(weapon);
  if (index >= this->m_weaponNames.size()) {
    return this->m_weaponNames[0];
  }

  return this->m_weaponNames[index];
}

// OFFSET: 0x00DE3800
// FUNCTION: fn_23482
const char* CSession::GetWeaponClassName(int item) {
  const char* name = nullptr;
  if (g_session.m_hotkeyScript->Call("ReqWeaponNameByClassNum", "d>s", FindItemDescription(item).viewId, &name)) {
    return name;
  }

  return "";
}

// OFFSET: 0x00E19370
// FUNCTION: fn_23837
std::string CSession::GetWeaponActName(int job, int sex, int weapon, int weaponItem, int costume) {
  return g_equipmentResourceMgr->GetWeaponResourceName(0, job, sex, weapon, weaponItem, costume);
}

// OFFSET: 0x00E193E0
// FUNCTION: fn_23838
std::string CSession::GetWeaponEffectActName(int job, int sex, int weapon, int weaponItem, int effect, int costume) {
  return std::string(g_equipmentResourceMgr->GetWeaponEffectResourceName(0, job, sex, weapon, weaponItem, effect, costume));
}

// OFFSET: 0x00E19450
// FUNCTION: fn_23839
std::string CSession::GetWeaponEffectSprName(int job, int sex, int weapon, int weaponItem, int effect, int costume) {
  return g_equipmentResourceMgr->GetWeaponEffectResourceName(1, job, sex, weapon, weaponItem, effect, costume);
}

// OFFSET: 0x00E194C0
// FUNCTION: fn_23840
std::string CSession::GetWeaponSprName(int job, int sex, int weapon, int weaponItem, int costume) {
  return g_equipmentResourceMgr->GetWeaponResourceName(1, job, sex, weapon, weaponItem, costume);
}

// OFFSET: 0x00DFBE10
// FUNCTION: fn_23590
bool CSession::IsVisibleJob(int job) const {
  return job != JT_WARPNPC && job != JT_EFFECTLAUNCHER && job != JT_HIDDEN_NPC;
}

// OFFSET: 0x00E19230
// FUNCTION: fn_23836
std::string CSession::GetJobTitleString(int job) {
  const char* title = nullptr;

  if (g_session.m_hotkeyScript->Call("GetTitleString", "d>s", job, &title)) {
    return title ? title : "";
  }

  return "";
}

// OFFSET: 0x00E19530
// FUNCTION: fn_23841
__declspec(noinline) int CSession::GetWeaponViewValue(int weapon) const {
  const int value = FindItemDescription(weapon).viewId;

  if ((weapon > 2100 && weapon < 2200) || (weapon >= 28901 && weapon <= 28998)) {
    return -1;
  }
  if (weapon >= 460000 && weapon <= 469999) {
    return -1;
  }

  return value;
}

// OFFSET: 0x00E248F0
// FUNCTION: fn_23898
int CSession::GetDualWieldWeaponType(int first, int second) const {
  int main = first;
  int result = W_FIST;
  int sub;

  if (first == 0) {
    main = second;

    if (second == 0) {
      goto finished;
    }

    sub = 0;
  } else {
    sub = second;
  }

  if (main >= 1100 && main < 1150 || main >= 13400 && main < 13500 || (main >= 500000 && main <= 509999)) {
    result = W_1HSWORD;

    if (sub >= 1100 && sub < 1150 || sub >= 13400 && sub < 13500 || (sub >= 500000 && sub <= 509999)) {
      return W_DOUBLE_SS;
    } else if (sub >= 1200 && sub < 1250 || sub >= 13000 && sub < 13100 || sub >= 28700 && sub < 28900 ||
      (sub >= 510000 && sub <= 519999)) {
      return W_DOUBLE_DS;
    } else if (sub >= 1300 && sub < 1350 || (sub >= 520000 && sub <= 529999)) {
      return W_DOUBLE_SA;
    }
  } else if (main >= 1200 && main < 1250 || main >= 13000 && main < 13100 || main >= 28700 && main < 28900 ||
    (main >= 510000 && main <= 519999)) {
    result = W_DAGGER;

    if (sub >= 1100 && sub < 1150 || sub >= 13400 && sub < 13500 || (sub >= 500000 && sub <= 509999)) {
      return W_DOUBLE_DS;
    } else if (sub >= 1200 && sub < 1250 || sub >= 13000 && sub < 13100 || sub >= 28700 && sub < 28900 ||
      (sub >= 510000 && sub <= 519999)) {
      return W_DOUBLE_DD;
    } else if (sub >= 1300 && sub < 1350 || (sub >= 520000 && sub <= 529999)) {
      return W_DOUBLE_DA;
    }
  } else if (main >= 1300 && main < 1350 || (main >= 520000 && main <= 529999)) {
    result = W_1HAXE;

    if (sub >= 1300 && sub < 1350 || (sub >= 520000 && sub <= 529999)) {
      return W_DOUBLE_AA;
    }
  }

finished:
  return result;
}

// OFFSET: 0x00E25970
// FUNCTION: fn_23906
bool CSession::ResetHotkeySlots() {
  g_session.m_hotkeyScript->Call("ResetTheHotKey", "dddd", 1, 132, 192, 18);
  return g_session.m_hotkeyScript->Call("ResetTheHotKey", "dddd", 1, 135, 36, 18);
}

// OFFSET: 0x00E25E60
// FUNCTION: fn_23909
void CSession::InsertPair(int key, int value) {
  for (std::vector<std::pair<int, int>>::iterator it = this->keyValues.begin(); it != this->keyValues.end(); ++it) {
    if (key == it->first) {
      it->second = value;
      return;
    }
  }

  this->keyValues.push_back(std::make_pair(key, value));
}

// OFFSET: 0x00E0A1F0
// FUNCTION: fn_23792
int CSession::GetPairValue() const {
  int value = -1;
  for (int i = 0; i < 3; ++i) {
    if (this->m_pairValues[i] != -1) {
      value = this->m_pairValues[i];
    }
  }
  return value;
}

// OFFSET: 0x00E0A220
// FUNCTION: fn_23793
int CSession::GetPetTargetAid() const {
  int target = 0;
  std::uint32_t aid = this->m_homunAid;
  CGameMode* mode;
  CRenderObject* actor;
  if (aid != 0 && (mode = g_modeMgr.GetGameMode()) != nullptr &&
      (actor = mode->scene->GetGameActorByAID(aid)) != nullptr) {
    target = static_cast<CGameActor*>(actor)->hitTargetAid;
  }

  aid = this->m_mercenaryAid;
  if (aid != 0 && (mode = g_modeMgr.GetGameMode()) != nullptr &&
      (actor = mode->scene->GetGameActorByAID(aid)) != nullptr) {
    target = static_cast<CGameActor*>(actor)->hitTargetAid;
  }

  if (target > 0) {
    mode = g_modeMgr.GetGameMode();
    if (mode == nullptr || mode->scene->GetGameActorByAID(target) == nullptr) {
      return 0;
    }
  }
  return target;
}

// OFFSET: 0x00E08B40
// FUNCTION: fn_23770
float CSession::GetSkillFactor(int job) const {
  if (!g_session.IsBabyJob(job)) {
    return 1.0f;
  }

  if (g_session.IsDoramJob(job) == true) {
    return 0.8f;
  }

  if ((job >= JT_NOVICE_B && job <= JT_THIEF_B) || job == JT_SUPERNOVICE_B || job == JT_SUPERNOVICE2_B) {
    return 0.75f;
  }

  return 0.82f;
}

// OFFSET: 0x00E1D950
// FUNCTION: fn_23854
int CSession::GetBattleFieldMode() const {
  return g_modeMgr.GetGameMode()->scene->isBattleFieldMode;
}

// OFFSET: 0x00E1D970
// FUNCTION: fn_23855
bool CSession::IsShadowItemType(int type) const {
  return type == TYPE_CASH_POINT_ITEM;
}

// OFFSET: 0x00E1D980
// FUNCTION: fn_23856
bool CSession::IsConsumableItemType(int type) const {
  if (type == TYPE_HEAL || type == TYPE_SCHANGE || type == TYPE_SPECIAL || type == TYPE_CASH_POINT_ITEM) {
    return true;
  }
  return false;
}

// OFFSET: 0x00E1D9B0
// FUNCTION: fn_23857
bool CSession::IsCostumeLocation(int location) const {
  switch (location) {
  case EQP_COSTUME_HEAD_TOP:
  case EQP_COSTUME_HEAD_MID:
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID:
  case EQP_COSTUME_HEAD_LOW:
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_LOW:
  case EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
  case EQP_COSTUME_GARMENT:
  case EQP_COSTUME_FLOOR:
  case EQP_SHADOW_ARMOR:
  case EQP_SHADOW_WEAPON:
  case EQP_SHADOW_SHIELD:
  case EQP_SHADOW_SHOES:
  case EQP_SHADOW_ACC_R:
  case EQP_SHADOW_ACC_L:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E1DA40
// FUNCTION: fn_23858
int CSession::IsBerserkActive() const {
  for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
    if (effect.id == EFST_BERSERK) {
      return 1;
    }
  }
  return 0;
}

// OFFSET: 0x00E1DA70
// FUNCTION: fn_23859
int CSession::IsTrickDeadActive() const {
  for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
    if (effect.id == EFST_TRICKDEAD) {
      return 1;
    }
  }
  return 0;
}

// OFFSET: 0x00E1DAA0
// FUNCTION: fn_23860
int CSession::GetMapProperty08() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 8);
}

// OFFSET: 0x00E1DAB0
// FUNCTION: fn_23861
int CSession::GetMapProperty07() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 7);
}

// OFFSET: 0x00E1DAC0
// FUNCTION: fn_23862
int CSession::GetMapProperty13() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 0x13);
}

// OFFSET: 0x00E1DAD0
// FUNCTION: fn_23863
int CSession::GetMapProperty11() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 0x11);
}

// OFFSET: 0x00E1DAE0
// FUNCTION: fn_23864
int CSession::GetMapProperty10() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 0x10);
}

// OFFSET: 0x00E1DAF0
// FUNCTION: fn_23865
int CSession::GetMapProperty12() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 0x12);
}

// OFFSET: 0x00E1DB00
// FUNCTION: fn_23866
int CSession::GetMapProperty09() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 9);
}

// OFFSET: 0x00E1DB10
// FUNCTION: fn_23867
int CSession::GetMapProperty0F() const {
  return g_mapPropertyMgr->GetValue(this->mapPropertyId, 0xF);
}

// OFFSET: 0x00E1DB20
// FUNCTION: fn_23868
bool CSession::IsEquipItemType(int type) const {
  if (type == TYPE_ARMOR || type == TYPE_ARMORTM || type == TYPE_ARMORTB || type == TYPE_ARMORMB || type == TYPE_ARMORTMB || type == TYPE_WEAPON || type == TYPE_BOW || type == TYPE_BOTHHAND || type == TYPE_GUN) {
    return true;
  }
  return false;
}

// OFFSET: 0x00E1DB60
// FUNCTION: fn_23869
bool CSession::IsMiscItemType(int type) const {
  if (type == TYPE_CARD || type == TYPE_EVENT || type == TYPE_PETEGG || type == TYPE_ARROW || type == TYPE_AMMO || type == TYPE_THROWWEAPON || type == TYPE_CANNONBALL) {
    return true;
  }
  return false;
}

// OFFSET: 0x00E1DBA0
// FUNCTION: fn_23870
bool CSession::HasTrackedAchievements() const {
  return this->trackedAchievements.size() != 0;
}

// OFFSET: 0x00E1DBD0
// FUNCTION: fn_23871
int CSession::HasActiveSkillEffect(int id) const {
  for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
    if (effect.id == id) {
      return 1;
    }
  }
  return 0;
}

// OFFSET: 0x00E1DC00
// FUNCTION: fn_23872
int CSession::IsGuardianJob(int job) const {
  return job == JT_ARCHER_GUARDIAN || job == JT_KNIGHT_GUARDIAN || job == JT_SOLDIER_GUARDIAN ? 1 : 0;
}

// OFFSET: 0x00E1DF50
// FUNCTION: fn_23887
int CSession::IsPlayerJobId(int job) const {
  return IsPlayerJob(job);
}

// OFFSET: 0x00E1E050
// FUNCTION: fn_23892
bool CSession::IsSuperNoviceJob(int job) const {
  if (job == JT_SUPERNOVICE || job == JT_SUPERNOVICE_B || job == JT_PORING_SNOVICE || job == JT_PORING_SNOVICE_B) {
    return true;
  }
  return false;
}

// OFFSET: 0x00E1E080
// FUNCTION: fn_23893
bool CSession::IsSuperNoviceClass(int job) const {
  if (this->IsSuperNoviceJob(job) || this->IsSuperNovice2Job(job) || job == JT_HYPER_NOVICE || job == JT_HYPER_NOVICE_RIDING) {
    return true;
  }
  return false;
}

// OFFSET: 0x00E24550
// FUNCTION: fn_23896
bool CSession::PlaySkillTargetEffect(int skillId, int level, CGameActor* source, CGameActor* target) {
  bool hasInfo = false;
  if (!g_session.m_hotkeyScript->Call("HaveSkillEffectInfo", "d>b", skillId, &hasInfo) || !hasInfo) {
    return false;
  }

  const char* waveName = nullptr;
  if (g_session.m_hotkeyScript->Call("GetTargetEffectWaveFileName", "d>s", skillId, &waveName) && std::strcmp(waveName, "") != 0) {
    g_soundMgr->PlayWave(waveName, 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  int count = 0;
  if (g_session.m_hotkeyScript->Call("GetTargetEffectNum", "d>d", skillId, &count)) {
    for (int index = 0; index < count; ++index) {
      int effectId = -1;
      g_session.m_hotkeyScript->Call("GetTargetEffectID", "dd>d", skillId, index + 1, &effectId);
      if (effectId == -1) {
        continue;
      }

      if (g_effectMgr->HasAllocator(effectId)) {
        g_effectMgr->Spawn(
          target->render.accountId, effectId, target->placement.position, 0, -1, 0, 0
        );
      } else {
        target->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  }
  return true;
}

// OFFSET: 0x00E248E0
// FUNCTION: fn_23897
void CSession::ApplySaveDataOptions() {
}

// OFFSET: 0x00E25EE0
// FUNCTION: fn_23910
int CSession::SetPairValue(int value, int slot) {
  if (slot == 0) {
    this->m_pairValues[0] = value;
    return value;
  }

  if (slot == 1) {
    this->m_pairValues[1] = value;
    return value;
  }

  if (slot == 2) {
    this->m_pairValues[2] = value;
    return value;
  }

  return slot;
}

// OFFSET: 0x00E25F20
// FUNCTION: fn_23911
void CSession::SetHotkeyEntry(char enabled, int id, int value, int slot) {
  for (int index = 0; index < 2; ++index) {
    NormalItemSlot& entry = this->SkillHotkey(index);

    if (id == static_cast<int>(entry.itemId) && value == entry.value && enabled == static_cast<char>(entry.enabled) ||
      !CSkillInfo::UsesLevel(static_cast<int>(entry.itemId)) && id == static_cast<int>(entry.itemId)) {
      entry.enabled = 0;
      entry.itemId = ITEMID_NONE;
      entry.value = 0;
      g_modeMgr.GetGameMode()->SendMsg(MM_SHORTCUT_KEY_CHANGE, index + 36, 0, 0, 0);
    }
  }

  if (id != 0) {
    this->SkillHotkey(slot).value = static_cast<std::int16_t>(value);
    this->SkillHotkey(slot).enabled = static_cast<unsigned char>(enabled);
    this->SkillHotkey(slot).itemId = static_cast<std::uint32_t>(id);
  } else {
    this->SkillHotkey(slot).value = 0;
    this->SkillHotkey(slot).enabled = 0;
    this->SkillHotkey(slot).itemId = ITEMID_NONE;
  }

  g_modeMgr.GetGameMode()->SendMsg(MM_SHORTCUT_KEY_CHANGE, slot + 36, 0, 0, 0);
}

// OFFSET: 0x00E26030
// FUNCTION: fn_23912
int CSession::SetFlag(int value) {
  const int result = value & 1;
  this->cachedSex = result;
  this->currentSex = result;
  return result;
}

// OFFSET: 0x00DFB490
// FUNCTION: fn_23582
bool CSession::IsScreenShakeActive() {
  return g_screenShakeDuration != 0 && g_screenShakeMode == SCREEN_SHAKE_ILLUSION;
}

// OFFSET: 0x00E25DD0
// FUNCTION: fn_23908
void CSession::SetPlayerNameKey(const unsigned char* key) {
  std::memcpy(this->m_playerNameKey, key, sizeof(this->m_playerNameKey));

  for (unsigned int index = 0; index < sizeof(this->m_playerNameKey); ++index) {
    this->m_playerNameKey[index] ^= g_playerNameKey[index];
  }
}

// OFFSET: 0x00E1D870
// FUNCTION: fn_23853
bool CSession::IsBabyJob(int job) const {
  if ((job >= JT_NOVICE_B && job <= JT_THIEF_B) || job == JT_SUPERNOVICE_B || job == JT_SUPERNOVICE2_B) {
    return true;
  }
  if (job >= JT_KNIGHT_B && job <= JT_CHICKEN2_B) {
    return true;
  }
  if (job >= JT_RUNE_KNIGHT_B && job <= JT_MADOGEAR_B) {
    return true;
  }
  if (job >= JT_PORING_NOVICE_B && job <= JT_DOG_CHASER_B) {
    return true;
  }
  if ((job >= JT_SHEEP_PRIEST_B && job <= JT_PIG_BLACKSMITH_B) || job == JT_PORING_SNOVICE2_B) {
    return true;
  }
  if (job >= JT_PIG_MECHANIC_B && job <= JT_LION_CRUSADER_B) {
    return true;
  }
  if (job == JT_DO_SUMMONER_B) {
    return true;
  }
  if (job >= JT_NINJA_B && job <= JT_STAR2_B) {
    return true;
  }
  if (job == JT_STAR_EMPEROR_B || job == JT_SOUL_REAPER_B || job == JT_STAR2_EMPEROR_B || job == JT_HAETAE_STAR_EMPEROR_B ||
      job == JT_HAETAE_SOUL_REAPER_B || job == JT_DRUID_B || job == JT_KARNOS_B) {
    return true;
  }
  return false;
}

// OFFSET: 0x00E1DC30
// FUNCTION: fn_48669
int CSession::IsNpcStartJob(int job) const {
  return job >= JT_NPC_START && job <= JT_4_M_ANTONIO ? 1 : 0;
}

// OFFSET: 0x00E1DC50
// FUNCTION: fn_23873
int CSession::IsMercenaryJob(int job) const {
  if (job >= JT_MER_LIF && job <= JT_MER_VANILMIRTH_H2) {
    return 1;
  }
  if (job >= JT_MER_EIRA && job <= JT_MER_ELEANOR) {
    return 1;
  }
  return 0;
}

// OFFSET: 0x00E1DC80
// FUNCTION: fn_23874
int CSession::IsNewMercenaryJob(int job) const {
  return job >= JT_MER_EIRA && job <= JT_MER_ELEANOR;
}

// OFFSET: 0x00E1E020
// FUNCTION: fn_23891
bool CSession::IsSuperNovice2Job(int job) const {
  return job == JT_SUPERNOVICE2 || job == JT_SUPERNOVICE2_B || job == JT_PORING_SNOVICE2 || job == JT_PORING_SNOVICE2_B;
}

// OFFSET: 0x00E1E0E0
// FUNCTION: fn_23894
bool CSession::IsExpandedJob(int job) const {
  switch (job) {
  case JT_KAGEROU:
  case JT_OBORO:
  case JT_FROG_KAGEROU:
  case JT_FROG_OBORO:
  case JT_REBELLION:
  case JT_PECO_REBELLION:
  case JT_KAGEROU_B:
  case JT_OBORO_B:
  case JT_REBELLION_B:
  case JT_FROG_KAGEROU_B:
  case JT_FROG_OBORO_B:
  case JT_PECO_REBELLION_B:
  case JT_STAR_EMPEROR:
  case JT_SOUL_REAPER:
  case JT_STAR_EMPEROR_B:
  case JT_SOUL_REAPER_B:
  case JT_STAR2_EMPEROR:
  case JT_STAR2_EMPEROR_B:
  case JT_HAETAE_STAR_EMPEROR:
  case JT_HAETAE_SOUL_REAPER:
  case JT_HAETAE_STAR_EMPEROR_B:
  case JT_HAETAE_SOUL_REAPER_B:
  case JT_SKY_EMPEROR:
  case JT_SOUL_ASCETIC:
  case JT_SHINKIRO:
  case JT_SHIRANUI:
  case JT_NIGHT_WATCH:
  case JT_HYPER_NOVICE:
  case JT_SPIRIT_HANDLER:
  case JT_SKY_EMPEROR_RIDING:
  case JT_SOUL_ASCETIC_RIDING:
  case JT_SHINKIRO_RIDING:
  case JT_SHIRANUI_RIDING:
  case JT_NIGHT_WATCH_RIDING:
  case JT_HYPER_NOVICE_RIDING:
  case JT_SPIRIT_HANDLER_RIDING:
  case JT_SKY_EMPEROR2:
  case JT_KARNOS:
  case JT_KARNOS_B:
  case JT_KARNOS_RIDING:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E3D350
// FUNCTION: fn_24188
bool CSession::IsCostumeJob(int job) const {
  switch (job) {
  case JT_MARRIED:
  case JT_SANTA:
  case JT_SUMMER:
  case JT_HANBOK:
  case JT_OKTOBERFEST:
  case JT_SUMMER2:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E1E1B0
// FUNCTION: fn_51582
bool CSession::IsKagerouOboroClass(int job) const {
  switch (job) {
  case JT_KAGEROU:
  case JT_OBORO:
  case JT_FROG_KAGEROU:
  case JT_FROG_OBORO:
  case JT_KAGEROU_B:
  case JT_OBORO_B:
  case JT_FROG_KAGEROU_B:
  case JT_FROG_OBORO_B:
  case JT_SHINKIRO:
  case JT_SHIRANUI:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E24B30
// FUNCTION: fn_23899
bool CSession::UnequipCostumeItem(int location) {
  if (location == EQP_AMMO) {
    this->SetEquippedArrowIndex(0);
  } else {
    const EquipSlots slots = g_session.GetEquipSlots(location);
    const int slot = std::get<0>(slots);
    if (slot < 10) {
      ITEM_INFO* const items = this->costumeItems.data();
      if (slot != -1) {
        const char* message = LookupMessage(MSI_ITEM_IS_REMOVED);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", items[slot].DisplayName(0).c_str(), message).c_str()),
          0xFF, CHAT_MESSAGE_EQUIP, 0, 0);
        ITEM_INFO& item = this->costumeItems[slot];
        item.wearLocation = 0;
        this->AddInventoryItem(item, 1);
        item.Reset();
      }
      if (std::get<1>(slots) != -1 && std::get<1>(slots) < 10) {
        items[std::get<1>(slots)].Reset();
      }
      if (std::get<2>(slots) != -1 && std::get<2>(slots) < 10) {
        items[std::get<2>(slots)].Reset();
      }
    }
    this->RequestBasicInfoRefresh();
  }

  this->InvalidateWindowFrames();
  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.itemParamChangeDisplayWnd)) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  if (g_equipmentPropertiesMgr == nullptr) {
    g_equipmentPropertiesMgr = new (std::nothrow) EquipmentProperties::CEquipmentPropertiesMgr;
  }
  g_equipmentPropertiesMgr->UnequipWearable(location);
  return true;
}

// OFFSET: 0x00E1E250
// FUNCTION: fn_45483
bool LaunchLuaSkillEffect(int skillId, int level, CGameActor* source, CGameActor* target) {
  const std::uint32_t sourceId = source != nullptr ? source->render.accountId : 0;
  const vector3d& position = source != nullptr ? source->placement.position : vector3d{0.0f, 0.0f, 0.0f};
  const std::uint32_t targetId = target != nullptr ? target->render.accountId : 0;

  bool hasInfo = false;
  if (!g_session.m_hotkeyScript->Call("HaveSkillEffectInfo", "d>b", skillId, &hasInfo) || !hasInfo) {
    return false;
  }

  const char* waveName = nullptr;
  if (g_session.m_hotkeyScript->Call("GetEffectWaveFileName", "d>s", skillId, &waveName) && std::strcmp(waveName, "") != 0) {
    g_soundMgr->PlayWave(waveName, 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  int count = 0;
  if (!g_session.m_hotkeyScript->Call("GetEffectNum", "d>d", skillId, &count)) {
    return false;
  }

  for (int index = 0; index < count; ++index) {
    int effectId = -1;
    if (!g_session.m_hotkeyScript->Call("GetEffectID", "dd>d", skillId, index + 1, &effectId) || effectId == -1) {
      continue;
    }

    if (g_effectMgr->HasAllocator(effectId)) {
      g_effectMgr->Spawn(sourceId, effectId, position, sourceId != targetId ? targetId : 0, -1, 0, 0);
    } else if (source != nullptr) {
      CRagEffect* effect = source->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect != nullptr) {
        bool onTarget = false;
        g_session.m_hotkeyScript->Call("IsOnTarget", "d>b", skillId, &onTarget);
        if (onTarget && target != nullptr) {
          effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<std::intptr_t>(&target->placement.position), 0, 0);
        }
      }
    }
  }
  return true;
}

// OFFSET: 0x00E24DE0
// FUNCTION: fn_23901
bool CSession::PlaySkillGroundEffect(int skillId, vector3d position) {
  bool hasInfo = false;
  if (!g_session.m_hotkeyScript->Call("HaveSkillEffectInfo", "d>b", skillId, &hasInfo) || !hasInfo) {
    return false;
  }

  const char* waveName = nullptr;
  if (g_session.m_hotkeyScript->Call("GetEffectWaveFileName", "d>s", skillId, &waveName) && std::strcmp(waveName, "") != 0) {
    g_soundMgr->PlayWave(waveName, 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
  }

  int count = 0;
  if (g_session.m_hotkeyScript->Call("GetGroundEffectNum", "d>d", skillId, &count)) {
    for (int index = 0; index < count; ++index) {
      int effectId = -1;
      g_session.m_hotkeyScript->Call("GetGroundEffectID", "dd>d", skillId, index + 1, &effectId);
      if (effectId == -1) {
        continue;
      }

      if (g_effectMgr->HasAllocator(effectId)) {
        g_effectMgr->Spawn(0, effectId, position, 0, -1, 0, 0);
      } else {
        g_modeMgr.GetGameMode()
          ->LaunchDummyEffect(&position, effectId, EffectLifetime(effectId) + 10, 0);
      }
    }
  }
  return true;
}

// OFFSET: 0x00E1E690
// FUNCTION: fn_23895
void CSession::PlaySkillEffect(int skillId, int level, CGameActor* source, CGameActor* target) {
  CEffectMgr*& effectMgr = g_effectMgr;
  if (source != nullptr && target != nullptr && this->PlaySkillTargetEffect(skillId, level, source, target) != true) {
    const auto clampedRandom = [](int range) {
      const int value = std::rand() % range;
      return value >= 0 ? value : 0;
    };
    CRagEffect* effect;

    switch (skillId) {
    case KN_PIERCE:
      effect = source->LaunchEffect(EF_PIERCESELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        effect->SendMsg(nullptr, AM_SETCOUNT, level, 0, 0);
        vector3d position = source->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case WZ_JUPITEL:
      effect = source->LaunchEffect(EF_YUFITEL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case WZ_EARTHSPIKE:
      effect = target->LaunchEffect(EF_EARTHSPIKE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case WZ_WATERBALL:
      effect = source->LaunchEffect(EF_WATERBALL2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case KN_SPEARBOOMERANG:
      effect = source->LaunchEffect(EF_SPEARBMR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      effect = source->LaunchEffect(EF_SPEARBMRSELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = source->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case KN_BOWLINGBASH:
      effect = source->LaunchEffect(EF_BOWLINGSELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = source->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case KN_BRANDISHSPEAR:
      effect = target->LaunchEffect(EF_BRANDISHSPEAR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case KN_SPEARSTAB:
      effect = source->LaunchEffect(EF_SPEARSTABSELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case AS_GRIMTOOTH:
      effect = source->LaunchEffect(EF_GRIMTOOTH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case AS_SONICBLOW:
      effect = source->LaunchEffect(EF_SONICBLOW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      effect = source->LaunchEffect(EF_SONICBLOW2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = source->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case PR_TURNUNDEAD:
      effect = source->LaunchEffect(EF_TURNUNDEAD, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case MG_FIREBALL:
      effect = source->LaunchEffect(EF_FIREBALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case MG_FROSTDIVER:
      effect = source->LaunchEffect(EF_FROSTDIVER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case AC_SHOWER: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      mode->SpawnArrowEffectToPosition(&source->placement.position, &target->placement.position, 18.0f);
      int column;
      int row;
      mode->WorldCell(target->placement.position.x, target->placement.position.z, column, row);
      const int offsets[8][2] = {{1, 0}, {1, 1}, {1, -1}, {-1, 0}, {-1, 1}, {-1, -1}, {0, 1}, {0, -1}};
      for (int index = 0; index < 8; ++index) {
        float x;
        float z;
        mode->CellCenter(offsets[index][0] + column, offsets[index][1] + row, x, z);
        const float height = mode->scene->terrain->Height(x, z);
        vector3d position;
        position.x = x;
        position.y = height;
        position.z = z;
        mode->SpawnArrowEffectToPosition(&source->placement.position, &position, 18.0f);
      }
      break;
    }
    case MG_COLDBOLT:
      effect = target->LaunchEffect(EF_ICEARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        effect->SendMsg(nullptr, AM_SETCOUNT, level, 0, 0);
      }
      return;
    case MG_FIREBOLT:
      effect = target->LaunchEffect(EF_FIREARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        effect->SendMsg(nullptr, AM_SETCOUNT, level, 0, 0);
      }
      return;
    case MG_LIGHTNINGBOLT:
      effect = target->LaunchEffect(EF_LIGHTBOLT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        effect->SendMsg(nullptr, AM_SETCOUNT, level, 0, 0);
      }
      return;
    case MG_THUNDERSTORM:
      target->LaunchEffect(EF_THUNDERSTORM, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MC_CARTREVOLUTION:
      source->LaunchEffect(EF_CARTREVOLUTION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_RANGEATTACK:
      effect = source->LaunchEffect(EF_SPEARBMR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case CR_GRANDCROSS:
      source->LaunchEffect(EF_GRANDCROSS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case CR_SHIELDCHARGE:
      target->LaunchEffect(EF_SHIELDCHARGE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case CR_SHIELDBOOMERANG:
      effect = source->LaunchEffect(EF_SHIELDBOOMERANG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case RG_BACKSTAP:
      effect = source->LaunchEffect(EF_BACKSTAP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case AM_ACIDTERROR:
      if (g_modeMgr.GetGameMode() != nullptr) {
        g_modeMgr.GetGameMode()->LaunchTargetEffect(EF_THROWITEM, source, target, -1);
      }
      break;
    case TF_SPRINKLESAND:
      target->LaunchEffect(EF_SPRINKLESAND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case TF_THROWSTONE:
      if (g_modeMgr.GetGameMode() != nullptr) {
        g_modeMgr.GetGameMode()->LaunchTargetEffect(EF_THROWITEM3, source, target, -1);
      }
      break;
    case RG_INTIMIDATE:
      effect = g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_INTIMIDATE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = source->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case MO_TRIPLEATTACK:
      effect = source->LaunchEffect(EF_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case MO_FINGEROFFENSIVE:
      effect = source->LaunchEffect(EF_TANJI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        effect->SendMsg(nullptr, AM_SETCOUNT, level, 0, 0);
      }
      return;
    case MO_INVESTIGATE:
      effect = source->LaunchEffect(EF_TEIHIT2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      effect = source->LaunchEffect(EF_CHIMTO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case AL_HEAL:
      target->LaunchEffect(EF_HEAL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MO_EXTREMITYFIST:
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      g_soundMgr->PlayWave("effect\\mon_아수라 패황권.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      target->LaunchEffect(EF_TEIHIT1X, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_DARKTHUNDER:
      effect = source->LaunchEffect(EF_YUFITEL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case WS_CARTTERMINATION:
      target->LaunchEffect(EF_CARTTER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case LK_SPIRALPIERCE:
      target->LaunchEffect(EF_MAGNUM2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_GRANDDARKNESS:
      source->LaunchEffect(EF_GRANDCROSS2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case CR_HOLYCROSS:
    case NPC_DARKCROSS:
      target->LaunchEffect(EF_HOLYCROSS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case PA_SHIELDCHAIN:
      target->LaunchEffect(EF_SHIELDBOOMERANG3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case ITM_TOMAHAWK:
      effect = source->LaunchEffect(EF_SHIELDBOOMERANG2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case CR_ACIDDEMONSTRATION: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      vector3d position = target->placement.position;
      mode->LaunchDummyEffect(&position, EF_ACIDDEMON, 100, 0);
      break;
    }
    case NJ_SYURIKEN:
      if (g_modeMgr.GetGameMode() != nullptr) {
        g_modeMgr.GetGameMode()->LaunchTargetEffect(EF_THROWITEM7, source, target, -1);
      }
      break;
    case NJ_KUNAI:
      if (g_modeMgr.GetGameMode() != nullptr) {
        g_modeMgr.GetGameMode()->LaunchTargetEffect(EF_THROWITEM8, source, target, -1);
      }
      break;
    case NJ_HUUMA:
      if (g_modeMgr.GetGameMode() != nullptr) {
        g_modeMgr.GetGameMode()->LaunchTargetEffect(EF_THROWITEM9, source, target, -1);
      }
      break;
    case NJ_ZENYNAGE:
      if (g_modeMgr.GetGameMode() != nullptr) {
        g_modeMgr.GetGameMode()->LaunchTargetEffect(EF_THROWITEM10, source, target, -1);
      }
      break;
    case NJ_KOUENKA:
      target->LaunchEffect(EF_KOUENKA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NJ_HYOUSENSOU:
      effect = target->LaunchEffect(EF_HYOUSENSOU, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case NJ_HUUJIN:
      effect = source->LaunchEffect(EF_STIN4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = vector3d{0.0f, static_cast<float>(target->render.accountId), 0.0f};
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        effect->SendMsg(nullptr, AM_SETCOUNT, level, 0, 0);
      }
      return;
    case NJ_KAMAITACHI:
      effect = source->LaunchEffect(EF_STIN5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case GS_FLING:
      target->LaunchEffect(EF_RED_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NJ_KIRIKAGE:
      target->LaunchEffect(EF_KIRIKAGE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NJ_KASUMIKIRI:
      target->LaunchEffect(EF_KASUMIKIRI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NJ_ISSEN:
      target->LaunchEffect(EF_ISSEN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GS_PIERCINGSHOT:
      effect = source->LaunchEffect(EF_CHEMICAL4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case GS_DUST:
      target->LaunchEffect(EF_BASH3D5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GS_FULLBUSTER:
      effect = source->LaunchEffect(EF_M02, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case GS_RAPIDSHOWER:
      target->LaunchEffect(EF_RAPIDSHOWER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GS_MAGICALBULLET:
      target->LaunchEffect(EF_MAGICALBULLET, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GS_TRACKING:
      target->LaunchEffect(EF_TRACKING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GS_TRIPLEACTION:
      target->LaunchEffect(EF_TRIPLEACTION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GS_BULLSEYE:
      target->LaunchEffect(EF_BULLSEYE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GS_SPREADATTACK:
      effect = source->LaunchEffect(EF_SPREADATTACK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case PA_PRESSURE:
      target->LaunchEffect(EF_PRESSURE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case LK_HEADCRUSH:
      source->LaunchEffect(EF_BASH3D3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case LK_JOINTBEAT:
      source->LaunchEffect(EF_BASH3D4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case PA_SACRIFICE:
      source->LaunchEffect(EF_BASH3D, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case ASC_BREAKER:
      effect = source->LaunchEffect(EF_SOULBREAKER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case HW_MAGICCRASHER:
      target->LaunchEffect(EF_MAGICCRASHER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case HW_NAPALMVULCAN:
      target->LaunchEffect(EF_NAPALMVALCAN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case SN_FALCONASSAULT:
      target->LaunchEffect(EF_FALCONASSAULT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case SN_SHARPSHOOTING:
      effect = source->LaunchEffect(EF_TRIPLEATTACK2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case CG_ARROWVULCAN:
      effect = source->LaunchEffect(EF_TRIPLEATTACK3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case NPC_SHIELDBRAKE:
      target->LaunchEffect(EF_STRIPSHIELD, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_ARMORBRAKE:
      target->LaunchEffect(EF_STRIPARMOR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_HELMBRAKE:
      target->LaunchEffect(EF_STRIPHELM, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case TK_DOWNKICK:
      target->LaunchEffect(EF_PRESSEDBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_HITLINE6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case TK_TURNKICK:
      target->LaunchEffect(EF_SPINEDBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_HITLINE4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case TK_JUMPKICK:
      source->LaunchEffect(EF_JUMPKICK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      effect = source->LaunchEffect(EF_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_QUAKEBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    case SL_STIN:
      effect = source->LaunchEffect(EF_STIN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_QUAKEBODY3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    case SL_STUN:
      effect = source->LaunchEffect(EF_STIN3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_HITLINE4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    case SL_SMA:
      target->LaunchEffect(EF_4WAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      effect = source->LaunchEffect(EF_STIN2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = vector3d{0.0f, static_cast<float>(target->render.accountId), 0.0f};
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_HITLINE6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_HITTEXTURE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    case NPC_CRITICALWOUND:
      target->LaunchEffect(EF_CRITICALWOUND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_SLOWCAST:
      target->LaunchEffect(EF_NPC_SLOWCAST, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_STONESKIN:
      source->LaunchEffect(EF_KEEPING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_ANTIMAGIC:
      source->LaunchEffect(EF_GUARD3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_FIREBREATH:
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case NPC_EXPULSION:
      effect = g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_INTIMIDATE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case NPC_WIDESTONE:
    case NPC_WIDESTONE2:
      g_soundMgr->PlayWave("_stonecurse.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case NPC_WIDESLEEP:
    case NPC_WIDESLEEP2:
      g_soundMgr->PlayWave("effect\\widesleep.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case NPC_WIDECONFUSE:
    case NPC_WIDECONFUSE2:
      g_soundMgr->PlayWave("amon_ra_die01.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_WIDECONFUSE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_WIDESIGHT:
      source->LaunchEffect(EF_SIGHT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_DRAGONFEAR:
      source->LaunchEffect(EF_DRAGONFEAR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_WIDEBLEEDING:
    case NPC_WIDEBLEEDING2:
      source->LaunchEffect(EF_BLEEDING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_PULSESTRIKE:
    case NPC_PULSESTRIKE2:
      source->LaunchEffect(EF_SOULBREAKER2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_EARTHQUAKE:
    case NPC_EARTHQUAKE_K:
      source->LaunchEffect(EF_NPC_EARTHQUAKE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_DANCINGBLADE_ATK:
      target->LaunchEffect(EF_DANCE_BLADE_ATK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NPC_DARKPIERCING: {
      CRagEffect* first = target->LaunchEffect(EF_DARKPIERCING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      CRagEffect* second = target->LaunchEffect(EF_DARKPIERCING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (first) {
        vector3d position = source->placement.position;
        first->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      if (second) {
        vector3d position = source->placement.position;
        second->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      g_soundMgr->PlayWave("effect\\LG_CANNONSPEAR.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      return;
    }
    case NPC_MAXPAIN:
      source->LaunchEffect(EF_MAXPAIN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case AS_VENOMKNIFE:
      if (g_modeMgr.GetGameMode() != nullptr) {
        g_modeMgr.GetGameMode()->LaunchTargetEffect(EF_THROWITEM6, source, target, -1);
      }
      break;
    case RK_HUNDREDSPEAR:
      effect = source->LaunchEffect(EF_CHIMTO2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      effect = source->LaunchEffect(EF_CHEMICAL2DASH2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case GC_PHANTOMMENACE:
      source->LaunchEffect(EF_PURPLEBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\mon_맹룡과강.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case GC_VENOMPRESSURE:
      source->LaunchEffect(EF_PURPLEBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_M07, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\EF_PoisonAttack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case GC_WEAPONCRUSH:
      effect = target->LaunchEffect(EF_RG_COIN4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case GC_CROSSRIPPERSLASHER: {
      float angle = g_modeMgr.GetGameMode()->CameraDesiredYaw() + source->render.angle;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
      int effectId = 0;
      if (angle >= 0.0f && angle < 23.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_06;
      } else if (angle >= 23.0f && angle < 67.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_05;
      } else if (angle >= 67.0f && angle < 112.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_03;
      } else if (angle >= 112.0f && angle < 157.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_01;
      } else if (angle >= 157.0f && angle < 202.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_00;
      } else if (angle >= 202.0f && angle < 247.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_11;
      } else if (angle >= 247.0f && angle < 292.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_09;
      } else if (angle >= 292.0f && angle < 337.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_07;
      } else if (angle >= 337.0f && angle <= 360.0f) {
        effectId = EF_NEW_CROSSRIPPERSLASHER_06;
      }
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        effectId += 0xA3;
      }
      effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_CROSSRIPPERSLASHER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effectMgr->Spawn(target->render.accountId, EF_NEW_CROSSRIPPERSLASHER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      effect = source->LaunchEffect(EF_STIN6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = vector3d{0.0f, static_cast<float>(target->render.accountId), 0.0f};
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_QUAKEBODY3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    }
    case GC_DARKILLUSION:
      source->LaunchEffect(EF_JUMPKICK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      effect = source->LaunchEffect(EF_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_QUAKEBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    case GC_CROSSIMPACT:
      effectMgr->Spawn(target->render.accountId, EF_NEW_CROSSIMPACT, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effect = source->LaunchEffect(EF_NEW_CROSSIMPACT_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case RA_SENSITIVEKEEN:
      g_soundMgr->PlayWave("were_wolf_attack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case WL_SUMMON_ATK_FIRE:
      target->LaunchEffect(EF_FIREHIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case WL_SUMMON_ATK_WIND:
      target->LaunchEffect(EF_WINDHIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case WL_SUMMON_ATK_WATER:
      target->LaunchEffect(EF_COLDHIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case WL_SUMMON_ATK_GROUND:
      target->LaunchEffect(EF_EARTHHIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case WL_TETRAVORTEX_FIRE:
      effect = source->LaunchEffect(EF_TETRA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case RA_WUGBITE:
      g_soundMgr->PlayWave("wug_bite.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case RA_WUGSTRIKE:
      g_soundMgr->PlayWave("wug_strike.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case RA_AIMEDBOLT: {
      effectMgr->Spawn(target->render.accountId, EF_NEW_AIMEDBOLT_END, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      float angle = g_modeMgr.GetGameMode()->CameraDesiredYaw() + source->render.angle;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
      int effectId;
      if (angle > 0.0f && angle < 90.0f) {
        effectId = EF_NEW_AIMEDBOLT_05;
      } else if (angle >= 90.0f && angle < 180.0f) {
        effectId = EF_NEW_AIMEDBOLT_01;
      } else if (angle >= 180.0f && angle < 270.0f) {
        effectId = EF_NEW_AIMEDBOLT_11;
      } else {
        effectId = EF_NEW_AIMEDBOLT_07;
      }
      effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      return;
    }
    case NPC_ARROWSTORM:
    case RA_ARROWSTORM: {
      if (source == target) {
        return;
      }
      g_soundMgr->PlayWave("arrowstorm.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      const int effectId = g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) ? 0x5B1 : 0x50D;
      effectMgr->Spawn(target->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      vector3d position{0.0f, 0.0f, 0.0f};
      const int arrowEffectId = effectId + 1;
      for (int delay = 600; delay < 1200; delay += 200) {
        CEffect* arrow = effectMgr->Spawn(target->render.accountId, arrowEffectId, position, 0, -1, 0, 0);
        if (arrow) {
          arrow->SetDelay(delay);
        }
      }
      break;
    }
    case RA_DETONATOR:
      source->LaunchEffect(EF_CONCENTRATION2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case RK_CRUSHSTRIKE:
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      target->LaunchEffect(EF_M07, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("_enemy_hit_wind2.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case WL_CHAINLIGHTNING:
    case WL_CHAINLIGHTNING_ATK:
      effectMgr->Spawn(target->render.accountId, EF_NEW_CHAINLIGHTNING_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      return;
    case RK_SONICWAVE:
      g_soundMgr->PlayWave("effect\\기공포.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      effect = source->LaunchEffect(EF_HEAL_N, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      effect = source->LaunchEffect(EF_NEW_SONICWAVE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case AB_DUPLELIGHT_MELEE:
    case AB_DUPLELIGHT_MAGIC:
      effect = source->LaunchEffect(EF_TANJI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        effect->SendMsg(nullptr, AM_SETCOUNT, 3, 0, 0);
      }
      return;
    case AB_JUDEX:
      g_soundMgr->PlayWave("effect\\AB_judex.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      effectMgr->Spawn(source->render.accountId, EF_NEW_JUDEX_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effectMgr->Spawn(source->render.accountId, EF_NEW_JUDEX_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effectMgr->Spawn(target->render.accountId, EF_NEW_JUDEX_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effectMgr->Spawn(target->render.accountId, EF_NEW_JUDEX_TARGET_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      for (int count = 0; count < 12; ++count) {
        vector3d spot = target->placement.position;
        const float radius = static_cast<float>(std::max(std::rand() % 15, 2));
        matrix rotation;
        rotation.MakeYRotation(static_cast<float>(clampedRandom(36)) * 10.0f);
        spot.x = rotation.m[0][0] * radius + rotation.m[1][0] * 0.0f + rotation.m[2][0] * 0.0f + rotation.m[3][0] + spot.x;
        spot.y = rotation.m[0][1] * radius + rotation.m[1][1] * 0.0f + rotation.m[2][1] * 0.0f + rotation.m[3][1] + spot.y;
        spot.z = rotation.m[0][2] * radius + rotation.m[1][2] * 0.0f + rotation.m[2][2] * 0.0f + rotation.m[3][2] + spot.z;
        const int delay = clampedRandom(10) * 50;
        CEffect* spawned = effectMgr->Spawn(0, EF_NEW_JUDEX_LIGHT, spot, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(delay);
        }
        spawned = effectMgr->Spawn(0, EF_NEW_JUDEX_LIGHT_BOTTOM, spot, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(delay);
        }
      }
      break;
    case AB_ADORAMUS:
      g_soundMgr->PlayWave("effect\\AB_adoramus.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        effectMgr->Spawn(
          target->render.accountId, EF_MINEFFECT_ADORAMUS, target->placement.position, target->render.accountId, level, 0, 0
        );
        effectMgr->Spawn(
          target->render.accountId, EF_MINEFFECT_ADORAMUS_BOTTOM, target->placement.position, target->render.accountId, level, 0, 0
        );
      } else {
        effectMgr->Spawn(
          target->render.accountId, EF_NEW_ADORAMUS, target->placement.position, target->render.accountId, level, 0, 0
        );
        effectMgr->Spawn(
          target->render.accountId, EF_NEW_ADORAMUS_BOTTOM, target->placement.position, target->render.accountId, level, 0, 0
        );
      }
      break;
    case WL_CRIMSONROCK:
      g_soundMgr->PlayWave(
        "crimson_r.wav", target->placement.position.x - source->placement.position.x, 0.0f, target->placement.position.z - source->placement.position.z, 250, 40,
        1.0f, 0
      );
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        effectMgr->Spawn(
          target->render.accountId, EF_MINEFFECT_CRIMSONROCK, target->placement.position, target->render.accountId, level, 0, 0
        );
        effectMgr->Spawn(
          target->render.accountId, EF_MINEFFECT_CRIMSONROCK_BOTTOM, target->placement.position, target->render.accountId, level, 0, 0
        );
      } else {
        effectMgr->Spawn(
          target->render.accountId, EF_NEW_CRIMSONROCK, target->placement.position, target->render.accountId, level, 0, 0
        );
        effectMgr->Spawn(
          target->render.accountId, EF_NEW_CRIMSONROCK_BOTTOM, target->placement.position, target->render.accountId, level, 0, 0
        );
      }
      break;
    case WL_HELLINFERNO:
      effectMgr->Spawn(target->render.accountId, EF_NEW_HELLINFERNO, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effectMgr->Spawn(target->render.accountId, EF_NEW_HELLINFERNO_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      for (int index = 0; index < 4; ++index) {
        matrix rotation;
        rotation.MakeYRotation((static_cast<float>(index) * 90.0f + 45.0f) / 180.0f * 3.141592f);
        vector3d spot;
        spot.x = rotation.v11 * 15.0f + rotation.v21 * 0.0f + rotation.v31 * 0.0f + rotation.v41 + target->placement.position.x;
        spot.y = rotation.v12 * 15.0f + rotation.v22 * 0.0f + rotation.v32 * 0.0f + rotation.v42 + target->placement.position.y;
        spot.z = rotation.v13 * 15.0f + rotation.v23 * 0.0f + rotation.v33 * 0.0f + rotation.v43 + target->placement.position.z;
        effectMgr->Spawn(0, EF_NEW_HELLINFERNO_SUB, spot, 0, -1, 0, 0);
        effectMgr->Spawn(0, EF_NEW_HELLINFERNO_SUB_BOTTOM, spot, 0, -1, 0, 0);
      }
      break;
    case NC_BOOSTKNUCKLE:
      g_soundMgr->PlayWave("effect\\맹호경파산.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      effect = source->LaunchEffect(EF_FIREBALL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case WM_METALICSOUND:
      effect = source->LaunchEffect(EF_NEW_METALLICSOUND_LINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        g_soundMgr->PlayWave("effect\\metalic.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      }
      return;
    case NPC_POISON_BUSTER:
    case SO_POISON_BUSTER:
      g_soundMgr->PlayWave("effect\\S포이즌버스터.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      target->LaunchEffect(EF_SPR_LIGHTPRINT2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case LG_HESPERUSLIT:
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_BLUELINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_GROUNDSHAKE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_PRESSURE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\LG_HESPERUSLIT.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case LG_PIETY:
      target->LaunchEffect(EF_BENEDICTIO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case LG_MOONSLASHER:
      if (!source->HasId(EF_SPINMOVE)) {
        source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        source->LaunchEffect(EF_SPINMOVE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        g_soundMgr->PlayWave("effect\\LG_MOONSLASHER.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      }
      source->LaunchEffect(EF_BEGINSPELL6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      source->LaunchEffect(EF_BASH3D6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case LG_RAGEBURST:
      source->LaunchEffect(EF_BEGINSPELL6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      source->LaunchEffect(EF_BASH3D2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\LG_RAGEBURST.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case LG_PINPOINTATTACK:
      effect = source->LaunchEffect(EF_RG_COIN7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case LG_SHIELDPRESS:
      source->LaunchEffect(EF_PRESSURE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case LG_TRAMPLE:
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      source->LaunchEffect(EF_GROUNDSHAKE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\LG_TRAMPLE.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case LG_BANISHINGPOINT: {
      float angle = g_modeMgr.GetGameMode()->CameraDesiredYaw() + source->render.angle;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
      int effectId;
      if (angle > 0.0f && angle < 90.0f) {
        effectId = EF_NEW_BANISHINGPOINT_05;
      } else if (angle >= 90.0f && angle < 180.0f) {
        effectId = EF_NEW_BANISHINGPOINT_01;
      } else if (angle >= 180.0f && angle < 270.0f) {
        effectId = EF_NEW_BANISHINGPOINT_11;
      } else {
        effectId = EF_NEW_BANISHINGPOINT_07;
      }
      const int duration = static_cast<int>(source->render.speed * 100.0f + 100.0f);
      CEffect* spawned;
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        spawned = effectMgr->Spawn(source->render.accountId, effectId + 0x86, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
        spawned = g_effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_BANISHINGPOINT_TARGET, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
        spawned = effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_BANISHINGPOINT_TARGET_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
      } else {
        spawned = effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
        spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_BANISHINGPOINT_TARGET, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
        spawned = effectMgr->Spawn(target->render.accountId, EF_NEW_BANISHINGPOINT_TARGET_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
      }
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_BANISHINGPOINT_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_BANISHINGPOINT_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effectMgr->Spawn(source->render.accountId, EF_NEW_BANISHINGPOINT_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effectMgr->Spawn(source->render.accountId, EF_NEW_BANISHINGPOINT_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      g_soundMgr->PlayWave("effect\\LG_BANISHINGPOINT.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    }
    case LG_CANNONSPEAR: {
      float angle = g_modeMgr.GetGameMode()->CameraDesiredYaw() + source->render.angle;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
      int effectId = 0;
      if (angle >= 0.0f && angle < 23.0f) {
        effectId = EF_NEW_CANNON_SPEAR_06;
      } else if (angle >= 23.0f && angle < 67.0f) {
        effectId = EF_NEW_CANNON_SPEAR_05;
      } else if (angle >= 67.0f && angle < 112.0f) {
        effectId = EF_NEW_CANNON_SPEAR_03;
      } else if (angle >= 112.0f && angle < 157.0f) {
        effectId = EF_NEW_CANNON_SPEAR_01;
      } else if (angle >= 157.0f && angle < 202.0f) {
        effectId = EF_NEW_CANNON_SPEAR_12;
      } else if (angle >= 202.0f && angle < 247.0f) {
        effectId = EF_NEW_CANNON_SPEAR_11;
      } else if (angle >= 247.0f && angle < 292.0f) {
        effectId = EF_NEW_CANNON_SPEAR_09;
      } else if (angle >= 292.0f && angle < 337.0f) {
        effectId = EF_NEW_CANNON_SPEAR_07;
      } else if (angle >= 337.0f && angle <= 360.0f) {
        effectId = EF_NEW_CANNON_SPEAR_06;
      }
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        if (!effectMgr->Find(source->render.accountId, EF_MINEFFECT_CANNON_SPEAR_BOTTOM)) {
          effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_CANNON_SPEAR_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
          const int duration = static_cast<int>(source->render.speed * 100.0f + 100.0f);
          CEffect* spawned = effectMgr->Spawn(source->render.accountId, effectId + 0x6F, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
          if (spawned) {
            spawned->SetDelay(duration);
          }
        }
      } else {
        if (!effectMgr->Find(source->render.accountId, EF_NEW_CANNON_SPEAR_BOTTOM)) {
          effectMgr->Spawn(source->render.accountId, EF_NEW_CANNON_SPEAR_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
          const int duration = static_cast<int>(source->render.speed * 100.0f + 100.0f);
          CEffect* spawned = effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
          if (spawned) {
            spawned->SetDelay(duration);
          }
        }
      }
      effect = source->LaunchEffect(EF_NEW_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      g_soundMgr->PlayWave("effect\\LG_CANNONSPEAR.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      return;
    }
    case SR_GATEOFHELL:
      effectMgr->Spawn(target->render.accountId, EF_NEW_GATEOFHELL_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effect = source->LaunchEffect(EF_NEW_GATEOFHELL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      g_soundMgr->PlayWave("effect\\SR_GATEOFHELL.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      return;
    case SR_ASSIMILATEPOWER:
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\흡기.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SR_KNUCKLEARROW:
      source->LaunchEffect(EF_JUMPKICK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      effect = source->LaunchEffect(EF_CHEMICAL3S, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_QUAKEBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\SR_KNUCKLEARROW.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      return;
    case WM_GREAT_ECHO:
      effect = source->LaunchEffect(EF_CHEMICAL_V3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      }
      target->LaunchEffect(EF_SPINEDBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\LG_EARTHDRIVE.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      return;
    case LG_EARTHDRIVE:
      g_soundMgr->PlayWave("effect\\LG_EARTHDRIVE.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case WM_SOUND_OF_DESTRUCTION:
      effect = target->LaunchEffect(EF_RG_COIN6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_4WAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\metalic.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      return;
    case WM_REVERBERATION:
      target->LaunchEffect(EF_NEW_REVERBERATION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_NEW_REVERBERATION_NOTE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\REVERBERATION.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case NPC_FATALMENACE:
    case SC_STARTMARK: {
      effectMgr->Spawn(source->render.accountId, EF_NEW_FATAL_MENACE_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effectMgr->Spawn(source->render.accountId, EF_NEW_FATAL_MENACE_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      const int duration = static_cast<int>(source->render.speed * 100.0f + 150.0f);
      CEffect* spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_FATAL_MENACE, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_FATAL_MENACE_BOTTOM, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      break;
    }
    case SC_TRIANGLESHOT: {
      const int duration = static_cast<int>(source->render.speed * 100.0f + 100.0f);
      CEffect* spawned;
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        spawned = effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_TRIANGLESHOT, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
        spawned = effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_TRIANGLESHOT_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
      } else {
        spawned = effectMgr->Spawn(target->render.accountId, EF_NEW_TRIANGLESHOT, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
        spawned = effectMgr->Spawn(target->render.accountId, EF_NEW_TRIANGLESHOT_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
      }
      spawned = effectMgr->Spawn(
        0, EF_NEW_TRIANGLESHOT_ARROW, source->placement.position, target->render.accountId, -1, 0, 0
      );
      if (spawned) {
        spawned->SetDelay(duration);
      }
      break;
    }
    case NC_ANALYZE:
      target->LaunchEffect(EF_NC_ANAL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NC_MAGNETICFIELD:
      source->LaunchEffect(EF_ELECTRIC3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NC_INFRAREDSCAN:
      source->LaunchEffect(EF_DETECT4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      source->LaunchEffect(EF_INFRAREDSCAN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case NC_VULCANARM: {
      effectMgr->Spawn(source->render.accountId, EF_NEW_VULCANARM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effectMgr->Spawn(source->render.accountId, EF_NEW_VULCANARM_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      CEffect* spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_VULCANARM_SHOTHOLE, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetAngle(static_cast<float>(clampedRandom(36)) * 10.0f);
      }
      source->LaunchEffect(EF_VULCANWAV, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    }
    case NC_PILEBUNKER:
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      g_soundMgr->PlayWave("effect\\맹호경파산.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case NC_AXETORNADO:
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        if (effectMgr->Find(source->render.accountId, EF_MINEFFECT_AXETORNADO)) {
          return;
        }
        effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_AXETORNADO, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_AXETORNADO_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        if (effectMgr->Find(source->render.accountId, EF_NEW_AXETORNADO)) {
          return;
        }
        effectMgr->Spawn(source->render.accountId, EF_NEW_AXETORNADO, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effectMgr->Spawn(source->render.accountId, EF_NEW_AXETORNADO_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case NC_POWERSWING: {
      float angle = g_modeMgr.GetGameMode()->CameraDesiredYaw() + source->render.angle;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
      int effectId;
      if (angle > 0.0f && angle < 90.0f) {
        effectId = EF_NEW_POWERSWING_11;
      } else if (angle >= 90.0f && angle < 180.0f) {
        effectId = EF_NEW_POWERSWING_07;
      } else if (angle >= 180.0f && angle < 270.0f) {
        effectId = EF_NEW_POWERSWING_05;
      } else {
        effectId = EF_NEW_POWERSWING_01;
      }
      effectMgr->Spawn(target->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      effectMgr->Spawn(target->render.accountId, EF_NEW_POWERSWING_BOTTOM, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      break;
    }
    case NC_AXEBOOMERANG:
      effectMgr->Spawn(
        source->render.accountId, EF_NEW_AXEBOOMERANG, source->placement.position, target->render.accountId, -1, 0, 0
      );
      effectMgr->Spawn(target->render.accountId, EF_NEW_AXEBOOMERANG_HIT, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
      break;
    case SR_GENTLETOUCH_QUIET:
      source->LaunchEffect(EF_BASH3D6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\mon_탄지신통.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SR_DRAGONCOMBO:
      source->LaunchEffect(EF_BASH3D6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\SR_DRAGONCOMBO.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SR_TIGERCANNON:
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_TIGERCANNON, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effectMgr->Spawn(source->render.accountId, EF_NEW_TIGERCANNON, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      target->LaunchEffect(EF_TEIHIT1T, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\SR_TIGERCANNON.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SR_SKYNETBLOW:
      if (!source->HasId(EF_SPINMOVE)) {
        source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        source->LaunchEffect(EF_SPINMOVE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        g_soundMgr->PlayWave("effect\\SR_SKYNETBLOW.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      }
      target->LaunchEffect(EF_RED_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_QUAKEBODY3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case SR_RAMPAGEBLASTER:
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_RAMPAGEBLASTER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_RAMPAGEBLASTER_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        source->LaunchEffect(EF_NEW_MAGNUM_BREAK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else {
        effectMgr->Spawn(source->render.accountId, EF_NEW_RAMPAGEBLASTER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effectMgr->Spawn(source->render.accountId, EF_NEW_RAMPAGEBLASTER_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      g_soundMgr->PlayWave("effect\\SR_RAMPAGEBLASTER.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case TK_COUNTER:
    case SJ_FLASHKICK:
      target->LaunchEffect(EF_KICKEDBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      effect = target->LaunchEffect(EF_HITLINE5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = source->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case NPC_DRAGONBREATH:
    case RK_DRAGONBREATH:
    case RK_DRAGONBREATH_WATER:
      g_soundMgr->PlayWave("dragon_breath.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case SP_SWHOO:
      target->LaunchEffect(EF_4WAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      effect = source->LaunchEffect(EF_STIN_BLACK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = vector3d{0.0f, static_cast<float>(target->render.accountId), 0.0f};
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      target->LaunchEffect(EF_HITLINE6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_HITBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    case SJ_PROMINENCEKICK:
      target->LaunchEffect(EF_SOLAR_EXPLOSION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_HITLINE4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case SU_SV_STEMSPEAR:
      effectMgr->Spawn(0, EF_SU_SV_STEMSPEAR, source->placement.position, 0, -1, 0, 0);
      effectMgr->Spawn(
        source->render.accountId, EF_SU_SV_STEMSPEAR_EFFECT, source->placement.position, target->render.accountId, -1, 0, 0
      );
      break;
    case MT_A_MACHINE: {
      CEffect* machine = effectMgr->Find(source->render.accountId, EF_A_MACHINE);
      if (machine) {
        static_cast<CAMachineEffect*>(machine)->PlayAttack();
      }
      CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
      const vector3d position = {target->placement.position.x - player->placement.position.x, 0.0f, target->placement.position.z - player->placement.position.z};
      g_soundMgr->PlayWave("effect\\MT_A_MACHINE.wav", position.x, position.y, position.z, 250, 40, 1.0f, 0);
      break;
    }
    case SU_SVG_SPIRIT:
      effectMgr->Spawn(
        source->render.accountId, EF_SU_SVG_SPIRIT_EFFECT, source->placement.position, target->render.accountId, -1, 0, 0
      );
      effectMgr->Spawn(
        target->render.accountId, EF_SU_SVG_SPIRIT, target->placement.position, target->render.accountId, -1, 0, 0
      );
      break;
    case HFLI_MOON:
      if (level == 1) {
        target->LaunchEffect(EF_HFLIMOON1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else if (level == 2) {
        target->LaunchEffect(EF_HFLIMOON2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else {
        target->LaunchEffect(EF_HFLIMOON3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case MH_SONIC_CRAW:
      target->LaunchEffect(EF_SONIC_CLAW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MH_TINDER_BREAKER:
    case MH_CBC:
    case MH_EQC:
      target->LaunchEffect(EF_TINDER_BREAKER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MH_MIDNIGHT_FRENZY:
      target->LaunchEffect(EF_MIDNIGHT_FRENZY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MH_ERASER_CUTTER:
      target->LaunchEffect(EF_ERASER_CUTTER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case HFLI_SBR44:
      target->LaunchEffect(EF_HFLIMOON3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_4WAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MER_INVINCIBLEOFF2:
      target->LaunchEffect(EF_INVINCIBLEOFF2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MH_XENO_SLASHER:
      effect = source->LaunchEffect(EF_XENO_SLASHER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      return;
    case EL_CIRCLE_OF_FIRE:
      target->LaunchEffect(EF_REFLECTSHIELD, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_GUARD, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_STONE_RAIN:
      target->LaunchEffect(EF_RAIN_PARTICLE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_HURRICANE:
      target->LaunchEffect(EF_SPINEDBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (!target->HasId(EF_STORMKICK2)) {
        target->LaunchEffect(EF_STORMKICK2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EL_WIND_SLASH:
      g_soundMgr->PlayWave("effect\\기공포.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      effect = source->LaunchEffect(EF_HEAL_N2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      break;
    case EL_TIDAL_WEAPON:
      target->LaunchEffect(EF_WATERBALL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      effect = source->LaunchEffect(EF_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      break;
    case EL_WATER_SCREW:
      target->LaunchEffect(EF_SPR_LIGHTPRINT3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_ICE_NEEDLE:
      effect = target->LaunchEffect(EF_ICEARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        effect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
      }
      break;
    case EL_FIRE_ARROW:
      effect = target->LaunchEffect(EF_FIREARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        effect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
      }
      break;
    case EL_FIRE_BOMB:
      g_soundMgr->PlayWave("effect\\화염진.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      effect = source->LaunchEffect(EF_FIREBALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        target->LaunchEffect(EF_MAGNUMBREAK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      break;
    case EL_FIRE_WAVE:
      target->LaunchEffect(EF_SPR_LIGHTPRINT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_MAGNUMBREAK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\폭염룡.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      break;
    case EL_SOLID_SKIN:
      source->LaunchEffect(EF_KEEPING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_KEEPING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_WIND_STEP:
      target->LaunchEffect(EF_PORTAL4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_WATER_SCREEN:
      source->LaunchEffect(EF_BLUECASTING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_BLUECASTING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_TYPOON_MIS:
      g_soundMgr->PlayWave("effect\\맹호경파산.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      effect = source->LaunchEffect(EF_FIREBALL6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = target->placement.position;
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      break;
    case EL_AQUAPLAY:
      g_soundMgr->PlayWave("effect\\EF_FrostDiver2.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_AQUAPLAY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_COOLER:
      g_soundMgr->PlayWave("effect\\EF_FrostDiver.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_COOLER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_CHILLY_AIR:
      g_soundMgr->PlayWave("effect\\EF_IceArrow1.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      source->LaunchEffect(EF_GROUNDSHAKE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_CHILLY_AIR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_PETROLOGY:
      g_soundMgr->PlayWave("_stonecurse.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG9, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_PETROLOGY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_CURSED_SOIL:
      g_soundMgr->PlayWave("evil_cloud_hermit_attack.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG9, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_CURSED_SOIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_UPHEAVAL:
      g_soundMgr->PlayWave("effect\\wizard_earthspike.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG9, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      target->LaunchEffect(EF_EL_UPHEAVAL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_GUST:
      g_soundMgr->PlayWave("effect\\EF_ThunderStorm.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG8, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_GUST, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_BLAST:
      g_soundMgr->PlayWave("effect\\EF_LightBolt1.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG8, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_BLAST, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_WILD_STORM:
      g_soundMgr->PlayWave("effect\\EF_LightBolt3.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG8, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      target->LaunchEffect(EF_EL_WILD_STORM, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_PYROTECHNIC:
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_PYROTECHNIC, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_HEATER:
      g_soundMgr->PlayWave("effect\\ef_firehit.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      target->LaunchEffect(EF_EL_HEATER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case EL_TROPIC:
      g_soundMgr->PlayWave("effect\\EF_FireArrow1.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      source->LaunchEffect(EF_GUMGANG7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      target->LaunchEffect(EF_EL_TROPIC, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    default:
      return;
    }
  }
}

// OFFSET: 0x00E31E30
// FUNCTION: fn_24178
void CSession::InitJobSpriteNames() {
  this->m_jobSpriteNames.resize(28053, OBFUSCATE_ARRAY("초보자\\초보자", 0x114901C7E37F6D49ULL, char).Text());
  *(&*(this->m_jobSpriteNames.begin() + 0)) = OBFUSCATE_ARRAY("초보자\\초보자", 0xDF8117FF49CFF551ULL, char).Text();
  *(&*(1 + this->m_jobSpriteNames.begin())) = OBFUSCATE_ARRAY("검사\\검사", 0xADC51BF9C98B413DULL, char).Text();
  *(&*(2 + this->m_jobSpriteNames.begin())) = OBFUSCATE_ARRAY("마법사\\마법사", 0x51BB39B763BBBD8DULL, char).Text();
  this->m_jobSpriteNames[3] = OBFUSCATE_ARRAY("궁수\\궁수", 0x87E3D1C50D572DEFULL, char).Text();
  this->m_jobSpriteNames[4] = OBFUSCATE_ARRAY("성직자\\성직자", 0x3FA3AFA7035DE3FFULL, char).Text();
  this->m_jobSpriteNames[5] = OBFUSCATE_ARRAY("상인\\상인", 0xDB27CB557D038759ULL, char).Text();
  this->m_jobSpriteNames[6] = OBFUSCATE_ARRAY("도둑\\도둑", 0xB3E307A5F753D5E3ULL, char).Text();
  this->m_jobSpriteNames[7] = OBFUSCATE_ARRAY("기사\\기사", 0x192D654D29337BE5ULL, char).Text();
  this->m_jobSpriteNames[8] = OBFUSCATE_ARRAY("프리스트\\프리스트", 0xB7AFBD2FD9FD7501ULL, char).Text();
  this->m_jobSpriteNames[9] = OBFUSCATE_ARRAY("위저드\\위저드", 0x79E915E9AF6F55DDULL, char).Text();
  this->m_jobSpriteNames[10] = OBFUSCATE_ARRAY("제철공\\제철공", 0x674D9F3975573D41ULL, char).Text();
  this->m_jobSpriteNames[11] = OBFUSCATE_ARRAY("헌터\\헌터", 0x6BDF334F2BFDAD51ULL, char).Text();
  this->m_jobSpriteNames[12] = OBFUSCATE_ARRAY("어세신\\어세신", 0x136F2F9915D1DBCFULL, char).Text();
  this->m_jobSpriteNames[13] = OBFUSCATE_ARRAY("페코페코_기사\\페코페코_기사", 0x0B23D10F2F49D72BULL, char).Text();
  this->m_jobSpriteNames[14] = OBFUSCATE_ARRAY("크루세이더\\크루세이더", 0x1767DDE18D779D8BULL, char).Text();
  this->m_jobSpriteNames[15] = OBFUSCATE_ARRAY("몽크\\몽크", 0xC1BB8111EDD183E1ULL, char).Text();
  this->m_jobSpriteNames[16] = OBFUSCATE_ARRAY("세이지\\세이지", 0xC5B1BBCD9BC9C997ULL, char).Text();
  this->m_jobSpriteNames[17] = OBFUSCATE_ARRAY("로그\\로그", 0x01CB4F1DF9D3F931ULL, char).Text();
  this->m_jobSpriteNames[18] = OBFUSCATE_ARRAY("연금술사\\연금술사", 0x49D33529F1556333ULL, char).Text();
  this->m_jobSpriteNames[19] = OBFUSCATE_ARRAY("바드\\바드", 0x792FFD1325418FB5ULL, char).Text();
  this->m_jobSpriteNames[20] = OBFUSCATE_ARRAY("무희\\무희", 0xF15F8785CDE369BFULL, char).Text();
  this->m_jobSpriteNames[21] = OBFUSCATE_ARRAY("신페코크루세이더\\신페코크루세이더", 0xE33F2FF779878559ULL, char).Text();
  this->m_jobSpriteNames[23] = OBFUSCATE_ARRAY("초보자\\초보자", 0xD5A78DB38D8DAFABULL, char).Text();
  this->m_jobSpriteNames[22] = OBFUSCATE_ARRAY("결혼\\결혼", 0x0399459DAF454F0FULL, char).Text();
  this->m_jobSpriteNames[26] = OBFUSCATE_ARRAY("결혼\\결혼", 0xFFABE3D5D1BBEF73ULL, char).Text();
  this->m_jobSpriteNames[27] = OBFUSCATE_ARRAY("결혼\\결혼", 0xA597A7E7492B39D5ULL, char).Text();
  this->m_jobSpriteNames[28] = OBFUSCATE_ARRAY("결혼\\결혼", 0x0B8745519B1F95D7ULL, char).Text();
  this->m_jobSpriteNames[29] = OBFUSCATE_ARRAY("결혼\\결혼", 0xC70319B5EB61598FULL, char).Text();
  this->m_jobSpriteNames[30] = OBFUSCATE_ARRAY("결혼\\결혼", 0x271B45771F83DD9FULL, char).Text();
  this->m_jobSpriteNames[24] = OBFUSCATE_ARRAY("건너\\건너", 0x8783C33941E15117ULL, char).Text();
  this->m_jobSpriteNames[25] = OBFUSCATE_ARRAY("닌자\\닌자", 0x0F61499B4973EB5DULL, char).Text();
  this->m_jobSpriteNames[164] = OBFUSCATE_ARRAY("닌자\\닌자", 0xB127A19D775BF751ULL, char).Text();
  this->m_jobSpriteNames[167] = OBFUSCATE_ARRAY("소울링커\\소울링커", 0xA31F69E7EFED01C9ULL, char).Text();
  this->m_jobSpriteNames[165] = OBFUSCATE_ARRAY("건너\\건너", 0xB7A96F8701BB4B6BULL, char).Text();
  this->m_jobSpriteNames[166] = OBFUSCATE_ARRAY("검사\\검사", 0x659975C121557D3DULL, char).Text();
  this->m_jobSpriteNames[168] = OBFUSCATE_ARRAY("제철공\\제철공", 0xBFF5C517A1A77F59ULL, char).Text();
  this->m_jobSpriteNames[169] = OBFUSCATE_ARRAY("상인\\상인", 0xAD6153019F93A527ULL, char).Text();
  this->m_jobSpriteNames[170] = OBFUSCATE_ARRAY("제네릭\\제네릭", 0x85E1F5A7A5755B7FULL, char).Text();
  this->m_jobSpriteNames[171] = OBFUSCATE_ARRAY("연금술사\\연금술사", 0x454D31872BB3EDCBULL, char).Text();
  this->m_jobSpriteNames[172] = OBFUSCATE_ARRAY("궁수\\궁수", 0x81F58DED5D470D01ULL, char).Text();
  this->m_jobSpriteNames[173] = OBFUSCATE_ARRAY("권성\\권성", 0x5DE7712FAB613F75ULL, char).Text();
  this->m_jobSpriteNames[174] = OBFUSCATE_ARRAY("초보자\\초보자", 0x41CFCB831F6B6B91ULL, char).Text();
  this->m_jobSpriteNames[175] = OBFUSCATE_ARRAY("몽크\\몽크", 0x3789496BE3E1D141ULL, char).Text();
  this->m_jobSpriteNames[176] = OBFUSCATE_ARRAY("성직자\\성직자", 0x0F97E779A933D917ULL, char).Text();
  this->m_jobSpriteNames[177] = OBFUSCATE_ARRAY("슈라\\슈라", 0xD1056FF94D4D2773ULL, char).Text();
  this->m_jobSpriteNames[178] = OBFUSCATE_ARRAY("초보자\\초보자", 0x4331A17F33095FEBULL, char).Text();
  this->m_jobSpriteNames[179] = OBFUSCATE_ARRAY("아크비숍\\아크비숍", 0x4B755DB19953E311ULL, char).Text();
  this->m_jobSpriteNames[180] = OBFUSCATE_ARRAY("마법사\\마법사", 0xBD2BA1C11B01E73BULL, char).Text();
  this->m_jobSpriteNames[181] = OBFUSCATE_ARRAY("세이지\\세이지", 0xED15938D333D2DB9ULL, char).Text();
  this->m_jobSpriteNames[182] = OBFUSCATE_ARRAY("소서러\\소서러", 0xC9712D676B5B3943ULL, char).Text();
  this->m_jobSpriteNames[183] = OBFUSCATE_ARRAY("워록\\워록", 0x9B0F234DEFDF7593ULL, char).Text();
  this->m_jobSpriteNames[184] = OBFUSCATE_ARRAY("위저드\\위저드", 0xD98F5345098D630DULL, char).Text();
  this->m_jobSpriteNames[185] = OBFUSCATE_ARRAY("세이지\\세이지", 0x7F2DFFC1ABE91F2BULL, char).Text();
  this->m_jobSpriteNames[186] = OBFUSCATE_ARRAY("위저드\\위저드", 0xFD69A9B3F311818DULL, char).Text();
  this->m_jobSpriteNames[187] = OBFUSCATE_ARRAY("연금술사\\연금술사", 0xD9452D81E5CD99C1ULL, char).Text();
  this->m_jobSpriteNames[188] = OBFUSCATE_ARRAY("제철공\\제철공", 0xADADEB4DF7813B55ULL, char).Text();
  this->m_jobSpriteNames[189] = OBFUSCATE_ARRAY("몽크\\몽크", 0xB195637DAFCB0D59ULL, char).Text();
  this->m_jobSpriteNames[190] = OBFUSCATE_ARRAY("어세신\\어세신", 0xD7A749EB27D5BF6DULL, char).Text();
  this->m_jobSpriteNames[191] = OBFUSCATE_ARRAY("도둑\\도둑", 0x9569C9C7E70909AFULL, char).Text();
  this->m_jobSpriteNames[192] = OBFUSCATE_ARRAY("로그\\로그", 0xB19D1FA9116F39D3ULL, char).Text();
  this->m_jobSpriteNames[193] = OBFUSCATE_ARRAY("로그\\로그", 0x4191BB5531FD3999ULL, char).Text();
  this->m_jobSpriteNames[194] = OBFUSCATE_ARRAY("로그\\로그", 0xF715514F5961B75BULL, char).Text();
  this->m_jobSpriteNames[195] = OBFUSCATE_ARRAY("어세신\\어세신", 0x2F8B0F37118D157FULL, char).Text();
  this->m_jobSpriteNames[196] = OBFUSCATE_ARRAY("어세신\\어세신", 0xAD075B8DB599F1CDULL, char).Text();
  this->m_jobSpriteNames[197] = OBFUSCATE_ARRAY("무희\\무희", 0x2FE993D1DDE1F197ULL, char).Text();
  this->m_jobSpriteNames[198] = OBFUSCATE_ARRAY("민스트럴\\민스트럴", 0x39FF7FB50DEB998FULL, char).Text();
  this->m_jobSpriteNames[199] = OBFUSCATE_ARRAY("바드\\바드", 0xB7FD8F670FC7B96BULL, char).Text();
  this->m_jobSpriteNames[200] = OBFUSCATE_ARRAY("헌터\\헌터", 0xE7978FB5A94DD7FDULL, char).Text();
  this->m_jobSpriteNames[201] = OBFUSCATE_ARRAY("무희\\무희", 0x4941FD9F21BBB9FDULL, char).Text();
  this->m_jobSpriteNames[202] = OBFUSCATE_ARRAY("무희\\무희", 0x35E5656B5DEDCD75ULL, char).Text();
  this->m_jobSpriteNames[203] = OBFUSCATE_ARRAY("바드\\바드", 0xF14F79170939C7F1ULL, char).Text();
  this->m_jobSpriteNames[204] = OBFUSCATE_ARRAY("헌터\\헌터", 0xA5FD29D7AB6DC59FULL, char).Text();
  this->m_jobSpriteNames[205] = OBFUSCATE_ARRAY("태권소년\\태권소년", 0xD97D5DBDBB2F2709ULL, char).Text();
  this->m_jobSpriteNames[206] = OBFUSCATE_ARRAY("프리스트\\프리스트", 0xED796785D1DF137FULL, char).Text();
  this->m_jobSpriteNames[207] = OBFUSCATE_ARRAY("프리스트\\프리스트", 0x83EFBFBB37EDBDBDULL, char).Text();
  this->m_jobSpriteNames[208] = OBFUSCATE_ARRAY("초보자\\초보자", 0xBF2B4B31397FF5A7ULL, char).Text();
  this->m_jobSpriteNames[209] = OBFUSCATE_ARRAY("검사\\검사", 0xDD3913D5D7F97BE1ULL, char).Text();
  this->m_jobSpriteNames[210] = OBFUSCATE_ARRAY("마법사\\마법사", 0x050505679903579BULL, char).Text();
  this->m_jobSpriteNames[211] = OBFUSCATE_ARRAY("궁수\\궁수", 0x03772763F96D9DA5ULL, char).Text();
  this->m_jobSpriteNames[212] = OBFUSCATE_ARRAY("성직자\\성직자", 0x0B7109397F6B1387ULL, char).Text();
  this->m_jobSpriteNames[213] = OBFUSCATE_ARRAY("상인\\상인", 0x23BBD58F8B5FF5C9ULL, char).Text();
  this->m_jobSpriteNames[214] = OBFUSCATE_ARRAY("헌터\\헌터", 0xC517FB932D95BB6DULL, char).Text();
  this->m_jobSpriteNames[215] = OBFUSCATE_ARRAY("어세신\\어세신", 0x9949BFD527532943ULL, char).Text();
  this->m_jobSpriteNames[216] = OBFUSCATE_ARRAY("몽크\\몽크", 0xCD8F077123FB7D6FULL, char).Text();
  this->m_jobSpriteNames[217] = OBFUSCATE_ARRAY("세이지\\세이지", 0x13E33FA1A591AB67ULL, char).Text();
  this->m_jobSpriteNames[218] = OBFUSCATE_ARRAY("로그\\로그", 0x17A9E5BF39AD4737ULL, char).Text();
  this->m_jobSpriteNames[219] = OBFUSCATE_ARRAY("연금술사\\연금술사", 0x758F1D0B4F7705B9ULL, char).Text();
  this->m_jobSpriteNames[220] = OBFUSCATE_ARRAY("바드\\바드", 0x891B232D09451965ULL, char).Text();
  this->m_jobSpriteNames[221] = OBFUSCATE_ARRAY("무희\\무희", 0x637B959D55771F69ULL, char).Text();
  this->m_jobSpriteNames[222] = OBFUSCATE_ARRAY("초보자\\초보자", 0xD1413DBB01CD8B51ULL, char).Text();
  this->m_jobSpriteNames[223] = OBFUSCATE_ARRAY("워록\\워록", 0x75ADC57D87EFBD8FULL, char).Text();
  this->m_jobSpriteNames[224] = OBFUSCATE_ARRAY("아크비숍\\아크비숍", 0x2BAD156DE3E1F9D9ULL, char).Text();
  this->m_jobSpriteNames[225] = OBFUSCATE_ARRAY("어세신\\어세신", 0xF161095D0DE18F95ULL, char).Text();
  this->m_jobSpriteNames[226] = OBFUSCATE_ARRAY("소서러\\소서러", 0xEDC74F6D13DF71EFULL, char).Text();
  this->m_jobSpriteNames[227] = OBFUSCATE_ARRAY("민스트럴\\민스트럴", 0xA12DAB392545D72FULL, char).Text();
  this->m_jobSpriteNames[228] = OBFUSCATE_ARRAY("무희\\무희", 0x6BA1C1132F033B75ULL, char).Text();
  this->m_jobSpriteNames[229] = OBFUSCATE_ARRAY("슈라\\슈라", 0x2FEB8739E5975BD1ULL, char).Text();
  this->m_jobSpriteNames[230] = OBFUSCATE_ARRAY("제네릭\\제네릭", 0x33133B977BCD03CDULL, char).Text();
  this->m_jobSpriteNames[232] = OBFUSCATE_ARRAY("로그\\로그", 0x6FE153231D879777ULL, char).Text();
  this->m_jobSpriteNames[233] = OBFUSCATE_ARRAY("초보자\\초보자", 0x39A39F87DD5F535BULL, char).Text();
  this->m_jobSpriteNames[234] = OBFUSCATE_ARRAY("검사\\검사", 0xEF6D1D893F2B2DC5ULL, char).Text();
  this->m_jobSpriteNames[235] = OBFUSCATE_ARRAY("마법사\\마법사", 0x234977DDB54BC71DULL, char).Text();
  this->m_jobSpriteNames[236] = OBFUSCATE_ARRAY("궁수\\궁수", 0xE52DF30DCBAF7125ULL, char).Text();
  this->m_jobSpriteNames[237] = OBFUSCATE_ARRAY("성직자\\성직자", 0xCFF3899D95AF355FULL, char).Text();
  this->m_jobSpriteNames[238] = OBFUSCATE_ARRAY("상인\\상인", 0x9171997D6963C9F7ULL, char).Text();
  this->m_jobSpriteNames[239] = OBFUSCATE_ARRAY("도둑\\도둑", 0x4F99DF03C3EF31B7ULL, char).Text();
  this->m_jobSpriteNames[231] = OBFUSCATE_ARRAY("도둑\\도둑", 0x8D1D0FF1AF2B13F7ULL, char).Text();
  this->m_jobSpriteNames[51] = OBFUSCATE_ARRAY("초보자\\초보자", 0xB39FA7917BCFBB8DULL, char).Text();
  this->m_jobSpriteNames[52] = OBFUSCATE_ARRAY("검사\\검사", 0x2DCB7567394DC1ABULL, char).Text();
  this->m_jobSpriteNames[53] = OBFUSCATE_ARRAY("마법사\\마법사", 0x4F637DC51307B759ULL, char).Text();
  this->m_jobSpriteNames[54] = OBFUSCATE_ARRAY("궁수\\궁수", 0x452FEF0D7FC95565ULL, char).Text();
  this->m_jobSpriteNames[55] = OBFUSCATE_ARRAY("성직자\\성직자", 0x9FED7DA189490D5DULL, char).Text();
  this->m_jobSpriteNames[56] = OBFUSCATE_ARRAY("상인\\상인", 0x839B27DF8F5967B3ULL, char).Text();
  this->m_jobSpriteNames[57] = OBFUSCATE_ARRAY("도둑\\도둑", 0xF3CB6F7711A71B6DULL, char).Text();
  this->m_jobSpriteNames[58] = OBFUSCATE_ARRAY("기사\\기사", 0x2D51E3B7236175EDULL, char).Text();
  this->m_jobSpriteNames[59] = OBFUSCATE_ARRAY("프리스트\\프리스트", 0x0F41EBBDA32D1B17ULL, char).Text();
  this->m_jobSpriteNames[60] = OBFUSCATE_ARRAY("위저드\\위저드", 0xFBD599E117C547C1ULL, char).Text();
  this->m_jobSpriteNames[61] = OBFUSCATE_ARRAY("제철공\\제철공", 0x176F138D5DD7F365ULL, char).Text();
  this->m_jobSpriteNames[62] = OBFUSCATE_ARRAY("헌터\\헌터", 0x793F370985ED674FULL, char).Text();
  this->m_jobSpriteNames[63] = OBFUSCATE_ARRAY("어세신\\어세신", 0xE55723712993051DULL, char).Text();
  this->m_jobSpriteNames[64] = OBFUSCATE_ARRAY("페코페코_기사\\페코페코_기사", 0x7115D9F973F913C9ULL, char).Text();
  this->m_jobSpriteNames[65] = OBFUSCATE_ARRAY("크루세이더\\크루세이더", 0xCB1D253B7FE1F563ULL, char).Text();
  this->m_jobSpriteNames[66] = OBFUSCATE_ARRAY("몽크\\몽크", 0x7941D76335CFA14FULL, char).Text();
  this->m_jobSpriteNames[67] = OBFUSCATE_ARRAY("세이지\\세이지", 0x7321C3814F8799E1ULL, char).Text();
  this->m_jobSpriteNames[68] = OBFUSCATE_ARRAY("로그\\로그", 0x7DE349D717D7F123ULL, char).Text();
  this->m_jobSpriteNames[69] = OBFUSCATE_ARRAY("연금술사\\연금술사", 0x0F15B16B5BAFD57FULL, char).Text();
  this->m_jobSpriteNames[70] = OBFUSCATE_ARRAY("바드\\바드", 0x9B5B959B954D9333ULL, char).Text();
  this->m_jobSpriteNames[71] = OBFUSCATE_ARRAY("무희\\무희", 0x17FFC98B398FAF61ULL, char).Text();
  this->m_jobSpriteNames[72] = OBFUSCATE_ARRAY("신페코크루세이더\\신페코크루세이더", 0x078143534999254DULL, char).Text();
  this->m_jobSpriteNames[73] = OBFUSCATE_ARRAY("초보자\\초보자", 0xAFA5617F178B6185ULL, char).Text();
  this->m_jobSpriteNames[74] = OBFUSCATE_ARRAY("검사\\검사", 0xE50B2935073DD3E9ULL, char).Text();
  this->m_jobSpriteNames[75] = OBFUSCATE_ARRAY("마법사\\마법사", 0x3F5315DFE32B4FAFULL, char).Text();
  this->m_jobSpriteNames[76] = OBFUSCATE_ARRAY("궁수\\궁수", 0x33832D4D3FDFBDBFULL, char).Text();
  this->m_jobSpriteNames[77] = OBFUSCATE_ARRAY("성직자\\성직자", 0x7D750DADBDE9C3F1ULL, char).Text();
  this->m_jobSpriteNames[78] = OBFUSCATE_ARRAY("상인\\상인", 0xED5143E7C1B39315ULL, char).Text();
  this->m_jobSpriteNames[79] = OBFUSCATE_ARRAY("도둑\\도둑", 0xFF7D83CB791339D9ULL, char).Text();
  this->m_jobSpriteNames[80] = OBFUSCATE_ARRAY("기사\\기사", 0x31956551B311FD95ULL, char).Text();
  this->m_jobSpriteNames[81] = OBFUSCATE_ARRAY("프리스트\\프리스트", 0x393D916561BDC391ULL, char).Text();
  this->m_jobSpriteNames[82] = OBFUSCATE_ARRAY("위저드\\위저드", 0x955D4DF94DE9BB07ULL, char).Text();
  this->m_jobSpriteNames[83] = OBFUSCATE_ARRAY("제철공\\제철공", 0x8741152D8FB34B4FULL, char).Text();
  this->m_jobSpriteNames[84] = OBFUSCATE_ARRAY("헌터\\헌터", 0xB739073FE921AD6FULL, char).Text();
  this->m_jobSpriteNames[85] = OBFUSCATE_ARRAY("어세신\\어세신", 0xC399B7091589B50BULL, char).Text();
  this->m_jobSpriteNames[86] = OBFUSCATE_ARRAY("페코페코_기사\\페코페코_기사", 0x7FC1015DFFCF6D19ULL, char).Text();
  this->m_jobSpriteNames[87] = OBFUSCATE_ARRAY("크루세이더\\크루세이더", 0x0753A7E1EFA9E139ULL, char).Text();
  this->m_jobSpriteNames[88] = OBFUSCATE_ARRAY("몽크\\몽크", 0x7FCD77F9C7CBD14DULL, char).Text();
  this->m_jobSpriteNames[89] = OBFUSCATE_ARRAY("세이지\\세이지", 0xCB3FBD4183DB8323ULL, char).Text();
  this->m_jobSpriteNames[90] = OBFUSCATE_ARRAY("로그\\로그", 0x3B915119EFD523EFULL, char).Text();
  this->m_jobSpriteNames[91] = OBFUSCATE_ARRAY("연금술사\\연금술사", 0x5B8F49AF09390D1BULL, char).Text();
  this->m_jobSpriteNames[92] = OBFUSCATE_ARRAY("바드\\바드", 0x3F557BE333F95F6DULL, char).Text();
  this->m_jobSpriteNames[93] = OBFUSCATE_ARRAY("무희\\무희", 0x474DC581D5E98357ULL, char).Text();
  this->m_jobSpriteNames[94] = OBFUSCATE_ARRAY("구페코크루세이더\\구페코크루세이더", 0x01FF9313695DD9DFULL, char).Text();
  this->m_jobSpriteNames[95] = OBFUSCATE_ARRAY("초보자\\초보자", 0x1BF915E1F37DFDFDULL, char).Text();
  this->m_jobSpriteNames[96] = OBFUSCATE_ARRAY("태권소년\\태권소년", 0x49C3759B77DBD3C1ULL, char).Text();
  this->m_jobSpriteNames[97] = OBFUSCATE_ARRAY("권성\\권성", 0x6DED3DD1CF75AD9BULL, char).Text();
  this->m_jobSpriteNames[98] = OBFUSCATE_ARRAY("권성\\권성", 0x91E147EBBD47C39FULL, char).Text();
  this->m_jobSpriteNames[99] = OBFUSCATE_ARRAY("소울링커\\소울링커", 0xD1538513DF975701ULL, char).Text();
  this->m_jobSpriteNames[100] = OBFUSCATE_ARRAY("성직자\\성직자", 0xA1A55B4D1597EDD3ULL, char).Text();
  this->m_jobSpriteNames[101] = OBFUSCATE_ARRAY("기사\\기사", 0x4F1791FB1503C713ULL, char).Text();
  this->m_jobSpriteNames[102] = OBFUSCATE_ARRAY("세이지\\세이지", 0x7D993F650D2785FFULL, char).Text();
  this->m_jobSpriteNames[104] = OBFUSCATE_ARRAY("룬나이트\\룬나이트", 0x61FF87ED7BF39BE1ULL, char).Text();
  this->m_jobSpriteNames[110] = OBFUSCATE_ARRAY("룬나이트\\룬나이트", 0x151F77EBEBBB2147ULL, char).Text();
  this->m_jobSpriteNames[130] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x2D394DBD0F332733ULL, char).Text();
  this->m_jobSpriteNames[131] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x69D345DB950F336DULL, char).Text();
  this->m_jobSpriteNames[159] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0xC7912587FFF31B71ULL, char).Text();
  this->m_jobSpriteNames[138] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x2D3B15774149D5DDULL, char).Text();
  this->m_jobSpriteNames[139] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x9B17C9EFDBB39F2FULL, char).Text();
  this->m_jobSpriteNames[140] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x0BEB63A5C905B3A7ULL, char).Text();
  this->m_jobSpriteNames[141] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x8B3FEB5B8BD5C3C3ULL, char).Text();
  this->m_jobSpriteNames[142] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x8F1B5BFD5F6175B5ULL, char).Text();
  this->m_jobSpriteNames[143] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x078333BB9725B7C9ULL, char).Text();
  this->m_jobSpriteNames[144] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0xF5657D1F3DE5CDC7ULL, char).Text();
  this->m_jobSpriteNames[145] = OBFUSCATE_ARRAY("페코페코_룬나이트\\페코페코_룬나이트", 0x69FD1D9733D3CFC1ULL, char).Text();
  this->m_jobSpriteNames[107] = OBFUSCATE_ARRAY("아크비숍\\아크비숍", 0xF7530137154D8FE5ULL, char).Text();
  this->m_jobSpriteNames[113] = OBFUSCATE_ARRAY("아크비숍\\아크비숍", 0x8B65CD61012B5931ULL, char).Text();
  this->m_jobSpriteNames[105] = OBFUSCATE_ARRAY("워록\\워록", 0x17359BF953C367B3ULL, char).Text();
  this->m_jobSpriteNames[111] = OBFUSCATE_ARRAY("워록\\워록", 0x2FF3C5036D070127ULL, char).Text();
  this->m_jobSpriteNames[108] = OBFUSCATE_ARRAY("미케닉\\미케닉", 0x93E7A3A1F587CDC5ULL, char).Text();
  this->m_jobSpriteNames[114] = OBFUSCATE_ARRAY("미케닉\\미케닉", 0xC52FB5FBB94FF917ULL, char).Text();
  this->m_jobSpriteNames[136] = OBFUSCATE_ARRAY("마도기어\\마도기어", 0x812BE72BCD5707B7ULL, char).Text();
  this->m_jobSpriteNames[137] = OBFUSCATE_ARRAY("마도기어\\마도기어", 0x59278F63D79F3DA1ULL, char).Text();
  this->m_jobSpriteNames[162] = OBFUSCATE_ARRAY("마도기어\\마도기어", 0x1D6D75EDE7CD311FULL, char).Text();
  this->m_jobSpriteNames[106] = OBFUSCATE_ARRAY("레인져\\레인져", 0x3375B1C7DBB5FD55ULL, char).Text();
  this->m_jobSpriteNames[112] = OBFUSCATE_ARRAY("레인져\\레인져", 0x0F0F8B6B8F9D19D1ULL, char).Text();
  this->m_jobSpriteNames[134] = OBFUSCATE_ARRAY("레인져늑대\\레인져늑대", 0xD98F03A52D35636DULL, char).Text();
  this->m_jobSpriteNames[135] = OBFUSCATE_ARRAY("레인져늑대\\레인져늑대", 0x31D7C1EDA345E36DULL, char).Text();
  this->m_jobSpriteNames[161] = OBFUSCATE_ARRAY("레인져늑대\\레인져늑대", 0xD3755DD95F47A909ULL, char).Text();
  this->m_jobSpriteNames[109] = OBFUSCATE_ARRAY("길로틴크로스\\길로틴크로스", 0x490FFB43A12F0DB9ULL, char).Text();
  this->m_jobSpriteNames[115] = OBFUSCATE_ARRAY("길로틴크로스\\길로틴크로스", 0x3FAF85D995034FD7ULL, char).Text();
  this->m_jobSpriteNames[116] = OBFUSCATE_ARRAY("로얄가드\\로얄가드", 0x73D1674B61DF7B0BULL, char).Text();
  this->m_jobSpriteNames[123] = OBFUSCATE_ARRAY("로얄가드\\로얄가드", 0x91651D81F559F971ULL, char).Text();
  this->m_jobSpriteNames[132] = OBFUSCATE_ARRAY("신페코로얄가드\\신페코로얄가드", 0x072D2D872D259D5BULL, char).Text();
  this->m_jobSpriteNames[133] = OBFUSCATE_ARRAY("신페코로얄가드\\신페코로얄가드", 0x875FCDF1E7A1795FULL, char).Text();
  this->m_jobSpriteNames[160] = OBFUSCATE_ARRAY("신페코로얄가드\\신페코로얄가드", 0xB96B77B7255F8569ULL, char).Text();
  this->m_jobSpriteNames[120] = OBFUSCATE_ARRAY("슈라\\슈라", 0x9BE3EF737387AD79ULL, char).Text();
  this->m_jobSpriteNames[127] = OBFUSCATE_ARRAY("슈라\\슈라", 0x4755C1355575FD37ULL, char).Text();
  this->m_jobSpriteNames[117] = OBFUSCATE_ARRAY("소서러\\소서러", 0x11CB35636377DD07ULL, char).Text();
  this->m_jobSpriteNames[124] = OBFUSCATE_ARRAY("소서러\\소서러", 0x79DF094DD9616575ULL, char).Text();
  this->m_jobSpriteNames[122] = OBFUSCATE_ARRAY("로그\\로그", 0x9D8F2D37BFFD61B7ULL, char).Text();
  this->m_jobSpriteNames[129] = OBFUSCATE_ARRAY("로그\\로그", 0x5DAD2D25D9259B93ULL, char).Text();
  this->m_jobSpriteNames[121] = OBFUSCATE_ARRAY("제네릭\\제네릭", 0x1F1D51274373C1FDULL, char).Text();
  this->m_jobSpriteNames[128] = OBFUSCATE_ARRAY("제네릭\\제네릭", 0x3D371F5B0F7F9327ULL, char).Text();
  this->m_jobSpriteNames[119] = OBFUSCATE_ARRAY("원더러\\원더러", 0x6BF729E30729CF29ULL, char).Text();
  this->m_jobSpriteNames[126] = OBFUSCATE_ARRAY("원더러\\원더러", 0xC5995F4B9FE96B89ULL, char).Text();
  this->m_jobSpriteNames[118] = OBFUSCATE_ARRAY("민스트럴\\민스트럴", 0x610F7DD1EFC1C91BULL, char).Text();
  this->m_jobSpriteNames[125] = OBFUSCATE_ARRAY("민스트럴\\민스트럴", 0x5F93A1C3A7AD7537ULL, char).Text();
  this->m_jobSpriteNames[146] = OBFUSCATE_ARRAY("룬나이트\\룬나이트", 0x097389157345A787ULL, char).Text();
  this->m_jobSpriteNames[147] = OBFUSCATE_ARRAY("워록\\워록", 0x732B390D63FD47D7ULL, char).Text();
  this->m_jobSpriteNames[148] = OBFUSCATE_ARRAY("레인져\\레인져", 0xB7A76BF9CD41F99FULL, char).Text();
  this->m_jobSpriteNames[149] = OBFUSCATE_ARRAY("아크비숍\\아크비숍", 0xE3FB23537D2785BFULL, char).Text();
  this->m_jobSpriteNames[150] = OBFUSCATE_ARRAY("미케닉\\미케닉", 0x1FDB81175D1557E3ULL, char).Text();
  this->m_jobSpriteNames[151] = OBFUSCATE_ARRAY("길로틴크로스\\길로틴크로스", 0xB3CF9BEB7963DB89ULL, char).Text();
  this->m_jobSpriteNames[152] = OBFUSCATE_ARRAY("로얄가드\\로얄가드", 0x8BBF792B47E72173ULL, char).Text();
  this->m_jobSpriteNames[153] = OBFUSCATE_ARRAY("소서러\\소서러", 0xDD69EDFFA18F537DULL, char).Text();
  this->m_jobSpriteNames[154] = OBFUSCATE_ARRAY("민스트럴\\민스트럴", 0x71A509DB43792991ULL, char).Text();
  this->m_jobSpriteNames[155] = OBFUSCATE_ARRAY("원더러\\원더러", 0xFB2BC75769E777D3ULL, char).Text();
  this->m_jobSpriteNames[156] = OBFUSCATE_ARRAY("슈라\\슈라", 0x038535BB092533B7ULL, char).Text();
  this->m_jobSpriteNames[157] = OBFUSCATE_ARRAY("제네릭\\제네릭", 0x9B9D51AD3515F779ULL, char).Text();
  this->m_jobSpriteNames[158] = OBFUSCATE_ARRAY("로그\\로그", 0xB5D7B5AF4FEDFF57ULL, char).Text();
  this->m_jobSpriteNames[240] = OBFUSCATE_ARRAY("초보자\\초보자", 0x67DD5BAB1919D9D1ULL, char).Text();
  this->m_jobSpriteNames[241] = OBFUSCATE_ARRAY("초보자\\초보자", 0xB5F3F779237315F3ULL, char).Text();
  // OFFSET: 0x00E29530
  // FUNCTION: fn_24044
  this->m_jobSpriteNames[242] = OBFUSCATE_ARRAY("초보자\\초보자", 0x6BC977B3B5993503ULL, char).Text();
  // OFFSET: 0x00E29600
  // FUNCTION: fn_24045
  this->m_jobSpriteNames[243] = OBFUSCATE_ARRAY("초보자\\초보자", 0x91493751EF33B5FDULL, char).Text();
  // OFFSET: 0x00E296D0
  // FUNCTION: fn_24046
  this->m_jobSpriteNames[244] = OBFUSCATE_ARRAY("프리스트\\프리스트", 0x0DF5B33D9F21EB79ULL, char).Text();
  // OFFSET: 0x00E297A0
  // FUNCTION: fn_24047
  this->m_jobSpriteNames[245] = OBFUSCATE_ARRAY("위저드\\위저드", 0x01E7898D9D235DDFULL, char).Text();
  // OFFSET: 0x00E29870
  // FUNCTION: fn_24048
  this->m_jobSpriteNames[246] = OBFUSCATE_ARRAY("제철공\\제철공", 0x6961FF056999A303ULL, char).Text();
  // OFFSET: 0x00E29940
  // FUNCTION: fn_24049
  this->m_jobSpriteNames[247] = OBFUSCATE_ARRAY("미케닉\\미케닉", 0x9DEFC105A1EB2F71ULL, char).Text();
  // OFFSET: 0x00E29A10
  // FUNCTION: fn_24050
  this->m_jobSpriteNames[255] = OBFUSCATE_ARRAY("미케닉\\미케닉", 0xC7FB6DF18577D34BULL, char).Text();
  // OFFSET: 0x00E29AE0
  // FUNCTION: fn_24051
  this->m_jobSpriteNames[248] = OBFUSCATE_ARRAY("레인져\\레인져", 0xBD3F430159B551FDULL, char).Text();
  // OFFSET: 0x00E29BB0
  // FUNCTION: fn_24052
  this->m_jobSpriteNames[256] = OBFUSCATE_ARRAY("레인져\\레인져", 0x2B477F9B5B39B301ULL, char).Text();
  // OFFSET: 0x00E29C80
  // FUNCTION: fn_24053
  this->m_jobSpriteNames[249] = OBFUSCATE_ARRAY("기사\\기사", 0x5B832361BDA77197ULL, char).Text();
  // OFFSET: 0x00E29D50
  // FUNCTION: fn_24054
  this->m_jobSpriteNames[257] = OBFUSCATE_ARRAY("기사\\기사", 0xEB3D4FAB0FC183DBULL, char).Text();
  // OFFSET: 0x00E29E20
  // FUNCTION: fn_24055
  this->m_jobSpriteNames[250] = OBFUSCATE_ARRAY("기사\\기사", 0xFFBF43D1FFD5FF49ULL, char).Text();
  // OFFSET: 0x00E29EF0
  // FUNCTION: fn_24056
  this->m_jobSpriteNames[251] = OBFUSCATE_ARRAY("로얄가드\\로얄가드", 0xE51B29334D353B81ULL, char).Text();
  // OFFSET: 0x00E29FC0
  // FUNCTION: fn_24057
  this->m_jobSpriteNames[258] = OBFUSCATE_ARRAY("로얄가드\\로얄가드", 0x8F3F2FA959977F9FULL, char).Text();
  // OFFSET: 0x00E2A090
  // FUNCTION: fn_24058
  this->m_jobSpriteNames[252] = OBFUSCATE_ARRAY("룬나이트\\룬나이트", 0x7FE563BD3FB7F925ULL, char).Text();
  // OFFSET: 0x00E2A160
  // FUNCTION: fn_24059
  this->m_jobSpriteNames[259] = OBFUSCATE_ARRAY("룬나이트\\룬나이트", 0x8B3FA35B5BDDDF89ULL, char).Text();
  // OFFSET: 0x00E2A230
  // FUNCTION: fn_24060
  this->m_jobSpriteNames[253] = OBFUSCATE_ARRAY("크루세이더\\크루세이더", 0x7DB1050779034DE7ULL, char).Text();
  // OFFSET: 0x00E2A300
  // FUNCTION: fn_24061
  this->m_jobSpriteNames[260] = OBFUSCATE_ARRAY("크루세이더\\크루세이더", 0x5D6B3B1DEB2397B1ULL, char).Text();
  // OFFSET: 0x00E2A3D0
  // FUNCTION: fn_24062
  this->m_jobSpriteNames[254] = OBFUSCATE_ARRAY("크루세이더\\크루세이더", 0x07112F85A39F4FABULL, char).Text();
  // OFFSET: 0x00E2A4A0
  // FUNCTION: fn_24063
  this->m_jobSpriteNames[261] = OBFUSCATE_ARRAY("kagerou\\kagerou", 0x45E3F103CBB5F157ULL, char).Text();
  // OFFSET: 0x00E2A560
  // FUNCTION: fn_24064
  this->m_jobSpriteNames[262] = OBFUSCATE_ARRAY("oboro\\oboro", 0x936F3D2FFDFD87F5ULL, char).Text();
  // OFFSET: 0x00E2A630
  // FUNCTION: fn_24065
  this->m_jobSpriteNames[263] = OBFUSCATE_ARRAY("kagerou\\kagerou", 0x2D33791F67AD47DFULL, char).Text();
  // OFFSET: 0x00E2A6F0
  // FUNCTION: fn_24066
  this->m_jobSpriteNames[264] = OBFUSCATE_ARRAY("oboro\\oboro", 0x6B3301E1A3079125ULL, char).Text();
  // OFFSET: 0x00E2A7C0
  // FUNCTION: fn_24067
  this->m_jobSpriteNames[265] = OBFUSCATE_ARRAY("rebellion\\rebellion", 0x2F2701A7E56D3D89ULL, char).Text();
  // OFFSET: 0x00E2A890
  // FUNCTION: fn_24068
  this->m_jobSpriteNames[268] = OBFUSCATE_ARRAY("summoner\\summoner", 0xC39FB559A17D3963ULL, char).Text();
  // OFFSET: 0x00E2A960
  // FUNCTION: fn_24069
  this->m_jobSpriteNames[269] = OBFUSCATE_ARRAY("summoner\\cart_summoner", 0x71B7691737C5A1AFULL, char).Text();
  // OFFSET: 0x00E2AA40
  // FUNCTION: fn_24070
  this->m_jobSpriteNames[270] = OBFUSCATE_ARRAY("summoner\\summoner", 0x899D11BB83695B0DULL, char).Text();
  // OFFSET: 0x00E2AB10
  // FUNCTION: fn_24071
  this->m_jobSpriteNames[271] = OBFUSCATE_ARRAY("summoner\\cart_summoner", 0x2B8725D7E95325F5ULL, char).Text();
  // OFFSET: 0x00E2ABF0
  // FUNCTION: fn_24072
  this->m_jobSpriteNames[272] = OBFUSCATE_ARRAY("닌자\\닌자", 0x7989830DE73B9DBDULL, char).Text();
  // OFFSET: 0x00E2ACC0
  // FUNCTION: fn_24073
  this->m_jobSpriteNames[280] = OBFUSCATE_ARRAY("닌자\\닌자", 0xBDADDD87C5A50B6BULL, char).Text();
  // OFFSET: 0x00E2AD90
  // FUNCTION: fn_24074
  this->m_jobSpriteNames[273] = OBFUSCATE_ARRAY("kagerou\\kagerou", 0xA7471985F93F9BDFULL, char).Text();
  // OFFSET: 0x00E2AE50
  // FUNCTION: fn_24075
  this->m_jobSpriteNames[274] = OBFUSCATE_ARRAY("oboro\\oboro", 0x5FFD7FABB5D1EF57ULL, char).Text();
  // OFFSET: 0x00E2AF20
  // FUNCTION: fn_24076
  this->m_jobSpriteNames[281] = OBFUSCATE_ARRAY("kagerou\\kagerou", 0xD3E5516F89F161D1ULL, char).Text();
  // OFFSET: 0x00E2AFE0
  // FUNCTION: fn_24077
  this->m_jobSpriteNames[282] = OBFUSCATE_ARRAY("oboro\\oboro", 0xF535E561137F138DULL, char).Text();
  // OFFSET: 0x00E2B0B0
  // FUNCTION: fn_24078
  this->m_jobSpriteNames[275] = OBFUSCATE_ARRAY("태권소년\\태권소년", 0xABED6971354375C3ULL, char).Text();
  // OFFSET: 0x00E2B180
  // FUNCTION: fn_24079
  this->m_jobSpriteNames[283] = OBFUSCATE_ARRAY("태권소년\\태권소년", 0x01C9FBA7819FFBD7ULL, char).Text();
  // OFFSET: 0x00E2B250
  // FUNCTION: fn_24080
  this->m_jobSpriteNames[276] = OBFUSCATE_ARRAY("권성\\권성", 0xFBAD074BDB2B77A1ULL, char).Text();
  // OFFSET: 0x00E2B320
  // FUNCTION: fn_24081
  this->m_jobSpriteNames[288] = OBFUSCATE_ARRAY("권성\\권성", 0x6BA557130BDFE997ULL, char).Text();
  // OFFSET: 0x00E2B3F0
  // FUNCTION: fn_24082
  this->m_jobSpriteNames[284] = OBFUSCATE_ARRAY("권성\\권성", 0x050DF16FC75B25B9ULL, char).Text();
  // OFFSET: 0x00E2B4C0
  // FUNCTION: fn_24083
  this->m_jobSpriteNames[277] = OBFUSCATE_ARRAY("소울링커\\소울링커", 0x6D05D5271B5D65C3ULL, char).Text();
  // OFFSET: 0x00E2B590
  // FUNCTION: fn_24084
  this->m_jobSpriteNames[285] = OBFUSCATE_ARRAY("소울링커\\소울링커", 0x3D8387EF97A37DCFULL, char).Text();
  // OFFSET: 0x00E2B660
  // FUNCTION: fn_24085
  this->m_jobSpriteNames[278] = OBFUSCATE_ARRAY("건너\\건너", 0x0789EBC9F5C1C59FULL, char).Text();
  // OFFSET: 0x00E2B730
  // FUNCTION: fn_24086
  this->m_jobSpriteNames[286] = OBFUSCATE_ARRAY("건너\\건너", 0x451FD72783630709ULL, char).Text();
  // OFFSET: 0x00E2B800
  // FUNCTION: fn_24087
  this->m_jobSpriteNames[279] = OBFUSCATE_ARRAY("rebellion\\rebellion", 0x3B6D9BFD27A7C7F7ULL, char).Text();
  // OFFSET: 0x00E2B8D0
  // FUNCTION: fn_24088
  this->m_jobSpriteNames[287] = OBFUSCATE_ARRAY("rebellion\\rebellion", 0xA15B555BE9CD2B81ULL, char).Text();
  // OFFSET: 0x00E2B9A0
  // FUNCTION: fn_24089
  this->m_jobSpriteNames[289] = OBFUSCATE_ARRAY("성제\\성제", 0x73C32959FDFFA51BULL, char).Text();
  // OFFSET: 0x00E2BA70
  // FUNCTION: fn_24090
  this->m_jobSpriteNames[290] = OBFUSCATE_ARRAY("소울리퍼\\소울리퍼", 0xB3F1A10745C1F105ULL, char).Text();
  // OFFSET: 0x00E2BB40
  // FUNCTION: fn_24091
  this->m_jobSpriteNames[291] = OBFUSCATE_ARRAY("성제\\성제", 0xD9115915B1919533ULL, char).Text();
  // OFFSET: 0x00E2BC10
  // FUNCTION: fn_24092
  this->m_jobSpriteNames[292] = OBFUSCATE_ARRAY("소울리퍼\\소울리퍼", 0x7959FFBF652D07BFULL, char).Text();
  // OFFSET: 0x00E2BCE0
  // FUNCTION: fn_24093
  this->m_jobSpriteNames[293] = OBFUSCATE_ARRAY("성제\\성제", 0x99157F159BB99BD9ULL, char).Text();
  // OFFSET: 0x00E2BDB0
  // FUNCTION: fn_24094
  this->m_jobSpriteNames[294] = OBFUSCATE_ARRAY("성제\\성제", 0x31E3CF9D358D8705ULL, char).Text();
  // OFFSET: 0x00E2BE80
  // FUNCTION: fn_24095
  this->m_jobSpriteNames[295] = OBFUSCATE_ARRAY("성제\\성제", 0xA55B7BEF3D7377E3ULL, char).Text();
  // OFFSET: 0x00E2BF50
  // FUNCTION: fn_24096
  this->m_jobSpriteNames[296] = OBFUSCATE_ARRAY("소울리퍼\\소울리퍼", 0xF5496753BDE7C5BDULL, char).Text();
  // OFFSET: 0x00E2C020
  // FUNCTION: fn_24097
  this->m_jobSpriteNames[297] = OBFUSCATE_ARRAY("성제\\성제", 0x79A58B0F2173CF49ULL, char).Text();
  // OFFSET: 0x00E2C0F0
  // FUNCTION: fn_24098
  this->m_jobSpriteNames[298] = OBFUSCATE_ARRAY("소울리퍼\\소울리퍼", 0x6B3917C939150B9BULL, char).Text();
  // OFFSET: 0x00E2C1C0
  // FUNCTION: fn_24099
  this->m_jobSpriteNames[307] = OBFUSCATE_ARRAY("WINDHAWK\\WINDHAWK", 0x795787B7779D19DBULL, char).Text();
  // OFFSET: 0x00E2C290
  // FUNCTION: fn_24100
  this->m_jobSpriteNames[328] = OBFUSCATE_ARRAY("WINDHAWK\\WOLF_WINDHAWK", 0xF9B1EF9F7961EFF5ULL, char).Text();
  // OFFSET: 0x00E2C370
  // FUNCTION: fn_24101
  this->m_jobSpriteNames[320] = OBFUSCATE_ARRAY("WINDHAWK\\WINDHAWK_RIDING", 0x29AB0B59651BDFD5ULL, char).Text();
  // OFFSET: 0x00E2C450
  // FUNCTION: fn_24102
  this->m_jobSpriteNames[313] = OBFUSCATE_ARRAY("TROUBADOUR\\TROUBADOUR", 0xD97DC927AFE911F1ULL, char).Text();
  // OFFSET: 0x00E2C520
  // FUNCTION: fn_24103
  this->m_jobSpriteNames[326] = OBFUSCATE_ARRAY("TROUBADOUR\\TROUBADOUR_RIDING", 0x07A7D947CF7323BFULL, char).Text();
  // OFFSET: 0x00E2C600
  // FUNCTION: fn_24104
  this->m_jobSpriteNames[314] = OBFUSCATE_ARRAY("TROUVERE\\TROUVERE", 0x47B7BF55EB471557ULL, char).Text();
  // OFFSET: 0x00E2C6D0
  // FUNCTION: fn_24105
  this->m_jobSpriteNames[327] = OBFUSCATE_ARRAY("TROUVERE\\TROUVERE_RIDING", 0x8BA52B970DD531ADULL, char).Text();
  // OFFSET: 0x00E2C7B0
  // FUNCTION: fn_24106
  this->m_jobSpriteNames[305] = OBFUSCATE_ARRAY("ARCH_MAGE\\ARCH_MAGE", 0x2F2103792383718BULL, char).Text();
  // OFFSET: 0x00E2C880
  // FUNCTION: fn_24107
  this->m_jobSpriteNames[318] = OBFUSCATE_ARRAY("ARCH_MAGE\\ARCH_MAGE_RIDING", 0xCFB9671DEF4BD9E7ULL, char).Text();
  // OFFSET: 0x00E2C960
  // FUNCTION: fn_24108
  this->m_jobSpriteNames[311] = OBFUSCATE_ARRAY("ELEMETAL_MASTER\\ELEMETAL_MASTER", 0x4349ADE96FEB27E5ULL, char).Text();
  // OFFSET: 0x00E2CA30
  // FUNCTION: fn_24109
  this->m_jobSpriteNames[324] = OBFUSCATE_ARRAY("ELEMETAL_MASTER\\ELEMETAL_MASTER_RIDING", 0x999F5191852D2F6BULL, char).Text();
  // OFFSET: 0x00E2CB10
  // FUNCTION: fn_24110
  this->m_jobSpriteNames[306] = OBFUSCATE_ARRAY("CARDINAL\\CARDINAL", 0x35F59F6F3DD1C965ULL, char).Text();
  // OFFSET: 0x00E2CBE0
  // FUNCTION: fn_24111
  this->m_jobSpriteNames[319] = OBFUSCATE_ARRAY("CARDINAL\\CARDINAL_RIDING", 0xC1FD95811D1F4FA1ULL, char).Text();
  // OFFSET: 0x00E2CCC0
  // FUNCTION: fn_24112
  this->m_jobSpriteNames[312] = OBFUSCATE_ARRAY("INQUISITOR\\INQUISITOR", 0xBF0F412941076FADULL, char).Text();
  // OFFSET: 0x00E2CD90
  // FUNCTION: fn_24113
  this->m_jobSpriteNames[325] = OBFUSCATE_ARRAY("INQUISITOR\\INQUISITOR_RIDING", 0xD7BBEB2DDB295D11ULL, char).Text();
  // OFFSET: 0x00E2CE70
  // FUNCTION: fn_24114
  this->m_jobSpriteNames[309] = OBFUSCATE_ARRAY("BIOLO\\BIOLO", 0xB59BADC5B365617DULL, char).Text();
  // OFFSET: 0x00E2CF40
  // FUNCTION: fn_24115
  this->m_jobSpriteNames[322] = OBFUSCATE_ARRAY("BIOLO_RIDING\\BIOLO_RIDING", 0x8DFF0B4B67D9FDE1ULL, char).Text();
  // OFFSET: 0x00E2D020
  // FUNCTION: fn_24116
  this->m_jobSpriteNames[303] = OBFUSCATE_ARRAY("MEISTER\\MEISTER", 0x91E7A7DFA58F9B6BULL, char).Text();
  // OFFSET: 0x00E2D0E0
  // FUNCTION: fn_24117
  this->m_jobSpriteNames[316] = OBFUSCATE_ARRAY("MEISTER_RIDING\\MEISTER_RIDING", 0x77D925073D6F19B9ULL, char).Text();
  // OFFSET: 0x00E2D1C0
  // FUNCTION: fn_24118
  this->m_jobSpriteNames[329] = OBFUSCATE_ARRAY("MEISTER_MADOGEAR\\MEISTER_MADOGEAR1", 0xAFF9332FD397533FULL, char).Text();
  // OFFSET: 0x00E2D2A0
  // FUNCTION: fn_24119
  this->m_jobSpriteNames[304] = OBFUSCATE_ARRAY("SHADOW_CROSS\\SHADOW_CROSS", 0xA1DFCDAD555BB16DULL, char).Text();
  // OFFSET: 0x00E2D380
  // FUNCTION: fn_24120
  this->m_jobSpriteNames[317] = OBFUSCATE_ARRAY("SHADOW_CROSS\\SHADOW_CROSS_RIDING", 0x7DC10333F96DE3E7ULL, char).Text();
  // OFFSET: 0x00E2D450
  // FUNCTION: fn_24121
  this->m_jobSpriteNames[310] = OBFUSCATE_ARRAY("ABYSS_CHASER\\ABYSS_CHASER", 0x194F8339AF753FADULL, char).Text();
  // OFFSET: 0x00E2D530
  // FUNCTION: fn_24122
  this->m_jobSpriteNames[323] = OBFUSCATE_ARRAY("ABYSS_CHASER\\ABYSS_CHASER_RIDING", 0x51372B6F4BA14B23ULL, char).Text();
  // OFFSET: 0x00E2D600
  // FUNCTION: fn_24123
  this->m_jobSpriteNames[302] = OBFUSCATE_ARRAY("DRAGON_KNIGHT\\DRAGON_KNIGHT", 0xE9FBAB53D5A1BB17ULL, char).Text();
  // OFFSET: 0x00E2D6E0
  // FUNCTION: fn_24124
  this->m_jobSpriteNames[315] = OBFUSCATE_ARRAY("DRAGON_KNIGHT_RIDING\\DRAGON_KNIGHT_RIDING", 0x1F79132B518FD389ULL, char).Text();
  // OFFSET: 0x00E2D7C0
  // FUNCTION: fn_24125
  this->m_jobSpriteNames[330] = OBFUSCATE_ARRAY("DRAGON_KNIGHT_CHICKEN\\DRAGON_KNIGHT_CHICKEN", 0xB70319D3A78D39CDULL, char).Text();
  // OFFSET: 0x00E2D8A0
  // FUNCTION: fn_24126
  this->m_jobSpriteNames[308] = OBFUSCATE_ARRAY("IMPERIAL_GUARD\\IMPERIAL_GUARD", 0xA5C5D1A3B9457B53ULL, char).Text();
  // OFFSET: 0x00E2D980
  // FUNCTION: fn_24127
  this->m_jobSpriteNames[321] = OBFUSCATE_ARRAY("IMPERIAL_GUARD_RIDING\\IMPERIAL_GUARD_RIDING", 0x8F61434F0F79DDD7ULL, char).Text();
  // OFFSET: 0x00E2DA60
  // FUNCTION: fn_24128
  this->m_jobSpriteNames[JT_IMPERIAL_GUARD_CHICKEN_SPRITE] = OBFUSCATE_ARRAY("IMPERIAL_GUARD_CHICKEN\\IMPERIAL_GUARD_CHICKEN", 0x4B670715D543C1C3ULL, char).Text();
  // OFFSET: 0x00E2DB50
  // FUNCTION: fn_24129
  this->m_jobSpriteNames[352] = OBFUSCATE_ARRAY("SKY_EMPEROR\\SKY_EMPEROR", 0x61F59D5D41E76519ULL, char).Text();
  // OFFSET: 0x00E2DC20
  // FUNCTION: fn_24130
  this->m_jobSpriteNames[366] = OBFUSCATE_ARRAY("SKY_EMPEROR\\SKY_EMPEROR", 0x4B1D078937DB892BULL, char).Text();
  // OFFSET: 0x00E2DCF0
  // FUNCTION: fn_24131
  this->m_jobSpriteNames[359] = OBFUSCATE_ARRAY("SKY_EMPEROR\\SKY_EMPEROR_RIDING", 0x7155E5EF0DFB0D03ULL, char).Text();
  // OFFSET: 0x00E2DDD0
  // FUNCTION: fn_24132
  this->m_jobSpriteNames[353] = OBFUSCATE_ARRAY("SOUL_ASCETIC\\SOUL_ASCETIC", 0xD51953E763B94747ULL, char).Text();
  // OFFSET: 0x00E2DEB0
  // FUNCTION: fn_24133
  this->m_jobSpriteNames[360] = OBFUSCATE_ARRAY("SOUL_ASCETIC\\SOUL_ASCETIC_RIDING", 0x17FB0F6BFF3BE93FULL, char).Text();
  // OFFSET: 0x00E2DF80
  // FUNCTION: fn_24134
  this->m_jobSpriteNames[354] = OBFUSCATE_ARRAY("SHINKIRO\\SHINKIRO", 0x91DF1F5D3B014D45ULL, char).Text();
  // OFFSET: 0x00E2E050
  // FUNCTION: fn_24135
  this->m_jobSpriteNames[361] = OBFUSCATE_ARRAY("SHINKIRO\\SHINKIRO_RIDING", 0x2529F16B0375530DULL, char).Text();
  // OFFSET: 0x00E2E130
  // FUNCTION: fn_24136
  this->m_jobSpriteNames[355] = OBFUSCATE_ARRAY("SHIRANUI\\SHIRANUI", 0x2F371DDDADDD53CFULL, char).Text();
  // OFFSET: 0x00E2E200
  // FUNCTION: fn_24137
  this->m_jobSpriteNames[362] = OBFUSCATE_ARRAY("SHIRANUI\\SHIRANUI_RIDING", 0x0D7FA94DD32361A9ULL, char).Text();
  // OFFSET: 0x00E2E2E0
  // FUNCTION: fn_24138
  this->m_jobSpriteNames[356] = OBFUSCATE_ARRAY("NIGHT_WATCH\\NIGHT_WATCH", 0x3BBB5F0F8F216F31ULL, char).Text();
  // OFFSET: 0x00E2E3B0
  // FUNCTION: fn_24139
  this->m_jobSpriteNames[363] = OBFUSCATE_ARRAY("NIGHT_WATCH\\NIGHT_WATCH_RIDING", 0x2F3D75DFCF678FF3ULL, char).Text();
  // OFFSET: 0x00E2E490
  // FUNCTION: fn_24140
  this->m_jobSpriteNames[357] = OBFUSCATE_ARRAY("HYPER_NOVICE\\HYPER_NOVICE", 0xED730315539785C7ULL, char).Text();
  // OFFSET: 0x00E2E570
  // FUNCTION: fn_24141
  this->m_jobSpriteNames[364] = OBFUSCATE_ARRAY("HYPER_NOVICE\\HYPER_NOVICE_RIDING", 0x6F9D21B96D71C1FFULL, char).Text();
  // OFFSET: 0x00E2E640
  // FUNCTION: fn_24142
  this->m_jobSpriteNames[358] = OBFUSCATE_ARRAY("SPIRIT_HANDLER\\SPIRIT_HANDLER", 0x39E7F13755252F8FULL, char).Text();
  // OFFSET: 0x00E2E720
  // FUNCTION: fn_24143
  this->m_jobSpriteNames[365] = OBFUSCATE_ARRAY("SPIRIT_HANDLER\\SPIRIT_HANDLER_RIDING", 0xCBD7DDAFDF87F549ULL, char).Text();
  // OFFSET: 0x00E2E800
  // FUNCTION: fn_24144
  this->m_jobSpriteNames[401] = OBFUSCATE_ARRAY("DRUID\\DRUID", 0xEB074B7FBDA3BFD5ULL, char).Text();
  // OFFSET: 0x00E2E8D0
  // FUNCTION: fn_24145
  this->m_jobSpriteNames[402] = OBFUSCATE_ARRAY("DRUID\\DRUID", 0x3D075BD5256F9B6FULL, char).Text();
  // OFFSET: 0x00E2E9A0
  // FUNCTION: fn_24146
  this->m_jobSpriteNames[403] = OBFUSCATE_ARRAY("KARNOS\\KARNOS", 0x251761D7370BA5C3ULL, char).Text();
  // OFFSET: 0x00E2EA70
  // FUNCTION: fn_24147
  this->m_jobSpriteNames[404] = OBFUSCATE_ARRAY("KARNOS\\KARNOS", 0x03014749B127914FULL, char).Text();
  // OFFSET: 0x00E2EB40
  // FUNCTION: fn_24148
  *(&*(this->m_jobSpriteNames.begin() + 405)) = OBFUSCATE_ARRAY("ALITEA\\ALITEA", 0x85FB93CF2F494179ULL, char).Text();
}
