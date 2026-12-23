#include "Utility/Math/ClientAngles.h"
#include "Contents/Actors/Npc.h"
#include "Contents/Movement/TerrainPathSearch.h"
#include "Render/Projection/RenderProjection.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Render/Projection/RenderProjection.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Skills/SkillId.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Actors/GrannyCorpse.h"
#include "Contents/Actors/GrannyGameActor.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Actors/ActorPickNode.h"
#include "Contents/Effects/Core/MsgEffect.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Session/Session.h"
#include "Client/Replay/Replay.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/CharacterRender.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "Render/DX9/RendererDX9.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/MousePointer.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/EffectActors.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Skills/EnergyOrbEffect.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Skills/TetraBallEffect.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Contents/World/WorldProximity.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/UIWindowMgr.h"
#include "Render/Primitives/LightmappedPrimitive.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Renderer.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Bitmap/EmblemResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/World/TerrainResource.h"
#include "Script/LuaScript.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Math/ScalarConversion.h"
#include "Contents/Monster/ChampionMonsterMgr.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Ground/TerrainHeight.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <list>
#include <string>
#include <vector>
#include <windows.h>
#include <timeapi.h>
#include "Contents/Guild/GuildInfo.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

// GLOBAL: gl_25173
int g_playerPoisoned;

// OFFSET: 0x004A60A0
// FUNCTION: fn_48934
// GLOBAL: gl_25144
CActorPickNode g_actorPickNode;

// GLOBAL: gl_25186
int g_pickModifierKey;

// GLOBAL: gl_25187
int g_pickInvert;

struct CharacterRenderDrawItem {
  int flags;
  RenderCommand* command;
};

// GLOBAL: gl_24798
int g_multiHitInterval = 200;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(C3dGrannyGameActor, model) == 0x414);
static_assert(offsetof(C3dGrannyGameActor, motionProgress) == 0x52C);
static_assert(offsetof(C3dGrannyGameActor, motion) == 0x544);
static_assert(offsetof(C3dGrannyGameActor, controls) == 0x658);
static_assert(offsetof(C3dGrannyGameActor, commands) == 0x41C);
static_assert(offsetof(C3dGrannyGameActor, vertices) == 0x494);
static_assert(offsetof(C3dGrannyGameActor, alpha) == 0x53C);
static_assert(offsetof(C3dGrannyGameActor, name) == 0x54C);
static_assert(offsetof(C3dGrannyGameActor, renderState) == 0x650);
static_assert(offsetof(C3dGrannyGameActor, initializeFacing) == 0x6A8);
static_assert(offsetof(C3dGrannyGameActor, texture) == 0xDB8);
static_assert(offsetof(C3dGrannyGameActor, angle) == 0x538);
static_assert(offsetof(C3dGrannyGameActor, brightness) == 0x540);
static_assert(offsetof(C3dGrannyGameActor, meshTextures) == 0x6AC);
static_assert(offsetof(C3dGrannyGameActor, meshTransforms) == 0x814);
static_assert(offsetof(C3dGrannyGameActor, litPositions) == 0xDBC);
static_assert(offsetof(CGrannyCorpse3d, tick) == 0x140);
static_assert(offsetof(CGrannyCorpse3d, alpha) == 0x148);
static_assert(offsetof(CGrannyCorpse3d, startClock) == 0x128);
static_assert(sizeof(CGrannyCorpse3d) == 0x258);
#endif

// OFFSET: 0x00CAB610
// FUNCTION: fn_21028
bool CGameActor::FindRoute(int startX, int startY, int fractionX, int fractionY, int destX, int destY, int speed) {
  float scaledSpeed = 0.0f;
  MovementRouteInterpolation& route = this->route;
  bool found;
  if (g_replayAnimationScaling != 0) {
    scaledSpeed = Replay::Instance().DelayScale() * static_cast<float>(speed);
    found = g_pathFinder.FindPath(this->routeStartTick, startX, startY, fractionX, fractionY, destX, destY, static_cast<int>(scaledSpeed), route, this->objectType);
  } else {
    found = g_pathFinder.FindPath(this->routeStartTick, startX, startY, fractionX, fractionY, destX, destY, speed, route, this->objectType);
  }

  if (found) {
    std::uint32_t endTick;
    route.EndTick(&endTick);
    const std::uint32_t now = g_session.GetServerTime();
    if (endTick <= now) {
      const int retrySpeed = g_replayAnimationScaling != 0 ? static_cast<int>(scaledSpeed) * 10 / 13 : speed * 10 / 13;
      this->routeStartTick = now;
      found = g_pathFinder.FindPath(now, startX, startY, fractionX, fractionY, destX, destY, retrySpeed, route, this->objectType);
    }
  }

  return found;
}

// OFFSET: 0x00CACF20
// FUNCTION: fn_21049
std::uint32_t ResolveSkillId(std::uint32_t id) {
  if (g_session.GetPlayerSkillMode() != 1 || (id != AT_PRIMAL_CLAW && id != AT_FERAL_CLAW)) {
    return id;
  }

  if (g_session.HasSkillEffect(EFST_ALPHA_CLAW_READY)) {
    const std::optional<CSkillInfo*> skill = g_session.m_skillBundle.FindIndexed(AT_ALPHA_CLAW);
    if (skill && (*skill)->IsValid()) {
      return AT_ALPHA_CLAW;
    }
  }

  if (g_session.HasSkillEffect(EFST_FERAL_CLAW_READY)) {
    const std::optional<CSkillInfo*> skill = g_session.m_skillBundle.FindIndexed(AT_FERAL_CLAW);
    if (skill && (*skill)->IsValid()) {
      return AT_FERAL_CLAW;
    }
  }

  return id;
}

// OFFSET: 0x00CAFDC0
// FUNCTION: fn_21089
bool CRenderObject::OnProcess() {
  return false;
}

// OFFSET: 0x00CB0500
// FUNCTION: fn_21094
void CRenderObject::ProcessMotion() {
  const int direction = this->Get8Dir(this->render.angle);
  this->render.previousAnimation = this->render.animation + direction;
  g_modeMgr.GetGameMode();
  const float frame = static_cast<float>(static_cast<double>(timeGetTime() - this->render.motionStartTime) / 24.0);
  CActRes* action = this->render.action;
  if (this->render.state == ST_AB_SPECIAL) {
    action = static_cast<CActRes*>(ResourceMgr::Instance().Load("인간족\\몸통\\여\\아크비숍_여2.Act"));
  }
  if (action == nullptr) {
    return;
  }

  if (this->render.animationSequenceActive != 0) {
    this->render.sequenceAnimation = this->render.sequenceAnimations[this->render.sequenceIndex];
    this->render.sequenceFrame = this->render.sequenceFrames[this->render.sequenceIndex];
    if (this->render.sequenceFinished != 0) {
      this->render.animation = this->render.sequenceAnimations[4];
      this->render.previousAnimation = this->render.sequenceAnimations[4] + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrames[4];
      if (this->render.sequenceDeadline <= 0) {
        this->render.animationSequenceActive = 0;
        this->render.motionType = 1;
      }
    } else {
      this->render.animation = this->render.sequenceAnimation;
      this->render.previousAnimation = this->render.sequenceAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrame;
    }
    if (this->render.sequenceTimed == 0) {
      return;
    }
    if (timeGetTime() >= this->render.sequenceDeadline) {
      this->render.animationSequenceActive = 0;
      this->render.sequenceDeadline = 0;
      this->render.motionType = 1;
      this->render.isMotionFinished = true;
    }
    if (this->render.sequenceFinished == 0 && this->render.sequenceTick % this->render.sequenceInterval == 0) {
      ++this->render.sequenceIndex;
    }
    if (this->render.sequenceIndex > this->render.sequenceLast) {
      if (this->render.sequenceLoop != 0) {

        ++this->render.sequenceTick;
        this->render.sequenceIndex = 0;
        return;
      } else {
        this->render.sequenceIndex = this->render.sequenceLast;
        this->render.sequenceFinished = 1;
      }
    }
    ++this->render.sequenceTick;
  } else if (this->render.timedSequenceActive != 0) {
    if (this->render.sequenceFinished != 0) {
      this->render.animation = this->render.sequenceFinishAnimation;
      this->render.previousAnimation = this->render.sequenceFinishAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFinishFrame;
      if (this->render.sequenceDeadline <= 0) {
        this->render.frameSequenceActive = 0;
        this->render.motionType = 1;
      }
    } else {
      this->render.animation = this->render.sequenceAnimation;
      this->render.previousAnimation = this->render.sequenceAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrame;
    }
    if (this->render.sequenceTimed == 0) {
      return;
    }
    if (timeGetTime() >= this->render.sequenceDeadline) {
      this->render.frameSequenceActive = 0;
      this->render.sequenceDeadline = 0;
      this->render.motionType = 1;
      this->render.isMotionFinished = true;
    }
    if (this->render.sequenceFinished == 0) {
      if (this->render.sequenceMode == ACTOR_SEQUENCE_REVERSE) {
        this->render.sequenceFrame =
          static_cast<unsigned char>(~static_cast<int>(frame * -2.0f / this->render.speed) - this->render.sequenceLast);
      } else {
        this->render.sequenceFrame = static_cast<unsigned char>((frame + frame) / this->render.speed);
      }
    }
    if (this->render.sequenceFrame > this->render.sequenceLast) {
      if (this->render.sequenceMode == ACTOR_SEQUENCE_PLAY_THEN_REVERSE) {
        ++this->render.sequenceTick;
        this->render.sequenceMode = ACTOR_SEQUENCE_REVERSE;
        this->render.sequenceFrame = 0;
        return;
      }
      this->render.sequenceMode = ACTOR_SEQUENCE_NONE;
      this->render.sequenceFrame = this->render.sequenceLast;
      this->render.sequenceFinished = 1;
    }
    ++this->render.sequenceTick;
  } else if (this->render.frameSequenceActive != 0) {
    if (this->render.sequenceFinished != 0) {
      this->render.animation = this->render.sequenceFinishAnimation;
      this->render.previousAnimation = this->render.sequenceFinishAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFinishFrame;
      if (this->render.sequenceDeadline <= 0) {
        this->render.frameSequenceActive = 0;
        this->render.motionType = 1;
      }
    } else {
      this->render.animation = this->render.sequenceAnimation;
      this->render.previousAnimation = this->render.sequenceAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrame;
    }
    if (this->render.sequenceTimed == 0) {
      return;
    }
    if (timeGetTime() >= this->render.sequenceDeadline) {
      this->render.frameSequenceActive = 0;
      this->render.sequenceDeadline = 0;
      this->render.motionType = 1;
      this->render.isMotionFinished = true;
    }
    if (this->render.sequenceFinished == 0 && this->render.sequenceTick % this->render.sequenceInterval == 0) {
      if (this->render.sequenceLoop != 0 && this->render.sequenceFinishAnimation == 0 && this->render.sequenceFinishFrame != 0) {
        --this->render.sequenceFrame;
        this->render.sequenceFinishFrame = 0;
      } else {
        ++this->render.sequenceFrame;
      }
    }
    if (this->render.sequenceFrame > this->render.sequenceLast) {
      if (this->render.sequenceLoop != 0) {
        if (this->render.sequenceFinishAnimation == 0) {
          this->render.sequenceFrame = this->render.sequenceIndex + 1;
          this->render.sequenceFinishFrame = 1;
          ++this->render.sequenceTick;
          return;
        } else {
          this->render.sequenceFrame = this->render.sequenceIndex;
        }
      } else {
        this->render.sequenceFinished = 1;
        this->render.sequenceFrame = this->render.sequenceLast;
      }
    }
    ++this->render.sequenceTick;
  } else {
    if (this->render.isMotionFinished || this->render.isMotionFreezed) {
      const int last = static_cast<int>(action->FrameCount(this->render.previousAnimation)) - 1;
      if (this->render.curMotion > last) {
        this->render.curMotion = last;
      }
      return;
    }

    int count;
    int motion;
    float progress;
    switch (this->render.motionType) {
      case MT_LOOP:
        this->render.curMotion =
          static_cast<int>(frame / this->render.speed) % static_cast<int>(action->FrameCount(this->render.previousAnimation));
        return;
      case MT_ONETIME:
        count = static_cast<int>(action->FrameCount(this->render.previousAnimation));
        progress = frame / this->render.speed;
        motion = static_cast<int>(progress);
        break;
      case MT_STATIC: {
        if (this->render.state != ST_ATTACK) {
          return;
        }
        count = static_cast<int>(action->FrameCount(this->render.previousAnimation));
        float elapsed = frame;
        motion = static_cast<int>(frame / this->render.speed);
        if (motion == 2 || motion == 3) {
          elapsed = this->render.speed * g_effectIconRadius;
          motion = 4;
        }
        progress = elapsed / this->render.speed;
        break;
      }
      default:
        return;
    }

    this->render.curMotion = motion % count;
    progress /= static_cast<float>(count);
    if (progress >= g_projectionDepthNumerator) {
      this->render.curMotion = count - 1;
      if (progress >= this->render.motionFinishThreshold) {
        this->render.isMotionFinished = true;
      }
    }
  }
}

// OFFSET: 0x00CB0AD0
// FUNCTION: fn_21096
void CRenderObject::PlayFrameSounds() {
  int lastMotion = static_cast<int>(this->render.lastSoundMotion);
  if (lastMotion != this->render.curMotion || this->render.lastSoundAnimation != static_cast<std::uint32_t>(this->render.animation)) {
    if (this->render.lastSoundAnimation != static_cast<std::uint32_t>(this->render.animation)) {
      this->render.lastSoundMotion = 0;
      lastMotion = 0;
    }
    CActRes* action = this->render.action;
    if (lastMotion < this->render.curMotion) {
      for (int motion = lastMotion + 1; motion <= this->render.curMotion; ++motion) {
        const int soundIndex = action->Frame(this->render.previousAnimation, motion).sound;
        if (-1 != soundIndex) {
          std::string sound = action->Sound(soundIndex);
          if (std::string::npos != sound.find(".wav", 0)) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            CWorld* world = mode->scene;
            const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
            CSoundMgr* soundMgr = g_soundMgr;
            soundMgr->PlayWave(
              sound.c_str(), this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
            );
          }
        }
      }
    } else if (this->render.curMotion < lastMotion) {
      const int count = static_cast<int>(action->FrameCount(this->render.previousAnimation));
      lastMotion = static_cast<int>(this->render.lastSoundMotion);
      if (lastMotion >= count) {
        lastMotion = count - 1;
        this->render.lastSoundMotion = static_cast<std::uint32_t>(lastMotion);
      }
      for (int motion = lastMotion + 1; motion < count; ++motion) {
        const int soundIndex = action->Frame(this->render.previousAnimation, motion).sound;
        if (-1 != soundIndex) {
          std::string sound = action->Sound(soundIndex);
          if (std::string::npos != sound.find(".wav", 0)) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            CWorld* world = mode->scene;
            const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
            CSoundMgr* soundMgr = g_soundMgr;
            soundMgr->PlayWave(
              sound.c_str(), this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
            );
          }
        }
      }
      for (int motion = 0; motion <= this->render.curMotion; ++motion) {
        const int soundIndex = action->Frame(this->render.previousAnimation, motion).sound;
        if (-1 != soundIndex) {
          std::string sound = action->Sound(soundIndex);
          if (std::string::npos != sound.find(".wav")) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            CWorld* world = mode->scene;
            const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
            CSoundMgr* soundMgr = g_soundMgr;
            soundMgr->PlayWave(
              sound.c_str(), this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
            );
          }
        }
      }
    }
  }
  this->render.lastSoundMotion = static_cast<std::uint32_t>(this->render.curMotion);
  this->render.lastSoundAnimation = static_cast<std::uint32_t>(this->render.animation);
}

// OFFSET: 0x00CBF920
// FUNCTION: fn_21115
void CRenderObject::SendMsg(CGameObject*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t) {
}

// OFFSET: 0x00CBF930
// FUNCTION: fn_21116
void CRenderObject::SetActionName(const char* name) {
  if (this->render.action) {
    this->render.action->Unlock();
  }

  this->render.action = static_cast<CActRes*>(ResourceMgr::Instance().Load(name));

  if (this->render.action) {
    this->render.action->Lock();
  }
}

// OFFSET: 0x00CC2D40
// FUNCTION: fn_21144
void CRenderObject::SetRenderInfo(const float*, float, float) {
}

// OFFSET: 0x00CC2DA0
// FUNCTION: fn_21146
__declspec(noinline) void CGameActor::SetSexBit(int value) {
  this->sex = value & 1;
}

// OFFSET: 0x00CC2E00
// FUNCTION: fn_21151
void CRenderObject::SetSpriteName(const char* name) {
  if (this->render.sprite) {
    this->render.sprite->Unlock();
  }

  this->render.sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(name));

  if (this->render.sprite) {
    this->render.sprite->Lock();
  }
}

// OFFSET: 0x00CC3DC0
// FUNCTION: fn_21154
void CRenderObject::SetTlvert(float x, float y) {
  this->render.screenX = static_cast<int>(x);
  this->render.screenY = static_cast<int>(y);
}

// OFFSET: 0x00CACEA0
// FUNCTION: fn_46350
float CRenderObject::GetScaledActionSpeed(unsigned animation, float scale) const {
  if (this->render.action == nullptr) {
    return 1.0f;
  }
  if (scale <= 0.0f) {
    return 1.0f;
  }
  const float speed = this->render.action->Speed(animation);
  return (std::max)(speed, 1.0f) * scale;
}

// OFFSET: 0x00CACE40
// FUNCTION: fn_46349
float CRenderObject::GetMotionActionSpeed(unsigned animation) const {
  return this->GetScaledActionSpeed(animation, this->render.motionSpeedScale);
}

// OFFSET: 0x00CBFAE0
// FUNCTION: fn_21118
void CRenderObject::SetAction(unsigned animation, int, int repeat) {
  const auto setSpeed = [this](float speed) {
    if (g_replayAnimationScaling != 0) {
      const float scaled = speed * Replay::Instance().AnimationScale();
      if (scaled > 0.0f) {
        this->render.speed = scaled;
      }
    } else if (speed > 0.0f) {
      this->render.speed = speed;
    }
  };
  setSpeed(this->render.action->Speed(animation));
  if (this->render.speed < 1.0f) {
    setSpeed(1.0f);
  }
  setSpeed(this->render.speed * this->render.motionSpeedScale);

  this->render.animation = animation;
  this->render.previousAnimation = animation;
  this->render.curMotion = 0;
  this->render.motionType = repeat;
  this->render.isMotionFinished = 0;
  this->render.motionFinishThreshold = 1.0f;
  this->render.motionSpeedScale = 1.0f;
  this->render.frameSequenceActive = 0;
  this->render.animationSequenceActive = 0;
  this->render.timedSequenceActive = 0;
}

// OFFSET: 0x00CBFC00
// FUNCTION: fn_21119
void CRenderObject::SetColor(int alpha, int red, int green, int blue) {
  SpriteColor& channels = this->render.colorChannels;
  if (alpha != -1) {
    channels.alpha = static_cast<unsigned char>(alpha);
  }
  if (red != -1) {
    channels.red = static_cast<unsigned char>(red);
  }
  if (green != -1) {
    channels.green = static_cast<unsigned char>(green);
  }
  if (blue != -1) {
    channels.blue = static_cast<unsigned char>(blue);
  }
}

// OFFSET: 0x00CAF050
// FUNCTION: fn_21078
void CRenderObject::ModifyArgb(int alpha, int red, int green, int blue) {
  if (this->render.colorLocked == 0) {
    int newAlpha = this->render.colorChannels.alpha + alpha;
    int newRed = this->render.colorChannels.red + red;
    int newGreen = this->render.colorChannels.green + green;
    int newBlue = this->render.colorChannels.blue + blue;
    this->render.colorChannels.alpha = static_cast<unsigned char>(std::min(std::max(newAlpha, 0), 255));
    this->render.colorChannels.red = static_cast<unsigned char>(std::min(std::max(newRed, 0), 255));
    this->render.colorChannels.green = static_cast<unsigned char>(std::min(std::max(newGreen, 0), 255));
    this->render.colorChannels.blue = static_cast<unsigned char>(std::min(std::max(newBlue, 0), 255));
  }
}

// OFFSET: 0x00CC1C20
// FUNCTION: fn_21125
void CGameActor::SetSpGauge(unsigned char value, int extra) {
  this->hasSp = value;
  this->spGaugeValue = extra;
}

// OFFSET: 0x00CC1D20
// FUNCTION: fn_21127
void CGameActor::RaiseTransformPriority(int value) {
  if (value <= 0 || this->transformPriority < value) {
    this->transformPriority = value;
  }
}

// OFFSET: 0x00CC1E70
// FUNCTION: fn_21130
void CRenderObject::SetSequenceDeadline(std::uint32_t duration) {
  this->render.sequenceDeadline = timeGetTime() + duration;
}

// OFFSET: 0x00CC1E90
// FUNCTION: fn_21131
void CRenderObject::SetSequenceInterval(unsigned char interval) {
  this->render.sequenceInterval = interval;
}

