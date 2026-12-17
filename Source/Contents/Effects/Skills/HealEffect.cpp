#include "Contents/Effects/Skills/HealEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "UI/Gauges/UIPcGage.h"

#include <algorithm>
#include <cstdlib>
#include <string>

// GLOBAL: gl_28272
float g_pulsingColumnBaseHeightScale = 0.75f;

// INLINED
static int ClampedRandom(int range) {
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}

// OFFSET: 0x00B67310
// FUNCTION: fn_19065
CHealEffect::CHealEffect() : CEffect(EF_NONE) {
  this->spawnTick = 0;
}

// OFFSET: 0x00B67410
// FUNCTION: fn_45995
CHealEffect::~CHealEffect() = default;

// OFFSET: 0x00B67530
// FUNCTION: fn_19067
void CHealEffect::AddSparks(int kind) {
  for (int index = 0; index < 4; ++index) {
    CParticle* particle = CreateParticle(&this->positionVector, 5);
    if (!particle) {
      continue;
    }

    particle->effectId = this->id;
    particle->columnIndex = index;
    particle->rowIndex = 0;
    particle->groupIndex = 1;
    particle->SetTexture("effect\\pok1.tga");
    particle->alpha = 0;
    particle->angle = 0;
    particle->angleParameter = 0;

    const int driftZ = ClampedRandom(13);
    const int driftX = ClampedRandom(13);
    const vector3d vectorValue = {static_cast<float>(driftX - 6), 0.0f, static_cast<float>(driftZ - 6)};
    particle->offsetY = vectorValue.y;
    particle->offsetX = vectorValue.x;
    particle->offsetZ = vectorValue.z;
    particle->SetColor(220, 250, 220);
    particle->InitParticleQuad(particle->vertices);
    this->sparkParticles.push_back(particle);

    switch (kind) {
    case HEAL_PARTICLE_HEAL2:
    case HEAL_PARTICLE_HEAL3:
    case HEAL_PARTICLE_PURPLE:
      particle->scale = static_cast<float>(ClampedRandom(10)) * 0.1f + 2.0f;
      particle->animationParameter = static_cast<float>(ClampedRandom(40)) * 0.01f + 0.4f;
      break;
    case HEAL_PARTICLE_HEAL4_RING:
      particle->scale = static_cast<float>(ClampedRandom(10)) * 0.1f + 2.0f;
      particle->animationParameter = static_cast<float>(ClampedRandom(40)) * 0.01f + 0.6f;
      break;
    case HEAL_PARTICLE_HEAL4_DOWN:
      particle->scale = static_cast<float>(ClampedRandom(40)) * 0.1f + 0.4f;
      particle->animationParameter = static_cast<float>(ClampedRandom(40)) * 0.01f + 0.4f;
      break;
    case HEAL_PARTICLE_HEAL:
      particle->scale = static_cast<float>(ClampedRandom(10)) * 0.1f + 2.0f;
      particle->animationParameter = static_cast<float>(ClampedRandom(40)) * 0.01f + 0.3f;
      break;
    case HEAL_PARTICLE_CYAN:
      particle->scale = static_cast<float>(ClampedRandom(10)) * 0.1f + 2.0f;
      particle->animationParameter = static_cast<float>(ClampedRandom(40)) * 0.01f + 0.4f;
      particle->SetColor(0, 255, 255);
      break;
    case HEAL_PARTICLE_YELLOW:
      particle->scale = static_cast<float>(ClampedRandom(10)) * 0.1f + 2.0f;
      particle->animationParameter = static_cast<float>(ClampedRandom(40)) * 0.01f + 0.4f;
      particle->SetColor(255, 255, 0);
      break;
    }
  }
}

