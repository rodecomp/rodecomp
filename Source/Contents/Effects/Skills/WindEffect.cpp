#include "Contents/Effects/Skills/WindEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {
  enum WindParticleFade : signed char {
    WIND_PARTICLE_FADE_IN = 0,
    WIND_PARTICLE_FADE_OUT = 1,
  };
}

// INLINED
static void TransformPoint(const matrix& transform, EffectPoint& result) {
  const float z = result.z;
  const float y = result.y;
  const float x = result.x;
  result.x = y * transform.v21;
  result.x += x * transform.v11;
  result.x += z * transform.v31;
  result.x += transform.v41;
  result.y = y * transform.v22;
  result.y += x * transform.v12;
  result.y += z * transform.v32;
  result.y += transform.v42;
  result.z = y * transform.v23;
  result.z += x * transform.v13;
  result.z += z * transform.v33;
  result.z += transform.v43;
}

// INLINED
static void TransformPoints(const matrix& transform, EffectPoint& first, EffectPoint& second) {
  {
    const float x = first.x;
    const float y = first.y;
    const float z = first.z;
    first.x = x * transform.values[0];
    first.x += y * transform.values[3];
    first.x += z * transform.values[6];
    first.x += transform.values[9];
    first.y = x * transform.values[1];
    first.y += y * transform.values[4];
    first.y += z * transform.values[7];
    first.y += transform.values[10];
    first.z = x * transform.values[2];
    first.z += y * transform.values[5];
    first.z += z * transform.values[8];
    first.z += transform.values[11];
  }
  {
    const float x = second.x;
    const float y = second.y;
    const float z = second.z;
    second.x = x * transform.values[0];
    second.x += y * transform.values[3];
    second.x += z * transform.values[6];
    second.x += transform.values[9];
    second.y = x * transform.values[1];
    second.y += y * transform.values[4];
    second.y += z * transform.values[7];
    second.y += transform.values[10];
    second.z = x * transform.values[2];
    second.z += y * transform.values[5];
    second.z += z * transform.values[8];
    second.z += transform.values[11];
  }
}

// OFFSET: 0x00730210
// FUNCTION: fn_07537
CWindEffect::CWindEffect() : CEffect(EF_WIND_EFFECT) {
}

// OFFSET: 0x00730410
// FUNCTION: fn_46086
__declspec(noinline) CWindEffect::~CWindEffect() {
}

// OFFSET: 0x00730510
// FUNCTION: fn_07539
void CWindEffect::Init() {
  const float step = static_cast<float>(this->arcLength) / 20.0f;
  for (int ring = 0; ring < this->ringCount; ++ring) {
    const int startAngle = std::ranges::max(rand() % 360, 0);
    const int maxAlpha = this->maxAlpha;
    const int alpha = maxAlpha == 0 ? 0 : std::ranges::max(rand() % maxAlpha, 0);
    for (int segment = 0; segment < 21; ++segment) {
      CParticle* particle = CreateParticle(&this->positionVector, 5);
      if (!particle) {
        continue;
      }
      particle->alpha = alpha;
      particle->SetColor(this->red, this->green, this->blue);
      particle->scale = this->particleScale;
      particle->animationParameter = 1 < this->ringCount ? this->height / static_cast<float>(this->ringCount - 1) * static_cast<float>(ring) : 0.0f;
      particle->speedParameter = this->angleSpeed;
      particle->angleParameter = this->arcLength;
      if (this->sourceBlend != -1) {
        particle->sourceBlend = this->sourceBlend;
      }
      if (this->destinationBlend != -1) {
        particle->destinationBlend = this->destinationBlend;
      }
      particle->SetTexture(this->textureName);
      particle->angle = static_cast<float>(segment) * step + static_cast<float>(startAngle);
      particle->animationState = WIND_PARTICLE_FADE_IN;
      particle->InitParticleQuad(particle->vertices);
      particle->effectId = this->id;
      particle->columnIndex = segment;
      particle->rowIndex = ring;
      particle->groupIndex = 1;
      this->particles.push_back(particle);
    }
  }
}

