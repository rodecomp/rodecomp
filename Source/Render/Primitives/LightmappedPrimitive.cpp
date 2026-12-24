#include "Render/Primitives/DepthAlpha.h"
#include "Render/Primitives/LightmappedBuffer.h"
#include "Render/Primitives/LightmappedPrimitive.h"
#include "Render/Renderer.h"

#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <d3d9types.h>
#include <new>

// OFFSET: 0x005690E0
// FUNCTION: fn_02248
LightmappedCommand::LightmappedCommand()
    : vertices(nullptr), vertexCount(0), indices(nullptr), indexCount(0), texture(nullptr), lightmap(nullptr), primitiveType(D3DPT_TRIANGLESTRIP) {
}

// OFFSET: 0x00569090
// FUNCTION: fn_02247
ModelRenderCommand::ModelRenderCommand() : RenderCommand(0) {
  this->vertices = nullptr;
  this->vertexCount = 0;
  this->texture = nullptr;
  this->indices = nullptr;
  this->indexCount = 0;
  this->depthTest = 1;
  this->commandMode = 0;
  this->sourceBlend = 0;
  this->destinationBlend = 0;
  this->textureMode = TEXTURE_MODE_MODULATE_COLOR_AND_ALPHA;
  this->primitiveType = D3DPT_TRIANGLELIST;
}

// INLINED
template <class T>
inline void ReleaseArray(T*& buffer) {
  delete[] buffer;
  buffer = nullptr;
}

// OFFSET: 0x00569310
// FUNCTION: fn_02254
LightmappedBuffer::~LightmappedBuffer() {
  ReleaseArray(this->vertices);
  ReleaseArray(this->indices);
}

// OFFSET: 0x00569020
// FUNCTION: fn_02246
LightmappedPrimitive::LightmappedPrimitive() : LightmappedCommand(0) {
  this->vertices = this->quad;
  this->vertexCount = static_cast<std::int32_t>(sizeof(this->quad) / sizeof(this->quad[0]));
  this->indices = nullptr;
  this->indexCount = 0;
  this->primitiveType = D3DPT_TRIANGLESTRIP;
}

// OFFSET: 0x00568F90
// FUNCTION: fn_02245
LightmappedPrimitive::LightmappedPrimitive(const LightmappedPrimitive& other) : LightmappedCommand(0) {
  this->vertices = this->quad;
  this->vertexCount = static_cast<std::int32_t>(sizeof(this->quad) / sizeof(this->quad[0]));
  this->indices = nullptr;
  this->indexCount = 0;
  this->primitiveType = D3DPT_TRIANGLESTRIP;
  std::memcpy(this->quad, other.quad, sizeof(this->quad));
}

// OFFSET: 0x00569340
// FUNCTION: fn_45594
LightmappedPrimitive& LightmappedPrimitive::operator=(const LightmappedPrimitive& other) {
  std::memcpy(this->quad, other.quad, sizeof(this->quad));
  return *this;
}

// OFFSET: 0x00569480
// FUNCTION: fn_02258
void LightmappedPrimitive::DrawLightmapped(IDirect3DDevice7* device) {
  g_renderer->DrawLightmappedPrimitive(this);
}

// OFFSET: 0x00569490
// FUNCTION: fn_02259
void LightmappedCommand::DrawAuxiliary(IDirect3DDevice7* device) {
  g_renderer->DrawAuxiliaryPrimitive(this);
}

// OFFSET: 0x005694E0
// FUNCTION: fn_02261
void LightmappedPrimitive::ApplyDepthAlpha() {
  for (int index = 0; index < this->vertexCount; ++index) {
    const float reciprocalDepth = this->vertices[index].rhw;
    this->vertices[index].specular = DepthAlpha(reciprocalDepth);
  }
}
