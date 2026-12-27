#include "Contents/Effects/Skills/Level150Effect.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {
// INLINED
void BuildBubbleSegmentInlined(CLevel150Effect* self, CParticle* particle) {
  if (!particle) {
    return;
  }

  const int index = particle->columnIndex;
  const float radius = particle->speedParameter * g_sinTable[index * 9] * 0.15f + particle->speedParameter;
  const int direction = static_cast<int>(static_cast<int>(particle->angleParameter / 20.0f) * index + particle->angle) % 360;
  const int tilt = particle->phaseParameter;
  const float cosine = g_cosTable[direction];
  const float sine = g_sinTable[direction];
  const float spread = radius * g_cosTable[tilt];
  const float height = radius * g_sinTable[tilt];
  const float offsetX = spread * cosine;
  const float offsetZ = spread * sine;

  EffectPoint points[2];
  const float innerX = cosine * particle->scale;
  const float innerY = 5.0f;
  const float innerZ = sine * particle->scale;
  const float outerX = innerX + offsetX;
  const float outerY = 5.0f - height;
  const float outerZ = innerZ + offsetZ;

  particle->vertices[3].x = innerX;
  particle->vertices[3].y = innerY;
  particle->vertices[3].z = innerZ;
  particle->vertices[1].x = outerX;
  particle->vertices[1].y = outerY;
  particle->vertices[1].z = outerZ;

  if (index != 0) {
    particle->vertices[0].x = self->lastPoints[1].x;
    particle->vertices[0].y = self->lastPoints[1].y;
    particle->vertices[0].z = self->lastPoints[1].z;
    particle->vertices[2].x = self->lastPoints[0].x;
    particle->vertices[2].y = self->lastPoints[0].y;
    particle->vertices[2].z = self->lastPoints[0].z;
  }

  self->lastPoints[0].x = innerX;
  self->lastPoints[0].y = innerY;
  self->lastPoints[0].z = innerZ;
  self->lastPoints[1].x = outerX;
  self->lastPoints[1].y = outerY;
  self->lastPoints[1].z = outerZ;
}
}

// OFFSET: 0x00B463F0
// FUNCTION: fn_18906
CLevel150Effect::CLevel150Effect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00B464A0
// FUNCTION: fn_45949
CLevel150Effect::~CLevel150Effect() {
}

// OFFSET: 0x00B465A0
// FUNCTION: fn_18908
void CLevel150Effect::SetDestinationBlend(int blend) {
  for (std::vector<CParticle*>::iterator it = this->bubbles.begin(); it != this->bubbles.end(); ++it) {
    if (blend != -1) {
      (*it)->destinationBlend = blend;
    }
  }

  for (std::vector<CParticle*>::iterator it = this->shocks.begin(); it != this->shocks.end(); ++it) {
    if (blend != -1) {
      (*it)->destinationBlend = blend;
    }
  }
}

// OFFSET: 0x00B46600
// FUNCTION: fn_18909
void CLevel150Effect::SetColor(short red, short green, short blue) {
  for (std::vector<CParticle*>::iterator it = this->bubbles.begin(); it != this->bubbles.end(); ++it) {
    (*it)->SetColor(red, green, blue);
  }

  for (std::vector<CParticle*>::iterator it = this->shocks.begin(); it != this->shocks.end(); ++it) {
    (*it)->SetColor(red, green, blue);
  }
}