// OFFSET: 0x00730810
// FUNCTION: fn_07540
void CWindEffect::Close() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    FreeParticle(*it);
  }

  this->particles.clear();
}

// OFFSET: 0x00730850
// FUNCTION: fn_07541
void CWindEffect::Open() {
  this->Init();
}

// OFFSET: 0x00730860
// FUNCTION: fn_07542
void CWindEffect::ResetParticles() {
  this->Close();
  this->Init();
}

// OFFSET: 0x00730870
// FUNCTION: fn_07543
bool CWindEffect::IsAlive() {
  return this->ActorExists();
}

// OFFSET: 0x00730880
// FUNCTION: fn_07544
void CWindEffect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->UpdateParticleForProcess(*it);
  }
}

// OFFSET: 0x00731030
// FUNCTION: fn_07545
void CWindEffect::Render() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    this->RenderParticle(*it);
  }
}

// OFFSET: 0x00730C70
// FUNCTION: fn_46087
void CWindEffect::UpdateParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  switch (particle->animationState) {
  case WIND_PARTICLE_FADE_IN: {
    int alpha = particle->alpha + 1;
    if (this->maxAlpha <= alpha) {
      alpha = this->maxAlpha;
      particle->animationState = WIND_PARTICLE_FADE_OUT;
    }
    particle->alpha = alpha;
    break;
  }
  case WIND_PARTICLE_FADE_OUT: {
    int alpha = particle->alpha - 1;
    if (alpha <= 0) {
      alpha = 0;
      particle->animationState = WIND_PARTICLE_FADE_IN;
    }
    particle->alpha = alpha;
    break;
  }
  }

  float& angle = particle->angle;
  float nextAngle = particle->speedParameter + angle;
  if (nextAngle > 360.0f) {
    nextAngle -= 360.0f;
  }
  angle = nextAngle;

  const float cosine = ClientCos(angle / g_angleDivisor * 3.141592f);
  float sineValues[1] = {ClientSin(angle / g_angleDivisor * 3.141592f)};
  const float& sine = sineValues[0];

  EffectPoint points[4];
  const float scale = particle->scale;
  float* bottomValues = &points[0].x;
  float* topValues = &points[1].x;
  bottomValues[0] = scale * cosine + 0.0f;
  bottomValues[1] = scale * 0.0f - particle->animationParameter;
  bottomValues[2] = sine * scale + 0.0f;
  topValues[1] = this->width + bottomValues[1];
  topValues[0] = (cosine + 0.0f) * this->width + bottomValues[0];
  topValues[2] = (sine + 0.0f) * this->width + bottomValues[2];

  matrix transform;
  transform.MakeXRotation(this->rotation.x / g_angleDivisor * 3.141592f);
  transform.AppendZRotation(this->rotation.z / g_angleDivisor * 3.141592f);
  transform.AppendTranslate(this->position);

  TransformPoints(transform, points[0], points[1]);
  const EffectPoint& bottom = points[0];
  const EffectPoint& top = points[1];
  particle->vertices[1].y = top.y;
  particle->vertices[3].x = bottom.x;
  particle->vertices[1].z = top.z;
  particle->vertices[3].y = bottom.y;
  particle->vertices[1].x = top.x;
  particle->vertices[3].z = bottom.z;

  if (particle->columnIndex != 0) {
    particle->vertices[0].x = this->lastPoints[1].x;
    particle->vertices[0].y = this->lastPoints[1].y;
    particle->vertices[0].z = this->lastPoints[1].z;
    particle->vertices[2].x = this->lastPoints[0].x;
    particle->vertices[2].y = this->lastPoints[0].y;
    particle->vertices[2].z = this->lastPoints[0].z;
  }

  this->lastPoints[0].x = bottom.x;
  this->lastPoints[0].y = bottom.y;
  this->lastPoints[0].z = bottom.z;
  this->lastPoints[1].x = top.x;
  this->lastPoints[1].y = top.y;
  this->lastPoints[1].z = top.z;
}

