#include "Contents/Skills/SkillUnitId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/MsgEffect.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"

#include <cstdint>
#include <cstdlib>
#include <windows.h>
#include <timeapi.h>


// GLOBAL: gl_24975
bool g_msgEffectShowSpecial = true;

// INLINED
static void ClearVector(vector3d& vector) {
  vector.x = 0.0f;
  vector.y = 0.0f;
  vector.z = 0.0f;
}

// OFFSET: 0x00E4A550
// FUNCTION: fn_24255
CMsgEffect::CMsgEffect() {
  this->m_drift.x = 0.0f;
  this->m_drift.y = 0.0f;
  this->m_drift.z = 0.0f;
  this->origin.x = 0.0f;
  this->origin.y = 0.0f;
  this->origin.z = 0.0f;
  this->m_velocity.x = 0.0f;
  this->Initialize();
}

// OFFSET: 0x00E4BCF0
// FUNCTION: fn_51887
void CMsgEffect::Initialize() {
  this->m_owner = nullptr;
  this->render.animation = 0;
  this->render.curMotion = 0;
  this->render.flatDepth = 1;
  this->m_value = 0;
  this->m_type = MET_JUST_ANIMATE;
  this->m_finished = 0;
  this->travelDistance = 0.0f;
  this->m_baseY = 1.0f;
  this->m_baseX = 1.0f;
  this->m_scale = 1.0f;
  this->processTick = 0;
  this->previousAnimation = 0;
  this->render.depthLayer = 0xFFFFFFFF;
  this->m_digit = 0;
  this->activeMotion = 0;
  this->motionInitialized = 1;
  ClearVector(this->m_drift);
  ClearVector(this->m_velocity);
  this->m_visible = true;
}