// OFFSET: 0x00B46B60
// FUNCTION: fn_45950
void CLevel150Effect::BuildBubbleSegment(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int index = particle->columnIndex;
  const float radius = particle->speedParameter * g_sinTable[index * 9] * 0.15f + particle->speedParameter;
  const int direction = static_cast<int>(static_cast<int>(particle->angleParameter / 20.0f) * index + particle->angle) % 360;
  const int tilt = particle->phaseParameter;
  const float cosine = g_cosTable[direction];
  const float sine = g_sinTable[direction];
  float offsetXHolder[1] = {radius * g_cosTable[tilt] * cosine};
  const float& offsetX = offsetXHolder[0];
  const float height = radius * g_sinTable[tilt];
  const float offsetZ = radius * g_cosTable[tilt] * sine;

  EffectPoint points[2];
  const float scale = particle->scale;
  points[0].x = scale * cosine;
  points[0].y = 5.0f;
  points[0].z = scale * sine;
  float outerXZ[2] = {points[0].x + offsetX, offsetZ + points[0].z};
  points[1].x = outerXZ[0];
  points[1].y = 5.0f - height;
  points[1].z = outerXZ[1];
  auto& vertices = particle->vertices;
  vertices[3].x = points[0].x;
  vertices[3].y = points[0].y;
  vertices[3].z = points[0].z;
  vertices[1].x = points[1].x;
  vertices[1].y = points[1].y;
  vertices[1].z = points[1].z;
  EffectPoint* previous = this->lastPoints;
  if (index != 0) {
    vertices[0].x = previous[1].x;
    vertices[0].y = previous[1].y;
    vertices[0].z = previous[1].z;
    vertices[2].x = previous[0].x;
    vertices[2].y = previous[0].y;
    vertices[2].z = previous[0].z;
  }

  previous[0].x = points[0].x;
  previous[0].y = points[0].y;
  previous[0].z = points[0].z;
  previous[1].x = points[1].x;
  previous[1].y = points[1].y;
  previous[1].z = points[1].z;
}