// INLINED
__forceinline void CWindEffect::UpdateParticleForProcess(CParticle* particle) {
  if (!particle) {
    return;
  }

  this->UpdateParticleAlpha(particle);

  float& angle = particle->angle;
  float nextAngle = particle->speedParameter + angle;
  if (nextAngle > 360.0f) {
    nextAngle -= 360.0f;
  }
  angle = nextAngle;

  const float cosine = ClientCos(angle / g_angleDivisor * 3.141592f);
  float sineValues[1] = {ClientSin(angle / g_angleDivisor * 3.141592f)};
  const float& sine = sineValues[0];

  EffectPoint points[4];
  const float scale = particle->scale;
  float& bottomX = points[0].x;
  float& bottomY = points[0].y;
  float& bottomZ = points[0].z;
  bottomX = scale * cosine + 0.0f;
  bottomY = scale * 0.0f - particle->animationParameter;
  bottomZ = sine * scale + 0.0f;
  points[1].x = (cosine + 0.0f) * this->width + bottomX;
  points[1].y = this->width + bottomY;
  points[1].z = (sine + 0.0f) * this->width + bottomZ;

  const float& rotationX = this->rotation.x;
  const float& rotationZ = this->rotation.z;
  matrix transform;
  transform.MakeXRotation(rotationX / g_angleDivisor * 3.141592f);
  transform.AppendZRotation(rotationZ / g_angleDivisor * 3.141592f);
  transform.AppendTranslate(this->position);

  for (int i = 0; i < 2; ++i) {
    TransformPoint(transform, points[i]);
  }
  const EffectPoint& bottom = points[0];
  const EffectPoint& top = points[1];
  RenderVertex& vertex1 = particle->vertices[1];
  RenderVertex& vertex3 = particle->vertices[3];
  vertex3.z = bottom.z;
  vertex1.y = top.y;
  vertex3.x = bottom.x;
  vertex1.z = top.z;
  vertex3.y = bottom.y;
  vertex1.x = top.x;

  if (particle->columnIndex != 0) {
    const EffectPoint& previousTop = this->lastPoints[1];
    const EffectPoint& previousBottom = this->lastPoints[0];
    particle->vertices[0].x = previousTop.x;
    particle->vertices[0].y = previousTop.y;
    particle->vertices[0].z = previousTop.z;
    particle->vertices[2].x = previousBottom.x;
    particle->vertices[2].y = previousBottom.y;
    particle->vertices[2].z = previousBottom.z;
  }

  auto storeLast = [&]() {
    this->lastPoints[0].x = bottom.x;
    this->lastPoints[0].y = bottom.y;
    this->lastPoints[0].z = bottom.z;
    this->lastPoints[1].x = top.x;
    this->lastPoints[1].y = top.y;
    this->lastPoints[1].z = top.z;
  };
  storeLast();
}

// OFFSET: 0x007310E0
// FUNCTION: fn_46088
__forceinline void CWindEffect::RenderParticle(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int texPart = particle->columnIndex;
  if (texPart <= 0) {
    return;
  }

  ParticleQuad quad;
  quad.unused = false;
  quad.depth = true;
  quad.top = 0.0f;
  quad.bottom = 1.0f;
  quad.billboard = true;
  quad.left = static_cast<float>(texPart - 1) / 21.0f;
  quad.right = static_cast<float>(texPart) / 21.0f;
  particle->Render(quad);
}

// OFFSET: 0x00731160
// FUNCTION: fn_46089
void CWindEffect::UpdateParticleAlpha(CParticle* particle) {
  if (!particle) {
    return;
  }

  switch (particle->animationState) {
  case WIND_PARTICLE_FADE_IN: {
    int alpha = particle->alpha + 1;
    if (this->maxAlpha <= alpha) {
      alpha = this->maxAlpha;
      particle->animationState = WIND_PARTICLE_FADE_OUT;
    }
    particle->alpha = alpha;
    break;
  }
  case WIND_PARTICLE_FADE_OUT: {
    int alpha = particle->alpha - 1;
    if (alpha <= 0) {
      alpha = 0;
      particle->animationState = WIND_PARTICLE_FADE_IN;
    }
    particle->alpha = alpha;
    break;
  }
  }
}
