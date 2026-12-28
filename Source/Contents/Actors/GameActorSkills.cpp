#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Skills/SkillId.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Effects/Core/MsgEffect.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Resource/Sprites/ActionResource.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include <cstdint>
#include <vector>
#include <windows.h>
#include <timeapi.h>

// GLOBAL: gl_24798
int g_multiHitInterval = 200;

// OFFSET: 0x00CC8970
// FUNCTION: fn_21194
void CGameActor::PlayGroundSkillEffect(int sender, const int* skill, int argument3, int argument4) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const int level = skill[4];
  const int skillId = skill[0];
  int effectId;
  int motion;
  g_session.GetSkillActionInfo2(skillId, effectId, motion);
  float x;
  float z;
  mode->CellCenter(skill[2], skill[3], x, z);
  const float height = mode->scene->terrain->Height(x, z);
  this->hitTargetAid = 0;

  switch (skillId) {
  case WZ_METEOR:
  case NPC_RAINOFMETEOR:
  case NPC_LOCKON_LASER_ATK:
  case SU_CN_METEOR:
  case SU_CN_METEOR2:
  case AG_VIOLENT_QUAKE_ATK:
  case AG_ALL_BLOOM_ATK:
  case AG_ALL_BLOOM_ATK2:
  case AG_ASTRAL_STRIKE_ATK:
  case AG_CRIMSON_ARROW_ATK: {
    CActRes* action = this->GetActRes();
    this->render.previousAnimation = 0x58;
    this->render.curMotion = action->FrameCount(0x58) - 1;
    break;
  }
  default:
    if (CSkillActionMgr::GetInstance()->UseGroundSkillLastFrame(skillId) == true) {
      this->render.previousAnimation = 0x58;
      CActRes* action = this->GetActRes();
      if (action != nullptr) {
        this->render.curMotion = action->FrameCount(0x58) - 1;
      }
    } else {
      this->Face(x, z);
      this->SetState(motion, 1);
    }
    break;
  }

  if (g_session.PlaySkillGroundEffect(skillId, vector3d{x, height, z}) == true) {
    return;
  }

  switch (skillId) {
  case PR_MAGNUS: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_MAGNUS, EffectLifetime(EF_MAGNUS) + 10, 0);
    return;
  }
  case PR_SANCTUARY: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_SANCTUARY, EffectLifetime(EF_SANCTUARY) + 10, 0);
    return;
  }
  case WZ_HEAVENDRIVE: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_HEAVENSDRIVE, EffectLifetime(EF_HEAVENSDRIVE) + 10, 0);
    return;
  }
  case WZ_QUAGMIRE: {
    vector3d position{x, height, z};
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(0, EF_QUAGMIRE_VISUAL, position, 0, -1, 0, 0);
    } else {
      mode->LaunchDummyEffect(&position, EF_QUAGMIRE, EffectLifetime(EF_QUAGMIRE) + 10, 0);
    }
    return;
  }
  case WZ_VERMILION: {
    vector3d position{x, height, z};
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(0, EF_LORD_OF_VERMILLION_VISUAL, position, 0, -1, 0, 0);
    } else {
      mode->LaunchDummyEffect(&position, EF_LORD, EffectLifetime(EF_LORD) + 10, 0);
    }
    return;
  }
  case WZ_METEOR: {
    vector3d position{x, height, z};
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(0, EF_METEOR_STORM_VISUAL, position, 0, -1, 0, 0);
    } else {
      mode->LaunchDummyEffect(&position, EF_METEORSTORM, EffectLifetime(EF_METEORSTORM) + 10, 0);
    }
    return;
  }
  case HT_SKIDTRAP: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_SKIDTRAP, EffectLifetime(EF_SKIDTRAP) + 10, 0);
    return;
  }
  case HT_DETECTING: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_DETECTING, EffectLifetime(EF_DETECTING) + 10, 0);
    if (this->statusEffects[0] != 0) {
      const std::int64_t address = reinterpret_cast<int>(&position);
      this->statusEffects[0]->SendMsg(nullptr, AM_REQ_ATTACK, address, 0, 0, 0, 0, 0);
    }
    return;
  }
  case AS_VENOMDUST: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_VENOMDUST, EffectLifetime(EF_VENOMDUST) + 10, 0);
    return;
  }
  case BS_HAMMERFALL: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_CRASHEARTH, EffectLifetime(EF_CRASHEARTH) + 10, 0);
    return;
  }
  case WZ_ICEWALL: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_ICEWALL, EffectLifetime(EF_ICEWALL) + 10, 0);
    return;
  }
  case MG_THUNDERSTORM: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_THUNDERSTORM, EffectLifetime(EF_THUNDERSTORM) + 10, 0);
    return;
  }
  case PR_BENEDICTIO:
  case ALL_ANGEL_PROTECT: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_BENEDICTIO, EffectLifetime(EF_BENEDICTIO) + 10, 0);
    return;
  }
  case WZ_STORMGUST:
  case NPC_STORMGUST2: {
    vector3d position{x, height, z};
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      mode->LaunchDummyEffect(&position, EF_STORM_MIN, EffectLifetime(EF_STORMGUST) + 10, 0);
    } else {
      mode->LaunchDummyEffect(&position, EF_STORMGUST, EffectLifetime(EF_STORMGUST) + 10, 0);
    }
    break;
  }
  case BS_ADRENALINE:
  case BS_ADRENALINE2: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_HASTEUP, EffectLifetime(EF_HASTEUP) + 10, 0);
    return;
  }
  case SA_VOLCANO: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_VOLCANO, EffectLifetime(EF_VOLCANO) + 10, 0);
    return;
  }
  case SA_DELUGE: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_DELUGE, EffectLifetime(EF_DELUGE) + 10, 0);
    return;
  }
  case SA_VIOLENTGALE: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_VIOLENTGALE, EffectLifetime(EF_VIOLENTGALE) + 10, 0);
    return;
  }
  case SA_LANDPROTECTOR: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_LANDPROTECTOR, EffectLifetime(EF_LANDPROTECTOR) + 10, 0);
    return;
  }
  case CR_SLIMPITCHER: {
    g_soundMgr->PlayWave("assulter_attack.wav", 0.0f, -150.0f, 0.0f, 250, 40, 1.0f, 0);
    vector3d position{x, height, z};
    if (level < 6) {
      mode->LaunchDummyEffect(&position, EF_SLIM, EffectLifetime(EF_SLIM) + 10, 0);
    } else if (level < 10) {
      mode->LaunchDummyEffect(&position, EF_SLIM2, EffectLifetime(EF_SLIM2) + 10, 0);
    } else {
      mode->LaunchDummyEffect(&position, EF_SLIM3, EffectLifetime(EF_SLIM3) + 10, 0);
    }
    return;
  }
  case HW_GANBANTEIN: {
    g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_GANBANTEIN, EffectLifetime(EF_GANBANTEIN) + 10, 0);
    return;
  }
  case HW_GRAVITATION: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_GRAVITATION, 0x104, 0);
    g_soundMgr->PlayWave("effect\\wizard_earthspike.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    return;
  }
  case CR_CULTIVATION:
    this->LaunchEffect(EF_BEGINSPELL6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    return;
  case NJ_SUITON:
    g_soundMgr->PlayWave("effect\\수둔.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    return;
  case GS_GROUNDDRIFT:
    g_soundMgr->PlayWave("effect\\그라운드.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    return;
  case NPC_ICEEXPLO:
    this->LaunchEffect(EF_ICECRASH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    g_soundMgr->PlayWave("effect\\ef_frostdiver.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    return;
  case NPC_MAXPAIN_ATK:
    this->LaunchEffect(EF_MAXPAIN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    return;
  case NPC_RAYOFGENESIS:
  case LG_RAYOFGENESIS: {

    g_effectMgr->Spawn(0, EF_NEW_RAYOFGENESIS, vector3d{x, height, z}, 0, -1, 0, 0);
    g_soundMgr->PlayWave("effect\\LG_RAYOFGENESIS.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    return;
  }
  case NPC_RAINOFMETEOR: {
    vector3d raised{x, height, z};
    raised.y += 25.0f;
    g_effectMgr->Spawn(0, EF_NEW_METEORSTORM_BOTTOM, raised, 0, -1, 0, 0);
    g_effectMgr->Spawn(0, EF_NEW_METEORSTORM, raised, 0, -1, 0, 0);
    g_soundMgr->PlayWave("effect\\wizard_meteor.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    return;
  }
  case NPC_GROUNDDRIVE: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_NEW_HEAVENS_DRIVE, EffectLifetime(EF_NEW_HEAVENS_DRIVE) + 10, 0);
    return;
  }
  case NPC_LOCKON_LASER_ATK: {
    CEffect* effect = g_effectMgr->Spawn(0, EF_HAMMER_OF_GOD, x, height, z, 0, -1, 0, 0);
    if (effect != nullptr) {
      effect->AdvanceFrame(0.4f);
    }
    return;
  }
  case NC_COLDSLOWER: {
    CRagEffect* effect = this->LaunchEffect(EF_COLDTHROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect != nullptr) {
      vector3d position;
      position.x = x;
      position.z = z;
      position.y = height;
      effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
    }
    return;
  }
  case SO_DIAMONDDUST: {
    g_soundMgr->PlayWave("effect\\wl_jackfrost.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    vector3d position{x, height, z};
    if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
      g_effectMgr->Spawn(0, EF_MINEFFECT_DIAMONDDUST, position, 0, level, 0, 0);
      g_effectMgr->Spawn(0, EF_MINEFFECT_DIAMONDDUST_BOTTOM, position, 0, level, 0, 0);
    } else {
      g_effectMgr->Spawn(0, EF_NEW_DIAMONDDUST, position, 0, level, 0, 0);
      g_effectMgr->Spawn(0, EF_NEW_DIAMONDDUST_BOTTOM, position, 0, level, 0, 0);
    }
    return;
  }
  case NPC_MAGMA_ERUPTION:
  case NC_MAGMA_ERUPTION: {
    vector3d position{x, height, z};
    mode->LaunchDummyEffect(&position, EF_CRASHEARTH, EffectLifetime(EF_CRASHEARTH) + 10, 0);
    return;
  }
  case RL_HAMMER_OF_GOD: {

    g_effectMgr->Spawn(0, EF_HAMMER_OF_GOD, vector3d{x, height, z}, 0, -1, 0, 0);
    return;
  }
  case SU_CN_METEOR: {

    g_effectMgr->Spawn(0, EF_SU_CN_METEOR_FALL, vector3d{x, height, z}, 0, -1, 0, 0);
    return;
  }
  case SU_CN_METEOR2: {

    g_effectMgr->Spawn(0, EF_SU_CN_METEOR_FALL2, vector3d{x, height, z}, 0, -1, 0, 0);
    return;
  }
  case AG_VIOLENT_QUAKE_ATK: {

    g_effectMgr->Spawn(0, EF_VIOLENTQUAKE, vector3d{x, height, z}, 0, -1, 0, 0);
    return;
  }
  case AG_STRANTUM_TREMOR:
  case AG_TORNADO_STORM:
  case AG_FLORAL_FLARE_ROAD:
    this->SetFrameSequence(0x60, 1, 3, 0x60, 3, 1, 500, 0);
    return;
  case AG_ALL_BLOOM_ATK: {

    g_effectMgr->Spawn(0, EF_ALL_BLOOM_GROUND, vector3d{x, height, z}, 0, -1, 0, 0);
    return;
  }
  case WH_DEEPBLINDTRAP:
  case WH_SOLIDTRAP:
  case WH_SWIFTTRAP:
  case WH_FLAMETRAP:
    this->SetFrameSequence(0x18, 0, 2, 0x60, 2, 1, 500, 0);
    return;
  case ABC_ABYSS_STRIKE: {
    g_effectMgr->Spawn(0, EF_ABYSS_STRIKE, vector3d{x, height, z}, 0, -1, 0, 0);
    g_effectMgr->Spawn(0, EF_ABYSS_STRIKE_BOTTOM, vector3d{x, height, z}, 0, -1, 0, 0);
    CEffect* effect = g_effectMgr->Spawn(0, EF_ABYSS_STRIKE_GROUND, x, height, z, 0, -1, 0, 0);
    if (effect != nullptr) {
      effect->SetDelay(0x370);
    }
    effect = g_effectMgr->Spawn(0, EF_ABYSS_STRIKE_GROUND_BOTTOM, x, height, z, 0, -1, 0, 0);
    if (effect != nullptr) {
      effect->SetDelay(0x370);
    }
    return;
  }
  case ABC_ABYSS_SQUARE:
    this->SetFrameSequence(0x60, 0, 0, 0x60, 0, 1, 500, 0);
    return;
  default:
    return;
  }
}

// OFFSET: 0x00CCCAF0
// FUNCTION: fn_21199
void CGameActor::SetModifyFactorOfmotionSpeed(int value) {
  if (value > g_maxMoveSpeed) {
    value = g_maxMoveSpeed;
  }
  const float speed = static_cast<float>(value) / 432.0f;
  this->render.motionSpeedScale = speed;
  this->render.motionSpeed = speed;
}

// OFFSET: 0x00CC8230
// FUNCTION: fn_21193
__declspec(safebuffers) void CGameActor::ProcessHitMessage(CGameObject*, const ActorHitInfo* info, int, int) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  int type = info->type;
  this->hitTargetAid = info->targetAid;
  int damage = info->damage;
  int hitCount = info->hitCount;
  const int extraDamage = info->extraDamage;
  const int cellX = info->cellX;
  const int cellY = info->cellY;
  const int attackSpeed = info->attackSpeed;
  const int motionSpeed = info->motionSpeed;

  CGameActor* target;
  if (g_session.m_aid == this->hitTargetAid) {
    target = static_cast<CGameActor*>(mode->scene->player);
  } else {
    target = mode->scene->GetGameActorByAID(this->hitTargetAid);
    if (target == nullptr) {
      target = mode->scene->GetSkillByAID(this->hitTargetAid);
    }
  }

  float x;
  float z;
  if (target == nullptr) {
    const CRenderObject* player = static_cast<const CRenderObject*>(mode->scene->player);
    x = this->placement.position.x;
    z = this->placement.position.z;
    x -= player->placement.position.x - x;
    z -= player->placement.position.z - z;
  } else {
    x = target->placement.position.x;
    z = target->placement.position.z;
    target->GetEffectiveJob(-1);
  }

  if (hitCount <= 0) {
    hitCount = 1;
  } else if (hitCount > 36) {
    hitCount = 1;
  }

  if (type != DMG_MULTI_HIT && type != DMG_MULTI_HIT_ENDURE && type != DMG_MULTI_HIT_CRITICAL) {
    hitCount = 1;
  }

  damage /= hitCount;
  switch (type) {
    case DMG_NORMAL:
    case DMG_ENDURE:
    case DMG_MULTI_HIT:
    case DMG_MULTI_HIT_ENDURE:
    case DMG_CRITICAL:
    case DMG_LUCY_DODGE:
    case DMG_MULTI_HIT_CRITICAL: {
      if (this->isCounter != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_AUTOCOUNTER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (effect != nullptr) {
          effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0);
        }
        this->isCounter = 0;
      }

      this->SetModifyFactorOfmotionSpeed(attackSpeed);
      if (info->targetAid != this->render.accountId) {
        this->SetState(ST_ATTACK, 1);
      }

      this->Face(x, z);
      unsigned delay = static_cast<unsigned>(this->attackMotion * this->render.speed * 24.0f);
      if (this->GetEffectiveJob(-1) == JT_ARCHER_SKELETON || this->GetEffectiveJob(-1) == JT_G_ARCHER_SKELETON) {
        delay += 0xC0;
      } else if (this->GetEffectiveJob(-1) == JT_ARCHER_GUARDIAN || this->GetEffectiveJob(-1) == JT_BOW_GUARDIAN) {
        delay += 0x390;
      } else if (
        this->GetEffectiveJob(-1) == JT_KNIGHT_GUARDIAN || this->GetEffectiveJob(-1) == JT_SWORD_GUARDIAN || this->GetEffectiveJob(-1) == JT_SOLDIER_GUARDIAN
      ) {
        delay += 0x198;
      }

      int flag = -1;
      int action;
      switch (type) {
        case DMG_ENDURE:
        case DMG_MULTI_HIT_ENDURE:
          action = AM_ATTACKEDNOMOTION;
          break;
        case DMG_CRITICAL:
          action = AM_ATTACKED_CRITICAL;
          flag = 1;
          break;
        case DMG_MULTI_HIT_CRITICAL:
          action = AM_ATTACKED_MANYTIMES_CRITICAL;
          flag = 1;
          break;
        case DMG_LUCY_DODGE:
          if (this->isCounter != 0) {
            action = AM_ATTACKED;
          } else {
            action = AM_ATTACKED_LUCKY;
          }
          break;
        default:
          action = AM_ATTACKED;
          break;
      }

      if (target == nullptr) {
        return;
      }

      int effectId = 0;
      switch (this->GetEffectiveJob(-1)) {
        case JT_TAEKWON:
        case JT_STAR:
        case JT_STAR2:
        case JT_TAEKWON_B:
        case JT_STAR_B:
        case JT_STAR2_B:
        case JT_STAR_EMPEROR:
        case JT_SOUL_REAPER:
        case JT_STAR_EMPEROR_B:
        case JT_SOUL_REAPER_B:
        case JT_STAR2_EMPEROR:
        case JT_SKY_EMPEROR:
        case JT_SOUL_ASCETIC:
        case JT_SKY_EMPEROR2:
          effectId = EF_HITLINE7;
          break;
        case JT_VIOLEN:
        case JT_CP_VIOLEN:
          effectId = EF_VIOLEN_HIT;
          break;
      }

      const CRenderObject* player = static_cast<const CRenderObject*>(mode->scene->player);
      int column;
      int row;
      mode->WorldCell(player->placement.position.x, player->placement.position.y, column, row);
      const float speed = static_cast<float>(motionSpeed) / 288.0f;
      const auto attackerAid = this->render.accountId;
      if (info->targetAid == attackerAid) {
        effectId = -2;
      }

      const auto targetAid = this->hitTargetAid;
      const std::uint32_t time = delay + timeGetTime();
      ActorDamageMessage message;
      message.targetAid = targetAid;
      message.action = action;
      message.damage = damage;
      message.time = time;
      message.attackerAid = attackerAid;
      message.cellX = cellX;
      message.cellY = cellY;
      message.hitEffect = flag;
      message.effectId = effectId;
      message.monsterValue = 1;
      message.motionSpeed = speed;
      message.blueDamage = info->blueDamage;
      message.skillTarget = 0;

      if (hitCount == 1) {
        target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), 0, 0, 0, 0, 0);
      } else {
        target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), damage, 0, 0, 0, 0);
      }

      const int job = this->GetEffectiveJob(-1);
      if (extraDamage != 0 && (g_session.IsNpcJob(job) || job > JT_2004_JOB_BEGIN || job == JT_ASSASSIN)) {
        int total = damage;
        if (hitCount > 1) {
          for (int hit = 1, loopTotal = damage; hit < hitCount; ++hit) {
            message.time += g_multiHitInterval / 2;
            loopTotal += damage;
            message.damage = damage;
            target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), loopTotal, 0, 0, 0, 0);
            message.time -= g_multiHitInterval / 2;
            total = loopTotal;
          }
        }

        message.action = action;
        message.time += g_multiHitInterval / 2 + (g_multiHitInterval / 4 + g_multiHitInterval);
        message.damage = extraDamage;
        if (hitCount == 1) {
          target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), 0, 0, 0, 0, 0);
        } else {
          target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), total + extraDamage, 0, 0, 0, 0);
        }
        return;
      }

      if (hitCount > 1) {
        int total = damage;
        for (int hit = hitCount - 1; hit != 0; --hit) {
          message.time += g_multiHitInterval;
          total += damage;
          message.damage = damage;
          target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), total, 0, 0, 0, 0);
        }
      }
      break;
    }
    case DMG_PICKUP_ITEM:
      this->SetState(ST_PICKUP, 1);
      return;
    case DMG_SIT_DOWN:
      this->SetState(ST_SIT, 1);
      return;
    case DMG_STAND_UP:
      this->SetState(ST_STAND, 1);
      return;
  }
}