// OFFSET: 0x00CC1EA0
// FUNCTION: fn_21132
void CRenderObject::SetAnimationSequence(
  int animation0, int frame0, int animation1, int frame1, int animation2, int frame2, int animation3, int frame3, int animation4, int frame4,
  int timed, std::uint32_t duration, int loop
) {
  this->render.sequenceAnimations[0] = animation0;
  this->render.sequenceFrames[0] = frame0;
  this->render.sequenceAnimations[1] = animation1;
  this->render.sequenceFrames[1] = frame1;
  this->render.sequenceAnimations[2] = animation2;
  this->render.sequenceFrames[2] = frame2;
  this->render.sequenceAnimations[3] = animation3;
  this->render.sequenceFrames[3] = frame3;
  this->render.sequenceAnimations[4] = animation4;
  this->render.sequenceFrames[4] = frame4;
  this->render.sequenceAnimation = animation0;
  this->render.sequenceFrame = frame0;
  this->render.sequenceIndex = 0;
  this->render.sequenceLast = 4;
  this->render.sequenceLoop = loop;
  this->render.sequenceTimed = timed;
  this->render.sequenceFinished = 0;
  this->render.animationSequenceActive = 1;
  this->render.frameSequenceActive = 0;
  this->render.timedSequenceActive = 0;
  this->render.sequenceDeadline = timed != 0 ? timeGetTime() + duration : 0;
  this->render.sequenceTick = 1;
}

// OFFSET: 0x00CC1FA0
// FUNCTION: fn_21133
void CRenderObject::SetFrameSequence(
  int animation, int firstFrame, int lastFrame, int finishAnimation, int finishFrame, int timed, std::uint32_t duration, int loop
) {
  this->render.sequenceAnimation = animation;
  this->render.sequenceFrame = firstFrame;
  this->render.sequenceIndex = firstFrame;
  this->render.sequenceLast = lastFrame;
  this->render.sequenceFinishAnimation = finishAnimation;
  this->render.sequenceFinishFrame = finishFrame;
  this->render.sequenceLoop = loop;
  this->render.sequenceTimed = timed;
  this->render.sequenceFinished = 0;
  this->render.frameSequenceActive = 1;
  this->render.timedSequenceActive = 0;
  this->render.animationSequenceActive = 0;
  this->render.sequenceDeadline = timed != 0 ? timeGetTime() + duration : 0;
  this->render.sequenceTick = 1;
}

// OFFSET: 0x00CC2050
// FUNCTION: fn_21134
void CGameActor::SetGroupMemberVisible(int value) {
  this->isGroupMemberVisible = value;
}

// OFFSET: 0x00CC26F0
// FUNCTION: fn_50918
void CGameActor::GetGroundLighting(float& red, float& green, float& blue) {
  if (g_serviceOptions.Get(TT_LIGHTMAP_ON_OFF)) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    GroundGeometry* ground = mode->scene->ground;
    if (ground->IsNewVer()) {
      int column;
      int row;
      mode->WorldCell(this->placement.position.x, this->placement.position.z, column, row);
      ground->Lighting(column, row, red, green, blue);
    }
  }
}

// OFFSET: 0x00CC2780
// FUNCTION: fn_21140
void CRenderObject::SetAnimationSpeed(float speed) {
  if (g_replayAnimationScaling != 0) {
    speed *= Replay::Instance().AnimationScale();
  }
  if (speed > 0.0f) {
    this->render.speed = speed;
  }
}

// OFFSET: 0x00CC2810
// FUNCTION: fn_21142
void CGameActor::SetHealthState(int value) {
  this->healthState = value;
}

// OFFSET: 0x00CBF970
// FUNCTION: fn_21117
void CGameActor::SetAction(unsigned animation, int motion, int repeat) {
  if (this->objectType == NPC_PET_TYPE) {
    if (!this->render.action || static_cast<int>(this->render.action->animations.size()) <= static_cast<int>(animation)) {
      return;
    }
  }

  CRenderObject::SetAction(animation, motion, repeat);
  this->isNeverAnimation = 0;
  this->attackMotion = -1.0f;
}

// OFFSET: 0x00CC15F0
// FUNCTION: fn_21121
int CRenderObject::HoverHeight() {
  short height;
  char warm;

  this->render.hoverAngle += 2;
  if (this->render.hoverAngle >= 360) {
    this->render.hoverAngle -= 360;
  }

  warm = 0;
  if ((this->render.flags & 0x40000) == 0x40000) {
    warm = 1;
  }

  if (this->render.state == ST_STAND || this->render.state == ST_MOVE || warm == 1) {
    if (this->render.hoverHeight < 20) {
      if (this->render.hoverAngle % 30 == 0) {
        ++this->render.hoverHeight;
      }
    } else if (this->render.hoverHeight > 20) {
      if (this->render.hoverAngle % 30 == 0) {
        --this->render.hoverHeight;
      }
    }
  } else if (this->render.state == ST_SIT) {
    if (this->render.hoverHeight < 100) {
      if (this->render.hoverAngle % 30 == 0) {
        ++this->render.hoverHeight;
      }
    } else if (this->render.hoverHeight > 100) {
      if (this->render.hoverAngle % 30 == 0) {
        --this->render.hoverHeight;
      }
    }
  } else if (this->render.hoverHeight > 0) {
    --this->render.hoverHeight;
  }

  height = this->render.hoverHeight;
  height += g_sinTable[this->render.hoverAngle] * g_effectIconRadius;
  const unsigned short scaled = static_cast<short>(height * (400.0f / g_modeMgr.GetGameMode()->camera->camera.desiredDistance));
  return static_cast<short>(scaled) < 0 ? 0 : scaled;
}

// OFFSET: 0x00CC1740
// FUNCTION: fn_21122
void CRenderObject::DrawStatusOverlays(SpriteQuad quad, const std::uint32_t* palette) {
  if ((this->render.flags & 0x100) != 0) {
    bool draw = true;
    if (this->render.effectPhase <= 5) {
      quad.color = (static_cast<short>(this->render.effectPhase * 50) << 24) + 0xFFFFFF;
    } else if (this->render.effectPhase <= 8) {
      quad.color = 0xFFFFFFFF;
    } else if (this->render.effectPhase <= 11) {
      quad.color = (static_cast<short>(895 - this->render.effectPhase * 80) << 24) + 0xFFFFFF;
    } else {
      draw = false;
    }

    if (draw) {
      this->DrawQuad(quad, palette, 5, 0.0f, 0.0f, 0);
    }
  }

  if ((this->render.flags & 0x4000) != 0) {
    this->DrawTintedQuad(quad, 5, 5, 255, palette);
  }

  if ((this->render.flags & 0x40000) != 0) {
    this->DrawTintedQuad(quad, 255, 5, 5, palette);
  }
}

// OFFSET: 0x00CAB150
// FUNCTION: fn_51329
void CGameActor::CloseActorTitleWindow() {
  if (this->actorTitleWindow) {
    g_windowMgr.Schedule(this->actorTitleWindow);
    this->actorTitleWindow = nullptr;
  }
}

// OFFSET: 0x00CAF030
// FUNCTION: fn_51330
void CGameActor::OpenWordDisplay() {
  g_modeMgr.GetGameMode()->OpenWordDisplay(this);
}

// OFFSET: 0x00CAFDD0
// FUNCTION: fn_51331
void CRenderObject::ConvertPaletteToGray(CPaletteRes* palette) {
  std::uint8_t gray[1024];
  for (int index = 0; index < 256; ++index) {
    const int source = palette->palette[index];
    const int color = ((source & 0x1F) << 3) + ((source & 0x3E0) << 6) + ((source & 0x7C00) << 9) - 0x01000000;
    gray[index * 4 + 3] = static_cast<std::uint8_t>(color >> 24);
    const std::uint8_t value = static_cast<std::uint8_t>(((color >> 16) % 256 + (color >> 8) % 256 + color % 256) / 3);
    gray[index * 4] = value;
    gray[index * 4 + 1] = value;
    gray[index * 4 + 2] = value;
  }

  ConvertSpritePalette(palette->palette, gray, 256);
}

// OFFSET: 0x00CAFEC0
// FUNCTION: fn_51332
void CRenderObject::UpdateDirectionalAnimation() {
  this->render.previousAnimation = this->render.animation + this->Get8Dir(this->render.angle);
}

// OFFSET: 0x00CC1580
// FUNCTION: fn_51333
void CRenderObject::ApplySpinAngle(float& angle) const {
  if ((this->render.flags & 0x40) != 0) {
    const short phase = this->render.effectPhase;
    if (phase <= 36) {
      angle = 180.0f - g_sinTable[90 + phase * 5] * 180.0f;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
    } else {
      angle = 0.0f;
    }
  }
}

// OFFSET: 0x00CC1AE0
// FUNCTION: fn_51334
void CRenderObject::ApplyStretch(float& top, float& bottom, float&, float&) const {
  if ((this->render.flags & 0x80) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 0.0f;
    if (phase <= 18) {
      factor = g_sinTable[phase * 5] * 0.3f;
    } else if (phase <= 20) {
      factor = 0.3f;
    } else if (phase <= 23) {
      factor = static_cast<float>(23 - phase) * 0.1f;
    }
    factor *= bottom - top;
    top -= factor;
    bottom -= factor;
  }

  if ((this->render.flags & 0x20) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 1.0f;
    if (phase <= 3) {
      factor = (100.0f - static_cast<float>(phase) * 20.0f) * 0.01f;
    } else if (phase <= 33) {
      int remainder = std::rand() % 6;
      if (remainder < 0) {
        remainder = 0;
      }
      factor = 0.4f - static_cast<float>(remainder) * 0.01f;
    }
    top += (bottom - top) * (1.0f - factor);
  }
}

// OFFSET: 0x00CC1810
// FUNCTION: fn_21123
void CRenderObject::ScaleByPulse(float& scale) const {
  if ((this->render.flags & 0x10) != 0) {
    const unsigned phase = this->render.shrinkPhase * 4u + 90u;
    const unsigned index = phase >= 90u ? phase : 90u;
    if (index < 270) {
      scale = ((g_sinTable[index] + 1.0f) * 0.25f + 0.5f) * scale;
    } else {
      scale = scale * 0.5f;
    }
  }

  if ((this->render.flags & 0x400) != 0) {
    const unsigned phase = this->render.growPhase * 4u + 90u;
    const unsigned index = phase >= 90u ? phase : 90u;
    if (index < 270) {
      scale = (1.5f - (g_sinTable[index] + 1.0f) * 0.25f) * scale;
    } else {
      scale = scale * 1.5f;
    }
  }
}

enum SequenceSpriteOverrideType : int {
  SEQUENCE_SPRITE_OVERRIDE_HEADGEAR_CYCLE = 15,
};

// OFFSET: 0x00CC1490
// FUNCTION: fn_51130
CActRes* CRenderObject::GetSequenceActionOverride(int type, int layer) {
  if (layer == SPRITE_LAYER_BODY) {
    if (this->render.sequenceMode == ACTOR_SEQUENCE_CYCLE_BODY_SPRITES) {
      if (++this->render.sequenceReset > 20) {
        ++this->render.sequenceSpriteIndex;
        this->render.sequenceReset = 0;
        if (this->render.sequenceSpriteIndex > 2) {
          this->render.sequenceSpriteIndex = 0;
        }
      }
      if (this->render.sequenceSpriteIndex == 1) {
        return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.act"));
      }
      if (this->render.sequenceSpriteIndex == 2) {
        return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\로그_남.act"));
      }
    } else if (this->render.sequenceMode == ACTOR_SEQUENCE_REVERSE) {
      return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.act"));
    }
  }
  if (type == SEQUENCE_SPRITE_OVERRIDE_HEADGEAR_CYCLE && layer == SPRITE_LAYER_HEAD_TOP) {
    ++this->render.runStartTick;
    if (this->render.runStartTick >= 40) {
      this->render.runStartTick = 0;
    }
    if (this->render.runStartTick < 20) {
      return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_천사의머리띠.act"));
    }
    return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_악마의머리띠.act"));
  }
  return nullptr;
}

// OFFSET: 0x00CC1A00
// FUNCTION: fn_46352
CSprRes* CRenderObject::GetSequenceSpriteOverride(int type, int layer) {
  if (layer == SPRITE_LAYER_BODY) {
    if (this->render.sequenceMode == ACTOR_SEQUENCE_CYCLE_BODY_SPRITES) {
      if (++this->render.sequenceReset > 20) {
        ++this->render.sequenceSpriteIndex;
        this->render.sequenceReset = 0;
        if (this->render.sequenceSpriteIndex > 2) {
          this->render.sequenceSpriteIndex = 0;
        }
      }
      if (this->render.sequenceSpriteIndex == 1) {
        return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.spr"));
      }
      if (this->render.sequenceSpriteIndex == 2) {
        return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\로그_남.spr"));
      }
    } else if (this->render.sequenceMode == ACTOR_SEQUENCE_REVERSE) {
      return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.spr"));
    }
  }
  if (type == SEQUENCE_SPRITE_OVERRIDE_HEADGEAR_CYCLE && layer == SPRITE_LAYER_HEAD_TOP) {
    if (this->render.runStartTick < 20) {
      return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_천사의머리띠.spr"));
    }
    if (this->render.runStartTick < 40) {
      return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_악마의머리띠.spr"));
    }
  }
  return nullptr;
}

// OFFSET: 0x00CC18F0
// FUNCTION: fn_21124
void CRenderObject::ApplySwing(int mode, int& x, int& y, int& outX, int& outY) const {
  if ((this->render.flags & 0x40) == 0) {
    return;
  }

  const int swing = static_cast<int>(180.0f - g_sinTable[this->render.effectPhase * 5 + 90] * 180.0f);
  const int angle = swing >= 360 ? swing - 360 : swing;
  if (mode == 1) {
    x = static_cast<int>(g_sinTable[angle] * 40.0f + x);
    y = static_cast<int>(y - (g_cosTable[angle] * 40.0f - 40.0f));
    outX = x;
    outY = y;
  } else if (mode >= 2) {
    x = static_cast<int>(g_sinTable[angle] * 10.0f + x);
    y = static_cast<int>(y - (g_cosTable[angle] * 10.0f - 10.0f));
  }
}

// OFFSET: 0x00CC1C40
// FUNCTION: fn_21126
__declspec(noinline) void CRenderObject::DrawTintedQuad(SpriteQuad& quad, short red, short green, short blue, const std::uint32_t* palette) {
  const unsigned char phase = this->render.tintPhase;
  if (phase <= 10) {
    quad.color = (((((phase * 15) << 8) + red) << 8) + green << 8) + blue;
  } else if (phase <= 20) {
    quad.color = ((((0xA0 << 8) + red) << 8) + green << 8) + blue;
  } else if (phase <= 50) {
    const short alpha = static_cast<short>((51 - phase) * 5);
    quad.color = ((((alpha << 8) + red) << 8) + green << 8) + blue;
  }

  if (this->render.tintPhase <= 50) {
    this->DrawQuad(quad, palette, 5, 0.0f, 0.0f, 0);
    this->DrawQuad(quad, palette, 5, 0.0f, 0.0f, 0);
  }
}

// OFFSET: 0x00CC2240
// FUNCTION: fn_21138
void CRenderObject::SetInstantValue(int key, std::int64_t value) {
  this->instant.Values()[static_cast<int>(key)] = value;
}

// OFFSET: 0x00CC2060
// FUNCTION: fn_21135
void CGameActor::SetGuildInfo(int guildId, int version) {
  if (guildId <= 0) {
    return;
  }

  this->guildId = guildId;
  if (this->GetEffectiveJob(-1) != JT_GUILD_SKILL_FLAG) {
    if (this->GetEffectiveJob(-1) != JT_GUILD_FLAG && version <= 0) {
      return;
    }
    if (!g_session.IsNpcJob(this->GetEffectiveJob(-1)) && !g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) &&
        !g_session.IsGuardianJob(this->GetEffectiveJob(-1)) && this->GetEffectiveJob(-1) != JT_GUILD_FLAG &&
        this->GetEffectiveJob(-1) != JT_EMPELIUM) {
      return;
    }
  }

  g_guildMgr->SetEmblemVersion(guildId, version);
}

// OFFSET: 0x00CC21F0
// FUNCTION: fn_21136
void CGameActor::SetImfFileName() {
}

// OFFSET: 0x00CC27C0
// FUNCTION: fn_21141
void CGameActor::SetMsg2AI(const AiMessage* value, int index) {
  if (index == 0) {
    std::memcpy(&this->homunMsg, value, sizeof(this->homunMsg));
  } else if (index == 1) {
    std::memcpy(&this->merMsg, value, sizeof(this->merMsg));
  }
}

// OFFSET: 0x00CC2820
// FUNCTION: fn_21143
void CGameActor::SetRenderInfo(const float* bounds, float x, float y) {
  if (this->render.trackBounds != 0) {
    // GLOBAL: gl_25185
    static int s_minPickSize = static_cast<int>(g_renderer->UiScaleX() * 40.0f);

    float depth = 0.0f;
    if ((g_pickModifierKey == 0 && g_pickInvert != 0) || (g_pickModifierKey != 0 && g_pickInvert == 0)) {
      if (g_session.GetSiegeMode() != 0) {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = g_session.IsLocalPlayerAid(this->GetGdid()) != 0 ? 400.0f : 100.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 100.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 200.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      } else {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = 400.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 100.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 200.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      }
    } else {
      if (g_session.GetSiegeMode() != 0) {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = g_session.IsLocalPlayerAid(this->GetGdid()) != 0 ? 100.0f : 400.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 200.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 400.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      } else {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = 100.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 200.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 400.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      }
    }

    switch (this->objectType) {
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      depth = 50.0f;
      break;
    }

    if (this->modelReady != true) {
      if (bounds[0] == static_cast<float>(g_renderer->viewport.width) && bounds[1] == static_cast<float>(g_renderer->viewport.height) &&
          bounds[2] == 0.0f && bounds[3] == 0.0f) {
        return;
      }

      ActorPickInfo* info = new ActorPickInfo;
      info->corners[0].x = bounds[0] < bounds[2] ? bounds[0] : bounds[2];
      info->corners[0].y = bounds[1];
      info->corners[0].z = depth + bounds[4];
      info->corners[1].x = bounds[0] > bounds[2] ? bounds[0] : bounds[2];
      info->corners[1].y = bounds[3];
      info->corners[1].z = depth + bounds[4];
      info->accountId = this->render.accountId;
      info->job = this->GetEffectiveJob(-1);
      info->healthState = this->healthState;
      if (this->objectType == NPC_PET_TYPE) {
        info->kind = ACTOR_PICK_PET;
      } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1))) {
        info->kind = ACTOR_PICK_COMPANION;
      } else {
        info->kind = ACTOR_PICK_CHARACTER;
      }
      switch (this->objectType) {
      case NPC_MERSOL_TYPE:
      case NPC_ELEMENTAL_TYPE:
      case NPC_ABR_TYPE:
      case NPC_BIONIC_TYPE:
        info->kind = ACTOR_PICK_COMPANION;
        break;
      }

      const int width = static_cast<int>(info->corners[1].x - info->corners[0].x);
      if (width < s_minPickSize) {
        const float grow = static_cast<float>((s_minPickSize - width) / 2);
        info->corners[1].x += grow;
        info->corners[0].x -= grow;
      }
      const int height = static_cast<int>(info->corners[1].y - info->corners[0].y);
      if (height < s_minPickSize) {
        const float grow = static_cast<float>((s_minPickSize - height) / 2);
        info->corners[1].y += grow;
        info->corners[0].y -= grow;
      }
      g_actorPickNode.AddPickInfo(info);
    }
  }
  this->SetTlvert(x, y);
}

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
// OFFSET: 0x00CC2D50
// FUNCTION: fn_21145
void CGameActor::SetResMsg2AI(const AiMessage* value, int index) {
  if (index == 0) {
    std::memcpy(&this->homunResMsg, value, sizeof(this->homunResMsg));
  } else if (index == 1) {
    std::memcpy(&this->merResMsg, value, sizeof(this->merResMsg));
  }
}

// OFFSET: 0x00CC2DC0
// FUNCTION: fn_21147
void CGameActor::SetSprAccessory(int) {
}

// OFFSET: 0x00CC2DD0
// FUNCTION: fn_21148
void CGameActor::SetSprAct(int, int, int) {
}

// OFFSET: 0x00CC2DE0
// FUNCTION: fn_21149
void CGameActor::SetSprHead(int) {
}

// OFFSET: 0x00CC2DF0
// FUNCTION: fn_21150
void CGameActor::SetSprJob(int) {
}

// OFFSET: 0x00CC2E40
// FUNCTION: fn_21152
void CGameActor::SetSprWeapon(std::int64_t) {
}

