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
  RefreshItemWindows(&g_windowMgr);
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
  RefreshItemWindows(&g_windowMgr);
}

// OFFSET: 0x00E3D960
// FUNCTION: fn_24193
void CSession::UnequipSwapCostumeItem(const ITEM_INFO& item) {
  const int location = static_cast<int>(item.wearLocation);
  if (location == EQP_AMMO) {
    ITEM_INFO equipped = g_session.FindItemByIdentity(item.itemIndex, location);
    if (equipped.itemIndex > 0) {
      const char* message = LookupMessage(MSI_ITEM_IS_REMOVED);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", equipped.DisplayName(0).c_str(), message).c_str()), 0xFF, 7, 0, 0);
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
  RefreshItemWindows(&g_windowMgr);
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

  const auto it = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& effect) { return effect.id == EFST_CLIENT_ONLY_EQUIP_ARROW; });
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
void CSession::ResolvePendingActorName(std::uint32_t id, const char* name) {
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
  this->pendingActorNames.ids.erase(static_cast<std::uint32_t>(id));
}

// OFFSET: 0x00E1A5E0
// FUNCTION: fn_23849
void CSession::InitSkillEffectIds() {
  this->skillEffectIds.clear();
  this->skillEffectIds[0] = -1;
  this->skillEffectIds[1] = -1;
  this->skillEffectIds[2] = -1;
  this->skillEffectIds[3] = -1;
  this->skillEffectIds[4] = -1;
  this->skillEffectIds[5] = -1;
  this->skillEffectIds[6] = -1;
  this->skillEffectIds[7] = 16;
  this->skillFollowEffects[8202] = 16;
  this->skillEffectIds[8] = -1;
  this->skillEffectIds[9] = -1;
  this->skillEffectIds[10] = -1;
  this->skillEffectIds[12] = -1;
  this->skillEffectIds[13] = 15;
  this->skillEffectIds[340] = 451;
  this->skillEffectIds[14] = -1;
  this->skillEffectIds[15] = -1;
  this->skillEffectIds[16] = -1;
  this->skillEffectIds[17] = -1;
  this->skillEffectIds[18] = -1;
  this->skillEffectIds[19] = -1;
  this->skillEffectIds[20] = -1;
  this->skillEffectIds[21] = -1;
  this->skillEffectIds[22] = -1;
  this->skillEffectIds[23] = -1;
  this->skillEffectIds[24] = -1;
  this->skillEffectIds[25] = -1;
  this->skillEffectIds[26] = -1;
  this->skillEffectIds[27] = -1;
  this->skillEffectIds[28] = -1;
  this->skillEffectIds[29] = -1;
  this->skillEffectIds[690] = -1;
  this->skillEffectIds[30] = -1;
  this->skillEffectIds[31] = -1;
  this->skillEffectIds[32] = -1;
  this->skillEffectIds[33] = -1;
  this->skillEffectIds[34] = -1;
  this->skillEffectIds[689] = -1;
  this->skillEffectIds[35] = -1;
  this->skillEffectIds[36] = -1;
  this->skillEffectIds[37] = -1;
  this->skillEffectIds[38] = -1;
  this->skillEffectIds[39] = -1;
  this->skillEffectIds[40] = -1;
  this->skillEffectIds[41] = -1;
  this->skillEffectIds[42] = -1;
  this->skillEffectIds[43] = -1;
  this->skillEffectIds[44] = -1;
  this->skillEffectIds[45] = -1;
  this->skillEffectIds[46] = -1;
  this->skillEffectIds[499] = -1;
  this->skillEffectIds[1009] = -1;
  this->skillEffectIds[47] = -1;
  this->skillEffectIds[48] = -1;
  this->skillEffectIds[49] = -1;
  this->skillEffectIds[50] = 16;
  this->skillEffectIds[51] = 16;
  this->skillEffectIds[52] = 16;
  this->skillEffectIds[53] = 16;
  this->skillEffectIds[54] = -1;
  this->skillEffectIds[55] = -1;
  this->skillEffectIds[56] = -1;
  this->skillEffectIds[57] = -1;
  this->skillEffectIds[58] = -1;
  this->skillEffectIds[59] = -1;
  this->skillEffectIds[60] = -1;
  this->skillEffectIds[61] = -1;
  this->skillEffectIds[62] = -1;
  this->skillEffectIds[63] = -1;
  this->skillEffectIds[64] = -1;
  this->skillEffectIds[65] = -1;
  this->skillEffectIds[66] = -1;
  this->skillEffectIds[67] = -1;
  this->skillEffectIds[68] = -1;
  this->skillEffectIds[69] = -1;
  this->skillEffectIds[694] = -1;
  this->skillEffectIds[70] = -1;
  this->skillEffectIds[72] = -1;
  this->skillEffectIds[73] = -1;
  this->skillEffectIds[74] = -1;
  this->skillEffectIds[75] = -1;
  this->skillEffectIds[76] = -1;
  this->skillEffectIds[77] = -1;
  this->skillEffectIds[78] = -1;
  this->skillEffectIds[79] = -1;
  this->skillEffectIds[80] = 96;
  this->skillEffectIds[81] = 62;
  this->skillEffectIds[83] = -1;
  this->skillEffectIds[84] = 93;
  this->skillEffectIds[341] = 93;
  this->skillEffectIds[85] = -1;
  this->skillEffectIds[88] = -1;
  this->skillEffectIds[89] = 89;
  this->skillEffectIds[664] = 89;
  this->skillEffectIds[90] = -1;
  this->skillEffectIds[91] = -1;
  this->skillEffectIds[92] = -1;
  this->skillEffectIds[93] = -1;
  this->skillEffectIds[115] = -1;
  this->skillEffectIds[116] = -1;
  this->skillEffectIds[117] = -1;
  this->skillEffectIds[118] = -1;
  this->skillEffectIds[119] = -1;
  this->skillEffectIds[688] = -1;
  this->skillEffectIds[692] = -1;
  this->skillEffectIds[698] = -1;
  this->skillEffectIds[693] = -1;
  this->skillEffectIds[695] = -1;
  this->skillEffectIds[120] = -1;
  this->skillEffectIds[121] = -1;
  this->skillEffectIds[122] = -1;
  this->skillEffectIds[123] = -1;
  this->skillEffectIds[124] = -1;
  this->skillEffectIds[125] = -1;
  this->skillEffectIds[126] = -1;
  this->skillEffectIds[127] = -1;
  this->skillEffectIds[128] = -1;
  this->skillEffectIds[129] = -1;
  this->skillEffectIds[130] = -1;
  this->skillEffectIds[131] = -1;
  this->skillEffectIds[132] = -1;
  this->skillEffectIds[133] = -1;
  this->skillEffectIds[134] = -1;
  this->skillEffectIds[135] = -1;
  this->skillEffectIds[136] = -1;
  this->skillEffectIds[137] = -1;
  this->skillEffectIds[138] = -1;
  this->skillEffectIds[139] = -1;
  this->skillEffectIds[140] = -1;
  this->skillEffectIds[141] = -1;
  this->skillEffectIds[94] = -1;
  this->skillEffectIds[95] = -1;
  this->skillEffectIds[96] = -1;
  this->skillEffectIds[97] = -1;
  this->skillEffectIds[98] = -1;
  this->skillEffectIds[99] = -1;
  this->skillEffectIds[100] = -1;
  this->skillEffectIds[101] = -1;
  this->skillEffectIds[102] = -1;
  this->skillEffectIds[103] = -1;
  this->skillEffectIds[104] = -1;
  this->skillEffectIds[105] = -1;
  this->skillEffectIds[106] = -1;
  this->skillEffectIds[107] = -1;
  this->skillEffectIds[108] = 101;
  this->skillEffectIds[109] = -1;
  this->skillEffectIds[110] = -1;
  this->skillEffectIds[111] = -1;
  this->skillEffectIds[112] = 103;
  this->skillEffectIds[113] = -1;
  this->skillEffectIds[114] = 104;
  this->skillEffectIds[141] = -1;
  this->skillEffectIds[159] = -1;
  this->skillEffectIds[192] = -1;
  this->skillEffectIds[158] = -1;
  this->skillEffectIds[160] = -1;
  this->skillEffectIds[161] = -1;
  this->skillEffectIds[162] = 174;
  this->skillEffectIds[163] = 177;
  this->skillEffectIds[164] = 173;
  this->skillEffectIds[165] = 175;
  this->skillEffectIds[166] = 179;
  this->skillEffectIds[167] = 178;
  this->skillEffectIds[168] = 172;
  this->skillEffectIds[169] = 176;
  this->skillEffectIds[171] = -1;
  this->skillEffectIds[172] = -1;
  this->skillEffectIds[173] = 183;
  this->skillEffectIds[174] = -1;
  this->skillEffectIds[175] = -1;
  this->skillEffectIds[175] = 185;
  this->skillEffectIds[176] = -1;
  this->skillEffectIds[177] = -1;
  this->skillEffectIds[178] = -1;
  this->skillEffectIds[663] = 454;
  this->skillEffectIds[678] = 454;
  this->skillEffectIds[666] = 454;
  this->skillEffectIds[668] = 454;
  this->skillEffectIds[667] = 454;
  this->skillEffectIds[179] = -1;
  this->skillEffectIds[180] = -1;
  this->skillEffectIds[181] = -1;
  this->skillEffectIds[182] = -1;
  this->skillEffectIds[183] = -1;
  this->skillEffectIds[184] = -1;
  this->skillEffectIds[185] = -1;
  this->skillEffectIds[186] = -1;
  this->skillEffectIds[654] = -1;
  this->skillEffectIds[676] = -1;
  this->skillEffectIds[662] = -1;
  this->skillEffectIds[347] = -1;
  this->skillEffectIds[187] = -1;
  this->skillEffectIds[188] = -1;
  this->skillEffectIds[189] = -1;
  this->skillEffectIds[190] = -1;
  this->skillEffectIds[191] = -1;
  this->skillEffectIds[199] = -1;
  this->skillEffectIds[200] = -1;
  this->skillEffectIds[202] = -1;
  this->skillEffectIds[2246] = -1;
  this->skillEffectIds[2237] = -1;
  this->skillEffectIds[2309] = -1;
  this->skillEffectIds[723] = 89;
  this->skillEffectIds[724] = 183;
  this->skillEffectIds[722] = -1;
  this->skillEffectIds[724] = 1053;
  this->skillEffectIds[723] = 89;
  this->skillEffectIds[757] = 454;
  this->skillEffectIds[758] = 454;
  this->skillEffectIds[759] = 454;
  this->skillEffectIds[760] = 454;
  this->skillEffectIds[762] = 454;
  this->skillEffectIds[763] = 89;
  this->skillEffectIds[768] = -1;
  this->skillEffectIds[5220] = 15;
  this->skillFollowEffects.clear();
  this->skillFollowEffects[0] = 0;
  this->skillFollowEffects[1] = 1;
  this->skillFollowEffects[2] = 1;
  this->skillFollowEffects[3] = 1;
  this->skillFollowEffects[4] = 1;
  this->skillFollowEffects[5] = 1;
  this->skillFollowEffects[6] = 1;
  this->skillFollowEffects[7] = 17;
  this->skillFollowEffects[8202] = 17;
  this->skillFollowEffects[8] = 1;
  this->skillFollowEffects[9] = 1;
  this->skillFollowEffects[10] = 1;
  this->skillFollowEffects[11] = 1;
  this->skillFollowEffects[12] = -1;
  this->skillFollowEffects[13] = 1;
  this->skillFollowEffects[14] = -1;
  this->skillFollowEffects[15] = 28;
  this->skillFollowEffects[16] = 23;
  this->skillFollowEffects[17] = 1;
  this->skillFollowEffects[18] = -1;
  this->skillFollowEffects[19] = -1;
  this->skillFollowEffects[20] = -1;
  this->skillFollowEffects[21] = -1;
  this->skillFollowEffects[22] = 1;
  this->skillFollowEffects[23] = 1;
  this->skillFollowEffects[24] = 1;
  this->skillFollowEffects[25] = 1;
  this->skillFollowEffects[26] = 1;
  this->skillFollowEffects[27] = 1;
  this->skillFollowEffects[28] = 1;
  this->skillFollowEffects[29] = 1;
  this->skillFollowEffects[690] = 1;
  this->skillFollowEffects[30] = 1;
  this->skillFollowEffects[31] = 1;
  this->skillFollowEffects[32] = 1;
  this->skillFollowEffects[33] = 1;
  this->skillFollowEffects[34] = 1;
  this->skillFollowEffects[689] = 1;
  this->skillFollowEffects[35] = 1;
  this->skillFollowEffects[36] = 1;
  this->skillFollowEffects[37] = 1;
  this->skillFollowEffects[38] = 1;
  this->skillFollowEffects[39] = 1;
  this->skillFollowEffects[40] = 1;
  this->skillFollowEffects[41] = 1;
  this->skillFollowEffects[42] = 10;
  this->skillFollowEffects[43] = 1;
  this->skillFollowEffects[44] = 1;
  this->skillFollowEffects[45] = 1;
  this->skillFollowEffects[46] = 1;
  this->skillFollowEffects[499] = 1;
  this->skillFollowEffects[1009] = 1;
  this->skillFollowEffects[47] = 1;
  this->skillFollowEffects[48] = 1;
  this->skillFollowEffects[49] = 1;
  this->skillFollowEffects[50] = 1;
  this->skillFollowEffects[51] = 1;
  this->skillFollowEffects[52] = 1;
  this->skillFollowEffects[53] = 1;
  this->skillFollowEffects[54] = 140;
  this->skillFollowEffects[55] = -1;
  this->skillFollowEffects[56] = 81;
  this->skillFollowEffects[57] = -1;
  this->skillFollowEffects[58] = 81;
  this->skillFollowEffects[59] = 3;
  this->skillFollowEffects[60] = -1;
  this->skillFollowEffects[61] = -1;
  this->skillFollowEffects[62] = 73;
  this->skillFollowEffects[63] = -1;
  this->skillFollowEffects[64] = -1;
  this->skillFollowEffects[65] = -1;
  this->skillFollowEffects[66] = 84;
  this->skillFollowEffects[67] = 88;
  this->skillFollowEffects[68] = 152;
  this->skillFollowEffects[69] = -1;
  this->skillFollowEffects[694] = -1;
  this->skillFollowEffects[70] = -1;
  this->skillFollowEffects[72] = -1;
  this->skillFollowEffects[73] = -1;
  this->skillFollowEffects[74] = 76;
  this->skillFollowEffects[75] = 75;
  this->skillFollowEffects[76] = 87;
  this->skillFollowEffects[77] = 152;
  this->skillFollowEffects[78] = 85;
  this->skillFollowEffects[79] = 152;
  this->skillFollowEffects[80] = 49;
  this->skillFollowEffects[81] = 49;
  this->skillFollowEffects[83] = 49;
  this->skillFollowEffects[84] = 94;
  this->skillFollowEffects[341] = 452;
  this->skillFollowEffects[85] = 52;
  this->skillFollowEffects[88] = 28;
  this->skillFollowEffects[89] = 51;
  this->skillFollowEffects[90] = 147;
  this->skillFollowEffects[91] = 147;
  this->skillFollowEffects[92] = 147;
  this->skillFollowEffects[93] = 60;
  this->skillFollowEffects[115] = 73;
  this->skillFollowEffects[116] = -1;
  this->skillFollowEffects[117] = -1;
  this->skillFollowEffects[118] = -1;
  this->skillFollowEffects[119] = -1;
  this->skillFollowEffects[688] = -1;
  this->skillFollowEffects[692] = -1;
  this->skillFollowEffects[698] = -1;
  this->skillFollowEffects[693] = -1;
  this->skillFollowEffects[695] = -1;
  this->skillFollowEffects[120] = -1;
  this->skillFollowEffects[121] = -1;
  this->skillFollowEffects[122] = -1;
  this->skillFollowEffects[123] = -1;
  this->skillFollowEffects[124] = -1;
  this->skillFollowEffects[125] = -1;
  this->skillFollowEffects[126] = -1;
  this->skillFollowEffects[127] = -1;
  this->skillFollowEffects[128] = -1;
  this->skillFollowEffects[129] = 115;
  this->skillFollowEffects[130] = -1;
  this->skillFollowEffects[131] = -1;
  this->skillFollowEffects[132] = -1;
  this->skillFollowEffects[133] = -1;
  this->skillFollowEffects[134] = -1;
  this->skillFollowEffects[135] = 1;
  this->skillFollowEffects[136] = 122;
  this->skillFollowEffects[2005] = 122;
  this->skillFollowEffects[137] = 132;
  this->skillFollowEffects[138] = -1;
  this->skillFollowEffects[139] = -1;
  this->skillFollowEffects[140] = 124;
  this->skillFollowEffects[141] = -1;
  this->skillFollowEffects[94] = -1;
  this->skillFollowEffects[95] = -1;
  this->skillFollowEffects[96] = -1;
  this->skillFollowEffects[97] = -1;
  this->skillFollowEffects[98] = -1;
  this->skillFollowEffects[99] = -1;
  this->skillFollowEffects[100] = -1;
  this->skillFollowEffects[101] = -1;
  this->skillFollowEffects[102] = -1;
  this->skillFollowEffects[103] = -1;
  this->skillFollowEffects[104] = -1;
  this->skillFollowEffects[105] = -1;
  this->skillFollowEffects[106] = -1;
  this->skillFollowEffects[107] = -1;
  this->skillFollowEffects[108] = -1;
  this->skillFollowEffects[109] = -1;
  this->skillFollowEffects[110] = -1;
  this->skillFollowEffects[111] = -1;
  this->skillFollowEffects[112] = -1;
  this->skillFollowEffects[113] = -1;
  this->skillFollowEffects[114] = -1;
  this->skillFollowEffects[141] = -1;
  this->skillFollowEffects[143] = -1;
  this->skillFollowEffects[153] = 170;
  this->skillFollowEffects[159] = 181;
  this->skillFollowEffects[192] = 182;
  this->skillFollowEffects[158] = -1;
  this->skillFollowEffects[160] = -1;
  this->skillFollowEffects[161] = -1;
  this->skillFollowEffects[162] = -1;
  this->skillFollowEffects[163] = -1;
  this->skillFollowEffects[164] = -1;
  this->skillFollowEffects[165] = -1;
  this->skillFollowEffects[166] = -1;
  this->skillFollowEffects[167] = -1;
  this->skillFollowEffects[168] = -1;
  this->skillFollowEffects[169] = -1;
  this->skillFollowEffects[171] = 186;
  this->skillFollowEffects[172] = 191;
  this->skillFollowEffects[173] = -1;
  this->skillFollowEffects[174] = -1;
  this->skillFollowEffects[175] = -1;
  this->skillFollowEffects[176] = 125;
  this->skillFollowEffects[177] = -1;
  this->skillFollowEffects[178] = 193;
  this->skillFollowEffects[663] = -1;
  this->skillFollowEffects[179] = 194;
  this->skillFollowEffects[180] = 195;
  this->skillFollowEffects[181] = 196;
  this->skillFollowEffects[182] = 197;
  this->skillFollowEffects[183] = -1;
  this->skillFollowEffects[184] = 51;
  this->skillFollowEffects[185] = 147;
  this->skillFollowEffects[186] = 49;
  this->skillFollowEffects[654] = 49;
  this->skillFollowEffects[662] = -1;
  this->skillFollowEffects[187] = 52;
  this->skillFollowEffects[188] = 192;
  this->skillFollowEffects[189] = 152;
  this->skillFollowEffects[190] = 184;
  this->skillFollowEffects[347] = -1;
  this->skillFollowEffects[191] = 198;
  this->skillFollowEffects[199] = 216;
  this->skillFollowEffects[200] = 217;
  this->skillFollowEffects[202] = 212;
  this->skillFollowEffects[2210] = 216;
  this->skillFollowEffects[267] = 1;
  this->skillFollowEffects[273] = 1;
  this->skillFollowEffects[156] = 152;
  this->skillFollowEffects[272] = 122;
  this->skillFollowEffects[2327] = -1;
  this->skillFollowEffects[2329] = 1;
  this->skillFollowEffects[2518] = 1;
  this->skillFollowEffects[371] = 1;
  this->skillFollowEffects[372] = 1;
  this->skillFollowEffects[381] = 115;
  this->skillFollowEffects[382] = 1;
  this->skillFollowEffects[394] = 1;
  this->skillFollowEffects[397] = 81;
  this->skillFollowEffects[400] = -1;
  this->skillFollowEffects[485] = -1;
  this->skillFollowEffects[1001] = 1;
  this->skillFollowEffects[1016] = 2;
  this->skillFollowEffects[534] = 49;
  this->skillFollowEffects[537] = 51;
  this->skillFollowEffects[2038] = -1;
  this->skillFollowEffects[2246] = -1;
  this->skillFollowEffects[2237] = -1;
  this->skillFollowEffects[2033] = 1;
  this->skillFollowEffects[2022] = 122;
  this->skillFollowEffects[2031] = 1;
  this->skillFollowEffects[2270] = -1;
  this->skillFollowEffects[2204] = 51;
  this->skillFollowEffects[2203] = 51;
  this->skillFollowEffects[2304] = 183;
  this->skillFollowEffects[2309] = -1;
  this->skillFollowEffects[2448] = 1;
  this->skillFollowEffects[2449] = 182;
  this->skillFollowEffects[736] = 182;
  this->skillFollowEffects[2447] = 51;
  this->skillFollowEffects[720] = 51;
  this->skillFollowEffects[723] = 51;
  this->skillFollowEffects[724] = -1;
  this->skillFollowEffects[722] = 1052;
  this->skillFollowEffects[721] = -1;
  this->skillFollowEffects[723] = 51;
  this->skillFollowEffects[742] = 1;
  this->skillFollowEffects[757] = -1;
  this->skillFollowEffects[768] = -1;
  this->skillFollowEffects[5215] = 1737;
  this->skillFollowEffects[5214] = 1740;
  this->skillFollowEffects[5220] = 1744;
  this->skillFollowEffects[5233] = 1749;
  this->skillFollowEffects[5234] = 1737;
  this->skillFollowEffects[5235] = 1759;
  this->skillFollowEffects[5236] = 1759;
  this->skillFollowEffects[5237] = 1784;
  this->skillFollowEffects[5287] = 1838;
  this->skillFollowEffects[5277] = 1848;
  this->skillFollowEffects[5298] = 1842;
  this->skillFollowEffects[5295] = 1939;
  this->skillFollowEffects[5296] = 1886;
  this->skillFollowEffects[5241] = 1990;
  this->skillFollowEffects[5244] = 1997;
  this->skillFollowEffects[5225] = 1858;
  this->skillFollowEffects[5226] = 1858;
  this->skillFollowEffects[5245] = 2053;
  this->skillFollowEffects[5249] = 2080;
  this->skillFollowEffects[5250] = 2082;
  this->skillFollowEffects[5294] = 1866;
  this->skillFollowEffects[5289] = 1914;
  this->skillFollowEffects[5314] = 1967;
  this->skillFollowEffects[5329] = 1970;
  this->skillFollowEffects[5316] = 2017;
  this->skillFollowEffects[5382] = 2016;
  this->skillFollowEffects[8457] = 2012;
  this->skillFollowEffects[8448] = 2023;
  this->skillFollowEffects[5369] = 2030;
  this->skillFollowEffects[5371] = 2034;
  this->skillFollowEffects[8445] = 2039;
  this->skillFollowEffects[5370] = 2045;
  this->skillFollowEffects[5372] = 2059;
  this->skillFollowEffects[5357] = 2063;
  this->skillFollowEffects[5319] = 2093;
  this->skillFollowEffects[8451] = 2102;
  this->skillFollowEffects[8454] = 2107;
  this->skillFollowEffects[5383] = 2111;
  this->skillFollowEffects[5320] = 1967;
  this->skillFollowEffects[5321] = 2131;
  this->skillFollowEffects[5373] = 2137;
  this->skillFollowEffects[5389] = 2141;
  this->skillFollowEffects[5392] = 2144;
  this->skillFollowEffects[5393] = 2147;
  this->skillFollowEffects[5390] = 2150;
  this->skillFollowEffects[5391] = 2153;
  this->skillFollowEffects[5315] = 2156;
  this->skillFollowEffects[5343] = 2207;
  this->skillFollowEffects[5310] = 2207;
  this->skillFollowEffects[5340] = 2215;
  this->skillFollowEffects[5307] = 2215;
  this->skillFollowEffects[5342] = 2223;
  this->skillFollowEffects[5309] = 2223;
  this->skillFollowEffects[5341] = 2231;
  this->skillFollowEffects[5308] = 2231;
  this->skillFollowEffects[5384] = 2253;
  this->skillFollowEffects[5385] = 2251;
  this->skillFollowEffects[783] = 2304;
  this->skillFollowEffects[780] = 2308;
  this->skillFollowEffects[8054] = 2325;
  this->skillFollowEffects[8048] = 2328;
  this->skillFollowEffects[8047] = 2330;
  this->skillFollowEffects[8056] = 2336;
  this->skillFollowEffects[8050] = 2325;
  this->skillFollowEffects[8044] = 2342;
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