// OFFSET: 0x00E4A9B0
// FUNCTION: fn_24258
CMsgEffect::~CMsgEffect() {
  if (this->m_owner != nullptr) {
    this->m_owner->SendMsg(this, AM_MSGEFFECT_DEAD, 0, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E4B960
// FUNCTION: fn_52246
void CMsgEffect::NotifyOwner() {
  if (this->m_owner != nullptr) {
    this->m_owner->SendMsg(this, AM_MSGEFFECT_DEAD, 0, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E4B680
// FUNCTION: fn_52247
bool CMsgEffect::HidesSummon() {
  return g_serviceOptions.Get(TT_HIDE_SUMMON_ON_OFF);
}

// OFFSET: 0x00E4B8B0
// FUNCTION: fn_24272
vector2d& vector2d::Normalize() {
  const float inverse = 1.0f / SquareRoot(this->x * this->x + this->y * this->y);
  this->x = inverse * this->x;
  this->y = inverse * this->y;
  return *this;
}

// OFFSET: 0x00E4B630
// FUNCTION: fn_24270
bool CMsgEffect::UsesMsgEffect(int type) {
  switch (type) {
    case MET_CART:
    case MET_BIRD:
    case MET_WARG:
    case MET_BABY_WARG:
      return true;
    default:
      return false;
  }
}

// INLINED
static void MatrixMult(vector3d& result, const vector3d& v, const float* m) {
  result.x = v.x * m[0] + v.y * m[3] + v.z * m[6] + m[9];
  result.y = v.x * m[1] + v.y * m[4] + v.z * m[7] + m[10];
  result.z = v.x * m[2] + v.y * m[5] + v.z * m[8] + m[11];
}

// INLINED
static float MsgEffectElapsedFrames(CMsgEffect* effect) {
  return effect->GetElapsedFrames();
}

enum DamageDriftDirection : int {
  DAMAGE_DRIFT_NEGATIVE_X_POSITIVE_Z = 0,
  DAMAGE_DRIFT_NEGATIVE_X_NEGATIVE_Z = 2,
  DAMAGE_DRIFT_POSITIVE_X_NEGATIVE_Z = 4,
  DAMAGE_DRIFT_POSITIVE_X_POSITIVE_Z = 6,
};

enum MsgEffectRenderState : int {
  MSGEFFECT_STATE_RED_EMOTION = 10000,
};

// INLINED
__forceinline static float MsgEffectDriftDirection(CMsgEffect* effect) {
  float dirX = effect->m_drift.x;
  const int skinMode = g_session.m_damageSkinMode;
  if (effect->m_drift.x == 0.0f && effect->m_owner != nullptr) {
    if (skinMode == DAMAGE_SKIN_DRIFT_OWNER_FACING) {
      const int angle = static_cast<int>(effect->m_owner->render.angle);
      int dir;
      if (angle >= 0 && angle < 90) {
        dir = DAMAGE_DRIFT_NEGATIVE_X_POSITIVE_Z;
      } else if (angle >= 90 && angle < 180) {
        dir = DAMAGE_DRIFT_NEGATIVE_X_NEGATIVE_Z;
      } else if (angle >= 180 && angle < 270) {
        dir = DAMAGE_DRIFT_POSITIVE_X_NEGATIVE_Z;
      } else {
        dir = DAMAGE_DRIFT_POSITIVE_X_POSITIVE_Z;
      }
      switch (dir) {
        case DAMAGE_DRIFT_NEGATIVE_X_POSITIVE_Z:
          dirX = -0.8f;
          effect->m_drift.x = -0.8f;
          effect->m_drift.z = 0.8f;
          break;
        case DAMAGE_DRIFT_NEGATIVE_X_NEGATIVE_Z:
          dirX = -0.8f;
          effect->m_drift.x = -0.8f;
          effect->m_drift.z = -0.8f;
          break;
        case DAMAGE_DRIFT_POSITIVE_X_NEGATIVE_Z:
          dirX = 0.8f;
          effect->m_drift.x = 0.8f;
          effect->m_drift.z = -0.8f;
          break;
        case DAMAGE_DRIFT_POSITIVE_X_POSITIVE_Z:
          dirX = 0.8f;
          effect->m_drift.x = 0.8f;
          effect->m_drift.z = 0.8f;
          break;
      }
    } else {
      if (skinMode == DAMAGE_SKIN_DRIFT_POSITIVE_X) {
        effect->m_drift.x = 0.8f;
        effect->m_drift.z = -0.8f;
      } else if (skinMode == DAMAGE_SKIN_DRIFT_CENTER) {
        effect->m_drift.x = 0.01f;
        effect->m_drift.z = 0.01f;
      } else if (skinMode == DAMAGE_SKIN_DRIFT_NEGATIVE_X) {
        effect->m_drift.x = -0.8f;
        effect->m_drift.z = -0.8f;
      }

      CGameMode* mode = g_modeMgr.GetGameMode();
      float yaw = 0.0f;
      if (mode != nullptr) {
        yaw = mode->camera->camera.desiredYaw;
      }

      matrix rotation;
      rotation.MakeYRotation(yaw / 180.0f * 3.141592f);
      vector3d rotated;
      MatrixMult(rotated, effect->m_drift, rotation.values);
      dirX = rotated.x;
      effect->m_drift.x = dirX;
      effect->m_drift.z = rotated.z;
    }
  }
  return dirX;
}

// INLINED
__forceinline static void MsgEffectDriftHeight(CMsgEffect* effect, float elapsed) {
  float height = effect->m_baseY + 8.0f - (2.0f - elapsed / 30.0f) * elapsed + effect->m_drift.y;
  effect->placement.position.y = height;
  if (height > 0.0f) {
    effect->m_drift.y = height / (height * 3.0f * 0.25f);
  } else if (height < 0.0f) {
    height = -height;
    effect->m_drift.y = height / (height * 3.0f * 0.25f);
  }
}

// INLINED
__forceinline static void MsgEffectDrift(CMsgEffect* effect, float elapsed) {
  const float dirX = MsgEffectDriftDirection(effect);
  effect->placement.position.x = dirX * (elapsed / 3.0f) + effect->m_velocity.x + dirX * 3.0f;
  effect->placement.position.z = effect->m_drift.z * (elapsed / 3.0f) + effect->m_velocity.z + effect->m_drift.z * 3.0f;
  MsgEffectDriftHeight(effect, elapsed);
}

// INLINED
__forceinline static void MsgEffectDriftStepped(CMsgEffect* effect, float elapsed) {
  const float dirX = MsgEffectDriftDirection(effect);
  const float step = elapsed / 3.0f;
  effect->placement.position.x = dirX * step + effect->m_velocity.x + dirX * 3.0f;
  effect->placement.position.z = effect->m_drift.z * step + effect->m_velocity.z + effect->m_drift.z * 3.0f;
  MsgEffectDriftHeight(effect, elapsed);
}

// OFFSET: 0x00E4C3E0
// FUNCTION: fn_24286
bool CMsgEffect::OnProcess() {
  if (g_updateTick == 0) {
    return true;
  }

  if (this->m_finished != 0) {
    if (this->m_type != MET_BIRD || !this->m_visible) {
      return false;
    }
    if (this->processTick > 35 && this->activeMotion != 0) {
      this->activeMotion = 0;
      this->m_finished = 0;
      return true;
    }
    if (this->activeMotion == 0) {
      return false;
    }
  }

  this->FollowOwner();
  switch (this->m_type) {
    case MET_MISS:
    case MET_NUMBER:
    case MET_CRITICAL_EFFECT:
    case MET_NUMBER_CRITICAL:
    case MET_LUCKY_EFFECT:
    case MET_BIRD:
    case MET_NUMBER_HALF:
    case MET_NUMBER_TOTAL:
    case MET_BLUE_EFFECT:
      break;
    default:
      if (this->m_type != MET_NUMBER_HEAL) {
        this->PlayFrameSounds();
      }
      break;
  }

  float elapsed;
  switch (this->m_type) {
    case MET_NUMBER_CRITICAL:
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      MsgEffectDrift(this, elapsed);
      if (this->render.scale > 1.3f) {
        this->render.scale = this->m_scale - elapsed * 0.24f;
      } else if (this->render.scale < 1.3f) {
        this->render.scale = 1.3f;
      }
      this->SetColor(static_cast<int>(250.0f - elapsed * 3.4f), -1, -1, -1);
      if (elapsed > 70.0f) {
        return false;
      }
      return true;

    case MET_WARG:
    case MET_BABY_WARG: {
      CActRes* action = this->GetActRes();
      const int frames = static_cast<int>(action->FrameCount(this->render.previousAnimation));
      if (frames == 0) {
        return true;
      }
      const int tick = this->processTick;
      this->render.curMotion = static_cast<int>(tick / this->render.speed) % frames;
      if (this->activeMotion == 1) {
        if (this->render.curMotion >= frames - 1) {
          this->activeMotion = 0;
        }
        if (tick < 8) {
          this->placement.position.x = this->m_velocity.x + this->placement.position.x;
          this->placement.position.y = this->m_velocity.y + this->placement.position.y;
          this->placement.position.z = this->m_velocity.z + this->placement.position.z;
        }
      }
      this->processTick = tick + 1;
      return true;
    }

    case MET_NUMBER:
    case MET_NUMBER_HALF:
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      MsgEffectDriftStepped(this, elapsed);
      if (this->render.scale > 1.2f) {
        this->render.scale = this->m_scale - elapsed * 0.24f;
      } else if (this->render.scale < 1.2f) {
        this->render.scale = 1.2f;
      }
      this->SetColor(static_cast<int>(250.0f - elapsed * 3.4f), -1, -1, -1);
      if (elapsed > 70.0f) {
        return false;
      }
      return true;

    case MET_GUARD: {
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      if (this->render.curMotion == 0) {
        CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
        g_soundMgr->PlayWave("effect\\kyrie_guard.wav", this->placement.position.x - player->placement.position.x, 0.0f,
                             this->placement.position.z - player->placement.position.z, 250, 40, 1.0f, 0);
      }
      ++this->render.curMotion;
      if (this->render.curMotion >= static_cast<int>(this->GetActRes()->FrameCount(this->render.previousAnimation))) {
        this->render.curMotion = static_cast<int>(this->GetActRes()->FrameCount(this->render.previousAnimation)) - 1;
      }
      this->SetColor(250, -1, -1, -1);
      this->render.scale = 1.2f;
      this->m_scale = 1.2f;
      if (elapsed > 10.0f) {
        return false;
      }
      return true;
    }

    case MET_MISS:
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      this->placement.position.y = this->m_baseY - elapsed * 0.54f;
      this->SetColor(static_cast<int>(250.0f - elapsed * 3.0f), -1, -1, -1);
      this->render.scale = 1.0f;
      this->GetActRes();
      if (elapsed > 80.0f) {
        return false;
      }
      return true;

    case MET_NUMBER_TOTAL: {
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      this->placement.position.y = this->m_baseY - elapsed * 0.1f;
      int fade = 0;
      if (elapsed > 90.0f) {
        fade = static_cast<int>((elapsed - 90.0f) * 8.0f);
      }
      this->SetColor(250 - fade, -1, -1, -1);
      if (this->render.scale < 3.0f) {
        this->render.scale = elapsed * 0.18f + this->render.scale;
      } else if (this->render.scale > 3.0f) {
        this->render.scale = 3.0f;
      }
      if (elapsed > 120.0f) {
        return false;
      }
      return true;
    }

    case MET_BLUE_EFFECT: {
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      int fade = 0;
      this->render.curMotion = 0;
      this->placement.position.y = this->m_baseY - elapsed * 0.1f - 15.0f;
      if (elapsed > 90.0f) {
        fade = static_cast<int>((elapsed - 90.0f) * 8.0f);
      }
      const int blue = fade <= 210 ? 255 : -1;
      const int tint = fade <= 210 ? 150 : -1;
      const int alpha = fade > 210 ? 0 : 210 - fade;
      this->SetColor(alpha, tint, tint, blue);
      if (this->render.scale < 2.0f) {
        this->render.scale = elapsed * 0.15f + this->render.scale;
      } else if (this->render.scale > 2.0f) {
        this->render.scale = 2.0f;
      }
      if (elapsed > 120.0f) {
        return false;
      }
      return true;
    }

    case MET_CRITICAL_EFFECT: {
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      MsgEffectDriftStepped(this, elapsed);
      if (this->render.scale > 1.0f) {
        this->render.scale = this->m_scale - elapsed * 0.24f * 0.6f;
      } else if (this->render.scale < 1.0f) {
        this->render.scale = 1.0f;
      }
      CActRes* action = this->GetActRes();
      if (this->render.curMotion < static_cast<int>(action->FrameCount(this->render.previousAnimation)) - 1) {
        const int frames = static_cast<int>(action->FrameCount(this->render.previousAnimation));
        this->render.curMotion = static_cast<int>(elapsed * g_depthAverageHalf) % frames;
      }
      this->SetColor(static_cast<int>(255.0f - elapsed * 3.45f), -1, -1, -1);
      if (elapsed > 70.0f) {
        return false;
      }
      return true;
    }

    case MET_UNKNOWN_28:
    case MET_UNKNOWN_29:
    case MET_UNKNOWN_30:
    case MET_SHIELD_EFFECT:
    case MET_COSTUME_BODY_EFFECT:
    case MET_QUEST_MARKER_6:
    case MET_QUEST_MARKER_7:
    case MET_QUEST_MARKER_10: {
      CActRes* action = this->GetActRes();
      elapsed = MsgEffectElapsedFrames(this);
      const int frames = static_cast<int>(action->FrameCount(this->render.previousAnimation));
      if (frames == 0) {
        return true;
      }
      this->render.curMotion = static_cast<int>(elapsed / this->render.speed) % frames;
      return true;
    }

    case MET_JUST_ANIMATE:
    case MET_EMOTION:
    case MET_MVP:
    case MET_LUCKY_EFFECT: {
      CActRes* action = this->GetActRes();
      elapsed = MsgEffectElapsedFrames(this);
      const int frames = static_cast<int>(action->FrameCount(this->render.previousAnimation));
      if (frames == 0) {
        return true;
      }
      const float motion = elapsed / this->render.speed;
      this->render.curMotion = static_cast<int>(motion) % frames;
      if (this->m_type == MET_EMOTION && this->render.state == MSGEFFECT_STATE_RED_EMOTION) {
        this->render.curMotion = 15;
        const ActionFrame& frame = action->Frame(this->render.previousAnimation, 15);
        const_cast<SpriteFrameCell&>(frame.cells[0]).mirrored = 0;
        this->SetColor(255, 250, 80, 80);
        return true;
      }
      if (motion / static_cast<float>(frames) >= 1.0f) {
        if (this->m_type != MET_EMOTION) {
          return false;
        }
        if (this->m_value == static_cast<int>(g_session.m_aid)) {
          g_modeMgr.GetGameMode()->SendMsg(MM_PLAYER_EMOTION_END, 0, 0, 0, 0);
        }
        return false;
      }
      return true;
    }

    case MET_ICEBREAKEFFECT: {
      elapsed = MsgEffectElapsedFrames(this);
      CActRes* action = this->GetActRes();
      const int frames = static_cast<int>(action->FrameCount(this->render.previousAnimation));
      const float motion = elapsed * 1.2f;
      this->render.curMotion = static_cast<int>(motion) % frames;
      if (motion / static_cast<float>(frames) >= 1.0f) {
        return false;
      }
      return true;
    }

    case MET_PKEFFECT:
    case MET_ICEEFFECT:
    case MET_CURSE_EFFECT:
    case MET_SLEEP_EFFECT:
    case MET_STUN_EFFECT:
    case MET_SILENCE_EFFECT:
    case MET_CURSOR_EFFECT:
    case MET_LASSITUDE_EFFECT:
    case MET_MISFORTUNE_EFFECT: {
      elapsed = MsgEffectElapsedFrames(this);
      CActRes* action = this->GetActRes();
      const int frames = static_cast<int>(action->FrameCount(this->render.previousAnimation));
      this->render.curMotion = static_cast<int>(elapsed / this->render.speed) % frames;
      return true;
    }

    case MET_ANGELUS_EFFECT:
    case MET_CRUSIS_EFFECT:
      if (this->m_owner == nullptr) {
        return true;
      }
      elapsed = MsgEffectElapsedFrames(this);
      {
        const int frame = static_cast<int>(elapsed);
        if (frame % 34 == 0) {
          this->m_owner->SendMsg(nullptr, AM_MAKE_BLUR_ACTOR, 0, 0, 0, 0, 0, 0);
        }
      }
      return true;

    case MET_BIRD:
      if (this->activeMotion != 0 && this->m_owner != nullptr) {
        CRenderObject* owner = this->m_owner;
        this->Face(owner->placement.position.x, owner->placement.position.z);
        this->render.angle -= 180.0f;
        if (this->render.angle < 0.0f) {
          this->render.angle += 360.0f;
        }
        this->render.previousAnimation = this->Get8Dir2(this->render.angle, 1) + 8;
        this->placement.position.x = this->m_velocity.x + this->placement.position.x;
        if (this->processTick <= 10 || this->processTick >= 25) {
          this->placement.position.y = this->m_velocity.y + this->placement.position.y;
        }
        this->initialVelocityX = this->m_velocity.x;
        this->placement.position.z = this->m_velocity.z + this->placement.position.z;
        if (this->processTick >= 25) {
          this->m_finished = 1;
          this->m_velocity.y = this->m_velocity.y * -1.9f;
        }
        this->GetActRes();
        ++this->processTick;
        this->previousAnimation = this->render.previousAnimation;
        this->render.curMotion = 0;
        return true;
      }
      if (this->m_owner == nullptr) {
        return false;
      }
      {
        CActRes* action = this->GetActRes();
        const int frames = static_cast<int>(action->FrameCount(this->render.previousAnimation));
        int tick = this->processTick;
        if (tick % static_cast<int>(this->render.speed) == 0) {
          if (this->motionInitialized != 0) {
            ++this->render.curMotion;
          }
          tick = 0;
        }
        if (this->render.curMotion >= frames) {
          this->render.curMotion = 0;
        }
        this->previousAnimation = this->render.previousAnimation;
        this->processTick = tick + 1;
      }
      return true;

    default:
      if (this->m_type != MET_NUMBER_HEAL) {
        return true;
      }
      elapsed = MsgEffectElapsedFrames(this);
      this->render.previousAnimation = this->render.animation;
      this->placement.position.y = this->m_baseY - elapsed * 0.18f;
      this->SetColor(static_cast<int>(250.0f - elapsed * 2.0f), -1, -1, -1);
      if (this->render.scale > 1.0f) {
        this->render.scale = this->m_scale - elapsed * 0.24f;
      } else if (this->render.scale < 1.0f) {
        this->render.scale = 1.0f;
      }
      if (elapsed > 120.0f) {
        return false;
      }
      return true;
  }
}

// OFFSET: 0x00E4D6A0
// FUNCTION: fn_24287
bool CSkill::OnProcess() {
  this->UpdateGaugePositions();
  this->ProcessDamageMessages();

  switch (this->GetEffectiveJob(-1)) {
  case UNT_MANHOLE:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_MANHOLE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_EARTHSTRAIN:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_HEAVENSDRIVE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
    }
    break;

  case UNT_EPICLESIS:
    if (!this->m_hasEffect) {
      this->m_hasEffect = true;
      this->LaunchEffect(EF_NEW_EPICLESIS_AURA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_effectMgr->Spawn(this->render.accountId, EF_NEW_EPICLESIS, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
    break;

  case UNT_BENEDICTIO: {
    const unsigned interval = EffectLifetime(EF_BENEDICTIO) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_BENEDICTIO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_SANCTUARY:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_SANC, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_DEMONSTRATION:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_DEMONSTRATION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_VOLCANO:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_VO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_POISONSMOKE:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_POISONSMOKE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
      const int roll = rand() % 100;
      const int random = roll >= 0 ? roll : 0;
      if (random == 1) {
        g_effectMgr->Spawn(this->skillAid, EF_NEW_POISONSMOKE_1, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else if (random == 2) {
        g_effectMgr->Spawn(this->skillAid, EF_NEW_POISONSMOKE_2, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
    }
    break;

  case UNT_FOGWALL:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_FOGWALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_DELUGE:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_DE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_SUITON:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_SUITON, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_VIOLENTGALE:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_VI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_LANDPROTECTOR:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_LA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_DARK_RUNNER:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_RUNNER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_DARK_TRANSFER:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_TRANSFER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_BASILICA:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_BASILICA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_SPIDERWEB:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_SPIDER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_HERMODE:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_HERMODE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_GRAVITATION:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_GRAVITATION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_NEUTRALBARRIER:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_BARRIER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_EVILLAND:
    if (!this->m_hasEffect) {
      EffectLists* effects = g_effectMgr;
      if (effects->Spawn(this->skillAid, EF_EVILLAND, this->placement.position, 0, this->range * 2, 0, 0)) {
        this->m_hasEffect = true;
      }
    }
    break;

  case UNT_GOSPEL:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_GOSPEL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_STEALTHFIELD:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_STEALTH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_VENOMDUST:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_VENOMDUST2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_CLOUD_KILL:
    if (!this->m_hasEffect) {
      EffectLists* effects = g_effectMgr;
      if (effects->Spawn(this->skillAid, EF_CLOUD_KILL, this->placement.position, 0, -1, 0, 0)) {
        this->m_hasEffect = true;
        this->m_effectId = EF_CLOUD_KILL;
      }
    }
    break;

  case UNT_MAGNUS:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_MAG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_FIREPILLAR_ACTIVE: {
    const unsigned interval = EffectLifetime(EF_FIREPILLARBOMB) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_FIREPILLARBOMB, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_FIREPILLAR_WAITING:
  case UNT_WINDATTACK:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_FIREPILLARON, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_ICEWALL:
  case UNT_DEATHWAVE:
  case UNT_WATERATTACK:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_ICEWALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_QUAGMIRE: {
    const unsigned interval = EffectLifetime(EF_QUAGMIRE) - 20;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
        g_effectMgr->Spawn(0, EF_QUAGMIRE_VISUAL, this->placement.position, 0, -1, 0, 0);
      } else {
        this->LaunchEffect(EF_QUAGMIRE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
    break;
  }

  case UNT_WARP_ACTIVE: {
    const unsigned interval = EffectLifetime(EF_READYPORTAL2) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_READYPORTAL2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_WARP_WAITING: {
    const unsigned interval = EffectLifetime(EF_PORTAL2) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_PORTAL2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_DIMENSIONDOOR: {
    const unsigned interval = EffectLifetime(EF_FORESTLIGHT6) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_FORESTLIGHT6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_CHAOSPANIC: {
    const unsigned interval = EffectLifetime(EF_BOTTOM_ANI) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_BOTTOM_ANI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_MAELSTROM: {
    const unsigned interval = EffectLifetime(EF_BOTTOM_MAELSTROM) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_BOTTOM_MAELSTROM, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_REVERBERATION: {
    const unsigned interval = EffectLifetime(EF_BOT_REVERB) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_BOT_REVERB, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\REVERBERATION.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;
  }

  case UNT_NETHERWORLD: {
    const unsigned interval = EffectLifetime(EF_BOT_REVERB2) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_BOT_REVERB2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\POEMOFNETHERWORLD.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;
  }

  case UNT_SEVERE_RAINSTORM: {
    const unsigned interval = EffectLifetime(EF_RAIN_PARTICLE) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      g_effectMgr->Spawn(0, EF_NEW_SEVERERAINSTORM, this->placement.position, 0, -1, 0, 0);
      g_soundMgr->PlayWave("effect\\rainstorm.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;
  }

  case UNT_BLOODYLUST: {
    const unsigned interval = EffectLifetime(EF_BOTTOM_BLOODYLUST) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_BOTTOM_BLOODYLUST, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_CALLFAMILY: {
    const unsigned interval = EffectLifetime(EF_PORTAL3) - 8;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_PORTAL3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_SAFETYWALL: {
    const unsigned interval = EffectLifetime(EF_GLASSWALL2) - 7;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_GLASSWALL2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_FIREWALL:
  case UNT_FIRE_MANTLE: {
    const unsigned interval = EffectLifetime(EF_FIREWALL) - 7;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_FIREWALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_FIREWALK: {
    const unsigned interval = EffectLifetime(EF_FIREWALL2) - 7;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_FIREWALL2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_ELECTRICWALK: {
    const unsigned interval = EffectLifetime(EF_SHOCKWAVE2) - 7;
    if (this->m_effectTimer >= interval) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_SHOCKWAVE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }

  case UNT_VACUUM_EXTREME:
    if (this->m_effectTimer >= EffectLifetime(EF_VACUUM) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_VACUUM, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\S스펠피스트.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;

  case UNT_HELLS_PLANT:
    if (this->m_effectTimer >= EffectLifetime(EF_HELLSPLANT) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_HELLSPLANT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\G가시나무덫.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;

  case UNT_TATAMIGAESHI:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_TATAMI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_KAEN:
    if (this->m_effectTimer >= EffectLifetime(EF_KAEN) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_KAEN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_MAGENTATRAP:
    if (this->m_effectTimer >= EffectLifetime(EF_MAGENTA_TRAP) - 1u) {
      this->m_effectTimer = 0;
    }
    break;

  case UNT_COBALTTRAP:
    if (this->m_effectTimer >= EffectLifetime(EF_COBALT_TRAP) - 1u) {
      this->m_effectTimer = 0;
    }
    break;

  case UNT_MAIZETRAP:
    if (this->m_effectTimer >= EffectLifetime(EF_MAIZE_TRAP) - 1u) {
      this->m_effectTimer = 0;
    }
    break;

  case UNT_VERDURETRAP:
    if (this->m_effectTimer >= EffectLifetime(EF_VERDURE_TRAP) - 1u) {
      this->m_effectTimer = 0;
    }
    break;

  case UNT_FIRINGTRAP:
  case UNT_ICEBOUNDTRAP:
  case UNT_ELECTRICSHOCKER:
  case UNT_CLUSTERBOMB:
    if (this->m_effectTimer >= EffectLifetime(EF_NORMAL_TRAP) - 1u) {
      this->m_effectTimer = 0;
    }
    break;

  case UNT_GROUNDDRIFT_WIND:
    if (this->m_effectTimer >= EffectLifetime(EF_LIGHTNING_S) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_LIGHTNING_S, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_GROUNDDRIFT_DARK:
    if (this->m_effectTimer >= EffectLifetime(EF_BLIND_S) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_BLIND_S, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_GROUNDDRIFT_POISON:
    if (this->m_effectTimer >= EffectLifetime(EF_POISON_S) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_POISON_S, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_GROUNDDRIFT_WATER:
    if (this->m_effectTimer >= EffectLifetime(EF_FREEZING_S) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_FREEZING_S, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_GROUNDDRIFT_FIRE:
    if (this->m_effectTimer >= EffectLifetime(EF_FLARE_S) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_FLARE_S, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_GROUNDDRIFT_NEUTRAL:
    if (this->m_effectTimer >= EffectLifetime(EF_SU_LUNATIC_CARROT_BEAT) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_SU_LUNATIC_CARROT_BEAT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_WALLOFTHORN:
    if (this->m_effectTimer >= EffectLifetime(EF_WALLOFTHORN) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_WALLOFTHORN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_WATER_BARRIER:
    if (!this->m_effect) {
      this->m_effect = this->LaunchEffect(EF_BOTTOM_DE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    if (this->m_effect) {
      int duration = this->m_effect->GetDuration();
      this->m_effect->SetStateDuration(duration + 21);
    }
    break;

  case UNT_ZEPHYR:
    if (this->m_effectTimer >= EffectLifetime(EF_STORMKICK7) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_STORMKICK7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_POWER_OF_GAIA:
    if (this->m_effectTimer >= EffectLifetime(EF_POWER_OF_GAIA) - 1u) {
      this->m_effectTimer = 0;
      g_effectMgr->Spawn(this->render.accountId, EF_POWER_OF_GAIA, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
    }
    break;

  case UNT_POISON_MIST:
    this->LaunchGroundEffects(EF_POISON_MIST, 3, 0);
    break;

  case UNT_LAVA_SLIDE:
    this->LaunchGroundEffects(EF_LAVA_SLIDE, 0, 0);
    break;

  case UNT_VOLCANIC_ASH:
    this->LaunchGroundEffects(EF_VOLCANIC_ASH, 0, 0);
    break;

  case UNT_DEMONIC_FIRE:
  case UNT_FIRE_INSIGNIA:
    if (this->m_effectTimer >= EffectLifetime(EF_DEMONICFIRE) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_DEMONICFIRE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;

  case UNT_WATER_INSIGNIA:
    if (this->m_effectTimer >= EffectLifetime(EF_DEMONICFIRE) - 1u) {
      this->m_effectTimer = 0;
      CRagEffect* effect = this->LaunchEffect(EF_DEMONICFIRE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      if (effect) {
        effect->colorChannels[0] = 20;
        effect->colorChannels[1] = 20;
        effect->colorChannels[2] = 180;
      }
    }
    break;

  case UNT_WIND_INSIGNIA:
    if (this->m_effectTimer >= EffectLifetime(EF_DEMONICFIRE) - 1u) {
      this->m_effectTimer = 0;
      CRagEffect* effect = this->LaunchEffect(EF_DEMONICFIRE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      if (effect) {
        effect->colorChannels[0] = 20;
        effect->colorChannels[1] = 180;
        effect->colorChannels[2] = 20;
      }
    }
    break;

  case UNT_EARTH_INSIGNIA:
    if (this->m_effectTimer >= EffectLifetime(EF_DEMONICFIRE) - 1u) {
      this->m_effectTimer = 0;
      CRagEffect* effect = this->LaunchEffect(EF_DEMONICFIRE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      if (effect) {
        effect->colorChannels[0] = 40;
        effect->colorChannels[1] = 40;
        effect->colorChannels[2] = 40;
      }
    }
    break;

  case UNT_FIRE_EXPANSION_SMOKE_POWDER:
    if (this->m_effectTimer >= EffectLifetime(EF_DEMONICFIRE2) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_DEMONICFIRE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;

  case UNT_FIRE_EXPANSION_TEAR_GAS:
    if (this->m_effectTimer >= EffectLifetime(EF_DEMONICFIRE3) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_DEMONICFIRE3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\EF_FireWall.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;

  case UNT_WARMER:
    if (this->m_effectTimer >= EffectLifetime(EF_DEMONICFIRE4) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_DEMONICFIRE4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      g_soundMgr->PlayWave("effect\\S워머.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    }
    break;

  case UNT_ZENKAI_WATER:
    this->LaunchGroundEffects(EF_KO_ZENKAI_WATER, 0, 0);
    break;

  case UNT_ZENKAI_LAND:
    this->LaunchGroundEffects(EF_KO_ZENKAI_LAND, 0, 0);
    break;

  case UNT_ZENKAI_FIRE:
    this->LaunchGroundEffects(EF_KO_ZENKAI_FIRE, 0, 0);
    break;

  case UNT_ZENKAI_WIND:
    this->LaunchGroundEffects(EF_KO_ZENKAI_WIND, 0, 0);
    break;

  case UNT_MAKIBISHI:
    this->LaunchGroundEffects(EF_KO_MAKIBISHI, 0, 0);
    break;

  case UNT_VENOMFOG:
    this->LaunchGroundEffects(EF_VENOMFOG, 0, 0);
    break;

  case UNT_ICEMINE:
    if (this->m_effectTimer >= EffectLifetime(EF_ICEMINE) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_ICEMINE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_FLAMECROSS:
  case UNT_HELLBURNING:
    if (this->m_effectTimer >= EffectLifetime(EF_FIREWALL) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_FIREWALL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_KINGS_GRACE:
    if (this->m_effectTimer >= EffectLifetime(EF_LG_KINGS_GRACE) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_LG_KINGS_GRACE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_MAGMA_ERUPTION:
    if (this->m_effectTimer >= EffectLifetime(EF_NC_MAGMA_ERUPTION) - 1u) {
      this->m_effectTimer = 0;
      this->LaunchEffect(EF_NC_MAGMA_ERUPTION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;

  case UNT_FIRE_RAIN:
    if (this->m_effectTimer >= EffectLifetime(EF_FIRE_RAIN) - 1u) {
      this->m_effectTimer = 0;
      g_effectMgr->Spawn(0, EF_FIRE_RAIN, this->placement.position, 0, -1, 0, 0);
    }
    break;

  case UNT_GLITTERING_GREED:
    if (!this->m_hasEffect) {
      this->m_hasEffect = true;
      g_effectMgr->Spawn(0, EF_TETRA_VORTEX_FIRE_SUB, this->placement.position, 0, -1, 0, 0);
    }
    break;

  case UNT_SEEDTRAP:
    if (!this->m_hasEffect) {
      this->m_hasEffect = true;
      this->LaunchEffect(this->m_effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->m_effectId = EF_NEW_FEINTBOMB;
    }
    break;
  default:
    break;
  }

  ++this->m_effectTimer;
  return true;
}

// OFFSET: 0x00E4F370
// FUNCTION: fn_24289
void CMsgEffect::FollowOwner() {
  switch (this->m_type) {
    case MET_MISS:
    case MET_NUMBER:
    case MET_CRITICAL_EFFECT:
    case MET_NUMBER_CRITICAL:
    case MET_LUCKY_EFFECT:
    case MET_NUMBER_HALF:
    case MET_NUMBER_TOTAL:
    case MET_GUARD:
    case MET_BLUE_EFFECT:
      if (this->m_owner != nullptr) {
        CRenderObject* owner = this->m_owner;
        const float x = owner->placement.position.x;
        this->placement.position.x = x;
        this->m_velocity.x = x;
        const float z = owner->placement.position.z;
        this->placement.position.z = z;
        this->m_velocity.z = z;
      }
      this->blendFlags = 0x200;
      break;

    case MET_PKEFFECT:
    case MET_ANGELUS_EFFECT:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        this->placement.position.y -= 15.0f;
      }
      break;

    case MET_CRUSIS_EFFECT:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        this->placement.position.y -= 20.0f;
      }
      break;

    case MET_ICEEFFECT:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
      }
      break;

    case MET_UNKNOWN_28:
    case MET_UNKNOWN_29:
    case MET_UNKNOWN_30:
    case MET_QUEST_MARKER_6:
    case MET_QUEST_MARKER_7:
    case MET_QUEST_MARKER_10:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        if (this->render.state == MSGEFFECT_STATE_RED_EMOTION) {
          this->placement.position.y -= 10.0f;
        } else {
          this->placement.position.y -= 20.0f;
        }
        this->placement.position.x -= 3.0f;
      }
      break;

    case MET_COSTUME_BODY_EFFECT:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        this->placement.position.y = this->placement.position.y - static_cast<float>(this->m_owner->transformPriority) - 10.0f;
      }
      break;

    case MET_SHIELD_EFFECT:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        this->placement.position.y -= 25.0f;
      }
      break;

    case MET_EMOTION:
    case MET_MVP:
    case MET_SLEEP_EFFECT:
    case MET_STUN_EFFECT:
    case MET_SILENCE_EFFECT:
    case MET_LASSITUDE_EFFECT:
    case MET_MISFORTUNE_EFFECT:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        if (this->render.state == MSGEFFECT_STATE_RED_EMOTION) {
          this->placement.position.y -= 10.0f;
        } else {
          this->placement.position.y -= 20.0f;
        }
      }
      break;

    case MET_CURSE_EFFECT:
      if (this->m_owner != nullptr) {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        this->placement.position.y -= 15.0f;
        this->render.angle = this->m_owner->render.angle;
        const int dir = this->Get8Dir(this->render.angle);
        this->render.previousAnimation = this->render.animation + dir;
        switch (dir) {
          case SPRITE_DIR_LEFT:
          case SPRITE_DIR_UP_LEFT:
          case SPRITE_DIR_UP:
          case SPRITE_DIR_UP_RIGHT:
            this->render.depthLayer = 3;
            break;
          default:
            this->render.depthLayer = -3;
            break;
        }
      }
      break;

    case MET_WARG:
    case MET_BABY_WARG:
      if (this->m_owner != nullptr) {
        CWorld* scene = g_modeMgr.GetGameMode()->scene;
        const float dist = this->m_owner->CalcDist(this->placement.position.x, this->placement.position.z);
        const int dir = this->Get8Dir2(this->render.angle, 1);
        CRenderObject* owner = this->m_owner;
        if (this->activeMotion == 1) {
          this->render.previousAnimation = this->render.animation + dir + 12 + ((dir + 4 < 8) ? 8 : 0);
        } else if (dist > 15.0f) {
          const vector3d oldPosition = this->placement.position;
          vector2d direction;
          direction.x = this->placement.position.x - owner->placement.position.x;
          direction.y = this->placement.position.z - owner->placement.position.z;
          this->render.previousAnimation = this->render.animation + 8 + dir;
          direction.Normalize();
          const float radius = dist - 0.7f;
          if (radius <= 15.0f) {
            direction.x *= 14.9f;
            direction.y *= 14.9f;
          } else {
            direction.x *= radius;
            direction.y *= radius;
          }
          this->placement.position.x = direction.x + owner->placement.position.x;
          this->placement.position.z = direction.y + owner->placement.position.z;
          const float movedX = this->placement.position.x - oldPosition.x;
          const float movedZ = this->placement.position.z - oldPosition.z;
          this->travelDistance += SquareRoot(movedZ * movedZ + movedX * movedX);
          if (this->m_owner->render.state == ST_STAND && dist < 16.0f) {
            this->render.previousAnimation = this->render.animation + dir;
          }
        } else if (owner->render.state == ST_DAMAGE) {
          this->render.previousAnimation = this->render.animation + 0x18 + dir;
        } else if (owner->render.state == ST_DEAD) {
          this->render.previousAnimation = this->render.animation + 0x20 + dir;
        } else if (owner->render.state == ST_STAND || dist <= 14.0f) {
          this->render.previousAnimation = this->render.animation + dir;
        }
        this->Face(owner->placement.position.x, owner->placement.position.z);
        this->placement.position.y = scene->terrain->Height(this->placement.position.x, this->placement.position.z);
      }
      break;

    case MET_CART:
      if (this->m_owner != nullptr) {
        CWorld* scene = g_modeMgr.GetGameMode()->scene;
        const float dist = this->m_owner->CalcDist(this->placement.position.x, this->placement.position.z);
        const int dir = this->Get8Dir2(this->render.angle, 1);
        CRenderObject* owner = this->m_owner;
        this->render.previousAnimation = this->render.animation + dir;
        if (dist > 5.0f) {
          const vector3d oldPosition = this->placement.position;
          vector2d direction;
          direction.x = this->placement.position.x - owner->placement.position.x;
          direction.y = this->placement.position.z - owner->placement.position.z;
          direction.Normalize();
          this->placement.position.x = direction.x * 5.0f + owner->placement.position.x;
          this->placement.position.z = direction.y * 5.0f + owner->placement.position.z;
          const float movedX = this->placement.position.x - oldPosition.x;
          const float movedZ = this->placement.position.z - oldPosition.z;
          this->travelDistance += SquareRoot(movedZ * movedZ + movedX * movedX);
          CActRes* action = this->GetActRes();
          const unsigned frames = action->FrameCount(this->render.previousAnimation);
          this->render.curMotion = static_cast<int>(this->travelDistance * 0.23f * 4.0f / this->render.speed) % static_cast<int>(frames);
        }
        this->Face(owner->placement.position.x, owner->placement.position.z);
        this->placement.position.y = scene->terrain->Height(this->placement.position.x, this->placement.position.z);
      }
      break;

    case MET_BIRD:
      if (this->m_owner != nullptr && this->activeMotion == 0) {
        CWorld* scene = g_modeMgr.GetGameMode()->scene;
        const float dist = this->m_owner->CalcDist(this->placement.position.x, this->placement.position.z);
        const int dir = this->Get8Dir2(this->render.angle, 1);
        CRenderObject* owner = this->m_owner;
        this->render.previousAnimation = this->render.animation + dir;
        float movedX;
        float movedZ;
        bool approach = false;
        if (dist > 25.0f && this->motionInitialized == 0) {
          approach = true;
        } else if (dist <= 25.0f && this->motionInitialized == 0) {
          this->motionInitialized = 1;
          approach = true;
        }
        if (approach) {
          const vector3d oldPosition = this->placement.position;
          vector2d direction;
          direction.x = this->placement.position.x - owner->placement.position.x;
          direction.y = this->placement.position.z - owner->placement.position.z;
          direction.Normalize();
          this->placement.position.x += (owner->placement.position.x - this->placement.position.x) / 25.0f;
          this->placement.position.z += (owner->placement.position.z - this->placement.position.z) / 25.0f;
          this->render.curMotion = 8;
          movedX = this->placement.position.x - oldPosition.x;
          movedZ = this->placement.position.z - oldPosition.z;
          const float moved = SquareRoot(movedZ * movedZ + movedX * movedX);
          this->travelDistance += moved;
        } else if (dist > 12.0f && this->activeMotion == 0) {
          const vector3d oldPosition = this->placement.position;
          vector2d direction;
          direction.x = this->placement.position.x - owner->placement.position.x;
          direction.y = this->placement.position.z - owner->placement.position.z;
          direction.Normalize();
          this->placement.position.x += (owner->placement.position.x - this->placement.position.x) / dist;
          this->placement.position.z += (owner->placement.position.z - this->placement.position.z) / dist;
          movedX = this->placement.position.x - oldPosition.x;
          movedZ = this->placement.position.z - oldPosition.z;
          const float moved = SquareRoot(movedZ * movedZ + movedX * movedX);
          this->travelDistance += moved;
        } else if (dist > 3.0f) {
          const vector3d oldPosition = this->placement.position;
          vector2d direction;
          direction.x = this->placement.position.x - owner->placement.position.x;
          direction.y = this->placement.position.z - owner->placement.position.z;
          direction.Normalize();
          this->placement.position.x += (owner->placement.position.x - this->placement.position.x) / 20.0f;
          this->placement.position.z += (owner->placement.position.z - this->placement.position.z) / 20.0f;
          movedX = this->placement.position.x - oldPosition.x;
          movedZ = this->placement.position.z - oldPosition.z;
          const float moved = SquareRoot(movedZ * movedZ + movedX * movedX);
          this->travelDistance += moved;
        }
        this->Face(owner->placement.position.x, owner->placement.position.z);
        this->placement.position.y = scene->terrain->Height(this->placement.position.x, this->placement.position.z) - 25.0f;
      }
      break;

    case MET_CURSOR_EFFECT:
      if (this->m_owner == nullptr) {
        break;
      }
      {
        const CRenderObject* owner = this->m_owner;
        this->placement.position = owner->placement.position;
        this->placement.position.y -= 20.0f;
      }
    default:
      if (this->m_type == MET_NUMBER_HEAL) {
        this->placement.position.x = this->m_owner->placement.position.x;
        this->placement.position.z = this->m_owner->placement.position.z;
      }
      break;

    case MET_ICEBREAKEFFECT:
      break;
  }
}

// OFFSET: 0x00E4F320
// FUNCTION: fn_50912
void CSummonActorEffect::UpdateAlpha() {
  const int alpha = g_serviceOptions.Get(TT_HIDE_SUMMON_ON_OFF) != 0 ? 0x32 : 0xFF;
  this->SetColor(alpha, this->render.colorChannels.red, this->render.colorChannels.green, this->render.colorChannels.blue);
}

// OFFSET: 0x00E4F2D0
// FUNCTION: fn_24288
bool CSummonActorEffect::OnProcess() {
  const bool result = this->CMsgEffect::OnProcess();
  this->UpdateAlpha();
  return result;
}

// OFFSET: 0x00E50340
// FUNCTION: fn_24293
void CMsgEffect::Render(int argument) {
  switch (this->m_type) {
    case MET_MISS:
    case MET_NUMBER:
    case MET_CRITICAL_EFFECT:
    case MET_NUMBER_CRITICAL:
    case MET_NUMBER_HALF:
    case MET_NUMBER_TOTAL:
    case MET_NUMBER_HEAL:
      if (!g_msgEffectShowSpecial) {
        return;
      }
      break;
  }

  if (this->m_visible) {
    this->CRenderObject::Render(argument);
  }
}

// OFFSET: 0x00E512B0
// FUNCTION: fn_24301
void CMsgEffect::SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) {
  const vector3d* position = reinterpret_cast<const vector3d*>(static_cast<std::intptr_t>(b));
  switch (message) {
    case AM_REQ_ATTACK:
      if (this->m_type == MET_BIRD) {
        this->m_velocity.x = (position->x - this->placement.position.x) / 10.0f;
        this->m_velocity.y = (position->y - this->placement.position.y) / 10.0f;
        this->m_velocity.z = (position->z - this->placement.position.z) / 10.0f;
        this->activeMotion = 1;
        this->motionInitialized = 0;
      } else if (this->m_type == MET_WARG || this->m_type == MET_BABY_WARG) {
        this->m_velocity.x = (position->x - this->placement.position.x) / 10.0f;
        this->m_velocity.y = (position->y - this->placement.position.y) / 10.0f;
        this->m_velocity.z = (position->z - this->placement.position.z) / 10.0f;
        this->activeMotion = 1;
        this->processTick = 0;
      } else {
        this->EffectActor::SendMsg(sender, message, b, c, d, e, 0, 0);
      }
      return;

    case AM_MSGMASTER_DEAD:
      this->m_owner = nullptr;
      switch (this->m_type) {
        case MET_ICEBREAKEFFECT:
        case MET_MISS:
        case MET_NUMBER:
        case MET_CRITICAL_EFFECT:
        case MET_NUMBER_CRITICAL:
        case MET_LUCKY_EFFECT:
        case MET_NUMBER_HALF:
        case MET_NUMBER_TOTAL:
        case MET_BLUE_EFFECT:
          break;

        default:
          this->m_finished = 1;
          break;
      }
      return;

    case AM_DISAPPEAR:
      this->m_finished = 1;
      return;

    case AM_SET_MASTER_POINTER:
      this->m_owner = static_cast<CGameActor*>(sender);
      switch (this->m_type) {
        case MET_CART:
        case MET_BIRD:
        case MET_WARG:
        case MET_BABY_WARG:
          if (sender != nullptr) {
            const CRenderObject* owner = static_cast<const CRenderObject*>(sender);
            this->placement.position.x = owner->placement.position.x - ClientSine(static_cast<int>(owner->render.angle)) * 5.0f;
            this->placement.position.z = ClientCosine(static_cast<int>(this->m_owner->render.angle)) * 5.0f + this->m_owner->placement.position.z;
          }
          break;

        case MET_ICEBREAKEFFECT:
          if (sender != nullptr) {
            const CRenderObject* owner = static_cast<const CRenderObject*>(sender);
            this->placement.position = owner->placement.position;
          }
          break;
      }
      return;

    case AM_SETMASTERGID:
      this->m_type = static_cast<int>(c);
      this->m_value = static_cast<int>(b);
      switch (static_cast<int>(c)) {
        case MET_WARG:
          this->render.flatDepth = 0;
          this->render.depthLayer = 0;
          this->render.shadowVisible = 1;
          this->render.shadowScale = 2.0f;
          break;

        case MET_CART:
        case MET_BABY_WARG:
          this->render.flatDepth = 0;
          this->render.depthLayer = 0;
          this->render.shadowVisible = 1;
          this->render.shadowScale = 1.0f;
          break;

        case MET_BIRD:
          this->render.flatDepth = 0;
          this->render.depthLayer = 0;
          break;

        case MET_PKEFFECT:
          this->SetColor(0x7F, 0xFF, 0, 0);
          break;

        case MET_CURSE_EFFECT:
          this->SetColor(0x7F, -1, -1, -1);
          this->render.flatDepth = 0;
          this->render.depthLayer = 5;
          break;

        case MET_ICEEFFECT:
        case MET_ICEBREAKEFFECT:
          this->render.flatDepth = 0;
          this->render.depthLayer = 5;
          break;
      }
      return;

    case AM_SETPOS2: {
      int offset = 0;
      switch (this->m_type) {
        case MET_NUMBER_TOTAL:
          offset = 15;
        case MET_NUMBER:
        case MET_NUMBER_CRITICAL:
        case MET_NUMBER_HALF:
          this->SetSpriteName(FormatOwnedString("%s.spr", g_session.m_damageResourceName.c_str()).c_str());
          this->SetActionName(FormatOwnedString("%s.act", g_session.m_damageResourceName.c_str()).c_str());
          this->render.animation = 0;
          this->render.previousAnimation = 0;
          this->placement.position = *position;
          this->placement.position.y -= static_cast<float>(offset + 12);
          this->m_baseY = this->placement.position.y;
          this->render.visible = 1;
          this->render.curMotion = static_cast<int>(c);
          if (this->render.curMotion < 0 || this->render.curMotion > 11) {
            this->render.curMotion = 0;
          }
          this->m_digit = this->render.spriteOffsetX = static_cast<int>(d);
          this->m_scale = this->render.scale = 5.0f;
          this->render.depthLayer = -2;
          this->render.motionStartTime = timeGetTime();
          break;

        case MET_MISS:
          this->m_baseX = this->placement.position.x;
          break;

        default:
          if (this->m_type == MET_NUMBER_HEAL) {
            this->SetSpriteName(FormatOwnedString("%s.spr", g_session.m_damageResourceName.c_str()).c_str());
            this->SetActionName(FormatOwnedString("%s.act", g_session.m_damageResourceName.c_str()).c_str());
            this->render.animation = 0;
            this->render.previousAnimation = 0;
            this->placement.position = *position;
            this->placement.position.y -= static_cast<float>(offset + 12);
            this->m_baseY = this->placement.position.y;
            this->m_baseX = this->placement.position.x;
            this->render.visible = 1;
            this->render.curMotion = static_cast<int>(c);
            if (this->render.curMotion < 0 || this->render.curMotion > 11) {
              this->render.curMotion = 0;
            }
            this->m_digit = this->render.spriteOffsetX = static_cast<int>(d);
            this->m_scale = this->render.scale = 5.0f;
            this->render.depthLayer = -2;
            this->render.motionStartTime = timeGetTime();
          }
          break;
      }
      return;
    }

    case AM_SETPOS: {
      this->render.visible = 1;
      this->render.motionStartTime = timeGetTime();
      if (c != 0) {
        const std::string* names = reinterpret_cast<const std::string*>(static_cast<std::intptr_t>(c));
        this->SetSpriteName(names[0].c_str());
        this->SetActionName(names[1].c_str());
      }

      if (d == 1000) {
        this->SetAction(10, 4, MT_LOOP);
        this->render.state = MSGEFFECT_STATE_RED_EMOTION;
        this->render.color = 0xFFFF0000;
      } else {
        this->SetAction(static_cast<unsigned>(d), 4, MT_ONETIME);
      }

      switch (this->m_type) {
        case MET_CART:
        case MET_WARG:
        case MET_BABY_WARG:
          break;

        case MET_ICEBREAKEFFECT:
          this->placement.position = *position;
          break;

        case MET_GUARD:
          this->placement.position = *position;
          this->placement.position.y -= 2.0f;
          this->m_baseY = this->placement.position.y;
          this->render.curMotion = 0;
          this->m_scale = this->render.scale = 1.0f;
          this->render.depthLayer = -5;
          break;

        case MET_MISS:
          this->placement.position = *position;
          this->placement.position.y -= 12.0f;
          this->m_baseY = this->placement.position.y;
          this->m_baseX = this->placement.position.x;
          this->render.curMotion = 0;
          this->m_scale = this->render.scale = 5.0f;
          this->render.depthLayer = -5;
          break;

        case MET_CRITICAL_EFFECT:
        case MET_BLUE_EFFECT:
          this->placement.position = *position;
          this->placement.position.y -= 12.0f;
          this->m_baseY = this->placement.position.y;
          this->render.curMotion = 1;
          this->m_scale = this->render.scale = 3.0f;
          this->render.depthLayer = -5;
          this->render.color = 0xFFAAAAAA;
          break;

        case MET_ANGELUS_EFFECT:
        case MET_CRUSIS_EFFECT:
          this->render.curMotion = 1;
          this->render.visible = 0;
          break;

        case MET_BIRDEFFECT:
          this->placement.position = *position;
          this->placement.position.y -= 12.0f;
          this->m_baseY = this->placement.position.y;
          this->render.curMotion = 0;
          this->render.depthLayer = -5;
          break;

        default:
          this->placement.position = *position;
          this->placement.position.y -= 20.0f;
          break;
      }
      return;
    }
  }

  this->EffectActor::SendMsg(sender, message, b, c, d, e, 0, 0);
}