// OFFSET: 0x00CC2E50
// FUNCTION: fn_21153
void CGameActor::SetState(int state, bool resetPosition) {
  g_session.m_homunActionState = ST_STAND;
  g_session.m_mercenaryActionState = ST_STAND;

  if (this->render.state == ST_DEAD || this->isTrickDead != 0 || state == -1) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (this->render.state == ST_DAMAGE && resetPosition == true) {
    this->placement.position.x = this->damageDest.x;
    this->placement.position.z = this->damageDest.z;
    this->placement.position.y = mode->scene->terrain->Height(this->damageDest.x, this->damageDest.z);
  }

  const std::uint32_t aid = this->render.accountId;
  bool isPlayer;
  if (g_session.m_aid != aid && this->GetGdid() >= 1 && g_session.IsPlayerJobId(this->GetEffectiveJob(-1))) {
    isPlayer = true;
  } else {
    isPlayer = false;
  }

  if (state != this->render.state && this->render.state == ST_MOVE && isPlayer) {
    CellFloatPos pos;
    pos.x = this->placement.position.x;
    pos.z = this->placement.position.z;
    mode->scene->AddPcPos(aid, pos);
  }

  int action;
  if (this->GetMonsterTransformJob() > 0) {
    action = this->ActionBase(state);
  } else {
    action = this->WeaponActionBase(state);
  }

  switch (state) {
  case ST_AUTOCOUNTER:
    if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1))) {
      if (g_session.IsJobWeaponAllowed(this->GetEffectiveJob(-1), this->sex, this->GetWeapon())) {
        this->SetAction(action, 4, MT_ONETIME);
      } else {
        this->SetAction(action, 4, MT_ONETIME);
      }
      this->render.isMotionFreezed = true;
    } else {
      this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
      this->render.isMotionFreezed = true;
    }
    break;
  case ST_DAMAGE: {
    if (this->render.frameSequenceActive != 0 || this->render.animationSequenceActive != 0 || this->render.timedSequenceActive != 0) {
      return;
    }

    CRenderObject* target;
    if (this->hitTargetAid == g_session.m_aid) {
      target = mode->scene->player;
    } else {
      target = mode->scene->GetGameActorByAID(this->hitTargetAid);
    }
    if (target) {
      target->SendMsg(nullptr, AM_DELETE_MAGIC_TARGET, 0, 0, 0, 0, 0, 0);
    }
    this->SetAction(action, 5, 1);
    switch (this->GetEffectiveJob(-1)) {
    case JT_ICEWALL:
    case JT_WALLOFTHORN:
      break;
    default:
      this->RegisterPos();
      break;
    }
    break;
  }
  case ST_SKILL:
    if (this->render.state == ST_SIT) {
      return;
    }
  case ST_ATTACK:
  case ST_ATTACK2:
    if (this->shapeShift == SHAPESHIFT_WEREWOLF) {
      this->SetAction(action, 3, 2);
    } else if (this->shapeShift == SHAPESHIFT_WERERAPTOR) {
      this->SetAction(action, 3, 1);
    } else {
      this->SetAction(action, 3, 1);
    }
    if (this->render.state != ST_ATTACK2 && this->render.state != ST_ATTACK) {
      CRenderObject* target;
      bool faceTarget = false;
      if (this->hitTargetAid == g_session.m_aid) {
        target = mode->scene->player;
        if (this->render.accountId != this->hitTargetAid) {
          faceTarget = true;
        }
      } else {
        target = mode->scene->GetGameActorByAID(this->hitTargetAid);
        if (target) {
          faceTarget = true;
        }
      }
      if (faceTarget) {
        this->Face(target->placement.position.x, target->placement.position.z);
      }
    }
    if (this->GetEffectiveJob(-1) == JT_ARCHER_GUARDIAN) {
      this->LaunchAttackProjectile(this->hitTargetAid, 28.0f);
    }
    this->attackMotion = static_cast<float>(this->GetAttackMotion());
    this->RegisterPos();
    break;
  case ST_DEAD:
    this->render.frameSequenceActive = 0;
    this->render.animationSequenceActive = 0;
    this->render.timedSequenceActive = 0;
    this->render.isMotionFreezed = false;
    if (this->bodyState == BODYSTATE_FREEZING) {
      this->SendMsg(nullptr, AM_DELETE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
      this->SendMsg(nullptr, AM_MAKE_ICEBREAKE_FFECT, 0, 0, 0, 0, 0, 0);
    }
    this->render.isLieOnGround = true;
    this->render.isMotionFinished = false;
    this->render.isMotionFreezed = false;
    this->SetAction(action, 4, 1);
    break;
  case ST_STAND:
    this->SetAction(action, 4, 0);
    if (!IsObfuscatedMessage(this->render.accountId)) {
      this->render.isMotionFinished = true;
    }
    this->RegisterPos();
    break;
  case ST_MOVE:
    if (this->isAsuraAttack == 0) {
      this->SetAction(action, 6, 0);
    }
    this->UnRegisterPos();
    break;
  case ST_PICKUP:
    this->isCounter = 0;
    this->render.isMotionFreezed = false;
  case ST_ATTACKWAIT:
    this->SetAction(action, 6, 1);
    break;
  case ST_THROW:
    this->SetAction(action, 3, 1);
    this->RegisterPos();
    break;
  case ST_DANCE:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 3, 0, 0, 1, 99999999, 1);
    break;
  case ST_SING:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 3, action, 1, 1, 99999999, 1);
    break;
  case ST_READYSHOT:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 3000, 0);
    break;
  case ST_THROW2:
    this->render.sequenceInterval = 10;
    this->SetAnimationSequence(action, 0, action, 1, action, 2, action, 3, action, 4, 1, 1000, 0);
    break;
  case ST_READYJUMP:
    if (g_session.IsDoramJob(this->GetEffectiveJob(-1)) == true) {
      this->render.sequenceInterval = 10;
      this->SetAnimationSequence(action, 0, action, 0, action, 0, action, 1, action, 1, 1, 3000, 0);
    } else {
      this->render.sequenceInterval = 10;
      this->SetAnimationSequence(action, 0, action, 0, action, 0, action, 1, action, 1, 1, 3000, 0);
      while (this->HasId(EF_LANDBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LANDBODY, 0, 0, 0, 0, 0);
      }
      while (this->HasId(EF_JUMPBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_JUMPBODY, 0, 0, 0, 0, 0);
      }
      this->LaunchEffect(EF_JUMPBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->LaunchEffect(EF_PEONG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  case ST_LANDJUMP:
    this->render.sequenceInterval = 10;
    this->SetAnimationSequence(action, 1, action, 1, action, 1, action, 1, 8, 5, 1, 3000, 0);
    break;
  case ST_R_STORM:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_A_STORM:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 1, action, 1, 1, 2000, 0);
    break;
  case ST_R_DOWN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 2, 2, action, 2, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_SG_DOWN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 2, 2, action, 2, 1, 1000, 0);
    break;
  case ST_A_DOWN:
    this->render.sequenceInterval = 5;
    this->SetAnimationSequence(SPRITE_ACTION_ATTACK, 3, SPRITE_ACTION_ATTACK, 5, SPRITE_ACTION_ATTACK, 7, SPRITE_ACTION_ATTACK, 8, SPRITE_ACTION_ATTACK, 2, 1, 500, 0);
    break;
  case ST_R_TURN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 3, 3, action, 3, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_SG_TURN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 3, 3, action, 3, 1, 1000, 0);
    break;
  case ST_A_TURN:
    this->render.sequenceInterval = 5;
    this->SetAnimationSequence(action, 4, action, 5, action, 6, action, 7, action, 2, 1, 500, 0);
    break;
  case ST_R_COUNTER:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 4, 4, action, 4, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_A_COUNTER: {
    this->render.sequenceInterval = 4;
    int frame0;
    int frame1;
    int frame2;
    int frame3;
    int frame4;
    if (this->GetEffectiveJob(-1) != JT_LINKER && this->GetEffectiveJob(-1) != JT_LINKER_B && this->GetEffectiveJob(-1) != JT_SOUL_REAPER &&
        this->GetEffectiveJob(-1) != JT_SOUL_REAPER_B) {
      frame0 = 2;
      frame1 = 3;
      frame2 = 4;
      frame3 = 4;
      frame4 = 4;
    } else {
      frame0 = 4;
      frame1 = 5;
      frame2 = 6;
      frame3 = 7;
      frame4 = 2;
    }
    this->SetAnimationSequence(action, frame0, action, frame1, action, frame2, action, frame3, action, frame4, 1, 500, 0);
    break;
  }
  case ST_R_DODGE:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 1, action, 1, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_A_JUMPKICK:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 3000, 0);
    break;
  case ST_NINJASKILL2:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 2, 5, action, 5, 1, 1000, 0);
    break;
  case ST_UNKNOWN_55:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 2, 4, action, 4, 1, 500, 0);
    break;
  case ST_UNKNOWN_56:
    this->render.isMotionFinished = false;
  case ST_NINJASKILL1:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 1, action, 1, 1, 500, 0);
    break;
  case ST_UNKNOWN_57:
    this->render.isMotionFinished = false;
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 500, 0);
    break;
  case ST_NINJAREADY: {
    this->render.sequenceInterval = 10;
    int random = rand() % 2;
    random = random >= 0 ? random : 0;
    const int frame = random != 0 ? 3 : 2;
    this->SetFrameSequence(action, frame, frame, action, frame, 1, 500, 0);
    break;
  }
  case ST_GUNSKILL1: {
    this->render.sequenceInterval = 6;
    int random = rand() % 2;
    random = random >= 0 ? random : 0;
    if (random == 0) {
      this->SetFrameSequence(action, 0, 3, action, 3, 1, 1000, 0);
    } else {
      this->SetAnimationSequence(action, 3, action, 2, action, 1, action, 0, action, 0, 1, 1000, 0);
    }
    break;
  }
  case ST_GUNSKILL3:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 2, action, 2, 1, 500, 0);
    break;
  case ST_GUNREADY: {
    this->render.sequenceInterval = 10;
    int random = rand() % 2;
    random = random >= 0 ? random : 0;
    const int frame = random != 0 ? 2 : 1;
    this->SetFrameSequence(action, frame, frame, action, frame, 1, 500, 0);
    break;
  }
  case ST_GUNREADY2:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 500, 0);
    break;
  case ST_MADOSKILL:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 500, 0);
    break;
  case ST_MADOSKILL2:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 4, 4, action, 4, 1, 500, 0);
    break;
  case ST_AB_SPECIAL:
  case ST_UNKNOWN_52:
  case ST_UNKNOWN_53:
  case ST_UNKNOWN_54:
  case ST_UNKNOWN_58:
  case ST_UNKNOWN_59:
    this->SetAction(action, 3, 1);
    break;
  case ST_RL_FALLEN_ANGEL:
    this->render.sequenceInterval = 20;
    this->SetAnimationSequence(action, 0, action, 0, action, 0, action, 1, action, 1, 1, 3000, 0);
    while (this->HasId(EF_LANDBODY)) {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LANDBODY, 0, 0, 0, 0, 0);
    }
    while (this->HasId(EF_JUMPBODY1)) {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_JUMPBODY1, 0, 0, 0, 0, 0);
    }
    this->LaunchEffect(EF_JUMPBODY1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    this->LaunchEffect(EF_PEONG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_SU_STOOP:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 3, action, 3, 1, 9999999, 1);
    break;
  case ST_GUNSKILL2:
  case ST_SU_HIDE:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 4, 5, action, 5, 1, 500, 0);
    break;
  case ST_SU_SCRATCH:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 7, action, 7, 1, 1000, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_SU_BEGIN_SKILL:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 9999999, 0);
    break;
  case ST_SJ_FLASHKICK:
    this->render.sequenceInterval = 4;
    this->SetAnimationSequence(action, 2, action, 3, action, 4, action, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_62:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_63:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_64:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_65:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_60:
  case ST_UNKNOWN_61:
  case ST_UNKNOWN_66:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 500, 0);
    break;
  case ST_UNKNOWN_67:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 5, action, 5, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_68:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 5, action, 5, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_69:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 8, action, 8, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_70:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_76:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_71:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 4, 8, action, 8, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_72:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_73:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 3, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_77:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 3, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_75:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 2, 5, action, 5, 1, 500, 1);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_78:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 4, action, 4, 1, 500, 1);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_79:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 8, action, 4, 1, 500, 1);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_80:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 5, action, 5, 1, 500, 1);
    this->render.isMotionFinished = false;
    break;
  case ST_NATURE_PROTECTION:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 9999999, 0);
    break;
  }

  this->UpdateDirectionalAnimation();
  const int previous = this->render.state;
  if (previous == ST_STAND || previous == ST_SIT) {
    this->render.previousState = previous;
  }
  this->render.state = state;
  if (state == ST_SKILL || state == ST_SU_SCRATCH) {
    this->render.state = ST_SKILL;
  }
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00CAA1F0
// FUNCTION: fn_21015
void CRenderObject::ApplySpriteJitter(SpriteQuad* quad, const tagRECT* input, float offset, int spread, int base) {
  if ((this->render.flags & 0x2000) == 0) {
    return;
  }

  float jitter[4];
  for (int index = 0; index < 4; ++index) {
    int value;
    if (spread == 0) {
      value = 0;
    } else {
      const int roll = rand() % spread;
      value = roll >= 0 ? roll : 0;
    }

    CGameMode* mode = g_modeMgr.GetGameMode();
    jitter[index] = 400.0f / mode->camera->camera.desiredDistance * static_cast<float>(value - base);
  }

  quad->top = static_cast<float>(input->top) + jitter[0];
  quad->bottom = static_cast<float>(input->bottom) + jitter[1];
  quad->left = static_cast<float>(input->left) + offset + jitter[2];
  quad->right = static_cast<float>(input->right) + offset + jitter[3];
}

// OFFSET: 0x00CAA2E0
// FUNCTION: fn_21016
void CRenderObject::RenderAura(
  SpriteQuad* quad, const SpriteFrameCell* cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
  const std::uint32_t* palette, const SpriteRleImage* image, int blend, short shift
) {
  if ((this->render.flags & 0x200) == 0) {
    return;
  }

  const unsigned char phaseTick = ++this->render.trailPhase;
  if (phaseTick >= 200) {
    this->render.trailPhase = phaseTick - 200;
  }

  for (int step = 5; step < 25; step += 5) {
    float phase = static_cast<float>(this->render.trailPhase) * 0.1f + static_cast<float>(step);
    if (phase >= 20.0f) {
      phase -= 20.0f;
    }

    const std::uint16_t alpha = static_cast<std::uint16_t>(100.0f - phase * g_fireflyModeFive);
    CGameMode* mode = g_modeMgr.GetGameMode();
    const float spread = 400.0f / mode->camera->camera.desiredDistance * phase;

    SpriteQuad trail;
    trail.top = static_cast<float>(box->top) - spread - static_cast<float>(shift);
    trail.bottom = static_cast<float>(box->bottom) + spread - static_cast<float>(shift);
    float left = static_cast<float>(box->left) + offset;
    float right = static_cast<float>(box->right) + offset;
    if (left > right) {
      left += spread;
      right -= spread;
    } else {
      left -= spread;
      right += spread;
    }
    trail.left = left;
    trail.right = right;
    trail.image = image;
    trail.color = (static_cast<short>(alpha) << 24) + 0xFFFFFF;
    trail.bottomRhw = bottomRhw - spread * 0.000005f - 0.00001f;
    trail.topRhw = topRhw - spread * 0.000005f - 0.00001f;
    trail.angle = static_cast<float>(static_cast<int>(this->render.spriteAngle) + cell->rotation);
    if (blend != 5) {
      this->DrawQuad(trail, palette, blend, 0.0f, 0.0f, 0);
    }
  }

  quad->color = 0x96FFFFFF;
}

// OFFSET: 0x00CAA0A0
// FUNCTION: fn_21014
void CRenderObject::DrawPulseOutline(
  const SpriteFrameCell& cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
  const std::uint32_t* palette, const SpriteRleImage* image, std::uint32_t color
) {
  if ((this->render.flags & 8) == 0) {
    return;
  }

  unsigned char& phase = this->render.wavePhase;
  ++phase;
  if (phase > 180) {
    phase = 0;
  }

  const float pulse = g_sinTable[phase] * 1.5f + 5.0f;
  CGameMode* mode = g_modeMgr.GetGameMode();
  const float spread = 400.0f / mode->camera->camera.desiredDistance * pulse;

  SpriteQuad outline;
  outline.top = static_cast<float>(box->top) - spread;
  outline.bottom = static_cast<float>(box->bottom) + spread;
  float left = static_cast<float>(box->left) + offset;
  float right = static_cast<float>(box->right) + offset;
  if (left > right) {
    left += spread;
    right -= spread;
  } else {
    left -= spread;
    right += spread;
  }
  outline.right = right;
  outline.left = left;
  outline.bottomRhw = bottomRhw - 0.00005f;
  outline.topRhw = topRhw - 0.00005f;
  outline.image = image;
  outline.color = color;
  outline.angle = static_cast<float>(cell.rotation + static_cast<int>(this->render.spriteAngle));
  this->DrawQuad(outline, palette, 5, 0.0f, 0.0f, 0);
}

// OFFSET: 0x00CAB180
// FUNCTION: fn_21025
void CRenderObject::DrawSpriteEffects(
  SpriteQuad* quad, const SpriteFrameCell* cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
  const std::uint32_t* palette, const SpriteRleImage* image, int* blend, std::uint32_t color
) {
  for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
    if (effect.id == EFST_CLAIRVOYANCE) {
      if (!this->render.visible || !this->render.enabled) {
        return;
      }
      break;
    }
  }

  const auto* channels = reinterpret_cast<const unsigned char*>(&color);
  if (channels[offsetof(SpriteColor, alpha)] < 0xFF) {
    *blend = 1;
  }
  if ((this->render.flags & 1) != 0) {
    *blend = 5;
  }

  this->DrawPulseOutline(*cell, box, offset, bottomRhw, topRhw, palette, image, color);

  if ((this->render.flags & 0x800) != 0) {
    SpriteQuad shadow;
    short alpha;
    for (int step = 1; step <= 10; ++step) {
      if (this->render.effectPhase <= 130) {
        alpha = this->render.effectPhase - 50;
        alpha -= step * 5;
      } else {
        alpha = 145 - this->render.effectPhase;
        alpha += (10 - step) * 10;
      }
      if (alpha > 200) {
        alpha = 200;
      }
      if (alpha < 0) {
        alpha = 0;
      }

      float spread = static_cast<float>(step * 3);
      spread *= 400.0f / g_modeMgr.GetGameMode()->camera->camera.desiredDistance;
      shadow.top = static_cast<float>(box->top) - spread;
      shadow.bottom = static_cast<float>(box->bottom) + spread;
      shadow.left = static_cast<float>(box->left) + offset;
      shadow.right = static_cast<float>(box->right) + offset;
      if (shadow.left > shadow.right) {
        shadow.left += spread;
        shadow.right -= spread;
      } else {
        shadow.left -= spread;
        shadow.right += spread;
      }
      shadow.bottomRhw = bottomRhw + spread * 0.000005f + 0.00001f;
      shadow.topRhw = topRhw + spread * 0.000005f + 0.00001f;
      shadow.image = image;
      shadow.color = (alpha << 24) + 0xFFFFFF;
      shadow.angle = static_cast<float>(cell->rotation + static_cast<int>(this->render.spriteAngle));
      this->DrawQuad(shadow, palette, 5, 0.0f, 0.0f, 0);
    }
  }

  if ((this->render.flags & 0x80002) != 0) {
    SpriteQuad glow;
    for (int distance = 1; distance <= 2; ++distance) {
      const unsigned char alpha = this->render.outlineAlpha;
      float spread = static_cast<float>(distance);
      spread *= 400.0f / g_modeMgr.GetGameMode()->camera->camera.desiredDistance;
      glow.top = static_cast<float>(box->top) - spread;
      glow.bottom = static_cast<float>(box->bottom) + spread;
      glow.left = static_cast<float>(box->left) + offset;
      glow.right = static_cast<float>(box->right) + offset;
      if (glow.left > glow.right) {
        glow.left += spread;
        glow.right -= spread;
      } else {
        glow.left -= spread;
        glow.right += spread;
      }
      glow.bottomRhw = bottomRhw + spread * 0.000005f + 0.00001f;
      glow.topRhw = topRhw + spread * 0.000005f + 0.00001f;
      glow.image = image;
      if ((this->render.flags & 2) != 0) {
        glow.color = (alpha << 24) + 0x3737FF;
      } else {
        glow.color = (alpha << 24) + 0x059B05;
      }
      glow.angle = static_cast<float>(cell->rotation + static_cast<int>(this->render.spriteAngle));
      this->DrawQuad(glow, palette, 5, 0.0f, 0.0f, 0);
    }
  }

  this->RenderBlur(cell, box, offset, bottomRhw, topRhw, palette, image, static_cast<float>(box->bottom - box->top) * 0.05f, 0);
  this->RenderAura(quad, cell, box, offset, bottomRhw, topRhw, palette, image, *blend, 0);
  this->ApplySpriteJitter(quad, box, offset, 21, 10);

  if ((this->render.flags & 0x100000) != 0) {
    short angle = static_cast<short>(cell->rotation) + static_cast<short>(this->render.spriteAngle) + 60;
    if (angle >= 360) {
      angle -= 360;
    }
    quad->angle = static_cast<float>(angle);
  }
  if ((this->render.flags & 2) != 0) {
    quad->color = 0x643737FF;
  }
}