// OFFSET: 0x00B46680
// FUNCTION: fn_18910
void CLevel150Effect::AddBubbleRing(int alphaOffset) {
  const int effectId = this->id;
  for (int ring = 0; ring < 4; ++ring) {
    for (int segment = 0; segment <= 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 13);
      if (!particle) {
        continue;
      }

      particle->SetTexture(FormatOwnedString("effect\\W_bubble%02d.tga", segment + 1).c_str());
      particle->effectId = this->id;
      particle->rowIndex = ring;
      particle->columnIndex = segment;
      particle->groupIndex = 4;
      particle->alpha = alphaOffset + (3 - ring) * 45;

      if (effectId == EF_LEVEL150) {
        particle->SetColor(100, 100, 255);
      } else if (effectId == EF_LEVEL160) {
        particle->SetColor(255, 255, 100);
      } else if (effectId == EF_LEVEL185) {
        particle->SetColor(255, 155, 155);
      } else if (effectId == EF_LEVEL4TH) {
        particle->SetColor(255, 155, 0);
      }

      particle->angle = static_cast<float>((ring + 2) * 90 % 360);
      particle->angleParameter = 360;
      particle->speedParameter = 30.0f - static_cast<float>(ring);
      particle->scale = 3.5f;
      particle->phaseParameter = 80;
      particle->animationParameter = 0.0f;
      particle->elapsedFrames = 0;

      BuildBubbleSegmentInlined(this, particle);
      this->bubbles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B469F0
// FUNCTION: fn_18911
void CLevel150Effect::AddShock(int kind) {
  const int effectId = this->id;
  for (int index = 0; index < 2; ++index) {
    CParticle* particle = CreateParticle(&this->positionVector, 13);
    if (particle) {
      particle->effectId = this->id;
      particle->columnIndex = index;
      particle->rowIndex = 0;
      particle->groupIndex = 1;
      particle->phaseParameter = index * 180;
      particle->alpha = 200;
      particle->animationParameter = -1.0f;
      particle->elapsedFrames = 0;

      if (kind == 3) {
        particle->SetTexture("effect\\cir0002.tga");
        particle->animationParameters[0] = 18.0f;
      } else {
        particle->SetTexture("effect\\emp shock.tga");
        particle->animationParameters[0] = 11.0f;
      }

      this->shocks.push_back(particle);

      if (effectId == EF_LEVEL150) {
        if (kind == 3) {
          particle->SetColor(35, 35, 255);
        } else {
          particle->SetColor(105, 105, 255);
        }
      } else if (effectId == EF_LEVEL160) {
        if (kind == 3) {
          particle->SetColor(255, 255, 35);
        } else {
          particle->SetColor(255, 255, 105);
        }
      } else if (effectId == EF_LEVEL185) {
        if (kind == 3) {
          particle->SetColor(255, 55, 55);
        } else {
          particle->SetColor(255, 155, 155);
        }
      } else if (effectId == EF_LEVEL4TH) {
        particle->SetColor(255, 155, 0);
      }
    }
  }
}

// OFFSET: 0x00B46D10
// FUNCTION: fn_18912
void CLevel150Effect::Close() {
  for (auto it = this->bubbles.begin(); it != this->bubbles.end(); ++it) {
    FreeParticle(*it);
  }

  this->bubbles.clear();

  for (auto it = this->shocks.begin(); it != this->shocks.end(); ++it) {
    FreeParticle(*it);
  }

  this->shocks.clear();
}

// OFFSET: 0x00B46D80
// FUNCTION: fn_18913
void CLevel150Effect::Open() {
  this->AddBubbleRing(45);
  this->AddBubbleRing(25);
  this->AddShock(2);
  this->AddShock(3);
}

// OFFSET: 0x00B46DB0
// FUNCTION: fn_18914
bool CLevel150Effect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00B46DC0
// FUNCTION: fn_45951
bool CLevel150Effect::IsFourthJobEffect() const {
  return this->id == EF_LEVEL4TH;
}

// OFFSET: 0x00B46DD0
// FUNCTION: fn_45952
void CLevel150Effect::UpdateBubble(CParticle* particle) {
  if (particle) {
    int tilt = particle->phaseParameter - 1;
    float scale = particle->scale + 0.07f;
    int alpha = particle->alpha;
    if (tilt < 10) {
      tilt = 10;
      alpha = 0;
    }

    if (scale >= 3.5f) {
      alpha -= 3;
      if (alpha <= 0) {
        tilt = 74;
        scale = 2.87f;
      }
      alpha = std::max(0, alpha);
    } else {
      alpha += 10;
    }

    particle->alpha = alpha;
    particle->scale = scale;
    particle->phaseParameter = tilt;

    const float radius = particle->speedParameter;
    const int segment = particle->columnIndex;
    matrix transform;
    transform.Identity();
    transform.SetScale(scale * 0.5f, radius * g_sinTable[tilt] / (radius * g_sinTable[segment * 9] * 0.15f + radius), scale * 0.5f);
    particle->transform = transform;
  }
}

// OFFSET: 0x00B47230
// FUNCTION: fn_45953
void CLevel150Effect::UpdateShock(CParticle* particle) {
  if (particle) {
    int tilt = particle->phaseParameter + 3;
    if (tilt >= 360) {
      tilt -= 360;
    }
    particle->phaseParameter = tilt;

    const float size = particle->animationParameters[0];
    const float scale = size * 0.1f * g_sinTable[tilt] + 1.0f + size * 0.8f;
    const int segment = particle->columnIndex;
    CGameMode* mode = g_modeMgr.GetGameMode();
    const int yaw = static_cast<int>(mode->camera->camera.yaw);

    matrix rotation;
    rotation.Identity();
    rotation.MakeXRotation(90.0f / 180.0f * 3.141592f);
    rotation.AppendYRotation(static_cast<float>(segment * 23) / 180.0f * 3.141592f - 160.0f / 180.0f * 3.141592f -
                             static_cast<float>(yaw) / 180.0f * 3.141592f);
    matrix scaling;
    scaling.Identity();
    scaling.SetScale(scale, scale, 1.0f);
    matrix result;
    result.Compose(scaling, rotation);
    particle->transform = result;
  }
}

// OFFSET: 0x00B46F00
// FUNCTION: fn_18915
void CLevel150Effect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->bubbles.begin(); it != this->bubbles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& position = (*it)->position;
    position = this->positionVector;
    this->UpdateBubble(particle);

    ++particle->elapsedFrames;
  }

  for (std::vector<CParticle*>::iterator it = this->shocks.begin(); it != this->shocks.end(); ++it) {
    CParticle* particle = *it;
    (*it)->position = this->positionVector;
    this->UpdateShock(particle);

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B473D0
// FUNCTION: fn_45954
void CLevel150Effect::RenderBubble(CParticle* particle) {
  if (!particle || particle->columnIndex <= 0) {
    return;
  }

  const int segment = particle->columnIndex;
  ParticleQuad quad;
  quad.billboard = false;
  quad.unused = false;
  quad.depth = true;
  quad.top = 0.0f;
  quad.bottom = 1.0f;
  quad.left = static_cast<float>(segment) / 21.0f;
  quad.right = static_cast<float>(segment + 1) / 21.0f;
  particle->SetTexture(FormatOwnedString("effect\\W_bubble%02d.tga", particle->elapsedFrames % 27 + 1).c_str());
  particle->Render(quad);
}

// OFFSET: 0x00B47630
// FUNCTION: fn_45955
void CLevel150Effect::RenderShock(CParticle* particle) {
  particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
}

// OFFSET: 0x00B474C0
// FUNCTION: fn_18916
void CLevel150Effect::Render() {
  for (std::vector<CParticle*>::iterator it = this->bubbles.begin(); it != this->bubbles.end(); ++it) {
    this->RenderBubble(*it);
  }

  for (std::vector<CParticle*>::iterator it = this->shocks.begin(); it != this->shocks.end(); ++it) {
    this->RenderShock(*it);
  }
}

// OFFSET: 0x00B47670
// FUNCTION: fn_18917
CLevel150SubEffect::CLevel150SubEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00B476F0
// FUNCTION: fn_45956
CLevel150SubEffect::~CLevel150SubEffect() {
}

// OFFSET: 0x00B477D0
// FUNCTION: fn_18919
void CLevel150SubEffect::SetDestinationBlend(int blend) {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    if (blend != -1) {
      (*it)->destinationBlend = blend;
    }
  }
}

// OFFSET: 0x00B47810
// FUNCTION: fn_18920
void CLevel150SubEffect::SetColor(short red, short green, short blue) {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    (*it)->SetColor(red, green, blue);
  }
}

