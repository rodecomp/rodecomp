#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Network/Packets/NoticeEnums.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/World/World.h"
#include "File/File.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Chat/UINewChatWnd.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <list>
#include <string>
#include <windows.h>
#include <timeapi.h>

namespace {

struct SkillOwnerPacket {
  /* 0000 */ std::int16_t opcode;
  /* 0002 */ std::uint32_t aid;
};

#pragma pack(push, 1)
struct ActionRequestPacket {
  /* 0000 */ std::int16_t opcode;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ std::uint32_t target;
  /* 000A */ unsigned char action;
};
#pragma pack(pop)

static_assert(sizeof(ActionRequestPacket) == 11);

// INLINED
bool IsHomunAid(std::uint32_t aid) {
  return aid != INVALID_AID && aid == g_session.m_homunAid;
}

// INLINED
bool IsMercenaryAid(std::uint32_t aid) {
  return aid != INVALID_AID && aid == g_session.m_mercenaryAid;
}

// INLINED
bool IsLocalPlayerAid(std::uint32_t aid) {
  CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
  if (!player) {
    return false;
  }
  return player->GetGdid() == static_cast<int>(aid);
}

// INLINED
bool IsFirstSkillRange(unsigned id) {
  return id - 8000u <= 60;
}

// INLINED
bool IsOtherSkillRange(unsigned id) {
  return id - 8200u <= 41 || id - 8400u <= 57;
}

}

// OFFSET: 0x00D9E3F0
// FUNCTION: fn_22327
CMercenaryAI::CMercenaryAI(int kind) : state(nullptr), actionStarted(0), actionDuration(0), kind(kind), lastTick(0) {
}

// OFFSET: 0x00D9E430
// FUNCTION: fn_22328
CMercenaryAI::~CMercenaryAI() {
  if (this->state) {
    lua_close(this->state);
    this->state = nullptr;
  }
}

// OFFSET: 0x00D9E500
// FUNCTION: fn_22330
int ClampTargetAttackRange(std::uint32_t aid, int distance) {
  CGameActor* actor = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(aid);
  if (actor) {
    CGameActor* target = static_cast<CGameActor*>(
      g_modeMgr.GetGameMode()->scene->GetGameActorByAID(static_cast<std::uint32_t>(actor->homunMsg.target))
    );
    if (target) {
      if (distance < target->GetNpcLocationRadius()) {
        distance = target->GetNpcLocationRadius();
      }
    }
  }
  return distance;
}

// OFFSET: 0x00D9E570
// FUNCTION: fn_22331
void CMercenaryAI::Shutdown() {
  if (this->state) {
    lua_close(this->state);
    this->state = nullptr;
  }
}

// OFFSET: 0x00D9E590
// FUNCTION: fn_22332
int CMercenaryAI::Load(const char* path) {
  if (!path) {
    return 1;
  }

  if (this->state) {
    lua_close(this->state);
    this->state = nullptr;
  }

  this->state = luaL_newstate();
  if (!this->state) {
    return 2;
  }

  luaL_openlibs(this->state);
  this->RegisterFunctions();

  if (luaL_loadfile(this->state, path) == 0) {
    if (lua_pcall(this->state, 0, 0, 0) == 0) {
      return 0;
    }
  }

  char message[1024];
  sprintf(message, "%s\n", lua_tostring(this->state, -1));
  MessageBoxA(nullptr, message, "AI.lua error", 0);
  return 3;
}

