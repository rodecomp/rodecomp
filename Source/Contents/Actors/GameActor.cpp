#include "UI/Window/UIEnums.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/SkillId.h"
#include "Network/Packets/NoticeEnums.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorNameCard.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/World/World.h"
#include "Utility/Math/AffineMatrix.h"
#include "Render/Renderer.h"
#include "Resource/ResourceMgr.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/ClientAngles.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/World/TerrainResource.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Chat/UINewChatWnd.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x00CB1930
// FUNCTION: fn_21099
void CGameActor::ProcessDamageMessages() {
  for (auto it = this->willBeAttackedList.begin(); it != this->willBeAttackedList.end();) {
    if (timeGetTime() >= it->time) {
      ActorDamageMessage& message = *it;
      if (message.damage > 0) {
        char partyNotice[500];
        char notice[500];
        notice[0] = '\0';
        partyNotice[0] = '\0';
        const std::uint32_t targetAid = message.targetAid;
        const std::uint32_t attackerAid = message.attackerAid;

        std::string targetName = g_modeMgr.GetGameMode()->ActorName(targetAid);
        std::string attackerName = g_modeMgr.GetGameMode()->ActorName(attackerAid);

        std::size_t position = targetName.find('#');
        if (position != std::string::npos) {
          targetName.resize(position);
        }

        position = attackerName.find('#');
        if (position != std::string::npos) {
          attackerName.resize(position);
        }

        if (targetName.empty()) {
          const CActorNameCard& card = g_modeMgr.GetGameMode()->LookupNameCard(targetAid);
          targetName.assign(card.displayName.empty() ? std::string(LookupMessage(MSI_WHO_IS)) : card.displayName);
        }

        if (attackerName.empty()) {
          const CActorNameCard& card = g_modeMgr.GetGameMode()->LookupNameCard(attackerAid);
          attackerName.assign(card.displayName.empty() ? std::string(LookupMessage(MSI_WHO_IS)) : card.displayName);
        }

        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          if (g_session.m_aid == targetAid) {
            std::sprintf(notice, LookupMessage(MSI_I_RECEIVED_DAMAGE), attackerName.c_str(), message.damage);
          } else if (g_session.IsPartyMember(targetAid, true)) {
            std::sprintf(partyNotice, LookupMessage(MSI_PARTY_RECEIVED_DAMAGE), targetName.c_str(), attackerName.c_str(), message.damage);
          }
        } else {
          if (g_session.m_aid == attackerAid) {
            std::sprintf(notice, LookupMessage(MSI_I_GAVE_DAMAGE), targetName.c_str(), message.damage);
          } else if (g_session.IsPartyMember(attackerAid, true)) {
            std::sprintf(partyNotice, LookupMessage(MSI_PARTY_GAVE_DAMAGE), attackerName.c_str(), targetName.c_str(), message.damage);
          }
        }

        if (std::strlen(notice) != 0) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(notice), 0xFFFF, CHAT_MESSAGE_COMBAT, 0, 0);
        }

        if (std::strlen(partyNotice) != 0) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(partyNotice), 0xC8C8FF, CHAT_MESSAGE_PARTY_COMBAT, 0, 0);
        }
      }

      this->SendMsg(nullptr, message.action, reinterpret_cast<int>(&message.targetAid), 0, 0, 0, 0, 0);
      it = this->willBeAttackedList.erase(it);
    } else {
      ++it;
    }
  }
}

// OFFSET: 0x00CB2040
// FUNCTION: fn_21100
void CGameActor::RegisterPos() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  int column;
  int row;
  mode->WorldCell(this->placement.position.x, this->placement.position.z, column, row);
  mode->SendMsg(MM_ADDREGISTERPOS, this->render.accountId, column, row, 0);
}