// OFFSET: 0x00B47850
// FUNCTION: fn_18921
void CLevel150SubEffect::Init() {
  const int colors[12][3] = {{105, 105, 255}, {5, 5, 255},     {55, 55, 255},   {155, 155, 255}, {255, 255, 105}, {255, 255, 5},
                             {255, 255, 55},  {255, 255, 155}, {255, 105, 105}, {255, 5, 5},     {255, 55, 55},   {255, 155, 155}};
  const int effectId = this->id;
  for (int ring = 0; ring < 4; ++ring) {
    for (int index = 0; index < 2; ++index) {
      CParticle* particle = CreateParticle(&this->positionVector, 13);
      if (!particle) {
        continue;
      }

      particle->SetTexture("effect\\emp shock.tga");
      particle->angle = static_cast<float>(std::ranges::max(rand() % 360, 0));
      particle->alpha = 200;
      particle->animationParameter = 10.0f;
      particle->animationParameters[0] = 10.0f;
      particle->effectId = this->id;
      particle->columnIndex = index;
      particle->rowIndex = ring;
      particle->groupIndex = 1;
      particle->elapsedFrames = -20 * ring;
      this->particles.push_back(particle);

      if (effectId == EF_LEVEL150_SUB) {
        particle->SetColor(colors[ring][0], colors[ring][1], colors[ring][2]);
      } else if (effectId == EF_LEVEL160_SUB) {
        particle->SetColor(colors[ring + 4][0], colors[ring + 4][1], colors[ring + 4][2]);
      } else if (effectId == EF_LEVEL185_SUB) {
        particle->SetColor(colors[ring + 8][0], colors[ring + 8][1], colors[ring + 8][2]);
      } else if (effectId == EF_LEVEL4TH_SUB) {
        particle->SetColor(255, 155, 0);
      }
    }
  }
}

// OFFSET: 0x00B47A90
// FUNCTION: fn_18922
void CLevel150SubEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B47AD0
// FUNCTION: fn_18923
void CLevel150SubEffect::Open() {
  this->Init();
}