// OFFSET: 0x00D9E690
// FUNCTION: fn_22333
int CMercenaryAI::Process(std::uint32_t aid) {
  char message[1024];

  CGameActor* actor = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(aid);
  if (actor->render.state == ST_ATTACK || actor->render.state == ST_SKILL) {
    if (!actor->render.isMotionFinished) {
      return 0;
    }
    actor->SetState(ST_STAND, 1);
  }

  if (this->actionStarted == 0) {
    int actionState = ST_STAND;
    if (this->kind == 0) {
      actionState = g_session.m_homunActionState;
    } else if (this->kind == 1) {
      actionState = g_session.m_mercenaryActionState;
    }

    if (actionState != ST_STAND && this->kind == 0) {
      this->actionStarted = GetTickCount();
      if (actionState == ST_FEED) {
        if (g_session.m_homunJob >= JT_MER_EIRA && g_session.m_homunJob <= JT_MER_ELEANOR) {
          actor->SetAction(0x30, 4, MT_LOOP);
        } else {
          actor->SetAction(0x38, 4, MT_LOOP);
        }
        this->actionDuration = 3000;
      }
      return 0;
    }
  } else if (GetTickCount() - this->actionStarted > this->actionDuration) {
    actor->SetState(ST_STAND, 1);
    if (this->kind == 0) {
      g_session.m_homunActionState = ST_STAND;
    } else if (this->kind == 1) {
      g_session.m_mercenaryActionState = ST_STAND;
    }
    this->actionStarted = 0;
    this->actionDuration = 0;
  }

  std::uint32_t now = GetTickCount();
  if (now - this->lastTick < 140) {
    return 0;
  }

  this->lastTick = now;
  if (!this->state) {
    return 0;
  }

  lua_getglobal(this->state, "AI");
  lua_pushnumber(this->state, aid);
  if (lua_pcall(this->state, 1, 0, 0) == 0) {
    return 0;
  }

  sprintf(message, "%s\n", lua_tostring(this->state, -1));
  MessageBoxA(nullptr, message, "AI.lua error", 0);
  this->Shutdown();
  return 1;
}

int AiGetActors(lua_State* state);
int AiTrace(lua_State* state);
int AiGetTick(lua_State* state);
int AiSkillGround(lua_State* state);
int AiIsMonster(lua_State* state);
int AiTraceAI(lua_State* state);
int AiMoveToOwner(lua_State* state);
int AiMove(lua_State* state);
int AiGetMsg(lua_State* state);
int AiGetResMsg(lua_State* state);
int AiSkillObject(lua_State* state);
int AiHomunGetV(lua_State* state);
int AiMercenaryGetV(lua_State* state);
int AiHomunAttack(lua_State* state);
int AiMercenaryAttack(lua_State* state);
int AiTraceValue(lua_State* state);

// OFFSET: 0x00D9E890
// FUNCTION: fn_22334
void CMercenaryAI::RegisterFunctions() {
  lua_register(this->state, "GetActors", AiGetActors);
  lua_register(this->state, "Trace", AiTrace);
  lua_register(this->state, "GetTick", AiGetTick);
  lua_register(this->state, "SkillGround", AiSkillGround);
  lua_register(this->state, "IsMonster", AiIsMonster);
  lua_register(this->state, "TraceAI", AiTraceAI);
  lua_register(this->state, "MoveToOwner", AiMoveToOwner);
  lua_register(this->state, "Move", AiMove);
  lua_register(this->state, "GetMsg", AiGetMsg);
  lua_register(this->state, "GetResMsg", AiGetResMsg);
  lua_register(this->state, "SkillObject", AiSkillObject);

  if (this->kind == 0) {
    lua_register(this->state, "GetV", AiHomunGetV);
    lua_register(this->state, "Attack", AiHomunAttack);
  } else if (this->kind == 1) {
    lua_register(this->state, "GetV", AiMercenaryGetV);
    lua_register(this->state, "Attack", AiMercenaryAttack);
  }

  lua_register(this->state, "TraceValue", AiTraceValue);
}

// OFFSET: 0x00D9EAB0
// FUNCTION: fn_48649
void CMercenaryAI::SetMyEnemy(int id) {
  lua_pushnumber(this->state, id);
  lua_setglobal(this->state, "MyEnumy");
}

// OFFSET: 0x00D9EAF0
// FUNCTION: fn_22335
int AiHomunAttack(lua_State* state) {
  if (static_cast<int>(g_session.m_options.Get(17)) > 0) {
    return 0;
  }

  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  std::uint32_t target = static_cast<std::uint32_t>(luaL_checknumber(state, 2));
  if (!g_session.IsHomunAid(aid)) {
    return 0;
  }
  if (g_session.m_mercenaryAid != 0 && g_session.IsMercenaryAid(target)) {
    return 0;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGameActor* actor = mode->scene->GetGameActorByAID(aid);
  CGameActor* targetActor = mode->scene->GetGameActorByAID(target);
  if (!actor || !targetActor) {
    return 0;
  }
  if (IsInvisible(targetActor->GetStateFlags()) || IsHiding(targetActor->GetStateFlags()) || IsCloaking(targetActor->GetStateFlags())) {
    return 0;
  }

  // GLOBAL: gl_24908
  static std::uint32_t lastHomunAttackTime;
  if (g_session.m_homunStats[7] + lastHomunAttackTime < timeGetTime()) {
    ActionRequestPacket packet;
    packet.opcode = ID_CZ_REQUEST_ACTNPC;
    packet.aid = aid;
    packet.target = target;
    packet.action = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.opcode), &packet);
    lastHomunAttackTime = timeGetTime();
  }

  return 0;
}

