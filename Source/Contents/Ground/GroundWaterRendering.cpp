#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Ground/GroundRendering.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cstring>

struct WaterVertex : RenderVertex {
  // INLINED
  WaterVertex() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
    this->rhw = 0.0f;
    this->diffuse = 0;
    this->specular = 0xFF000000u;
    this->u = 0.0f;
    this->v = 0.0f;
  }
};

// INLINED
template <int Site>
static inline bool ProjectWaterVertices(
  GroundCell& cell, const float* matrix, float middle, float first, float last, WaterVertex* vertices
) {
  if (!(cell.top->vertices[0].position[1] > middle || cell.top->vertices[1].position[1] > middle ||
        cell.top->vertices[2].position[1] > middle || cell.top->vertices[3].position[1] > middle)) {
    return false;
  }

  cell.corners[0].y = first;
  cell.corners[1].y = middle;
  cell.corners[2].y = middle;
  cell.corners[3].y = last;

  for (unsigned corner = 0; corner < 4; ++corner) {
    g_renderer->Project(&cell.corners[corner].x, matrix, vertices[corner]);
  }

  if (!((vertices[2].y - vertices[0].y) * (vertices[1].x - vertices[0].x) < (vertices[1].y - vertices[0].y) * (vertices[2].x - vertices[0].x))) {
    return false;
  }
  return true;
}

// INLINED
template <int Site>
static inline RenderPrimitive* FillWaterPrimitive(const C3dGround15& ground, const float* ambient, WaterVertex* vertices) {
  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  primitive->SetPosition(0, &vertices[0].x);
  primitive->SetPosition(1, &vertices[1].x);
  primitive->SetPosition(2, &vertices[2].x);
  primitive->SetPosition(3, &vertices[3].x);

  if (!g_overrideColor) {
    if (ground.waterType == GROUND_WATER_AMBIENT_LIT) {
      const std::uint8_t red = static_cast<std::uint8_t>(ambient[0] * 255.0f);
      const std::uint8_t green = static_cast<std::uint8_t>(ambient[1] * 255.0f);
      const std::uint8_t blue = static_cast<std::uint8_t>(ambient[2] * 255.0f);
      primitive->vertices[0].diffuse = 0xFF000000u + (red << 16) + (green << 8) + blue;
      primitive->vertices[1].diffuse = primitive->vertices[0].diffuse;
      primitive->vertices[2].diffuse = primitive->vertices[0].diffuse;
      primitive->vertices[3].diffuse = primitive->vertices[0].diffuse;
    } else {
      for (unsigned corner = 0; corner < 4; ++corner) {
        primitive->vertices[corner].diffuse = 0x90FFFFFFu;
      }
    }
  } else {
    for (unsigned corner = 0; corner < 4; ++corner) {
      primitive->vertices[corner].diffuse = 0x90FFFFFFu;
    }
  }
  return primitive;
}

// INLINED
static void SetWaterTextureCoordinates(RenderPrimitive& primitive, unsigned column, unsigned row, float unit) {
  const float x = static_cast<float>(column & 3);
  const float y = static_cast<float>(row & 3);
  primitive.vertices[0].u = x * 0.25f;
  primitive.vertices[0].v = y * 0.25f;
  primitive.vertices[1].u = (x + 1.0f) * 0.25f;
  primitive.vertices[1].v = y * 0.25f;
  primitive.vertices[2].u = x * 0.25f;
  primitive.vertices[2].v = (y + 1.0f) * 0.25f;
  primitive.vertices[3].u = (x + 1.0f) * 0.25f;
  primitive.vertices[3].v = (y + 1.0f) * 0.25f;
}

// OFFSET: 0x00AC1540
// FUNCTION: fn_45865
int C3dGround15::WaterPartition(int column, int row) const {
  const int x = std::min(column / (this->width / this->waterColumns), this->waterColumns - 1);
  const int z = std::min(row / (this->height / this->waterRows), this->waterRows - 1);
  return z * this->waterColumns + x;
}

// OFFSET: 0x00AC2B80
// FUNCTION: fn_17594
void C3dGround15::DrawWaterCell(
  int column, int row, GroundCell& cell, const float* matrix, const float* ambient
) {
  const float level = this->WaterLevel(column, row);
  unsigned partition;
  if (this->waterPartitioned) {
    partition = static_cast<unsigned>(this->WaterPartition(column, row));
  } else {
    partition = 0;
  }
  const auto waveHeight = [surfaces = &this->waterSurfaces[0], partition, level](int diagonal) {
    const float angle = static_cast<float>(diagonal) * surfaces[partition].parameters.pitch + surfaces[partition].phase;
    const float wave = ClientSine(static_cast<int>(angle));
    return level + wave * surfaces[partition].parameters.height;
  };
  float middle;
  float first;
  float last;

  if (0.0f != this->waterSurfaces[partition].parameters.height) {
    const int diagonal = column + row;
    middle = waveHeight(diagonal);
    first = waveHeight(diagonal - 1);
    last = waveHeight(diagonal + 1);
  } else {
    middle = first = last = level;
  }

  WaterVertex vertices[4];
  if (!ProjectWaterVertices<0>(cell, matrix, middle, first, last, vertices)) {
    return;
  }
  RenderPrimitive* primitive = FillWaterPrimitive<0>(*this, ambient, vertices);
  SetWaterTextureCoordinates(*primitive, column, row, 1.0f);

  primitive->depthTest = 1;
  primitive->texture = this->waterSurfaces[partition].texture;
  g_renderer->Submit(primitive, RSF_ALPHA);
}

// OFFSET: 0x00AC27C0
// FUNCTION: fn_46292
void C3dGround15::DrawLegacyWaterCell(int row, int column, GroundCell& cell, const float* matrix, const float* ambient) {
  const float level = this->WaterLevel(column, row);
  float waterLevel[3];
  if (this->waterHeight != 0.0f) {
    const auto waveHeight = [this, level](int diagonal) {
      const float angle = static_cast<float>(diagonal * this->waterPitch + this->waterWavePhase);
      return ClientSine(static_cast<int>(angle)) * this->waterHeight + level;
    };
    const int diagonal = column + row;
    waterLevel[0] = waveHeight(diagonal);
    waterLevel[1] = waveHeight(diagonal - 1);
    waterLevel[2] = waveHeight(diagonal + 1);
  } else {
    waterLevel[0] = waterLevel[1] = waterLevel[2] = level;
  }

  WaterVertex vertices[4];
  if (!ProjectWaterVertices<1>(cell, matrix, waterLevel[0], waterLevel[1], waterLevel[2], vertices)) {
    return;
  }
  RenderPrimitive* primitive = FillWaterPrimitive<1>(*this, ambient, vertices);
  SetWaterTextureCoordinates(*primitive, column, row, 1.0f);
  if (!this->waterTexture) {
    this->UpdateWater();
  }
  primitive->texture = this->waterTexture;
  g_renderer->Submit(primitive, RSF_ALPHA);
}