// OFFSET: 0x00B678F0
// FUNCTION: fn_19068
void CHealEffect::AddColumn(int kind) {
  const float randomHeight = static_cast<float>(ClampedRandom(20)) + 40.0f;
  for (int row = 0; row < 2; ++row) {
    const int angle = row * 180;
    const float randomAngle = static_cast<float>(ClampedRandom(360));
    for (int segment = 0; segment < 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      CParticle& column = *particle;
      const int effectId = this->id;
      column.columnIndex = segment;
      column.rowIndex = row;
      column.effectId = effectId;
      particle->groupIndex = 1;
      particle->angleParameter = 360;
      particle->alpha = 0;
      particle->phaseParameter = 90;
      particle->animationParameter = 0.0f;

      float& baseAngle = particle->angle;
      switch (kind) {
      case HEAL_PARTICLE_HEAL2:
        particle->SetTexture("effect\\ring_white.tga");
        particle->speedParameter = 60.0f;
        baseAngle = static_cast<float>(angle);
        particle->scale = static_cast<float>(row) * 0.4f + 4.6f;
        particle->SetColor(140, 210, 140);
        this->columnLifetime = 60;
        break;
      case HEAL_PARTICLE_HEAL4_RING:
        particle->SetTexture("effect\\ring_white.tga");
        particle->speedParameter = 60.0f;
        baseAngle = static_cast<float>(angle);
        particle->scale = static_cast<float>(row) * 0.4f + 4.6f;
        particle->SetColor(140, 210, 140);
        this->columnLifetime = 40;
        break;
      case HEAL_PARTICLE_HEAL4_DOWN:
        particle->SetTexture("effect\\alpha_down.tga");
        particle->speedParameter = 90.0f;
        baseAngle = static_cast<float>(angle);
        particle->scale = static_cast<float>(row) * 0.1f + 4.2f;
        particle->SetColor(140, 210, 140);
        this->columnLifetime = 40;
        break;
      case HEAL_PARTICLE_HEAL3:
        particle->SetTexture("effect\\alpha_down.tga");
        particle->speedParameter = randomHeight;
        baseAngle = randomAngle;
        particle->scale = static_cast<float>(ClampedRandom(100)) * 0.005f + 4.5f + static_cast<float>(row) * 0.2f;
        particle->SetColor(255, 255, 255);
        this->columnLifetime = 30;
        break;
      case HEAL_PARTICLE_HEAL:
        particle->SetTexture("effect\\alpha_down.tga");
        particle->speedParameter = static_cast<float>(ClampedRandom(20) * row) + 40.0f;
        baseAngle = randomAngle;
        particle->scale = static_cast<float>(row) * 0.2f + 4.6f;
        particle->SetColor(140, 210, 140);
        this->columnLifetime = 60;
        break;
      case HEAL_PARTICLE_ABSORB_SPIRITS:
        particle->SetTexture("effect\\ring_blue.tga");
        particle->speedParameter = 60.0f;
        baseAngle = static_cast<float>(angle);
        particle->scale = static_cast<float>(row) * 0.4f + 4.6f;
        particle->SetColor(100, 100, 255);
        this->columnLifetime = 40;
        break;
      case HEAL_PARTICLE_PURPLE:
        particle->SetTexture("effect\\ring_white.tga");
        particle->speedParameter = 60.0f;
        baseAngle = static_cast<float>(angle);
        particle->scale = static_cast<float>(row) * 0.4f + 4.6f;
        particle->SetColor(115, 25, 115);
        this->columnLifetime = 60;
        break;
      case HEAL_PARTICLE_CYAN:
        particle->SetTexture("effect\\alpha_down.tga");
        particle->speedParameter = static_cast<float>(ClampedRandom(20) * row) + 40.0f;
        baseAngle = randomAngle;
        particle->scale = static_cast<float>(row) * 0.2f + 4.6f;
        particle->SetColor(0, 255, 255);
        this->columnLifetime = 60;
        break;
      case HEAL_PARTICLE_YELLOW:
        particle->SetTexture("effect\\alpha_down.tga");
        particle->speedParameter = static_cast<float>(ClampedRandom(20) * row) + 40.0f;
        baseAngle = randomAngle;
        particle->scale = static_cast<float>(row) * 0.2f + 4.6f;
        particle->SetColor(255, 255, 0);
        this->columnLifetime = 60;
        break;
      }

      particle->InitParticleQuad(particle->vertices);
      this->columnParticles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B67D10
// FUNCTION: fn_19069
void CHealEffect::AddCone(int kind) {
  for (int row = 0, tilt = 50; tilt > 46; ++row, tilt -= 2) {
    const float randomAngle = static_cast<float>(ClampedRandom(360));
    for (int segment = 0; segment < 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      const int effectId = this->id;
      particle->rowIndex = row;
      particle->effectId = effectId;
      particle->columnIndex = segment;
      particle->groupIndex = 1;
      particle->angleParameter = 360;
      particle->alpha = 0;
      particle->animationParameter = 0.0f;

      switch (kind) {
      case HEAL_PARTICLE_HEAL2:
        particle->SetTexture("effect\\ring_white.tga");
        particle->angle = randomAngle;
        particle->speedParameter = 12.0f;
        particle->scale = static_cast<float>(row) * 0.2f + 5.0f;
        particle->phaseParameter = tilt;
        particle->SetColor(140, 210, 140);
        this->coneLifetime = 60;
        break;
      case HEAL_PARTICLE_HEAL4_RING:
        particle->SetTexture("effect\\ring_white.tga");
        particle->angle = randomAngle;
        particle->speedParameter = 18.0f;
        particle->scale = static_cast<float>(row) * 0.2f + 5.0f;
        particle->phaseParameter = tilt;
        particle->SetColor(140, 210, 140);
        this->coneLifetime = 40;
        break;
      case HEAL_PARTICLE_HEAL4_DOWN:
        particle->SetTexture("effect\\alpha_down.tga");
        particle->angle = randomAngle;
        particle->speedParameter = 10.0f;
        particle->scale = static_cast<float>(row) * 0.1f + 5.3f;
        particle->phaseParameter = tilt - 4;
        particle->SetColor(140, 210, 140);
        this->coneLifetime = 30;
        break;
      case HEAL_PARTICLE_ABSORB_SPIRITS:
        particle->SetTexture("effect\\ring_blue.tga");
        particle->angle = randomAngle;
        particle->speedParameter = 18.0f;
        particle->scale = static_cast<float>(row) * 0.2f + 5.0f;
        particle->phaseParameter = tilt;
        particle->SetColor(100, 100, 255);
        this->coneLifetime = 40;
        break;
      }

      particle->InitParticleQuad(particle->vertices);
      this->coneParticles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B67F90
// FUNCTION: fn_19070
void CHealEffect::UpdateParticleVertices(CParticle* particle) {
  if (!particle) {
    return;
  }

  if (g_modeMgr.GetGameMode()->MapName() == "ecl_fild01.rsw") {
    if (particle->alpha > 100) {
      particle->alpha = 100;
    }
  }

  {
    const float scale = particle->scale;
    EffectPoint points[4];

    const int angle = particle->angleParameter;
    for (int i = 0; i < 4; ++i) {
      points[i].x = scale * g_cosTable[(angle + i * 90) % 360];
      points[i].y = 0.0f;
      points[i].z = scale * g_sinTable[(angle + i * 90) % 360];
    }

    this->RotateToCamera(points);

    const vector3d corner0 = {particle->offsetX + points[0].x, particle->offsetY + points[0].y, particle->offsetZ + points[0].z};
    const vector3d corner1 = {particle->offsetX + points[1].x, particle->offsetY + points[1].y, particle->offsetZ + points[1].z};
    const vector3d corner2 = {particle->offsetX + points[2].x, particle->offsetY + points[2].y, particle->offsetZ + points[2].z};
    const vector3d corner3 = {particle->offsetX + points[3].x, particle->offsetY + points[3].y, particle->offsetZ + points[3].z};

    particle->vertices[0].x = corner3.x;
    particle->vertices[0].y = corner3.y;
    particle->vertices[0].z = corner3.z;
    particle->vertices[1].x = corner0.x;
    particle->vertices[1].y = corner0.y;
    particle->vertices[1].z = corner0.z;
    particle->vertices[2].x = corner2.x;
    particle->vertices[2].y = corner2.y;
    particle->vertices[2].z = corner2.z;
    particle->vertices[3].x = corner1.x;
    particle->vertices[3].y = corner1.y;
    particle->vertices[3].z = corner1.z;
  }
}

// OFFSET: 0x00B686D0
// FUNCTION: fn_19071
void CHealEffect::Close() {
  for (auto it = this->columnParticles.begin(); it != this->columnParticles.end(); ++it) {
    FreeParticle(*it);
  }
  this->columnParticles.clear();

  for (auto it = this->coneParticles.begin(); it != this->coneParticles.end(); ++it) {
    FreeParticle(*it);
  }
  this->coneParticles.clear();

  for (auto it = this->sparkParticles.begin(); it != this->sparkParticles.end(); ++it) {
    FreeParticle(*it);
  }
  this->sparkParticles.clear();
}

// OFFSET: 0x00B69050
// FUNCTION: fn_19075
bool CHealEffect::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x00B68770
// FUNCTION: fn_19072
void CHealEffect::Open() {
  this->effectLifetime = 100;
}

// OFFSET: 0x00B68780
// FUNCTION: fn_19073
void CHealEffect::InitEvents() {
  switch (this->id) {
  case EF_HEAL:
  case EF_HEAL2:
  case EF_HEAL3:
  case EF_HEAL4:
    this->AddEvent(EFFECT_EVENT_SOUND, "_heal_effect.wav", 0, 0);
    break;
  case EF_ABSORBSPIRITS:
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\흡기.wav", 0, 0);
    break;
  }
}

// OFFSET: 0x00B68830
// FUNCTION: fn_19074
void CHealEffect::SpawnParticles() {
  switch (this->id) {
  case EF_HEAL:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_HEAL);
    }
    if (this->spawnTick <= 50 && this->spawnTick % 6 == 0) {
      this->AddSparks(HEAL_PARTICLE_HEAL);
    }
    break;
  case EF_HEAL2:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_HEAL2);
      this->AddCone(HEAL_PARTICLE_HEAL2);
    }
    if (this->spawnTick <= 50 && this->spawnTick % 6 == 0) {
      this->AddSparks(HEAL_PARTICLE_HEAL2);
    }
    break;
  case EF_HEAL3:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_HEAL3);
    }
    if (this->spawnTick <= 25 && this->spawnTick % 6 == 0) {
      this->AddSparks(HEAL_PARTICLE_HEAL3);
    }
    break;
  case EF_ABSORBSPIRITS:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_ABSORB_SPIRITS);
      this->AddCone(HEAL_PARTICLE_ABSORB_SPIRITS);
    }
    break;
  case EF_HEAL4:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_HEAL4_RING);
      this->AddCone(HEAL_PARTICLE_HEAL4_RING);
    }
    if (this->spawnTick == 1) {
      this->AddColumn(HEAL_PARTICLE_HEAL4_DOWN);
      this->AddCone(HEAL_PARTICLE_HEAL4_DOWN);
    }
    if (this->spawnTick <= 50 && this->spawnTick % 6 == 0) {
      this->AddSparks(HEAL_PARTICLE_HEAL4_RING);
    }
    if (this->spawnTick <= 50 && this->spawnTick % 9 == 2) {
      this->AddSparks(HEAL_PARTICLE_HEAL4_DOWN);
    }
    break;
  case EF_HEAL_PURPLE:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_PURPLE);
    }
    if (this->spawnTick <= 50 && this->spawnTick % 6 == 0) {
      this->AddSparks(HEAL_PARTICLE_PURPLE);
    }
    break;
  case EF_HEAL_CYAN:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_CYAN);
    }
    if (this->spawnTick <= 50 && this->spawnTick % 6 == 0) {
      this->AddSparks(HEAL_PARTICLE_CYAN);
    }
    break;
  case EF_HEAL_YELLOW:
    if (this->spawnTick == 0) {
      this->AddColumn(HEAL_PARTICLE_YELLOW);
    }
    if (this->spawnTick <= 50 && this->spawnTick % 6 == 0) {
      this->AddSparks(HEAL_PARTICLE_YELLOW);
    }
    break;
  }

  ++this->spawnTick;
}

