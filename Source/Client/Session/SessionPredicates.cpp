#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/SkillId.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/World/World.h"

#include <algorithm>
#include <cstdint>
#include <map>

// OFFSET: 0x00E1D6B0
// FUNCTION: fn_23850
int CSession::IsAbracadabraSpecialSkill(int state) const {
  switch (state) {
  case SA_MONOCELL:
  case SA_CLASSCHANGE:
  case SA_SUMMONMONSTER:
  case SA_REVERSEORCISH:
  case SA_DEATH:
  case SA_TAMINGMONSTER:
  case SA_QUESTION:
  case SA_GRAVITY:
  case SA_LEVELUP:
  case SA_INSTANTDEATH:
  case SA_FULLRECOVERY:
  case SA_COMA:
    return 1;
  default:
    return 0;
  }
}

// OFFSET: 0x00E1D700
// FUNCTION: fn_23851
bool CSession::HasTrackedAchievement(int id) const {
  const auto it = std::find_if(this->trackedAchievements.begin(), this->trackedAchievements.end(), [id](SessionRecord6178 record) { return id == record.id; });
  return this->trackedAchievements.end() != it;
}

// OFFSET: 0x00E1D850
// FUNCTION: fn_23852
int CSession::IsType0Or4(int type) const {
  if (type == DMG_NORMAL || type == DMG_ENDURE) {
    return 1;
  }
  return 0;
}

// OFFSET: 0x00E1DD50
// FUNCTION: fn_23879
int CSession::IsMonsterActor(CGameActor* actor) const {
  if (!actor) {
    return 0;
  }

  const int job = actor->GetEffectiveJob(-1);
  if ((job > JT_MON_BEGIN && job < JT_MONSTER_LAST) || (job >= JT_EXTENDED_JOB_NAME_START && job <= JT_EXTENDED_JOB_NAME_END - 1)) {
    return 1;
  }

  if (actor->GetEffectiveJob(-1) >= JT_EL_AGNI_S) {
    actor->GetEffectiveJob(-1);
  }
  return 0;
}

// OFFSET: 0x00E1DDB0
// FUNCTION: fn_23880
int CSession::IsLocalPlayerAid(std::uint32_t aid) const {
  if (aid == 0) {
    return 0;
  }

  CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
  if (player && aid == static_cast<std::uint32_t>(player->GetGdid())) {
    return 1;
  }
  return 0;
}

// OFFSET: 0x00E1DDF0
// FUNCTION: fn_23881
int CSession::IsHomunAid(std::uint32_t aid) const {
  if (aid == INVALID_AID) {
    return false;
  }
  return aid == this->m_homunAid;
}

// OFFSET: 0x00E1DE10
// FUNCTION: fn_23882
int CSession::IsMercenaryAid(std::uint32_t aid) const {
  if (aid == INVALID_AID) {
    return false;
  }
  return aid == this->m_mercenaryAid;
}

// OFFSET: 0x00E1DE30
// FUNCTION: fn_23883
int CSession::IsCompanionAid(std::uint32_t aid) const {
  if (aid == INVALID_AID) {
    return 0;
  }
  if (aid == this->m_homunAid || aid == this->m_mercenaryAid || aid == this->petGid || aid == static_cast<std::uint32_t>(this->elementalGid)) {
    return 1;
  }
  auto it = this->summonHp.find(aid);
  if (this->summonHp.end() == it || -1 == it->second) {
    return 0;
  }
  return 1;
}

// OFFSET: 0x00E1DF00
// FUNCTION: fn_23885
int CSession::IsPetAid(std::uint32_t aid) const {
  if (aid == INVALID_AID) {
    return false;
  }
  return aid == this->petGid;
}

// OFFSET: 0x00E3D390
// FUNCTION: fn_24189
int CSession::HasSwapEquipmentItem(std::uint32_t id) const {
  if (id == 0) {
    return 0;
  }

  for (int i = 0; i < 10; ++i) {
    if (id == this->swapCostumeItems[i].itemIndex || id == this->swapEquippedItems[i].itemIndex) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00DFBC00
// FUNCTION: fn_23585
int CSession::IsTreeGroupTwo(int job) const {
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
bool CSession::IsTreeGroupThree(int job) const {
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

// OFFSET: 0x00E19530
// FUNCTION: fn_23841
int CSession::GetWeaponViewValue(int weapon) const {
  const int value = FindItemDescription(weapon).viewId;

  if ((weapon > 2100 && weapon < 2200) || (weapon >= 28901 && weapon <= 28998)) {
    return -1;
  }
  if (weapon >= 460000 && weapon <= 469999) {
    return -1;
  }

  return value;
}
