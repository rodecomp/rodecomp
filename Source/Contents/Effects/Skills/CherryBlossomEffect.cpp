#include "Contents/Effects/Skills/CherryBlossomEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace {
  // INLINED
  int Random(int range) {
    if (range == 0) {
      return 0;
    }

    const int value = rand() % range;
    return value >= 0 ? value : 0;
  }
}

// OFFSET: 0x00B439D0
// FUNCTION: fn_18882
CCherryBlossomEffect::CCherryBlossomEffect() : CEffect(EF_CHERRYBLOSSOM) {
}

// OFFSET: 0x00B43A70
// FUNCTION: fn_46010
CCherryBlossomEffect::~CCherryBlossomEffect() {
}

// OFFSET: 0x00B43B50
// FUNCTION: fn_18884
void CCherryBlossomEffect::Close() {
  for (std::vector<CParticle*>::iterator it = this->petals.begin(); it != this->petals.end(); ++it) {
    FreeParticle(*it);
  }

  this->petals.clear();
}

// OFFSET: 0x00B43B90
// FUNCTION: fn_18885
void CCherryBlossomEffect::Open() {
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (particle) {
        particle->SetTexture("effect\\cherry_circle.bmp");
        particle->effectId = this->id;
        particle->columnIndex = column;
        particle->rowIndex = row;
        particle->groupIndex = 2;
        particle->speedParameter = 0.15f;
        particle->scale = 0.55f;
        particle->alpha = 0;

        EffectPoint offset;
        offset.x = 0.0f;
        offset.y = static_cast<float>(Random(100));
        offset.z = 0.0f;
        EffectPoint& target = this->offsets[row * 4 + column];
        target.x = offset.x;
        target.y = offset.y;
        target.z = offset.z;

        for (int i = 0; i < 4; ++i) {
          particle->animationValues[i] = static_cast<float>(Random(360));
        }

        this->petals.push_back(particle);
      }
    }
  }
}

// OFFSET: 0x00B44120
// FUNCTION: fn_46280
void CCherryBlossomEffect::UpdatePetal(CParticle* particle) {
  if (particle) {
    const int index = particle->columnIndex + particle->rowIndex * 4;
    const float speed = particle->speedParameter;
    if (this->offsets[index].y < 0.0f) {
      if (this->offsets[index].y < -30.0f) {
        EffectPoint offset;
        offset.x = 0.0f;
        offset.y = static_cast<float>(Random(100));
        offset.z = 0.0f;
        EffectPoint& target = this->offsets[index];
        target.x = offset.x;
        target.y = offset.y;
        target.z = offset.z;

        for (int i = 0; i < 4; ++i) {
          particle->animationValues[i] = static_cast<float>(Random(360));
        }

        particle->alpha = 0;
      } else {
        for (int i = 0; i < 2; ++i) {
          const int current = static_cast<int>(particle->animationValues[i]);
          const int delta = static_cast<int>(particle->animationValues[i + 2]) - current;
          particle->animationValues[i] = static_cast<float>(current + (delta > 0 ? 3 : -2));
          if (std::abs(delta) < 3) {
            int target;
            if (delta > 0) {
              target = Random(current);
            } else {
              target = 359 - Random(current);
            }
            particle->animationValues[i + 2] = static_cast<float>(target);
          }
        }

        this->offsets[index].x += speed * g_sinTable[static_cast<int>(particle->animationValues[0])];
        this->offsets[index].z += speed * g_sinTable[static_cast<int>(particle->animationValues[1])];
        if (this->offsets[index].y < -20.0f) {
          const int alpha = particle->alpha - 4;
          particle->alpha = alpha >= 0 ? alpha : 0;
        } else if (particle->alpha != 255) {
          particle->alpha = 255;
        }
      }
    }

    this->offsets[index].y -= speed;

    matrix rotation;
    rotation.Identity();
    rotation.MakeXRotation(3.141592f);
    rotation.AppendXRotation(g_modeMgr.GetGameMode()->camera->camera.pitch / 180.0f * 3.141592f);

    matrix translation;
    translation.Identity();
    const EffectPoint& position = this->offsets[index];
    translation.MakeTranslate(position.x, position.y, position.z);

    matrix scale;
    scale.Identity();
    scale.SetScale(particle->scale, particle->scale, 1.0f);

    matrix scaled;
    scaled.Compose(scale, rotation);
    matrix result;
    result.Compose(scaled, translation);
    particle->transform = result;
  }
}

// OFFSET: 0x00B43CE0
// FUNCTION: fn_18887
void CCherryBlossomEffect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->petals.begin(); it != this->petals.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition = this->positionVector;
  if (particle) {
    const int index = particle->columnIndex + particle->rowIndex * 4;
    const float speed = particle->speedParameter;
    if (this->offsets[index].y < 0.0f) {
      if (this->offsets[index].y < -30.0f) {
        EffectPoint offset;
        offset.x = 0.0f;
        offset.y = static_cast<float>(Random(100));
        offset.z = 0.0f;
        EffectPoint& target = this->offsets[index];
        target.x = offset.x;
        target.y = offset.y;
        target.z = offset.z;

        for (int i = 0; i < 4; ++i) {
          particle->animationValues[i] = static_cast<float>(Random(360));
        }

        particle->alpha = 0;
      } else {
        for (int i = 0; i < 2; ++i) {
          const int current = static_cast<int>(particle->animationValues[i]);
          const int delta = static_cast<int>(particle->animationValues[i + 2]) - current;
          particle->animationValues[i] = static_cast<float>(current + (delta > 0 ? 3 : -2));
          if (std::abs(delta) < 3) {
            int target;
            if (delta > 0) {
              target = Random(current);
            } else {
              target = 359 - Random(current);
            }
            particle->animationValues[i + 2] = static_cast<float>(target);
          }
        }

        this->offsets[index].x += speed * g_sinTable[static_cast<int>(particle->animationValues[0])];
        this->offsets[index].z += speed * g_sinTable[static_cast<int>(particle->animationValues[1])];
        if (this->offsets[index].y < -20.0f) {
          const int alpha = particle->alpha - 4;
          particle->alpha = alpha >= 0 ? alpha : 0;
        } else if (particle->alpha != 255) {
          particle->alpha = 255;
        }
      }
    }

    this->offsets[index].y -= speed;

    matrix rotation;
    rotation.Identity();
    rotation.MakeXRotation(3.141592f);
    rotation.AppendXRotation(g_modeMgr.GetGameMode()->camera->camera.pitch / 180.0f * 3.141592f);

    matrix translation;
    translation.Identity();
    const EffectPoint& position = this->offsets[index];
    translation.MakeTranslate(position.x, position.y, position.z);

    matrix scale;
    scale.Identity();
    scale.SetScale(particle->scale, particle->scale, 1.0f);

    matrix scaled;
    scaled.Compose(scale, rotation);
    matrix result;
    result.Compose(scaled, translation);
    particle->transform = result;
  }

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B44580
// FUNCTION: fn_45966
void CCherryBlossomEffect::RenderPetal(CParticle* particle) {
  if (!particle) {
    return;
  }

  for (int i = 0; i < 2; ++i) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x00B44500
// FUNCTION: fn_18888
void CCherryBlossomEffect::Render() {
  for (std::vector<CParticle*>::iterator it = this->petals.begin(); it != this->petals.end(); ++it) {
    this->RenderPetal(*it);
  }
}