// OFFSET: 0x00D9ECA0
// FUNCTION: fn_22336
int AiMercenaryAttack(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  std::uint32_t target = static_cast<std::uint32_t>(luaL_checknumber(state, 2));
  if (!g_session.IsMercenaryAid(aid)) {
    return 0;
  }
  if (g_session.m_homunAid != 0 && g_session.IsHomunAid(target)) {
    return 0;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGameActor* actor = mode->scene->GetGameActorByAID(aid);
  CGameActor* targetActor = mode->scene->GetGameActorByAID(target);
  if (!actor || !targetActor) {
    return 0;
  }
  if (IsInvisible(targetActor->GetStateFlags()) || IsHiding(targetActor->GetStateFlags()) || IsCloaking(targetActor->GetStateFlags())) {
    return 0;
  }

  // GLOBAL: gl_24909
  static std::uint32_t lastAttackTime;
  if (static_cast<std::uint32_t>(g_session.m_mercenaryStats[7]) + lastAttackTime < timeGetTime()) {
    ActionRequestPacket packet;
    packet.opcode = ID_CZ_REQUEST_ACTNPC;
    packet.aid = aid;
    packet.target = target;
    packet.action = 0;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.opcode), &packet);
    lastAttackTime = timeGetTime();
  }

  return 0;
}

// OFFSET: 0x00D9EE10
// FUNCTION: fn_22337
int AiGetActors(lua_State* state) {
  CWorld* world = g_modeMgr.GetGameMode()->scene;
  lua_newtable(state);

  int index = 1;
  for (std::list<CGameActor*>::iterator it = world->actors.begin(); it != world->actors.end(); ++it) {
    int key = index++;
    int accountId = static_cast<int>((*it)->render.accountId);
    lua_pushnumber(state, key);
    lua_pushnumber(state, accountId);
    lua_settable(state, -3);
  }

  int playerAid = static_cast<int>(g_session.m_aid);
  lua_pushnumber(state, index);
  lua_pushnumber(state, playerAid);
  lua_settable(state, -3);
  return 1;
}

// OFFSET: 0x00D9F270
// FUNCTION: fn_22340
int AiGetTick(lua_State* state) {
  lua_pushnumber(state, GetTickCount());
  return 1;
}

