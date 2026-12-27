#include "Client/Mode/ModeMessage.h"
#include "Contents/Events/ShowRankingScheduler.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Skills/SkillId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "Network/Connection/Connection.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/World/World.h"
#include "Script/LuaScript.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Chat/UINewChatWnd.h"
extern "C" {
#include <lua.h>
}

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct SkillDelayField {
  int type;
  const char* name;
};

// GLOBAL: gl_25057
static const SkillDelayField g_skillDelayFields[] = {
  {0, "SkillCastFixedDelay"},
  {1, "SkillCastStatDelay"},
  {2, "SkillGlobalPostDelay"},
  {3, "SkillSinglePostDelay"},
};

// OFFSET: 0x00E2FBB0
// FUNCTION: fn_45611
int CSession::GetElementalSize() const {
  CGameActor* actor = static_cast<CGameActor*>(g_modeMgr.GetGameMode()->scene->GetGameActorByAID(this->elementalGid));
  if (!actor) {
    return 0;
  }

  switch (actor->GetEffectiveJob(-1)) {
  case JT_EL_AGNI_S:
  case JT_EL_AQUA_S:
  case JT_EL_VENTUS_S:
  case JT_EL_TERA_S:
    return 1;
  case JT_EL_AGNI_M:
  case JT_EL_AQUA_M:
  case JT_EL_VENTUS_M:
  case JT_EL_TERA_M:
    return 2;
  case JT_EL_AGNI_L:
  case JT_EL_AQUA_L:
  case JT_EL_VENTUS_L:
  case JT_EL_TERA_L:
  case JT_EM_DILUVIO:
  case JT_EM_ARDOR:
  case JT_EM_PROCELLA:
  case JT_EM_TERREMOTUS:
  case JT_EM_SERPENS:
    return 3;
  default:
    return 0;
  }
}

// OFFSET: 0x00E30940
// FUNCTION: fn_24168
const char* CSession::GetPlayerMapDisplayName() {
  std::string mapName = this->m_navigationPlayerMap;
  mapName += ".rsw";
  return this->GetMapDisplayName(mapName.c_str());
}

// OFFSET: 0x00E31650
// FUNCTION: fn_24173
void CSession::LoadSkillDelayList(int skillId, std::vector<std::map<int, long>>& delays, int& skillFlag) {
  delays.clear();
  int maxLevel = 0;
  skillFlag = 0;
  this->m_hotkeyScript->Call("GetSkillMaxLv", "d>d", skillId, &maxLevel);
  delays.resize(maxLevel);
  lua_State* L = this->m_hotkeyScript->GetState();
  lua_getfield(L, LUA_GLOBALSINDEX, "SKILL_DELAY_LIST");
  if (lua_type(L, -1) == LUA_TTABLE) {
    lua_pushnumber(L, skillId);
    lua_gettable(L, -2);
    if (lua_type(L, -1) == LUA_TTABLE) {
      lua_pushstring(L, "SkillFlag");
      lua_gettable(L, -2);
      if (lua_type(L, -1) == LUA_TTABLE) {
        lua_pushnil(L);
        while (lua_next(L, -2) != 0) {
          skillFlag += lua_tonumber(L, -1);
          lua_settop(L, -2);
        }
      }
          lua_settop(L, -2);
      for (const SkillDelayField& field : g_skillDelayFields) {
        lua_pushstring(L, field.name);
        lua_gettable(L, -2);
        if (lua_type(L, -1) == LUA_TTABLE) {
          lua_pushnil(L);
          while (lua_next(L, -2) != 0) {
            const int level = static_cast<int>(lua_tonumber(L, -2) - 1.0);
            if (level >= 0 && static_cast<std::size_t>(level) < delays.size()) {
              const int delay = static_cast<int>(lua_tonumber(L, -1));
              delays[level][field.type] = delay;
            }
            lua_settop(L, -2);
          }
        }
        lua_settop(L, -2);
      }
    }
    lua_settop(L, -2);
  }
          lua_settop(L, -2);
  if (skillId == SO_EL_ACTION) {
    if (delays.empty()) {
      delays.resize(1);
    }

    delays[0][3] = this->GetElementalSize() * 3000;
  }
}

// OFFSET: 0x00E3D3D0
// FUNCTION: fn_24190
bool CSession::IsThirdJobOrHigher(int job) {
  if (g_session.IsTreeGroupThree(job) == true || g_session.IsTreeGroupTwo(job) == 1) {
    return true;
  }

  switch (job) {
  case JT_SUPERNOVICE2:
  case JT_SUPERNOVICE2_B:
  case JT_PORING_SNOVICE2:
  case JT_PORING_SNOVICE2_B:
  case JT_KAGEROU:
  case JT_OBORO:
  case JT_FROG_KAGEROU:
  case JT_FROG_OBORO:
  case JT_REBELLION:
  case JT_PECO_REBELLION:
  case JT_DO_SUMMONER:
  case JT_DO_CART_SUMMONER:
  case JT_DO_SUMMONER_B:
  case JT_DO_CART_SUMMONER_B:
  case JT_KAGEROU_B:
  case JT_OBORO_B:
  case JT_REBELLION_B:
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
  case JT_KARNOS:
  case JT_KARNOS_B:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E2ECD0
// FUNCTION: fn_24150
bool CSession::EquipSwapCostumeItem(const ITEM_INFO& item) {
  const EquipSlots slots = g_session.GetEquipSlots(static_cast<int>(item.wearLocation));
  int order[3];
  order[0] = std::get<0>(slots);
  order[1] = std::get<1>(slots);
  order[2] = std::get<2>(slots);
  if (item.wearLocation == EQP_AMMO) {
    g_session.SetSwapArrowIndex(item.itemIndex);
  }

  for (int i = 0; i < 3; ++i) {
    const int slot = order[i];
    if (slot == -1 || slot >= 10) {
      break;
    }
    this->swapCostumeItems[slot] = item;
    this->swapCostumeItems[slot].quantity = 1;
  }

  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->NotifyEquipmentChanged();
  }
  g_windowMgr.RefreshItemWindows();
  return true;
}

// OFFSET: 0x00E3D8A0
// FUNCTION: fn_24192
__declspec(safebuffers) void CSession::UnequipSwapEquippedItem(const ITEM_INFO& item) {
  const int location = static_cast<int>(item.wearLocation);
  if (location == EQP_AMMO) {
    this->SetSwapArrowIndex(0);
  } else {
    const EquipSlots slots = g_session.GetEquipSlots(location);
    if (std::get<0>(slots) < 10) {
      if (std::get<0>(slots) != -1) {
        const int index = std::get<0>(slots);
        this->swapEquippedItems[index].wearLocation = 0;
        this->swapEquippedItems[index].Reset();
      }
      if (std::get<1>(slots) != -1 && std::get<1>(slots) < 10) {
        this->swapEquippedItems[std::get<1>(slots)].Reset();
      }
      if (std::get<2>(slots) != -1 && std::get<2>(slots) < 10) {
        this->swapEquippedItems[std::get<2>(slots)].Reset();
      }
    }
  }

  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->NotifyEquipmentChanged();
  }
  g_windowMgr.RefreshItemWindows();
}