// OFFSET: 0x00CCC890
// FUNCTION: fn_21197
bool CGameActor::IsSkillWithoutAction(int skillId) {
  switch (skillId) {
  case MG_NAPALMBEAT:
  case AC_SHOWER:
  case MO_COMBOFINISH:
  case TK_STORMKICK:
  case NPC_FATALMENACE:
  case NC_VULCANARM:
  case SC_STARTMARK:
  case LG_CANNONSPEAR:
  case LG_OVERBRAND:
  case SR_EARTHSHAKER:
  case SR_FALLENEMPIRE:
  case SR_RAMPAGEBLASTER:
  case SR_WINDMILL:
  case GN_CART_TORNADO:
  case LG_OVERBRAND_BRANDISH:
  case SJ_FULLMOONKICK:
  case KO_BAKURETSU:
  case KO_HAPPOKUNAI:
  case SU_SV_STEMSPEAR:
  case SU_SVG_SPIRIT:
  case AG_ASTRAL_STRIKE:
  case AG_CRIMSON_ARROW:
  case IQ_MASSIVE_F_BLASTER:
  case IQ_EXPOSION_BLASTER:
  case IQ_FIRST_BRAND:
  case IQ_SECOND_FLAME:
  case IQ_THIRD_FLAME_BOMB:
  case CD_PETITIO:
  case CD_FRAMEN:
  case ABC_CHAIN_REACTION_SHOT:
    return true;
  }

  return CSkillActionMgr::GetInstance()->IsSkillWithoutMotion(skillId);
}