// OFFSET: 0x00D9F2B0
// FUNCTION: fn_22341
int AiHomunGetV(lua_State* state) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  int property = static_cast<int>(luaL_checknumber(state, 1));
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 2));

  CGameActor* actor = nullptr;
  if (aid == g_session.m_aid) {
    actor = mode->scene->player;
  } else {
    actor = mode->scene->GetGameActorByAID(aid);
  }

  switch (property) {
  case V_OWNER:
    lua_pushnumber(state, static_cast<double>(g_session.m_aid));
    return 1;

  case V_POSITION:
  case V_POSITION_APPLY_SKILLATTACKRANGE: {
    if (!actor) {
      lua_pushnumber(state, -1.0);
      lua_pushnumber(state, -1.0);
      return 2;
    }

    if (aid != g_session.m_aid && (IsInvisible(actor->GetStateFlags()) || IsHiding(actor->GetStateFlags()) || IsCloaking(actor->GetStateFlags()))) {
      lua_pushnumber(state, -1.0);
      lua_pushnumber(state, -1.0);
      return 2;
    }

    int cellX, cellY;
    mode->WorldCell(actor->placement.position.x, actor->placement.position.z, cellX, cellY);

    int skillId = 0;
    int skillLevel = 0;
    if (property == V_POSITION_APPLY_SKILLATTACKRANGE) {
      skillId = static_cast<int>(luaL_checknumber(state, 3));
      skillLevel = static_cast<int>(luaL_checknumber(state, 4));
    }

    std::uint32_t homunAid = g_session.m_homunAid;
    if (actor->render.accountId != g_session.m_aid && !g_session.IsCompanionAid(actor->render.accountId)) {
      int targetX, targetY;
      CGameActor* targetActor = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(homunAid);
      if (targetActor) {
        g_modeMgr.GetGameMode()->WorldCell(targetActor->placement.position.x, targetActor->placement.position.z, targetX, targetY);

        int range = 0;
        if (skillId != 0) {
          range = g_modeMgr.GetGameMode()->GetSkillAttackRange(skillId, skillLevel);
        }

        int clamped = ClampTargetAttackRange(g_session.m_homunAid, range);
        if (clamped > 0) {
          const float dx = static_cast<float>(targetX - cellX);
          const float dy = static_cast<float>(cellY - targetY);
          const float angle = std::acos((1.0f / SquareRoot(dy * dy + dx * dx)) * dx);
          cellX = static_cast<int>(static_cast<float>(cellX) + ClientCos(angle) * static_cast<float>(clamped));
          const float sine = -ClientSin(angle);
          const float offsetY = sine * static_cast<float>(clamped);
          cellY = static_cast<int>(static_cast<float>(cellY) + offsetY);

          if (!g_modeMgr.GetGameMode()->IsValidCell(cellX, cellY)) {
            if (!g_modeMgr.GetGameMode()->GetClosestValidCell(&cellX, &cellY)) {
              cellX = targetX;
              cellY = targetY;
            }
          }
        }
      }
    }

    lua_pushnumber(state, cellX);
    lua_pushnumber(state, cellY);
    return 2;
  }

  case V_TYPE:
    return 1;

  case V_MOTION:
    lua_pushnumber(state, !actor ? -1.0 : static_cast<double>(actor->render.state));
    return 1;

  case V_ATTACKRANGE:
    if (!actor || g_session.m_homunAttackRange == 0) {
      lua_pushnumber(state, -1.0);
      return 1;
    } else {
      lua_pushnumber(state, static_cast<double>(g_session.m_homunAttackRange));
      return 1;
    }

  case V_TARGET:
    if (!actor) {
      lua_pushnumber(state, -1.0);
      return 1;
    } else {
      lua_pushnumber(state, static_cast<int>(actor->hitTargetAid));
      return 1;
    }

  case V_SKILLATTACKRANGE:
  case V_SKILLATTACKRANGE_LEVEL: {
    std::uint32_t skillId = static_cast<std::uint32_t>(luaL_checknumber(state, 3));
    CSkillInfo skill = g_session.LookupHomunSkill(skillId);
    double result;
    if (skill.available) {
      int range = skill.range;
      if (property == V_SKILLATTACKRANGE_LEVEL) {
        int level = static_cast<int>(luaL_checknumber(state, 4));
        range = g_modeMgr.GetGameMode()->GetSkillAttackRange(skillId, level);
      }
      std::uint32_t homunAid = g_session.m_homunAid;
      result = static_cast<double>(ClampTargetAttackRange(homunAid, range));
    } else {
      result = 1.0;
    }
    lua_pushnumber(state, result);
    return 1;
  }

  case V_HOMUNTYPE:
    if (!actor) {
      lua_pushnumber(state, -1.0);
      return 1;
    } else {
      lua_pushnumber(state, static_cast<double>(actor->GetEffectiveJob(-1) % 6000));
      return 1;
    }

  case V_HP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.hp));
      return 1;
    } else if (g_session.IsHomunAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.m_homunHp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  case V_SP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.m_sp));
      return 1;
    } else if (g_session.IsHomunAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.m_homunSp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  case V_MAXHP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.maxHp));
      return 1;
    } else if (g_session.IsHomunAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.m_homunMaxHp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  case V_MAXSP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.m_maxSp));
      return 1;
    } else if (g_session.IsHomunAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.homunMaxSp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  default:
    return 0;
  }
}