// OFFSET: 0x00B68300
// FUNCTION: fn_45996
void CHealEffect::UpdateColumnParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int segment = particle->columnIndex;
  const int age = particle->elapsedFrames;
  float height = particle->speedParameter * g_gageThreshold * g_sinTable[((4 - particle->rowIndex) * age + segment * 34) % 360] + particle->speedParameter * g_pulsingColumnBaseHeightScale;
  if (age <= 90) {
    height *= g_sinTable[age];
  }
  if (height < 0.0f) {
    height = 0.0f;
  }

  const int step = static_cast<int>(particle->angleParameter / g_fireflyGroundOffset);
  const int angle = static_cast<int>(step * segment + particle->angle) % 360;

  const int tilt = particle->phaseParameter;
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float reachXValues[1] = {height * g_cosTable[tilt] * cosine};
  const float& reachX = reachXValues[0];
  const float rise = height * g_sinTable[tilt];
  const float reachZ = height * g_cosTable[tilt] * sine;

  EffectPoint points[2];
  const float scale = particle->scale;
  points[0].x = scale * cosine;
  points[0].y = 0.0f;
  points[0].z = scale * sine;
  points[1].x = points[0].x + reachX;
  points[1].y = 0.0f - rise;
  points[1].z = reachZ + points[0].z;

  particle->vertices[3].y = points[0].y;
  particle->vertices[1].y = points[1].y;
  particle->vertices[3].x = points[0].x;
  particle->vertices[3].z = points[0].z;
  particle->vertices[1].x = points[1].x;
  particle->vertices[1].z = points[1].z;

  if (segment != 0) {
    particle->vertices[0].x = this->columnEdge[1].x;
    particle->vertices[0].y = this->columnEdge[1].y;
    particle->vertices[0].z = this->columnEdge[1].z;
    particle->vertices[2].x = this->columnEdge[0].x;
    particle->vertices[2].y = this->columnEdge[0].y;
    particle->vertices[2].z = this->columnEdge[0].z;
  }

  this->columnEdge[0].x = points[0].x;
  this->columnEdge[0].y = points[0].y;
  this->columnEdge[0].z = points[0].z;
  this->columnEdge[1].x = points[1].x;
  this->columnEdge[1].y = 0.0f - rise;
  this->columnEdge[1].z = reachZ + points[0].z;
}

