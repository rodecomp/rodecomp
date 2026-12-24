#ifndef RAGNAROK_SOURCE_RESOURCE_WORLD_GROUNDRESOURCE_H
#define RAGNAROK_SOURCE_RESOURCE_WORLD_GROUNDRESOURCE_H

#include "File/File.h"
#include "Resource/Resource.h"

#include <cstdint>
#include <vector>

class CTexture;

struct GroundCellRecord {
  /* 0000 */ float heights[4];
  /* 0010 */ int tiles[3];
};

struct GroundTileRecord {
  /* 0000 */ float u[4];
  /* 0010 */ float v[4];
  /* 0020 */ std::int16_t texture;
  /* 0022 */ std::uint16_t lightmap;
  /* 0024 */ std::uint32_t color;
};

struct GroundWaterParameters {
  /* 0000 */ float level;
  /* 0004 */ int type;
  /* 0008 */ float height;
  /* 000C */ float speed;
  /* 0010 */ float pitch;
  /* 0014 */ int animation;
};

struct GroundWater {
  // INLINED
  GroundWater() {}
  // INLINED
  GroundWater(const GroundWaterParameters& parameters, int frame, float phase, CTexture* texture)
    : parameters(parameters), frame(frame), phase(phase), texture(texture) {}

  /* 0000 */ GroundWaterParameters parameters;
  /* 0018 */ int frame;
  /* 001C */ float phase;
  /* 0020 */ CTexture* texture;
};

struct GroundLegacyLightmap {
  /* 0000 */ unsigned char bits[40];

  unsigned char GetSample(int index) const;
  void SetSample(int index, unsigned char value);
  void Decode(unsigned char* output) const;
  void Encode(const unsigned char* input);
};

struct GroundLightmapInfo {
  /* 0000 */ unsigned char intensity[8][8];
  /* 0040 */ unsigned char specular[8][8][3];
};

struct GroundLightmapIndex {
  /* 0000 */ std::uint32_t intensity;
  /* 0004 */ std::uint32_t red;
  /* 0008 */ std::uint32_t green;
  /* 000C */ std::uint32_t blue;
};

class CGndRes : public CRes {
public:
  CGndRes();
  CGndRes(const char* extension, const char* prefix);
  // OFFSET: 0x0074E390
  // FUNCTION: fn_07908
  ~CGndRes() override = default;
  CGndRes* Create() override;
  bool Load(const char* name) override;
  void Unload() override;
  void Lightmap(int index, GroundLightmapInfo* info) const;

  /* 0110 */ int loaded;
  /* 0114 */ unsigned char major;
  /* 0115 */ unsigned char minor;
  /* 0116 */ unsigned char padding_0116[2];
  /* 0118 */ int width;
  /* 011C */ int height;
  /* 0120 */ float cellSize;
  /* 0124 */ int textureCount;
  /* 0128 */ int tileCount;
  /* 012C */ int lightmapCount;
  /* 0130 */ GroundWaterParameters waterDefault;
  /* 0148 */ int waterWidth;
  /* 014C */ int waterHeight;
  /* 0150 */ std::vector<float> waterHeights;
  /* 015C */ std::vector<GroundWater> water;
  /* 0168 */ std::vector<const char*> textureNames;
  /* 0174 */ const GroundLightmapInfo* lightmaps;
  /* 0178 */ const GroundLightmapIndex* legacyLightmapIndices;
  /* 017C */ const GroundLegacyLightmap* legacyLightmaps;
  /* 0180 */ const GroundTileRecord* tiles;
  /* 0184 */ const GroundCellRecord* cells;

private:
  bool Parse();
  void ReadWater();

  /* 0188 */ CFile m_file;
};

static_assert(sizeof(GroundWaterParameters) == 24);
static_assert(sizeof(GroundWater) == 36);
static_assert(offsetof(GroundWater, texture) == 0x20);
static_assert(sizeof(GroundCellRecord) == 28);
static_assert(offsetof(GroundCellRecord, tiles) == 0x10);
static_assert(sizeof(GroundTileRecord) == 40);
static_assert(offsetof(GroundTileRecord, texture) == 0x20);
static_assert(offsetof(GroundTileRecord, color) == 0x24);
static_assert(sizeof(GroundLegacyLightmap) == 40);
static_assert(sizeof(GroundLightmapInfo) == 256);
static_assert(sizeof(GroundLightmapIndex) == 16);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CGndRes) == 0x01B4);
static_assert(offsetof(CGndRes, tiles) == 0x180);
static_assert(offsetof(CGndRes, cells) == 0x184);
#endif

#endif