// OFFSET: 0x00D9F8E0
// FUNCTION: fn_22342
int AiMercenaryGetV(lua_State* state) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  int property = static_cast<int>(luaL_checknumber(state, 1));
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 2));

  CGameActor* actor = nullptr;
  if (aid == g_session.m_aid) {
    actor = mode->scene->player;
  } else {
    actor = mode->scene->GetGameActorByAID(aid);
  }

  switch (property) {
  case V_OWNER:
    lua_pushnumber(state, static_cast<double>(g_session.m_aid));
    return 1;

  case V_POSITION:
  case V_POSITION_APPLY_SKILLATTACKRANGE: {
    if (!actor) {
      lua_pushnumber(state, -1.0);
      lua_pushnumber(state, -1.0);
      return 2;
    }

    if (aid != g_session.m_aid && (IsInvisible(actor->GetStateFlags()) || IsHiding(actor->GetStateFlags()) || IsCloaking(actor->GetStateFlags()))) {
      lua_pushnumber(state, -1.0);
      lua_pushnumber(state, -1.0);
      return 2;
    }

    int cellX, cellY;
    mode->WorldCell(actor->placement.position.x, actor->placement.position.z, cellX, cellY);

    int skillId = 0;
    int skillLevel = 0;
    if (property == V_POSITION_APPLY_SKILLATTACKRANGE) {
      skillId = static_cast<int>(luaL_checknumber(state, 3));
      skillLevel = static_cast<int>(luaL_checknumber(state, 4));
    }

    std::uint32_t mercAid = g_session.m_mercenaryAid;
    if (actor->render.accountId != g_session.m_aid && !g_session.IsCompanionAid(actor->render.accountId)) {
      int targetX, targetY;
      CGameActor* targetActor = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(mercAid);
      if (targetActor) {
        g_modeMgr.GetGameMode()->WorldCell(targetActor->placement.position.x, targetActor->placement.position.z, targetX, targetY);

        int range = 0;
        if (skillId != 0) {
          range = g_modeMgr.GetGameMode()->GetSkillAttackRange(skillId, skillLevel);
        }

        int clamped = ClampTargetAttackRange(g_session.m_homunAid, range);
        if (clamped > 0) {
          const float dx = static_cast<float>(targetX - cellX);
          const float dy = static_cast<float>(cellY - targetY);
          const float dist = SquareRoot(dy * dy + dx * dx);
          const float angle = std::acos((1.0f / dist) * dx);
          cellX = static_cast<int>(static_cast<float>(cellX) + ClientCos(angle) * static_cast<float>(clamped));
          const float sine = -ClientSin(angle);
          const float offsetY = sine * static_cast<float>(clamped);
          cellY = static_cast<int>(static_cast<float>(cellY) + offsetY);

          if (!g_modeMgr.GetGameMode()->IsValidCell(cellX, cellY)) {
            if (!g_modeMgr.GetGameMode()->GetClosestValidCell(&cellX, &cellY)) {
              cellX = targetX;
              cellY = targetY;
            }
          }
        }
      }
    }

    lua_pushnumber(state, cellX);
    lua_pushnumber(state, cellY);
    return 2;
  }

  case V_TYPE:
    return 1;

  case V_MOTION:
    lua_pushnumber(state, !actor ? -1.0 : static_cast<double>(actor->render.state));
    return 1;

  case V_ATTACKRANGE:
    if (!actor || g_session.m_mercenaryAttackRange == 0) {
      lua_pushnumber(state, -1.0);
      return 1;
    } else {
      lua_pushnumber(state, static_cast<double>(g_session.m_mercenaryAttackRange));
      return 1;
    }

  case V_TARGET:
    if (!actor || actor->render.state == ST_DEAD) {
      lua_pushnumber(state, -1.0);
      return 1;
    } else {
      lua_pushnumber(state, static_cast<int>(actor->hitTargetAid));
      return 1;
    }

  case V_SKILLATTACKRANGE:
  case V_SKILLATTACKRANGE_LEVEL: {
    std::uint32_t skillId = static_cast<std::uint32_t>(luaL_checknumber(state, 3));
    CSkillInfo skill = g_session.LookupMercSkill(skillId);
    double result;
    if (skill.available) {
      int range = skill.range;
      if (property == V_SKILLATTACKRANGE_LEVEL) {
        int level = static_cast<int>(luaL_checknumber(state, 4));
        range = g_modeMgr.GetGameMode()->GetSkillAttackRange(skillId, level);
      }
      std::uint32_t mercAid = g_session.m_mercenaryAid;
      result = static_cast<double>(ClampTargetAttackRange(mercAid, range));
    } else {
      result = 1.0;
    }
    lua_pushnumber(state, result);
    return 1;
  }

  case V_MERTYPE:
    if (!actor) {
      lua_pushnumber(state, -1.0);
      return 1;
    } else {
      if (g_session.IsHirelingJob(actor->GetEffectiveJob(-1))) {
        lua_pushnumber(state, actor->GetEffectiveJob(-1) % 6017 + 1.0);
        return 1;
      } else {
        lua_pushnumber(state, 1.0);
        return 1;
      }
    }

  case V_HP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.hp));
      return 1;
    } else if (g_session.IsMercenaryAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.m_mercenaryHp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  case V_SP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.m_sp));
      return 1;
    } else if (g_session.IsMercenaryAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.m_mercenarySp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  case V_MAXHP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.maxHp));
      return 1;
    } else if (g_session.IsMercenaryAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.m_mercenaryMaxHp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  case V_MAXSP:
    if (aid == g_session.m_aid) {
      lua_pushnumber(state, static_cast<double>(g_session.m_maxSp));
      return 1;
    } else if (g_session.IsMercenaryAid(aid)) {
      lua_pushnumber(state, static_cast<double>(g_session.m_mercenaryMaxSp));
      return 1;
    } else {
      lua_pushnumber(state, -1.0);
      return 1;
    }

  default:
    return 0;
  }
}