// OFFSET: 0x00B684F0
// FUNCTION: fn_45997
void CHealEffect::UpdateConeParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int segment = particle->columnIndex;
  const int age = particle->elapsedFrames;
  float height = particle->speedParameter * g_gageThreshold * g_sinTable[((segment * 17 + age) * 2) % 360] + particle->speedParameter * g_pulsingColumnBaseHeightScale;
  if (age <= 90) {
    height *= g_sinTable[age];
  }
  height = (std::max)(height, 0.0f);

  const int step = static_cast<int>(particle->angleParameter / g_fireflyGroundOffset);
  const int angle = static_cast<int>(step * segment + particle->angle) % 360;

  const int tilt = particle->phaseParameter;
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float horizontal = height * g_cosTable[tilt];
  const float rise = height * g_sinTable[tilt];

  EffectPoint points[2];
  points[0].x = particle->scale * cosine;
  points[0].y = 0.0f;
  points[0].z = particle->scale * sine;
  points[1].x = points[0].x + horizontal * cosine;
  points[1].y = 0.0f - rise;
  points[1].z = horizontal * sine + points[0].z;

  particle->vertices[3].y = points[0].y;
  particle->vertices[1].y = points[1].y;
  particle->vertices[3].x = points[0].x;
  particle->vertices[3].z = points[0].z;
  particle->vertices[1].x = points[1].x;
  particle->vertices[1].z = points[1].z;

  if (segment != 0) {
    particle->vertices[0].x = this->coneEdge[1].x;
    particle->vertices[0].y = this->coneEdge[1].y;
    particle->vertices[0].z = this->coneEdge[1].z;
    particle->vertices[2].x = this->coneEdge[0].x;
    particle->vertices[2].y = this->coneEdge[0].y;
    particle->vertices[2].z = this->coneEdge[0].z;
  }

  this->coneEdge[0].x = points[0].x;
  this->coneEdge[0].y = points[0].y;
  this->coneEdge[0].z = points[0].z;
  this->coneEdge[1].x = points[1].x;
  this->coneEdge[1].y = points[1].y;
  this->coneEdge[1].z = points[1].z;
}

