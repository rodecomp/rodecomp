#include "Contents/CombatTypes.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Skills/ThrowEffects.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/World/World.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstring>

// OFFSET: 0x00B7CB10
// FUNCTION: fn_19227
CThrowItemEffect::CThrowItemEffect()
    : CEffect(EF_NONE), travelFrames(0), launchDelay(0), projectileCount(1), trailCount(4), heightDelta(0), arcHeight(0),
      trail{0.0f, 0.0f, 0.0f} {
}

// OFFSET: 0x00B7CBE0
// FUNCTION: fn_46327
CThrowItemEffect::~CThrowItemEffect() {
}

// OFFSET: 0x00B7CCC0
// FUNCTION: fn_19229
void CThrowItemEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B7D300
// FUNCTION: fn_46337
void CThrowItemEffect::InitEmptyBottleParticle(CParticle* particle) {
  this->effectLifetime = 300;
  this->arcHeight = 30.0f;
  this->InitTrajectory(particle);
  particle->SetTexture("유저인터페이스\\item\\빈병.bmp");
  particle->scale = 1.5f;
  particle->SetColor(135, 255, 135);
  particle->angle = 0.0f;
  particle->alpha = 255;
  particle->speedParameter = particle->animationParameter / 25.0f;
  particle->offset = vector3d{this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
  particle->destinationBlend = 6;
}

// OFFSET: 0x00B7D460
// FUNCTION: fn_46338
void CThrowItemEffect::InitOrbParticle(CParticle* particle) {
  this->effectLifetime = 200;
  particle->scale = 2.0f;
  particle->angle = 330.0f;
  particle->speedParameter = 1.5f;
  particle->alpha = 255;
  const vector3d offset = {this->positionVector.x, this->positionVector.y - 15.0f, this->positionVector.z};
  particle->offsetX = offset.x;
  particle->offsetY = offset.y;
  particle->offsetZ = offset.z;
}

// OFFSET: 0x00B7D600
// FUNCTION: fn_46339
void CThrowItemEffect::InitStoneParticle(CParticle* particle) {
  this->effectLifetime = 300;
  this->arcHeight = 10.0f;
  particle->SetTexture("유저인터페이스\\item\\돌.bmp");
  particle->scale = 1.0f;
  particle->SetColor(255, 255, 255);
  particle->angle = 0.0f;
  particle->speedParameter = 2.0f;
  particle->alpha = 255;
  particle->offset = vector3d{this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
  particle->destinationBlend = 6;
}

// OFFSET: 0x00B7D6A0
// FUNCTION: fn_50840
void CThrowItemEffect::InitKunaiParticle(CParticle* particle) {
  this->effectLifetime = 200;
  this->arcHeight = 1.0f;
  particle->SetTexture("유저인터페이스\\item\\쿠나이_독.bmp");
  particle->scale = 3.0f;
  particle->SetColor(255, 200, 255);
  particle->angle = 330.0f;
  particle->speedParameter = 1.5f;
  particle->alpha = 255;
  particle->offset = vector3d{this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
  particle->destinationBlend = 6;
  if (this->sourceActor == 0) {
    const vector3d source = {this->positionVector.x - 8.0f, this->positionVector.y, this->positionVector.z};
    this->sourcePositionVector = source;
  }
}

// OFFSET: 0x00B7D770
// FUNCTION: fn_50841
void CThrowItemEffect::InitCoinParticle(CParticle* particle) {
  this->effectLifetime = 200;
  this->arcHeight = 10.0f;
  particle->SetTexture("effect\\coin_a.bmp");
  particle->scale = 2.5f;
  particle->SetColor(255, 200, 0);
  particle->angle = 330.0f;
  particle->speedParameter = 2.0f;
  particle->alpha = 255;
  const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
  particle->offsetX = offset.x;
  particle->offsetY = offset.y;
  particle->offsetZ = offset.z;
  particle->destinationBlend = 6;
}

// OFFSET: 0x00B7CD00
// FUNCTION: fn_46333
short CThrowItemEffect::CalculateTrajectoryOffset(CParticle* particle) {
  short offset = 0;

  if (this->id == EF_THROW_HAPPOKUNAI) {
    offset = static_cast<short>(360 / this->projectileCount * particle->rowIndex);
  }

  return offset;
}

// OFFSET: 0x00B7CD30
// FUNCTION: fn_19230
void CThrowItemEffect::Open() {
  auto InitCoinParticle = [this](CParticle* particle) {
    this->effectLifetime = 200;
    this->arcHeight = 10.0f;
    particle->SetTexture("effect\\coin_a.bmp");
    particle->scale = 2.5f;
    particle->SetColor(255, 200, 0);
    particle->angle = 330.0f;
    particle->speedParameter = 2.0f;
    particle->alpha = 255;
    const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
    particle->offsetX = offset.x;
    particle->offsetY = offset.y;
    particle->offsetZ = offset.z;
    particle->destinationBlend = 6;
  };
  this->InitProjectileCount();

  for (int row = 0; row < this->projectileCount; ++row) {
    for (int column = 0; column < this->trailCount; ++column) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      particle->effectId = this->id;
      particle->columnIndex = column;
      particle->rowIndex = row;
      particle->groupIndex = 1;

      switch (this->id) {
      case EF_THROWITEM: {
        this->effectLifetime = 300;
        this->arcHeight = 30.0f;
        this->InitTrajectory(particle);
        particle->SetTexture("유저인터페이스\\item\\빈병.bmp");
        particle->scale = 1.5f;
        particle->SetColor(135, 255, 135);
        particle->angle = 0;
        particle->speedParameter = particle->animationParameter / 25.0f;
        particle->alpha = 255;
        const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
        particle->offsetX = offset.x;
        particle->offsetY = offset.y;
        particle->offsetZ = offset.z;
        particle->destinationBlend = 6;
        break;
      }
      case EF_THROWITEM2:
        particle->SetTexture("유저인터페이스\\item\\빈포션병.bmp");
        this->InitPotionParticle(particle, this->effectArgument == -1 ? 1 : this->effectArgument);
        break;
      case EF_THROWITEM3: {
        this->effectLifetime = 300;
        this->arcHeight = 10.0f;
        particle->SetTexture("유저인터페이스\\item\\돌.bmp");
        particle->scale = 1.0f;
        particle->SetColor(255, 255, 255);
        particle->angle = 0;
        particle->speedParameter = 2.0f;
        particle->alpha = 255;
        const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
        particle->offsetX = offset.x;
        particle->offsetY = offset.y;
        particle->offsetZ = offset.z;
        particle->destinationBlend = 6;
        break;
      }
      case EF_THROWITEM4:
        this->launchDelay = 5;
        particle->SetTexture("유저인터페이스\\item\\화염병.bmp");
        this->InitFlameParticle(particle);
        break;
      case EF_THROWITEM5:
        particle->SetTexture("유저인터페이스\\item\\버서크포션.bmp");
        this->InitPotionParticle(particle, this->effectArgument == -1 ? 1 : this->effectArgument);
        break;
      case EF_THROWITEM6:
        particle->SetTexture("유저인터페이스\\item\\베넘나이프.bmp");
        this->InitSpinParticle(particle);
        break;
      case EF_THROWITEM7:
        particle->SetTexture("유저인터페이스\\item\\수리검.bmp");
        this->InitSpinParticle(particle);
        break;
      case EF_THROWITEM8:
        particle->SetTexture("유저인터페이스\\item\\쿠나이_독.bmp");
        this->InitSpinParticle(particle);
        break;
      case EF_THROWITEM9:
        particle->SetTexture("유저인터페이스\\item\\풍마_열화.bmp");
        this->InitSpinParticle(particle);
        break;
      case EF_THROWITEM10:
        particle->SetTexture("effect\\coin_a.bmp");
        this->InitSpinParticle(particle);
        break;
      case EF_THROWITEM11:
        particle->SetTexture("유저인터페이스\\item\\폭탄버섯포자.bmp");
        this->InitPotionParticle(particle, this->effectArgument == -1 ? 1 : this->effectArgument);
        break;
      case EF_THROWITEM4_1:
        this->launchDelay = 10;
        particle->SetTexture("유저인터페이스\\item\\염산병.bmp");
        this->InitFlameParticle(particle);
        break;
      case EF_THROW_BAKURETSU:
        particle->SetTexture("유저인터페이스\\item\\쿠나이_화.bmp");
        this->InitSpinParticle(particle);
        particle->speedParameter = 1.0f;
      case EF_THROW_HAPPOKUNAI: {
        this->effectLifetime = 200;
        this->arcHeight = 1.0f;
        particle->SetTexture("유저인터페이스\\item\\쿠나이_독.bmp");
        particle->scale = 3.0f;
        particle->SetColor(255, 200, 255);
        particle->angle = 330.0f;
        particle->speedParameter = 1.5f;
        particle->alpha = 255;
        particle->offset = vector3d{this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
        particle->destinationBlend = 6;
        if (this->sourceActor == 0) {
          const vector3d source = {this->positionVector.x - 8.0f, this->positionVector.y, this->positionVector.z};
          this->sourcePositionVector.y = source.y;
          this->sourcePositionVector.z = source.z;
          this->sourcePositionVector.x = source.x;
        }
        break;
      }
      case EF_THROW_MULTIPLE_COIN:
        InitCoinParticle(particle);
        break;
      case EF_KAIHOU:
        if (CGameActor* owner = static_cast<CGameActor*>(FindRenderObject(this->actor))) {
          if (owner->charmType == CHARM_TYPE_WATER) {
            particle->SetTexture("effect\\WaterOrb.bmp");
            particle->scale = 1.0f;
          } else if (owner->charmType == CHARM_TYPE_LAND) {
            particle->SetTexture("effect\\StoneOrb.bmp");
          } else if (owner->charmType == CHARM_TYPE_FIRE) {
            particle->SetTexture("effect\\FireOrb.bmp");
          } else if (owner->charmType == CHARM_TYPE_WIND) {
            particle->SetTexture("effect\\LightningOrb.bmp");
          }

          this->effectLifetime = 200;
          particle->scale = 2.0f;
          particle->angle = 330.0f;
          particle->speedParameter = 1.5f;
          particle->alpha = 255;
          particle->offset = vector3d{this->positionVector.x, this->positionVector.y - 15.0f, this->positionVector.z};
        }
        break;
      }

      this->InitTrajectory(particle);
      this->particles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B7D930
// FUNCTION: fn_46328
void CThrowItemEffect::InitializeParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  auto InitCoinParticle = [this](CParticle* particle) {
    this->effectLifetime = 200;
    this->arcHeight = 10.0f;
    particle->SetTexture("effect\\coin_a.bmp");
    particle->scale = 2.5f;
    particle->SetColor(255, 200, 0);
    particle->angle = 330.0f;
    particle->speedParameter = 2.0f;
    particle->alpha = 255;
    const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
    particle->offsetX = offset.x;
    particle->offsetY = offset.y;
    particle->offsetZ = offset.z;
    particle->destinationBlend = 6;
  };

  switch (this->id) {
  case EF_THROWITEM: {
    this->effectLifetime = 300;
    this->arcHeight = 30.0f;
    this->InitTrajectory(particle);
    particle->SetTexture("유저인터페이스\\item\\빈병.bmp");
    particle->scale = 1.5f;
    float& spin = particle->angle;
    particle->SetColor(135, 255, 135);
    spin = 0.0f;
    particle->speedParameter = particle->animationParameter / 25.0f;
    particle->alpha = 255;
    particle->offset = vector3d{this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
    particle->destinationBlend = 6;
    break;
  }
  case EF_THROWITEM2:
    particle->SetTexture("유저인터페이스\\item\\빈포션병.bmp");
    this->InitPotionParticle(particle, this->effectArgument == -1 ? 1 : this->effectArgument);
    break;
  case EF_THROWITEM3:
    this->InitStoneParticle(particle);
    break;
  case EF_THROWITEM4:
    this->launchDelay = 5;
    particle->SetTexture("유저인터페이스\\item\\화염병.bmp");
    this->InitFlameParticle(particle);
    break;
  case EF_THROWITEM5:
    particle->SetTexture("유저인터페이스\\item\\버서크포션.bmp");
    this->InitPotionParticle(particle, this->effectArgument == -1 ? 1 : this->effectArgument);
    break;
  case EF_THROWITEM6:
    particle->SetTexture("유저인터페이스\\item\\베넘나이프.bmp");
    this->InitSpinParticle(particle);
    break;
  case EF_THROWITEM7:
    particle->SetTexture("유저인터페이스\\item\\수리검.bmp");
    this->InitSpinParticle(particle);
    break;
  case EF_THROWITEM8:
    particle->SetTexture("유저인터페이스\\item\\쿠나이_독.bmp");
    this->InitSpinParticle(particle);
    break;
  case EF_THROWITEM9:
    particle->SetTexture("유저인터페이스\\item\\풍마_열화.bmp");
    this->InitSpinParticle(particle);
    break;
  case EF_THROWITEM10:
    particle->SetTexture("effect\\coin_a.bmp");
    this->InitSpinParticle(particle);
    break;
  case EF_THROWITEM11:
    particle->SetTexture("유저인터페이스\\item\\폭탄버섯포자.bmp");
    this->InitPotionParticle(particle, this->effectArgument == -1 ? 1 : this->effectArgument);
    break;
  case EF_THROWITEM4_1:
    this->launchDelay = 10;
    particle->SetTexture("유저인터페이스\\item\\염산병.bmp");
    this->InitFlameParticle(particle);
    break;
  case EF_THROW_BAKURETSU:
    particle->SetTexture("유저인터페이스\\item\\쿠나이_화.bmp");
    this->InitSpinParticle(particle);
    particle->speedParameter = 1.0f;
  case EF_THROW_HAPPOKUNAI:
    this->InitKunaiParticle(particle);
    break;
  case EF_THROW_MULTIPLE_COIN:
    InitCoinParticle(particle);
    break;
  case EF_KAIHOU:
    if (CGameActor* owner = static_cast<CGameActor*>(FindRenderObject(this->actor))) {
      if (owner->charmType == CHARM_TYPE_WATER) {
        particle->SetTexture("effect\\WaterOrb.bmp");
        particle->scale = 1.0f;
      } else if (owner->charmType == CHARM_TYPE_LAND) {
        particle->SetTexture("effect\\StoneOrb.bmp");
      } else if (owner->charmType == CHARM_TYPE_FIRE) {
        particle->SetTexture("effect\\FireOrb.bmp");
      } else if (owner->charmType == CHARM_TYPE_WIND) {
        particle->SetTexture("effect\\LightningOrb.bmp");
      }

      this->effectLifetime = 200;
      particle->scale = 2.0f;
      particle->angle = 330.0f;
      particle->speedParameter = 1.5f;
      particle->alpha = 255;
      particle->offset = vector3d{this->positionVector.x, this->positionVector.y - 15.0f, this->positionVector.z};
    }
    break;
  }

  this->InitTrajectory(particle);
}

// OFFSET: 0x00B7D3B0
// FUNCTION: fn_19231
void CThrowItemEffect::InitFlameParticle(CParticle* particle) {
  this->effectLifetime = 300;
  this->arcHeight = 1.0f;
  this->InitTrajectory(particle);
  particle->scale = 1.5f;
  particle->SetColor(255, 255, 255);
  particle->angle = 0;
  particle->alpha = 255;
  particle->speedParameter = particle->animationParameter / 25.0f;
  const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
  particle->offsetX = offset.x;
  particle->offsetY = offset.y;
  particle->offsetZ = offset.z;
  particle->destinationBlend = 6;
}

// OFFSET: 0x00B7D4D0
// FUNCTION: fn_19232
void CThrowItemEffect::InitPotionParticle(CParticle* particle, int kind) {
  this->effectLifetime = 300;
  this->arcHeight = 30.0f;
  this->InitTrajectory(particle);
  particle->scale = 1.5f;
  particle->angle = 0;
  particle->alpha = 255;
  particle->speedParameter = particle->animationParameter / 25.0f;
  const vector3d offset = {this->positionVector.x, this->positionVector.y - 8.0f, this->positionVector.z};
  particle->offsetX = offset.x;
  particle->offsetY = offset.y;
  particle->offsetZ = offset.z;

  if (kind != 6) {
    particle->destinationBlend = 6;
  }

  if (kind == 1) {
    particle->SetColor(255, 135, 135);
  } else if (kind == 2) {
    particle->SetColor(255, 205, 135);
  } else if (kind == 3) {
    particle->SetColor(255, 255, 135);
  } else if (kind == 4) {
    particle->SetColor(255, 255, 255);
  } else if (kind == 5) {
    particle->SetColor(135, 135, 255);
  } else if (kind == 6) {
    particle->SetColor(255, 255, 255);
  }
}


// OFFSET: 0x00B7D8B0
// FUNCTION: fn_19234
void CThrowItemEffect::InitEvents() {
  switch (this->id) {
  case EF_THROWITEM7:
  case EF_THROWITEM8:
  case EF_THROWITEM9:
  case EF_THROWITEM10:
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\닌자_던지기.wav", 0, 0);
    break;
  case EF_THROWITEM:
    this->AddEvent(EFFECT_EVENT_SOUND, "_heal_effect.wav", 0, 0);
    break;
  case EF_THROWITEM11:
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\G스포어익스플로젼.wav", 0, 0);
    break;
  }
}

// OFFSET: 0x00B7DE60
// FUNCTION: fn_19235
bool CThrowItemEffect::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x00B7E2B0
// FUNCTION: fn_49192
void CThrowItemEffect::UpdateParticle(CParticle* target) {
  if (target != nullptr && this->launchDelay <= this->frame) {
    float& angle = target->speedParameter;
    float& rotation = target->angle;
    float& offsetX = target->offsetX;
    float& offsetY = target->offsetY;
    float& offsetZ = target->offsetZ;

    if (target->columnIndex == 0) {
      rotation = static_cast<float>(static_cast<int>(rotation + 45.0f) % 360);
    } else {
      this->trailAlpha -= target->columnIndex != 1 ? 25 : 150;
      target->alpha = this->trailAlpha;
      target->offset = this->trail;
      rotation = this->trailRotation;
    }

    const float progress = static_cast<float>(this->frame) / static_cast<float>(this->travelFrames);
    float height = 0.0f;

    if (progress > 1.05f) {
      target->alpha = std::ranges::max(target->alpha - 20, 0);
    } else {
      const float radius = angle / target->animationParameter;
      const int index = target->phaseParameter;
      const vector3d delta{angle * g_cosTable[index], radius * this->heightDelta, angle * g_sinTable[index]};
      const vector3d moved{delta.x + offsetX, delta.y + offsetY, delta.z + offsetZ};
      target->offset = moved;
      height = g_sinTable[-static_cast<int>(progress * -180.0f)] * this->arcHeight;
    }

    this->trail = target->offset;
    this->trailRotation = rotation;
    this->trailAlpha = target->alpha;

    if (target->alpha > 0) {
      matrix view;
      view.Identity();
      view.MakeXRotation(g_modeMgr.GetGameMode()->camera->camera.pitch / 180.0f * 3.141592f);
      view.AppendYRotation(rotation / 180.0f * 3.141592f);

      matrix scale;
      scale.Identity();
      scale.SetScale(target->scale, target->scale, 1.0f);

      matrix translate;
      translate.Identity();
      vector3d offset = target->offset;
      offset.y -= height;
      translate.MakeTranslate(offset.x, offset.y, offset.z);

      matrix rotationMatrix;
      rotationMatrix.Compose(scale, view);

      matrix transform;
      transform.Compose(rotationMatrix, translate);
      target->transform = transform;

      if (this->id == EF_THROW_HAPPOKUNAI && target->rowIndex == 0 && target->columnIndex == 0) {
        CRenderObject* object = FindRenderObject(this->actor);

        if (object != nullptr) {
          object->render.angle = static_cast<float>(static_cast<int>(object->render.angle + 45.0f) % 360);
        }
      }
    }
  }
}

// OFFSET: 0x00B7DE70
// FUNCTION: fn_19236
void CThrowItemEffect::OnProcess() {
  for (auto particle = this->particles.begin(); particle != this->particles.end(); ++particle) {
    CParticle* target = *particle;
    (*particle)->position = this->positionVector;

    if (target != nullptr && this->launchDelay <= this->frame) {
      float& angle = target->speedParameter;
      float& rotation = target->angle;
      float& offsetX = target->offsetX;
      float& offsetY = target->offsetY;
      float& offsetZ = target->offsetZ;

      if (target->columnIndex == 0) {
        rotation = static_cast<float>(static_cast<int>(rotation + 45.0f) % 360);
      } else {
        this->trailAlpha -= target->columnIndex != 1 ? 25 : 150;
        target->alpha = this->trailAlpha;
        target->offset = this->trail;
        rotation = this->trailRotation;
      }

      const float progress = static_cast<float>(this->frame) / static_cast<float>(this->travelFrames);
      float height = 0.0f;

      if (progress > 1.05f) {
        target->alpha = std::ranges::max(target->alpha - 20, 0);
      } else {
        const float radius = angle / target->animationParameter;
        const int index = target->phaseParameter;
        const vector3d delta{angle * g_cosTable[index], radius * this->heightDelta, angle * g_sinTable[index]};
        const vector3d moved{delta.x + offsetX, delta.y + offsetY, delta.z + offsetZ};
        target->offset = moved;
        height = g_sinTable[-static_cast<int>(progress * -180.0f)] * this->arcHeight;
      }

      this->trail = target->offset;
      this->trailRotation = rotation;
      this->trailAlpha = target->alpha;

      if (target->alpha > 0) {
        matrix view;
        view.Identity();
        view.MakeXRotation(g_modeMgr.GetGameMode()->camera->camera.pitch / 180.0f * 3.141592f);
        view.AppendYRotation(rotation / 180.0f * 3.141592f);

        matrix scale;
        scale.Identity();
        scale.SetScale(target->scale, target->scale, 1.0f);

        matrix translate;
        translate.Identity();
        vector3d offset = target->offset;
        offset.y -= height;
        translate.MakeTranslate(offset.x, offset.y, offset.z);

        matrix rotationMatrix;
        rotationMatrix.Compose(scale, view);

        matrix transform;
        transform.Compose(rotationMatrix, translate);
        target->transform = transform;

        this->RotateOwner(target);
      }
    }

    ++target->elapsedFrames;
  }
}

// OFFSET: 0x00B7E660
// FUNCTION: fn_19237
void CThrowItemEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    if (*it) {
      (*it)->Render(true, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
    }
  }
}

// OFFSET: 0x00B7E6C0
// FUNCTION: fn_52272
void CThrowItemEffect::RenderParticle(CParticle* particle) {
  if (particle) {
    particle->Render(true, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x00B7E700
// FUNCTION: fn_19238
void CThrowItemEffect::InitTrajectory(CParticle* particle) {
  const float deltaX = this->sourcePositionVector.x - this->positionVector.x;
  const float deltaZ = this->sourcePositionVector.z - this->positionVector.z;
  this->heightDelta = this->sourcePositionVector.y - this->positionVector.y;

  const unsigned short heading = static_cast<unsigned short>(DirectionAngle(deltaX, deltaZ));
  int offset = 0;
  if (this->id == EF_THROW_HAPPOKUNAI) {
    offset = static_cast<unsigned short>(360 / this->projectileCount * particle->rowIndex);
  }

  particle->phaseParameter = static_cast<short>(heading + offset) % 360;

  const float distance = SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
  particle->animationParameter = distance;

  for (int step = 0; step < 100; ++step) {
    if (static_cast<float>(step) * particle->speedParameter > distance) {
      this->travelFrames = step;
      return;
    }
  }
}

// OFFSET: 0x00B7E800
// FUNCTION: fn_52027
void CThrowItemEffect::RotateOwner(CParticle* particle) {
  if (this->id == EF_THROW_HAPPOKUNAI && particle->rowIndex == 0 && particle->columnIndex == 0) {
    CRenderObject* object = FindRenderObject(this->actor);

    if (object != nullptr) {
      object->render.angle = static_cast<float>(static_cast<int>(object->render.angle + 45.0f) % 360);
    }
  }
}

// OFFSET: 0x00B7E860
// FUNCTION: fn_52033
void CThrowItemEffect::InitProjectileCount() {
  switch (this->id) {
  case EF_THROW_HAPPOKUNAI:
    this->projectileCount = 8;
    break;
  case EF_THROW_MULTIPLE_COIN:
    this->projectileCount = 10;
    break;
  case EF_KAIHOU:
    if (CGameActor* owner = static_cast<CGameActor*>(FindRenderObject(this->actor))) {
      this->projectileCount = owner->charmCount;
      this->trailCount = 1;
    }
    break;
  }
}

// OFFSET: 0x00B7E8C0
// FUNCTION: fn_52353
CVolcanoEffect::CVolcanoEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00B7E960
// FUNCTION: fn_52716
CVolcanoEffect::~CVolcanoEffect() {
}

// INLINED
static void StartRing(CParticle* particle, float speed, int phase, int angle, int row) {
  particle->alpha = 1;
  particle->angleParameter = 360;
  particle->speedParameter = speed;
  particle->phaseParameter = phase;
  particle->animationParameter = 0.0f;
  particle->angle = static_cast<float>(angle);
  particle->scale = static_cast<float>(row) + 1.0f;
}

// OFFSET: 0x00B7EA40
// FUNCTION: fn_19240
void CVolcanoEffect::AddRings() {
  for (int row = 0; row < 4; ++row) {
    for (int segment = 0; segment <= 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      particle->effectId = this->id;
      particle->columnIndex = segment;
      particle->rowIndex = row;
      particle->groupIndex = 1;

      switch (this->id) {
      case EF_GANBANTEIN:
        particle->speedParameter = 15.0f;
        particle->phaseParameter = 70;
        particle->animationParameter = 0.0f;
        particle->angleParameter = 360;
        particle->alpha = 1;
        particle->angle = static_cast<float>(particle->rowIndex * 90);
        particle->scale = static_cast<float>(row) + 1.0f;
        break;
      case EF_VOLCANO:
      case EF_DELUGE:
      case EF_VIOLENTGALE:
      case EF_LANDPROTECTOR:
      case EF_GUMGANG2:
      case EF_GUMGANG3:
      case EF_GUMGANG4:
      case EF_GUMGANG6:
      case EF_GUMGANG7:
      case EF_GUMGANG8:
      case EF_GUMGANG9:
        particle->speedParameter = 25.0f;
        particle->phaseParameter = 80;
        particle->animationParameter = 0.0f;
        particle->angleParameter = 360;
        particle->alpha = 1;
        particle->angle = static_cast<float>(row * 90);
        particle->scale = static_cast<float>(row) + 1.0f;
        break;
      case EF_GUMGANG5: {
        StartRing(particle, 25.0f, 80, particle->rowIndex * 90, row);
        particle->SetColor(0, 0, 255);
        break;
      }
      }

      this->SetRingTexture(particle, this->id);

      particle->InitParticleQuad(particle->vertices);
      this->particles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B7EE80
// FUNCTION: fn_19241
void CVolcanoEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B7EEC0
// FUNCTION: fn_19242
void CVolcanoEffect::Open() {
  switch (this->id) {
  case EF_GANBANTEIN:
  case EF_VOLCANO:
  case EF_DELUGE:
  case EF_VIOLENTGALE:
  case EF_LANDPROTECTOR:
  case EF_GUMGANG2:
  case EF_GUMGANG3:
  case EF_GUMGANG4:
  case EF_GUMGANG5:
  case EF_GUMGANG6:
  case EF_GUMGANG7:
  case EF_GUMGANG8:
  case EF_GUMGANG9:
    this->AddRings();
    break;
  }
}

// OFFSET: 0x00B7F190
// FUNCTION: fn_19243
bool CVolcanoEffect::IsAlive() {
  for (auto particle = this->particles.begin(); particle != this->particles.end(); ++particle) {
    if ((*particle)->alpha > 0) {
      return true;
    }
  }

  return false;
}

// INLINED
static float Grow(float step, float scale) {
  return scale + step;
}

// OFFSET: 0x00B7F1C0
// FUNCTION: fn_19244
void CVolcanoEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition = this->positionVector;

{
  if (particle) {
    particle->scale = Grow(this->id == EF_GUMGANG2 ? 0.1f : 0.3f, particle->scale);

    int tilt = particle->phaseParameter - 1;
    if (this->id == EF_GUMGANG2) {
      tilt = tilt < 30 ? 30 : tilt;
    } else {
      tilt = tilt < 40 ? 40 : tilt;
    }
    particle->phaseParameter = tilt;

    particle->angle = static_cast<float>(static_cast<int>(particle->angle) + (this->id != EF_GUMGANG2) * 2 + 3);

{
  int fadeIn;
  int fadeOut;
  switch (this->id) {
  case EF_GANBANTEIN:
    fadeIn = 20;
    fadeOut = 8;
    break;
  case EF_VOLCANO:
  case EF_DELUGE:
  case EF_VIOLENTGALE:
  case EF_LANDPROTECTOR:
  case EF_GUMGANG2:
    fadeIn = 20;
    fadeOut = 2;
    break;
  case EF_GUMGANG3:
  case EF_GUMGANG4:
    fadeIn = 10;
    fadeOut = 2;
    break;
  case EF_GUMGANG5:
  case EF_GUMGANG6:
  case EF_GUMGANG7:
  case EF_GUMGANG8:
  case EF_GUMGANG9:
    fadeIn = 20;
    fadeOut = 5;
    break;
  }

  int alpha = particle->alpha;
  if (particle->elapsedFrames > 10) {
    alpha = std::max(0, alpha - fadeOut);
  } else {
    alpha += fadeIn;
  }
  particle->alpha = alpha;
}
{
  const int index = particle->columnIndex;
  const float radius = g_sinTable[index * 9] * particle->speedParameter;
  const float baseAngle = particle->angle;
  const int angle = static_cast<int>(static_cast<int>(particle->angleParameter / 20.0f) * index + baseAngle) % 360;
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float offsetX = radius * g_cosTable[particle->phaseParameter] * cosine;
  const float height = radius * g_sinTable[particle->phaseParameter];
  const float offsetZ = radius * g_cosTable[particle->phaseParameter] * sine;

  EffectPoint points[2];
  const float scale = particle->scale;
  points[0].x = scale * cosine;
  points[0].y = 0.0f;
  points[0].z = scale * sine;
  points[1].x = points[0].x;
  points[1].x += offsetX;
  points[1].y = 0.0f - height;
  points[1].z = points[0].z + offsetZ;
  auto& vertices = particle->vertices;
  vertices[1].x = points[1].x;
  vertices[1].y = points[1].y;
  vertices[1].z = points[1].z;
  vertices[3].x = points[0].x;
  vertices[3].y = points[0].y;
  vertices[3].z = points[0].z;
  EffectPoint* last = this->lastPoints;
  if (index != 0) {
    for (int i = 0; i < 2; ++i) {
      const EffectPoint& previous = last[1 - i];
      vertices[i * 2].x = previous.x;
      vertices[i * 2].y = previous.y;
      vertices[i * 2].z = previous.z;
    }
  }

  for (int i = 0; i < 2; ++i) {
    last[i].x = points[i].x;
    last[i].y = points[i].y;
    last[i].z = points[i].z;
  }
}
  }
}

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B7F090
// FUNCTION: fn_50842
void CVolcanoEffect::SetRingTexture(CParticle* particle, int id) {
  switch (id) {
  case EF_GANBANTEIN:
  case EF_LANDPROTECTOR:
  case EF_GUMGANG6:
    particle->SetTexture("effect\\ring_white.tga");
    break;
  case EF_VOLCANO:
  case EF_GUMGANG7:
    particle->SetTexture("effect\\ring_red.tga");
    break;
  case EF_DELUGE:
  case EF_GUMGANG5:
    particle->SetTexture("effect\\ring_blue.tga");
    break;
  case EF_VIOLENTGALE:
    particle->SetTexture("effect\\magic_green.tga");
    break;
  case EF_GUMGANG2:
  case EF_GUMGANG3:
  case EF_GUMGANG8:
    particle->SetTexture("effect\\ring_yellow.tga");
    break;
  case EF_GUMGANG4:
    particle->SetTexture("effect\\ring_purple.tga");
    break;
  case EF_GUMGANG9:
    particle->SetTexture("effect\\ring_brown.tga");
    break;
  }
}

// OFFSET: 0x00B7F860
// FUNCTION: fn_50843
void CVolcanoEffect::RenderParticle(CParticle* particle) {
  if (!particle || particle->columnIndex <= 0) {
    return;
  }

  particle->destinationBlend = 6;

  const int segment = particle->columnIndex;
  ParticleQuad quad;
  quad.billboard = false;
  quad.unused = false;
  quad.depth = true;
  quad.top = 0.0f;
  quad.bottom = 1.0f;
  quad.left = static_cast<float>(segment - 1) / 21.0f;
  quad.right = static_cast<float>(segment) / 21.0f;
  particle->Render(quad);
}

// OFFSET: 0x00B7F8F0
// FUNCTION: fn_51869
void CVolcanoEffect::UpdateAlpha(CParticle* particle, int id) {
  int fadeIn;
  int fadeOut;
  switch (id) {
  case EF_GANBANTEIN:
    fadeIn = 20;
    fadeOut = 8;
    break;
  case EF_VOLCANO:
  case EF_DELUGE:
  case EF_VIOLENTGALE:
  case EF_LANDPROTECTOR:
  case EF_GUMGANG2:
    fadeIn = 20;
    fadeOut = 2;
    break;
  case EF_GUMGANG3:
  case EF_GUMGANG4:
    fadeIn = 10;
    fadeOut = 2;
    break;
  case EF_GUMGANG5:
  case EF_GUMGANG6:
  case EF_GUMGANG7:
  case EF_GUMGANG8:
  case EF_GUMGANG9:
    fadeIn = 20;
    fadeOut = 5;
    break;
  }

  int alpha = particle->alpha;
  if (particle->elapsedFrames > 10) {
    alpha = std::max(0, alpha - fadeOut);
  } else {
    alpha += fadeIn;
  }
  particle->alpha = alpha;
}

// OFFSET: 0x00B7ECE0
// FUNCTION: fn_52405
void CVolcanoEffect::UpdateRingVertices(CParticle* particle) {
  const int index = particle->columnIndex;
  const float radius = g_sinTable[index * 9] * particle->speedParameter;
  const float baseAngle = particle->angle;
  const int angle = static_cast<int>(static_cast<int>(particle->angleParameter / 20.0f) * index + baseAngle) % 360;
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float offsetX = radius * g_cosTable[particle->phaseParameter] * cosine;
  const float height = radius * g_sinTable[particle->phaseParameter];
  const float offsetZ = radius * g_cosTable[particle->phaseParameter] * sine;

  EffectPoint points[2];
  const float scale = particle->scale;
  points[0].x = scale * cosine;
  points[0].y = 0.0f;
  points[0].z = scale * sine;
  points[1].x = points[0].x;
  points[1].x += offsetX;
  points[1].y = 0.0f - height;
  points[1].z = points[0].z + offsetZ;
  auto& vertices = particle->vertices;
  vertices[1].x = points[1].x;
  vertices[1].y = points[1].y;
  vertices[1].z = points[1].z;
  vertices[3].x = points[0].x;
  vertices[3].y = points[0].y;
  vertices[3].z = points[0].z;
  EffectPoint* last = this->lastPoints;
  if (index != 0) {
    for (int i = 0; i < 2; ++i) {
      const EffectPoint& previous = last[1 - i];
      vertices[i * 2].x = previous.x;
      vertices[i * 2].y = previous.y;
      vertices[i * 2].z = previous.z;
    }
  }

  for (int i = 0; i < 2; ++i) {
    last[i].x = points[i].x;
    last[i].y = points[i].y;
    last[i].z = points[i].z;
  }
}

// OFFSET: 0x00B7F4F0
// FUNCTION: fn_52406
void CVolcanoEffect::UpdateRing(CParticle* particle) {
  if (particle) {
    particle->scale = Grow(this->id == EF_GUMGANG2 ? 0.1f : 0.3f, particle->scale);

    int tilt = particle->phaseParameter - 1;
    if (this->id == EF_GUMGANG2) {
      tilt = tilt < 30 ? 30 : tilt;
    } else {
      tilt = tilt < 40 ? 40 : tilt;
    }
    particle->phaseParameter = tilt;

    particle->angle = static_cast<float>(static_cast<int>(particle->angle) + (this->id != EF_GUMGANG2) * 2 + 3);

{
  int fadeIn;
  int fadeOut;
  switch (this->id) {
  case EF_GANBANTEIN:
    fadeIn = 20;
    fadeOut = 8;
    break;
  case EF_VOLCANO:
  case EF_DELUGE:
  case EF_VIOLENTGALE:
  case EF_LANDPROTECTOR:
  case EF_GUMGANG2:
    fadeIn = 20;
    fadeOut = 2;
    break;
  case EF_GUMGANG3:
  case EF_GUMGANG4:
    fadeIn = 10;
    fadeOut = 2;
    break;
  case EF_GUMGANG5:
  case EF_GUMGANG6:
  case EF_GUMGANG7:
  case EF_GUMGANG8:
  case EF_GUMGANG9:
    fadeIn = 20;
    fadeOut = 5;
    break;
  }

  int alpha = particle->alpha;
  if (particle->elapsedFrames > 10) {
    alpha = std::max(0, alpha - fadeOut);
  } else {
    alpha += fadeIn;
  }
  particle->alpha = alpha;
}
{
  const int index = particle->columnIndex;
  const float radius = g_sinTable[index * 9] * particle->speedParameter;
  const float baseAngle = particle->angle;
  const int angle = static_cast<int>(static_cast<int>(particle->angleParameter / 20.0f) * index + baseAngle) % 360;
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float offsetX = radius * g_cosTable[particle->phaseParameter] * cosine;
  const float height = radius * g_sinTable[particle->phaseParameter];
  const float offsetZ = radius * g_cosTable[particle->phaseParameter] * sine;

  EffectPoint points[2];
  const float scale = particle->scale;
  points[0].x = scale * cosine;
  points[0].y = 0.0f;
  points[0].z = scale * sine;
  points[1].x = points[0].x;
  points[1].x += offsetX;
  points[1].y = 0.0f - height;
  points[1].z = points[0].z + offsetZ;
  auto& vertices = particle->vertices;
  vertices[1].x = points[1].x;
  vertices[1].y = points[1].y;
  vertices[1].z = points[1].z;
  vertices[3].x = points[0].x;
  vertices[3].y = points[0].y;
  vertices[3].z = points[0].z;
  EffectPoint* last = this->lastPoints;
  if (index != 0) {
    for (int i = 0; i < 2; ++i) {
      const EffectPoint& previous = last[1 - i];
      vertices[i * 2].x = previous.x;
      vertices[i * 2].y = previous.y;
      vertices[i * 2].z = previous.z;
    }
  }

  for (int i = 0; i < 2; ++i) {
    last[i].x = points[i].x;
    last[i].y = points[i].y;
    last[i].z = points[i].z;
  }
}
  }
}

// OFFSET: 0x00B7F7B0
// FUNCTION: fn_19245
void CVolcanoEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}