// OFFSET: 0x00CCCA90
// FUNCTION: fn_48906
bool CGameActor::KeepsSkillAttackSpeed(int skillId) {
  switch (skillId) {
  case CR_ACIDDEMONSTRATION:
  case NC_BOOSTKNUCKLE:
  case NC_PILEBUNKER:
  case KO_HUUMARANKA:
    return true;
  }

  return CSkillActionMgr::GetInstance()->KeepSkillAttackSpeed(skillId);
}

// OFFSET: 0x00CCCAE0
// FUNCTION: fn_21198
int ReturnZero() {
  return 0;
}

// OFFSET: 0x00CC9F20
// FUNCTION: fn_21195
void CGameActor::SpawnDamageDigits(int, int damage, std::uint32_t color, int type) {
  const int value = damage >= 0 ? damage : 0;
  std::vector<int> digits;
  int remaining = value;
  if (g_serviceOptions.Get(TT_EXTEND_DAMAGE_ON_OFF)) {
    if (value >= 100000000) {
      remaining = value / 1000000;
      digits.push_back(11);
    } else if (value >= 1000000) {
      remaining = value / 1000;
      digits.push_back(10);
    }
  } else if (value > 999999) {
    remaining = 999999;
  }

  do {
    digits.push_back(remaining % 10);
    remaining /= 10;
  } while (remaining != 0);

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (type == MET_NUMBER_TOTAL) {
    this->RemoveTotalDamageNumbers();
  }

  int index = 0;
  for (auto it = digits.begin(); it != digits.end(); ++it, ++index) {
    CMsgEffect* effect = new CMsgEffect;
    effect->render.color = color;
    effect->SendMsg(nullptr, AM_SETMASTERGID, static_cast<std::uint32_t>(this->render.accountId), type, 0, 0, 0, 0);
    if (value >= 100000000 && g_session.m_damageMillionUnit == 2) {
      if (index == 0) {
        effect->SendMsg(
          nullptr, AM_SETPOS2, reinterpret_cast<std::intptr_t>(&this->placement.position), static_cast<int>(*it),
          static_cast<std::uint32_t>((static_cast<int>(digits.size()) - 1) * 3 + 4), 0, 0, 0
        );
      } else {
        effect->SendMsg(
          nullptr, AM_SETPOS2, reinterpret_cast<std::intptr_t>(&this->placement.position), static_cast<int>(*it),
          static_cast<std::uint32_t>((static_cast<int>(digits.size()) - 1) * 3 - index * 8), 0, 0, 0
        );
      }
    } else {
      effect->SendMsg(
        nullptr, AM_SETPOS2, reinterpret_cast<std::intptr_t>(&this->placement.position), static_cast<int>(*it),
        static_cast<std::uint32_t>((static_cast<int>(digits.size()) - index * 2) * 4 - 4), 0, 0, 0
      );
    }
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    effect->render.useGroundLighting = 0;
    if (type == MET_NUMBER_TOTAL) {
      effect->render.scale = 0.5f;
    }
    mode->AddSceneObject(effect);
    this->msgEffectList.emplace_back(effect);
  }
}