// INLINED
static __forceinline void UpdateParticleAlpha(CParticle* particle, int lifetime) {
  const int age = particle->elapsedFrames;
  int alpha = particle->alpha;
  if (lifetime < 0 || lifetime > age) {
    if (age < 16) {
      alpha = (std::min)(alpha + 5, 180);
    }
  } else {
    const int faded = alpha - 2;
    alpha = faded >= 0 ? faded : 0;
  }
  particle->alpha = alpha;
}

// OFFSET: 0x00B69740
// FUNCTION: fn_46261
void CHealEffect::ProcessColumn(CParticle* particle) {
  if (!particle) {
    return;
  }
  UpdateParticleAlpha(particle, this->columnLifetime);
  this->UpdateColumnParticle(particle);
}


// INLINED
static __forceinline void ProcessConeForParticle(CHealEffect* effect, CParticle* particle) {
  int alpha = particle->alpha;
  const int age = particle->elapsedFrames;
  if (effect->coneLifetime < 0 || effect->coneLifetime > age) {
    if (age < 16) {
      alpha = (std::min)(alpha + 5, 180);
    }
  } else {
    const int faded = alpha - 2;
    alpha = faded >= 0 ? faded : 0;
  }
  particle->alpha = alpha;

  const int segment = particle->columnIndex;
  float height = particle->speedParameter * g_gageThreshold * g_sinTable[((segment * 17 + age) * 2) % 360] + particle->speedParameter * 0.75f;
  if (age <= 90) {
    height *= g_sinTable[age];
  }
  if (height < 0.0f) {
    height = 0.0f;
  }

  const int step = static_cast<int>(particle->angleParameter / g_fireflyGroundOffset);
  int angle = static_cast<int>(step * segment + particle->angle);
  angle %= 360;

  const int& tilt = particle->phaseParameter;
  const float cosTilt = g_cosTable[tilt];
  const float cosine = g_cosTable[angle];
  const float sine = g_sinTable[angle];
  const float sinTilt = g_sinTable[tilt];
  const float reachXValues[1] = { height * cosTilt * cosine};
  const float& reachX = reachXValues[0];
  const float rise = height * sinTilt;
  const float reachZ = height * cosTilt * sine;

  EffectPoint points[2];
  const float scale = particle->scale;
  points[0].x = scale * cosine;
  points[0].y = 0.0f;
  points[0].z = scale * sine;
  points[1].x = points[0].x + reachX;
  points[1].y = 0.0f - rise;
  points[1].z = reachZ + points[0].z;

  RenderVertex* vertices = particle->vertices;
  RenderVertex& vertex0 = vertices[0];
  RenderVertex& vertex1 = vertices[1];
  RenderVertex& vertex2 = vertices[2];
  RenderVertex& vertex3 = vertices[3];
  vertex3.y = points[0].y;
  vertex1.y = points[1].y;
  vertex3.x = points[0].x;
  vertex3.z = points[0].z;
  vertex1.x = points[1].x;
  vertex1.z = points[1].z;

  auto& [edge0, edge1] = effect->coneEdge;
  if (segment != 0) {
    vertex0.x = edge1.x;
    vertex0.y = edge1.y;
    vertex0.z = edge1.z;
    vertex2.x = effect->coneEdge[0].x;
    vertex2.y = effect->coneEdge[0].y;
    vertex2.z = effect->coneEdge[0].z;
  }

  edge0.x = points[0].x;
  edge0.y = points[0].y;
  edge0.z = points[0].z;
  edge1.x = points[1].x;
  edge1.y = points[1].y;
  edge1.z = points[1].z;
}

