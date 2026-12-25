#include "Contents/Effects/Particles/ParticlePool.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Projection/RendererViewport.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"

// INLINED
static __forceinline float ToRadians(float degrees) {
  return (degrees / 180.0f) * 3.141592f;
}

// OFFSET: 0x00B3F630
// FUNCTION: fn_18830
CParticle::CParticle(vector3d position, int flags) : flags(flags), position(position), motionVelocity{0.0f, 0.0f, 0.0f} {
  this->submit = SubmitParticlePrimitive;
  this->Reset();
}

// OFFSET: 0x00B3F950
// FUNCTION: fn_18831
__declspec(noinline) CParticle::~CParticle() {
}

// OFFSET: 0x00B3F990
// FUNCTION: fn_18833
void CParticle::Reset() {
  this->red = 0xFF;
  this->green = 0xFF;
  this->blue = 0xFF;
  this->scale = 1.0f;
  this->speedParameter = 0;
  this->texture = nullptr;
  this->alpha = 0xFF;
  this->angle = 0;
  this->life = 0;
  this->auxiliaryParameter = 0;
  this->auxiliaryIndex = 0;
  this->elapsedFrames = 0;
  this->renderOptions = 0;
  this->offset = vector3d{0.0f, 0.0f, 0.0f};
  this->sourceBlend = 5;
  this->destinationBlend = 2;
  this->primitive = RenderPrimitive();
  this->transform.Identity();
  this->depthOffset = 0;

  for (int i = 0; i < 4; ++i) {
    RenderVertex& vertex = this->vertices[i];
    vertex.x = 0;
    vertex.y = 0;
    vertex.z = 0;
    this->corners[i] = vector3d{0.0f, 0.0f, 0.0f};
  }

  this->InitParticleQuad(this->vertices);
  this->submit = SubmitParticlePrimitive;
}

// OFFSET: 0x00B3FBF0
// FUNCTION: fn_18834
void ParticleUnused420() {
}

// OFFSET: 0x00B3FC00
// FUNCTION: fn_18835
void ParticleUnused421() {
}

// OFFSET: 0x00B3FC10
// FUNCTION: fn_18836
void CParticle::SetQuad(RenderVertex* vertices, float top, float bottom, float left, float right) {
  const std::uint32_t color = ((this->alpha << 8 | this->red) << 8 | this->green) << 8 | this->blue;
  constexpr int quadVertexCount = sizeof(this->vertices) / sizeof(this->vertices[0]);
  for (int i = 0; i < quadVertexCount; ++i) {
    vertices[i].diffuse = color;
  }

  vertices[0].u = left;
  vertices[0].v = top;
  vertices[1].v = top;
  vertices[1].u = right;
  vertices[2].u = left;
  vertices[2].v = bottom;
  vertices[3].u = right;
  vertices[3].v = bottom;
}

// OFFSET: 0x00B3FC80
// FUNCTION: fn_18837
void CParticle::InitParticleQuad(RenderVertex* vertices) {
  constexpr int quadVertexCount = sizeof(this->vertices) / sizeof(this->vertices[0]);
  for (int i = 0; i < quadVertexCount; ++i) {
    vertices[i].x = (i % 2 == 0) ? -1.0f : 1.0f;
    vertices[i].y = (i < 2) ? 1.0f : -1.0f;
    vertices[i].z = 1.0f;
  }
}

// OFFSET: 0x00B3FCE0
// FUNCTION: fn_18838
void CParticle::Render(const ParticleQuad& quad) {
  this->Render(quad.billboard, quad.top, quad.bottom, quad.left, quad.right, quad.unused, quad.depth);
}

// OFFSET: 0x00B3FD10
// FUNCTION: fn_18839
void CParticle::Render(bool billboard, float top, float bottom, float left, float right, bool unused, bool depth) {
  bool shaped = false;
  for (int i = 0; i < 4; ++i) {
    if (this->vertices[i].x != 0.0f || this->vertices[i].y != 0.0f || this->vertices[i].z != 0.0f) {
      shaped = true;
    }
  }

  if (!shaped) {
    return;
  }

  this->SetQuad(this->vertices, top, bottom, left, right);
  for (int i = 0; i < 4; ++i) {
    this->primitive.vertices[i] = this->vertices[i];
  }

  RenderVertex* output = this->primitive.vertices;
  const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
  matrix world;
  if (!billboard) {
    matrix translation;
    translation.Identity();
    translation.MakeTranslate(this->position.x, this->position.y, this->position.z);
    matrix rotation;
    rotation.Identity();
    rotation.AppendYRotation(ToRadians(g_modeMgr.GetGameMode()->camera->camera.yaw));
    matrix facing;
    facing.Compose(rotation, translation);
    matrix placed;
    placed.Compose(this->transform, facing);
    world.Compose(placed, view);
  } else {
    world.Compose(this->transform, view);
  }

  for (int i = 0; i < 4; ++i) {
    RenderVertex& vertex = output[i];
    vector3d point = {vertex.x, vertex.y, vertex.z};
    g_renderer->Project(&point.x, world.values, vertex);
    vertex.rhw += this->depthOffset;
    if (0.0f > vertex.rhw) {
      return;
    }

    float z = 0.0f;
    if (depth) {
      z = RhwToDepth(vertex.rhw);
    }
    vertex.z = z;
  }

  this->primitive.texture = this->texture;
  this->primitive.sourceBlend = this->sourceBlend;
  this->primitive.destinationBlend = this->destinationBlend;
  g_renderer->Submit(&this->primitive, this->flags);
}