// OFFSET: 0x00CB0500
// FUNCTION: fn_21094
void CRenderObject::ProcessMotion() {
  const int direction = this->Get8Dir(this->render.angle);
  this->render.previousAnimation = this->render.animation + direction;
  g_modeMgr.GetGameMode();
  const float frame = this->GetElapsedFrames();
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
        this->render.motionType = MT_ONETIME;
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
      this->render.motionType = MT_ONETIME;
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
        this->render.motionType = MT_ONETIME;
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
      this->render.motionType = MT_ONETIME;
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
        this->render.motionType = MT_ONETIME;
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
      this->render.motionType = MT_ONETIME;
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

// OFFSET: 0x00CB0FD0
// FUNCTION: fn_21097
bool CGameActor::ProcessState() {
  if (this->freezeEndTick > 0 && timeGetTime() > this->freezeEndTick) {
    this->render.isMotionFreezed = false;
    this->freezeEndTick = 0;
  }

  if (this->vanishTime > 0) {
    if (timeGetTime() > this->vanishTime) {
      return false;
    }
    const unsigned int alpha = (this->vanishTime - timeGetTime()) >> 1;
    this->render.colorChannels.alpha = alpha > 255 ? 255 : static_cast<unsigned char>(alpha);
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CWorld* world = mode->scene;
  const std::uint32_t serverTime = g_session.GetServerTime();
  int moved = 0;

  switch (this->render.state) {
  case ST_AUTOCOUNTER:
    if (this->isCounter == 0) {
      this->isCounter = 1;
      if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) != 0) {
        if (g_session.IsJobWeaponAllowed(this->GetEffectiveJob(-1), this->sex, this->GetWeapon())) {
          this->SetAction(SPRITE_ACTION_ATTACK2, 4, MT_ONETIME);
        } else {
          this->SetAction(SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
        }
      } else {
        this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
      }
      this->render.isMotionFreezed = true;
    }
    if (timeGetTime() >= this->skillRechargeEndTick) {
      this->isCounter = 0;
      this->render.isMotionFreezed = false;
      this->SetState(ST_STAND, 1);
      this->SendMsg(nullptr, AM_DELETE_SKILL_RECHARGEGAGE, 0, 0, 0, 0, 0, 0);
    }
    this->ProcessMotion();
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_STAND:
    if (this->render.motionType == MT_ONETIME && this->render.isMotionFinished) {
      this->SetState(ST_STAND, 1);
    } else if (this->objectType == NPC_PET_TYPE && this->render.accountId == g_session.petGid && this->petEmotionStartTick > 0 &&
               timeGetTime() > this->petEmotionStartTick + 3000) {
      if (rand() % 100 < 25) {
        const int hungry = g_session.GetPetHungryState(g_session.petHunger);
        const int friendly = g_session.GetPetFriendlyState(g_session.m_petFriendly);
        const int action = g_session.GetPetActionNumber(hungry, friendly, 4);
        const int emotion = g_session.GetPetEmotionNumber(g_session.petJob, 4, hungry);
        mode->SendMsg(MM_PET_ACT, emotion, 0, 0, 0);
        mode->SendMsg(MM_PET_ACT, action, 0, 0, 0);
      }
      this->petEmotionStartTick = 0;
    }
    this->ProcessMotion();
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_MOVE:
    if (this->route.Empty()) {
      break;
    } else {
      const vector3d old = this->placement.position;
      const int previousIndex = this->pathStartCell;
      std::uint32_t nextTick;
      float cellX;
      float cellY;
      this->pathStartCell = this->route.NextPoint(serverTime, &nextTick, &cellX, &cellY);
      float destX;
      float destZ;
      mode->CellCenter(static_cast<int>(cellX), static_cast<int>(cellY), destX, destZ);
      int dtNext = static_cast<int>(nextTick) - static_cast<int>(this->lastServerTime);
      int dtNow = static_cast<int>(serverTime) - static_cast<int>(this->lastServerTime);
      if (dtNext < 0) {
        dtNext = 0;
      }
      if (dtNow < 0) {
        dtNow = 0;
      }
      if (dtNext > 0 && dtNow > 0) {
        moved = 1;
        const float ratio = static_cast<float>(dtNow) / static_cast<float>(dtNext);
        this->placement.position.x = (destX - old.x) * ratio + old.x;
        this->placement.position.z = (destZ - old.z) * ratio + old.z;
      }
      if (this->isNeverAnimation == 0) {
        float angle;
        if (old.x == this->placement.position.x && old.z == this->placement.position.z) {
          angle = this->render.angle;
        } else {
          angle = (static_cast<float>(std::atan2(static_cast<double>(this->placement.position.x - old.x),
                                                 static_cast<double>(-(this->placement.position.z - old.z)))) /
                   3.141592f) *
                  g_angleDivisor;
          if (angle >= 360.0f) {
            angle -= 360.0f;
          }
          if (angle < 0.0f) {
            angle += 360.0f;
          }
          this->render.angle = angle;
        }
        this->render.previousAnimation = this->Get8Dir(angle) + this->render.animation;
      }
      float squared = (this->placement.position.x - old.x) * (this->placement.position.x - old.x);
      squared += (this->placement.position.z - old.z) * (this->placement.position.z - old.z);
      this->dist += SquareRoot(squared);
      if (this->isNeverAnimation == 0) {
        this->ProcessMotionWithDist();
      }
      if (this->pathStartCell != -1 || serverTime < nextTick) {
        if (previousIndex != this->pathStartCell) {
          std::int32_t pointX = 0;
          std::int32_t pointY = 0;
          if (this->route.Point(previousIndex, &pointX, &pointY)) {
            float notifyX = 0.0f;
            float notifyZ = 0.0f;
            mode->CellCenter(pointX, pointY, notifyX, notifyZ);
            this->NotifyCellMove(&notifyX, &notifyZ);
          }
        }
        break;
      }
      this->placement.position.x = destX;
      this->placement.position.z = destZ;
      this->NotifyCellMove(&this->placement.position.x, &this->placement.position.z);
      this->SetState(ST_STAND, 1);
      this->isNeverAnimation = 0;
      this->render.isMotionFreezed = false;
      if (this->isAsuraAttack != 0) {
        this->isAsuraAttack = 0;
        this->SetFrameSequence(0x60, 2, 2, 0x60, 2, 1, 3000, 0);
      }
      mode->SetFollowTicks(0, 0);
      moved = 1;
      break;
    }

  case ST_ATTACK:
  case ST_ATTACK2:
  case ST_THROW:
  case ST_UNKNOWN_52:
  case ST_UNKNOWN_53:
  case ST_UNKNOWN_54:
  case ST_UNKNOWN_56:
  case ST_UNKNOWN_57:
  case ST_UNKNOWN_58:
  case ST_UNKNOWN_59:
    this->ProcessMotion();
    if (this->render.isMotionFinished) {
      this->SetState(ST_STAND, 1);
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_BEGIN_SKILL:
    this->isCounter = 0;
    this->ProcessMotion();
    {
      const int frames = static_cast<int>(this->GetElapsedFrames());
      if (this->hitTargetAid != 0) {
        if (frames % 34 == 0) {
          CRenderObject* target = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(this->hitTargetAid);
          if (target != nullptr) {
            this->Face(target->placement.position.x, target->placement.position.z);
          }
        }
      }
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_PICKUP:
  case ST_SKILL:
  case ST_AB_SPECIAL:
    this->isCounter = 0;
    this->ProcessMotion();
    if (this->render.isMotionFinished) {
      this->SetState(ST_STAND, 1);
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_DAMAGE:
    this->isCounter = 0;
    this->ProcessMotion();
    {
      const vector3d old = this->placement.position;
      const float deltaX = this->damageDest.x - this->placement.position.x;
      const float deltaZ = this->damageDest.z - this->placement.position.z;
      const unsigned int remaining = this->render.motionStartTime - timeGetTime() + 200;
      const unsigned int elapsed = timeGetTime() - this->lastProcessStateTime;
      if (remaining != 0) {
        moved = 1;
        this->placement.position.x = deltaX * static_cast<float>(elapsed) / static_cast<float>(remaining) + old.x;
        this->placement.position.z = deltaZ * static_cast<float>(elapsed) / static_cast<float>(remaining) + old.z;
      }
      if (this->render.isMotionFinished) {
        this->placement.position.x = this->damageDest.x;
        this->placement.position.z = this->damageDest.z;
        moved = 1;
        this->SetState(ST_STAND, 1);
      }
    }
    break;

  case ST_DEAD:
    this->render.frameSequenceActive = 0;
    this->render.animationSequenceActive = 0;
    this->render.timedSequenceActive = 0;
    this->render.isMotionFreezed = false;
    this->isCounter = 0;
    this->ProcessMotion();
    if (this->render.isMotionFinished && this->willBeAttackedList.size() == 0) {
      mode->SendMsg(MM_DELETEREGISTERPOS, static_cast<int>(this->render.accountId), 0, 0, 0);
      const int job = this->GetEffectiveJob(-1);
      if ((job > JT_MAX_BASIC && job < JT_MON_BEGIN) || g_session.IsMonsterClass(job) || this->objectType == NPC_MERSOL_TYPE ||
          g_session.IsCompanionJob(job)) {
        this->MakeCorpse();
        return false;
      }
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_SLEEP:
  case ST_DANCE:
  case ST_SING:
  case ST_READYSHOT:
  case ST_READYJUMP:
  case ST_LANDJUMP:
  case ST_R_STORM:
  case ST_R_DOWN:
  case ST_R_TURN:
  case ST_R_COUNTER:
  case ST_R_DODGE:
  case ST_A_COUNTER:
  case ST_A_JUMPKICK:
  case ST_THROW2:
  case ST_A_STORM:
  case ST_A_DOWN:
  case ST_A_TURN:
  case ST_SG_DOWN:
  case ST_SG_TURN:
  case ST_NINJASKILL1:
  case ST_NINJASKILL2:
  case ST_NINJAREADY:
  case ST_GUNSKILL1:
  case ST_GUNSKILL2:
  case ST_GUNSKILL3:
  case ST_GUNREADY:
  case ST_GUNREADY2:
  case ST_MADOSKILL:
  case ST_MADOSKILL2:
  case ST_SU_STOOP:
  case ST_SU_HIDE:
  case ST_SU_SCRATCH:
  case ST_SU_BEGIN_SKILL:
  case ST_SJ_FLASHKICK:
  case ST_UNKNOWN_55:
    this->isCounter = 0;
    this->ProcessMotion();
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  default:
    break;
  }

  this->lastProcessStateTime = timeGetTime();
  this->lastServerTime = serverTime;
  if (moved != 0) {
    this->placement.position.y = world->terrain->Height(this->placement.position.x, this->placement.position.z);
    const vector3d& delta = this->positionDelta;
    this->placement.position += delta;
  }
  return true;
}

// OFFSET: 0x00CA82E0
// FUNCTION: fn_20987
EffectActor::EffectActor() {
  this->launchEffectId = -1;
  this->launchSkillLevel = 0;
  this->effectLaunched = 0;
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
  this->hover.translucentOther[0] = 0;
}

// OFFSET: 0x00CA83A0
// FUNCTION: fn_20988
CGameActor::CGameActor()
    : accel{0.0f, 0.0f, 0.0f}, damageNumberCount(0), lastDamage(0), homunMsg(), homunResMsg(), merMsg(), merResMsg(),
      positionDelta{0.0f, 0.0f, 0.0f}, shapeShift(0), savedShapeShift(0) {
  this->ResetState();
}

// OFFSET: 0x00CAF4F0
// FUNCTION: fn_21084
void CGameActor::ResetState() {
  this->statusEffects[11] = 0;
  this->statusEffects[2] = 0;
  this->statusEffects[3] = 0;
  this->statusEffects[1] = 0;
  this->statusEffects[0] = 0;
  this->statusEffects[6] = 0;
  this->statusEffects[4] = 0;
  this->statusEffects[5] = 0;
  this->statusEffects[9] = 0;
  this->statusEffects[7] = 0;
  this->statusEffects[8] = 0;
  this->statusEffects[10] = 0;
  this->statusEffects[12] = 0;
  this->placement.position = vector3d{0.0f, 0.0f, 0.0f};
  this->render.angle = 0.0f;
  this->render.animation = 0;
  this->render.previousAnimation = 0;
  this->render.curMotion = 0;
  this->render.state = ST_STAND;
  this->render.motionType = 0;
  this->render.speed = 1.0f;
  this->render.shadowVisible = 1;
  this->accel = vector3d{0.0f, 0.0f, 0.0f};
  this->dist = 0;
  this->render.accountId = INVALID_AID;
  this->lastServerTime = g_session.GetServerTime();
  this->lastProcessStateTime = timeGetTime();
  this->render.screenX = 0;
  this->render.screenY = 0;
  for (int i = 0; i < 4; ++i) {
    this->actorWindows[i] = 0;
  }
  this->chatWidth = 0;
  this->nameWidth = 0;
  this->render.isMotionFinished = false;
  this->hitTargetAid = 0;
  this->attackMotion = -1.0f;
  this->pathStartCell = -1;
  this->render.trackBounds = 1;
  this->render.motionStartTime = timeGetTime();
  this->petEmotionStartTick = 0;
  this->skillRechargeEndTick = timeGetTime() - 5000;
  this->skillRechargeStartTick = timeGetTime() - 10000;
  this->effectLaunchCnt = 3600;
  this->render.color = 0xFFFFFFFF;
  this->render.visible = 1;
  this->render.flatDepth = 0;
  this->willBeDead = 0;
  this->bodyState = OPT1_NONE;
  this->stateFlags = 0;
  this->SetRiding(false);
  this->healthState = OPT2_NONE;
  this->pkModeOrPetPerformance = 0;
  this->vanishTime = 0;
  this->auraLevel = 0;
  this->hasLevelAura = 0;
  this->characterLevel = 0;
  this->isCounter = 0;
  this->isTrickDead = 0;
  this->isPlayHitWave = 0;
  std::memset(this->hitWaveName, 0, sizeof(this->hitWaveName));
  this->guildId = 0;
  this->freezeEndTick = 0;
  this->actorType = GRANNY_ACTOR_DEFAULT;
  this->sceneNameWindow = nullptr;
  this->actorTitleWindow = nullptr;
  this->isNeverAnimation = 0;
  this->isAsuraAttack = 0;
  this->isBladeStop = 0;
  this->homunAI = nullptr;
  this->merAI = nullptr;
  this->objectType = PACKET_OBJECT_UNKNOWN_4;
  this->actorWindows[4] = 0;
  for (int index = 0; index < 3; ++index) {
    this->transformJobs[index] = -1;
  }
  this->monsterTransformJob = -1;
  this->transformPriority = 0;
  this->charmType = 0;
  this->charmCount = 0;
  for (int index = 0; index < 5; ++index) {
    this->tetraBalls[index] = 0;
  }
  this->destinationCellX = 0;
  this->hasHp = 0;
  this->cartType = 0;
  this->hpGaugeWindow = nullptr;
  this->isBoss = 0;
  this->hasSp = 0;
  this->spGaugeValue = 0;
  this->mountedState = 0;
  this->storedActorEntry = 0;
  this->modelReady = false;
  this->emblemVersion = 0;
  this->firstFollowerEffect = nullptr;
  this->secondFollowerEffect = nullptr;

  this->maximumValue = 0;
}

// OFFSET: 0x00CAFF00
// FUNCTION: fn_21091
void CGameActor::UpdateGaugePositions() {
  // GLOBAL: gl_24991
  static float s_gaugeOffsetY = static_cast<float>(ScaleByScreenHeight(81));

  if (this->actorWindows[0] != 0) {
    if (timeGetTime() < this->chatTick + 5000) {
      int x = this->render.screenX - this->chatWidth / 2;
      int y = static_cast<int>(
        static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - static_cast<float>(this->chatHeight)
      );
      if (x < -3) {
        x = -3;
      }
      if (x > g_renderer->viewport.width - this->actorWindows[0]->geometry.width + 3) {
        x = g_renderer->viewport.width - this->actorWindows[0]->geometry.width + 3;
      }
      if (y < -3) {
        y = -3;
      }
      if (y > g_renderer->viewport.height - this->actorWindows[0]->geometry.height + 3) {
        y = g_renderer->viewport.height - this->actorWindows[0]->geometry.height + 3;
      }
      this->actorWindows[0]->Move(x, y);
    } else {
      g_windowMgr.Schedule(this->actorWindows[0]);
      this->actorWindows[0] = 0;
    }
  }

  if (this->actorWindows[1] != 0) {
    this->actorWindows[1]->Move(
      this->render.screenX - 70,
      static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - 17.0f)
    );
  }

  if (this->actorWindows[2] != 0) {
    this->actorWindows[2]->Move(
      this->render.screenX - 70,
      static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - 17.0f - 17.0f)
    );
  }

  if (this->actorWindows[3] != 0) {
    if (timeGetTime() > this->skillRechargeEndTick) {
      this->SendMsg(nullptr, AM_DELETE_SKILL_RECHARGEGAGE, 0, 0, 0, 0, 0, 0);
      if (this->render.state == ST_BEGIN_SKILL) {
        this->SetState(ST_STAND, 1);
      }
    } else {
      this->actorWindows[3]->Move(
        this->render.screenX - 30,
        static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale)
      );
      const std::int64_t total = this->skillRechargeEndTick - this->skillRechargeStartTick;
      std::int64_t elapsed = timeGetTime() - this->skillRechargeStartTick;
      if (elapsed > total) {
        elapsed = total;
      }
      static_cast<UIRechargeGage*>(this->actorWindows[3])->SetValues(static_cast<int>(elapsed), static_cast<int>(total));
    }
  }

  if (this->actorWindows[4] != 0) {
    this->actorWindows[4]->Move(
      this->render.screenX - 70,
      static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - 17.0f - 17.0f)
    );
  }
}

// OFFSET: 0x00CA8D70
// FUNCTION: fn_20994
CGameActor::~CGameActor() {
  this->ReleaseAttachments();
}

// OFFSET: 0x00CAF260
// FUNCTION: fn_21079
void CGameActor::ReleaseAttachments() {
  if (this->homunAI && this->homunAI->state) {
    this->homunAI->Shutdown();
    delete this->homunAI;
    this->homunAI = nullptr;
  }

  if (this->merAI && this->merAI->state) {
    this->merAI->Shutdown();
    delete this->merAI;
    this->merAI = nullptr;
  }

  if (this->actorWindows[0]) {
    g_windowMgr.Schedule(this->actorWindows[0]);
    this->actorWindows[0] = 0;
  }

  if (this->actorWindows[1]) {
    g_windowMgr.Schedule(this->actorWindows[1]);
    this->actorWindows[1] = 0;
  }

  if (this->actorWindows[2]) {
    g_windowMgr.Schedule(this->actorWindows[2]);
    this->actorWindows[2] = 0;
  }

  if (this->actorWindows[3]) {
    g_windowMgr.Schedule(this->actorWindows[3]);
    this->actorWindows[3] = 0;
  }

  if (this->actorWindows[4]) {
    g_windowMgr.Schedule(this->actorWindows[4]);
    this->actorWindows[4] = 0;
  }

  if (this->hpGaugeWindow) {
    g_windowMgr.Schedule(this->hpGaugeWindow);
    this->hpGaugeWindow = nullptr;
  }

  for (std::list<CGameObject*>::iterator it = this->msgEffectList.begin(); it != this->msgEffectList.end(); ++it) {
    (*it)->SendMsg(nullptr, AM_MSGMASTER_DEAD, 0, 0, 0, 0, 0, 0);
  }
  this->msgEffectList.erase(this->msgEffectList.begin(), this->msgEffectList.end());

  if (g_session.GetSiegeMode() && this->sceneNameWindow) {
    g_modeMgr.GetGameMode()->RemoveNotificationWindow(this->sceneNameWindow);
    g_windowMgr.Schedule(this->sceneNameWindow);
    this->sceneNameWindow = nullptr;
  }

  if (this->actorTitleWindow) {
    g_windowMgr.Schedule(this->actorTitleWindow);
    this->actorTitleWindow = nullptr;
  }
}

// OFFSET: 0x00CB0220
// FUNCTION: fn_21092
void CGameActor::UpdateStateEffects() {
  if (g_updateTick > 0 && this->render.flagsResetPending == 1) {
    this->render.flags = 0;
    this->render.flagsResetPending = 0;
  }

  if (StateFlagsClear(this->stateFlags)) {
    this->effectLaunchCnt = 36000;
    return;
  }

  const std::uint64_t now = timeGetTime();
  if (IsSightActive(this->stateFlags) && this->effectLaunchCnt >= static_cast<unsigned>(EffectLifetime(EF_SIGHT))) {
    this->effectLaunchCnt = 0;
    CRagEffect* effect = this->LaunchEffect(EF_SIGHT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, static_cast<std::int64_t>((now >> 4) % 10 + 1), 0, 0);
    }
  }

  if (IsRuwachActive(this->stateFlags) && this->effectLaunchCnt >= static_cast<unsigned>(EffectLifetime(EF_RUWACH))) {
    this->effectLaunchCnt = 0;
    CRagEffect* effect = this->LaunchEffect(EF_RUWACH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, static_cast<std::int64_t>((now >> 4) % 10 + 1), 0, 0);
    }
  }

  ++this->effectLaunchCnt;
}