// OFFSET: 0x00B69960
// FUNCTION: fn_46262
void CHealEffect::ProcessCone(CParticle* particle) {
  if (particle) {
    ProcessConeForParticle(this, particle);
  }
}

// INLINED
static __forceinline void UpdateSparkParticle(CParticle* particle, const int& effectId, const int& age, const int& segment) {
  CParticle*& spark = particle;
  spark->angleParameter += spark->angleParameter - 5 >= 0 ? -5 : 355;

  int alpha = spark->alpha;
  if (age <= 10) {
    alpha += 15;
  } else if (effectId != EF_HEAL) {
    if ((5 - segment) * 7 == age ||
        36 - segment * 7 == age) {
      spark->SetTexture("effect\\pok3.tga");
    } else {
      spark->SetTexture("effect\\pok1.tga");
    }
  }
  const int faded = alpha - 3;
  spark->alpha = faded >= 0 ? faded : 0;

  const vector3d offset = {spark->offsetX - 0.0f, spark->offsetY - spark->animationParameter, spark->offsetZ - 0.0f};
  spark->offset = offset;
}

// INLINED
static __forceinline void UpdateProcessSparkParticle(CParticle* particle, const int& effectId, const int& age, const int& segment) {
  CParticle*& spark = particle;
  spark->angleParameter += 0 <= spark->angleParameter - 5 ? -5 : 355;

  int alpha = spark->alpha;
  if (age <= 10) {
    alpha += 15;
  } else if (effectId != EF_HEAL) {
    if ((5 - segment) * 7 == age ||
        36 - segment * 7 == age) {
      spark->SetTexture("effect\\pok3.tga");
    } else {
      spark->SetTexture("effect\\pok1.tga");
    }
  }
  const int faded = alpha - 3;
  spark->alpha = faded >= 0 ? faded : 0;

  const vector3d offset = {spark->offsetX - 0.0f, spark->offsetY - spark->animationParameter, spark->offsetZ - 0.0f};
  spark->offset = offset;
}

