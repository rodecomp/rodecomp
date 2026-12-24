#include "Resource/World/GroundResource.h"
#include "Resource/ResourceMgr.h"

#include <cstring>

// OFFSET: 0x0074E1C0
// FUNCTION: fn_07906
CGndRes::CGndRes() {
  this->width = 0;
  this->height = 0;
  this->cellSize = 10.0f;
  this->loaded = 0;
}

// OFFSET: 0x0074DB10
// FUNCTION: fn_07899
CGndRes* CGndRes::Create() {
  return new CGndRes;
}

// OFFSET: 0x0074DC80
// FUNCTION: fn_07900
bool CGndRes::Load(const char* name) {
  if (!this->m_file.Open(name, 0, true, false)) {
    return false;
  }

  char magic[4];
  this->m_file.Read(magic, sizeof(magic));
  if (std::memcmp(magic, "GRGN", 4) != 0) {
    return false;
  }

  this->loaded = 1;
  return this->Parse();
}

// OFFSET: 0x0074E650
// FUNCTION: fn_07911
bool CGndRes::Parse() {
  this->m_file.Read(&this->major, 1);
  this->m_file.Read(&this->minor, 1);
  if (this->major != 1 || this->minor <= 6) {
    return false;
  }

  this->m_file.Read(&this->width, sizeof(this->width));
  this->m_file.Read(&this->height, sizeof(this->height));
  this->m_file.Read(&this->cellSize, sizeof(this->cellSize));
  this->m_file.Read(&this->textureCount, sizeof(this->textureCount));
  std::uint32_t nameBytes;
  this->m_file.Read(&nameBytes, sizeof(nameBytes));
  this->textureNames.resize(static_cast<std::uint32_t>(this->textureCount));
  for (int index = 0; index < this->textureCount; ++index) {
    this->textureNames[index] = static_cast<const char*>(this->m_file.ReadPtr(nameBytes));
  }

  this->m_file.Read(&this->lightmapCount, sizeof(this->lightmapCount));
  std::uint32_t lightmapWidth;
  std::uint32_t lightmapHeight;
  std::uint32_t lightmapCells;
  this->m_file.Read(&lightmapWidth, sizeof(lightmapWidth));
  this->m_file.Read(&lightmapHeight, sizeof(lightmapHeight));
  this->m_file.Read(&lightmapCells, sizeof(lightmapCells));
  if (this->minor >= 7) {
    this->lightmaps = static_cast<const GroundLightmapInfo*>(this->m_file.ReadPtr(static_cast<std::uint32_t>(this->lightmapCount) << 8));
  } else {
    this->legacyLightmapIndices = static_cast<const GroundLightmapIndex*>(this->m_file.ReadPtr(static_cast<std::uint32_t>(this->lightmapCount) << 4));
    std::uint32_t count;
    this->m_file.Read(&count, sizeof(count));
    this->legacyLightmaps = static_cast<const GroundLegacyLightmap*>(this->m_file.ReadPtr(40u * count));
  }
  this->m_file.Read(&this->tileCount, sizeof(this->tileCount));
  this->tiles = static_cast<const GroundTileRecord*>(this->m_file.ReadPtr(40u * static_cast<std::uint32_t>(this->tileCount)));
  this->cells = static_cast<const GroundCellRecord*>(this->m_file.ReadPtr(28u * static_cast<std::uint32_t>(this->width) * static_cast<std::uint32_t>(this->height)));

  if (this->minor >= 8) {
    this->ReadWater();
  }

  return true;
}

// OFFSET: 0x0074E870
// FUNCTION: fn_07912
void CGndRes::ReadWater() {
  GroundWaterParameters parameters;
  GroundWater entry;
  this->m_file.Read(&parameters, sizeof(parameters));
  this->m_file.Read(&this->waterWidth, sizeof(this->waterWidth));
  this->m_file.Read(&this->waterHeight, sizeof(this->waterHeight));
  const float count = static_cast<float>(this->waterWidth * this->waterHeight);
  this->waterHeights.reserve(static_cast<std::uint32_t>(count));
  this->water.reserve(static_cast<std::uint32_t>(count));
  if (this->major != 1) {
    return;
  }

  if (this->minor == 8) {
    this->waterDefault = parameters;
    float level = 0.0f;

    for (int index = 0; static_cast<float>(index) < count; ++index) {
      this->m_file.Read(&level, sizeof(level));
      this->waterHeights.push_back(level);
      parameters.level = level;
      entry.parameters = parameters;
      entry.frame = 0;
      entry.phase = 0.0f;
      entry.texture = nullptr;
      this->water.push_back(std::move(entry));
    }
  } else if (this->minor == 9) {
    for (int index = 0; static_cast<float>(index) < count; ++index) {
      this->m_file.Read(&parameters, sizeof(parameters));
      entry.parameters = parameters;
      entry.frame = 0;
      entry.phase = 0.0f;
      entry.texture = nullptr;
      this->water.push_back(std::move(entry));
      this->waterHeights.push_back(parameters.level);
    }
  }
}

