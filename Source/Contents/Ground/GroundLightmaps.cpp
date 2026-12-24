#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/World/GroundResource.h"

// OFFSET: 0x00AC3040
// FUNCTION: fn_17597
void GroundLightmapSet::Clear() {
  this->lightmaps.clear();

  while (this->lightmapTextures.size() != 0) {
    delete this->lightmapTextures.back();
    this->lightmapTextures.pop_back();
  }
}

// OFFSET: 0x00AC0360
// FUNCTION: fn_17565
void GroundLightmapSet::Build(CGndRes& resource) {
  const auto setUV = [](float (&uv)[2], float u, float v) {
    if (u < 0.0f) {
      uv[0] = 0.0f;
    } else if (u > 1.0f) {
      uv[0] = 1.0f;
    } else {
      uv[0] = u;
    }
    if (v < 0.0f) {
      uv[1] = 0.0f;
    } else if (v > 1.0f) {
      uv[1] = 1.0f;
    } else {
      uv[1] = v;
    }
  };
  this->Clear();
  const int lightmapCount = resource.lightmapCount;
  this->lightmapCount = lightmapCount;
  this->lightmaps.resize(static_cast<unsigned>(this->lightmapCount));
  this->atlasCount = (this->lightmapCount + 1023) / 1024;
  this->lightmapTextures.reserve(this->atlasCount);
  std::uint32_t pixels[256 * 256];

  for (int first = 0; first < this->lightmapCount; first += 1024) {
    const int atlas = first / 1024;
    for (int index = 0; index < 1024 && first + index < this->lightmapCount; ++index) {
      GroundLightmapInfo info;
      resource.Lightmap(first + index, &info);
      GroundLightmap& map = this->lightmaps[first + index];
      const int tile = index + first - atlas * 1024;
      const unsigned column = tile % 32;
      const unsigned row = tile / 32;

      for (unsigned y = 0; y < 8; ++y) {
        for (unsigned x = 0; x < 8; ++x) {
          pixels[(row * 8 + y) * 256 + column * 8 + x] =
            (((((info.intensity[y][x] << 8) + info.specular[y][x][0]) << 8) + info.specular[y][x][1]) << 8) + info.specular[y][x][2];
        }
      }

      setUV(map.uv[0], static_cast<float>(8 * column + 1) / 256.0f, static_cast<float>(8 * row + 1) / 256.0f);
      setUV(map.uv[1], static_cast<float>(8 * column + 7) / 256.0f, static_cast<float>(8 * row + 1) / 256.0f);
      setUV(map.uv[2], static_cast<float>(8 * column + 1) / 256.0f, static_cast<float>(8 * row + 7) / 256.0f);
      setUV(map.uv[3], static_cast<float>(8 * column + 7) / 256.0f, static_cast<float>(8 * row + 7) / 256.0f);
      map.color[0] = info.specular[4][4][0];
      map.color[1] = info.specular[4][4][1];
      map.color[2] = info.specular[4][4][2];
      const unsigned samples[2] = {1, 5};
      GroundCornerColor* const corners = map.cornerColors;

      for (unsigned corner = 0; corner < 4; ++corner) {
        const unsigned x = samples[corner % 2];
        const unsigned y = samples[corner / 2];
        corners[corner].a = info.intensity[y][x];
        corners[corner].r = info.specular[y][x][0];
        corners[corner].g = info.specular[y][x][1];
        corners[corner].b = info.specular[y][x][2];
      }
    }

    this->lightmapTextures.push_back(g_texMgr.Upload(256, 256, pixels, TextureFormat::A4R4G4B4, 0, false, false, false));
  }

  for (int index = 0; index < this->lightmapCount; ++index) {
    this->lightmaps[index].texture = this->lightmapTextures[index / 1024];
  }
}