// OFFSET: 0x00B69060
// FUNCTION: fn_46260
void CHealEffect::ProcessSpark(CParticle* particle) {
  if (particle) {
    const int age = particle->elapsedFrames;
    const int segment = particle->columnIndex;
    UpdateProcessSparkParticle(particle, this->id, age, segment);
  }
  this->UpdateParticleVertices(particle);
}

// OFFSET: 0x00B69160
// FUNCTION: fn_19076
void CHealEffect::OnProcess() {
  this->SpawnParticles();

  for (auto it = this->columnParticles.begin(); it != this->columnParticles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];
    if (particle) {
      const int age = particle->elapsedFrames;
      int alpha = particle->alpha;
      if (this->columnLifetime < 0 || this->columnLifetime > age) {
        if (age < 16) {
          alpha = (std::min)(alpha + 5, 180);
        }
      } else {
        const int faded = alpha - 2;
        alpha = faded >= 0 ? faded : 0;
      }
      particle->alpha = alpha;

      const int segment = particle->columnIndex;
      float height = particle->speedParameter * 0.25f * g_sinTable[((4 - particle->rowIndex) * age + segment * 34) % 360] + particle->speedParameter * 0.75f;
      if (particle->elapsedFrames <= 90) {
        height *= g_sinTable[particle->elapsedFrames];
      }
      height = (std::max)(height, 0.0f);

      const float baseAngle = particle->angle;
      const int angle = static_cast<int>(static_cast<float>(static_cast<int>(static_cast<float>(particle->angleParameter) / 20.0f) * segment) + baseAngle) % 360;
      const float tiltCos = g_cosTable[particle->phaseParameter];
      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      const float tiltSin = g_sinTable[particle->phaseParameter];
      const float reach = height * tiltCos;
      const float reachX = reach * cosine;
      const float reachZ = reach * sine;
      const float rise = height * tiltSin;

      EffectPoint points[2];
      const float bottomX = particle->scale * cosine;
      const float bottomZ = particle->scale * sine;
      particle->vertices[3].x = bottomX;
      particle->vertices[3].y = 0.0f;
      particle->vertices[3].z = bottomZ;

      const float topX = bottomX + reachX;
      const float topY = 0.0f - rise;
      const float topZ = bottomZ + reachZ;
      particle->vertices[1].x = topX;
      particle->vertices[1].y = topY;
      particle->vertices[1].z = topZ;

      if (segment != 0) {
        particle->vertices[0].x = this->columnEdge[1].x;
        particle->vertices[0].y = this->columnEdge[1].y;
        particle->vertices[0].z = this->columnEdge[1].z;
        particle->vertices[2].x = this->columnEdge[0].x;
        particle->vertices[2].y = this->columnEdge[0].y;
        particle->vertices[2].z = this->columnEdge[0].z;
      }

      this->columnEdge[1].x = topX;
      this->columnEdge[1].y = topY;
      this->columnEdge[0].x = bottomX;
      this->columnEdge[0].y = 0.0f;
      this->columnEdge[0].z = bottomZ;
      this->columnEdge[1].z = topZ;
    }
    ++particle->elapsedFrames;
  }

  for (auto it = this->coneParticles.begin(); it != this->coneParticles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];
    if (particle) {
      const int age = particle->elapsedFrames;
      int alpha = particle->alpha;
      if (this->coneLifetime < 0 || this->coneLifetime > age) {
        if (age < 16) {
          alpha = (std::min)(alpha + 5, 180);
        }
      } else {
        const int faded = alpha - 2;
        alpha = faded >= 0 ? faded : 0;
      }
      particle->alpha = alpha;

      const int segment = particle->columnIndex;
      float height = particle->speedParameter * 0.25f * g_sinTable[((segment * 17 + age) * 2) % 360] + particle->speedParameter * 0.75f;
      if (age <= 90) {
        height *= g_sinTable[age];
      }
      height = (std::max)(height, 0.0f);

      const float baseAngle = particle->angle;
      const int angle = static_cast<int>(static_cast<float>(static_cast<int>(static_cast<float>(particle->angleParameter) / 20.0f) * segment) + baseAngle) % 360;
      const float tiltCos = g_cosTable[particle->phaseParameter];
      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      const float tiltSin = g_sinTable[particle->phaseParameter];
      const float reach = height * tiltCos;
      const float reachX = reach * cosine;
      const float reachZ = reach * sine;
      const float rise = height * tiltSin;

      EffectPoint points[2];
      const float bottomX = particle->scale * cosine;
      const float bottomZ = particle->scale * sine;
      particle->vertices[3].y = 0.0f;
      particle->vertices[3].x = bottomX;
      particle->vertices[3].z = bottomZ;

      const float topY = 0.0f - rise;
      const float topX = reachX + bottomX;
      const float topZ = bottomZ + reachZ;
      particle->vertices[1].y = topY;
      particle->vertices[1].x = topX;
      particle->vertices[1].z = topZ;

      if (segment != 0) {
        particle->vertices[0].x = this->coneEdge[1].x;
        particle->vertices[0].y = this->coneEdge[1].y;
        particle->vertices[0].z = this->coneEdge[1].z;
        particle->vertices[2].x = this->coneEdge[0].x;
        particle->vertices[2].y = this->coneEdge[0].y;
        particle->vertices[2].z = this->coneEdge[0].z;
      }

      this->coneEdge[0].x = bottomX;
      this->coneEdge[0].y = 0.0f;
      this->coneEdge[0].z = bottomZ;
      this->coneEdge[1].x = topX;
      this->coneEdge[1].y = topY;
      this->coneEdge[1].z = topZ;
    }
    ++particle->elapsedFrames;
  }

  for (auto it = this->sparkParticles.begin(); it != this->sparkParticles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& particlePosition = (*it)->position;
    particlePosition.x = this->position[0];
    particlePosition.y = this->position[1];
    particlePosition.z = this->position[2];
    if (particle) {
      UpdateSparkParticle(particle, this->id, particle->elapsedFrames, particle->columnIndex);
    }
    this->UpdateParticleVertices(particle);
    ++particle->elapsedFrames;
  }
}

