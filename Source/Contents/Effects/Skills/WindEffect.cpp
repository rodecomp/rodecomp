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
static void TransformPoint(EffectPoint& result, const EffectPoint& point, const matrix& transform) {
  result.x = point.x * transform.v11 + point.y * transform.v21 + point.z * transform.v31 + transform.v41;
  result.y = point.x * transform.v12 + point.y * transform.v22 + point.z * transform.v32 + transform.v42;
  result.z = point.x * transform.v13 + point.y * transform.v23 + point.z * transform.v33 + transform.v43;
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
    this->UpdateParticle(*it);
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
__forceinline void CWindEffect::UpdateParticle(CParticle* particle) {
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
  EffectPoint& base = points[0];
  EffectPoint& edge = points[1];
  const float scale = particle->scale;
  const vector3d start = {cosine * scale + 0.0f, 0.0f * scale - particle->animationParameter, sine * scale + 0.0f};
  base.x = start.x;
  base.y = start.y;
  base.z = start.z;
  const vector3d end = {this->width * (cosine + 0.0f) + start.x, this->width + start.y, this->width * (sine + 0.0f) + start.z};
  edge.x = end.x;
  edge.y = end.y;
  edge.z = end.z;

  matrix transform;
  transform.MakeXRotation(this->rotation.x / g_angleDivisor * 3.141592f);
  transform.AppendZRotation(this->rotation.z / g_angleDivisor * 3.141592f);
  transform.AppendTranslate(this->position);

  TransformPoint(points[2], points[0], transform);
  TransformPoint(points[3], points[1], transform);
  const EffectPoint& bottom = points[2];
  const EffectPoint& top = points[3];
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
