#ifndef RAGNAROK_SOURCE_CONTENTS_GROUND_GROUNDSPATIAL_H
#define RAGNAROK_SOURCE_CONTENTS_GROUND_GROUNDSPATIAL_H

#include "Render/Drawing/SpriteGeometry.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <cstdint>
#include <vector>

class CTexture;
struct GroundLightmap;

struct GroundVertex {
  /* 0000 */ float position[3];
  union {
    /* 000C */ std::uint32_t color;
    /* 000C */ SpriteColor colorChannels;
  };
  /* 0010 */ float u;
  /* 0014 */ float v;
  /* 0018 */ float lightU;
  /* 001C */ float lightV;
};

struct GroundQuad {
  GroundQuad();

  /* 0000 */ GroundVertex vertices[4];
  /* 0080 */ std::uint32_t vertexOffset;
  /* 0084 */ CTexture* texture;
  /* 0088 */ CTexture* lightmapTexture;
  /* 008C */ GroundLightmap* lightmap;
  /* 0090 */ std::uint32_t color;
  /* 0094 */ std::uint32_t selected;
  /* 0098 */ std::uint32_t materialId;
};

struct GroundCell {
  GroundCell();

  /* 0000 */ float heights[4];
  /* 0010 */ ZeroVector3d corners[4];
  /* 0040 */ GroundQuad* top;
  /* 0044 */ GroundQuad* side1;
  /* 0048 */ GroundQuad* side2;
  /* 004C */ std::uint32_t frame;
  /* 0050 */ unsigned char color[3];
  /* 0053 */ unsigned char padding_0053;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(GroundVertex) == 0x20);
static_assert(offsetof(GroundVertex, colorChannels) == 0x0C);
static_assert(sizeof(GroundQuad) == 156);
static_assert(offsetof(GroundQuad, texture) == 0x84);
static_assert(offsetof(GroundQuad, lightmap) == 0x8C);
static_assert(offsetof(GroundQuad, selected) == 0x94);
static_assert(sizeof(GroundCell) == 84);
#endif

#endif
