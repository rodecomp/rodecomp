#include "Contents/Ground/GroundGeometry.h"
#include "Resource/World/TerrainResource.h"
#include <array>

// OFFSET: 0x00ABFB10
// FUNCTION: fn_17558
void C3dGround15::InitializeLighting() {
  if (!this->IsNewVer()) {
    return;
  }

  // STATIC: 0x01348128
  // GLOBAL: gl_25590
  static int offsets[5][2] = {{0, 0}, {0, -1}, {0, 1}, {1, 0}, {-1, 0}};

  constexpr int sampleCount = sizeof(offsets) / sizeof(offsets[0]);
  for (int row = 0; row < 2 * this->height; ++row) {
    for (int column = 0; column < 2 * this->width; ++column) {
      const TerrainHeightCell* cell = this->terrain->CellAt(column, row);

      float average = 0.0f;

      if (cell) {
        average = ((cell->heights[1] + cell->heights[0]) + cell->heights[2] + cell->heights[3]) * 0.25f;
      }

      float minimum;
      float maximum;
      this->CellBounds(column / 2, row / 2, minimum, maximum);
      float red = 1.0f;
      float green = 1.0f;
      float blue = 1.0f;

      if (average >= minimum - 2.5f) {
        int alphaSum = 0;
        int redSum = 0;
        int greenSum = 0;
        int blueSum = 0;

        for (int i = 0; i < sampleCount; ++i) {
          unsigned char alpha;
          unsigned char sampleRed;
          unsigned char sampleGreen;
          unsigned char sampleBlue;
          this->LightmapSample(column + offsets[i][0], row + offsets[i][1], alpha, sampleRed, sampleGreen, sampleBlue);
          alphaSum += alpha;
          redSum += sampleRed;
          greenSum += sampleGreen;
          blueSum += sampleBlue;
        }

        const float alpha = (static_cast<float>(alphaSum) / static_cast<float>(sampleCount)) / 255.0f;
        red = ((static_cast<float>(redSum) / static_cast<float>(sampleCount)) * 0.0078125f) + alpha;
        green = ((static_cast<float>(greenSum) / static_cast<float>(sampleCount)) * 0.0078125f) + alpha;
        blue = ((static_cast<float>(blueSum) / static_cast<float>(sampleCount)) * 0.0078125f) + alpha;
        const float first = green > red ? green : red;
        const float largest = blue > first ? blue : first;

        if (largest > 1.0f) {
          red = red / largest;
          green = green / largest;
          blue = blue / largest;
        }
      }

      if (!this->lighting.empty()) {
        const auto index = static_cast<unsigned>(column) + 2u * static_cast<unsigned>(row) * static_cast<unsigned>(this->width);
        auto& color = this->lighting[index];
        color[0] = red;
        color[1] = green;
        color[2] = blue;
      }
    }
  }
}

// OFFSET: 0x00ABFD50
// FUNCTION: fn_17559
void C3dGround::InitializeLighting() {
}
