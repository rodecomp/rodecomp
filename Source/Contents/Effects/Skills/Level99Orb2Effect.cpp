#include "Contents/Effects/Skills/Level99Orb2Effect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Models/ModelAnimation.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"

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

// OFFSET: 0x00B6BE00
// FUNCTION: fn_19096
CLevel99Orb2Effect::CLevel99Orb2Effect() : CEffect(EF_LEVEL99_ORB2) {
}

// OFFSET: 0x00B6BEA0
// FUNCTION: fn_46246
// OFFSET: 0x00B6BF00
// FUNCTION: fn_19097
CLevel99Orb2Effect::~CLevel99Orb2Effect() {
}

// OFFSET: 0x00B6BF80
// FUNCTION: fn_19098
void CLevel99Orb2Effect::Close() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }
}

// OFFSET: 0x00B6BFB0
// FUNCTION: fn_19099
void CLevel99Orb2Effect::Open() {
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      CParticle* particle = CreateParticle(&this->positionVector, 13);
      if (particle) {
        particle->SetTexture("effect\\freezing_circle.bmp");
        particle->effectId = this->id;
        particle->columnIndex = column;
        particle->rowIndex = row;
        particle->groupIndex = 2;
        particle->speedParameter = 0.15f;
        particle->scale = 0.55f;
        particle->alpha = 0;

        EffectPoint offset;
        offset.y = static_cast<float>(Random(100));
        EffectPoint& target = this->offsets[row * 4 + column];
        target.x = offset.x;
        target.y = offset.y;
        target.z = offset.z;

        for (int i = 0; i < 4; ++i) {
          particle->animationValues[i] = static_cast<float>(Random(360));
        }

        this->particles.push_back(particle);
      }
    }
  }
}

// OFFSET: 0x00B6C0F0
// FUNCTION: fn_19100
bool CLevel99Orb2Effect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00B6C100
// FUNCTION: fn_19101
void CLevel99Orb2Effect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& position = (*it)->position;
    position = this->positionVector;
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
      const EffectPoint& offsetPosition = this->offsets[index];
      translation.MakeTranslate(offsetPosition.x, offsetPosition.y, offsetPosition.z);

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

// OFFSET: 0x00B6C540
// FUNCTION: fn_46247
void CLevel99Orb2Effect::UpdateParticle(CParticle* particle) {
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

// OFFSET: 0x00B6C920
// FUNCTION: fn_19102
void CLevel99Orb2Effect::Render() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    this->RenderParticle(particle);
  }
}

// OFFSET: 0x00B6C9A0
// FUNCTION: fn_46248
void CLevel99Orb2Effect::RenderParticle(CParticle* particle) {
  if (particle) {
    for (int pass = 0; pass < 2; ++pass) {
      particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
    }
  }
}
