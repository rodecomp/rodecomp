#include "Contents/Effects/Skills/StarEmperorEffect.h"

#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectPoint.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

// INLINED
static void SetParticleIndices(CParticle& particle, int group, int column, int row) {
  particle.columnIndex = column;
  particle.rowIndex = row;
  particle.groupIndex = group;
}

// OFFSET: 0x0072BBE0
// FUNCTION: fn_07474
CStarEmperorEffect::CStarEmperorEffect() : CEffect(EF_NONE), sphere(), rings() {
}

// OFFSET: 0x0072BC80
// FUNCTION: fn_46128
__declspec(noinline) CStarEmperorEffect::~CStarEmperorEffect() {
}

// INLINED
static vector3d TransformPoint(const matrix& transform, const vector3d& point) {
  vector3d result;
  result.x = point.x * transform.values[0] + point.y * transform.values[3] + point.z * transform.values[6] + transform.values[9];
  result.y = point.x * transform.values[1] + point.y * transform.values[4] + point.z * transform.values[7] + transform.values[10];
  result.z = point.x * transform.values[2] + point.y * transform.values[5] + point.z * transform.values[8] + transform.values[11];
  return result;
}

// OFFSET: 0x0072BD80
// FUNCTION: fn_46129
__forceinline void CStarEmperorEffect::BuildRings() {
  for (int i = 0; i < 10; ++i) {
    CParticle* particle = CreateParticle(&this->positionVector, 0x201);
    particle->effectId = this->id;
    SetParticleIndices(*particle, 1, i, 0);
    particle->SetTexture("effect\\star_emperor\\ring_white.tga");
    particle->phaseParameter = 36;
    this->rings.push_back(particle);
  }
}

// OFFSET: 0x0072BE20
// FUNCTION: fn_07476
void CStarEmperorEffect::BuildSphere() {
  for (int row = 0; row < 6; ++row) {
    const float top = static_cast<float>(row) * 0.16666667f;
    const float bottom = static_cast<float>(row + 1) * 0.16666667f;
    const float topPitch = (static_cast<float>(row) * 30.0f - g_cameraYawOffset) / 180.0f * 3.141592f;
    const float bottomPitch = (static_cast<float>(row + 1) * 30.0f - g_cameraYawOffset) / 180.0f * 3.141592f;

    for (int column = 0; column < 12; ++column) {
      CParticle* particle = CreateParticle(&this->positionVector, 1);
      particle->SetTexture("effect\\star_emperor\\boom.tga");

      float leftYaw = static_cast<float>(column);
      const float left = leftYaw * 0.083333336f;
      float u0 = left;
      if (u0 < 0.0f) {
        u0 = 0.0f;
      } else if (u0 > 1.0f) {
        u0 = 1.0f;
      } else {
        u0 = left;
      }
      particle->vertices[0].u = u0;
      float v0 = top;
      if (v0 < 0.0f) {
        v0 = 0.0f;
      } else if (v0 > 1.0f) {
        v0 = 1.0f;
      } else {
        v0 = top;
      }
      particle->vertices[0].v = v0;
      float rightYaw = static_cast<float>(column + 1);
      const float right = rightYaw * 0.083333336f;
      float u1 = right;
      if (u1 < 0.0f) {
        u1 = 0.0f;
      } else if (u1 > 1.0f) {
        u1 = 1.0f;
      } else {
        u1 = right;
      }
      particle->vertices[1].u = u1;
      float v1 = top;
      if (v1 < 0.0f) {
        v1 = 0.0f;
      } else if (v1 > 1.0f) {
        v1 = 1.0f;
      } else {
        v1 = top;
      }
      particle->vertices[1].v = v1;
      float u2 = left;
      if (u2 < 0.0f) {
        u2 = 0.0f;
      } else if (u2 > 1.0f) {
        u2 = 1.0f;
      } else {
        u2 = left;
      }
      particle->vertices[2].u = u2;
      float v2 = bottom;
      if (v2 < 0.0f) {
        v2 = 0.0f;
      } else if (v2 > 1.0f) {
        v2 = 1.0f;
      } else {
        v2 = bottom;
      }
      particle->vertices[2].v = v2;
      float u3 = right;
      if (u3 < 0.0f) {
        u3 = 0.0f;
      } else if (u3 > 1.0f) {
        u3 = 1.0f;
      } else {
        u3 = right;
      }
      particle->vertices[3].u = u3;
      float v3 = bottom;
      if (v3 < 0.0f) {
        v3 = 0.0f;
      } else if (v3 > 1.0f) {
        v3 = 1.0f;
      } else {
        v3 = bottom;
      }
      particle->vertices[3].v = v3;

      matrix corners[4];
      corners[0].MakeXRotation(topPitch);
      leftYaw = leftYaw * -30.0f / 180.0f * 3.141592f;
      corners[0].AppendYRotation(leftYaw);
      corners[1].MakeXRotation(topPitch);
      rightYaw = rightYaw * -30.0f / 180.0f * 3.141592f;
      corners[1].AppendYRotation(rightYaw);
      corners[2].MakeXRotation(bottomPitch);
      corners[2].AppendYRotation(leftYaw);
      corners[3].MakeXRotation(bottomPitch);
      corners[3].AppendYRotation(rightYaw);

      const vector3d point = {0.0f, 0.0f, -1.0f};
      for (int i = 0; i < 4; ++i) {
        const vector3d position = TransformPoint(corners[i], point);
        particle->vertices[i].x = position.x;
        particle->vertices[i].y = position.y;
        particle->vertices[i].z = position.z;
      }

      this->sphere.push_back(particle);
    }
  }
}