// OFFSET: 0x00E3D960
// FUNCTION: fn_24193
void CSession::UnequipSwapCostumeItem(const ITEM_INFO& item) {
  const int location = static_cast<int>(item.wearLocation);
  if (location == EQP_AMMO) {
    ITEM_INFO equipped = g_session.FindItemByIdentity(item.itemIndex, location);
    if (equipped.itemIndex > 0) {
      const char* message = LookupMessage(MSI_ITEM_IS_REMOVED);
      g_windowMgr.SendNotice(
        UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", equipped.DisplayName(0).c_str(), message).c_str()), 0xFF,
        CHAT_MESSAGE_EQUIP, 0, 0
      );
    }
    this->SetSwapArrowIndex(0);
  } else {
    const EquipSlots slots = g_session.GetEquipSlots(location);
    if (std::get<0>(slots) < 10) {
      if (std::get<0>(slots) != -1) {
        const int index = std::get<0>(slots);
        this->swapCostumeItems[index].wearLocation = 0;
        this->swapCostumeItems[index].Reset();
      }
      if (std::get<1>(slots) != -1 && std::get<1>(slots) < 10) {
        this->swapCostumeItems[std::get<1>(slots)].Reset();
      }
      if (std::get<2>(slots) != -1 && std::get<2>(slots) < 10) {
        this->swapCostumeItems[std::get<2>(slots)].Reset();
      }
    }
  }

  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->NotifyEquipmentChanged();
  }
  g_windowMgr.RefreshItemWindows();
}

// OFFSET: 0x00E49200
// FUNCTION: fn_24231
void CSession::SetJob(int job) {
  const int previous = this->m_job;
  this->m_job = job;
  if (this->IsTreeGroupThree(previous) != this->IsTreeGroupThree(job)) {
    if (g_windowMgr.basicInfoWnd) {
      g_windowMgr.basicInfoWnd->RefreshLayout();
    }

    if (g_modeMgr.GetGameMode()) {
      g_modeMgr.GetGameMode()->SendMsg(MM_REFRESH_PLAYERGAGE, 0, 0, 0, 0);
    }
  }

  this->InvalidateWindowFrames();
  this->RefreshSkillTree();
}

// OFFSET: 0x00E493E0
// FUNCTION: fn_24235
void CSession::SetShowRankingSchedule(bool show, const void* data) {
  CSchedule* existing = g_timeScheduler->FindSchedule(this->m_showRankingSchedule);
  if (show == true) {
    if (existing == nullptr) {
      std::uint64_t now = _Xtime_get_ticks();
      CShowRankingScheduler* ranking = new CShowRankingScheduler(now, 1000, SCHEDULE_FIXED_INTERVAL);
      if (ranking != nullptr) {
        ranking->delay = 3000;
        ranking->SetData(data);
        ranking->Process(now);
        this->m_showRankingSchedule = ranking->serial;
        g_timeScheduler->AddSchedule(ranking);
      }
    }
  } else if (existing != nullptr) {
    existing->active = false;
  }
}

// OFFSET: 0x00E497F0
// FUNCTION: fn_24237
void CSession::SetSwapArrowIndex(std::uint32_t value) {
  this->swapArrowIndex = value;
  this->InvalidateWindowFrames();
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (!mode) {
    return;
  }

  const auto it = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& effect) {
    return effect.id == EFST_CLIENT_ONLY_EQUIP_ARROW;
  });
  if (it == g_activeSkillEffects.end()) {
    if (value) {
      ActiveSkillEffect effect;
      effect.id = EFST_CLIENT_ONLY_EQUIP_ARROW;
      g_activeSkillEffects.push_back(effect);
    }
  } else if (!value) {
    g_activeSkillEffects.erase(it);
  }

  mode->scene->player->skillEffect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
}

// OFFSET: 0x00E49930
// FUNCTION: fn_24238
void CSession::ResolvePendingActorName(unsigned long id, const char* name) {
  if (!name || std::strlen(name) == 0) {
    return;
  }

  UIWindow* chat = g_windowMgr.chatWnd;
  if (!chat) {
    return;
  }

  std::uint32_t key = id;
  if (this->pendingActorNames.ids.end() == this->pendingActorNames.ids.find(key)) {
    return;
  }

  chat->SendMsg(nullptr, UM_RESOLVE_PLAYER_TAGS, reinterpret_cast<std::intptr_t>(name), 0, 0, 0);
  g_windowMgr.SendNotice(UIM_RESOLVE_PLAYER_TAGS, reinterpret_cast<std::intptr_t>(name), 0, 0, 0, 0);
  this->pendingActorNames.ids.erase(id);
}