// OFFSET: 0x00DA0630
// FUNCTION: fn_22348
int AiTrace(lua_State* state) {
  std::string text = luaL_checkstring(state, 1);
  return 0;
}

// OFFSET: 0x00DA0720
// FUNCTION: fn_22349
int AiTraceAI(lua_State* state) {
  if (!g_session.m_traceAi) {
    return 0;
  }

  const char* text = luaL_checkstring(state, 1);
  if (!text) {
    return 0;
  }

  // GLOBAL: gl_24844
  static std::string lastTraceMessage;
  if (lastTraceMessage == text) {
    return 0;
  }

  lastTraceMessage = text;
  std::string line = text;
  line.append("\n", 1);
  OutputDebugStringA(line.c_str());

  SYSTEMTIME localTime;
  GetLocalTime(&localTime);
  std::uint32_t date = ((localTime.wYear << 8 | static_cast<short>(localTime.wMonth)) << 8) | static_cast<short>(localTime.wDay);
  std::uint32_t time = ((localTime.wHour << 8 | static_cast<short>(localTime.wMinute)) << 8) | static_cast<short>(localTime.wSecond);

  CFile file;
  char path[256];
  GetCurrentDirectoryA(sizeof(path), path);
  char* data = std::strstr(path, "\\data");
  int size = 0;
  if (data) {
    std::memcpy(path, path, data - path);
  }
  std::strcat(path, "\\TraceAI.txt");

  char* buffer;
  if (file.Open(path, 0, true, false)) {
    size = file.GetSize();
    buffer = new char[size];
    file.Read(buffer, size);
    file.Close();
  }

  file.Open(path, 0x1001, true, false);
  if (size) {
    file.Write(buffer, size);
  }

  char stamp[256];
  const int year = date >> 16;
  const int month = (date >> 8) & 0xFF;
  const int day = date & 0xFF;
  const int hour = (time >> 16) & 0xFF;
  const int minute = (time >> 8) & 0xFF;
  const int second = time & 0xFF;
  sprintf(stamp, "%d년 %d월 %d일 %d시 %d분 %d초 ", year, month, day, hour, minute, second);
  file.Write(stamp, std::strlen(stamp));
  file.Write(text, std::strlen(text));
  file.Write("\r\n", 2);
  file.Close();
  if (size) {
    delete[] buffer;
  }

  return 0;
}

// OFFSET: 0x00DA0C70
// FUNCTION: fn_22350
int AiTraceValue(lua_State* state) {
  std::string text = luaL_checkstring(state, 1);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0xFFFF, CHAT_MESSAGE_GUILD, 0, 0);
  return 1;
}

// OFFSET: 0x00DA0D90
// FUNCTION: fn_22351
void AiSetTableNumber(lua_State* state, int key, int value) {
  lua_pushnumber(state, key);
  lua_pushnumber(state, value);
  lua_settable(state, -3);
}

namespace {

#pragma pack(push, 1)
struct MoveToOwnerPacket {
  /* 0000 */ std::int16_t opcode;
  /* 0002 */ std::uint32_t aid;
};
#pragma pack(pop)

static_assert(sizeof(MoveToOwnerPacket) == 6);

#pragma pack(push, 1)
struct MoveNpcPacket {
  /* 0000 */ std::int16_t opcode;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ unsigned char dest[3];
};
#pragma pack(pop)

static_assert(sizeof(MoveNpcPacket) == 9);

// INLINED
CGameActor* FindAiActor(std::uint32_t aid, int& index) {
  if (g_session.IsHomunAid(aid)) {
    index = 0;
  } else if (g_session.IsMercenaryAid(aid)) {
    index = 1;
  } else {
    return nullptr;
  }

  return g_modeMgr.GetGameMode()->scene->GetGameActorByAID(aid);
}

}