// OFFSET: 0x00CAFEE0
// FUNCTION: fn_21090
void CGameActor::ProcessBodyState() {
  switch (this->bodyState) {
  case BODYSTATE_FREEZING:
  case BODYSTATE_STONECURSE:
    this->render.isMotionFreezed = true;
    break;
  }
}

// OFFSET: 0x005A1280
// FUNCTION: fn_03042
void CGameActor::SetSex(int value) {
  this->SetSexBit(value);
}

// OFFSET: 0x005A1290
// FUNCTION: fn_03043
int CGameActor::GetBodyCostume() {
  return 0;
}

// OFFSET: 0x005A12A0
// FUNCTION: fn_03044
std::uint32_t CGameActor::GetStateFlags() {
  return this->stateFlags;
}

// OFFSET: 0x005A12B0
// FUNCTION: fn_03045
int CGameActor::GetGdid() {
  return this->guildId;
}

// OFFSET: 0x005A12C0
// FUNCTION: fn_03046
float* CGameActor::GetExtent(float* extent) const {
  extent[0] = 0.0f;
  extent[1] = 0.0f;
  return extent;
}

// OFFSET: 0x005A12E0
// FUNCTION: fn_03047
bool CGameActor::IsArrowEffectSuppressed() {
  return false;
}

// OFFSET: 0x005A12F0
// FUNCTION: fn_03048
int CGameActor::GetNpcLocationRadius() {
  int radius = 0;
  g_session.m_hotkeyScript->Call("GetNpcLocationRadius", "d>d", this->GetEffectiveJob(-1), &radius);
  return radius;
}

// OFFSET: 0x005A13B0
// FUNCTION: fn_03049
int CGameActor::GetMadogearType() {
  return MADOGEAR_TYPE_NONE;
}

// OFFSET: 0x005A13C0
// FUNCTION: fn_03050
int CGameActor::GetPkState() {
  return 0;
}

// OFFSET: 0x005A13D0
// FUNCTION: fn_03051
std::int64_t CGameActor::GetWeapon() {
  return -1;
}

// OFFSET: 0x005A1930
// FUNCTION: fn_45454
void CGameActor::SetBodyCostume(int, int) {
}

// OFFSET: 0x005A1960
// FUNCTION: fn_03054
void CGameActor::SetGdid(int value) {
  this->guildId = value;
}

// OFFSET: 0x005A1990
// FUNCTION: fn_03057
void CGameActor::SetHonor(int) {
}

// OFFSET: 0x005A19B0
// FUNCTION: fn_03059
void CGameActor::SetArrowEffectSuppressed(bool) {
}

// OFFSET: 0x005A19C0
// FUNCTION: fn_03060
void CGameActor::SetMadogearType(int) {
}

// OFFSET: 0x005A19D0
// FUNCTION: fn_03061
void CGameActor::SetPropensityInfo(int, int) {
}

// OFFSET: 0x005A19E0
// FUNCTION: fn_03062
void CGameActor::SetRiding(unsigned char value) {
  this->isRiding = value;
}

// OFFSET: 0x005A1A40
// FUNCTION: fn_03068
void CGameActor::RefreshAccessory3() {
}

// OFFSET: 0x005A1A70
// FUNCTION: fn_03071
void CGameActor::SetSprRobe(int, int) {
}

// OFFSET: 0x005A1A80
// FUNCTION: fn_03072
void CGameActor::SetSprShield(int) {
}

// OFFSET: 0x005A1AA0
// FUNCTION: fn_03074
void CGameActor::SetSprWeapon2(std::int64_t) {
}

// OFFSET: 0x00CABD40
// FUNCTION: fn_21037
int CGameActor::GetAttackMotion() {
  CActRes* action = this->render.action;
  const int count = static_cast<int>(action->FrameCount(this->render.previousAnimation));

  for (int frame = 0; frame < count; ++frame) {
    const int sound = action->Frame(this->render.previousAnimation, frame).sound;
    if (sound == -1) {
      continue;
    }

    const char* soundName = action->Sound(sound);
    if (std::strcmp(soundName, "atk") == 0) {
      return frame;
    }
  }

  return count - (count != 1 ? 2 : 1);
}

// OFFSET: 0x00CACEF0
// FUNCTION: fn_21048
AiMessage* CGameActor::GetMsg2AI(int index) {
  if (index == 0) {
    return &this->homunMsg;
  }
  if (index == 1) {
    return &this->merMsg;
  }
  return nullptr;
}

// OFFSET: 0x00CAD480
// FUNCTION: fn_21052
AiMessage* CGameActor::GetResMsg2AI(int index) {
  if (index == 0) {
    return &this->homunResMsg;
  }
  if (index == 1) {
    return &this->merResMsg;
  }
  return nullptr;
}

// OFFSET: 0x00CADB70
// FUNCTION: fn_21061
bool CGameActor::HasShapeShift() {
  return this->shapeShift != SHAPESHIFT_NONE;
}

// OFFSET: 0x00CADBE0
// FUNCTION: fn_21062
bool EffectActor::HasId(int id) const {
  for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
    if (*it && (*it)->type == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00CAE500
// FUNCTION: fn_21074
void CGameActor::MakeCorpse() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const float angle = this->render.angle;
  const int motion = this->render.curMotion;
  const int animation = this->render.animation;
  const char* sprite = !this->render.sprite ? nullptr : this->render.sprite->GetName();
  const char* action = !this->render.action ? nullptr : this->render.action->GetName();
  const float x = this->placement.position.x;
  const float y = this->placement.position.y;
  const float z = this->placement.position.z;
  CCorpse* corpse = mode->SpawnCorpse(x, y, z, action, sprite, animation, motion, angle);

  if (corpse) {
    if (static_cast<int>(this->render.spriteJob) > 0) {
      corpse->render.spriteJob = this->render.spriteJob;
    }

    if (CEffect* effect = g_effectMgr->Find(static_cast<int>(this->render.accountId), EF_CHANGE_SIZE)) {
      corpse->spriteOffset = effect->scaleParameter;
    }
  }
}

// OFFSET: 0x00CAE640
// FUNCTION: fn_21076
void CGameActor::ShowPartyMemberEffect(std::uint32_t accountId) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode->scene->isPKZone == 0 && mode->scene->isEventPVPMode == 0) {
    return;
  }

  for (int index = 0; index < g_session.PartyCount(); ++index) {
    MessengerMember member = g_session.PartyAt(index);
    if (member.accountId == accountId) {
      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        if (*it && (*it)->type == EF_PARTY) {
          return;
        }
      }

      this->LaunchEffect(EF_PARTY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    }
  }
}

// OFFSET: 0x00CAE790
// FUNCTION: fn_21077
void CGameActor::LaunchAttackProjectile(int target, float scale) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  switch (this->GetEffectiveJob(-1)) {
  case JT_ARCHER_SKELETON:
  case JT_ORC_ARCHER:
  case JT_GARGOYLE:
  case JT_GOBLIN_ARCHER:
  case JT_RAYDRIC_ARCHER:
  case JT_KOBOLD_ARCHER:
  case JT_ARCHER_GUARDIAN:
  case JT_LIVE_PEACH_TREE:
  case JT_EVIL_CLOUD_HERMIT:
  case JT_G_ARCHER_SKELETON:
  case JT_G_RAYDRIC_ARCHER:
  case JT_G_KOBOLD_ARCHER:
  case JT_G_ORC_ARCHER:
  case JT_STONE_SHOOTER:
  case JT_WOOTAN_SHOOTER:
  case JT_PARASITE:
  case JT_G_EVIL_CLOUD_HERMIT:
  case JT_G_LIVE_PEACH_TREE:
  case JT_G_PARASITE:
  case JT_POTON_CANON:
  case JT_POTON_CANON_1:
  case JT_POTON_CANON_2:
  case JT_POTON_CANON_3:
  case JT_LADY_TANEE:
  case JT_RAGGED_ZOMBIE:
  case JT_PHYLLA:
  case JT_PETAL:
  case JT_MG_CORRUPTION_ROOT:
  case JT_E_MD_NYAILO:
  case JT_MER_ARCHER01:
  case JT_MER_ARCHER02:
  case JT_MER_ARCHER03:
  case JT_MER_ARCHER04:
  case JT_MER_ARCHER05:
  case JT_MER_ARCHER06:
  case JT_MER_ARCHER07:
  case JT_MER_ARCHER08:
  case JT_MER_ARCHER09:
  case JT_MER_ARCHER10:
  case JT_ILL_STONE_SHOOTER:
  case JT_ILL_WOOTAN_SHOOTER:
  case JT_G_ILL_WOOTAN_SHOOTER:
  case JT_RAYDRIC_ARCHER_H:
  case JT_MD_C_CORRUPTION_ROOT:
  case JT_MD_C_RAYDRIC_ARCHER:
  case JT_MD_C_RAY_ARCHER_G:
  case JT_SUMMON_HELLTREE:
  case JT_EP19_LIMACINA:
  case JT_G_EP19_LIMACINA:
  case JT_EP20_MELIBE_ICESLUG:
  case JT_EP20_RGAN_WARLOCK:
  case JT_G_EP20_RGAN_WARLOCK: {
    mode->SpawnArrowEffect(&this->placement.position, target, scale, this->GetEffectiveJob(-1));
    return;
  }
  case JT_MANDRAGORA:
  case JT_HYDRA:
  case JT_THA_ODIUM:
  case JT_G_THA_ODIUM:
  case JT_DROSERA:
  case JT_MAVKA:
  case JT_G_MAVKA:
  case JT_ENTWEIHEN:
  case JT_G_ENTWEIHEN_R:
  case JT_G_ENTWEIHEN_H:
  case JT_G_ENTWEIHEN_M:
  case JT_G_ENTWEIHEN_S:
  case JT_NEPENTHES:
  case JT_JP_ABYSS_BOSS_1:
  case JT_JP_E_MONSTER_73:
  case JT_AB_MOB_137:
  case JT_SUMMON_CREEPER:
  case JT_DEDSERA:
  case JT_EP21_YORTUS_B:
  case JT_EP21_B_YORTUS_B:
  case JT_MEDJED:
  case JT_CP_MEDJED:
  case JT_HEKA:
  case JT_CP_HEKA:
  case JT_GUIDE_OF_DEAD:
  case JT_E_SMART_ANDRE:
  case JT_EP21_YORTUS_B_H:
  case JT_EP21_B_YORTUS_B_H:
  case JT_CH1_FIRE_FLOWER:
  case JT_CH1_SHADIEST:
  case JT_CP_CH1_SHADIEST: {
    mode->SpawnMandraAttack(target, this->GetEffectiveJob(-1), 0.0f);
    return;
  }
  case JT_DISGUISER:
  case JT_G_DISGUISER:
  case JT_MD_PRI_RIGEL_AC:
  case JT_MD_PRI_RIGEL_ACS:
  case JT_SPIRIT_B_FLAME_M:
  case JT_SPIRIT_B_FLAME_L:
  case JT_SPIRIT_B_FLAME_SL:
  case JT_SPIRIT_I_WATER_S:
  case JT_SPIRIT_C_FLAME_L:
  case JT_SPIRIT_C_FLAME_SL:
  case JT_SPIRIT_H_WATER_S:
  case JT_SPIRIT_H_WATER_L:
  case JT_SPIRIT_H_WATER_SL:
  case JT_SPIRIT_R_FLAME_L:
  case JT_SPIRIT_R_FLAME_SL:
  case JT_SPIRIT_C_WATER_S:
  case JT_SPIRIT_C_WATER_L:
  case JT_SPIRIT_C_WATER_SL:
  case JT_VR_MD_DREGG1:
  case JT_VR_MD_DREGG2:
  case JT_BIO_ICE_GARGOYLE:
  case JT_EP21_YORKER_B:
  case JT_EP21_YOSTER_D:
  case JT_EP21_YOSTER_E:
  case JT_EP21_YORMI_B:
  case JT_EP21_YORDOS_A:
  case JT_EP21_YOSCOPUS_B:
  case JT_G_EP21_YORDOS_A:
  case JT_VIOLEN:
  case JT_CP_VIOLEN:
  case JT_EP21_YORDOS_A_H:
  case JT_EP21_YORMI_B_H:
  case JT_EP21_YOSCOPUS_B_H:
  case JT_CH1_SHADOW_JAILER:
  case JT_CH1_SCABIOSA:
  case JT_CH1_LOBELIA:
  case JT_CH1_RA:
  case JT_CH1_MI:
  case JT_CH1_RA_1:
  case JT_CH1_MI_1:
    mode->LaunchBulletSpriteEffect(&this->placement.position, target, scale, this->GetEffectiveJob(-1));
    return;
  default:
    return;
  }
}

// OFFSET: 0x00CABEB0
// FUNCTION: fn_21040
int CGameActor::GetMonsterTransformJob() {
  if (this->monsterTransformJob != -1) {
    return this->monsterTransformJob;
  }

  int result = -1;
  if (this->render.accountId == g_session.m_aid) {
    result = g_session.GetPairValue();
  } else {
    if (this->transformJobs[0] != -1) {
      result = this->transformJobs[0];
    }
    if (this->transformJobs[1] != -1) {
      result = this->transformJobs[1];
    }
    if (this->transformJobs[2] != -1) {
      result = this->transformJobs[2];
    }
  }
  return result;
}

// OFFSET: 0x00CABFA0
// FUNCTION: fn_21042
int CGameActor::GetEffectiveJob(int job) {
  if (job == -1) {
    job = this->job;
  }

  if (IsWeddingDress(this->GetStateFlags())) {
    return JT_MARRIED;
  }

  if (!IsStarUnion(this->GetStateFlags())) {
    if (IsXmasDress(this->GetStateFlags())) {
      return JT_SANTA;
    }
    if (IsSummerDress(this->GetStateFlags())) {
      return JT_SUMMER;
    }
    if (IsHanbokDress(this->GetStateFlags())) {
      return JT_HANBOK;
    }
    if (IsOktoberfestDress(this->GetStateFlags())) {
      return JT_OKTOBERFEST;
    }
    if (this->mountedState == 1) {
      return JT_SUMMER2;
    }
  }

  if (IsRidingPeco(this->GetStateFlags())) {
    switch (job) {
      case JT_KNIGHT:
        return JT_CHICKEN;
      case JT_CRUSADER:
        return JT_CHICKEN2;
      case JT_KNIGHT_H:
        return JT_CHICKEN_H;
      case JT_CRUSADER_H:
        return JT_CHICKEN2_H;
      case JT_KNIGHT_B:
        return JT_CHICKEN_B;
      case JT_CRUSADER_B:
        return JT_CHICKEN2_B;
      case JT_ROYAL_GUARD:
        return JT_ROYAL_CHICKEN;
      case JT_ROYAL_GUARD_H:
        return JT_ROYAL_CHICKEN_H;
      case JT_ROYAL_GUARD_B:
        return JT_ROYAL_CHICKEN_B;
      case JT_IMPERIAL_GUARD:
        return JT_IMPERIAL_GUARD_CHICKEN;
    }
  }

  if (IsRidingGreenDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN_H;
      case JT_RUNE_KNIGHT_B:
        return JT_RUNE_CHICKEN_B;
      case JT_DRAGON_KNIGHT:
        return JT_DRAGON_KNIGHT_CHICKEN;
    }
  } else if (IsRidingBrownDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN2;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN2_H;
    }
  } else if (IsRidingGrayDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN3;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN3_H;
    }
  } else if (IsRidingBlueDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN4;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN4_H;
    }
  } else if (IsRidingRedDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN5;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN5_H;
    }
  }

  if (IsRidingWarg(this->GetStateFlags())) {
    switch (job) {
      case JT_RANGER:
        return JT_WOLF_RANGER;
      case JT_RANGER_H:
        return JT_WOLF_RANGER_H;
      case JT_RANGER_B:
        return JT_WOLF_RANGER_B;
      case JT_WINDHAWK:
        return JT_WOLF_WINDHAWK;
    }
  }

  if (this->GetMadogearType() != MADOGEAR_TYPE_NONE) {
    switch (job) {
      case JT_MECHANIC:
        return JT_MADOGEAR;
      case JT_MECHANIC_H:
        return JT_MADOGEAR_H;
      case JT_MECHANIC_B:
        return JT_MADOGEAR_B;
      case JT_MEISTER:
        return JT_MEISTER_MADOGEAR;
    }
  }

  if (IsStarUnion(this->GetStateFlags())) {
    switch (job) {
      case JT_STAR:
        return JT_STAR2;
      case JT_STAR_B:
        return JT_STAR2_B;
      case JT_STAR_EMPEROR:
        return JT_STAR2_EMPEROR;
      case JT_STAR_EMPEROR_B:
        return JT_STAR2_EMPEROR_B;
      case JT_SKY_EMPEROR:
        return JT_SKY_EMPEROR2;
    }
  }

  return job;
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

// OFFSET: 0x005A1A30
// FUNCTION: fn_03067
void CGameActor::SetSprActFull(int, int, int, std::int64_t, int, int, int, int, int, int) {
}

// OFFSET: 0x005A1A20
// FUNCTION: fn_03066
void CGameActor::SetSprAct2(int, int, int, std::int64_t, int, int, int, int, int, int) {
}

// OFFSET: 0x005A19F0
// FUNCTION: fn_03063
void CGameActor::SetSprAccessory2(int) {
}

// OFFSET: 0x005A1A00
// FUNCTION: fn_03064
void CGameActor::SetSprAccessory3(int) {
}

// OFFSET: 0x005A1980
// FUNCTION: fn_03056
void CGameActor::SetHeadPaletteName() {
}

// OFFSET: 0x005A1970
// FUNCTION: fn_03055
void CGameActor::SetHeadPalette(int) {
}

// OFFSET: 0x005A1A50
// FUNCTION: fn_03069
void CNpc::SetSprHead(int) {
}

// OFFSET: 0x005A1A10
// FUNCTION: fn_03065
void CNpc::SetSprAccessory(int) {
}

// OFFSET: 0x005A1AB0
// FUNCTION: fn_03075
void CNpc::SetSprWeapon(std::int64_t) {
}

// OFFSET: 0x005A19A0
// FUNCTION: fn_03058
void CNpc::SetImfFileName() {
}

// OFFSET: 0x005A1A60
// FUNCTION: fn_03070
void CCharacterNpc::SetSprJob(int) {
}

// OFFSET: 0x005A13E0
// FUNCTION: fn_03052
void CCharacterNpc::Render(int) {
  if (this->render.visible == 0 || this->render.enabled == 0) {
    return;
  }

  this->characterRender->actionIndex = this->render.previousAnimation;
  this->characterRender->frameIndex = this->render.curMotion;

  char useBounds = 0;
  std::list<CharacterRenderDrawItem> drawList =
    this->characterRender->BuildDrawList(this->render.trackBounds, &useBounds);

  CCharacterRender* characterRender = this->characterRender;
  float bounds[5];
  std::memcpy(bounds, &characterRender->renderBounds, sizeof(bounds));
  const float tlvertY = characterRender->screenY;
  const float tlvertX = characterRender->screenX;
  if (useBounds == 1) {
    this->SetRenderInfo(bounds, tlvertX, tlvertY);
  } else {
    this->SetTlvert(tlvertX, tlvertY);
  }

  for (std::list<CharacterRenderDrawItem>::iterator it = drawList.begin(); it != drawList.end(); ++it) {
    static_cast<CRendererDX9*>(g_renderer)->Submit(it->command, it->flags);
  }
}

struct CharacterNpcViewInfo {
  /* 0000 */ int aid;
  /* 0004 */ int job;
  /* 0008 */ int padding_0008[10];
  /* 0030 */ int standAccessory;
  /* 0034 */ int padding_0034;
  /* 0038 */ int moveAccessory;
  /* 003C */ int padding_003C[4];
  /* 004C */ int standAccessory2;
  /* 0050 */ int standAccessory3OrMoveAccessory2;
  /* 0054 */ int standBodyPaletteOrMoveAccessory3;
  /* 0058 */ int standHeadPaletteOrMoveBodyPalette;
  /* 005C */ int moveHeadPalette;
  /* 0060 */ int guildId;
  /* 0064 */ int guildEmblemVersion;
  /* 0068 */ int padding_0068[2];
  /* 0070 */ int robe;
  /* 0074 */ int robeAlt;
  /* 0078 */ int standBodyStyle;
  /* 007C */ int moveBodyStyle;
};

// INLINED
static CCharacterRender* NpcCharacterRender(CCharacterNpc* self) {
  return self->characterRender;
}