// OFFSET: 0x0072C420
// FUNCTION: fn_07477
void CStarEmperorEffect::Close() {
  for (auto it = this->sphere.begin(); it != this->sphere.end(); ++it) {
    FreeParticle(*it);
  }

  this->sphere.clear();

  for (auto it = this->rings.begin(); it != this->rings.end(); ++it) {
    FreeParticle(*it);
  }

  this->rings.clear();
}

// OFFSET: 0x0072C490
// FUNCTION: fn_07478
void CStarEmperorEffect::Open() {
  this->effectLifetime = this->id != EF_STAR_EMPEROR ? 30 : 60;
  this->BuildSphere();

  this->BuildRings();
}

// OFFSET: 0x0072C540
// FUNCTION: fn_07479
void CStarEmperorEffect::InitEvents() {
  if (this->id == EF_STAR_EMPEROR) {
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\wizard_fire_pillar_a.wav", 1, 0);
    this->AddEvent(EFFECT_EVENT_SOUND, "effect\\wizard_fire_pillar_b.wav", 31, 0);
  }
}

// OFFSET: 0x0072C580
// FUNCTION: fn_07480
bool CStarEmperorEffect::IsAlive() {
  return !this->IsFinished();
}

// OFFSET: 0x0072C590
// FUNCTION: fn_07481
void CStarEmperorEffect::UpdateRing(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int column = particle->columnIndex;
  const int startAngle = particle->phaseParameter * column;
  const int endAngle = (column + 1) * particle->phaseParameter;
  int step = particle->elapsedFrames + 1;
  if (this->id == EF_STAR_EMPEROR) {
    const int half = this->effectLifetime / 2;
    step = half > particle->elapsedFrames ? half - particle->elapsedFrames : particle->elapsedFrames - half;
  }

  float inner = 0.0f;
  const float acceleration = -(1.75f / static_cast<float>(this->effectLifetime));
  const float outer = acceleration * 0.5f * static_cast<float>((step + 1) * step / 2) + static_cast<float>(step) * 1.75f;
  if (outer > 12.0f) {
    inner = outer - 12.0f;
  }

  EffectPoint corners[4];
  corners[0].x = g_cosTable[startAngle] * outer;
  corners[0].y = g_sinTable[startAngle] * outer;
  corners[0].z = 0.0f;
  corners[1].x = g_cosTable[endAngle] * outer;
  corners[1].y = g_sinTable[endAngle] * outer;
  corners[1].z = 0.0f;
  corners[2].x = g_cosTable[startAngle] * inner;
  corners[2].y = g_sinTable[startAngle] * inner;
  corners[2].z = 0.0f;
  corners[3].x = g_cosTable[endAngle] * inner;
  corners[3].y = g_sinTable[endAngle] * inner;
  corners[3].z = 0.0f;

  for (int i = 0; i < 4; ++i) {
    RenderVertex& vertex = particle->vertices[i];
    vertex.x = corners[i].x;
    vertex.y = corners[i].y;
    vertex.z = corners[i].z;
  }

  matrix rotation;
  rotation.MakeXRotation(1.570796f);
  particle->transform = rotation;

  if (this->id == EF_STAR_EMPEROR) {
    const int quarter = this->effectLifetime / 4;
    if (quarter > step) {
      particle->alpha = step * (255 / quarter);
    } else {
      particle->alpha = (this->effectLifetime - step) * (255 / quarter);
    }
  } else {
    const int half = this->effectLifetime / 2;
    if (half > particle->elapsedFrames) {
      particle->alpha = step * (255 / half);
    } else {
      particle->alpha = (this->effectLifetime - step) * (255 / half);
    }
  }

  particle->position.x = this->position[0];
  particle->position.y = this->position[1];
  particle->position.z = this->position[2];
}