// OFFSET: 0x00CB03E0
// FUNCTION: fn_21093
void CGameActor::UpdateHpGauge() {
  if (this->hpGaugeWindow == nullptr) {
    return;
  }

  if (g_serviceOptions.Get(TT_MONSTERHP_ON_OFF) && this->hpGaugeWindow->displayMode != 0 &&
      !IsHiding(this->stateFlags) && !IsCloaking(this->stateFlags) && !IsInvisible(this->stateFlags) &&
      g_windowMgr.windowVisibilityState != WINDOW_VISIBILITY_HIDDEN) {
    this->hpGaugeWindow->Show(WINDOW_VISIBLE);
    if (this->render.state == ST_DEAD && this->hpGaugeWindow->current != 0) {
      this->hpGaugeWindow->SetValues(0, this->hpGaugeWindow->maximum);
    }
    const int y = static_cast<int>(static_cast<float>(ScaleByScreenHeight(12)) * this->render.distanceScale + static_cast<float>(this->render.screenY));
    this->hpGaugeWindow->Move(
      this->render.screenX - this->hpGaugeWindow->geometry.width / 2, y);
    this->hpGaugeWindow->Invalidate();
    return;
  }

  this->hpGaugeWindow->Show(WINDOW_HIDDEN);
}

// OFFSET: 0x00CB0A90
// FUNCTION: fn_21095
void CGameActor::ProcessMotionWithDist() {
  const int frames = static_cast<int>(this->render.action->FrameCount(this->render.previousAnimation));
  this->render.curMotion = static_cast<int>(this->dist * 0.37f * 4.0f / this->render.speed) % frames;
}