// INLINED
static __forceinline void FillCharacterNpcRenderPrimary(CCharacterNpc* self, CharacterNpcViewInfo* info) {
  {
    CCharacterRender* render = NpcCharacterRender(self);
    render->position = self->placement.position;
  }
  NpcCharacterRender(self)->job = self->job;
  NpcCharacterRender(self)->appearance[0] = self->sex;
  NpcCharacterRender(self)->appearance[1] = self->headType;
  NpcCharacterRender(self)->appearance[2] = info->standHeadPaletteOrMoveBodyPalette;
  NpcCharacterRender(self)->appearance[3] = info->standBodyPaletteOrMoveAccessory3;
  NpcCharacterRender(self)->lowerHeadgear = info->standAccessory;
  NpcCharacterRender(self)->upperHeadgear = info->standAccessory2;
  NpcCharacterRender(self)->middleHeadgear = info->standAccessory3OrMoveAccessory2;
  NpcCharacterRender(self)->SetRobe(info->robe);
  NpcCharacterRender(self)->bodyCostume = info->standBodyStyle;
}

// INLINED
static __forceinline void FillCharacterNpcRenderSecondary(CCharacterNpc* self, CharacterNpcViewInfo* info) {
  {
    CCharacterRender* render = NpcCharacterRender(self);
    render->position = self->placement.position;
  }
  NpcCharacterRender(self)->job = self->job;
  NpcCharacterRender(self)->appearance[0] = self->sex;
  NpcCharacterRender(self)->appearance[1] = self->headType;
  NpcCharacterRender(self)->appearance[2] = info->moveHeadPalette;
  NpcCharacterRender(self)->appearance[3] = info->standHeadPaletteOrMoveBodyPalette;
  NpcCharacterRender(self)->lowerHeadgear = info->moveAccessory;
  NpcCharacterRender(self)->upperHeadgear = info->standAccessory3OrMoveAccessory2;
  NpcCharacterRender(self)->middleHeadgear = info->standBodyPaletteOrMoveAccessory3;
  NpcCharacterRender(self)->SetRobe(info->robeAlt);
  NpcCharacterRender(self)->bodyCostume = info->moveBodyStyle;
}

// OFFSET: 0x005A1530
// FUNCTION: fn_03053
void CCharacterNpc::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  switch (message) {
  case AM_INITSTANDENTRY: {
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    CharacterNpcViewInfo* info = reinterpret_cast<CharacterNpcViewInfo*>(static_cast<std::intptr_t>(b));
    this->render.visible = g_session.IsVisibleJob(info->job);
    this->SetGuildInfo(info->guildId, info->guildEmblemVersion);
    if (this->characterRender != nullptr) {
      return;
    }
    this->characterRender = new CCharacterRender(0, 0);
    FillCharacterNpcRenderPrimary(this, info);
    return;
  }
  case AM_STANDENTRY:
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    if (this->characterRender == nullptr) {
      return;
    }
    FillCharacterNpcRenderPrimary(this, reinterpret_cast<CharacterNpcViewInfo*>(static_cast<std::intptr_t>(b)));
    return;
  case AM_INITMOVEENTRY:
  case AM_INITMOVEENTRY2:
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    if (this->characterRender != nullptr) {
      return;
    }
    this->characterRender = new CCharacterRender(0, 0);
    FillCharacterNpcRenderSecondary(this, reinterpret_cast<CharacterNpcViewInfo*>(static_cast<std::intptr_t>(b)));
    return;
  case AM_MOVEENTRY:
  case AM_MOVEENTRY2:
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    if (this->characterRender == nullptr) {
      return;
    }
    FillCharacterNpcRenderSecondary(this, reinterpret_cast<CharacterNpcViewInfo*>(static_cast<std::intptr_t>(b)));
    return;
  default:
    CNpc::SendMsg(sender, message, b, c, d, e, 0, 0);
    return;
  }
}

// OFFSET: 0x00CAC760
// FUNCTION: fn_21044
int CGameActor::GetShapeShiftJob() const {
  switch (this->shapeShift) {
  case SHAPESHIFT_WEREWOLF:
    return 0x1104;
  case SHAPESHIFT_WERERAPTOR:
    return 0x1105;
  default:
    return this->job;
  }
}

// OFFSET: 0x00CC1D40
// FUNCTION: fn_21128
void CGameActor::SetTransformJob(int value, int slot) {
  this->transformPriority = 0;
  if (this->render.accountId == g_session.m_aid) {
    g_session.SetPairValue(value, slot);
  } else if (slot == 0) {
    this->transformJobs[0] = value;
  } else if (slot == 1) {
    this->transformJobs[1] = value;
  } else if (slot == 2) {
    this->transformJobs[2] = value;
  }

  if (value > 0) {
    this->SetSprJob(value);
    this->SetState(this->render.state, 1);
    return;
  }

  int job;
  if (g_session.IsCostumeJob(this->GetEffectiveJob(-1)) == true || this->shapeShift == SHAPESHIFT_NONE) {
    job = this->GetEffectiveJob(-1);
  } else {
    job = this->GetShapeShiftJob();
  }

  this->SetBodyPaletteName();
  this->SetSprJob(job);
  this->SetState(this->render.state, 1);
}

// OFFSET: 0x00CC46D0
// FUNCTION: fn_21166
void CGameActor::SetTetraBall(int index, int on, int value) {
  CTetraBallEffect* ball = nullptr;
  if (on == 1) {
    if (value == 0 || this->movementState[index] == value) {
      return;
    }

    for (int id = EF_TETRA_VORTEX_BALL_1; id <= EF_TETRA_VORTEX_BALL_4; ++id) {
      ball = dynamic_cast<CTetraBallEffect*>(g_effectMgr->Find(this->render.accountId, id));
      if (ball != nullptr) {
        break;
      }
    }

    const int ballType = value & 3;
    if (ballType == TETRA_BALL_FIRE) {
      if (ball == nullptr) {
        EffectLists* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_1, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(0x4EE, index);
      }
    } else if (ballType == TETRA_BALL_WIND) {
      if (ball == nullptr) {
        EffectLists* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_3, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(0x4F0, index);
      }
    } else if (ballType == TETRA_BALL_WATER) {
      if (ball == nullptr) {
        EffectLists* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_2, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(0x4EF, index);
      }
    } else if (ballType == TETRA_BALL_EARTH) {
      if (ball == nullptr) {
        EffectLists* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_4, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(0x4F1, index);
      }
    }

    this->movementState[index] = value;
    return;
  }

  for (int id = EF_TETRA_VORTEX_BALL_1; id <= EF_TETRA_VORTEX_BALL_4; ++id) {
    ball = dynamic_cast<CTetraBallEffect*>(g_effectMgr->Find(this->render.accountId, id));
    if (ball != nullptr) {
      if (ball->ActiveCount() > 1) {
        ball->RemoveBall(index);
      } else {
        g_effectMgr->Retire(ball, 1);
      }
      break;
    }
  }

  this->movementState[index] = 0;
}

// OFFSET: 0x00CC40C0
// FUNCTION: fn_21157
void CGameActor::SetShapeShift(int value) {
  this->shapeShift = value;
}

// OFFSET: 0x00CC41E0
// FUNCTION: fn_21159
void CGameActor::UnRegisterPos() {
  g_modeMgr.GetGameMode()->SendMsg(MM_DELETEREGISTERPOS, this->render.accountId, 0, 0, 0);
}

// OFFSET: 0x00CC1E30
// FUNCTION: fn_21129
void CGameActor::SetMonsterTransformJob(int value) {
  this->transformPriority = 0;
  this->monsterTransformJob = value;
  if (value > 0) {
    this->SetSprJob(value);
  } else {
    this->SetSprJob(this->GetEffectiveJob(-1));
  }
  this->SetState(this->render.state, 1);
}

// OFFSET: 0x00CABDE0
// FUNCTION: fn_21038
void CRenderObject::ScaleByFadePulse(float& scale) const {
  if (0 != (this->render.flags & 0x10)) {
    int index = this->render.shrinkPhase * 4 + 90;
    if (index > 270) {
      scale = scale * g_depthAverageHalf;
    } else {
      if (index < 90) {
        index = 90;
      }
      scale = ((g_sinTable[index] + 1.0f) * 0.25f + g_depthAverageHalf) * scale;
    }
  }
}

// OFFSET: 0x00CC4270
// FUNCTION: fn_21161
void CRenderObject::UpdateTlvertex(const float* matrix) {
  float x;
  float y;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, matrix, &x, &y, &reciprocalDepth);
  this->SetTlvert(x, y);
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

// OFFSET: 0x00CAC730
// FUNCTION: fn_21043
int ShapeShiftJob(int form, int job) {
  switch (form) {
  case SHAPESHIFT_WEREWOLF:
    return JT_WEREWOLF;
  case SHAPESHIFT_WERERAPTOR:
    return JT_WERERAPTOR;
  default:
    return job;
  }
}

// OFFSET: 0x00CAC790
// FUNCTION: fn_21045
static std::string ShapeShiftName(int form, int job) {
  switch (form) {
  case SHAPESHIFT_WEREWOLF:
    switch (job) {
    case JT_KARNOS:
    case JT_KARNOS_B: {
      return OBFUSCATE_BYTES_TEXT("WEREWOLF2", 0xA5FD29D7AB6DC59FULL);
    }
    case JT_ALITEA: {
      return OBFUSCATE_BYTES_TEXT("WEREWOLF3", 0xD97D5DBDBB2F2709ULL);
    }
    default: {
      return OBFUSCATE_BYTES_TEXT("WEREWOLF", 0xED796785D1DF137FULL);
    }
    }
  case SHAPESHIFT_WERERAPTOR:
    switch (job) {
    case JT_KARNOS:
    case JT_KARNOS_B: {
      return OBFUSCATE_BYTES_TEXT("WERERAPTOR2", 0x83EFBFBB37EDBDBDULL);
    }
    case JT_ALITEA: {
      return OBFUSCATE_BYTES_TEXT("WERERAPTOR3", 0xBF2B4B31397FF5A7ULL);
    }
    default: {
      return OBFUSCATE_BYTES_TEXT("WERERAPTOR", 0xDD3913D5D7F97BE1ULL);
    }
    }
  default:
    return "";
  }
}

// OFFSET: 0x00CACD00
// FUNCTION: fn_21046
std::string CGameActor::GetShapeShiftName() {
  return ShapeShiftName(this->shapeShift, this->job);
}

// OFFSET: 0x00CACD70
// FUNCTION: fn_21047
int CGameActor::MountType() {
  switch (this->GetEffectiveJob(-1)) {
  case JT_CHICKEN:
  case JT_CHICKEN2:
  case JT_CHICKEN_H:
  case JT_CHICKEN2_H:
  case JT_CHICKEN_B:
  case JT_CHICKEN2_B:
    return 3;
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
  case JT_WOLF_WINDHAWK:
  case JT_MEISTER_MADOGEAR:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    return 5;
  default:
    return 0;
  }
}

// OFFSET: 0x00CC2200
// FUNCTION: fn_21137
void RenderBounds::Set(float left, float top, float right, float bottom, float offset) {
  this->left = left;
  this->right = right;
  this->top = top;
  this->bottom = bottom;
  this->offset = offset;
}

// OFFSET: 0x00CC4210
// FUNCTION: fn_21160
void RenderBounds::Include(const float* box) {
  const float minX = box[1] < box[3] ? box[1] : box[3];
  const float maxX = box[1] > box[3] ? box[1] : box[3];
  if (this->left > minX) {
    this->left = minX;
  }
  if (this->top > box[0]) {
    this->top = box[0];
  }
  if (maxX > this->right) {
    this->right = maxX;
  }
  if (box[2] > this->bottom) {
    this->bottom = box[2];
  }
}

// OFFSET: 0x00CA9E20
// FUNCTION: fn_21012
bool CGameActor::IsShapeShifted() {
  if (g_session.IsCostumeJob(this->GetEffectiveJob(-1)) == true) {
    return false;
  }
  return this->shapeShift != SHAPESHIFT_NONE;
}

// OFFSET: 0x00CAA870
// FUNCTION: fn_21018
bool CGameActor::ApplyEffectState(int effectId, bool on) {
  if (effectId < EF_HAT_EFFECT_BASE) {
    this->SetEffectState(effectId, on);
    return false;
  }

  int type = HAT_EFFECT_TYPE_EFFECT_STATE;
  g_session.m_hotkeyScript->Call("GetEffectType", "d>d", effectId - EF_HAT_EFFECT_BASE, &type);
  switch (type) {
  case HAT_EFFECT_TYPE_EFFECT_STATE:
    this->SetEffectState(effectId, on);
    break;
  case HAT_EFFECT_TYPE_HAT:
    this->SetHatEffect(effectId, on);
    break;
  case HAT_EFFECT_TYPE_PAIR:
    this->SetEffectState(effectId, on);
    this->SetHatEffect(effectId, on);
    break;
  case HAT_EFFECT_TYPE_FOOTPRINT_PNG:
    this->SetEffectInstance(EF_FOOTPRINT, effectId - EF_HAT_EFFECT_BASE, on);
    break;
  case HAT_EFFECT_TYPE_FOOTPRINT_STR:
    this->SetEffectInstance(EF_FOOTPRINT_STR, effectId - EF_HAT_EFFECT_BASE, on);
    break;
  }
  return false;
}

// OFFSET: 0x00CAA9B0
// FUNCTION: fn_21019
void CGameActor::SetHatEffect(int effectId, bool on) {
  int hatEffect = 0;
  g_session.m_hotkeyScript->Call("GetHatEffectID", "d>d", effectId - EF_HAT_EFFECT_BASE, &hatEffect);
  if (hatEffect <= 0) {
    return;
  }

  const std::int64_t value = hatEffect;
  this->SendMsg(this, AM_DELETE_EFFECT, value, 0, 0, 0, 0, 0);

  CPc* pc;
  if (hatEffect == EF_STEELBODY && g_session.IsPlayerJob(this->GetEffectiveJob(-1)) && (pc = dynamic_cast<CPc*>(this)) != nullptr) {
    if (on) {
      pc->appearanceFlags = pc->appearanceFlags | 0x10;
    } else {
      pc->appearanceFlags = pc->appearanceFlags ^ 0x10;
    }
    if ((pc->virtue & 0x10) == 0 && (pc->appearanceFlags & 0x10) == 0) {
      return;
    }
  } else if (!on) {
    return;
  }

  CEffect* effect = g_effectMgr->Spawn(this->render.accountId, hatEffect, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
  if (effect) {
    effect->headAttached = 1;
  } else if (CRagEffect* ragEffect = this->LaunchEffect(hatEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
    ragEffect->visibilityFlags = 1;
  }
}

// OFFSET: 0x00CAABA0
// FUNCTION: fn_21020
void CGameActor::SetEffectState(int effectId, bool on) {
  if (on) {
    CEffect* effect = g_effectMgr->Spawn(this->render.accountId, effectId, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
    if (effect) {
      effect->headAttached = 1;
    }
  } else {
    g_effectMgr->Retire(this->render.accountId, effectId);
  }
}

// OFFSET: 0x00CAAC10
// FUNCTION: fn_21021
void CGameActor::SetEffectInstance(int effectId, int instance, bool on) {
  if (on) {
    g_effectMgr->Spawn(this->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, instance);
  } else {
    g_effectMgr->Retire(this->render.accountId, instance, effectId);
  }
}

// OFFSET: 0x00CAAC80
// FUNCTION: fn_21022
void CGameActor::ResetJobEffects() {
  this->levelAuraType = 0;
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL99, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL99_ORB1, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL99_ORB2, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL150, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL150_SUB, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL160, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL160_SUB, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL185, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL185_SUB, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BEGINSPELL_150, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_5, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_6, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_4, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_4, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_2, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_3, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_3, 0, 0, 0, 0, 0);

  const std::int64_t first = g_session.m_maxLevelEffect4th;
  this->SendMsg(this, AM_DELETE_EFFECT, first, 0, 0, 0, 0, 0);
  const std::int64_t second = g_session.m_maxLevelEffect4thSub;
  this->SendMsg(this, AM_DELETE_EFFECT, second, 0, 0, 0, 0, 0);
}

// OFFSET: 0x00CAB020
// FUNCTION: fn_21024
__declspec(noinline) void CGameActor::ClearStatusEffectInstance(CGameObject* value) {
  if (this->statusEffects[1] == value) {
    this->statusEffects[1] = 0;
  } else if (this->statusEffects[0] == value) {
    this->statusEffects[0] = 0;
  } else if (this->statusEffects[2] == value) {
    this->statusEffects[2] = 0;
  } else if (this->statusEffects[3] == value) {
    this->statusEffects[3] = 0;
  } else if (this->statusEffects[4] == value) {
    this->statusEffects[4] = 0;
  } else if (this->statusEffects[5] == value) {
    this->statusEffects[5] = 0;
  } else if (this->statusEffects[6] == value) {
    this->statusEffects[6] = 0;
  } else if (this->statusEffects[8] == value) {
    this->statusEffects[8] = 0;
  } else if (this->statusEffects[9] == value) {
    this->statusEffects[9] = 0;
  } else if (this->statusEffects[7] == value) {
    this->statusEffects[7] = 0;
  } else if (this->statusEffects[10] == value) {
    this->statusEffects[10] = 0;
  } else if (this->statusEffects[11] == value) {
    this->statusEffects[11] = 0;
  } else if (this->statusEffects[12] == value) {
    this->statusEffects[12] = 0;
  }
}

// OFFSET: 0x00CAB990
// FUNCTION: fn_21032
const char* CRenderObject::GetActName() {
  if (!this->render.action) {
    return nullptr;
  }

  return this->render.action->GetName();
}

// OFFSET: 0x00CAB9B0
// FUNCTION: fn_21033
CActRes* CRenderObject::GetActRes() {
  return this->render.action;
}

// OFFSET: 0x00CAB9C0
// FUNCTION: fn_21034
int CGameActor::WeaponActionBase(int weaponType) {
  int base = SPRITE_ACTION_STAND;
  switch (weaponType) {
  case ST_AUTOCOUNTER:
    base = g_session.IsJobWeaponAllowed(this->GetEffectiveJob(-1), this->sex, this->GetWeapon()) ? SPRITE_ACTION_ATTACK2 : SPRITE_ACTION_ATTACK;
    break;
  case ST_A_COUNTER:
    switch (this->GetEffectiveJob(-1)) {
    case JT_LINKER:
    case JT_LINKER_B:
    case JT_SOUL_REAPER:
    case JT_SOUL_REAPER_B:
    case JT_SOUL_ASCETIC:
      base = SPRITE_ACTION_ATTACK2;
      break;
    default:
      base = SPRITE_ACTION_THROW;
      break;
    }
    break;
  case ST_ATTACK2:
  case ST_READYSHOT:
  case ST_A_TURN:
  case ST_SU_SCRATCH:
  case ST_UNKNOWN_53:
  case ST_UNKNOWN_54:
  case ST_UNKNOWN_59:
  case ST_UNKNOWN_70:
  case ST_UNKNOWN_73:
  case ST_UNKNOWN_76:
  case ST_UNKNOWN_77:
    base = SPRITE_ACTION_ATTACK2;
    break;
  case ST_THROW:
  case ST_READYJUMP:
  case ST_THROW2:
  case ST_GUNSKILL3:
  case ST_GUNREADY2:
  case ST_SU_BEGIN_SKILL:
  case ST_SJ_FLASHKICK:
  case ST_UNKNOWN_58:
    base = SPRITE_ACTION_THROW;
    break;
  case ST_DAMAGE:
    base = SPRITE_ACTION_DAMAGE;
    break;
  case ST_ATTACK:
  case ST_MADOSKILL:
  case ST_MADOSKILL2:
  case ST_UNKNOWN_52:
  case ST_UNKNOWN_60:
  case ST_UNKNOWN_62:
  case ST_UNKNOWN_63:
  case ST_UNKNOWN_69:
  case ST_UNKNOWN_71:
  case ST_UNKNOWN_72:
  case ST_UNKNOWN_78:
  case ST_UNKNOWN_79:
    base = SPRITE_ACTION_ATTACK;
    break;
  case ST_DEAD:
    base = SPRITE_ACTION_DEAD;
    break;
  case ST_STAND:
    base = SPRITE_ACTION_STAND;
    break;
  case ST_MOVE:
    base = SPRITE_ACTION_MOVE;
    break;
  case ST_PICKUP:
  case ST_LANDJUMP:
  case ST_R_DODGE:
    base = SPRITE_ACTION_PICKUP;
    break;
  case ST_ATTACKWAIT:
    base = SPRITE_ACTION_ATTACKWAIT;
    break;
  case ST_DANCE:
  case ST_SING:
  case ST_R_STORM:
  case ST_R_DOWN:
  case ST_R_TURN:
  case ST_R_COUNTER:
  case ST_A_JUMPKICK:
  case ST_A_STORM:
  case ST_SG_DOWN:
  case ST_SG_TURN:
  case ST_NINJASKILL1:
  case ST_NINJASKILL2:
  case ST_NINJAREADY:
  case ST_GUNSKILL1:
  case ST_GUNSKILL2:
  case ST_GUNREADY:
  case ST_AB_SPECIAL:
  case ST_SU_STOOP:
  case ST_SU_HIDE:
  case ST_UNKNOWN_55:
  case ST_UNKNOWN_56:
  case ST_UNKNOWN_57:
  case ST_UNKNOWN_61:
  case ST_UNKNOWN_64:
  case ST_UNKNOWN_65:
  case ST_UNKNOWN_66:
  case ST_UNKNOWN_67:
  case ST_UNKNOWN_68:
  case ST_UNKNOWN_80:
  case ST_NATURE_PROTECTION:
    base = SPRITE_ACTION_SKILL;
    break;
  case ST_UNKNOWN_74:
  case ST_UNKNOWN_75:
    base = SPRITE_ACTION_UNKNOWN_104;
    break;
  }
  return base;
}

// OFFSET: 0x00CABC80
// FUNCTION: fn_21035
int CGameActor::MountHeightOffset() {
  int offset = 0;
  if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) || g_session.IsNpcJob(this->GetEffectiveJob(-1)) ||
      this->render.accountId == g_session.m_aid) {
    if (g_session.IsBabyJob(this->GetEffectiveJob(-1))) {
      return !this->isRiding ? -20 : 10;
    }

    if (g_session.IsDoramJob(this->GetEffectiveJob(-1))) {
      return !this->isRiding ? -30 : -40;
    }

    if (this->isRiding) {
      offset = 30;
    }
  }
  return offset;
}