// OFFSET: 0x00D9EEF0
// FUNCTION: fn_22338
int AiGetMsg(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  int index;
  CGameActor* actor = FindAiActor(aid, index);
  if (!actor) {
    return 0;
  }

  AiMessage message = *actor->GetMsg2AI(index);
  lua_newtable(state);
  int key = 1;
  AiSetTableNumber(state, key, message.type);
  switch (message.type) {
  case MOVE_CMD:
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  case ATTACK_OBJECT_CMD:
    AiSetTableNumber(state, ++key, message.target);
    break;
  case ATTACK_AREA_CMD:
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  case PATROL_CMD:
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  case SKILL_OBJECT_CMD:
    AiSetTableNumber(state, ++key, message.level);
    AiSetTableNumber(state, ++key, message.skill);
    AiSetTableNumber(state, ++key, message.target);
    break;
  case SKILL_AREA_CMD:
    AiSetTableNumber(state, ++key, message.level);
    AiSetTableNumber(state, ++key, message.skill);
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  }

  message.type = NONE_CMD;
  actor->SetMsg2AI(&message, index);
  return 1;
}

// OFFSET: 0x00D9F0B0
// FUNCTION: fn_22339
int AiGetResMsg(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  int index;
  CGameActor* actor = FindAiActor(aid, index);
  if (!actor) {
    return 0;
  }

  AiMessage message = *actor->GetResMsg2AI(index);
  lua_newtable(state);
  int key = 1;
  AiSetTableNumber(state, key, message.type);
  switch (message.type) {
  case MOVE_CMD:
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  case ATTACK_OBJECT_CMD:
    AiSetTableNumber(state, ++key, message.target);
    break;
  case ATTACK_AREA_CMD:
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  case PATROL_CMD:
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  case SKILL_OBJECT_CMD:
    AiSetTableNumber(state, ++key, message.level);
    AiSetTableNumber(state, ++key, message.skill);
    AiSetTableNumber(state, ++key, message.target);
    break;
  case SKILL_AREA_CMD:
    AiSetTableNumber(state, ++key, message.level);
    AiSetTableNumber(state, ++key, message.skill);
    AiSetTableNumber(state, ++key, message.x);
    AiSetTableNumber(state, ++key, message.y);
    break;
  }

  message.type = NONE_CMD;
  actor->SetResMsg2AI(&message, index);
  return 1;
}

// OFFSET: 0x00D9FF50
// FUNCTION: fn_22343
int AiIsMonster(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  CGameMode* mode = g_modeMgr.GetGameMode();
  CGameActor* actor = mode->scene->GetGameActorByAID(aid);
  double result = 0.0;
  if (actor) {
    int job = actor->GetEffectiveJob(-1);
    if (((job > JT_MON_BEGIN && job < JT_MONSTER_LAST) ||
         static_cast<unsigned>(job - JT_EXTENDED_JOB_NAME_START) <= JT_EXTENDED_JOB_NAME_END - JT_EXTENDED_JOB_NAME_START - 1u) &&
        actor->objectType != NPC_PET_TYPE) {
      switch (actor->objectType) {
      case NPC_MERSOL_TYPE:
      case NPC_ELEMENTAL_TYPE:
      case NPC_ABR_TYPE:
      case NPC_BIONIC_TYPE:
        result = 0.0;
        break;
      default:
        result = 1.0;
        break;
      }
    } else if (g_session.IsPlayerJobId(job)) {
      CWorld* world = mode->scene;
      if (world->isPKZone || world->isEventPVPMode) {
        if (!g_session.IsPartyMember(actor->render.accountId, true)) {
          result = 1.0;
        }
      } else if (world->isSiegeMode) {
        if (!g_session.IsLocalPlayerAid(actor->GetGdid())) {
          result = 1.0;
        }
      }
    }

    if (result != 0.0 && (IsInvisible(actor->GetStateFlags()) || IsHiding(actor->GetStateFlags()) || IsCloaking(actor->GetStateFlags()))) {
      result = 0.0;
    }
  }

  lua_pushnumber(state, result);
  return 1;
}