// OFFSET: 0x00CB18E0
// FUNCTION: fn_21098
bool CGameActor::UpdateFadeOut() {
  if (this->vanishTime > 0) {
    if (timeGetTime() > this->vanishTime) {
      return false;
    }

    const std::uint32_t remaining = (this->vanishTime - timeGetTime()) / 2;
    this->render.colorChannels.alpha = static_cast<unsigned char>(remaining > 0xFF ? 0xFF : remaining);
  }

  return true;
}

// OFFSET: 0x00CACFE0
// FUNCTION: fn_21050
int CGameActor::MountedJob(int job, std::uint32_t flags) {
  if (job == JT_RUNE_KNIGHT) {
    if (IsRidingGreenDragon(flags)) {
      return JT_RUNE_CHICKEN;
    }
    if (IsRidingBrownDragon(flags)) {
      return JT_RUNE_CHICKEN2;
    }
    if (IsRidingGrayDragon(flags)) {
      return JT_RUNE_CHICKEN3;
    }
    if (IsRidingBlueDragon(flags)) {
      return JT_RUNE_CHICKEN4;
    }
    if (IsRidingRedDragon(flags)) {
      return JT_RUNE_CHICKEN5;
    }
  } else if (job == JT_RUNE_KNIGHT_H) {
    if (IsRidingGreenDragon(flags)) {
      return JT_RUNE_CHICKEN_H;
    }
    if (IsRidingBrownDragon(flags)) {
      return JT_RUNE_CHICKEN2_H;
    }
    if (IsRidingGrayDragon(flags)) {
      return JT_RUNE_CHICKEN3_H;
    }
    if (IsRidingBlueDragon(flags)) {
      return JT_RUNE_CHICKEN4_H;
    }
    if (IsRidingRedDragon(flags)) {
      return JT_RUNE_CHICKEN5_H;
    }
  } else if (job == JT_RUNE_KNIGHT_B) {
    if (IsRidingGreenDragon(flags)) {
      return JT_RUNE_CHICKEN_B;
    }
  } else if (job == JT_RANGER) {
    if (IsRidingWarg(flags)) {
      return JT_WOLF_RANGER;
    }
  } else if (job == JT_RANGER_H) {
    if (IsRidingWarg(flags)) {
      return JT_WOLF_RANGER_H;
    }
  } else if (job == JT_RANGER_B) {
    if (IsRidingWarg(flags)) {
      return JT_WOLF_RANGER_B;
    }
  } else if (job == JT_MECHANIC) {
    if (IsRidingMadogear(flags)) {
      return JT_MADOGEAR;
    }
  } else if (job == JT_MECHANIC_H) {
    if (IsRidingMadogear(flags)) {
      return JT_MADOGEAR_H;
    }
  } else if (job == JT_MECHANIC_B) {
    if (IsRidingMadogear(flags)) {
      return JT_MADOGEAR_B;
    }
  } else if (job == JT_KNIGHT) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN;
    }
  } else if (job == JT_CRUSADER) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN2;
    }
  } else if (job == JT_KNIGHT_H) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN_H;
    }
  } else if (job == JT_KNIGHT_B) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN_B;
    }
  } else if (job == JT_CRUSADER_H) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN2_H;
    }
  } else if (job == JT_CRUSADER_B) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN2_B;
    }
  } else if (job == JT_ROYAL_GUARD) {
    if (IsRidingPeco(flags)) {
      return JT_ROYAL_CHICKEN;
    }
  } else if (job == JT_ROYAL_GUARD_H) {
    if (IsRidingPeco(flags)) {
      return JT_ROYAL_CHICKEN_H;
    }
  } else if (job == JT_ROYAL_GUARD_B) {
    if (IsRidingPeco(flags)) {
      return JT_ROYAL_CHICKEN_B;
    }
  } else if (job == JT_STAR) {
    if (IsStarUnion(flags)) {
      return JT_STAR2;
    }
  } else if (job == JT_STAR_B) {
    if (IsStarUnion(flags)) {
      return JT_STAR2_B;
    }
  } else if (job == JT_WINDHAWK) {
    if (IsRidingWarg(flags) == true) {
      return JT_WOLF_WINDHAWK;
    }
  } else if (job == JT_MEISTER) {
    if (IsRidingMadogear(flags) == true) {
      return JT_MEISTER_MADOGEAR;
    }
  } else if (job == JT_DRAGON_KNIGHT) {
    if (IsRidingGreenDragon(flags) == true) {
      return JT_DRAGON_KNIGHT_CHICKEN;
    }
  } else if (job == JT_IMPERIAL_GUARD) {
    if (IsRidingPeco(flags) == true) {
      return JT_IMPERIAL_GUARD_CHICKEN;
    }
  } else if (job == JT_SKY_EMPEROR) {
    if (IsStarUnion(flags)) {
      return JT_SKY_EMPEROR2;
    }
  }
  return job;
}

