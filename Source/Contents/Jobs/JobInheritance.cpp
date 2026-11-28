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
  const auto value = static_cast<unsigned>(job);
  return value - JT_DRAGON_KNIGHT <= unsigned(JT_FOURTH_JOB_END - JT_DRAGON_KNIGHT) ||
    value - JT_SKY_EMPEROR <= unsigned(JT_UPPER_EXTENDED_JOB2_END - 1 - JT_SKY_EMPEROR) || job == JT_ALITEA || job == JT_ALITEA_RIDING;
}

// OFFSET: 0x00DFA600
// FUNCTION: fn_23576
bool CSession::IsNpcJob(int job) const {
  if ((job >= JT_WARPNPC && job < JT_MON_BEGIN) || static_cast<unsigned>(job - JT_4_TOWER_14) <= unsigned(JT_NPC_END - JT_4_TOWER_14)) {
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
bool IsNavigationActive() {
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
  case JT_NOVICE:
  case JT_MAGICIAN:
  case JT_ARCHER:
  case JT_WIZARD:
  case JT_HUNTER:
  case JT_SAGE:
  case JT_BARD:
  case JT_DANCER:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_MAGICIAN_H:
  case JT_ARCHER_H:
  case JT_WIZARD_H:
  case JT_HUNTER_H:
  case JT_SAGE_H:
  case JT_BARD_H:
  case JT_DANCER_H:
  case JT_NOVICE_B:
  case JT_MAGICIAN_B:
  case JT_ARCHER_B:
  case JT_WIZARD_B:
  case JT_HUNTER_B:
  case JT_SAGE_B:
  case JT_BARD_B:
  case JT_DANCER_B:
  case JT_SUPERNOVICE_B:
  case JT_WARLOCK:
  case JT_RANGER:
  case JT_WARLOCK_H:
  case JT_RANGER_H:
  case JT_SORCERER:
  case JT_MINSTREL:
  case JT_WANDERER:
  case JT_SORCERER_H:
  case JT_MINSTREL_H:
  case JT_WANDERER_H:
  case JT_WARLOCK_B:
  case JT_RANGER_B:
  case JT_SORCERER_B:
  case JT_MINSTREL_B:
  case JT_WANDERER_B:
  case JT_SUPERNOVICE2:
  case JT_SUPERNOVICE2_B:
  case JT_ARCH_MAGE:
  case JT_WINDHAWK:
  case JT_ELEMENTAL_MASTER:
  case JT_TROUBADOUR:
  case JT_TROUVERE:
  case JT_HYPER_NOVICE:
    if (shield == SHIELD_GUARD) {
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
  case JT_ACOLYTE:
  case JT_MERCHANT:
  case JT_THIEF:
  case JT_PRIEST:
  case JT_BLACKSMITH:
  case JT_ASSASSIN:
  case JT_ROGUE:
  case JT_ALCHEMIST:
  case JT_ACOLYTE_H:
  case JT_MERCHANT_H:
  case JT_THIEF_H:
  case JT_PRIEST_H:
  case JT_BLACKSMITH_H:
  case JT_ASSASSIN_H:
  case JT_ROGUE_H:
  case JT_ALCHEMIST_H:
  case JT_ACOLYTE_B:
  case JT_MERCHANT_B:
  case JT_THIEF_B:
  case JT_PRIEST_B:
  case JT_BLACKSMITH_B:
  case JT_ASSASSIN_B:
  case JT_ROGUE_B:
  case JT_ALCHEMIST_B:
  case JT_ARCHBISHOP:
  case JT_MECHANIC:
  case JT_GUILLOTINE_CROSS:
  case JT_ARCHBISHOP_H:
  case JT_MECHANIC_H:
  case JT_GUILLOTINE_CROSS_H:
  case JT_GENETIC:
  case JT_SHADOW_CHASER:
  case JT_GENETIC_H:
  case JT_SHADOW_CHASER_H:
  case JT_ARCHBISHOP_B:
  case JT_MECHANIC_B:
  case JT_GUILLOTINE_CROSS_B:
  case JT_GENETIC_B:
  case JT_SHADOW_CHASER_B:
  case JT_MEISTER:
  case JT_SHADOW_CROSS:
  case JT_CARDINAL:
  case JT_BIOLO:
  case JT_ABYSS_CHASER:
    switch (shield) {
    case SHIELD_GUARD:
    case SHIELD_BUCKLER:
      return true;
    }
    return false;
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
  case JT_MAGICIAN:
  case JT_WIZARD:
  case JT_MAGICIAN_H:
  case JT_WIZARD_H:
  case JT_MAGICIAN_B:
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
  case JT_ARCHER:
  case JT_HUNTER:
  case JT_ARCHER_H:
  case JT_HUNTER_H:
  case JT_ARCHER_B:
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
  case JT_THIEF:
  case JT_ROGUE:
  case JT_THIEF_H:
  case JT_ROGUE_H:
  case JT_THIEF_B:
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

// OFFSET: 0x00DFBCE0
// FUNCTION: fn_23587
__declspec(noinline) int CSession::IsPlayerJob(int job) const {
  const auto value = static_cast<unsigned>(job);
  return value - JT_NOVICE_H <= unsigned(JT_MER_BEGIN - 1 - JT_NOVICE_H) || value <= unsigned(JT_SUMMER2);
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

// INLINED
static const std::string SexNameOf(int sex) {
  return g_session.GetSexName(sex);
}

// OFFSET: 0x00BAD420
// FUNCTION: fn_19759
std::string EquipmentResourceMgr::GetWeaponResourceName(int type, int job, int sex, int weapon, int weaponItem, int costume) {
  std::string result("");
  std::string jobName("");
  std::string sexName("");
  std::string weaponName("");

  const int spriteJob = g_session.GetSpriteJob(job > JT_MAX_BASIC ? job + 3950 : job, costume, true);
  jobName = g_session.m_jobSpriteNames[spriteJob];
  sexName = SexNameOf(sex);

  if (weaponItem == -1) {
    weaponName = static_cast<const std::string&>(g_session.GetWeaponName(weapon));
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob)) +
      static_cast<const std::string&>(FormatOwnedString("\\%s_%s%s.%s", jobName.c_str(), sexName.c_str(), weaponName.c_str(), g_equipmentResourceExtensions[type]));
  } else {
    const char* const className = g_session.GetWeaponClassName(weaponItem);
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob + 3950)) +
      static_cast<const std::string&>(FormatOwnedString("\\%s_%s%s.%s", jobName.c_str(), sexName.c_str(), className, g_equipmentResourceExtensions[type]));
  }

  return result;
}

// OFFSET: 0x00BACEE0
// FUNCTION: fn_19758
std::string EquipmentResourceMgr::GetWeaponEffectResourceName(int type, int job, int sex, int weapon, int weaponItem, int effect, int costume) {
  std::string result("");
  std::string jobName("");
  std::string sexName("");
  std::string weaponName("");
  const char* const effects[] = {"_검광", "_발광"};

  const int spriteJob = g_session.GetSpriteJob(job > JT_MAX_BASIC ? job + 3950 : job, costume, true);
  jobName = g_session.m_jobSpriteNames[spriteJob];
  sexName = SexNameOf(sex);
  weaponName = static_cast<const std::string&>(g_session.GetWeaponName(weapon));

  const char* const suffix = effects[effect];
  if (weaponItem == -1) {
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob)) +
      static_cast<const std::string&>(FormatOwnedString("\\%s_%s%s%s.%s", jobName.c_str(), sexName.c_str(), weaponName.c_str(), suffix, g_equipmentResourceExtensions[type]));
  } else {
    const char* const className = g_session.GetWeaponClassName(weaponItem);
    result = static_cast<const std::string&>(this->GetBodyRacePrefix(spriteJob)) +
      static_cast<const std::string&>(FormatOwnedString("\\%s_%s%s%s.%s", jobName.c_str(), sexName.c_str(), className, suffix, g_equipmentResourceExtensions[type]));
  }

  return result;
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

  if (weapon > 2100 && weapon < 2200 || static_cast<unsigned>(weapon - 28901) <= 0x61 || static_cast<unsigned>(weapon - 460000) <= 0x270F) {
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

  if (main >= 1100 && main < 1150 || main >= 13400 && main < 13500 || static_cast<unsigned>(main - 500000) <= 0x270F) {
    result = W_1HSWORD;

    if (sub >= 1100 && sub < 1150 || sub >= 13400 && sub < 13500 || static_cast<unsigned>(sub - 500000) <= 0x270F) {
      return W_DOUBLE_SS;
    } else if (sub >= 1200 && sub < 1250 || sub >= 13000 && sub < 13100 || sub >= 28700 && sub < 28900 ||
      static_cast<unsigned>(sub - 510000) <= 0x270F) {
      return W_DOUBLE_DS;
    } else if (sub >= 1300 && sub < 1350 || static_cast<unsigned>(sub - 520000) <= 0x270F) {
      return W_DOUBLE_SA;
    }
  } else if (main >= 1200 && main < 1250 || main >= 13000 && main < 13100 || main >= 28700 && main < 28900 ||
    static_cast<unsigned>(main - 510000) <= 0x270F) {
    result = W_DAGGER;

    if (sub >= 1100 && sub < 1150 || sub >= 13400 && sub < 13500 || static_cast<unsigned>(sub - 500000) <= 0x270F) {
      return W_DOUBLE_DS;
    } else if (sub >= 1200 && sub < 1250 || sub >= 13000 && sub < 13100 || sub >= 28700 && sub < 28900 ||
      static_cast<unsigned>(sub - 510000) <= 0x270F) {
      return W_DOUBLE_DD;
    } else if (sub >= 1300 && sub < 1350 || static_cast<unsigned>(sub - 520000) <= 0x270F) {
      return W_DOUBLE_DA;
    }
  } else if (main >= 1300 && main < 1350 || static_cast<unsigned>(main - 520000) <= 0x270F) {
    result = W_1HAXE;

    if (sub >= 1300 && sub < 1350 || static_cast<unsigned>(sub - 520000) <= 0x270F) {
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
  if (this->m_pairValues[0] != -1) {
    value = this->m_pairValues[0];
  }
  if (this->m_pairValues[1] != -1) {
    value = this->m_pairValues[1];
  }
  if (this->m_pairValues[2] != -1) {
    value = this->m_pairValues[2];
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
__declspec(noinline) bool CSession::IsSuperNoviceJob(int job) const {
  if (job == JT_SUPERNOVICE || job == JT_SUPERNOVICE_B || job == JT_PORING_SNOVICE || job == JT_PORING_SNOVICE_B) {
    return true;
  }
  return false;
}

// OFFSET: 0x00E1E080
// FUNCTION: fn_23893
bool CSession::IsSuperNoviceClass(int job) const {
  if (job == JT_SUPERNOVICE || job == JT_SUPERNOVICE_B || job == JT_PORING_SNOVICE || job == JT_PORING_SNOVICE_B || job == JT_SUPERNOVICE2 ||
      job == JT_SUPERNOVICE2_B || job == JT_PORING_SNOVICE2 || job == JT_PORING_SNOVICE2_B || job == JT_HYPER_NOVICE || job == JT_HYPER_NOVICE_RIDING) {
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
          target->render.accountId, effectId, target->render.position, 0, -1, 0, 0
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
__declspec(noinline) bool CSession::IsSuperNovice2Job(int job) const {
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

namespace EquipmentProperties {
class CEquipmentProperties;

class CEquipment {
public:
  virtual ~CEquipment();
  virtual void Load(bool force) = 0;
  virtual void Clear();
  virtual int GetType() = 0;
  virtual int GetValue(const int& key);
  int& GetId();

  /* 0004 */ int m_id;
  /* 0008 */ void* m_info;
  /* 000C */ EquipmentPropertyStore m_properties;
  /* 0034 */ bool m_pretend;
};

class CEquipmentAttachable : public CEquipment {
public:
  void Load(bool force) override;
  int GetType() override;
  CEquipment* GetOwner();

  /* 0038 */ int m_slotIndex;
  /* 003C */ CEquipment* m_owner;
};

class CEquipmentWearable : public CEquipment {
public:
  void Load(bool force) override;
  void Clear() override;
  int GetType() override;
  std::vector<CEquipmentAttachable>& GetAttachables();
  bool IsActive();

  /* 0038 */ bool m_active;
  /* 003C */ int m_type;
  /* 0040 */ int equippedItemIndex;
  /* 0044 */ std::vector<CEquipmentAttachable> m_attachables;
  /* 0050 */ std::list<CEquipmentProperties*> m_children;
};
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
        ITEM_INFO& item = items[slot];
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", item.DisplayName(0).c_str(), message).c_str()),
          0xFF, 7, 0, 0);
        item.identity[3] = 0;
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
  const vector3d& position = source != nullptr ? source->render.position : vector3d{0.0f, 0.0f, 0.0f};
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
          effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<std::intptr_t>(&target->render.position), 0, 0, 0, 0);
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

// OFFSET: 0x00E2F9F0
// FUNCTION: fn_24162
int CSession::GetMaxBaseLevel(int job) const {
  if (g_session.IsTreeGroupThree(job) == true) {
    return g_session.m_maxBaseLevel4th;
  }
  if (g_session.IsTreeGroupTwo(job)) {
    return g_session.m_maxLevel;
  }
  if (g_session.IsSuperNovice2Job(job)) {
    return g_session.m_maxBaseLevelExtend2;
  }
  if (g_session.IsExpandedJob(job)) {
    return g_session.m_maxBaseLevelUpperJob;
  }
  return g_session.IsDoramJob(job) == true ? g_session.m_maxBaseLevelDoram
                                           : g_session.m_maxBaseLevel;
}

// OFFSET: 0x00E2FA80
// FUNCTION: fn_24163
int CSession::GetMaxJobLevel(int job) const {
  if (g_session.IsSuperNoviceJob(job)) {
    return g_session.m_maxJobLevelSuperNovice;
  }
  if ((job >= JT_KNIGHT_H && job < JT_NOVICE_B) || job == JT_GUNSLINGER || job == JT_NINJA || job == JT_GUNSLINGER_B || job == JT_NINJA_B ||
      job == JT_DRUID || job == JT_DRUID_B) {
    return g_session.m_maxJobLevel2nd;
  }
  if (job == JT_NOVICE || job == JT_NOVICE_B || job == JT_NOVICE_H) {
    return g_session.m_maxJobLevelNovice;
  }
  if (g_session.IsTreeGroupThree(job) == true) {
    return g_session.m_maxJobLevel4th;
  }
  if (g_session.IsTreeGroupTwo(job)) {
    return g_session.m_maxJobLevel3rd;
  }
  if (!g_session.IsExpandedJob(job)) {
    if (g_session.IsDoramJob(job) == true) {
      return g_session.m_maxJobLevelDoram;
    }
    if (!g_session.IsSuperNovice2Job(job)) {
      return g_session.m_maxJobLevelBase;
    }
  }
  return g_session.m_maxJobLevelUpperJob;
}

// OFFSET: 0x00E1E690
// FUNCTION: fn_23895
void CSession::PlaySkillEffect(int skillId, int level, CGameActor* source, CGameActor* target) {
  if (source == nullptr || target == nullptr) {
    return;
  }

  if (this->PlaySkillTargetEffect(skillId, level, source, target) == true) {
    return;
  }

  CRagEffect* effect;

  switch (skillId) {
  case KN_PIERCE:
    effect = source->LaunchEffect(EF_PIERCESELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, level, 0, 0, 0, 0);
      vector3d position = source->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case WZ_JUPITEL:
    effect = source->LaunchEffect(EF_YUFITEL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case WZ_EARTHSPIKE:
    effect = target->LaunchEffect(EF_EARTHSPIKE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case WZ_WATERBALL:
    effect = source->LaunchEffect(EF_WATERBALL2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case KN_SPEARBOOMERANG:
    effect = source->LaunchEffect(EF_SPEARBMR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    effect = source->LaunchEffect(EF_SPEARBMRSELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = source->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case KN_BOWLINGBASH:
    effect = source->LaunchEffect(EF_BOWLINGSELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = source->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case KN_BRANDISHSPEAR:
    effect = target->LaunchEffect(EF_BRANDISHSPEAR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case KN_SPEARSTAB:
    effect = source->LaunchEffect(EF_SPEARSTABSELF, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case AS_GRIMTOOTH:
    effect = source->LaunchEffect(EF_GRIMTOOTH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case AS_SONICBLOW:
    effect = source->LaunchEffect(EF_SONICBLOW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    effect = source->LaunchEffect(EF_SONICBLOW2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = source->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case PR_TURNUNDEAD:
    effect = source->LaunchEffect(EF_TURNUNDEAD, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case MG_FIREBALL:
    effect = source->LaunchEffect(EF_FIREBALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case MG_FROSTDIVER:
    effect = source->LaunchEffect(EF_FROSTDIVER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case AC_SHOWER: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    mode->SpawnArrowEffectToPosition(&source->render.position, &target->render.position, 18.0f);
    int column;
    int row;
    mode->WorldCell(target->render.position.x, target->render.position.z, column, row);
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
      mode->SpawnArrowEffectToPosition(&source->render.position, &position, 18.0f);
    }
    break;
  }
  case MG_COLDBOLT:
    effect = target->LaunchEffect(EF_ICEARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, level, 0, 0, 0, 0);
    }
    break;
  case MG_FIREBOLT:
    effect = target->LaunchEffect(EF_FIREARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, level, 0, 0, 0, 0);
    }
    break;
  case MG_LIGHTNINGBOLT:
    effect = target->LaunchEffect(EF_LIGHTBOLT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, level, 0, 0, 0, 0);
    }
    break;
  case MG_THUNDERSTORM:
    target->LaunchEffect(EF_THUNDERSTORM, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case MC_CARTREVOLUTION:
    source->LaunchEffect(EF_CARTREVOLUTION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case NPC_RANGEATTACK:
    effect = source->LaunchEffect(EF_SPEARBMR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case CR_GRANDCROSS:
    source->LaunchEffect(EF_GRANDCROSS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case CR_SHIELDCHARGE:
    target->LaunchEffect(EF_SHIELDCHARGE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case CR_SHIELDBOOMERANG:
    effect = source->LaunchEffect(EF_SHIELDBOOMERANG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case RG_BACKSTAP:
    effect = source->LaunchEffect(EF_BACKSTAP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = source->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case MO_TRIPLEATTACK:
    effect = source->LaunchEffect(EF_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case MO_FINGEROFFENSIVE:
    effect = source->LaunchEffect(EF_TANJI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, level, 0, 0, 0, 0);
    }
    break;
  case MO_INVESTIGATE:
    effect = source->LaunchEffect(EF_TEIHIT2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    effect = source->LaunchEffect(EF_CHIMTO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case CR_ACIDDEMONSTRATION: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    vector3d position = target->render.position;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case NJ_HUUJIN:
    effect = source->LaunchEffect(EF_STIN4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = vector3d{0.0f, static_cast<float>(target->render.accountId), 0.0f};
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, level, 0, 0, 0, 0);
    }
    break;
  case NJ_KAMAITACHI:
    effect = source->LaunchEffect(EF_STIN5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case GS_DUST:
    target->LaunchEffect(EF_BASH3D5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case GS_FULLBUSTER:
    effect = source->LaunchEffect(EF_M02, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case CG_ARROWVULCAN:
    effect = source->LaunchEffect(EF_TRIPLEATTACK3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_QUAKEBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case SL_STIN:
    effect = source->LaunchEffect(EF_STIN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_QUAKEBODY3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case SL_STUN:
    effect = source->LaunchEffect(EF_STIN3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_HITLINE4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case SL_SMA:
    target->LaunchEffect(EF_4WAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    effect = source->LaunchEffect(EF_STIN2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = vector3d{0.0f, static_cast<float>(target->render.accountId), 0.0f};
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_HITLINE6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    target->LaunchEffect(EF_HITTEXTURE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = source->render.position;
      first->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    if (second) {
      vector3d position = source->render.position;
      second->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    g_soundMgr->PlayWave("effect\\LG_CANNONSPEAR.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    effect = source->LaunchEffect(EF_CHEMICAL2DASH2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
    g_effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_CROSSRIPPERSLASHER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    } else {
      g_effectMgr->Spawn(target->render.accountId, EF_NEW_CROSSRIPPERSLASHER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
    effect = source->LaunchEffect(EF_STIN6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = vector3d{0.0f, static_cast<float>(target->render.accountId), 0.0f};
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_QUAKEBODY3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  }
  case GC_DARKILLUSION:
    source->LaunchEffect(EF_JUMPKICK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    effect = source->LaunchEffect(EF_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_QUAKEBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case GC_CROSSIMPACT:
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_CROSSIMPACT, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effect = source->LaunchEffect(EF_NEW_CROSSIMPACT_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case RA_WUGBITE:
    g_soundMgr->PlayWave("wug_bite.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case RA_WUGSTRIKE:
    g_soundMgr->PlayWave("wug_strike.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case RA_AIMEDBOLT: {
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_AIMEDBOLT_END, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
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
    g_effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  }
  case NPC_ARROWSTORM:
  case RA_ARROWSTORM: {
    if (source == target) {
      return;
    }
    g_soundMgr->PlayWave("arrowstorm.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    const int effectId = g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) ? 0x5B1 : 0x50D;
    g_effectMgr->Spawn(target->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    vector3d position{0.0f, 0.0f, 0.0f};
    const int arrowEffectId = effectId + 1;
    for (int delay = 600; delay < 1200; delay += 200) {
      CEffect* arrow = g_effectMgr->Spawn(target->render.accountId, arrowEffectId, position, 0, -1, 0, 0);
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
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_CHAINLIGHTNING_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  case RK_SONICWAVE:
    g_soundMgr->PlayWave("effect\\기공포.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effect = source->LaunchEffect(EF_HEAL_N, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    effect = source->LaunchEffect(EF_NEW_SONICWAVE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case AB_DUPLELIGHT_MELEE:
  case AB_DUPLELIGHT_MAGIC:
    effect = source->LaunchEffect(EF_TANJI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, 3, 0, 0, 0, 0);
    }
    break;
  case AB_JUDEX:
    g_soundMgr->PlayWave("effect\\AB_judex.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    g_effectMgr->Spawn(source->render.accountId, EF_NEW_JUDEX_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(source->render.accountId, EF_NEW_JUDEX_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_JUDEX_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_JUDEX_TARGET_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    for (int count = 0; count < 12; ++count) {
      vector3d spot = target->render.position;
      const float radius = static_cast<float>(std::max(std::rand() % 15, 2));
      matrix rotation;
      rotation.MakeYRotation(static_cast<float>(std::max(std::rand() % 36, 0)) * 10.0f);
      spot.x = rotation.values[0] * radius + rotation.values[3] * 0.0f + rotation.values[6] * 0.0f + rotation.values[9] + spot.x;
      spot.y = rotation.values[1] * radius + rotation.values[4] * 0.0f + rotation.values[7] * 0.0f + rotation.values[10] + spot.y;
      spot.z = rotation.values[2] * radius + rotation.values[5] * 0.0f + rotation.values[8] * 0.0f + rotation.values[11] + spot.z;
      const int delay = std::max(0, std::rand() % 10) * 50;
      CEffect* spawned = g_effectMgr->Spawn(0, EF_NEW_JUDEX_LIGHT, spot, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(delay);
      }
      spawned = g_effectMgr->Spawn(0, EF_NEW_JUDEX_LIGHT_BOTTOM, spot, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(delay);
      }
    }
    break;
  case AB_ADORAMUS:
    g_soundMgr->PlayWave("effect\\AB_adoramus.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(
        target->render.accountId, EF_MINEFFECT_ADORAMUS, target->render.position, target->render.accountId, level, 0, 0
      );
      g_effectMgr->Spawn(
        target->render.accountId, EF_MINEFFECT_ADORAMUS_BOTTOM, target->render.position, target->render.accountId, level, 0, 0
      );
    } else {
      g_effectMgr->Spawn(
        target->render.accountId, EF_NEW_ADORAMUS, target->render.position, target->render.accountId, level, 0, 0
      );
      g_effectMgr->Spawn(
        target->render.accountId, EF_NEW_ADORAMUS_BOTTOM, target->render.position, target->render.accountId, level, 0, 0
      );
    }
    break;
  case WL_CRIMSONROCK:
    g_soundMgr->PlayWave(
      "crimson_r.wav", target->render.position.x - source->render.position.x, 0.0f, target->render.position.z - source->render.position.z, 250, 40,
      1.0f, 0
    );
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(
        target->render.accountId, EF_MINEFFECT_CRIMSONROCK, target->render.position, target->render.accountId, level, 0, 0
      );
      g_effectMgr->Spawn(
        target->render.accountId, EF_MINEFFECT_CRIMSONROCK_BOTTOM, target->render.position, target->render.accountId, level, 0, 0
      );
    } else {
      g_effectMgr->Spawn(
        target->render.accountId, EF_NEW_CRIMSONROCK, target->render.position, target->render.accountId, level, 0, 0
      );
      g_effectMgr->Spawn(
        target->render.accountId, EF_NEW_CRIMSONROCK_BOTTOM, target->render.position, target->render.accountId, level, 0, 0
      );
    }
    break;
  case WL_HELLINFERNO:
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_HELLINFERNO, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_HELLINFERNO_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    for (int index = 0; index < 4; ++index) {
      matrix rotation;
      rotation.MakeYRotation((static_cast<float>(index) * 90.0f + 45.0f) / 180.0f * 3.141592f);
      vector3d spot;
      spot.x = rotation.values[0] * 15.0f + rotation.values[3] * 0.0f + rotation.values[6] * 0.0f + rotation.values[9] + target->render.position.x;
      spot.y = rotation.values[1] * 15.0f + rotation.values[4] * 0.0f + rotation.values[7] * 0.0f + rotation.values[10] + target->render.position.y;
      spot.z = rotation.values[2] * 15.0f + rotation.values[5] * 0.0f + rotation.values[8] * 0.0f + rotation.values[11] + target->render.position.z;
      g_effectMgr->Spawn(0, EF_NEW_HELLINFERNO_SUB, spot, 0, -1, 0, 0);
      g_effectMgr->Spawn(0, EF_NEW_HELLINFERNO_SUB_BOTTOM, spot, 0, -1, 0, 0);
    }
    break;
  case NC_BOOSTKNUCKLE:
    g_soundMgr->PlayWave("effect\\맹호경파산.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effect = source->LaunchEffect(EF_FIREBALL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case WM_METALICSOUND:
    effect = source->LaunchEffect(EF_NEW_METALLICSOUND_LINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
      g_soundMgr->PlayWave("effect\\metalic.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      spawned = g_effectMgr->Spawn(source->render.accountId, effectId + 0x86, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_BANISHINGPOINT_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_BANISHINGPOINT_TARGET_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    } else {
      spawned = g_effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_BANISHINGPOINT_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_BANISHINGPOINT_TARGET_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
    if (spawned) {
      spawned->SetDelay(duration);
    }
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_BANISHINGPOINT_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      g_effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_BANISHINGPOINT_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    } else {
      g_effectMgr->Spawn(source->render.accountId, EF_NEW_BANISHINGPOINT_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      g_effectMgr->Spawn(source->render.accountId, EF_NEW_BANISHINGPOINT_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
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
      if (!g_effectMgr->Find(source->render.accountId, EF_MINEFFECT_CANNON_SPEAR_BOTTOM)) {
        g_effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_CANNON_SPEAR_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        const int duration = static_cast<int>(source->render.speed * 100.0f + 100.0f);
        CEffect* spawned = g_effectMgr->Spawn(source->render.accountId, effectId + 0x6F, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
      }
    } else {
      if (!g_effectMgr->Find(source->render.accountId, EF_NEW_CANNON_SPEAR_BOTTOM)) {
        g_effectMgr->Spawn(source->render.accountId, EF_NEW_CANNON_SPEAR_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        const int duration = static_cast<int>(source->render.speed * 100.0f + 100.0f);
        CEffect* spawned = g_effectMgr->Spawn(source->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (spawned) {
          spawned->SetDelay(duration);
        }
      }
    }
    effect = source->LaunchEffect(EF_NEW_TRIPLEATTACK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    g_soundMgr->PlayWave("effect\\LG_CANNONSPEAR.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  }
  case SR_GATEOFHELL:
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_GATEOFHELL_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    effect = source->LaunchEffect(EF_NEW_GATEOFHELL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    g_soundMgr->PlayWave("effect\\SR_GATEOFHELL.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case SR_ASSIMILATEPOWER:
    source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\흡기.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case SR_KNUCKLEARROW:
    source->LaunchEffect(EF_JUMPKICK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    effect = source->LaunchEffect(EF_CHEMICAL3S, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_QUAKEBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\SR_KNUCKLEARROW.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case WM_GREAT_ECHO:
    effect = source->LaunchEffect(EF_CHEMICAL_V3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    target->LaunchEffect(EF_SPINEDBODY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\LG_EARTHDRIVE.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case LG_EARTHDRIVE:
    g_soundMgr->PlayWave("effect\\LG_EARTHDRIVE.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case WM_SOUND_OF_DESTRUCTION:
    effect = target->LaunchEffect(EF_RG_COIN6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_4WAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\metalic.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case WM_REVERBERATION:
    target->LaunchEffect(EF_NEW_REVERBERATION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    target->LaunchEffect(EF_NEW_REVERBERATION_NOTE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\REVERBERATION.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case NPC_FATALMENACE:
  case SC_STARTMARK: {
    g_effectMgr->Spawn(source->render.accountId, EF_NEW_FATAL_MENACE_CAST, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(source->render.accountId, EF_NEW_FATAL_MENACE_CAST_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    const int duration = static_cast<int>(source->render.speed * 100.0f + 150.0f);
    CEffect* spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_FATAL_MENACE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    if (spawned) {
      spawned->SetDelay(duration);
    }
    spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_FATAL_MENACE_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    if (spawned) {
      spawned->SetDelay(duration);
    }
    break;
  }
  case SC_TRIANGLESHOT: {
    const int duration = static_cast<int>(source->render.speed * 100.0f + 100.0f);
    CEffect* spawned;
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_TRIANGLESHOT, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_MINEFFECT_TRIANGLESHOT_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    } else {
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_TRIANGLESHOT, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      if (spawned) {
        spawned->SetDelay(duration);
      }
      spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_TRIANGLESHOT_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
    if (spawned) {
      spawned->SetDelay(duration);
    }
    spawned = g_effectMgr->Spawn(
      0, EF_NEW_TRIANGLESHOT_ARROW, source->render.position, target->render.accountId, -1, 0, 0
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
    g_effectMgr->Spawn(source->render.accountId, EF_NEW_VULCANARM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(source->render.accountId, EF_NEW_VULCANARM_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    CEffect* spawned = g_effectMgr->Spawn(target->render.accountId, EF_NEW_VULCANARM_SHOTHOLE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    if (spawned) {
      spawned->SetAngle(static_cast<float>(std::max(std::rand() % 36, 0)) * 10.0f);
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
      if (g_effectMgr->Find(source->render.accountId, EF_MINEFFECT_AXETORNADO)) {
        return;
      }
      g_effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_AXETORNADO, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      g_effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_AXETORNADO_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    } else {
      if (g_effectMgr->Find(source->render.accountId, EF_NEW_AXETORNADO)) {
        return;
      }
      g_effectMgr->Spawn(source->render.accountId, EF_NEW_AXETORNADO, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      g_effectMgr->Spawn(source->render.accountId, EF_NEW_AXETORNADO_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
    return;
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
    g_effectMgr->Spawn(target->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_POWERSWING_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    break;
  }
  case NC_AXEBOOMERANG:
    g_effectMgr->Spawn(
      source->render.accountId, EF_NEW_AXEBOOMERANG, source->render.position, target->render.accountId, -1, 0, 0
    );
    g_effectMgr->Spawn(target->render.accountId, EF_NEW_AXEBOOMERANG_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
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
    g_effectMgr->Spawn(source->render.accountId, g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) ? EF_MINEFFECT_TIGERCANNON : EF_NEW_TIGERCANNON, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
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
      g_effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_RAMPAGEBLASTER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      g_effectMgr->Spawn(source->render.accountId, EF_MINEFFECT_RAMPAGEBLASTER_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      source->LaunchEffect(EF_NEW_MAGNUM_BREAK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else {
      g_effectMgr->Spawn(source->render.accountId, EF_NEW_RAMPAGEBLASTER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      g_effectMgr->Spawn(source->render.accountId, EF_NEW_RAMPAGEBLASTER_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      source->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    g_soundMgr->PlayWave("effect\\SR_RAMPAGEBLASTER.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    break;
  case TK_COUNTER:
  case SJ_FLASHKICK:
    target->LaunchEffect(EF_KICKEDBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    effect = target->LaunchEffect(EF_HITLINE5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = source->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    target->LaunchEffect(EF_HITLINE6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    target->LaunchEffect(EF_HITBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case SJ_PROMINENCEKICK:
    target->LaunchEffect(EF_SOLAR_EXPLOSION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    target->LaunchEffect(EF_HITLINE4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case SU_SV_STEMSPEAR:
    g_effectMgr->Spawn(0, EF_SU_SV_STEMSPEAR, source->render.position, 0, -1, 0, 0);
    g_effectMgr->Spawn(
      source->render.accountId, EF_SU_SV_STEMSPEAR_EFFECT, source->render.position, target->render.accountId, -1, 0, 0
    );
    break;
  case MT_A_MACHINE: {
    CEffect* machine = g_effectMgr->Find(source->render.accountId, EF_A_MACHINE);
    if (machine) {
      static_cast<CAMachineEffect*>(machine)->PlayAttack();
    }
    CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
    g_soundMgr->PlayWave(
      "effect\\MT_A_MACHINE.wav", target->render.position.x - player->render.position.x, 0.0f, target->render.position.z - player->render.position.z,
      250, 40, 1.0f, 0
    );
    break;
  }
  case SU_SVG_SPIRIT:
    g_effectMgr->Spawn(
      source->render.accountId, EF_SU_SVG_SPIRIT_EFFECT, source->render.position, target->render.accountId, -1, 0, 0
    );
    g_effectMgr->Spawn(
      target->render.accountId, EF_SU_SVG_SPIRIT, target->render.position, target->render.accountId, -1, 0, 0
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    break;
  case EL_TIDAL_WEAPON:
    target->LaunchEffect(EF_WATERBALL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    effect = source->LaunchEffect(EF_CHEMICAL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
    }
    return;
  case EL_WATER_SCREW:
    target->LaunchEffect(EF_SPR_LIGHTPRINT3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case EL_ICE_NEEDLE:
    effect = target->LaunchEffect(EF_ICEARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, 1, 0, 0, 0, 0);
    }
    break;
  case EL_FIRE_ARROW:
    effect = target->LaunchEffect(EF_FIREARROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, 1, 0, 0, 0, 0);
    }
    break;
  case EL_FIRE_BOMB:
    g_soundMgr->PlayWave("effect\\화염진.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    effect = source->LaunchEffect(EF_FIREBALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      target->LaunchEffect(EF_MAGNUMBREAK, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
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
      vector3d position = target->render.position;
      effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&position), 0, 0, 0, 0);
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
