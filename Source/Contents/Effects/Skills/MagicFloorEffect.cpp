#include "Contents/Effects/Skills/MagicFloorEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Render/Projection/RenderProjection.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

// OFFSET: 0x00B48220
// FUNCTION: fn_18927
CMagicFloorEffect::CMagicFloorEffect() : CEffect(EF_MAGIC_FLOOR) {
}

// OFFSET: 0x00B48300
// FUNCTION: fn_45960
__declspec(noinline) CMagicFloorEffect::~CMagicFloorEffect() {
}

// OFFSET: 0x00B48400
// FUNCTION: fn_18929
void CMagicFloorEffect::AddFloors() {
  std::string textures[6] = {
    "effect\\hero_011.tga",
    "effect\\hero_001.tga",
    "effect\\hero_021.tga",
    "effect\\hero_002.tga",
    "effect\\hero_031.tga",
    "effect\\hero_003.tga",
  };

  for (int index = 0; index < 6; ++index) {
    CParticle* particle = CreateParticle(&this->positionVector, 5);
    if (!particle) {
      continue;
    }

    particle->SetTexture(textures[index]);
    particle->effectId = this->id;
    particle->columnIndex = index;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->alpha = 255;
    particle->angle = 0.0f;
    particle->phaseParameter = 0;
    particle->scale = 30.0f;
    particle->InitParticleQuad(particle->vertices);
    this->floors.push_back(particle);
  }
}