// OFFSET: 0x00CADB80
// FUNCTION: fn_46347
bool CGameActor::IsFalconAttackSkill(int skillId) {
  switch (skillId) {
  case HT_BLITZBEAT:
  case SN_FALCONASSAULT:
  case WH_HAWKRUSH:
  case WH_HAWKBOOMERANG:
  case WH_WILD_WALK:
    return true;
  }
  return false;
}

// OFFSET: 0x00CADBC0
// FUNCTION: fn_52438
int CGameActor::IsPetrifyAttackSkill(int skillId) {
  return skillId == NPC_PETRIFYATTACK;
}

// OFFSET: 0x00CADD40
// FUNCTION: fn_46348
bool CGameActor::IsWugAttackSkill(int skillId) {
  switch (skillId) {
  case RA_WUGSTRIKE:
  case RA_WUGBITE:
    return true;
  }
  return false;
}

// OFFSET: 0x00CAD420
// FUNCTION: fn_21051
CGameObject* CGameActor::GetEffectCounter(int effectId) {
  if (this->IsFalconAttackSkill(effectId)) {
    return this->statusEffects[0];
  }
  if (this->IsWugAttackSkill(effectId)) {
    return this->statusEffects[1];
  }
  return nullptr;
}

// OFFSET: 0x00CAD4B0
// FUNCTION: fn_21053
float CGameActor::GetNameOffset() {
  float scale = 1.0f;
  if (0 != (this->render.flags & 0x10)) {
    int index = this->render.shrinkPhase * 4 + 90;
    if (index > 270) {
      scale = 0.5f;
    } else {
      if (index < 90) {
        index = 90;
      }
      scale = (g_sinTable[index] + g_projectionDepthNumerator) * 0.25f + g_depthAverageHalf;
    }
  }

  switch (this->GetEffectiveJob(-1)) {
  case JT_CHICKEN:
  case JT_CHICKEN2:
  case JT_CHICKEN_H:
  case JT_CHICKEN2_H:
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
  case JT_WOLF_WINDHAWK:
  case JT_MEISTER_MADOGEAR:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    return scale * 6.0f;
  case JT_CHICKEN_B:
  case JT_CHICKEN2_B:
  case JT_RUNE_CHICKEN_B:
  case JT_ROYAL_CHICKEN_B:
  case JT_WOLF_RANGER_B:
  case JT_MADOGEAR_B:
    return scale * 4.0f;
  default:
    break;
  }

  if (!g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) && !g_session.IsNpcJob(this->GetEffectiveJob(-1)) &&
      this->render.accountId != g_session.m_aid) {
    return 0.0f;
  }

  if (g_session.IsBabyJob(this->GetEffectiveJob(-1))) {
    if (this->isRiding) {
      return g_effectIconRadius;
    }
    return -1.0f;
  }

  if (g_session.IsDoramJob(this->GetEffectiveJob(-1))) {
    if (this->isRiding) {
      return scale * -3.0f;
    }
    return scale * -2.0f;
  }

  if (!this->isRiding) {
    return 0.0f;
  }

  CPc* pc = dynamic_cast<CPc*>(this);
  if (!pc) {
    return scale * 6.0f;
  }

  switch (static_cast<unsigned int>(pc->appearanceJob)) {
  case JT_GUNSLINGER:
  case JT_REBELLION:
  case JT_NIGHT_WATCH:
    return 0.0f;
  case JT_NOVICE:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_SUPERNOVICE2:
  case JT_HYPER_NOVICE:
  case JT_DRUID:
  case JT_KARNOS:
  case JT_ALITEA:
    return scale + scale;
  default:
    return scale * 6.0f;
  }
}