// OFFSET: 0x00B40100
// FUNCTION: fn_18840
void ParticleUnused422() {
}

// OFFSET: 0x00B40110
// FUNCTION: fn_18841
void ParticleUnused423() {
}

// OFFSET: 0x00B40120
// FUNCTION: fn_18842
void CParticle::SetColor(short redValue, short greenValue, short blueValue) {
  if (redValue != -1) {
    this->red = redValue;
  }
  if (greenValue != -1) {
    this->green = greenValue;
  }
  if (blueValue != -1) {
    this->blue = blueValue;
  }
}

// OFFSET: 0x00B40160
// FUNCTION: fn_18843
void CParticle::SetTexture(const char* name) {
  this->texture = g_texMgr.Load(name, 0, false, true, false);
}

// OFFSET: 0x00B40190
// FUNCTION: fn_18844
void CParticle::SetTexture(std::string name) {
  this->texture = g_texMgr.Load(name.c_str(), 0, false, true, false);
}

// OFFSET: 0x00B40200
// FUNCTION: fn_18845
void CParticle::SetRenderFlag(unsigned char value) {
  this->primitive.depthTest = value;
}

// OFFSET: 0x00B40210
// FUNCTION: fn_18846
void SubmitParticlePrimitive(RenderCommand* primitive, int flags) {
  static_cast<CRendererDX9*>(g_renderer)->Submit(primitive, flags);
}

// OFFSET: 0x00B402F0
// FUNCTION: fn_18849
ParticlePool::ParticlePool() {
  this->DeactivateAll();
}

// OFFSET: 0x00B40560
// FUNCTION: fn_18851
ParticlePool::~ParticlePool() {
  this->Clear();
}

// OFFSET: 0x00B40740
// FUNCTION: fn_18854
CParticle* ParticlePool::Acquire() {
  if (this->active >= this->particles.size()) {
    return nullptr;
  }

  CParticle* particle = nullptr;
  auto it = this->particles.begin();
  for (; it != this->particles.end(); ++it) {
    auto entry = *it;
    if (!entry.second) {
      break;
    }
  }

  if (it != this->particles.end()) {
    particle = it->first;
    it->second = true;
    ++this->active;
  }

  return particle;
}

// OFFSET: 0x00B407A0
// FUNCTION: fn_18855
void ParticlePool::Clear() {
  this->particles.clear();
  this->active = 0;
}

// OFFSET: 0x00B407F0
// FUNCTION: fn_18856
void ParticlePool::Release(CParticle* particle) {
  if (this->particles.find(particle) != this->particles.end() && this->particles[particle] == true) {
    --this->active;
    this->particles[particle] = false;
  }
}

// OFFSET: 0x00B40850
// FUNCTION: fn_45932
void ParticlePool::DeactivateAll() {
  for (auto it = this->particles.begin(); it != this->particles.end(); it++) {
    it->second = false;
  }
  this->active = 0;
}

// OFFSET: 0x00B40890
// FUNCTION: fn_18857
bool ParticlePool::IsActive(CParticle* particle) {
  if (this->particles.find(particle) != this->particles.end()) {
    return this->particles[particle];
  }

  return false;
}

// OFFSET: 0x00B408E0
// FUNCTION: fn_18858
void ParticlePool::ActivateAll() {
  for (auto it = this->particles.begin(); it != this->particles.end(); ++it) {
    it->second = true;
  }
  this->active = this->particles.size();
}

// OFFSET: 0x00B40B20
// FUNCTION: fn_18860
void ParticlePool::Add(CParticle* particle) {
  if (this->particles.find(particle) == this->particles.end()) {
    this->particles[particle] = false;
  }
}