// OFFSET: 0x00DA00D0
// FUNCTION: fn_22344
int AiMove(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  int x = static_cast<int>(luaL_checknumber(state, 2));
  int y = static_cast<int>(luaL_checknumber(state, 3));

  if (!g_session.IsHomunAid(aid) && !g_session.IsMercenaryAid(aid)) {
    return 0;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGameActor* actor = mode->scene->GetGameActorByAID(aid);
  if (!actor) {
    return 0;
  }

  if (!g_modeMgr.GetGameMode()->IsValidCell(x, y)) {
    if (!g_modeMgr.GetGameMode()->GetClosestValidCell(&x, &y)) {
      return 0;
    }
  }

  int actorX, actorY;
  MoveNpcPacket packet;
  mode->WorldCell(actor->placement.position.x, actor->placement.position.z, actorX, actorY);

  if (std::abs(x - actorX) + std::abs(y - actorY) > 24) {
    return 0;
  }

  packet.opcode = ID_CZ_REQUEST_MOVENPC;
  packet.aid = aid;
  packet.dest[0] = static_cast<unsigned char>(x >> 2);
  packet.dest[1] = static_cast<unsigned char>(((y >> 4) & 0x3F) | (x << 6));
  packet.dest[2] = static_cast<unsigned char>(y << 4);

  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.opcode), &packet);
  return 0;
}

// OFFSET: 0x00DA0260
// FUNCTION: fn_22345
int AiMoveToOwner(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  if (!g_session.IsHomunAid(aid) && !g_session.IsMercenaryAid(aid)) {
    return 0;
  }

  MoveToOwnerPacket packet;
  if (g_modeMgr.GetGameMode()->scene->GetGameActorByAID(aid)) {
    packet.opcode = ID_CZ_REQUEST_MOVETOOWNER;
    packet.aid = aid;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.opcode), &packet);
  }

  return 0;
}

// OFFSET: 0x00DA0300
// FUNCTION: fn_22346
int AiSkillGround(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  int skillArgs[4];
  skillArgs[0] = static_cast<int>(luaL_checknumber(state, 3));
  skillArgs[1] = static_cast<int>(luaL_checknumber(state, 4));
  skillArgs[2] = static_cast<int>(luaL_checknumber(state, 5));
  skillArgs[3] = static_cast<int>(luaL_checknumber(state, 2));

  if (!g_session.IsHomunAid(aid) && !g_session.IsMercenaryAid(aid)) {
    return 0;
  }
  if (!g_session.IsHomunculusSkill(static_cast<unsigned>(skillArgs[0])) && !g_session.IsMercenarySkill(static_cast<unsigned>(skillArgs[0]))) {
    return 0;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGameActor* actor = mode->scene->GetGameActorByAID(aid);
  if (actor->render.state == ST_MOVE || actor->render.state == ST_STAND || actor->render.state == ST_DAMAGE) {
    mode->SendMsg(MM_USE_SKILL_TOGROUND, reinterpret_cast<int>(skillArgs), 0, 0, 0);
  }
  mode->SendMsg(MM_SETLOCKONMOUSE, 0, 0, 0, 0);
  return 0;
}

// OFFSET: 0x00DA0420
// FUNCTION: fn_22347
int AiSkillObject(lua_State* state) {
  std::uint32_t aid = static_cast<std::uint32_t>(luaL_checknumber(state, 1));
  unsigned int level = static_cast<unsigned int>(luaL_checknumber(state, 2));
  std::uint32_t skillId = static_cast<std::uint32_t>(luaL_checknumber(state, 3));
  std::uint32_t target = static_cast<std::uint32_t>(luaL_checknumber(state, 4));

  CSkillInfo skill = g_session.LookupSkill(skillId);
  if (!skill.available) {
    return 0;
  }

  if (!g_session.IsHomunAid(aid) && !g_session.IsMercenaryAid(aid)) {
    return 0;
  }

  if (!g_session.IsHomunculusSkill(skillId) && !g_session.IsMercenarySkill(skillId)) {
    return 0;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGameActor* targetActor = nullptr;
  if (target == g_session.m_aid) {
    targetActor = mode->scene->player;
  } else {
    targetActor = mode->scene->GetGameActorByAID(target);
    if (targetActor) {
      if (IsInvisible(targetActor->GetStateFlags()) || IsHiding(targetActor->GetStateFlags()) || IsCloaking(targetActor->GetStateFlags())) {
        return 0;
      }
    }
  }

  CGameActor* actor = mode->scene->GetGameActorByAID(aid);
  if (targetActor && (actor->render.state == ST_MOVE || actor->render.state == ST_STAND || actor->render.state == ST_DAMAGE)) {
    mode->SendMsg(MM_USE_SKILL, skillId, target, level, 0);
  }
  mode->SendMsg(MM_SETLOCKONMOUSE, 0, 0, 0, 0);

  if (IsSupportSkill(skillId)) {
    lua_pushnumber(state, 1.0);
    return 1;
  }

  return 0;
}