// OFFSET: 0x00E1A5E0
// FUNCTION: fn_23849
void CSession::InitSkillEffectIds() {
  this->skillEffectIds.clear();
  this->skillEffectIds[SKILLID_NONE] = EF_NONE;
  this->skillEffectIds[NV_BASIC] = EF_NONE;
  this->skillEffectIds[SM_SWORD] = EF_NONE;
  this->skillEffectIds[SM_TWOHAND] = EF_NONE;
  this->skillEffectIds[SM_RECOVERY] = EF_NONE;
  this->skillEffectIds[SM_BASH] = EF_NONE;
  this->skillEffectIds[SM_PROVOKE] = EF_NONE;
  this->skillEffectIds[SM_MAGNUM] = EF_BASH;
  this->skillFollowEffects[MS_MAGNUM] = EF_BASH;
  this->skillEffectIds[SM_ENDURE] = EF_NONE;
  this->skillEffectIds[MG_SRECOVERY] = EF_NONE;
  this->skillEffectIds[MG_SIGHT] = EF_NONE;
  this->skillEffectIds[MG_SAFETYWALL] = EF_NONE;
  this->skillEffectIds[MG_SOULSTRIKE] = EF_SOULSTRIKE;
  this->skillEffectIds[NPC_DARKSTRIKE] = EF_SOULSTRIKE2;
  this->skillEffectIds[MG_COLDBOLT] = EF_NONE;
  this->skillEffectIds[MG_FROSTDIVER] = EF_NONE;
  this->skillEffectIds[MG_STONECURSE] = EF_NONE;
  this->skillEffectIds[MG_FIREBALL] = EF_NONE;
  this->skillEffectIds[MG_FIREWALL] = EF_NONE;
  this->skillEffectIds[MG_FIREBOLT] = EF_NONE;
  this->skillEffectIds[MG_LIGHTNINGBOLT] = EF_NONE;
  this->skillEffectIds[MG_THUNDERSTORM] = EF_NONE;
  this->skillEffectIds[AL_DP] = EF_NONE;
  this->skillEffectIds[AL_DEMONBANE] = EF_NONE;
  this->skillEffectIds[AL_RUWACH] = EF_NONE;
  this->skillEffectIds[AL_PNEUMA] = EF_NONE;
  this->skillEffectIds[AL_TELEPORT] = EF_NONE;
  this->skillEffectIds[AL_WARP] = EF_NONE;
  this->skillEffectIds[AL_HEAL] = EF_NONE;
  this->skillEffectIds[AL_INCAGI] = EF_NONE;
  this->skillEffectIds[CASH_INCAGI] = EF_NONE;
  this->skillEffectIds[AL_DECAGI] = EF_NONE;
  this->skillEffectIds[AL_HOLYWATER] = EF_NONE;
  this->skillEffectIds[AL_CRUCIS] = EF_NONE;
  this->skillEffectIds[AL_ANGELUS] = EF_NONE;
  this->skillEffectIds[AL_BLESSING] = EF_NONE;
  this->skillEffectIds[CASH_BLESSING] = EF_NONE;
  this->skillEffectIds[AL_CURE] = EF_NONE;
  this->skillEffectIds[MC_INCCARRY] = EF_NONE;
  this->skillEffectIds[MC_DISCOUNT] = EF_NONE;
  this->skillEffectIds[MC_OVERCHARGE] = EF_NONE;
  this->skillEffectIds[MC_PUSHCART] = EF_NONE;
  this->skillEffectIds[MC_IDENTIFY] = EF_NONE;
  this->skillEffectIds[MC_VENDING] = EF_NONE;
  this->skillEffectIds[MC_MAMMONITE] = EF_NONE;
  this->skillEffectIds[AC_OWL] = EF_NONE;
  this->skillEffectIds[AC_VULTURE] = EF_NONE;
  this->skillEffectIds[AC_CONCENTRATION] = EF_NONE;
  this->skillEffectIds[AC_DOUBLE] = EF_NONE;
  this->skillEffectIds[HT_POWER] = EF_NONE;
  this->skillEffectIds[HT_PHANTASMIC] = EF_NONE;
  this->skillEffectIds[AC_SHOWER] = EF_NONE;
  this->skillEffectIds[TF_DOUBLE] = EF_NONE;
  this->skillEffectIds[TF_MISS] = EF_NONE;
  this->skillEffectIds[TF_STEAL] = EF_BASH;
  this->skillEffectIds[TF_HIDING] = EF_BASH;
  this->skillEffectIds[TF_POISON] = EF_BASH;
  this->skillEffectIds[TF_DETOXIFY] = EF_BASH;
  this->skillEffectIds[ALL_RESURRECTION] = EF_NONE;
  this->skillEffectIds[KN_SPEARMASTERY] = EF_NONE;
  this->skillEffectIds[KN_PIERCE] = EF_NONE;
  this->skillEffectIds[KN_BRANDISHSPEAR] = EF_NONE;
  this->skillEffectIds[KN_SPEARSTAB] = EF_NONE;
  this->skillEffectIds[KN_SPEARBOOMERANG] = EF_NONE;
  this->skillEffectIds[KN_TWOHANDQUICKEN] = EF_NONE;
  this->skillEffectIds[KN_AUTOCOUNTER] = EF_NONE;
  this->skillEffectIds[KN_BOWLINGBASH] = EF_NONE;
  this->skillEffectIds[KN_RIDING] = EF_NONE;
  this->skillEffectIds[KN_CAVALIERMASTERY] = EF_NONE;
  this->skillEffectIds[PR_MACEMASTERY] = EF_NONE;
  this->skillEffectIds[PR_IMPOSITIO] = EF_NONE;
  this->skillEffectIds[PR_SUFFRAGIUM] = EF_NONE;
  this->skillEffectIds[PR_ASPERSIO] = EF_NONE;
  this->skillEffectIds[PR_BENEDICTIO] = EF_NONE;
  this->skillEffectIds[ALL_ANGEL_PROTECT] = EF_NONE;
  this->skillEffectIds[PR_SANCTUARY] = EF_NONE;
  this->skillEffectIds[PR_STRECOVERY] = EF_NONE;
  this->skillEffectIds[PR_KYRIE] = EF_NONE;
  this->skillEffectIds[PR_MAGNIFICAT] = EF_NONE;
  this->skillEffectIds[PR_GLORIA] = EF_NONE;
  this->skillEffectIds[PR_LEXDIVINA] = EF_NONE;
  this->skillEffectIds[PR_TURNUNDEAD] = EF_NONE;
  this->skillEffectIds[PR_LEXAETERNA] = EF_NONE;
  this->skillEffectIds[PR_MAGNUS] = EF_NONE;
  this->skillEffectIds[WZ_FIREPILLAR] = EF_FIREPILLAR;
  this->skillEffectIds[WZ_SIGHTRASHER] = EF_SIGHTRASHER;
  this->skillEffectIds[WZ_METEOR] = EF_NONE;
  this->skillEffectIds[WZ_JUPITEL] = EF_YUFITEL;
  this->skillEffectIds[NPC_DARKTHUNDER] = EF_YUFITEL;
  this->skillEffectIds[WZ_VERMILION] = EF_NONE;
  this->skillEffectIds[WZ_FROSTNOVA] = EF_NONE;
  this->skillEffectIds[WZ_STORMGUST] = EF_STORMGUST;
  this->skillEffectIds[NPC_WIDEFREEZE] = EF_STORMGUST;
  this->skillEffectIds[WZ_EARTHSPIKE] = EF_NONE;
  this->skillEffectIds[WZ_HEAVENDRIVE] = EF_NONE;
  this->skillEffectIds[WZ_QUAGMIRE] = EF_NONE;
  this->skillEffectIds[WZ_ESTIMATION] = EF_NONE;
  this->skillEffectIds[HT_SKIDTRAP] = EF_NONE;
  this->skillEffectIds[HT_LANDMINE] = EF_NONE;
  this->skillEffectIds[HT_ANKLESNARE] = EF_NONE;
  this->skillEffectIds[HT_SHOCKWAVE] = EF_NONE;
  this->skillEffectIds[HT_SANDMAN] = EF_NONE;
  this->skillEffectIds[GM_SANDMAN] = EF_NONE;
  this->skillEffectIds[ALL_CATCRY] = EF_NONE;
  this->skillEffectIds[ALL_WEWISH] = EF_NONE;
  this->skillEffectIds[ALL_PARTYFLEE] = EF_NONE;
  this->skillEffectIds[ALL_DREAM_SUMMERNIGHT] = EF_NONE;
  this->skillEffectIds[HT_FLASHER] = EF_NONE;
  this->skillEffectIds[HT_FREEZINGTRAP] = EF_NONE;
  this->skillEffectIds[HT_BLASTMINE] = EF_NONE;
  this->skillEffectIds[HT_CLAYMORETRAP] = EF_NONE;
  this->skillEffectIds[HT_REMOVETRAP] = EF_NONE;
  this->skillEffectIds[HT_TALKIEBOX] = EF_NONE;
  this->skillEffectIds[HT_BEASTBANE] = EF_NONE;
  this->skillEffectIds[HT_FALCON] = EF_NONE;
  this->skillEffectIds[HT_STEELCROW] = EF_NONE;
  this->skillEffectIds[HT_BLITZBEAT] = EF_NONE;
  this->skillEffectIds[HT_DETECTING] = EF_NONE;
  this->skillEffectIds[HT_SPRINGTRAP] = EF_NONE;
  this->skillEffectIds[AS_RIGHT] = EF_NONE;
  this->skillEffectIds[AS_LEFT] = EF_NONE;
  this->skillEffectIds[AS_KATAR] = EF_NONE;
  this->skillEffectIds[AS_CLOAKING] = EF_NONE;
  this->skillEffectIds[AS_SONICBLOW] = EF_NONE;
  this->skillEffectIds[AS_GRIMTOOTH] = EF_NONE;
  this->skillEffectIds[AS_ENCHANTPOISON] = EF_NONE;
  this->skillEffectIds[AS_POISONREACT] = EF_NONE;
  this->skillEffectIds[AS_VENOMDUST] = EF_NONE;
  this->skillEffectIds[AS_SPLASHER] = EF_NONE;
  this->skillEffectIds[BS_IRON] = EF_NONE;
  this->skillEffectIds[BS_STEEL] = EF_NONE;
  this->skillEffectIds[BS_ENCHANTEDSTONE] = EF_NONE;
  this->skillEffectIds[BS_ORIDEOCON] = EF_NONE;
  this->skillEffectIds[BS_DAGGER] = EF_NONE;
  this->skillEffectIds[BS_SWORD] = EF_NONE;
  this->skillEffectIds[BS_TWOHANDSWORD] = EF_NONE;
  this->skillEffectIds[BS_AXE] = EF_NONE;
  this->skillEffectIds[BS_MACE] = EF_NONE;
  this->skillEffectIds[BS_KNUCKLE] = EF_NONE;
  this->skillEffectIds[BS_SPEAR] = EF_NONE;
  this->skillEffectIds[BS_HILTBINDING] = EF_NONE;
  this->skillEffectIds[BS_FINDINGORE] = EF_NONE;
  this->skillEffectIds[BS_WEAPONRESEARCH] = EF_NONE;
  this->skillEffectIds[BS_REPAIRWEAPON] = EF_REPAIRWEAPON;
  this->skillEffectIds[BS_SKINTEMPER] = EF_NONE;
  this->skillEffectIds[BS_HAMMERFALL] = EF_NONE;
  this->skillEffectIds[BS_ADRENALINE] = EF_NONE;
  this->skillEffectIds[BS_WEAPONPERFECT] = EF_PERFECTION;
  this->skillEffectIds[BS_OVERTHRUST] = EF_NONE;
  this->skillEffectIds[BS_MAXIMIZE] = EF_MAXPOWER;
  this->skillEffectIds[AS_SPLASHER] = EF_NONE;
  this->skillEffectIds[NPC_MENTALBREAKER] = EF_NONE;
  this->skillEffectIds[NPC_MAGICALATTACK] = EF_NONE;
  this->skillEffectIds[NPC_PIERCINGATT] = EF_NONE;
  this->skillEffectIds[NPC_RANGEATTACK] = EF_NONE;
  this->skillEffectIds[NPC_ATTRICHANGE] = EF_NONE;
  this->skillEffectIds[NPC_CHANGEWATER] = EF_CHANGECOLD;
  this->skillEffectIds[NPC_CHANGEGROUND] = EF_CHANGEEARTH;
  this->skillEffectIds[NPC_CHANGEFIRE] = EF_CHANGEFIRE;
  this->skillEffectIds[NPC_CHANGEWIND] = EF_CHANGEWIND;
  this->skillEffectIds[NPC_CHANGEPOISON] = EF_CHANGEPOISON;
  this->skillEffectIds[NPC_CHANGEHOLY] = EF_CHAINGEHOLY;
  this->skillEffectIds[NPC_CHANGEDARKNESS] = EF_CHANGEDARK;
  this->skillEffectIds[NPC_CHANGETELEKINESIS] = EF_CHANGEFLAME;
  this->skillEffectIds[NPC_COMBOATTACK] = EF_NONE;
  this->skillEffectIds[NPC_GUIDEDATTACK] = EF_NONE;
  this->skillEffectIds[NPC_SELFDESTRUCTION] = EF_SUI_EXPLOSION;
  this->skillEffectIds[NPC_SPLASHATTACK] = EF_NONE;
  this->skillEffectIds[NPC_SUICIDE] = EF_NONE;
  this->skillEffectIds[NPC_SUICIDE] = EF_SUICIDE;
  this->skillEffectIds[NPC_POISON] = EF_NONE;
  this->skillEffectIds[NPC_BLINDATTACK] = EF_NONE;
  this->skillEffectIds[NPC_SILENCEATTACK] = EF_NONE;
  this->skillEffectIds[NPC_WIDESILENCE] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDESTUN] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDESTONE] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDESLEEP] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDECONFUSE] = EF_DARKCASTING;
  this->skillEffectIds[NPC_STUNATTACK] = EF_NONE;
  this->skillEffectIds[NPC_PETRIFYATTACK] = EF_NONE;
  this->skillEffectIds[NPC_CURSEATTACK] = EF_NONE;
  this->skillEffectIds[NPC_SLEEPATTACK] = EF_NONE;
  this->skillEffectIds[NPC_RANDOMATTACK] = EF_NONE;
  this->skillEffectIds[NPC_WATERATTACK] = EF_NONE;
  this->skillEffectIds[NPC_GROUNDATTACK] = EF_NONE;
  this->skillEffectIds[NPC_FIREATTACK] = EF_NONE;
  this->skillEffectIds[NPC_FIREBREATH] = EF_NONE;
  this->skillEffectIds[NPC_ANTIMAGIC] = EF_NONE;
  this->skillEffectIds[NPC_HELLJUDGEMENT] = EF_NONE;
  this->skillEffectIds[NPC_UNDEADATTACK] = EF_NONE;
  this->skillEffectIds[NPC_WINDATTACK] = EF_NONE;
  this->skillEffectIds[NPC_POISONATTACK] = EF_NONE;
  this->skillEffectIds[NPC_HOLYATTACK] = EF_NONE;
  this->skillEffectIds[NPC_DARKNESSATTACK] = EF_NONE;
  this->skillEffectIds[NPC_TELEKINESISATTACK] = EF_NONE;
  this->skillEffectIds[NPC_BLOODDRAIN] = EF_NONE;
  this->skillEffectIds[NPC_ENERGYDRAIN] = EF_NONE;
  this->skillEffectIds[NPC_DARKBREATH] = EF_NONE;
  this->skillEffectIds[RA_SENSITIVEKEEN] = EF_NONE;
  this->skillEffectIds[RA_DETONATOR] = EF_NONE;
  this->skillEffectIds[LG_TRAMPLE] = EF_NONE;
  this->skillEffectIds[NPC_STORMGUST2] = EF_STORMGUST;
  this->skillEffectIds[NPC_FIRESTORM] = EF_SUI_EXPLOSION;
  this->skillEffectIds[NPC_WIDESUCK] = EF_NONE;
  this->skillEffectIds[NPC_FIRESTORM] = EF_NPC_WIDEWEB;
  this->skillEffectIds[NPC_STORMGUST2] = EF_STORMGUST;
  this->skillEffectIds[NPC_WIDESILENCE2] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDESTUN2] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDESTONE2] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDESLEEP2] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDECONFUSE2] = EF_DARKCASTING;
  this->skillEffectIds[NPC_WIDEFREEZE2] = EF_STORMGUST;
  this->skillEffectIds[NPC_HELLJUDGEMENT2] = EF_NONE;
  this->skillEffectIds[AG_SOUL_VC_STRIKE] = EF_SOULSTRIKE;
  this->skillFollowEffects.clear();
  this->skillFollowEffects[SKILLID_NONE] = EF_HIT1;
  this->skillFollowEffects[NV_BASIC] = EF_HIT2;
  this->skillFollowEffects[SM_SWORD] = EF_HIT2;
  this->skillFollowEffects[SM_TWOHAND] = EF_HIT2;
  this->skillFollowEffects[SM_RECOVERY] = EF_HIT2;
  this->skillFollowEffects[SM_BASH] = EF_HIT2;
  this->skillFollowEffects[SM_PROVOKE] = EF_HIT2;
  this->skillFollowEffects[SM_MAGNUM] = EF_MAGNUMBREAK;
  this->skillFollowEffects[MS_MAGNUM] = EF_MAGNUMBREAK;
  this->skillFollowEffects[SM_ENDURE] = EF_HIT2;
  this->skillFollowEffects[MG_SRECOVERY] = EF_HIT2;
  this->skillFollowEffects[MG_SIGHT] = EF_HIT2;
  this->skillFollowEffects[MG_NAPALMBEAT] = EF_HIT2;
  this->skillFollowEffects[MG_SAFETYWALL] = EF_NONE;
  this->skillFollowEffects[MG_SOULSTRIKE] = EF_HIT2;
  this->skillFollowEffects[MG_COLDBOLT] = EF_NONE;
  this->skillFollowEffects[MG_FROSTDIVER] = EF_FROSTDIVER2;
  this->skillFollowEffects[MG_STONECURSE] = EF_STONECURSE;
  this->skillFollowEffects[MG_FIREBALL] = EF_HIT2;
  this->skillFollowEffects[MG_FIREWALL] = EF_NONE;
  this->skillFollowEffects[MG_FIREBOLT] = EF_NONE;
  this->skillFollowEffects[MG_LIGHTNINGBOLT] = EF_NONE;
  this->skillFollowEffects[MG_THUNDERSTORM] = EF_NONE;
  this->skillFollowEffects[AL_DP] = EF_HIT2;
  this->skillFollowEffects[AL_DEMONBANE] = EF_HIT2;
  this->skillFollowEffects[AL_RUWACH] = EF_HIT2;
  this->skillFollowEffects[AL_PNEUMA] = EF_HIT2;
  this->skillFollowEffects[AL_TELEPORT] = EF_HIT2;
  this->skillFollowEffects[AL_WARP] = EF_HIT2;
  this->skillFollowEffects[AL_HEAL] = EF_HIT2;
  this->skillFollowEffects[AL_INCAGI] = EF_HIT2;
  this->skillFollowEffects[CASH_INCAGI] = EF_HIT2;
  this->skillFollowEffects[AL_DECAGI] = EF_HIT2;
  this->skillFollowEffects[AL_HOLYWATER] = EF_HIT2;
  this->skillFollowEffects[AL_CRUCIS] = EF_HIT2;
  this->skillFollowEffects[AL_ANGELUS] = EF_HIT2;
  this->skillFollowEffects[AL_BLESSING] = EF_HIT2;
  this->skillFollowEffects[CASH_BLESSING] = EF_HIT2;
  this->skillFollowEffects[AL_CURE] = EF_HIT2;
  this->skillFollowEffects[MC_INCCARRY] = EF_HIT2;
  this->skillFollowEffects[MC_DISCOUNT] = EF_HIT2;
  this->skillFollowEffects[MC_OVERCHARGE] = EF_HIT2;
  this->skillFollowEffects[MC_PUSHCART] = EF_HIT2;
  this->skillFollowEffects[MC_IDENTIFY] = EF_HIT2;
  this->skillFollowEffects[MC_VENDING] = EF_HIT2;
  this->skillFollowEffects[MC_MAMMONITE] = EF_COIN;
  this->skillFollowEffects[AC_OWL] = EF_HIT2;
  this->skillFollowEffects[AC_VULTURE] = EF_HIT2;
  this->skillFollowEffects[AC_CONCENTRATION] = EF_HIT2;
  this->skillFollowEffects[AC_DOUBLE] = EF_HIT2;
  this->skillFollowEffects[HT_POWER] = EF_HIT2;
  this->skillFollowEffects[HT_PHANTASMIC] = EF_HIT2;
  this->skillFollowEffects[AC_SHOWER] = EF_HIT2;
  this->skillFollowEffects[TF_DOUBLE] = EF_HIT2;
  this->skillFollowEffects[TF_MISS] = EF_HIT2;
  this->skillFollowEffects[TF_STEAL] = EF_HIT2;
  this->skillFollowEffects[TF_HIDING] = EF_HIT2;
  this->skillFollowEffects[TF_POISON] = EF_HIT2;
  this->skillFollowEffects[TF_DETOXIFY] = EF_HIT2;
  this->skillFollowEffects[ALL_RESURRECTION] = EF_REVIVE;
  this->skillFollowEffects[KN_SPEARMASTERY] = EF_NONE;
  this->skillFollowEffects[KN_PIERCE] = EF_PIERCE;
  this->skillFollowEffects[KN_BRANDISHSPEAR] = EF_NONE;
  this->skillFollowEffects[KN_SPEARSTAB] = EF_PIERCE;
  this->skillFollowEffects[KN_SPEARBOOMERANG] = EF_HIT4;
  this->skillFollowEffects[KN_TWOHANDQUICKEN] = EF_NONE;
  this->skillFollowEffects[KN_AUTOCOUNTER] = EF_NONE;
  this->skillFollowEffects[KN_BOWLINGBASH] = EF_BOWLINGBASH;
  this->skillFollowEffects[KN_RIDING] = EF_NONE;
  this->skillFollowEffects[KN_CAVALIERMASTERY] = EF_NONE;
  this->skillFollowEffects[PR_MACEMASTERY] = EF_NONE;
  this->skillFollowEffects[PR_IMPOSITIO] = EF_IMPOSITIO;
  this->skillFollowEffects[PR_SUFFRAGIUM] = EF_SUFFRAGIUM;
  this->skillFollowEffects[PR_ASPERSIO] = EF_HOLYHIT;
  this->skillFollowEffects[PR_BENEDICTIO] = EF_NONE;
  this->skillFollowEffects[ALL_ANGEL_PROTECT] = EF_NONE;
  this->skillFollowEffects[PR_SANCTUARY] = EF_NONE;
  this->skillFollowEffects[PR_STRECOVERY] = EF_NONE;
  this->skillFollowEffects[PR_KYRIE] = EF_NONE;
  this->skillFollowEffects[PR_MAGNIFICAT] = EF_MAGNIFICAT;
  this->skillFollowEffects[PR_GLORIA] = EF_GLORIA;
  this->skillFollowEffects[PR_LEXDIVINA] = EF_LEXDIVINA;
  this->skillFollowEffects[PR_TURNUNDEAD] = EF_HOLYHIT;
  this->skillFollowEffects[PR_LEXAETERNA] = EF_LEXAETERNA;
  this->skillFollowEffects[PR_MAGNUS] = EF_HOLYHIT;
  this->skillFollowEffects[WZ_FIREPILLAR] = EF_FIREHIT;
  this->skillFollowEffects[WZ_SIGHTRASHER] = EF_FIREHIT;
  this->skillFollowEffects[WZ_METEOR] = EF_FIREHIT;
  this->skillFollowEffects[WZ_JUPITEL] = EF_YUFITELHIT;
  this->skillFollowEffects[NPC_DARKTHUNDER] = EF_YUFITEL2;
  this->skillFollowEffects[WZ_VERMILION] = EF_WINDHIT;
  this->skillFollowEffects[WZ_FROSTNOVA] = EF_FROSTDIVER2;
  this->skillFollowEffects[WZ_STORMGUST] = EF_COLDHIT;
  this->skillFollowEffects[WZ_EARTHSPIKE] = EF_EARTHHIT;
  this->skillFollowEffects[WZ_HEAVENDRIVE] = EF_EARTHHIT;
  this->skillFollowEffects[WZ_QUAGMIRE] = EF_EARTHHIT;
  this->skillFollowEffects[WZ_ESTIMATION] = EF_LOCKON;
  this->skillFollowEffects[HT_SKIDTRAP] = EF_BOWLINGBASH;
  this->skillFollowEffects[HT_LANDMINE] = EF_NONE;
  this->skillFollowEffects[HT_ANKLESNARE] = EF_NONE;
  this->skillFollowEffects[HT_SHOCKWAVE] = EF_NONE;
  this->skillFollowEffects[HT_SANDMAN] = EF_NONE;
  this->skillFollowEffects[GM_SANDMAN] = EF_NONE;
  this->skillFollowEffects[ALL_CATCRY] = EF_NONE;
  this->skillFollowEffects[ALL_WEWISH] = EF_NONE;
  this->skillFollowEffects[ALL_PARTYFLEE] = EF_NONE;
  this->skillFollowEffects[ALL_DREAM_SUMMERNIGHT] = EF_NONE;
  this->skillFollowEffects[HT_FLASHER] = EF_NONE;
  this->skillFollowEffects[HT_FREEZINGTRAP] = EF_NONE;
  this->skillFollowEffects[HT_BLASTMINE] = EF_NONE;
  this->skillFollowEffects[HT_CLAYMORETRAP] = EF_NONE;
  this->skillFollowEffects[HT_REMOVETRAP] = EF_NONE;
  this->skillFollowEffects[HT_TALKIEBOX] = EF_NONE;
  this->skillFollowEffects[HT_BEASTBANE] = EF_NONE;
  this->skillFollowEffects[HT_FALCON] = EF_NONE;
  this->skillFollowEffects[HT_STEELCROW] = EF_NONE;
  this->skillFollowEffects[HT_BLITZBEAT] = EF_BLITZBEAT;
  this->skillFollowEffects[HT_DETECTING] = EF_NONE;
  this->skillFollowEffects[HT_SPRINGTRAP] = EF_NONE;
  this->skillFollowEffects[AS_RIGHT] = EF_NONE;
  this->skillFollowEffects[AS_LEFT] = EF_NONE;
  this->skillFollowEffects[AS_KATAR] = EF_NONE;
  this->skillFollowEffects[AS_CLOAKING] = EF_HIT2;
  this->skillFollowEffects[AS_SONICBLOW] = EF_SONICBLOWHIT;
  this->skillFollowEffects[RK_WINDCUTTER] = EF_SONICBLOWHIT;
  this->skillFollowEffects[AS_GRIMTOOTH] = EF_GRIMTOOTHATK;
  this->skillFollowEffects[AS_ENCHANTPOISON] = EF_NONE;
  this->skillFollowEffects[AS_POISONREACT] = EF_NONE;
  this->skillFollowEffects[AS_VENOMDUST] = EF_VENOMDUST;
  this->skillFollowEffects[AS_SPLASHER] = EF_NONE;
  this->skillFollowEffects[BS_IRON] = EF_NONE;
  this->skillFollowEffects[BS_STEEL] = EF_NONE;
  this->skillFollowEffects[BS_ENCHANTEDSTONE] = EF_NONE;
  this->skillFollowEffects[BS_ORIDEOCON] = EF_NONE;
  this->skillFollowEffects[BS_DAGGER] = EF_NONE;
  this->skillFollowEffects[BS_SWORD] = EF_NONE;
  this->skillFollowEffects[BS_TWOHANDSWORD] = EF_NONE;
  this->skillFollowEffects[BS_AXE] = EF_NONE;
  this->skillFollowEffects[BS_MACE] = EF_NONE;
  this->skillFollowEffects[BS_KNUCKLE] = EF_NONE;
  this->skillFollowEffects[BS_SPEAR] = EF_NONE;
  this->skillFollowEffects[BS_HILTBINDING] = EF_NONE;
  this->skillFollowEffects[BS_FINDINGORE] = EF_NONE;
  this->skillFollowEffects[BS_WEAPONRESEARCH] = EF_NONE;
  this->skillFollowEffects[BS_REPAIRWEAPON] = EF_NONE;
  this->skillFollowEffects[BS_SKINTEMPER] = EF_NONE;
  this->skillFollowEffects[BS_HAMMERFALL] = EF_NONE;
  this->skillFollowEffects[BS_ADRENALINE] = EF_NONE;
  this->skillFollowEffects[BS_WEAPONPERFECT] = EF_NONE;
  this->skillFollowEffects[BS_OVERTHRUST] = EF_NONE;
  this->skillFollowEffects[BS_MAXIMIZE] = EF_NONE;
  this->skillFollowEffects[AS_SPLASHER] = EF_NONE;
  this->skillFollowEffects[NV_TRICKDEAD] = EF_NONE;
  this->skillFollowEffects[MC_CARTREVOLUTION] = EF_CARTREVOLUTION;
  this->skillFollowEffects[NPC_MENTALBREAKER] = EF_MENTALBREAK;
  this->skillFollowEffects[NPC_MAGICALATTACK] = EF_MAGICALATTHIT;
  this->skillFollowEffects[NPC_PIERCINGATT] = EF_NONE;
  this->skillFollowEffects[NPC_RANGEATTACK] = EF_NONE;
  this->skillFollowEffects[NPC_ATTRICHANGE] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGEWATER] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGEGROUND] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGEFIRE] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGEWIND] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGEPOISON] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGEHOLY] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGEDARKNESS] = EF_NONE;
  this->skillFollowEffects[NPC_CHANGETELEKINESIS] = EF_NONE;
  this->skillFollowEffects[NPC_COMBOATTACK] = EF_COMBOATTACK1;
  this->skillFollowEffects[NPC_GUIDEDATTACK] = EF_GUIDEDATTACK;
  this->skillFollowEffects[NPC_SELFDESTRUCTION] = EF_NONE;
  this->skillFollowEffects[NPC_SPLASHATTACK] = EF_NONE;
  this->skillFollowEffects[NPC_SUICIDE] = EF_NONE;
  this->skillFollowEffects[NPC_POISON] = EF_ENCHANTPOISON;
  this->skillFollowEffects[NPC_BLINDATTACK] = EF_NONE;
  this->skillFollowEffects[NPC_SILENCEATTACK] = EF_SILENCEATTACK;
  this->skillFollowEffects[NPC_WIDESILENCE] = EF_NONE;
  this->skillFollowEffects[NPC_STUNATTACK] = EF_STUNATTACK;
  this->skillFollowEffects[NPC_PETRIFYATTACK] = EF_PETRIFYATTACK;
  this->skillFollowEffects[NPC_CURSEATTACK] = EF_CURSEATTACK;
  this->skillFollowEffects[NPC_SLEEPATTACK] = EF_SLEEPATTACK;
  this->skillFollowEffects[NPC_RANDOMATTACK] = EF_NONE;
  this->skillFollowEffects[NPC_WATERATTACK] = EF_COLDHIT;
  this->skillFollowEffects[NPC_GROUNDATTACK] = EF_EARTHHIT;
  this->skillFollowEffects[NPC_FIREATTACK] = EF_FIREHIT;
  this->skillFollowEffects[NPC_FIREBREATH] = EF_FIREHIT;
  this->skillFollowEffects[NPC_HELLJUDGEMENT] = EF_NONE;
  this->skillFollowEffects[NPC_WINDATTACK] = EF_WINDHIT;
  this->skillFollowEffects[NPC_POISONATTACK] = EF_POISONATTACK;
  this->skillFollowEffects[NPC_HOLYATTACK] = EF_HOLYHIT;
  this->skillFollowEffects[NPC_DARKNESSATTACK] = EF_DARKATTACK;
  this->skillFollowEffects[NPC_UNDEADATTACK] = EF_NONE;
  this->skillFollowEffects[NPC_TELEKINESISATTACK] = EF_TELEKHIT;
  this->skillFollowEffects[NPC_BLOODDRAIN] = EF_BLOODDRAIN;
  this->skillFollowEffects[NPC_ENERGYDRAIN] = EF_ENERGYDRAIN;
  this->skillFollowEffects[NPC_DARKBREATH] = EF_DARKBREATH;
  this->skillFollowEffects[WL_DRAINLIFE] = EF_BLOODDRAIN;
  this->skillFollowEffects[MO_FINGEROFFENSIVE] = EF_HIT2;
  this->skillFollowEffects[MO_COMBOFINISH] = EF_HIT2;
  this->skillFollowEffects[AL_HOLYLIGHT] = EF_HOLYHIT;
  this->skillFollowEffects[MO_CHAINCOMBO] = EF_SONICBLOWHIT;
  this->skillFollowEffects[SR_SKYNETBLOW] = EF_NONE;
  this->skillFollowEffects[SR_FALLENEMPIRE] = EF_HIT2;
  this->skillFollowEffects[SR_RIDEINLIGHTNING] = EF_HIT2;
  this->skillFollowEffects[CH_TIGERFIST] = EF_HIT2;
  this->skillFollowEffects[CH_CHAINCRUSH] = EF_HIT2;
  this->skillFollowEffects[SN_FALCONASSAULT] = EF_BLITZBEAT;
  this->skillFollowEffects[SN_SHARPSHOOTING] = EF_HIT2;
  this->skillFollowEffects[CG_ARROWVULCAN] = EF_HIT2;
  this->skillFollowEffects[LK_SPIRALPIERCE] = EF_PIERCE;
  this->skillFollowEffects[HW_NAPALMVULCAN] = EF_NONE;
  this->skillFollowEffects[WS_CARTTERMINATION] = EF_NONE;
  this->skillFollowEffects[KN_CHARGEATK] = EF_HIT2;
  this->skillFollowEffects[MO_BALKYOUNG] = EF_HIT3;
  this->skillFollowEffects[NJ_KOUENKA] = EF_FIREHIT;
  this->skillFollowEffects[NJ_HYOUSENSOU] = EF_COLDHIT;
  this->skillFollowEffects[AB_JUDEX] = EF_NONE;
  this->skillFollowEffects[RA_SENSITIVEKEEN] = EF_NONE;
  this->skillFollowEffects[RA_DETONATOR] = EF_NONE;
  this->skillFollowEffects[GC_CLOAKINGEXCEED] = EF_HIT2;
  this->skillFollowEffects[GC_CROSSIMPACT] = EF_SONICBLOWHIT;
  this->skillFollowEffects[GC_VENOMPRESSURE] = EF_HIT2;
  this->skillFollowEffects[NC_INFRAREDSCAN] = EF_NONE;
  this->skillFollowEffects[WL_JACKFROST] = EF_COLDHIT;
  this->skillFollowEffects[WL_FROSTMISTY] = EF_COLDHIT;
  this->skillFollowEffects[SC_FEINTBOMB] = EF_SUI_EXPLOSION;
  this->skillFollowEffects[LG_TRAMPLE] = EF_NONE;
  this->skillFollowEffects[SO_POISON_BUSTER] = EF_HIT2;
  this->skillFollowEffects[SO_PSYCHIC_WAVE] = EF_MAGICALATTHIT;
  this->skillFollowEffects[NPC_PSYCHIC_WAVE] = EF_MAGICALATTHIT;
  this->skillFollowEffects[SO_DIAMONDDUST] = EF_COLDHIT;
  this->skillFollowEffects[NPC_JACKFROST] = EF_COLDHIT;
  this->skillFollowEffects[NPC_STORMGUST2] = EF_COLDHIT;
  this->skillFollowEffects[NPC_FIRESTORM] = EF_NONE;
  this->skillFollowEffects[NPC_WIDESUCK] = EF_BLOODDRAIN2;
  this->skillFollowEffects[NPC_WIDEWEB] = EF_NONE;
  this->skillFollowEffects[NPC_STORMGUST2] = EF_COLDHIT;
  this->skillFollowEffects[NPC_POISON_BUSTER] = EF_HIT2;
  this->skillFollowEffects[NPC_WIDESILENCE2] = EF_NONE;
  this->skillFollowEffects[NPC_HELLJUDGEMENT2] = EF_NONE;
  this->skillFollowEffects[AG_DESTRUCTIVE_HURRICANE] = EF_DESTRUCTIVE_HURRICANE_HIT;
  this->skillFollowEffects[AG_DEADLY_PROJECTION] = EF_DEADLY_PROJECTION_HIT;
  this->skillFollowEffects[AG_SOUL_VC_STRIKE] = EF_SOUL_VC_STRIKE_HIT;
  this->skillFollowEffects[AG_ROCK_DOWN] = EF_ROCKDOWN_HIT;
  this->skillFollowEffects[AG_STORM_CANNON] = EF_DESTRUCTIVE_HURRICANE_HIT;
  this->skillFollowEffects[AG_CRIMSON_ARROW] = EF_CRIMSON_ARROW_HIT;
  this->skillFollowEffects[AG_CRIMSON_ARROW_ATK] = EF_CRIMSON_ARROW_HIT;
  this->skillFollowEffects[AG_FROZEN_SLASH] = EF_FROZEN_SLASH_HIT;
  this->skillFollowEffects[SHC_SAVAGE_IMPACT] = EF_ETERNAL_SLASH_HIT_1;
  this->skillFollowEffects[CD_EFFLIGO] = EF_EFFLIGO_HIT;
  this->skillFollowEffects[MT_A_MACHINE] = EF_A_MACHINE_HIT;
  this->skillFollowEffects[MT_AXE_STOMP] = EF_NEW_AXE_STOMP_HIT;
  this->skillFollowEffects[MT_RUSH_QUAKE] = EF_NEW_RUSH_QUAKE_HIT;
  this->skillFollowEffects[IQ_OLEUM_SANCTUM] = EF_OLEUM_SANCTUM_HIT;
  this->skillFollowEffects[IQ_EXPOSION_BLASTER] = EF_EXPLOSION_BLASTER_HIT;
  this->skillFollowEffects[AG_CRYSTAL_IMPACT] = EF_CRYSTAL_IMPACT_HIT;
  this->skillFollowEffects[AG_CRYSTAL_IMPACT_ATK] = EF_CRYSTAL_IMPACT_HIT;
  this->skillFollowEffects[IQ_FIRST_BRAND] = EF_FIRST_BRAND_HIT;
  this->skillFollowEffects[IQ_SECOND_FAITH] = EF_SECOND_FAITH_HIT;
  this->skillFollowEffects[IQ_SECOND_JUDGEMENT] = EF_SECOND_JUDGEMENT;
  this->skillFollowEffects[SHC_FATAL_SHADOW_CROW] = EF_FATAL_SHADOW_CROW_HIT;
  this->skillFollowEffects[SHC_ETERNAL_SLASH] = EF_ETERNAL_SLASH_HIT_2;
  this->skillFollowEffects[ABC_ABYSS_DAGGER] = EF_ABYSS_DAGGER_HIT;
  this->skillFollowEffects[WH_HAWKBOOMERANG] = EF_HAWK_BOOMERANG_HIT;
  this->skillFollowEffects[ABC_CHAIN_REACTION_SHOT] = EF_CHAIN_REACTION_SHOT_HITSUB;
  this->skillFollowEffects[ABC_CHAIN_REACTION_SHOT_ATK] = EF_ETERNAL_SLASH_HIT_3;
  this->skillFollowEffects[EM_EL_DEADLY_POISON] = EF_SERPENS_HIT;
  this->skillFollowEffects[EM_EL_AGE_OF_ICE] = EF_DILUVIO_HIT;
  this->skillFollowEffects[EM_DIAMOND_STORM] = EF_DIAMOND_STORM_HIT;
  this->skillFollowEffects[EM_VENOM_SWAMP] = EF_VENOM_SWAMP_HIT;
  this->skillFollowEffects[EM_EL_FLAMEROCK] = EF_ARDOR_HIT;
  this->skillFollowEffects[EM_LIGHTNING_LAND] = EF_LIGHTNING_LAND_HIT;
  this->skillFollowEffects[EM_CONFLAGRATION] = EF_CONFLAGRATION_HIT;
  this->skillFollowEffects[TR_SOUNDBLEND] = EF_SOUND_BLEND_RED;
  this->skillFollowEffects[ABC_ABYSS_STRIKE] = EF_ABYSS_STRIKE_HIT;
  this->skillFollowEffects[EM_EL_STORM_WIND] = EF_PROCELLA_HIT;
  this->skillFollowEffects[EM_EL_AVALANCHE] = EF_TERREMOTUS_HIT;
  this->skillFollowEffects[ABC_FROM_THE_ABYSS_ATK] = EF_ABYSS_STRIKE_HIT_2;
  this->skillFollowEffects[ABC_DEFT_STAB] = EF_ABYSS_DAGGER_HIT;
  this->skillFollowEffects[ABC_ABYSS_SQUARE] = EF_ABYSS_DAGGER_HIT_2;
  this->skillFollowEffects[EM_TERRA_DRIVE] = EF_TERRA_DRIVE_HIT;
  this->skillFollowEffects[EM_ELEMENTAL_BUSTER_FIRE] = EF_ELEMENTAL_BUSTER_FIRE_HIT;
  this->skillFollowEffects[EM_ELEMENTAL_BUSTER_GROUND] = EF_ELEMENTAL_BUSTER_LAND_HIT;
  this->skillFollowEffects[EM_ELEMENTAL_BUSTER_POISON] = EF_ELEMENTAL_BUSTER_POISON_HIT;
  this->skillFollowEffects[EM_ELEMENTAL_BUSTER_WATER] = EF_ELEMENTAL_BUSTER_WATER_HIT;
  this->skillFollowEffects[EM_ELEMENTAL_BUSTER_WIND] = EF_ELEMENTAL_BUSTER_WIND_HIT;
  this->skillFollowEffects[ABC_UNLUCKY_RUSH] = EF_ABYSS_DAGGER_HIT_3;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_FIRE] = EF_ACIDIFIED_ZONE_FIRE_HIT;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_FIRE_ATK] = EF_ACIDIFIED_ZONE_FIRE_HIT;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_WATER] = EF_ACIDIFIED_ZONE_WATER_HIT;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_WATER_ATK] = EF_ACIDIFIED_ZONE_WATER_HIT;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_WIND] = EF_ACIDIFIED_ZONE_WIND_HIT;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_WIND_ATK] = EF_ACIDIFIED_ZONE_WIND_HIT;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_GROUND] = EF_ACIDIFIED_ZONE_GROUND_HIT;
  this->skillFollowEffects[BO_ACIDIFIED_ZONE_GROUND_ATK] = EF_ACIDIFIED_ZONE_GROUND_HIT;
  this->skillFollowEffects[NPC_BO_THROWROCK] = EF_WOODEN_WARRIOR_THROWROCK_HIT;
  this->skillFollowEffects[NPC_BO_WOODEN_ATTACK] = EF_WOODEN_WARRIOR_ATTACK_HIT;
  this->skillFollowEffects[NPC_KILLING_AURA] = EF_NPC_KILLING_AURA_HIT;
  this->skillFollowEffects[NPC_CANE_OF_EVIL_EYE] = EF_NPC_CANE_OF_EVIL_EYE;
  this->skillFollowEffects[MH_NEEDLE_STINGER] = EF_NEEDLE_STINGER_HIT;
  this->skillFollowEffects[MH_ABSOLUTE_ZEPHYR] = EF_ABSOLUTE_ZEPHYR_HIT;
  this->skillFollowEffects[MH_TWISTER_CUTTER] = EF_TWISTER_CUTTER_HIT;
  this->skillFollowEffects[MH_GLANZEN_SPIES] = EF_GLANZEN_SPIES_HIT;
  this->skillFollowEffects[MH_BLAZING_AND_FURIOUS] = EF_NEEDLE_STINGER_HIT;
  this->skillFollowEffects[MH_BLAST_FORGE] = EF_BLAST_FORGE_HIT;
}

// OFFSET: 0x00E49F40
// FUNCTION: fn_24247
void CSession::SetMerchantMyShopItems(int count, const short* ids) {
  this->ClearMerchantMyShopItems();
  for (int i = 0; i < count; ++i) {
    const ITEM_INFO item = g_session.LookupClientItemByIdentity(ids[i]);
    if (item.itemIndex > 0) {
      this->m_merchantMyShopItems.push_back(item);
    }
  }
}

// OFFSET: 0x00C7C830
// FUNCTION: fn_20390
void CConnection::Close() {
  if (this->m_socket != INVALID_SOCKET) {
    closesocket(this->m_socket);
    this->m_socket = INVALID_SOCKET;
    this->m_output.Init(0xA000);
    this->m_pending.Init(0xA000);
  }

  this->m_status = 0;
  g_session.m_options.Values()[SESSION_OPTION_ACTORINIT_PENDING] = 0;
}