// OFFSET: 0x0074DCE0
// FUNCTION: fn_07901
void CGndRes::Unload() {
  this->textureNames.clear();
  this->lightmaps = nullptr;
  this->tiles = nullptr;
  this->cells = nullptr;
}

// OFFSET: 0x0074E440
// FUNCTION: fn_45816
unsigned char GroundLegacyLightmap::GetSample(int index) const {
  constexpr int bitsPerSample = 5;
  const int bit = index * bitsPerSample;
  const int shift = bit % 8;
  const unsigned char* packed = this->bits + bit / 8;

  if (shift < 4) {
    return static_cast<unsigned char>((packed[0] & (0xF8 >> shift)) << shift);
  }

  return static_cast<unsigned char>(((packed[0] & (0xF8 >> shift)) << shift) + ((packed[1] & (0xF8 << (8 - shift))) >> (8 - shift)));
}

// OFFSET: 0x0074E4B0
// FUNCTION: fn_07909
void GroundLegacyLightmap::Decode(unsigned char* output) const {
  constexpr int bitsPerSample = 5;
  constexpr int sampleCount = static_cast<int>(sizeof(this->bits) * 8 / bitsPerSample);
  for (int index = 0; index < sampleCount; ++index) {
    const int value = this->GetSample(index);
    output[index] = static_cast<unsigned char>(value);
  }
}

// OFFSET: 0x0074EB60
// FUNCTION: fn_45817
void GroundLegacyLightmap::SetSample(int index, unsigned char value) {
  constexpr int bitsPerSample = 5;
  const int shift = (index * bitsPerSample) % 8;
  const int offset = (index * bitsPerSample) / 8;
  if (shift < 4) {
    this->bits[offset] = static_cast<unsigned char>((this->bits[offset] & (0xFFFFFF07 >> shift)) | ((value & 0xF8) >> shift));
  } else {
    this->bits[offset] = static_cast<unsigned char>((this->bits[offset] & (0xFFFFFF07 >> shift)) | ((value & 0xF8) >> shift));
    this->bits[offset + 1] = static_cast<unsigned char>((this->bits[offset + 1] & (0xFFFFFF07 << (8 - shift))) | ((value & 0xF8) << (8 - shift)));
  }
}

// OFFSET: 0x0074EBD0
// FUNCTION: fn_45818
void GroundLegacyLightmap::Encode(const unsigned char* input) {
  constexpr int bitsPerSample = 5;
  constexpr int sampleCount = static_cast<int>(sizeof(this->bits) * 8 / bitsPerSample);
  for (int index = 0; index < sampleCount; ++index) {
    this->SetSample(index, input[index]);
  }
}

// OFFSET: 0x0074E540
// FUNCTION: fn_07910
void CGndRes::Lightmap(int index, unsigned char* output) const {
  GroundLightmapInfo* info = reinterpret_cast<GroundLightmapInfo*>(output);
  if (this->minor >= 7) {
    *info = this->lightmaps[index];
    return;
  }

  const GroundLightmapIndex* indices = this->legacyLightmapIndices;
  const GroundLegacyLightmap* lightmaps = this->legacyLightmaps;
  constexpr int lightmapExtent = static_cast<int>(sizeof(info->intensity[0]) / sizeof(info->intensity[0][0]));
  constexpr int sampleCount = static_cast<int>(sizeof(info->intensity) / sizeof(info->intensity[0][0]));
  static_assert(sampleCount == lightmapExtent * lightmapExtent);
  unsigned char intensity[sampleCount];
  unsigned char red[sampleCount];
  unsigned char green[sampleCount];
  unsigned char blue[sampleCount];
  lightmaps[indices[index].intensity].Decode(intensity);
  lightmaps[indices[index].red].Decode(red);
  lightmaps[indices[index].green].Decode(green);
  lightmaps[indices[index].blue].Decode(blue);
  for (int i = 0; i < sampleCount; ++i) {
    info->intensity[i % lightmapExtent][i / lightmapExtent] = intensity[i];
    info->specular[i % lightmapExtent][i / lightmapExtent][0] = red[i];
    info->specular[i % lightmapExtent][i / lightmapExtent][1] = green[i];
    info->specular[i % lightmapExtent][i / lightmapExtent][2] = blue[i];
  }
}

// INLINED
CGndRes::CGndRes(const char* extension, const char* prefix) {
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// OFFSET: 0x0044CAC0
// FUNCTION: fn_49159
// GLOBAL: gl_25556
CGndRes g_gndPrototype("gnd", "");