// OFFSET: 0x00B48880
// FUNCTION: fn_18930
void CMagicFloorEffect::AddClouds(int layer) {
  for (int ring = 0; ring < 4; ++ring) {
    const int roll = rand() % 360;
    const int angle = roll >= 0 ? roll : 0;
    for (int segment = 0; segment < 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      particle->SetTexture("effect\\cloud11.tga");
      particle->effectId = this->id;
      particle->columnIndex = segment;
      particle->rowIndex = ring;
      particle->groupIndex = 1;
      particle->alpha = 200;
      particle->angleParameter = 30;
      particle->angle = static_cast<float>(angle);
      const int phase = rand() % 21;
      particle->phaseParameter = (phase >= 0 ? phase : 0) + 80;
      particle->animationParameter = 1.0f;
      particle->SetColor(255, 100, 100);

      if (layer == 0) {
        particle->speedParameter = 48.0f - static_cast<float>(ring) * 5.0f;
        particle->scale = 11.0f;
      } else if (layer == 1) {
        particle->speedParameter = 28.0f - static_cast<float>(ring) * 5.0f;
        particle->scale = 22.0f;
      }

      particle->InitParticleQuad(particle->vertices);
      this->particles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B48A00
// FUNCTION: fn_46255
void CMagicFloorEffect::UpdateRingVertices(CParticle* particle) {
  if (!particle) {
    return;
  }

  const float* motion = particle->animationParameters;
  const float depth = -particle->animationParameter;
  const int segment = particle->columnIndex;
  float radius = particle->speedParameter;
  const float height = segment * motion[0] + depth;
  int angle = static_cast<int>(static_cast<float>(segment * 45) + particle->angle);
  angle = angle % 360;
  if (segment > 0) {
    for (int step = 1; step <= segment; ++step) {
      radius -= (2.2f - step * 0.2f) * particle->scale;
    }
  }

  EffectPoint corners[4];
  for (int i = 0; i < 4; ++i) {
    angle += 90;
    angle = angle % 360;
    corners[i].x = radius * g_cosTable[angle];
    corners[i].y = height - 1.0f;
    corners[i].z = radius * g_sinTable[angle];
  }

  particle->vertices[0].x = corners[2].x;
  particle->vertices[0].y = corners[2].y;
  particle->vertices[0].z = corners[2].z;
  particle->vertices[1].x = corners[1].x;
  particle->vertices[1].y = corners[1].y;
  particle->vertices[1].z = corners[1].z;
  particle->vertices[2].x = corners[3].x;
  particle->vertices[2].y = corners[3].y;
  particle->vertices[2].z = corners[3].z;
  particle->vertices[3].x = corners[0].x;
  particle->vertices[3].y = corners[0].y;
  particle->vertices[3].z = corners[0].z;
}

// OFFSET: 0x00B48D50
// FUNCTION: fn_18931
void CMagicFloorEffect::Close() {
  for (auto it = this->floors.begin(); it != this->floors.end(); ++it) {
    FreeParticle(*it);
  }

  this->floors.clear();

  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B48DC0
// FUNCTION: fn_18932
void CMagicFloorEffect::Open() {
  this->AddFloors();
  this->AddClouds(0);
  this->AddClouds(1);
}

// OFFSET: 0x00B48DE0
// FUNCTION: fn_45961
__forceinline void CMagicFloorEffect::ResetFloor(CParticle* particle) {
  particle->flags = 5;
  particle->position.x = this->position[0];
  particle->position.y = this->position[1];
  particle->position.z = this->position[2];
  particle->scale = this->scaleParameter;
  particle->angle = static_cast<float>(this->baseAngle);
  particle->phaseParameter = static_cast<int>(static_cast<float>(particle->rowIndex) * this->rotationParameter);
  particle->alpha = this->baseAlpha;
  particle->sourceBlend = 5;
  particle->destinationBlend = 7;
  particle->InitParticleQuad(particle->vertices);
  particle->elapsedFrames = 0;
}

// OFFSET: 0x00B48E70
// FUNCTION: fn_18933
void CMagicFloorEffect::ResetParticles() {
  for (std::vector<CParticle*>::iterator it = this->floors.begin(); it != this->floors.end(); ++it) {
    this->ResetFloor(*it);
  }
}

// OFFSET: 0x00B48F20
// FUNCTION: fn_18934
bool CMagicFloorEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00B493A0
// FUNCTION: fn_45962
__forceinline void CMagicFloorEffect::UpdateFloor(CParticle* particle) {
  if (particle) {
    int angle = 0;
    switch (particle->columnIndex) {
    case 0:
      angle = static_cast<int>(particle->angle + 1.0f);
      break;
    case 1:
      angle = static_cast<int>(particle->angle + 1.0f);
      break;
    case 2:
      angle = static_cast<int>(particle->angle + 2.0f);
      break;
    case 3:
      angle = static_cast<int>(particle->angle + 2.0f);
      break;
    case 4:
      angle = static_cast<int>(particle->angle - 1.0f);
      break;
    case 5:
      angle = static_cast<int>(particle->angle - 1.0f);
      break;
    }

    if (angle >= 360) {
      angle -= 360;
    } else if (angle < 0) {
      angle += 360;
    }

    particle->angle = static_cast<float>(angle);
    matrix rotation;
    std::memcpy(rotation.values, g_identityMatrix, sizeof(rotation.values));
    rotation.MakeZRotation(static_cast<float>(angle) / 180.0f * 3.141592f);
    rotation.AppendXRotation(90.0f / 180.0f * 3.141592f);
    matrix scaling;
    std::memcpy(scaling.values, g_identityMatrix, sizeof(scaling.values));
    scaling.SetScale(particle->scale, particle->scale, 1.0f);
    matrix result;
    result.Compose(scaling, rotation);
    particle->transform = result;
  }
}

// OFFSET: 0x00B49530
// FUNCTION: fn_45963
void CMagicFloorEffect::UpdateCloud(CParticle* particle) {
  if (particle) {
    const int direction = static_cast<int>(particle->angle + 5.0f) % 360;
    particle->angle = static_cast<float>(direction);
    const int sweep = std::min(particle->angleParameter + 3, 180);
    particle->angleParameter = sweep;
    int alpha = particle->alpha;
    const int phase = particle->elapsedFrames % 300;
    if (phase == 0) {
      alpha = 50;
    } else if (phase > 100) {
      alpha = std::max(alpha - 1, 0);
    }
    if (phase < 12) {
      ++alpha;
    }
    particle->alpha = alpha;

    const int segment = particle->columnIndex;
    const float radius = particle->animationParameter;
    const int angle =
      static_cast<int>(static_cast<float>(static_cast<int>(static_cast<float>(sweep) / 20.0f) * segment) +
                       particle->angle) %
      360;
    const int tilt = particle->phaseParameter;
    const float cosine = g_cosTable[angle];
    const float sine = g_sinTable[angle];
    const float spread = radius * g_cosTable[tilt];
    const float height = radius * g_sinTable[tilt];
    const float offsetX = cosine * spread;
    const float offsetZ = sine * spread;

    EffectPoint points[4];
    const float floorRadius = this->scaleParameter;
    points[0].x = floorRadius * cosine;
    points[0].z = floorRadius * sine;
    points[1].z = offsetZ + points[0].z;
    points[0].y = -particle->speedParameter;
    points[1].x = points[0].x + offsetX;
    points[1].y = points[0].y - height;

    particle->vertices[3].x = points[0].x;
    particle->vertices[3].y = points[0].y;
    particle->vertices[1].z = points[1].z;
    particle->vertices[3].z = points[0].z;
    particle->vertices[1].x = points[1].x;
    particle->vertices[1].y = points[1].y;

    if (segment != 0) {
      particle->vertices[0].x = this->lastPoints[1].x;
      particle->vertices[0].y = this->lastPoints[1].y;
      particle->vertices[0].z = this->lastPoints[1].z;
      particle->vertices[2].x = this->lastPoints[0].x;
      particle->vertices[2].y = this->lastPoints[0].y;
      particle->vertices[2].z = this->lastPoints[0].z;
    }

    this->lastPoints[0].x = points[0].x;
    this->lastPoints[0].y = points[0].y;
    this->lastPoints[0].z = points[0].z;
    this->lastPoints[1].x = points[1].x;
    this->lastPoints[1].y = points[1].y;
    this->lastPoints[1].z = points[1].z;
  }
}

// INLINED
static __forceinline void UpdateCloudInlined(CMagicFloorEffect* self, CParticle* particle) {
  if (particle) {
    const int direction = static_cast<int>(particle->angle + 5.0f) % 360;
    particle->angle = static_cast<float>(direction);
    const int sweep = std::min(particle->angleParameter + 3, 180);
    particle->angleParameter = sweep;
    int alpha = particle->alpha;
    const int phase = particle->elapsedFrames % 300;
    if (phase == 0) {
      alpha = 50;
    } else if (phase > 100) {
      alpha = std::max(alpha - 1, 0);
    }
    if (phase < 12) {
      ++alpha;
    }
    particle->alpha = alpha;

    const int segment = particle->columnIndex;
    const float radius = particle->animationParameter;
    const int angle =
      static_cast<int>(static_cast<float>(static_cast<int>(static_cast<float>(sweep) / 20.0f) * segment) +
                       particle->angle) %
      360;
    const int tilt = particle->phaseParameter;
    const float spread = radius * g_cosTable[tilt];
    const float height = radius * g_sinTable[tilt];
    const float cosine = g_cosTable[angle];
    const float sine = g_sinTable[angle];
    const float offsetX = cosine * spread;
    const float offsetZ = sine * spread;

    EffectPoint points[4];
    const float floorRadius = self->scaleParameter;
    points[0].x = floorRadius * cosine;
    points[0].y = -particle->speedParameter;
    points[0].z = floorRadius * sine;
    points[1].x = points[0].x + offsetX;
    points[1].y = points[0].y - height;
    points[1].z = points[0].z + offsetZ;

    particle->vertices[3].x = points[0].x;
    particle->vertices[3].y = points[0].y;
    particle->vertices[3].z = points[0].z;
    particle->vertices[1].x = points[1].x;
    particle->vertices[1].y = points[1].y;
    particle->vertices[1].z = points[1].z;

    if (segment != 0) {
      particle->vertices[0].x = self->lastPoints[1].x;
      particle->vertices[0].y = self->lastPoints[1].y;
      particle->vertices[0].z = self->lastPoints[1].z;
      particle->vertices[2].x = self->lastPoints[0].x;
      particle->vertices[2].y = self->lastPoints[0].y;
      particle->vertices[2].z = self->lastPoints[0].z;
    }

    self->lastPoints[0].x = points[0].x;
    self->lastPoints[0].y = points[0].y;
    self->lastPoints[0].z = points[0].z;
    self->lastPoints[1].x = points[1].x;
    self->lastPoints[1].y = points[1].y;
    self->lastPoints[1].z = points[1].z;
  }
}

// OFFSET: 0x00B48F30
// FUNCTION: fn_18935
void CMagicFloorEffect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->floors.begin(); it != this->floors.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];

    this->UpdateFloor(particle);

    ++particle->elapsedFrames;
  }

  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];

    UpdateCloudInlined(this, particle);

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B49850
// FUNCTION: fn_45964
__forceinline void CMagicFloorEffect::RenderFloor(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x00B49890
// FUNCTION: fn_45965
__forceinline void CMagicFloorEffect::RenderCloud(CParticle* particle) {
  if (particle && particle->columnIndex > 0) {
    ParticleQuad quad;
    quad.billboard = false;
    quad.unused = false;
    quad.depth = true;
    quad.top = 0.0f;
    quad.bottom = 1.0f;
    quad.left = static_cast<float>(particle->columnIndex - 1) / 21.0f;
    quad.right = static_cast<float>(particle->columnIndex) / 21.0f;
    particle->Render(quad);
  }
}

// OFFSET: 0x00B49760
// FUNCTION: fn_18936
void CMagicFloorEffect::Render() {
  for (std::vector<CParticle*>::iterator it = this->floors.begin(); it != this->floors.end(); ++it) {
    this->RenderFloor(*it);
  }

  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderCloud(*it);
  }
}
