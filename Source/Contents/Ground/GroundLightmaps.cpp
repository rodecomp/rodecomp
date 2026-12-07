#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/World/GroundResource.h"

#include <algorithm>
#include <array>
#include <functional>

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
      std::array<unsigned char, 256> decoded;
      resource.Lightmap(first + index, decoded.data());
      GroundLightmap& map = this->lightmaps[first + index];
      const int tile = index + first - atlas * 1024;
      const unsigned column = tile % 32;
      const unsigned row = tile / 32;

      for (unsigned y = 0; y < 8; ++y) {
        for (unsigned x = 0; x < 8; ++x) {
          const unsigned pixel = y * 8 + x;
          pixels[(row * 8 + y) * 256 + column * 8 + x] =
            (((((decoded[pixel] << 8) + decoded[64 + pixel * 3]) << 8) + decoded[65 + pixel * 3]) << 8) + decoded[66 + pixel * 3];
        }
      }

      const float left = static_cast<float>(8 * column + 1) / 256.0f;
      const float top = static_cast<float>(8 * row + 1) / 256.0f;
      map.uv[0][0] = std::clamp(left, 1.0f, 0.0f, std::greater<float>());
      map.uv[0][1] = std::clamp(top, 1.0f, 0.0f, std::greater<float>());
      const float right = static_cast<float>(8 * column + 7) / 256.0f;
      map.uv[1][0] = std::clamp(right, 1.0f, 0.0f, std::greater<float>());
      map.uv[1][1] = std::clamp(top, 1.0f, 0.0f, std::greater<float>());
      const float bottom = static_cast<float>(8 * row + 7) / 256.0f;
      map.uv[2][0] = std::clamp(left, 1.0f, 0.0f, std::greater<float>());
      map.uv[2][1] = std::clamp(bottom, 1.0f, 0.0f, std::greater<float>());
      map.uv[3][0] = std::clamp(right, 1.0f, 0.0f, std::greater<float>());
      map.uv[3][1] = std::clamp(bottom, 1.0f, 0.0f, std::greater<float>());
      map.color[0] = decoded[172];
      map.color[1] = decoded[173];
      map.color[2] = decoded[174];
      const unsigned samples[4] = {9, 13, 41, 45};
      GroundCornerColor* const corners = map.cornerColors;

      for (unsigned corner = 0; corner < 4; ++corner) {
        const unsigned pixel = samples[corner];
        corners[corner].a = decoded[pixel];
        corners[corner].r = decoded[64 + pixel * 3];
        corners[corner].g = decoded[65 + pixel * 3];
        corners[corner].b = decoded[66 + pixel * 3];
      }
    }

    this->lightmapTextures.push_back(g_texMgr.Upload(256, 256, pixels, 1, 0, false, false, false));
  }

  for (int index = 0; index < this->lightmapCount; ++index) {
    this->lightmaps[index].texture = this->lightmapTextures[index / 1024];
  }
}