// OFFSET: 0x00B47AE0
// FUNCTION: fn_18924
bool CLevel150SubEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00B48060
// FUNCTION: fn_45959
void CLevel150SubEffect::UpdateParticleTransform(CParticle* particle) {
  const int angle = static_cast<int>(particle->angle);
  CGameMode* mode = g_modeMgr.GetGameMode();
  const int yaw = static_cast<int>(mode->camera->camera.yaw);
  const float scale = particle->animationParameter;
  const float height = particle->animationParameters[0];

  matrix rotation;
  rotation.Identity();
  rotation.MakeYRotation(static_cast<float>(angle) / 180.0f * 3.141592f - static_cast<float>(yaw) / 180.0f * 3.141592f);
  matrix scaling;
  scaling.Identity();
  scaling.SetScale(scale * 0.5f, scale * 0.5f, 1.0f);
  matrix translate;
  translate.Identity();
  translate.MakeTranslate(0.0f, -height, 0.0f);
  matrix first;
  first.Compose(scaling, rotation);
  matrix result;
  result.Compose(first, translate);
  particle->transform = result;
}

// OFFSET: 0x00B47D90
// FUNCTION: fn_45957
void CLevel150SubEffect::UpdateParticle(CParticle* particle) {
  if (particle && particle->elapsedFrames > 0) {
    float size = particle->animationParameter * 1.02;
    if (size > 20.0f) {
      int alpha = particle->alpha - 3;
      if (alpha <= 0) {
        alpha = 200;
        size = 10.0f;
        particle->angle = static_cast<float>(std::ranges::max(rand() % 360, 0));
      }
      particle->alpha = alpha;
      particle->animationParameter = size;
    } else {
      particle->animationParameter = size;
    }

    {
  const int angle = static_cast<int>(particle->angle);
  CGameMode* mode = g_modeMgr.GetGameMode();
  const int yaw = static_cast<int>(mode->camera->camera.yaw);
  const float scale = particle->animationParameter;
  const float height = particle->animationParameters[0];

  matrix rotation;
  rotation.Identity();
  rotation.MakeYRotation(static_cast<float>(angle) / 180.0f * 3.141592f - static_cast<float>(yaw) / 180.0f * 3.141592f);
  matrix scaling;
  scaling.Identity();
  scaling.SetScale(scale * 0.5f, scale * 0.5f, 1.0f);
  matrix translate;
  translate.Identity();
  translate.MakeTranslate(0.0f, -height, 0.0f);
  matrix first;
  first.Compose(scaling, rotation);
  matrix result;
  result.Compose(first, translate);
  particle->transform = result;
    }
  }
}

// OFFSET: 0x00B47AF0
// FUNCTION: fn_18925
void CLevel150SubEffect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    (*it)->position = this->positionVector;

    if (particle && particle->elapsedFrames > 0) {
      float size = particle->animationParameter * 1.02;
      if (size > 20.0f) {
        int alpha = particle->alpha - 3;
        if (alpha <= 0) {
          alpha = 200;
          size = 10.0f;
          particle->angle = static_cast<float>(std::ranges::max(rand() % 360, 0));
        }
        particle->alpha = alpha;
      }
      particle->animationParameter = size;

      {
  const int angle = static_cast<int>(particle->angle);
  CGameMode* mode = g_modeMgr.GetGameMode();
  const int yaw = static_cast<int>(mode->camera->camera.yaw);
  const float scale = particle->animationParameter;
  const float height = particle->animationParameters[0];

  matrix rotation;
  rotation.Identity();
  rotation.MakeYRotation(static_cast<float>(angle) / 180.0f * 3.141592f - static_cast<float>(yaw) / 180.0f * 3.141592f);
  matrix scaling;
  scaling.Identity();
  scaling.SetScale(scale * 0.5f, scale * 0.5f, 1.0f);
  matrix translate;
  translate.Identity();
  translate.MakeTranslate(0.0f, -height, 0.0f);
  matrix first;
  first.Compose(scaling, rotation);
  matrix result;
  result.Compose(first, translate);
  particle->transform = result;
    }
    }

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B48020
// FUNCTION: fn_45958
inline void CLevel150SubEffect::RenderParticle(CParticle* particle) {
  particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
}

// OFFSET: 0x00B47FD0
// FUNCTION: fn_18926
void CLevel150SubEffect::Render() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}