// OFFSET: 0x00CABD30
// FUNCTION: fn_21036
int CGameActor::GetShapeShift() {
  return this->shapeShift;
}

// OFFSET: 0x00CC4EA0
// FUNCTION: fn_21172
C3dGrannyGameActor::C3dGrannyGameActor(const char* name) {
  this->model = nullptr;
  this->instance = nullptr;
  this->initializeFacing = 1;
  for (int mesh = 0; mesh < 30; ++mesh) {
    this->commands[mesh] = nullptr;
    this->vertices[mesh] = nullptr;
  }
  this->motion = 0;
  this->alpha = 0xFF;
  std::strcpy(this->name, name);
  this->renderState = GRANNY_RENDER_ACTIVE;
  this->cellTexture = 0;
  for (int index = 0; index < 20; ++index) {
    this->controls[index] = nullptr;
  }
  this->emblemTexture = nullptr;
  this->texture = g_texMgr.CreateTexture(35, 35, 1, false, false);
  this->litPositions.resize(4900);
}

// OFFSET: 0x00CC5280
// FUNCTION: fn_51102
C3dGrannyGameActor::~C3dGrannyGameActor() {
  for (int index = 0; index < 20; ++index) {
    if (this->controls[index] != nullptr) {
      GrannyFreeControl(this->controls[index]);
      this->controls[index] = nullptr;
    }
  }

  for (int mesh = 0; mesh < 30; ++mesh) {
    RenderCommand* command = this->commands[mesh];
    if (command != nullptr) {
      command->FreeVertices();
      delete command;
      this->commands[mesh] = nullptr;
    }
    if (this->vertices[mesh] != nullptr) {
      delete[] this->vertices[mesh];
      this->vertices[mesh] = nullptr;
    }
  }

  GrannyFreeModelInstance(this->instance);
  delete this->emblemTexture;
  delete this->texture;
}

// OFFSET: 0x00CC7ED0
// FUNCTION: fn_21189
void C3dGrannyGameActor::SetSprAct(int job, int value, int) {
  this->SetActorJob(job);
  this->SetSexBit(value);
  this->model = static_cast<C3dGrannyModelRes*>(ResourceMgr::Instance().Load(this->name));
  this->instance = GrannyInstantiateModel(this->model->model);
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    RenderCommand* previous = nullptr;
    if (this->commands[mesh] != nullptr) {
      previous = this->commands[mesh];
    }
    RenderCommand* command = new ModelRenderCommand();
    this->commands[mesh] = command;
    command->AllocateTriangles(this->model->GetTriangleCount(mesh));
    if (previous != nullptr) {
      previous->FreeVertices();
      ::operator delete(previous, 0x28);
    }

    RenderVertex* previousVertices = nullptr;
    if (this->vertices[mesh] != nullptr) {
      previousVertices = this->vertices[mesh];
    }
    this->vertices[mesh] = new RenderVertex[this->model->GetTriangleCount(mesh) * 3];
    std::memset(this->vertices[mesh], 0, this->model->GetTriangleCount(mesh) * 3 * sizeof(RenderVertex));
    if (previousVertices != nullptr) {
      delete[] previousVertices;
    }
  }

  this->lastClock = GrannyGetSystemSeconds();
  this->motionProgress = 0.0f;
  if (job == JT_ZOMBIE_DRAGON || job == JT_HUGELING) {
    C3dGrannyModelRes* model = this->model;
    this->actorType = GRANNY_ACTOR_LARGE_MONSTER;
    model->baseHeight = 30.0f;
    model->topHeight = 30.0f;
  } else {
    this->actorType = job == JT_GUILD_FLAG ? GRANNY_ACTOR_GUILD_FLAG : GRANNY_ACTOR_DEFAULT;
  }
}

// OFFSET: 0x00CC5650
// FUNCTION: fn_21176
int C3dGrannyGameActor::GetAttackMotion() {
  return 0;
}

// OFFSET: 0x00CC5D70
// FUNCTION: fn_21181
void C3dGrannyGameActor::ProcessMotionWithDist() {
}

// OFFSET: 0x00CC5B00
// FUNCTION: fn_21179
bool CGrannyCorpse3d::OnProcess() {
  const int tick = this->tick;
  if (tick > 355) {
    this->alpha = static_cast<unsigned char>(600 - tick);
  }

  if (this->tick++ > 600) {
    return false;
  }

  return true;
}

// OFFSET: 0x00CC5B30
// FUNCTION: fn_49234
bool C3dGrannyGameActor::UpdateAnimation() {
  this->clock = GrannyGetSystemSeconds();
  const float elapsed = GrannyGetSecondsElapsed(&this->lastClock, &this->clock) * 2.0f;
  this->motionProgress += elapsed;
  this->model->Animate(this->motionProgress, this->instance);
  this->lastClock = this->clock;

  if (this->motion == 2 && this->controls[2] != nullptr && !(GrannyGetControlDurationLeft(this->controls[2]) > 0.0f)) {
    this->motion = 0;
    this->controls[this->motion] = this->model->PlayAnimation(0, this->instance, this->controls[0], 0);
  }

  return true;
}

// OFFSET: 0x00CC5C00
// FUNCTION: fn_49235
bool CGrannyCorpse3d::UpdateAnimation() {
  this->clock = GrannyGetSystemSeconds();
  const float elapsed = GrannyGetSecondsElapsed(&this->startClock, &this->clock) * 2.0f;
  this->animationTime += elapsed;
  this->model->Animate(this->animationTime, this->instance);
  this->startClock = this->clock;
  return true;
}

// OFFSET: 0x00CC7D50
// FUNCTION: fn_21188
void C3dGrannyGameActor::SetAction(unsigned animation, int, int repeat) {
  this->render.state = ST_STAND;
  switch (animation) {
    case SPRITE_ACTION_DAMAGE:
      this->render.state = ST_DAMAGE;
      break;
    case SPRITE_ACTION_ATTACK:
    case SPRITE_ACTION_ATTACK2:
      this->render.state = ST_ATTACK;
      break;
    case SPRITE_ACTION_DEAD:
      this->render.state = ST_DEAD;
      break;
    case SPRITE_ACTION_STAND:
      this->render.state = ST_STAND;
      break;
    case SPRITE_ACTION_MOVE:
      this->render.state = ST_MOVE;
      break;
    case SPRITE_ACTION_PICKUP:
      this->render.state = ST_PICKUP;
      break;
    case SPRITE_ACTION_ATTACKWAIT:
      this->render.state = ST_ATTACKWAIT;
      break;
    case SPRITE_ACTION_THROW:
      this->render.state = ST_THROW;
      break;
  }

  this->motion = this->render.state;
  for (int i = 0; i < 20; ++i) {
    this->model->FreeControl(this->controls[i]);
    this->controls[i] = nullptr;
  }

  this->motionProgress = 0;
  if (repeat == 1) {
    this->controls[this->motion] = this->model->PlayAnimation(this->motion, this->instance, this->controls[this->motion], 1);
  } else {
    this->controls[this->motion] = this->model->PlayAnimation(this->motion, this->instance, this->controls[this->motion], 0);
  }
}

// OFFSET: 0x00CC5080
// FUNCTION: fn_21173
CGrannyCorpse3d::CGrannyCorpse3d(const char* name) {
  this->position.x = 0.0f;
  this->position.y = 0.0f;
  this->position.z = 0.0f;
  this->alpha = 0xFF;
  this->instance = nullptr;
  this->control = nullptr;
  std::strcpy(this->name, name);
  this->Load();
}

// OFFSET: 0x00CC5810
// FUNCTION: fn_49481
void CGrannyCorpse3d::Load() {
  this->model = nullptr;
  for (int mesh = 0; mesh < 30; ++mesh) {
    this->commands[mesh] = nullptr;
  }

  this->model = static_cast<C3dGrannyModelRes*>(ResourceMgr::Instance().Load(this->name));
  this->instance = GrannyInstantiateModel(this->model->model);
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->commands[mesh] = new ModelRenderCommand();
    this->commands[mesh]->AllocateTriangles(this->model->GetTriangleCount(mesh));
    this->vertices[mesh] = new RenderVertex[this->model->GetTriangleCount(mesh) * 3];
    std::memset(this->vertices[mesh], 0, this->model->GetTriangleCount(mesh) * 3 * sizeof(RenderVertex));
  }

  this->startClock = GrannyGetSystemSeconds();
  this->animationTime = 0;
  this->tick = 0;
  this->control = this->model->PlayAnimation(3, this->instance, this->control, 1);
}

// OFFSET: 0x00CC5390
// FUNCTION: fn_52472
CGrannyCorpse3d::~CGrannyCorpse3d() {
  this->model->FreeControl(this->control);
  for (int mesh = 0; mesh < 30; ++mesh) {
    RenderCommand* command = this->commands[mesh];
    if (command != nullptr) {
      command->FreeVertices();
      delete command;
      this->commands[mesh] = nullptr;
      delete this->vertices[mesh];
      this->vertices[mesh] = nullptr;
    }
  }

  GrannyFreeModelInstance(this->instance);
}

// OFFSET: 0x00CC57A0
// FUNCTION: fn_49482
void CGrannyCorpse3d::Unload() {
  this->model->FreeControl(this->control);
  for (int mesh = 0; mesh < 30; ++mesh) {
    RenderCommand* command = this->commands[mesh];
    if (command != nullptr) {
      command->FreeVertices();
      delete command;
      this->commands[mesh] = nullptr;
      delete this->vertices[mesh];
      this->vertices[mesh] = nullptr;
    }
  }

  GrannyFreeModelInstance(this->instance);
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
      } else if (this->GetEffectiveJob(-1) == JT_KNIGHT_GUARDIAN || this->GetEffectiveJob(-1) == JT_SWORD_GUARDIAN || this->GetEffectiveJob(-1) == JT_SOLDIER_GUARDIAN) {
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

// OFFSET: 0x00CC5C70
// FUNCTION: fn_21180
void C3dGrannyGameActor::ProcessMotion() {
  this->render.isMotionFinished = this->render.state != ST_ATTACK;
  if (this->render.state != ST_ATTACK || !(this->render.motionSpeed < 1.0f)) {
    return;
  }

  this->clock = GrannyGetSystemSeconds();
  const float elapsed = GrannyGetSecondsElapsed(&this->lastClock, &this->clock) * 2.0f;
  this->motionProgress += elapsed / this->render.motionSpeed;
  this->model->Animate(this->motionProgress, this->instance);
  this->lastClock = this->clock;

  if (this->motion != 2 || this->controls[2] == nullptr || GrannyGetControlDurationLeft(this->controls[2]) > 0.0f) {
    return;
  }

  this->motion = 0;
  this->controls[this->motion] = this->model->PlayAnimation(0, this->instance, this->controls[0], 0);
  this->render.motionSpeed = 1.0f;
}

// OFFSET: 0x00CC5EE0
// FUNCTION: fn_21183
void CGrannyCorpse3d::Render(int argument) {
  const matrix& view = *reinterpret_cast<const matrix*>(argument);
  CTexture* texture = nullptr;
  std::uint16_t* indices = nullptr;
  RenderCommand* command;

  this->UpdateAnimation();

  CWorld* scene = g_modeMgr.GetGameMode()->scene;
  const float sine = ClientSine(static_cast<int>(this->angle));
  const float cosine = ClientCosine(static_cast<int>(this->angle));
  scene->terrain->Height(cosine * 0.0f - sine * -40.0f + this->position.x, sine * 0.0f - cosine * 40.0f + this->position.z);
  scene->terrain->Height(cosine * 0.0f - sine * 40.0f + this->position.x, cosine * 40.0f + sine * 0.0f + this->position.z);

  matrix transform;
  std::memcpy(transform.values, g_identityMatrix, sizeof(g_identityMatrix));
  matrix rotation;
  rotation.MakeXRotation(std::strstr(this->name, "90") != nullptr ? 1.570796f : 3.141592f);
  rotation.AppendYRotation((this->angle + 180.0f) / 180.0f * 3.141592f);
  rotation.AppendTranslate(&this->position.x);

  vector3d position{0.0f, 0.0f, 0.0f};
  g_modeMgr.GetGameMode();
  matrix inverse;
  inverse.MakeInverse(view);
  float light[3];
  light[0] = inverse.values[0] * 0.0f - inverse.values[3] * 300.0f + inverse.values[6] * 0.0f + inverse.values[9];
  light[1] = inverse.values[1] * 0.0f - inverse.values[4] * 300.0f + inverse.values[7] * 0.0f + inverse.values[10];
  light[2] = inverse.values[2] * 0.0f - inverse.values[5] * 300.0f + inverse.values[8] * 0.0f + inverse.values[11];
  const float scale = 1.0f / SquareRoot(light[1] * light[1] + light[0] * light[0] + light[2] * light[2]);
  light[0] *= scale;
  light[1] *= scale;
  light[2] *= scale;

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  int triangleCount;
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->model->deformBuffer = this->vertices[mesh];
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(
      this->model->GetMeshRenderData(mesh, &texture, &indices, &triangleCount, &transform, nullptr)
    );
    if (source == nullptr || texture == nullptr) {
      continue;
    }

    matrix local;
    local.Compose(transform, rotation);
    matrix world;
    world.Compose(local, view);

    const std::uint16_t* index = indices;
    int vertexCount = 0;
    for (int triangle = 0; triangle < triangleCount; ++triangle) {
      command = this->commands[mesh];
      for (int corner = 0; corner < 3; ++corner) {
        const GrannyPNT332Vertex& vertex = source[index[vertexCount]];
        RenderVertex& output = command->vertices[vertexCount];
        ++vertexCount;
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
        output.u = vertex.uv[0];
        output.v = vertex.uv[1];
        const float shade = light[0] * vertex.normal[0] + light[1] * vertex.normal[1] + light[2] * vertex.normal[2];
        const float clamped = 1.0f < shade ? 1.0f : shade;
        const unsigned intensity = static_cast<unsigned>((0.0f > clamped ? 0.0f : clamped) * 100.0f + 155.0f);
        this->brightness = intensity;
        output.diffuse = (this->alpha << 24) + static_cast<unsigned char>(intensity) * 0x10101;
      }
    }

    command->texture = texture;
    command->vertexCount = vertexCount;
    g_renderer->Submit(command, 0);
  }
}

// OFFSET: 0x00CC6860
// FUNCTION: fn_21184
void C3dGrannyGameActor::Unused6860(int) {
}

// GLOBAL: gl_30364
static std::uint32_t g_groundShadowPixels[35 * 35];

// OFFSET: 0x00CC7960
// FUNCTION: fn_51132
void C3dGrannyGameActor::RenderShadow(int argument, vector3d lightDirection, bool cached) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const float sine = ClientSine(static_cast<int>(this->angle) + 90);
  const float cosine = ClientCosine(static_cast<int>(this->angle) + 90);
  lightDirection.x = -18.0f;
  lightDirection.z = -5.0f;
  lightDirection.y = -5.0f;

  int column;
  int row;
  int subColumn;
  int subRow;
  if (!cached) {
    mode->WorldSubcell(this->placement.position.x, this->placement.position.z, column, row, subColumn, subRow);
    float centerX;
    float centerZ;
    mode->CellCenter(column, row, centerX, centerZ);
    const int offsetX = static_cast<int>(this->placement.position.x - centerX);
    const int offsetZ = static_cast<int>(this->placement.position.z - centerZ);

    std::memset(g_groundShadowPixels, 0, sizeof(g_groundShadowPixels));
    for (std::vector<ZeroVector3d>::iterator point = this->litPositions.begin(); point != this->litPositions.end(); ++point) {
      const float x = point->x * 0.35f;
      const float y = point->y * 0.35f;
      float rotatedX = x * sine;
      rotatedX += y * cosine;
      float rotatedY = x * cosine;
      rotatedY -= y * sine;
      const int pixelX = static_cast<int>(rotatedX + 17.0f) + offsetX;
      const int pixelY = static_cast<int>(rotatedY + 17.0f) + offsetZ;
      if (pixelX >= 0 && pixelX < 34 && pixelY >= 0 && pixelY < 34) {
        const int index = pixelY * 35 + pixelX;
        g_groundShadowPixels[index + 1] |= 0x2F000000;
        g_groundShadowPixels[index + 35] |= 0x2F000000;
        g_groundShadowPixels[index] = 0x5F000000;
      }
    }
    this->litPositions.clear();
    this->texture->Upload(0, 0, 35, 35, g_groundShadowPixels, 0, 0);
  }

  mode->WorldSubcell(this->placement.position.x, this->placement.position.z, column, row, subColumn, subRow);
  GroundGeometry* ground = mode->scene->ground;
  column -= 2;
  row -= 2;
  const float groundSine = ClientSin(0.0f);
  const float groundCosine = ClientCos(0.0f);

  for (int i = 0; i < 5; ++i) {
    const float row0 = static_cast<float>(i) - 2.5f;
    const float row1 = static_cast<float>(i + 1) - 2.5f;
    for (int j = 0; j < 5; ++j) {
      const float column0 = static_cast<float>(j) - 2.5f;
      const float column1 = static_cast<float>(j + 1) - 2.5f;
      const float x0 = column0 * groundCosine;
      const float y0 = column0 * groundSine;
      const float row0Sine = row0 * groundSine;
      const float row0Cosine = row0 * groundCosine;
      const float x1 = column1 * groundCosine;
      const float y1 = column1 * groundSine;
      const float row1Sine = row1 * groundSine;
      const float row1Cosine = row1 * groundCosine;
      float uv[8];
      uv[0] = (row0Sine + x0 + 2.5f) / 5.0f;
      uv[1] = (row0Cosine - y0 + 2.5f) / 5.0f;
      uv[2] = (row0Sine + x1 + 2.5f) / 5.0f;
      uv[3] = (row0Cosine - y1 + 2.5f) / 5.0f;
      uv[4] = (row1Sine + x0 + 2.5f) / 5.0f;
      uv[5] = (row1Cosine - y0 + 2.5f) / 5.0f;
      uv[6] = (row1Sine + x1 + 2.5f) / 5.0f;
      uv[7] = (row1Cosine - y1 + 2.5f) / 5.0f;
      ground->DrawGridDecal(
        reinterpret_cast<const float*>(argument), column + j, row + i, 0x70FFFFFF, *this->texture, uv);
    }
  }
}

