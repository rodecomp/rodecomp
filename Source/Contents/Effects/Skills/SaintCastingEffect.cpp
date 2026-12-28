#include "Contents/Effects/Skills/SaintCastingEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Actors/Pc.h"
#include "Contents/World/World.h"
#include "Utility/Math/AffineMatrix.h"

// OFFSET: 0x00B74DD0
// FUNCTION: fn_46163
CSaintCastingEffect::CSaintCastingEffect() : CEffect(EF_NONE) {
}

// OFFSET: 0x00B74E70
// FUNCTION: fn_46160
CSaintCastingEffect::~CSaintCastingEffect() {
}

// OFFSET: 0x00B754F0
// FUNCTION: fn_46266
void CSaintCastingEffect::SetRingColor(CParticle* particle, int effectId) {
  switch (effectId) {
  case EF_BEGINSPELL:
    particle->SetColor(255, 255, 170);
    break;
  case EF_COUPLECASTING:
  case EF_HOMUNCASTING:
    particle->SetColor(255, 89, 182);
    break;
  case EF_BLUECASTING:
    particle->SetColor(100, 100, 255);
    break;
  case EF_DARKCASTING:
  case EF_DARKCASTING2:
    particle->SetColor(50, 50, 50);
    break;
  case EF_GREENCASTING:
    particle->SetColor(100, 255, 100);
    break;
  }
}

// OFFSET: 0x00B755A0
// FUNCTION: fn_46267
void CSaintCastingEffect::InitializeRing(CParticle* particle, int effectId) {
  particle->angleParameter = 360;
  particle->scale = 4.1f;
  particle->phaseParameter = 80;
  particle->animationParameter = 0.0f;
  const int row = particle->rowIndex;
  particle->angle = static_cast<float>((row + 2) * 90 % 360);

  switch (effectId) {
  case EF_COUPLECASTING:
    particle->alpha += (3 - row) * 45;
    particle->speedParameter = 20.0f - static_cast<float>(row);
    break;
  case EF_AURABLADE:
    particle->alpha = 0;
    particle->elapsedFrames = -5 * row;
    particle->speedParameter = 15.0f - static_cast<float>(row);
    break;
  case EF_BEGINSPELL:
  case EF_BEGINSPELL6:
  case EF_BLUECASTING:
  case EF_DARKCASTING:
  case EF_HOMUNCASTING:
  case EF_DARKCASTING2:
  case EF_GREENCASTING:
    particle->alpha = 0;
    particle->elapsedFrames = -5 * row;
    particle->speedParameter = 20.0f - static_cast<float>(row);
    break;
  }
}

// OFFSET: 0x00B74F50
// FUNCTION: fn_19161
void CSaintCastingEffect::AddRing(const char* texture, int alpha) {
  for (int ring = 0; ring < 4; ++ring) {
    for (int segment = 0; segment < 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }

      particle->effectId = this->id;
      particle->columnIndex = segment;
      particle->rowIndex = ring;
      particle->groupIndex = 1;
      particle->SetTexture(texture);
      particle->alpha = alpha;
      this->InitializeRing(particle, this->id);

      this->SetRingColor(particle, this->id);

      particle->InitParticleQuad(particle->vertices);
      this->particles.push_back(particle);
    }
  }
}

// OFFSET: 0x00B75270
// FUNCTION: fn_19162
void CSaintCastingEffect::Close() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00B75170
// FUNCTION: fn_51855
void CSaintCastingEffect::AddRings() {
  switch (this->id) {
  case EF_BEGINSPELL:
    this->AddRing("effect\\ring_yellow.tga", 0);
    this->AddRing("effect\\ring_yellow.tga", 0);
    break;
  case EF_AURABLADE:
    this->AddRing("effect\\ring_white.tga", 0);
    this->AddRing("effect\\ring_yellow.tga", 0);
    break;
  case EF_BLUECASTING:
    this->AddRing("effect\\ring_blue.tga", 0);
    this->AddRing("effect\\ring_blue.tga", 0);
    break;
  case EF_COUPLECASTING:
  case EF_HOMUNCASTING:
    this->AddRing("effect\\ring_red.tga", 45);
    this->AddRing("effect\\ring_red.tga", 25);
    break;
  case EF_DARKCASTING:
  case EF_DARKCASTING2:
    this->AddRing("effect\\ring_black.tga", 0);
    this->AddRing("effect\\ring_black.tga", 0);
    break;
  case EF_BEGINSPELL6:
  case EF_GREENCASTING:
    this->AddRing("effect\\ring_white.tga", 0);
    this->AddRing("effect\\ring_white.tga", 0);
    break;
  }
}

// OFFSET: 0x00B75490
// FUNCTION: fn_51856
void CSaintCastingEffect::SetEffectLifetime() {
  switch (this->id) {
  case EF_BEGINSPELL:
  case EF_BEGINSPELL6:
    this->effectLifetime = 56;
    break;
  case EF_COUPLECASTING:
    this->effectLifetime = 1000;
    break;
  case EF_AURABLADE:
  case EF_DARKCASTING:
  case EF_HOMUNCASTING:
  case EF_DARKCASTING2:
  case EF_GREENCASTING:
    this->effectLifetime = 60;
    break;
  }
}