// OFFSET: 0x00CAD780
// FUNCTION: fn_21054
float CGameActor::GetNameHeight() {
  switch (this->GetEffectiveJob(-1)) {
  case JT_CHICKEN:
  case JT_CHICKEN2:
  case JT_CHICKEN_H:
  case JT_CHICKEN2_H:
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
  case JT_WOLF_WINDHAWK:
  case JT_MEISTER_MADOGEAR:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    return 23.0f;
  case JT_CHICKEN_B:
  case JT_CHICKEN2_B:
  case JT_RUNE_CHICKEN_B:
  case JT_ROYAL_CHICKEN_B:
  case JT_WOLF_RANGER_B:
  case JT_MADOGEAR_B:
    return 19.0f;
  default:
    break;
  }

  if (!g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) && !g_session.IsNpcJob(this->GetEffectiveJob(-1)) &&
      this->render.accountId != g_session.m_aid) {
    return 18.0f;
  }

  if (g_session.IsDoramJob(this->GetEffectiveJob(-1)) || !this->isRiding) {
    return 18.0f;
  }

  CPc* pc = dynamic_cast<CPc*>(this);
  if (!pc) {
    return 23.0f;
  }

  switch (static_cast<unsigned int>(pc->appearanceJob)) {
  case JT_GUNSLINGER:
  case JT_REBELLION:
  case JT_NIGHT_WATCH:
    return 18.0f;
  case JT_NOVICE:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_SUPERNOVICE2:
  case JT_HYPER_NOVICE:
  case JT_DRUID:
  case JT_KARNOS:
  case JT_ALITEA:
    return 19.0f;
  default:
    return 23.0f;
  }
}