// OFFSET: 0x00CC7950
// FUNCTION: fn_21187
void C3dGrannyGameActor::Unused7950(int) {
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

// OFFSET: 0x00CC5D80
// FUNCTION: fn_21182
void C3dGrannyGameActor::Render(int argument) {
  this->litPositions.clear();
  this->UpdateAnimation();

  GrannyActorLight light;
  light.direction = g_weatherEffect.GetWindDirection();
  light.red = 200;
  light.green = 200;
  light.blue = 200;
  light.intensity = 0x80;
  switch (this->renderState) {
  case GRANNY_RENDER_UNKNOWN_1:
  case GRANNY_RENDER_UNKNOWN_2:
    return;
  }

  if (this->actorType == GRANNY_ACTOR_GUILD_FLAG) {
    this->RenderShadowed(argument);
  } else {
    this->RenderLit(argument, light);
  }
}

// OFFSET: 0x00CC6870
// FUNCTION: fn_50917
void C3dGrannyGameActor::LaunchDragonSmoke(int mesh, const GrannyPNT332Vertex* source, int, int, int) {
  if (this->job == JT_ZOMBIE_DRAGON && mesh == 28) {
    this->LaunchEffect(EF_DRAGONSMOKE, vector3d{source[64].position[0], source[64].position[1], source[64].position[2]}, -this->angle);
  }
}

// OFFSET: 0x00CC7180
// FUNCTION: fn_21186
void C3dGrannyGameActor::RenderLit(int argument, const GrannyActorLight& light) {
  const matrix& view = *reinterpret_cast<const matrix*>(argument);
  CTexture* texture = nullptr;
  std::uint16_t* indices = nullptr;
  if (this->render.accountId == INVALID_AID) {
    return;
  }

  CWorld* scene = g_modeMgr.GetGameMode()->scene;
  const float sine = ClientSine(static_cast<int>(this->angle));
  const float cosine = ClientCosine(static_cast<int>(this->angle));
  scene->terrain->Height(
    cosine * 0.0f - sine * -40.0f + this->placement.position.x, sine * 0.0f - cosine * 40.0f + this->placement.position.z
  );
  scene->terrain->Height(
    cosine * 0.0f - sine * 40.0f + this->placement.position.x, cosine * 40.0f + sine * 0.0f + this->placement.position.z
  );

  matrix transform;
  std::memcpy(transform.values, g_identityMatrix, sizeof(g_identityMatrix));
  matrix rotation;
  rotation.MakeXRotation(std::strstr(this->name, "90") != nullptr ? 1.570796f : 3.141592f);
  rotation.AppendYRotation((this->angle + 180.0f) / 180.0f * 3.141592f);
  const vector3d& renderPosition = this->placement.position;
  ZeroVector3d position;
  position.y = renderPosition.y;
  position.x = renderPosition.x - 2.0f;
  position.z = renderPosition.z - 2.0f;
  rotation.AppendTranslate(&position.x);

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  matrix inverse;
  inverse.MakeInverse(view);
  const auto transformLight = [&](const GrannyActorLight& l) {
    return vector3d{
      l.direction.x * inverse.values[0] + l.direction.y * inverse.values[3] + l.direction.z * inverse.values[6] + inverse.values[9],
      l.direction.x * inverse.values[1] + l.direction.y * inverse.values[4] + l.direction.z * inverse.values[7] + inverse.values[10],
      l.direction.x * inverse.values[2] + l.direction.y * inverse.values[5] + inverse.values[8] * l.direction.z + inverse.values[11]
    };
  };
  const vector3d direction = transformLight(light);
  const float scale = 1.0f / SquareRoot(direction.y * direction.y + direction.x * direction.x + direction.z * direction.z);
  const float lightX = scale * direction.x;
  const float lightY = scale * direction.y;
  const float lightZ = scale * direction.z;

  float bounds[5];
  bounds[0] = static_cast<float>(g_renderer->viewport.width);
  bounds[1] = static_cast<float>(g_renderer->viewport.height);
  bounds[2] = 0.0f;
  bounds[3] = 0.0f;
  bounds[4] = reciprocalDepth;

  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->model->deformBuffer = this->vertices[mesh];
    int triangleCount;
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(
      this->model->GetMeshRenderData(mesh, &texture, &indices, &triangleCount, &transform, nullptr)
    );
    if (source == nullptr || texture == nullptr) {
      continue;
    }

    matrix local;
    local.Compose(transform, rotation);
    matrix world;
    world.Compose(local, view);

    this->LaunchDragonSmoke(mesh, source, 0, 0, 0);

    RenderCommand* command;
    const std::uint16_t* index = indices;
    int vertexCount = 0;
    for (int triangle = 0; triangle < triangleCount; ++triangle) {
      command = this->commands[mesh];
      for (int corner = 0; corner < 3; ++corner) {
        RenderVertex& output = command->vertices[vertexCount];
        const int vertexIndex = index[vertexCount];
        ++vertexCount;
        const GrannyPNT332Vertex& vertex = source[vertexIndex];
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
        output.u = vertex.uv[0];
        output.v = vertex.uv[1];
        const float shade = lightX * vertex.normal[0] + lightY * vertex.normal[1] + lightZ * vertex.normal[2];
        const float clamped = 1.0f < shade ? 1.0f : shade;
        this->brightness = static_cast<unsigned>(
          (0.0f > clamped ? 0.0f : clamped) * static_cast<float>(light.intensity) + static_cast<float>(0xFF - light.intensity)
        );
        output.diffuse = (((light.green + 0x38 + this->brightness) << 8) & 0xFF00) +
                         (((light.red + 0x38 + this->brightness) << 16) & 0xFF0000) +
                         ((light.blue + 0x38 + this->brightness) & 0xFF) + (this->alpha << 24);
      }

      this->litPositions.push_back(position);
    }

    command->texture = texture;
    command->vertexCount = vertexCount;
    g_renderer->Submit(command, 0);
    this->meshTextures[mesh] = texture;
    this->meshIndices[mesh] = indices;
    this->meshTriangleCounts[mesh] = triangleCount;
    this->meshTransforms[mesh] = transform;
  }

  if (this->model->ProjectBounds(bounds, view, rotation, &g_modeMgr.GetGameMode()->camera->frame.eye.x)) {
    this->SetRenderInfo(bounds, screenX, screenY);
  } else {
    this->SetTlvert(screenX, screenY);
  }
}

// OFFSET: 0x00CC5660
// FUNCTION: fn_46520
CTexture* C3dGrannyGameActor::UpdateEmblemTexture() {
  CGuildMgr* guildMgr = g_guildMgr;
  const std::string name = guildMgr->GetEmblemFilename(this->GetGdid());
  CEmblemRes* emblem = static_cast<CEmblemRes*>(ResourceMgr::Instance().Load(name));
  if (emblem != nullptr) {
    if (this->emblemTexture == nullptr) {
      this->emblemTexture = g_texMgr.Upload(24, 24, emblem->gif.image.pixels, 0, 0, false, false, false);
    } else {
      this->emblemTexture->Upload(0, 0, 24, 24, emblem->gif.image.pixels, 0, 0);
    }
  }

  return this->emblemTexture;
}

// OFFSET: 0x00CC64F0
// FUNCTION: fn_51131
void C3dGrannyGameActor::RenderCached(const matrix& view) {
  if (!this->render.visible || this->render.accountId == INVALID_AID) {
    return;
  }

  this->brightness = (this->alpha << 24) + 0xFFFFFF;
  g_modeMgr.GetGameMode();
  CView* camera = g_modeMgr.GetGameMode()->camera;
  matrix rotation;
  rotation.MakeXRotation(1.570796f);
  rotation.AppendYRotation((this->angle + g_angleDivisor) / g_angleDivisor * 3.141592f);
  vector3d position;
  position = this->placement.position;
  position.x -= 2.0f;
  position.z -= 2.0f;
  rotation.AppendTranslate(&position.x);

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  float bounds[5];
  bounds[0] = static_cast<float>(g_renderer->viewport.width);
  bounds[1] = static_cast<float>(g_renderer->viewport.height);
  bounds[2] = 0.0f;
  bounds[3] = 0.0f;
  bounds[4] = reciprocalDepth;

  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(this->model->GetRigidVertices(mesh));
    if (!source) {
      source = reinterpret_cast<const GrannyPNT332Vertex*>(this->vertices[mesh]);
      if (!source) {
        continue;
      }
    }

    if (!this->meshTextures[mesh]) {
      continue;
    }

    matrix local;
    local.Compose(this->meshTransforms[mesh], rotation);
    matrix world;
    world.Compose(local, view);

    const std::uint16_t* indices = this->meshIndices[mesh];
    int vertexCount = 0;
    RenderCommand* command = this->commands[mesh];
    for (int triangle = 0; triangle < this->meshTriangleCounts[mesh]; ++triangle) {
      for (int corner = 0; corner < 3; ++corner) {
        RenderVertex& output = command->vertices[vertexCount];
        const int vertexIndex = indices[vertexCount++];
        const GrannyPNT332Vertex& vertex = source[vertexIndex];
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
      }
    }

    command->texture = this->meshTextures[mesh];
    command->vertexCount = this->meshTriangleCounts[mesh] * 3;
    g_renderer->Submit(command, 0);
  }

  if (this->model->ProjectBounds(bounds, view, rotation, &camera->frame.eye.x)) {
    this->SetRenderInfo(bounds, screenX, screenY);
  } else {
    this->SetTlvert(screenX, screenY);
  }
}

// OFFSET: 0x00CC68F0
// FUNCTION: fn_21185
void C3dGrannyGameActor::RenderShadowed(int argument) {
  const matrix& view = *reinterpret_cast<const matrix*>(argument);
  CTexture* texture = nullptr;
  std::uint16_t* indices = nullptr;
  if (this->render.accountId == INVALID_AID) {
    return;
  }

  this->brightness = (this->alpha << 24) + 0xFFFFFF;
  CGameMode* mode = g_modeMgr.GetGameMode();
  matrix transform;
  std::memcpy(transform.values, g_identityMatrix, sizeof(g_identityMatrix));
  matrix rotation;
  rotation.MakeXRotation(std::strstr(this->name, "90") != nullptr ? 1.570796f : 3.141592f);
  rotation.AppendYRotation((this->angle + 180.0f) / 180.0f * 3.141592f);
  rotation.AppendTranslate(&this->placement.position.x);
  matrix spin;
  spin.MakeZRotation(this->angle / 180.0f * 3.141592f);
  matrix world;
  world.Compose(rotation, view);

  ZeroVector3d position;
  auto* camera = mode->camera;
  ZeroVector3d light;
  camera->Forward(&light.x);
  const auto transformPoint = [](const matrix& transform, const vector3d& direction, vector3d& point) {
    point.x = direction.x * transform.values[0] + direction.y * transform.values[3] + direction.z * transform.values[6] + transform.values[9];
    point.y = direction.x * transform.values[1] + direction.y * transform.values[4] + direction.z * transform.values[7] + transform.values[10];
    point.z = direction.x * transform.values[2] + direction.y * transform.values[5] + direction.z * transform.values[8] + transform.values[11];
  };
  const vector3d direction = light;
  transformPoint(view, direction, light);
  const float scale = 1.0f / SquareRoot(light.y * light.y + light.x * light.x + light.z * light.z);
  light *= scale;

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  float bounds[5];
  bounds[0] = static_cast<float>(g_renderer->viewport.width);
  bounds[1] = static_cast<float>(g_renderer->viewport.height);
  bounds[2] = 0.0f;
  bounds[3] = 0.0f;
  bounds[4] = reciprocalDepth;

  RenderCommand* command;
  int triangleCount;
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->model->deformBuffer = this->vertices[mesh];
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(
      this->model->GetMeshRenderData(mesh, &texture, &indices, &triangleCount, &transform, nullptr)
    );
    if (source == nullptr) {
      continue;
    }

    this->LaunchDragonSmoke(mesh, source, 0, 0, 0);

    const std::uint16_t* meshIndices = indices;
    int vertexCount = 0;
    for (int triangle = 0; triangle < triangleCount; ++triangle) {
      command = this->commands[mesh];
      for (int corner = 0; corner < 3; ++corner) {
        RenderVertex& output = command->vertices[vertexCount];
        const GrannyPNT332Vertex& vertex = source[meshIndices[vertexCount]];
        ++vertexCount;
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
        output.u = vertex.uv[0];
        output.v = vertex.uv[1];
        const float* normal = vertex.normal;
        const float shade = light.x * normal[0] + light.y * normal[1] + light.z * normal[2];
        const float limited = 1.0f < shade ? 1.0f : shade;
        this->brightness = static_cast<unsigned>((0.0f > limited ? 0.0f : limited) * 100.0f + 155.0f);
        output.diffuse = static_cast<unsigned char>(this->brightness) * 0x10101 + (this->alpha << 24);
      }
    }

    const vector3d corner = position;
    transformPoint(spin, corner, position);
    position.x += static_cast<float>(static_cast<int>(this->placement.position.x) % 5);
    position.z += static_cast<float>(static_cast<int>(this->placement.position.z) % 5);
    this->litPositions.push_back(position);

    if (mesh == 1) {
      command->texture = this->UpdateEmblemTexture();
    } else {
      command->texture = texture;
    }

    command->vertexCount = vertexCount;
    if (command->texture != nullptr) {
      g_renderer->Submit(command, 0);
    }
  }

  if (this->model->ProjectBounds(bounds, view, rotation, &g_modeMgr.GetGameMode()->camera->frame.eye.x)) {
    this->SetRenderInfo(bounds, screenX, screenY);
  } else {
    this->SetTlvert(screenX, screenY);
  }
}

