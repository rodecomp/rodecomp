#include "Contents/Ground/GroundGeometry.h"
#include "Resource/World/TerrainResource.h"

#include <cmath>
#include <array>

// OFFSET: 0x00AC0180
// FUNCTION: fn_17562
void C3dGround::SpatialCell(float x, float z, int& column, int& row) const {
  column = static_cast<int>(std::floor(x / this->cellSize)) + this->width / 2;
  row = static_cast<int>(std::floor(z / this->cellSize)) + this->height / 2;
}

// OFFSET: 0x00AC09B0
// FUNCTION: fn_17568
void C3dGround15::WorldColor(vector3d position, std::uint32_t* output) const {
  int column;
  int row;
  this->SpatialCell(position.x, position.z, column, row);

  if (column < 0 || row < 0 || column >= this->width || row >= this->height) {
    constexpr std::uint32_t fullColorChannel = 255;
    output[1] = fullColorChannel;
    output[0] = fullColorChannel;
    output[2] = fullColorChannel;

    return;
  }

  const GroundCell& cell = this->cells[static_cast<unsigned>(column) + static_cast<unsigned>(row) * static_cast<unsigned>(this->width)];
  output[0] = cell.color[0];
  output[1] = cell.color[1];
  output[2] = cell.color[2];
}

// OFFSET: 0x00AC1130
// FUNCTION: fn_17577
int C3dGround15::Lighting(int column, int row, float& red, float& green, float& blue) const {
  constexpr int sampleToCellShift = 1;
  constexpr unsigned samplesPerCellAxis = 1u << sampleToCellShift;
  if (column < 0 || (column >> sampleToCellShift) >= this->width || row < 0 || (row >> sampleToCellShift) >= this->height || this->lighting.empty()) {
    red = 1.0f;
    green = 1.0f;
    blue = 1.0f;

    return 1;
  }

  const unsigned index = static_cast<unsigned>(column) + samplesPerCellAxis * static_cast<unsigned>(row) * static_cast<unsigned>(this->width);
  red = this->lighting[index][0];
  green = this->lighting[index][1];
  blue = this->lighting[index][2];
  return 1;
}

// OFFSET: 0x00AC3090
// FUNCTION: fn_45872
void C3dGround15::SetLighting(int column, int row, float& red, float& green, float& blue) {
  if (!this->lighting.empty()) {
    constexpr unsigned samplesPerCellAxis = 2u;
    const unsigned index = static_cast<unsigned>(column) + samplesPerCellAxis * static_cast<unsigned>(row) * static_cast<unsigned>(this->width);
    this->lighting[index][0] = red;
    this->lighting[index][1] = green;
    this->lighting[index][2] = blue;
  }
}

// OFFSET: 0x00AC11C0
// FUNCTION: fn_17578
int C3dGround::Lighting(int, int, float&, float&, float&) const {
  return 0;
}

// OFFSET: 0x00AC11D0
// FUNCTION: fn_17579
void C3dGround15::LightmapSample(int column, int row, unsigned char& alpha, unsigned char& red, unsigned char& green, unsigned char& blue) const {
  constexpr int sampleToCellShift = 1;
  constexpr int samplesPerCellAxis = 1 << sampleToCellShift;
  const GroundCell* cell;
  bool lit = false;
  if (column >= 0) {
    const int cellColumn = column >> sampleToCellShift;
    if (cellColumn < this->width && row >= 0) {
      const int cellRow = row >> sampleToCellShift;
      if (cellRow < this->height && !this->cells.empty()) {
        cell = &this->cells[cellColumn + cellRow * this->width];
        lit = cell->top && cell->top->lightmap;
      }
    }
  }

  unsigned char value;
  if (lit) {
    if (column % samplesPerCellAxis == 0 && row % samplesPerCellAxis == 0) {
      alpha = cell->top->lightmap->cornerColors[0].a;
      red = cell->top->lightmap->cornerColors[0].r;
      green = cell->top->lightmap->cornerColors[0].g;
      value = cell->top->lightmap->cornerColors[0].b;
    } else if (column % samplesPerCellAxis == 0 && row % samplesPerCellAxis == 1) {
      alpha = cell->top->lightmap->cornerColors[2].a;
      red = cell->top->lightmap->cornerColors[2].r;
      green = cell->top->lightmap->cornerColors[2].g;
      value = cell->top->lightmap->cornerColors[2].b;
    } else if (column % samplesPerCellAxis == 1 && row % samplesPerCellAxis == 0) {
      alpha = cell->top->lightmap->cornerColors[1].a;
      red = cell->top->lightmap->cornerColors[1].r;
      green = cell->top->lightmap->cornerColors[1].g;
      value = cell->top->lightmap->cornerColors[1].b;
    } else {
      alpha = cell->top->lightmap->cornerColors[3].a;
      red = cell->top->lightmap->cornerColors[3].r;
      green = cell->top->lightmap->cornerColors[3].g;
      value = cell->top->lightmap->cornerColors[3].b;
    }
  } else {
    alpha = 255;
    red = 255;
    green = 255;
    value = 255;
  }

  blue = value;
}