// INLINED
static __forceinline void RenderStripParticle(CParticle* particle) {
  if (particle && particle->columnIndex > 0) {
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
}

// OFFSET: 0x00B69D30
// FUNCTION: fn_46264
__forceinline void CHealEffect::RenderColumn(CParticle* particle) {
  RenderStripParticle(particle);
}

// OFFSET: 0x00B69DB0
// FUNCTION: fn_46265
__forceinline void CHealEffect::RenderCone(CParticle* particle) {
  RenderStripParticle(particle);
}

// OFFSET: 0x00B69B80
// FUNCTION: fn_46263
__forceinline void CHealEffect::RenderSpark(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 1.0f, false, true);
  }
}

// OFFSET: 0x00B69BC0
// FUNCTION: fn_19077
void CHealEffect::Render() {
  for (auto it = this->columnParticles.begin(); it != this->columnParticles.end(); ++it) {
    this->RenderColumn(*it);
  }

  for (auto it = this->coneParticles.begin(); it != this->coneParticles.end(); ++it) {
    this->RenderCone(*it);
  }

  for (auto it = this->sparkParticles.begin(); it != this->sparkParticles.end(); ++it) {
    this->RenderSpark(*it);
  }
}

// OFFSET: 0x00B69E30
// FUNCTION: fn_19078
void CHealEffect::RotateToCamera(EffectPoint* points) {
  const int yaw = 360 - static_cast<int>(g_modeMgr.GetGameMode()->camera->camera.yaw);
  const int pitch = (450 - static_cast<int>(g_modeMgr.GetGameMode()->camera->camera.pitch)) % 360;

  for (int i = 0; i < 4; ++i) {
    const float z = points[i].z;
    points[i].z = z * g_cosTable[pitch] - points[i].y * g_sinTable[pitch];
    points[i].y = points[i].y * g_cosTable[pitch] + z * g_sinTable[pitch];
  }

  for (int i = 0; i < 4; ++i) {
    const float x = points[i].x;
    points[i].x = x * g_cosTable[yaw] - points[i].z * g_sinTable[yaw];
    points[i].z = points[i].z * g_cosTable[yaw] + x * g_sinTable[yaw];
  }
}