// OFFSET: 0x00CC3E50
// FUNCTION: fn_21156
void CGameActor::SetCharm(int type, int count) {
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_WATER, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_GROUND, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_FIRE, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_WIND, 0, 0, 0, 0, 0);
  if (count <= 0 || IsHiding(this->GetStateFlags()) || IsCloaking(this->GetStateFlags())) {
    return;
  }

  this->charmType = type;
  this->charmCount = count;
  if (g_effectMgr->HasAllocator(EF_CHOOKGI)) {
    CEffect* effect;
    if (type == ACTOR_CHARM_WATER) {
      EffectLists* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_WATER, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_EARTH) {
      EffectLists* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_GROUND, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_FIRE) {
      EffectLists* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_FIRE, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_WIND) {
      EffectLists* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_WIND, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_SPIRIT_SPHERE) {
      EffectLists* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else {
      return;
    }

    if (effect != nullptr) {
      static_cast<CEnergyOrbEffect*>(effect)->SetCount(count);
    }
  } else {
    CRagEffect* effect;
    if (type == ACTOR_CHARM_WATER) {
      effect = this->LaunchEffect(EF_CHOOKGI_WATER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else if (type == ACTOR_CHARM_EARTH) {
      effect = this->LaunchEffect(EF_CHOOKGI_GROUND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else if (type == ACTOR_CHARM_FIRE) {
      effect = this->LaunchEffect(EF_CHOOKGI_FIRE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else if (type == ACTOR_CHARM_WIND) {
      effect = this->LaunchEffect(EF_CHOOKGI_WIND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else {
      effect = this->LaunchEffect(EF_CHOOKGI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }

    vector3d position{static_cast<float>(count), 0.0f, 0.0f};
    if (effect != nullptr) {
      effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
    }
  }
}

// OFFSET: 0x00CAA4D0
// FUNCTION: fn_21017
void CGameActor::UpdateMaxLevelAura() {
  if (g_serviceOptions.Get(TT_HIDE_AURA_ON_OFF) != 0) {
    return;
  }

  if (g_session.IsTreeGroupTwo(this->GetEffectiveJob(-1))) {
    if (g_session.m_maxLevel == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL185_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  if (g_session.IsTreeGroupThree(this->GetEffectiveJob(-1)) == true) {
    if (g_session.m_maxBaseLevel4th == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL4TH_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  if (g_session.IsSuperNovice2Job(this->GetEffectiveJob(-1))) {
    if (g_session.m_maxBaseLevelExtend2 == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL160_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  if (g_session.IsExpandedJob(this->GetEffectiveJob(-1))) {
    if (g_session.m_maxBaseLevelUpperJob == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL160_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  bool isMaxLevel = false;
  if (g_session.IsMercenaryJob(this->GetEffectiveJob(-1))) {
    const int level = static_cast<std::int16_t>(this->characterLevel);
    if (g_session.m_maxBaseLevelHomun == level) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL150_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    if (g_session.m_maxBaseLevel == level && g_session.IsNewMercenaryJob(this->GetEffectiveJob(-1)) == 0) {
      isMaxLevel = true;
    }
  } else if (g_session.IsDoramJob(this->GetEffectiveJob(-1)) == true) {
    if (g_session.m_maxBaseLevelDoram == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL160_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  } else if (g_session.m_maxBaseLevel == static_cast<std::int16_t>(this->characterLevel)) {
    isMaxLevel = true;
  }

  if (isMaxLevel) {
    this->SendMsg(nullptr, AM_MAKE_LEVEL99_EFFECT, 0, 0, 0, 0, 0, 0);
    return;
  }
  this->hasLevelAura = 0;
}

// OFFSET: 0x00CC2340
// FUNCTION: fn_21139
void CGameActor::SetActorJob(int job) {
  this->job = job;
  switch (job) {
  case JT_CHICKEN_H:
    this->job = JT_KNIGHT_H;
    break;
  case JT_CHICKEN:
    this->job = JT_KNIGHT;
    break;
  case JT_CHICKEN2:
    this->job = JT_CRUSADER;
    break;
  case JT_WOLF_WINDHAWK:
    this->job = JT_WINDHAWK;
    break;
  case JT_CHICKEN_B:
    this->job = JT_KNIGHT_B;
    break;
  case JT_CHICKEN2_H:
    this->job = JT_CRUSADER_H;
    break;
  case JT_CHICKEN2_B:
    this->job = JT_CRUSADER_B;
    break;
  case JT_STAR2:
    this->job = JT_STAR;
    break;
  case JT_ROYAL_CHICKEN:
    this->job = JT_ROYAL_GUARD;
    break;
  case JT_ROYAL_CHICKEN_H:
    this->job = JT_ROYAL_GUARD_H;
    break;
  case JT_ROYAL_CHICKEN_B:
    this->job = JT_ROYAL_GUARD_B;
    break;
  case JT_RUNE_CHICKEN_B:
    this->job = JT_RUNE_KNIGHT_B;
    break;
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN5:
    this->job = JT_RUNE_KNIGHT;
    break;
  case JT_RUNE_CHICKEN_H:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5_H:
    this->job = JT_RUNE_KNIGHT_H;
    break;
  case JT_WOLF_RANGER:
    this->job = JT_RANGER;
    break;
  case JT_WOLF_RANGER_H:
    this->job = JT_RANGER_H;
    break;
  case JT_WOLF_RANGER_B:
    this->job = JT_RANGER_B;
    break;
  case JT_MADOGEAR:
    this->job = JT_MECHANIC;
    break;
  case JT_MADOGEAR_H:
    this->job = JT_MECHANIC_H;
    break;
  case JT_MADOGEAR_B:
    this->job = JT_MECHANIC_B;
    break;
  case JT_STAR2_B:
    this->job = JT_STAR_B;
    break;
  case JT_STAR2_EMPEROR_B:
    this->job = JT_STAR_EMPEROR_B;
    break;
  case JT_MEISTER_MADOGEAR:
    this->job = JT_MEISTER;
    break;
  case JT_DRAGON_KNIGHT_CHICKEN:
    this->job = JT_DRAGON_KNIGHT;
    break;
  case JT_IMPERIAL_GUARD_CHICKEN:
    this->job = JT_IMPERIAL_GUARD;
    break;
  case JT_SKY_EMPEROR2:
    this->job = JT_SKY_EMPEROR;
    break;
  }

  int slotJob;
  if (g_session.IsCostumeJob(this->GetEffectiveJob(-1)) == true || this->shapeShift == SHAPESHIFT_NONE) {
    slotJob = this->GetEffectiveJob(-1);
  } else {
    switch (this->shapeShift) {
    case SHAPESHIFT_WEREWOLF:
      slotJob = 0x1104;
      break;
    case SHAPESHIFT_WERERAPTOR:
      slotJob = 0x1105;
      break;
    default:
      slotJob = this->job;
      break;
    }
  }

  this->SetSprJob(slotJob);
  this->ResetJobEffects();
  this->UpdateMaxLevelAura();
}

// OFFSET: 0x00CAAFD0
// FUNCTION: fn_21023
void CGameActor::ClearSiegeNameWindow() {
  if (g_session.GetSiegeMode() != 0 && this->sceneNameWindow != nullptr) {
    g_modeMgr.GetGameMode()->RemoveNotificationWindow(this->sceneNameWindow);
    g_windowMgr.Schedule(this->sceneNameWindow);
    this->sceneNameWindow = nullptr;
  }
}

// OFFSET: 0x00CAE5E0
// FUNCTION: fn_21075
void CGameActor::RefreshGuildEmblemWindow() {
  if (g_session.GetSiegeMode() == 0) {
    return;
  }
  if (g_session.m_aid == this->render.accountId) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGuildMgr* guildMgr = g_guildMgr;
  mode->ShowGuildEmblem(this, this->GetGdid(), guildMgr->GetEmblemVersion(static_cast<std::uint32_t>(this->GetGdid())));
}

// OFFSET: 0x00CC4640
// FUNCTION: fn_21165
void CGameActor::NotifyCellMove(const float* x, const float* z) {
  if (this->GetGdid() < 1) {
    return;
  }

  if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) == 0) {
    return;
  }

  CWorld* world = g_modeMgr.GetGameMode()->scene;
  if (this->render.accountId == g_session.m_aid) {
    world->PlayerMove(*x, *z);
  } else {
    CellFloatPos pos;
    pos.x = *x;
    pos.z = *z;
    world->PcApproachToPlayer(this->render.accountId, pos);
  }
}

// OFFSET: 0x00CC5750
// FUNCTION: fn_21177
void C3dGrannyGameActor::MakeCorpse() {
  g_modeMgr.GetGameMode()->SpawnGrannyCorpse(
    this->placement.position.x, this->placement.position.y, this->placement.position.z, this->angle, this->name
  );
}

// OFFSET: 0x00CC2120
// FUNCTION: fn_46354
__forceinline void CGameActor::RefreshBodyPaletteName() {
  const int costume = this->GetMadogearType();
  const int costumeJob = this->GetBodyCostume();
  this->objectName = static_cast<const std::string&>(g_session.GetBodyPalName(
    this->GetEffectiveJob(-1), this->sex, static_cast<int>(this->render.bodyPalette), costumeJob, costume, 0
  ));
}

// OFFSET: 0x00CC40D0
// FUNCTION: fn_21158
void CGameActor::ApplyNatureProtection() {
  if (this->shapeShift == SHAPESHIFT_NATURE_PROTECTION) {
    return;
  }

  this->savedShapeShift = this->shapeShift;
  this->SetState(ST_NATURE_PROTECTION, 1);
  this->render.isMotionFreezed = true;
  this->render.specialMotionLocked = 1;
  this->shapeShift = SHAPESHIFT_NATURE_PROTECTION;
  this->SetSprJob(this->job);
  this->RefreshBodyPaletteName();
}

// OFFSET: 0x00CC59B0
// FUNCTION: fn_21178
bool C3dGrannyGameActor::OnProcess() {
  this->ProcessMotion();
  this->UpdateStateEffects();
  this->ProcessDamageMessages();
  this->UpdateHpGauge();

  const bool result = this->ProcessState();

  float facing = this->render.angle;
  if (facing > 360.0f) {
    facing = static_cast<float>(static_cast<int>(facing) % 360);
    this->render.angle = facing;
  }

  if (this->initializeFacing == 1) {
    this->angle = 180.0f - facing;
    this->initializeFacing = 0;
  } else {
    float current = this->angle;
    const int target = static_cast<int>(180.0f - static_cast<int>(facing));
    if (current > 360.0f) {
      current = static_cast<float>(static_cast<int>(current) % 360);
      this->angle = current;
    }
    if (current < 0.0f) {
      current = current + 360.0f;
      this->angle = current;
    }

    int delta = static_cast<int>(current - target);
    if (delta > 360 || delta < -360) {
      delta += delta / -360 * 360;
    }

    const int absolute = delta < 0 ? delta + 360 : delta;
    if (absolute > 12) {
      if (absolute < 180) {
        this->angle = current - 6.0f;
      } else {
        this->angle = current + 6.0f;
      }
    }
  }

  return result;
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
        effect->SendMsg(nullptr, AM_SETPOS2, reinterpret_cast<std::intptr_t>(&this->placement.position), static_cast<int>(*it), static_cast<std::uint32_t>((static_cast<int>(digits.size()) - 1) * 3 + 4), 0, 0, 0);
      } else {
        effect->SendMsg(nullptr, AM_SETPOS2, reinterpret_cast<std::intptr_t>(&this->placement.position), static_cast<int>(*it), static_cast<std::uint32_t>((static_cast<int>(digits.size()) - 1) * 3 - index * 8), 0, 0, 0);
      }
    } else {
      effect->SendMsg(nullptr, AM_SETPOS2, reinterpret_cast<std::intptr_t>(&this->placement.position), static_cast<int>(*it), static_cast<std::uint32_t>((static_cast<int>(digits.size()) - index * 2) * 4 - 4), 0, 0, 0);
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

// OFFSET: 0x005A10B0
// FUNCTION: fn_03040
CCharacterNpc::CCharacterNpc() : CNpc() {
  this->characterRender = nullptr;
}

// OFFSET: 0x005A1180
// FUNCTION: fn_48489
CCharacterNpc::~CCharacterNpc() {
  if (this->characterRender) {
    delete this->characterRender;
    this->characterRender = nullptr;
  }
}

// OFFSET: 0x00CBFC40
// FUNCTION: fn_21120
void CGameActor::SetStatusStates(int bodyState, std::uint32_t stateFlags, int effectState, bool notify) {
  const int previousBodyState = this->bodyState;
  const std::uint32_t previousFlags = this->stateFlags;
  this->bodyState = bodyState;
  this->stateFlags = stateFlags;
  this->effectState = effectState;
  CWorld* world = g_modeMgr.GetGameMode()->scene;
  SpriteColor& color = this->render.colorChannels;

  if (IsSightActiveChanged(this->stateFlags, previousFlags) && IsSightActive(this->stateFlags) && world && world->player) {
    const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
    g_soundMgr->PlayWave(
      "effect\\EF_Sight.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
    );
  }

  if (IsRuwachActiveChanged(this->stateFlags, previousFlags) && IsRuwachActive(this->stateFlags) && world && world->player) {
    const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
    g_soundMgr->PlayWave(
      "effect\\EF_Sight.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
    );
  }

  if (IsHidingChanged(this->stateFlags, previousFlags)) {
    this->ResetJobEffects();
    if (this->GetEffectiveJob(-1) == JT_WARPNPC) {
      this->SendMsg(this, AM_DELETE_EFFECT, EF_WARPZONE2, 0, 0, 0, 0, 0);
    }

    if (IsHiding(this->stateFlags)) {
      if (notify) {
        this->SendMsg(nullptr, AM_MAKE_SMOKE_FFECT, 0, 0, 0, 0, 0, 0);
        if (this->GetEffectiveJob(-1) != JT_NINJA && this->GetEffectiveJob(-1) != JT_NINJA_B) {
          this->LaunchEffect(EF_BASH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        }
      }

      this->render.enabled = 0;
      if (this->render.accountId != g_session.m_aid && g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) == 0) {
        this->render.shadowVisible = 0;
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_TOPRANK, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_REMOVEGAGE, 0, 0, 0, 0, 0, 0);
      }
      if (this->maxHp > 0) {
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      if (!g_session.IsGuildMemberAccount(this->render.accountId)) {
        this->ClearSiegeNameWindow();
      }
      this->CloseActorTitleWindow();
    } else {
      if (notify) {
        this->SendMsg(nullptr, AM_MAKE_SMOKE_FFECT, 0, 0, 0, 0, 0, 0);
        g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      }

      this->render.enabled = 1;
      if (this->render.accountId != g_session.m_aid) {
        this->render.shadowVisible = 1;
      }
      if (this->maxHp > 0) {
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      this->RefreshGuildEmblemWindow();
      if (this->hasLevelAura != 0) {
        this->UpdateMaxLevelAura();
      }
      if (this->GetEffectiveJob(-1) == JT_WARPNPC) {
        this->LaunchEffect(EF_WARPZONE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  }

  if (IsCloakingChanged(this->stateFlags, previousFlags)) {
    this->ResetJobEffects();
    if (IsCloaking(this->stateFlags)) {
      this->render.visible = 0;
      this->render.enabled = 0;
      if (this->render.accountId != g_session.m_aid && g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) == 0) {
        this->render.shadowVisible = 0;
        this->SendMsg(nullptr, AM_REMOVEGAGE, 0, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_TOPRANK, 0, 0, 0, 0, 0);
      }
      if (this->maxHp > 0) {
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      if (!g_session.IsGuildMemberAccount(this->render.accountId)) {
        this->ClearSiegeNameWindow();
      }
      this->CloseActorTitleWindow();
    } else {
      this->render.visible = 1;
      this->render.enabled = 1;
      if (this->render.accountId != g_session.m_aid) {
        this->render.shadowVisible = 1;
      }
      if (this->maxHp > 0) {
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      this->RefreshGuildEmblemWindow();
      if (this->hasLevelAura != 0) {
        this->UpdateMaxLevelAura();
      }
    }
  }

  if (!IsHiding(this->stateFlags) && !IsCloaking(this->stateFlags) && !IsInvisible(this->stateFlags)) {
    if (HasFalconChanged(this->stateFlags, previousFlags)) {
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
    }
    if (HasWargChanged(this->stateFlags, previousFlags)) {
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
    }
  }

  if (IsRidingGreenDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingGreenDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingBrownDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingBrownDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingGrayDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingGrayDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingBlueDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingBlueDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingRedDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingRedDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingWargChanged(this->stateFlags, previousFlags)) {
    if (IsRidingWarg(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingPecoChanged(this->stateFlags, previousFlags)) {
    if (IsRidingPeco(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsStarUnionChanged(this->stateFlags, previousFlags)) {
    if (IsStarUnion(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }

  if (IsInvisibleChanged(this->stateFlags, previousFlags)) {
    this->ResetJobEffects();
    if (IsInvisible(this->stateFlags)) {
      const int admin = g_session.IsAdminSubMode(ADMIN_SUBMODE_SEE_INVISIBLE);
      this->render.shadowVisible = 0;
      if (admin != 0) {
        this->render.visible = 1;
      } else {
        this->render.visible = 0;
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_TOPRANK, 0, 0, 0, 0, 0);
        if (this->msgEffectList.size() != 0) {
          for (auto it = this->msgEffectList.begin(); it != this->msgEffectList.end(); ++it) {
            if (this->render.accountId == g_session.m_aid) {
              static_cast<CMsgEffect*>(*it)->m_visible = true;
            } else {
              static_cast<CMsgEffect*>(*it)->m_visible = false;
            }
          }
        }
      }
      if (this->maxHp > 0) {
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      if (!g_session.IsGuildMemberAccount(this->render.accountId)) {
        this->ClearSiegeNameWindow();
      }
      this->CloseActorTitleWindow();
    } else {
      this->render.visible = 1;
      this->render.shadowVisible = 1;
      if (!this->render.enabled && this->render.accountId != g_session.m_aid) {
        this->render.shadowVisible = 0;
      }
      if (this->msgEffectList.size() != 0) {
        for (auto it = this->msgEffectList.begin(); it != this->msgEffectList.end(); ++it) {
          static_cast<CMsgEffect*>(*it)->m_visible = true;
        }
      }
      if (this->maxHp > 0) {
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      this->RefreshGuildEmblemWindow();
      if (this->hasLevelAura != 0) {
        this->UpdateMaxLevelAura();
      }
    }
  }

  CChampionMonsterMgr* championMonsters = g_championMonsterMgr;
  const std::uint32_t accountId = this->render.accountId;
  const int job = this->GetEffectiveJob(-1);
  championMonsters->ApplyEffects(job, this, static_cast<int>(accountId));

  if (previousBodyState != this->bodyState) {
    switch (previousBodyState) {
    case OPT1_FREEZE: {
      this->SendMsg(nullptr, AM_DELETE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
      this->SendMsg(nullptr, AM_MAKE_ICEBREAKE_FFECT, 0, 0, 0, 0, 0, 0);
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_frozen_explosion.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      this->render.isMotionFinished = true;
      this->render.isMotionFreezed = false;
      this->render.colorLocked = 0;
      color.green = 0xFF;
      color.red = 0xFF;
      color.blue = 0xFF;
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    }
    case OPT1_STONE: {
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_stone_explosion.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    }
    case OPT1_STUN:
      this->SendMsg(nullptr, AM_DELETE_STUN_EFFECT, 0, 0, 0, 0, 0, 0);
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    case OPT1_SLEEP:
      this->SendMsg(nullptr, AM_DELETE_SLEEP_EFFECT, 0, 0, 0, 0, 0, 0);
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    case OPT1_BURNING:
      this->SendMsg(nullptr, AM_DELETE_BURNING_EFFECT, 0, 0, 0, 0, 0, 0);
      break;
    case OPT1_IMPRISON:
      while (this->HasId(EF_BOTTOM_BASILICA2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BOTTOM_BASILICA2, 0, 0, 0, 0, 0);
      }
      break;
    default:
      break;
    }

    switch (this->bodyState) {
    case OPT1_FREEZE:
      this->SendMsg(nullptr, AM_MAKE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
      this->render.isMotionFinished = true;
      this->render.isMotionFreezed = true;
      this->render.colorLocked = 1;
      color.green = 0x80;
      color.red = 0x00;
      color.blue = 0xFF;
      if (notify) {
        const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
        g_soundMgr->PlayWave(
          "_stonecurse.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
        );
      }
      break;
    case OPT1_STONE:
      this->render.isMotionFinished = true;
      this->render.isMotionFreezed = true;
      this->render.colorLocked = 1;
      color.green = 0x40;
      color.red = 0x40;
      color.blue = 0x40;
      break;
    case OPT1_STONEWAIT:
      this->render.colorLocked = 1;
      color.green = 0x80;
      color.red = 0x80;
      color.blue = 0x80;
      break;
    case OPT1_STUN:
      this->SendMsg(nullptr, AM_MAKE_STUN_EFFECT, 0, 0, 0, 0, 0, 0);
      if (notify) {
        const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
        g_soundMgr->PlayWave(
          "_stun.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
        );
      }
      break;
    case OPT1_BURNING:
      this->SendMsg(nullptr, AM_MAKE_BURNING_EFFECT, 0, 0, 0, 0, 0, 0);
      break;
    case OPT1_SLEEP:
      this->SendMsg(nullptr, AM_MAKE_SLEEP_EFFECT, 0, 0, 0, 0, 0, 0);
      break;
    case OPT1_IMPRISON:
      if (!this->HasId(EF_BOTTOM_BASILICA2)) {
        this->LaunchEffect(EF_BOTTOM_BASILICA2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    default:
      break;
    }
  }

  if (this->effectState & OPT2_DPOISON) {
    if (this->render.accountId == g_session.m_aid) {
      g_playerPoisoned = 1;
    }
    this->render.colorLocked = 1;
    color.green = 0x32;
    color.red = 0xFF;
    color.blue = 0xFF;
    if (notify) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      const vector3d& player = static_cast<const CRenderObject*>(mode->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_poison.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      if (this->render.accountId == g_session.m_aid && !mode->scene->player->HasId(EF_POISON)) {
        this->LaunchEffect(EF_POISON, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  } else if (this->effectState & OPT2_POISON) {
    if (this->render.accountId == g_session.m_aid) {
      g_playerPoisoned = 1;
    }
    if (!this->HasId(EF_BLACKBODY)) {
      this->render.colorLocked = 1;
      color.green = 0x80;
      color.red = 0xFF;
      color.blue = 0xFF;
    }
    if (notify) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      const vector3d& player = static_cast<const CRenderObject*>(mode->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_poison.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      if (this->render.accountId == g_session.m_aid && !mode->scene->player->HasId(EF_POISON)) {
        this->LaunchEffect(EF_POISON, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  } else if (this->render.accountId == g_session.m_aid) {
    if (g_playerPoisoned == 1) {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_POISON, 0, 0, 0, 0, 0);
    }
    g_playerPoisoned = 0;
  }

  if (this->effectState & OPT2_CURSE) {
    this->SendMsg(nullptr, AM_MAKE_CURSE_EFFECT, 0, 0, 0, 0, 0, 0);
    this->render.colorLocked = 1;
    color.green = 0x32;
    color.red = 0xC8;
    color.blue = 0x32;
    if (notify) {
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_curse.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
    }
  } else {
    this->SendMsg(nullptr, AM_DELETE_CURSE_EFFECT, 0, 0, 0, 0, 0, 0);
  }

  if (this->effectState & OPT2_SILENCE) {
    if (notify) {
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_silence.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
    }
    this->SendMsg(nullptr, AM_MAKE_SILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
  } else {
    this->SendMsg(nullptr, AM_DELETE_SILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
  }

  if (this->effectState & OPT2_ANGELUS) {
    this->SendMsg(nullptr, AM_MAKE_ANGELUS_EFFECT, 0, 0, 0, 0, 0, 0);
  } else {
    this->SendMsg(nullptr, AM_DELETE_ANGELUS_EFFECT, 0, 0, 0, 0, 0, 0);
  }

  if ((this->effectState & OPT2_CONFUSION) && notify) {
    const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
    g_soundMgr->PlayWave(
      "_confusion.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
    );
  }

  if (this->effectState & OPT2_BLIND) {
    if (this->render.accountId == g_session.m_aid) {
      g_overrideColor = 1;
    }
    if (notify) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      const vector3d& player = static_cast<const CRenderObject*>(mode->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_blind.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      if (this->render.accountId == g_session.m_aid && !mode->scene->player->HasId(EF_BLIND)) {
        this->LaunchEffect(EF_BLIND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  } else if (this->render.accountId == g_session.m_aid) {
    if (static_cast<int>(this->instant.Get(16)) == 0) {
      if (g_overrideColor == 1) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BLIND, 0, 0, 0, 0, 0);
      }
      g_overrideColor = 0;
    }
  }

  if (this->bodyState == OPT1_NONE) {
    this->render.isMotionFreezed = false;
  }

  if ((this->effectState & (OPT2_DPOISON | OPT2_POISON | OPT2_CURSE)) == 0 && this->bodyState != OPT1_FREEZE && this->bodyState != OPT1_STONE && this->bodyState != OPT1_STONEWAIT &&
      static_cast<int>(this->GetInstant(3)) != 1 && static_cast<int>(this->GetInstant(12)) != 1 &&
      static_cast<int>(this->GetInstant(13)) != 1 && static_cast<int>(this->GetInstant(14)) != 1 &&
      static_cast<int>(this->GetInstant(15)) != 1) {
    this->render.colorLocked = 0;
    color.green = 0xFF;
    color.red = 0xFF;
    color.blue = 0xFF;
  }

  if (this->render.accountId == g_session.m_aid && g_statusRefreshSuppressed == 0) {
    g_modeMgr.GetGameMode()->scene->player->ReapplySkillEffects();
  }
}

// OFFSET: 0x005A1950
// FUNCTION: fn_45475
void CGameActor::SetBodyPaletteName() {
}

// OFFSET: 0x005A1940
// FUNCTION: fn_45476
void CGameActor::SetBodyPalette(int) {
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
      this->SetAnimationSpeed(static_cast<float>(attackSpeed) / 432.0f * g_effectIconRadius);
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
      "effect\\MT_SUMMON_ABR_BATTLE_WARIOR.wav", this->placement.position.x - player.x, this->placement.position.y, this->placement.position.z - player.z, 250, 40,
      1.0f, 0
    );
    break;
  case ABR_DUAL_CANNON_FIRE:
    g_soundMgr->PlayWave(
      "effect\\MT_SUMMON_ABR_DUAL_CANNON.wav", this->placement.position.x - player.x, this->placement.position.y, this->placement.position.z - player.z, 250, 40,
      1.0f, 0
    );
    break;
  case ABR_INFINITY_BUSTER:
    g_soundMgr->PlayWave(
      "effect\\MT_SUMMON_ABR_INFINITY.wav", this->placement.position.x - player.x, this->placement.position.y, this->placement.position.z - player.z, 250, 40, 1.0f,
      0
    );
    break;
  }

  unsigned delay = static_cast<unsigned>(this->attackMotion * this->render.speed * g_attackMotionTimeMultiplier);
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

    const auto attackerAid = this->render.accountId;
    const auto attackTarget = this->hitTargetAid;
    delay += timeGetTime();
    ActorDamageMessage message;
    message.targetAid = attackTarget;
    message.action = action;
    message.damage = damage;
    message.time = delay;
    message.attackerAid = attackerAid;
    message.cellX = cellX;
    message.cellY = cellY;
    message.hitEffect = effect;
    message.effectId = followEffect;
    message.monsterValue = level;
    message.blueDamage = 0;
    message.skillTarget = 0;
    message.motionSpeed = static_cast<float>(motionSpeed) / 288.0f;
    message.skillId = skillId;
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
      static_cast<EffectActor*>(target)->LaunchEffect(EF_TEIHIT1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->LaunchEffect(EF_GUMGANG3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      static_cast<EffectActor*>(target)->LaunchEffect(EF_CHAINCOMBO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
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
      static_cast<EffectActor*>(target)->LaunchEffect(EF_HITLINE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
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
        static_cast<EffectActor*>(target)->LaunchEffect(EF_BLUE_HIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        static_cast<EffectActor*>(target)->LaunchEffect(EF_QUAKEBODY3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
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
      static_cast<EffectActor*>(target)->LaunchEffect(EF_TEIHIT1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      static_cast<EffectActor*>(target)->LaunchEffect(EF_CHAINCOMBO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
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
      unsigned delay = static_cast<unsigned>(this->attackMotion * this->render.speed * g_attackMotionTimeMultiplier);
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
          effect = g_session.FindSkillEffectId(skillId);
          followEffect = g_session.FindSkillFollowEffect(skillId);
          break;
        }
      }

      ActorDamageMessage message(0x60, damage, delay + timeGetTime(), this->hitTargetAid, this->render.accountId, cellX, cellY, effect, followEffect, level, speed, skillId);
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
      unsigned delay = static_cast<unsigned>(this->attackMotion * this->render.speed * g_attackMotionTimeMultiplier);
      ActorDamageMessage message(0x61, damage, delay + timeGetTime(), this->hitTargetAid, this->render.accountId, cellX, cellY, -1, -1, level, static_cast<float>(motionSpeed) / 288.0f, skillId);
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

// OFFSET: 0x00CAF8F0
// FUNCTION: fn_51381
void CMousePointer::Initialize() {
  this->m_remainingFrames = 0;
  this->render.flatDepth = 1;
  this->render.visible = 0;
  this->render.motionStartTime = timeGetTime();

  if (this->render.sprite) {
    this->render.sprite->Unlock();
  }
  this->render.sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("cursors.spr"));
  if (this->render.sprite) {
    this->render.sprite->Lock();
  }

  if (this->render.action) {
    this->render.action->Unlock();
  }
  this->render.action = static_cast<CActRes*>(ResourceMgr::Instance().Load("cursors.act"));
  if (this->render.action) {
    this->render.action->Lock();
  }

  static_cast<CRenderObject*>(this)->SetAction(CURSOR_ACTION_WORLD_POINTER, 2, MT_LOOP);
}

// OFFSET: 0x00CA8630
// FUNCTION: fn_20990
CMousePointer::CMousePointer() {
  this->Initialize();
}