// OFFSET: 0x00CCA380
// FUNCTION: fn_21196
void CGameActor::ProcessSkillMessage(CGameObject*, const ActorSkillInfo* info, int, int) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  int type = info->type;
  const int skillId = info->skillId;
  int hitCount = info->hitCount;
  const int cellX = info->cellX;
  const int cellY = info->cellY;
  const int attackSpeed = info->attackSpeed;
  const int motionSpeed = info->motionSpeed;
  if (hitCount <= 0) {
    hitCount = 1;
  } else if (hitCount > 36) {
    hitCount = 1;
  }

  int level = info->level;
  if (skillId == KN_PIERCE) {
    level = hitCount;
  }
  const int damage = info->damage / hitCount;
  this->hitTargetAid = info->targetAid;

  bool known = false;
  CRenderObject* target;
  if (g_session.m_aid == this->hitTargetAid) {
    target = static_cast<CRenderObject*>(mode->scene->player);
    known = true;
  } else {
    target = mode->scene->GetGameActorByAID(this->hitTargetAid);
    if (target != nullptr) {
      known = true;
    } else {
      target = mode->scene->GetSkillByAID(this->hitTargetAid);
    }
  }

  vector3d targetPos;
  if (target != nullptr) {
    if (known) {
      this->SendValueMessage(reinterpret_cast<int>(&target->placement.position), this->GetEffectCounter(skillId));
    }

    targetPos = target->placement.position;
    static_cast<CGameActor*>(target)->GetEffectiveJob(-1);
  } else {
    const CRenderObject* player = static_cast<const CRenderObject*>(mode->scene->player);
    const vector3d offset{
      player->placement.position.x - this->placement.position.x, player->placement.position.y - this->placement.position.y,
      player->placement.position.z - this->placement.position.z
    };
    targetPos = vector3d{this->placement.position.x - offset.x, this->placement.position.y - offset.y, this->placement.position.z - offset.z};
  }

  if (type != DMG_MULTI_HIT && type != DMG_MULTI_HIT_ENDURE && type != DMG_MULTI_HIT_CRITICAL) {
    hitCount = 1;
  }

  switch (skillId) {
  case SC_TRIANGLESHOT:
  case ABC_CHAIN_REACTION_SHOT:
  case ABC_FRENZY_SHOT:
    this->SetArrowEffectSuppressed(true);
    break;
  default:
    if (CSkillActionMgr::GetInstance()->SuppressAttackSkillArrow(skillId)) {
      this->SetArrowEffectSuppressed(true);
    }
    break;
  }

  switch (type) {
  case DMG_ENDURE:
  case DMG_SPLASH:
  case DMG_SINGLE:
  case DMG_MULTI_HIT:
  case DMG_MULTI_HIT_ENDURE:
  case DMG_MULTI_HIT_CRITICAL:
  case DMG_SPLASH_ENDURE:
    break;
  default:
    return;
  }

  if (type == DMG_SPLASH) {
    if (skillId == SC_STARTMARK || skillId == NPC_FATALMENACE) {
      this->SetAnimationSpeed(static_cast<float>(attackSpeed) / 432.0f * 4.0f);
    }

    g_session.PlaySkillEffect(skillId, hitCount, this, static_cast<CGameActor*>(target));
    if (this->SendSplashSkillDamage(static_cast<CGameActor*>(target), skillId, motionSpeed, damage, cellX, cellY, level)) {
      return;
    }
  }
  if (type == DMG_SPLASH_ENDURE) {
    g_session.PlaySkillEffect(skillId, hitCount, this, static_cast<CGameActor*>(target));
    if (this->SendSplashEndureSkillDamage(static_cast<CGameActor*>(target), skillId, motionSpeed, damage, cellX, cellY, level)) {
      return;
    }
  }

  int castEffect;
  int motion;
  g_session.GetSkillActionInfo2(skillId, castEffect, motion);
  if (!this->KeepsSkillAttackSpeed(skillId)) {
    this->SetModifyFactorOfmotionSpeed(attackSpeed);
  }

  if (!this->KeepsSkillMotion(skillId, type)) {
    this->SetState(motion, 1);
  }

  if (ShowsCastEffect(skillId) && level != -2) {
    CRagEffect* effect = this->LaunchEffect(castEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect != nullptr) {
      effect->SendMsg(nullptr, AM_SETCOUNT, hitCount, 0, 0);
    }
  }

  if (type != DMG_SPLASH) {
    g_session.PlaySkillEffect(skillId, hitCount, this, static_cast<CGameActor*>(target));
  }

  if (target != nullptr && this != target && !CSkillActionMgr::GetInstance()->KeepSkillAttackMotion(skillId, type) && this->render.state != ST_ATTACK2 &&
      this->render.state != ST_ATTACK) {
    this->Face(targetPos.x, targetPos.z);
  }

  const vector3d player = static_cast<const CRenderObject*>(mode->scene->player)->placement.position;
  switch (skillId) {
  case ABR_BATTLE_BUSTER:
    g_soundMgr->PlayWave(
      "effect\\MT_SUMMON_ABR_BATTLE_WARIOR.wav", this->placement.position.x - player.x, this->placement.position.y, this->placement.position.z - player.z, 250,
      40, 1.0f, 0
    );
    break;
  case ABR_DUAL_CANNON_FIRE:
    g_soundMgr->PlayWave(
      "effect\\MT_SUMMON_ABR_DUAL_CANNON.wav", this->placement.position.x - player.x, this->placement.position.y, this->placement.position.z - player.z, 250,
      40, 1.0f, 0
    );
    break;
  case ABR_INFINITY_BUSTER:
    g_soundMgr->PlayWave(
      "effect\\MT_SUMMON_ABR_INFINITY.wav", this->placement.position.x - player.x, this->placement.position.y, this->placement.position.z - player.z, 250, 40,
      1.0f, 0
    );
    break;
  }

  unsigned delay = static_cast<unsigned>(this->attackMotion * this->render.speed * 24.0f);
  if (this->GetEffectiveJob(-1) == JT_ARCHER_SKELETON || this->GetEffectiveJob(-1) == JT_G_ARCHER_SKELETON) {
    delay += 0xC0;
  }

  if (target != nullptr) {
    const int hitEffect = g_session.FindSkillEffectId(skillId);
    int followEffect = g_session.FindSkillFollowEffect(skillId);
    if (followEffect == EF_COMBOATTACK1) {
      switch (level) {
      case 2:
        followEffect = EF_COMBOATTACK2;
        break;
      case 3:
        followEffect = EF_COMBOATTACK3;
        break;
      case 4:
        followEffect = EF_COMBOATTACK4;
        break;
      case 5:
        followEffect = EF_COMBOATTACK5;
        break;
      }
    }

    CRagEffect* launched = this->LaunchEffect(hitEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (launched != nullptr) {
      launched->SendMsg(nullptr, AM_SETCOUNT, hitCount, 0, 0);
      launched->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&targetPos), 0, 0);
    }

    int effect = 0;
    if (skillId >= TK_RUN && skillId <= SL_SKA) {
      effect = -1;
    } else if (skillId >= TK_MISSION) {
      effect = -1;
    }
    switch (skillId) {
    case SM_MAGNUM:
    case MG_FIREBALL:
    case MG_FIREBOLT:
    case MS_MAGNUM:
      effect = EF_FIREHIT;
      break;
    case MG_COLDBOLT:
    case MG_FROSTDIVER:
      effect = EF_COLDHIT;
      break;
    case MG_LIGHTNINGBOLT:
      effect = EF_WINDHIT;
      break;
    case AS_SONICBLOW:
      effect = 0;
      break;
    case ALL_RESURRECTION:
      if (damage != 0) {
        effect = EF_HOLYHIT;
        followEffect = -1;
      }
      break;
    case KN_PIERCE:
    case KN_BRANDISHSPEAR:
    case KN_SPEARSTAB:
    case KN_SPEARBOOMERANG:
    case HT_BLITZBEAT:
    case NPC_WATERATTACK:
    case NPC_GROUNDATTACK:
    case NPC_FIREATTACK:
    case NPC_WINDATTACK:
    case NPC_POISONATTACK:
    case NPC_HOLYATTACK:
    case NPC_UNDEADATTACK:
    case LK_SPIRALPIERCE:
    case NPC_FIREBREATH:
      effect = -1;
      break;
    case WZ_EARTHSPIKE:
    case WZ_HEAVENDRIVE:
    case NPC_GROUNDDRIVE:
      effect = 0x93;
      break;
    case NPC_CRITICALSLASH:
      type = DMG_CRITICAL;
      break;
    case NPC_DARKNESSATTACK:
    case SP_CURSEEXPLOSION:
    case SP_SPA:
      effect = 0xB4;
      break;
    case SL_STIN:
    case SL_STUN:
      effect = 0x225;
      break;
    case GC_CROSSIMPACT:
      effect = 0x61F;
      break;
    case LG_CANNONSPEAR:
      followEffect = 0x583;
      break;
    case WL_SOULEXPANSION:
      effect = 0x637;
      followEffect = 0x638;
      break;
    case SO_EARTHGRAVE:
      effect = 0x657;
      break;
    case LG_OVERBRAND:
    case LG_OVERBRAND_BRANDISH:
      effect = 0x699;
      break;
    case LG_EARTHDRIVE:
      if (g_session.m_aid != this->hitTargetAid) {
        effect = 0x6AC;
      }
      break;
    case WM_REVERBERATION:
      effect = 0x639;
      break;
    case IQ_MASSIVE_F_BLASTER:
      effect = 0x82F;
      followEffect = 0x830;
      break;
    case CD_ARBITRIUM_ATK:
      effect = EF_ARBITRIUM_HIT;
      break;
    case ABC_DEFT_STAB:
      effect = EF_DEFT_STAB;
      break;
    case ABC_FRENZY_SHOT:
      effect = EF_FRENZY_SHOT_HIT;
      break;
    }

    int action;
    switch (type) {
    case DMG_SINGLE:
      action = AM_ATTACKEDNOMOTION_SKILL;
      break;
    case DMG_ENDURE:
    case DMG_MULTI_HIT_ENDURE:
      action = AM_ATTACKEDNOMOTION;
      break;
    case DMG_CRITICAL:
      action = AM_ATTACKED_CRITICAL;
      break;
    case DMG_MULTI_HIT_CRITICAL:
      action = AM_ATTACKED_MANYTIMES_CRITICAL;
      break;
    default:
      action = AM_ATTACKED_SKILL;
      break;
    }

    ActorDamageMessage message(
      std::integral_constant<int, 0>(), action, damage, delay + timeGetTime(), this->hitTargetAid, this->render.accountId, cellX, cellY, effect, followEffect, level,
      static_cast<float>(motionSpeed) / 288.0f, skillId
    );
    if (skillId == PR_TURNUNDEAD) {
      message.time += 500;
    } else if (skillId == WL_TETRAVORTEX_WATER) {
      message.time += 500;
    } else if (skillId == WL_TETRAVORTEX_WIND) {
      message.time += 1000;
    } else if (skillId == WL_TETRAVORTEX_GROUND) {
      message.time += 1500;
    }

    int total = message.damage;
    switch (skillId) {
    case MO_COMBOFINISH:
    case CH_TIGERFIST:
    case WL_TETRAVORTEX_FIRE:
    case SR_EARTHSHAKER:
    case SR_FALLENEMPIRE:
    case SR_TIGERCANNON:
    case WL_TETRAVORTEX_WATER:
    case WL_TETRAVORTEX_WIND:
    case WL_TETRAVORTEX_GROUND:
      target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), total, 0, 0, 0, 0);
      break;
    case TK_DOWNKICK:
    case TK_TURNKICK:
    case SJ_SOLARBURST:
    case SJ_PROMINENCEKICK:
      message.time += 300;
      target->SendMsg(this, AM_WILL_BE_ATTACKED2, reinterpret_cast<int>(&message), total, 0, 0, 0, 0);
      break;
    case TK_STORMKICK:
    case TK_COUNTER:
    case TK_JUMPKICK:
    case SR_RAMPAGEBLASTER:
    case SR_KNUCKLEARROW:
    case SR_CRESCENTELBOW_AUTOSPELL:
    case SJ_FULLMOONKICK:
    case SJ_FLASHKICK:
      target->SendMsg(this, AM_WILL_BE_ATTACKED2, reinterpret_cast<int>(&message), total, 0, 0, 0, 0);
      break;
    default:
      if (hitCount == 1) {
        target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), 0, 0, 0, 0, 0);
      } else {
        target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), total, 0, 0, 0, 0);
      }
      break;
    }

    message.effectId = -1;
    switch (skillId) {
    case MO_TRIPLEATTACK:
      this->SetSequenceInterval(4);
      this->SetFrameSequence(0x58, 0, 7, 0x58, 7, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      break;
    case MO_CHAINCOMBO:
      if (this->sex == 0) {
        this->SetFrameSequence(0x60, 5, 5, 0x60, 5, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      } else {
        this->SetFrameSequence(0x60, 5, 5, 0x60, 5, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      }
      static_cast<CAbleToMakeEffect*>(target)->LaunchEffect(EF_TEIHIT1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->LaunchEffect(EF_GUMGANG3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      static_cast<CAbleToMakeEffect*>(target)->LaunchEffect(EF_CHAINCOMBO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case MO_COMBOFINISH:
      this->SetSequenceInterval(6);
      this->SetFrameSequence(0x60, 1, 2, 0x60, 2, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      g_soundMgr->PlayWave("effect\\mon_맹룡과강.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      this->LaunchEffect(EF_GUMGANG3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->LaunchEffect(EF_HITLINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case CH_PALMSTRIKE:
      this->SetFrameSequence(0x60, 3, 4, 0x60, 4, 1, 1, 0);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      g_soundMgr->PlayWave("effect\\맹호경파산.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      static_cast<CAbleToMakeEffect*>(target)->LaunchEffect(EF_HITLINE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case CH_TIGERFIST:
      this->SetSequenceInterval(6);
      this->SetFrameSequence(0x60, 4, 4, 0x60, 4, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      this->LaunchEffect(EF_BASH3D2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->LaunchEffect(EF_GUMGANG3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case CH_CHAINCRUSH: {
      this->LaunchEffect(EF_GUMGANG3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      CRagEffect* follow = this->LaunchEffect(EF_CHEMICAL2DASH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (follow != nullptr) {
        vector3d position = target->placement.position;
        follow->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
      }
      break;
    }
    case MO_EXTREMITYFIST:
      if (this->objectType != NPC_MOB_TYPE) {
        this->SetSequenceInterval(4);
        this->SetFrameSequence(0x58, 0, 7, 0x58, 7, 1, 3500, 0);
        this->isAsuraAttack = 1;
      }
      break;
    case SR_DRAGONCOMBO:
      this->SetSequenceInterval(6);
      this->SetFrameSequence(0x60, 4, 4, 0x60, 4, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      break;
    case SR_FALLENEMPIRE:
      this->SetSequenceInterval(6);
      this->SetFrameSequence(0x60, 3, 3, 0x60, 3, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      g_soundMgr->PlayWave("effect\\SR_FALLENEMPIRE.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      g_effectMgr->Spawn(target->render.accountId, EF_NEW_FALLENEMPIRE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      g_effectMgr->Spawn(target->render.accountId, EF_NEW_FALLENEMPIRE_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      break;
    case SR_EARTHSHAKER:
      this->SetSequenceInterval(6);
      this->SetFrameSequence(0x60, 1, 2, 0x60, 2, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      if (!this->HasId(EF_ELECTRIC4)) {
        g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
        g_soundMgr->PlayWave("effect\\SR_EARTHSHAKER.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
        this->LaunchEffect(EF_GUMGANG5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        this->LaunchEffect(EF_ELECTRIC4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case SR_RAMPAGEBLASTER:
      if (target != this) {
        static_cast<CAbleToMakeEffect*>(target)->LaunchEffect(EF_BLUE_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        static_cast<CAbleToMakeEffect*>(target)->LaunchEffect(EF_QUAKEBODY3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        CRagEffect* follow = this->LaunchEffect(EF_FIREBALL4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (follow != nullptr) {
          vector3d position = target->placement.position;
          follow->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
        }
      }
      break;
    case SR_SKYNETBLOW:
    case SR_TIGERCANNON:
      this->SetSequenceInterval(6);
      this->SetFrameSequence(0x60, 5, 5, 0x60, 5, 1, g_session.FindActorSkillAnimationValue(this->render.accountId), 0);
      break;
    case MO_INVESTIGATE:
    case MO_FINGEROFFENSIVE:
    case SR_RIDEINLIGHTNING:
      if (this->objectType == NPC_MOB_TYPE) {
        break;
      }
      this->SetSequenceInterval(10);
      if (g_session.IsDoramJob(this->GetEffectiveJob(-1)) == true) {
        this->SetFrameSequence(0x58, 4, 5, 0x58, 5, 1, 1100, 0);
      } else {
        this->SetFrameSequence(0x60, 3, 4, 0x60, 4, 1, 1100, 0);
      }
      break;
    case RL_FALLEN_ANGEL:
      this->SetSequenceInterval(4);
      this->SetFrameSequence(0x58, 0, 7, 0x58, 7, 1, 3500, 0);
      break;
    case RL_QD_SHOT:
      static_cast<CAbleToMakeEffect*>(target)->LaunchEffect(EF_TEIHIT1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      static_cast<CAbleToMakeEffect*>(target)->LaunchEffect(EF_CHAINCOMBO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    case AG_DEADLY_PROJECTION:
    case AG_SOUL_VC_STRIKE:
    case AG_ASTRAL_STRIKE:
    case TR_RETROSPECTION:
    case TR_SOUNDBLEND:
      this->SetFrameSequence(0x60, 1, 3, 0x60, 3, 1, 500, 0);
      break;
    case IQ_THIRD_PUNISH:
    case IQ_THIRD_FLAME_BOMB:
    case IQ_THIRD_CONSECRATION:
      this->SetSequenceInterval(4);
      this->SetFrameSequence(0x60, 2, 2, 0x60, 2, 1, 500, 0);
      break;
    }

    if (type != DMG_SINGLE && type != DMG_MULTI_HIT && type != DMG_MULTI_HIT_ENDURE && type != DMG_MULTI_HIT_CRITICAL) {
      return;
    }

    const int last = hitCount - 1;
    for (int hit = 0; hit < last; ++hit) {
      if (skillId == KN_PIERCE) {
        message.time += 80;
      }

      message.effectId = -1;
      message.time += g_multiHitInterval;
      message.damage = damage;
      total += damage;
      message.skillTarget = hit + 1;
      if (skillId == GC_CROSSIMPACT) {
      } else if (skillId == MO_CHAINCOMBO) {
        message.effectId = EF_SONICBLOWHIT;
      } else if (skillId == CH_CHAINCRUSH) {
        message.action = 0x6C;
        this->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), 0, 0, 0, 0, 0);
      } else if (skillId == CG_ARROWVULCAN) {
      } else if (skillId == WL_CRIMSONROCK) {
        message.effectId = EF_NEW_CRIMSONROCK_SUB;
        if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
          message.effectId = -1;
        }
      } else if (skillId == WL_COMET) {
        if (0 == (hit & 1)) {
          if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
            message.hitEffect = EF_MINEFFECT_COMET_SUB_EXP;
            message.effectId = EF_MINEFFECT_COMET_SUB_EXP_BOTTOM;
          } else {
            message.hitEffect = EF_NEW_COMET_SUB_EXP;
            message.effectId = EF_NEW_COMET_SUB_EXP_BOTTOM;
          }
        } else {
          message.hitEffect = -1;
        }
      } else if (skillId == LG_RAYOFGENESIS || skillId == NPC_RAYOFGENESIS) {
        message.effectId = EF_NEW_RAYOFGENESIS_HIT;
      }

      switch (skillId) {
      case AG_SOUL_VC_STRIKE:
      case IQ_SECOND_FAITH:
      case IQ_SECOND_JUDGEMENT:
      case CD_EFFLIGO:
      case SHC_SAVAGE_IMPACT:
      case SHC_ETERNAL_SLASH:
      case BO_ACIDIFIED_ZONE_WATER:
      case BO_ACIDIFIED_ZONE_GROUND:
      case BO_ACIDIFIED_ZONE_WIND:
      case BO_ACIDIFIED_ZONE_FIRE:
      case EM_DIAMOND_STORM:
      case EM_TERRA_DRIVE:
      case ABC_CHAIN_REACTION_SHOT_ATK:
      case EM_ELEMENTAL_BUSTER_FIRE:
      case EM_ELEMENTAL_BUSTER_WATER:
      case EM_ELEMENTAL_BUSTER_WIND:
      case EM_ELEMENTAL_BUSTER_GROUND:
      case EM_ELEMENTAL_BUSTER_POISON:
      case MH_TWISTER_CUTTER:
      case MH_ABSOLUTE_ZEPHYR:
      case MH_BLAZING_AND_FURIOUS:
        message.effectId = g_session.FindSkillFollowEffect(skillId);
        break;
      case ABC_DEFT_STAB:
        message.hitEffect = -1;
        message.effectId = g_session.FindSkillFollowEffect(skillId);
        break;
      }

      message.action = action;
      switch (skillId) {
      case TK_STORMKICK:
      case TK_DOWNKICK:
      case TK_TURNKICK:
      case TK_COUNTER:
      case TK_JUMPKICK:
      case SR_RAMPAGEBLASTER:
      case SR_KNUCKLEARROW:
      case SR_CRESCENTELBOW_AUTOSPELL:
      case SJ_FULLMOONKICK:
      case SJ_FLASHKICK:
      case SJ_SOLARBURST:
      case SJ_PROMINENCEKICK:
        target->SendMsg(this, 0x85, reinterpret_cast<int>(&message), total, 0, 0, 0, 0);
        break;
      default:
        target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), total, 0, 0, 0, 0);
        break;
      }
    }
  }
}

// OFFSET: 0x00CCC3F0
// FUNCTION: fn_48693
void CGameActor::RemoveTotalDamageNumbers() {
  if (this->msgEffectList.size() > 0) {
    for (auto it = this->msgEffectList.begin(); it != this->msgEffectList.end();) {
      CMsgEffect* effect = static_cast<CMsgEffect*>(*it);
      if (effect->m_type == MET_NUMBER_TOTAL) {
        this->ClearStatusEffectInstance(effect);
        effect->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0, 0, 0, 0);
        it = this->msgEffectList.erase(it);
        g_modeMgr.GetGameMode()->scene->RemoveObject(effect);
      } else {
        ++it;
      }
    }
  }
}

// OFFSET: 0x00CCC4B0
// FUNCTION: fn_48690
bool CGameActor::SendSplashSkillDamage(CGameActor* target, int skillId, int motionSpeed, int damage, int cellX, int cellY, int level) {
  if (target != nullptr) {
    if (!this->IsSkillWithoutAction(skillId)) {
      const float speed = static_cast<float>(motionSpeed) / 288.0f;
      unsigned delay = static_cast<unsigned>(this->attackMotion * this->render.speed * 24.0f);
      int effect = -1;
      int followEffect = -1;
      if (skillId >= AG_DESTRUCTIVE_HURRICANE && skillId <= NPC_BO_WOODEN_ATTACK) {
        effect = -1;
        followEffect = -1;
        switch (skillId) {
        case AG_DESTRUCTIVE_HURRICANE:
        case AG_CRYSTAL_IMPACT:
        case AG_CRYSTAL_IMPACT_ATK:
        case AG_STORM_CANNON:
        case AG_CRIMSON_ARROW:
        case AG_CRIMSON_ARROW_ATK:
        case AG_FROZEN_SLASH:
        case IQ_OLEUM_SANCTUM:
        case IQ_EXPOSION_BLASTER:
        case IQ_FIRST_BRAND:
        case SHC_FATAL_SHADOW_CROW:
        case MT_AXE_STOMP:
        case MT_RUSH_QUAKE:
        case MT_A_MACHINE:
        case ABC_ABYSS_DAGGER:
        case ABC_ABYSS_STRIKE:
        case WH_HAWKBOOMERANG:
        case ABC_FROM_THE_ABYSS_ATK:
        case NPC_BO_THROWROCK:
        case NPC_BO_WOODEN_ATTACK:
          const int hitEffect = g_session.FindSkillEffectId(skillId);
          if (level != 0) {
            effect = hitEffect;
          } else {
            effect = hitEffect;
          }
          followEffect = g_session.FindSkillFollowEffect(skillId);
          break;
        }
      }

      ActorDamageMessage message(
        std::integral_constant<int, 1>(), 0x60, damage, delay + timeGetTime(), this->hitTargetAid, this->render.accountId, cellX, cellY, effect, followEffect, level, speed, skillId
      );
      target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), 0, 0, 0, 0, 0);
      return true;
    }
  } else if (skillId == SO_CLOUD_KILL) {
    return true;
  } else if (skillId == NPC_CLOUD_KILL) {
    return true;
  } else if (skillId == SU_SV_ROOTTWIST_ATK) {
    return true;
  } else if (skillId == GN_CARTCANNON) {
    return true;
  }
  return false;
}

// OFFSET: 0x00CCC6E0
// FUNCTION: fn_48691
bool CGameActor::SendSplashEndureSkillDamage(CGameActor* target, int skillId, int motionSpeed, int damage, int cellX, int cellY, int level) {
  if (target != nullptr) {
    if (!this->IsSkillWithoutAction(skillId)) {
      unsigned delay = static_cast<unsigned>(this->attackMotion * this->render.speed * 24.0f);
      ActorDamageMessage message(
        std::integral_constant<int, 2>(), 0x61, damage, delay + timeGetTime(), this->hitTargetAid, this->render.accountId, cellX, cellY, -1, -1, level, static_cast<float>(motionSpeed) / 288.0f,
        skillId
      );
      target->SendMsg(this, AM_WILL_BE_ATTACKED, reinterpret_cast<int>(&message), 0, 0, 0, 0, 0);
      return true;
    }
  } else if (skillId == SO_CLOUD_KILL || skillId == NPC_CLOUD_KILL) {
    return true;
  }
  return false;
}

// OFFSET: 0x00CCC7F0
// FUNCTION: fn_48692
bool CGameActor::KeepsSkillMotion(int skillId, int type) {
  bool found = false;
  bool result = false;
  switch (skillId) {
  case NV_TRICKDEAD:
  case MO_TRIPLEATTACK:
  case MO_EXTREMITYFIST:
  case MO_CHAINCOMBO:
  case MO_COMBOFINISH:
  case CH_TIGERFIST:
  case LG_OVERBRAND:
  case SR_DRAGONCOMBO:
  case SR_EARTHSHAKER:
  case SR_FALLENEMPIRE:
  case LG_OVERBRAND_BRANDISH:
  case SJ_NEWMOONKICK:
  case ABC_CHAIN_REACTION_SHOT_ATK:
    found = true;
    result = true;
    break;
  case NC_ARMSCANNON:
    found = true;
    result = type == DMG_MULTI_HIT;
    break;
  default:
    break;
  }
  return found ? result : CSkillActionMgr::GetInstance()->KeepSkillAttackMotion(skillId, type);
}

// OFFSET: 0x00CABE60
// FUNCTION: fn_21039
int CGameActor::ActionBase(int state) {
  int base = MONSTER_SPRITE_ACTION_ATTACK;
  switch (state) {
  case ST_STAND:
    base = MONSTER_SPRITE_ACTION_STAND;
    break;
  case ST_MOVE:
    base = MONSTER_SPRITE_ACTION_MOVE;
    break;
  case ST_DAMAGE:
    base = MONSTER_SPRITE_ACTION_DAMAGE;
    break;
  case ST_DEAD:
    base = MONSTER_SPRITE_ACTION_DEAD;
    break;
  }

  return base;
}