// OFFSET: 0x00CAD990
// FUNCTION: fn_21055
CSprRes* CRenderObject::GetSprite() {
  return this->render.sprite;
}

// OFFSET: 0x00CADAF0
// FUNCTION: fn_21058
int CGameActor::GetGaugeCurrent() {
  if (this->hpGaugeWindow == nullptr) {
    return -1;
  }
  return this->hpGaugeWindow->current;
}

// OFFSET: 0x00CADB10
// FUNCTION: fn_21059
int CGameActor::GetGaugeMaximum() {
  if (this->hpGaugeWindow == nullptr) {
    return -1;
  }
  return this->hpGaugeWindow->maximum;
}

// OFFSET: 0x00CADB30
// FUNCTION: fn_21060
void CGameActor::ResetTransformJobs() {
  for (int i = 0; i < 3; ++i) {
    this->transformJobs[i] = -1;
  }
  this->monsterTransformJob = -1;
  this->transformPriority = 0;
}

// OFFSET: 0x00CADC80
// FUNCTION: fn_46345
int CGameActor::IsBladeStopped() const {
  return this->isBladeStop != 0;
}

// OFFSET: 0x00CADCC0
// FUNCTION: fn_21066
bool CGameActor::HasPendingDamage() {
  return this->willBeAttackedList.size() > 0;
}