// OFFSET: 0x00B752B0
// FUNCTION: fn_19163
void CSaintCastingEffect::Open() {
  CWorld* world = g_modeMgr.GetGameMode()->scene;
  const vector3d& player = world->player->placement.position;

  switch (this->id) {
  case EF_BEGINSPELL:
  case EF_BEGINSPELL6:
  case EF_COUPLECASTING:
  case EF_BLUECASTING:
  case EF_DARKCASTING:
  case EF_HOMUNCASTING:
  case EF_GREENCASTING:
    g_soundMgr->PlayWave("effect\\EF_BeginSpell.wav", this->positionVector.x - player.x, 0.0f, this->positionVector.z - player.z, 250, 40, 1.0f, 0);
    break;
  }

  this->AddRings();
  this->SetEffectLifetime();
}

// OFFSET: 0x00B756A0
// FUNCTION: fn_19164
bool CSaintCastingEffect::IsAlive() {
  return !this->IsFinished();
}

// INLINED
template <int Site>
static inline int UpdateSaintState(CSaintCastingEffect* self, CParticle* particle) {
int tilt = particle->phaseParameter - 1;
float scale = particle->scale + 0.07f;
int alpha = particle->alpha;
if (tilt < 10) {
  tilt = 10;
  alpha = 0;
}

if (scale >= 4.0f) {
  alpha -= 3;
  if (alpha <= 0) {
    alpha = 0;
    if (self->effectLifetime - 30 > particle->elapsedFrames) {
      tilt = self->id == EF_AURABLADE ? 64 : 74;
      scale = 3.37f;
    }
  }
} else if (self->id == EF_AURABLADE) {
  alpha += 5;
} else {
  alpha += 10;
}

particle->scale = scale;
particle->phaseParameter = tilt;
particle->alpha = alpha;

  return tilt;
}

// INLINED
template <int Site>
static inline void BuildSaintVertices(CSaintCastingEffect* self, CParticle* particle, int tilt) {
const int ring = particle->rowIndex;
const int wave =
  ring < 2 ? (ring * 90 + particle->elapsedFrames) % 360 : (ring * 45 + particle->elapsedFrames) * 2 % 360;
const int segment = particle->columnIndex;
const float radius =
  particle->speedParameter * g_sinTable[segment * 9] * 0.3f * g_sinTable[wave] + particle->speedParameter;
const int angle = static_cast<int>(static_cast<int>(particle->angleParameter / 20.0f) * segment + particle->angle) % 360;
const float offsetX = radius * g_cosTable[tilt] * g_cosTable[angle];
const float height = radius * g_sinTable[tilt];
const float offsetZ = radius * g_cosTable[tilt] * g_sinTable[angle];

vector3d points[2];
vector3d& inner = points[0];
vector3d& outer = points[1];
RenderVertex& vertex0 = particle->vertices[0];
RenderVertex& vertex1 = particle->vertices[1];
RenderVertex& vertex2 = particle->vertices[2];
RenderVertex& vertex3 = particle->vertices[3];
const vector3d start(g_cosTable[angle] * particle->scale, 0.0f, g_sinTable[angle] * particle->scale);
inner = start;
vertex3.x = inner.x;
vertex3.y = inner.y;
vertex3.z = inner.z;
outer = vector3d(start.x + offsetX, start.y - height, start.z + offsetZ);
vertex1.x = outer.x;
vertex1.y = outer.y;
vertex1.z = outer.z;
if (segment != 0) {
  vertex0.x = self->lastPoints[1].x;
  vertex0.y = self->lastPoints[1].y;
  vertex0.z = self->lastPoints[1].z;
  vertex2.x = self->lastPoints[0].x;
  vertex2.y = self->lastPoints[0].y;
  vertex2.z = self->lastPoints[0].z;
}

self->lastPoints[0] = inner;
self->lastPoints[1] = outer;
}

// OFFSET: 0x00B75960
// FUNCTION: fn_46268
void CSaintCastingEffect::UpdateParticle(CParticle* particle) {
  if (!particle || particle->elapsedFrames <= 0) {
    return;
  }

  const int tilt = UpdateSaintState<1>(this, particle);
  BuildSaintVertices<1>(this, particle, tilt);
}

// OFFSET: 0x00B756B0
// FUNCTION: fn_19165
void CSaintCastingEffect::OnProcess() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    CParticle* particle = *it;
    vector3d& position = (*it)->position;
    position = this->positionVector;
    if (particle && particle->elapsedFrames > 0) {
      const int tilt = UpdateSaintState<0>(this, particle);
      BuildSaintVertices<0>(this, particle, tilt);
    }

    ++particle->elapsedFrames;
  }
}

// OFFSET: 0x00B75C70
// FUNCTION: fn_46269
void CSaintCastingEffect::RenderParticle(CParticle* particle) {
  if (!particle || particle->columnIndex <= 0) {
    return;
  }

  if (this->id == EF_DARKCASTING || this->id == EF_DARKCASTING2) {
    particle->destinationBlend = 6;
  }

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

// OFFSET: 0x00B75BB0
// FUNCTION: fn_19166
void CSaintCastingEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}