// OFFSET: 0x0072C830
// FUNCTION: fn_07482
void CStarEmperorEffect::OnProcess() {
  for (std::vector<CParticle*>::iterator it = this->sphere.begin(); it != this->sphere.end(); ++it) {
    this->UpdateSphereParticle(*it);

    ++(*it)->elapsedFrames;
  }

  for (std::vector<CParticle*>::iterator it = this->rings.begin(); it != this->rings.end(); ++it) {
    this->UpdateRing(*it);
    ++(*it)->elapsedFrames;
  }
}

// OFFSET: 0x0072CAA0
// FUNCTION: fn_46130
__forceinline void CStarEmperorEffect::UpdateSphereParticle(CParticle* particle) {
  if (particle) {
    const int frame = particle->elapsedFrames;
    int step = frame + 1;
    if (this->id == EF_STAR_EMPEROR) {
      const int half = this->effectLifetime / 2;
      if (half > frame) {
        step = half - frame;
      } else {
        step = frame - half;
      }
    }

    const float acceleration = -(1.15f / static_cast<float>(this->effectLifetime));
    const float size = acceleration * 0.5f * static_cast<float>((step + 1) * step / 2) + static_cast<float>(step) * 1.15f;
    matrix scale;
    scale.SetScale(size, size, size);
    matrix rotation;
    rotation.MakeYRotation(static_cast<float>(step) * 3.0f / 180.0f * 3.141592f);
    matrix result;
    result.Compose(scale, rotation);
    particle->transform = result;

    if (this->id == EF_STAR_EMPEROR) {
      const int quarter = this->effectLifetime / 4;
      particle->alpha = (quarter > step ? step : this->effectLifetime - step) * (255 / quarter);
    } else {
      const int half = this->effectLifetime / 2;
      const int fade = 255 / half;
      if (half > particle->elapsedFrames) {
        particle->alpha = step * fade;
      } else {
        particle->alpha = (this->effectLifetime - step) * fade;
      }
    }

    particle->position.x = this->position[0];
    particle->position.y = this->position[1];
    particle->position.z = this->position[2];
  }
}

// OFFSET: 0x0072CC60
// FUNCTION: fn_46131
__forceinline void CStarEmperorEffect::RenderRing(CParticle* particle) {
  if (particle) {
    particle->Render(false, 0.0f, 1.0f, 0.0f, 0.25f, false, true);
  }
}

// OFFSET: 0x0072CCA0
// FUNCTION: fn_07483
void CStarEmperorEffect::Render() {
  for (auto it = this->sphere.begin(); it != this->sphere.end(); ++it) {
    this->RenderSphereParticle(*it);
  }

  for (auto it = this->rings.begin(); it != this->rings.end(); ++it) {
    this->RenderRing(*it);
  }
}

// OFFSET: 0x0072CD60
// FUNCTION: fn_46132
__forceinline void CStarEmperorEffect::RenderSphereParticle(CParticle* particle) {
  if (particle) {
    particle->Render(false, particle->vertices[0].v, particle->vertices[3].v, particle->vertices[0].u, particle->vertices[3].u, false, true);
  }
}