// OFFSET: 0x00CADCD0
// FUNCTION: fn_46346
bool CGameActor::IsInDeathState() const {
  return this->render.state == ST_DEAD || this->willBeDead == 1 || this->isTrickDead == 1;
}

// OFFSET: 0x00CADCF0
// FUNCTION: fn_21067
bool CGameActor::UpdateMaximumValue(std::int64_t value) {
  bool result = false;
  if (this->maximumValue < value) {
    result = true;
  }
  this->maximumValue = value;
  return result;
}

// OFFSET: 0x00CADD30
// FUNCTION: fn_21068
int CGameActor::IsPlayerClass(int job) {
  return g_session.IsPlayerJob(job);
}

// OFFSET: 0x00CAE1B0
// FUNCTION: fn_21072
void CGameActor::SetStackedEffect(int effectId, bool on) {
  if (on) {
    for (const int id : this->exclusiveEffects) {
      this->ApplyEffectState(id, false);
    }
    this->exclusiveEffects.insert(effectId);
    for (const int id : this->exclusiveEffects) {
      this->ApplyEffectState(id, true);
    }
  } else {
    this->exclusiveEffects.erase(effectId);
    this->ApplyEffectState(effectId, false);
  }
}

// OFFSET: 0x00CAE3B0
// FUNCTION: fn_21073
void CGameActor::CreateHallucinationPc(
  int job, int sex, int head, const vector3d* position, int alpha, int weapon, int shield, int bodyPalette
) {
  CPc* pc = new (std::nothrow) CPc;
  if (pc == nullptr) {
    return;
  }

  pc->sex = sex & 1;
  pc->SetActorJob(job);
  pc->SetSprHead(head);
  pc->SetImfFileName();
  pc->SetBodyPalette(weapon);
  pc->SetHeadPalette(shield);
  pc->SetBodyCostume(bodyPalette, 0);

  CHalluPC* hallu = new CHalluPC(pc);
  hallu->placement.position.x = position->x;
  hallu->placement.position.y = position->y;
  hallu->placement.position.z = position->z;
  SpriteColor& argb = hallu->render.colorChannels;
  if (alpha != -1) {
    argb.alpha = static_cast<unsigned char>(alpha);
  }
  argb.green = 0xFF;
  argb.red = 0xFF;
  argb.blue = 0xFF;

  CWorld* world = g_modeMgr.GetGameMode()->scene;
  world->objects.push_back(hallu);
  delete pc;
}

// OFFSET: 0x00AA20D0
// FUNCTION: fn_17210
bool CGameActor::HasActiveMercenaryAI() {
  return this->merAI && this->merAI->state;
}

// OFFSET: 0x00CAD970
// FUNCTION: fn_51989
const char* CRenderObject::GetSpriteName() {
  if (!this->render.sprite) {
    return nullptr;
  }

  return this->render.sprite->GetName();
}

// OFFSET: 0x00CC4C50
// FUNCTION: fn_51990
void CGameActor::ClearTetraBalls(int effectId) {
  switch (effectId) {
  case EF_TETRA_FIRE:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_FIRE, 0, 0, 0, 0, 0);
    break;
  case EF_TETRA_WATER:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_WATER, 0, 0, 0, 0, 0);
    break;
  case EF_TETRA_WIND:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_WIND, 0, 0, 0, 0, 0);
    break;
  case EF_TETRA_GROUND:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_GROUND, 0, 0, 0, 0, 0);
    break;
  }

  for (int i = 0; i < 5; ++i) {
    this->tetraBalls[i] = 0;
  }
  this->destinationCellX = 0;
}
