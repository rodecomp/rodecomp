#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/World/GroundResource.h"

#include "Utility/Math/AffineMatrix.h"

#include <algorithm>

namespace {
  struct NormalVector {
    // INLINED
    NormalVector() : values{0.0f, 0.0f, 0.0f} {
    }

    /* 0000 */ float values[3];
  };

  struct CellNormals {
    // OFFSET: 0x00ABD9A0
    // FUNCTION: fn_45866
    CellNormals() = default;

    /* 0000 */ NormalVector faces[2];
    /* 0018 */ NormalVector side2;
    /* 0024 */ NormalVector side1;
  };

  enum GroundDirection {
    NORTHWEST,
    NORTH,
    NORTHEAST,
    WEST,
    EAST,
    SOUTHWEST,
    SOUTH,
    SOUTHEAST,
    DIRECTION_COUNT,
  };

  struct GroundNeighbor {
    /* 0000 */ const GroundCell* cell;
    /* 0004 */ const CellNormals* normals;
  };

  // INLINED
  void NormalizeGroundNormal(float* vector) {
    const float length = SquareRoot(vector[1] * vector[1] + vector[0] * vector[0] + vector[2] * vector[2]);
    const float inverse = 1.0f / length;
    vector[0] = inverse * vector[0];
    vector[1] = inverse * vector[1];
    vector[2] = inverse * vector[2];
  }

  // INLINED
  void Add(float* result, const float* value) {
    result[0] = result[0] + value[0];
    result[1] = result[1] + value[1];
    result[2] = result[2] + value[2];
  }

  // INLINED
  __forceinline void SetTileCoordinates(GroundQuad& tile, const GroundTileRecord& tileRecord, GroundLightmapSet& lightmapSet) {
    const float scaleU = static_cast<float>(tile.texture->ImageWidth()) / static_cast<float>(tile.texture->TextureWidth());
    const float scaleV = static_cast<float>(tile.texture->ImageHeight()) / static_cast<float>(tile.texture->TextureHeight());

    for (int corner = 0; corner < 4; ++corner) {
      const float u = scaleU * tileRecord.u[corner];
      const float v = scaleV * tileRecord.v[corner];
      tile.vertices[corner].u = u;
      tile.vertices[corner].v = v;
    }

    GroundLightmap* lightmap = &lightmapSet.lightmaps[tileRecord.lightmap];
    tile.lightmap = lightmap;
    tile.lightmapTexture = lightmap->texture;

    for (int corner = 0; corner < 4; ++corner) {
      const float lightV = lightmap->uv[corner][1];
      const float lightU = lightmap->uv[corner][0];
      tile.vertices[corner].lightU = lightU;
      tile.vertices[corner].lightV = lightV;
    }
  }

  union VertexColor {
    /* 0000 */ std::uint32_t value;
    struct {
      /* 0000 */ unsigned char blue;
      /* 0001 */ unsigned char green;
      /* 0002 */ unsigned char red;
      /* 0003 */ unsigned char alpha;
    };
  };

  // INLINED
  __forceinline void SetPoint(float* point, float x, float y, float z) {
    point[0] = x;
    point[1] = y;
    point[2] = z;
  }

  // INLINED
  __forceinline void TriangleNormal(float* normal, const float* a, const float* b, const float* c) {
    const float v[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
    const float u[3] = {c[0] - b[0], c[1] - b[1], c[2] - b[2]};
    SetPoint(normal, u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]);
  }

  // INLINED
  __forceinline void Shade(VertexColor& color, float red, float green, float blue) {
    color.alpha = 0xFF;
    color.red = static_cast<unsigned char>(color.red * red);
    color.green = static_cast<unsigned char>(color.green * green);
    color.blue = static_cast<unsigned char>(color.blue * blue);
  }
}

// OFFSET: 0x00ABD7D0
// FUNCTION: fn_45862
GroundBase::GroundBase() {
  this->waterTexture = nullptr;
  this->cellSize = 10.0f;
  this->waterLevel = 0.0f;
  this->waterAnimation = 3;
  this->waterPitch = 50;
  this->waterPhase = 2;
  this->waterHeight = 1.0f;
  this->waterType = GROUND_WATER_DEFAULT;
  this->terrain = nullptr;
  this->waterStateB = 0;
  this->loaded = 0;
}

// OFFSET: 0x00ABDCA0
// FUNCTION: fn_45863
GroundBase::~GroundBase() = default;

// OFFSET: 0x00ABD640
// FUNCTION: fn_17546
GroundGeometry::GroundGeometry() : waterColumns(1), waterRows(1) {
}

// INLINED
GroundGeometry::~GroundGeometry() = default;

// OFFSET: 0x00AC3010
// FUNCTION: fn_17595
void GroundGeometry::ClearGeometry() {
  this->tiles.clear();
  this->lighting.clear();
  this->cells.clear();
}

// OFFSET: 0x00AC0200
// FUNCTION: fn_17563
void GroundGeometry::Reset(int columns, int rows) {
  this->ClearGeometry();
  this->width = columns;
  this->height = rows;
  const std::array<float, 3> white = {1.0f, 1.0f, 1.0f};
  this->cells.resize(static_cast<unsigned>(columns) * static_cast<unsigned>(rows));
  this->lighting.resize(4u * static_cast<unsigned>(columns) * static_cast<unsigned>(rows), white);
  this->waterStateC = 0;
  this->waterWavePhase = 0;
}

// OFFSET: 0x00AC0350
// FUNCTION: fn_17564
void GroundBase::Reset(int, int) {
}

// OFFSET: 0x00ABDEF0
// FUNCTION: fn_17556
void GroundGeometry::Build(CGndRes& resource, const float* lightDirection, const float* diffuse, const float* ambient) {
  this->loaded = resource.loaded;
  this->Reset(resource.width, resource.height);
  CellNormals* normals = new CellNormals[resource.width * resource.height];
  this->cellSize = resource.cellSize;
  this->lightmapSet.Build(resource);
  this->tiles.clear();
  this->tiles.resize(static_cast<unsigned>(resource.tileCount));

  for (int row = 0; row < this->height; ++row) {
    for (int column = 0; column < this->width; ++column) {
      GroundCell& cell = this->cells[row * this->width + column];
      const GroundCellRecord& record = resource.cells[row * this->width + column];
      CellNormals& cellNormals = normals[row * this->width + column];

      for (int corner = 0; corner <= 3; ++corner) {
        cell.heights[corner] = record.heights[corner];
      }

      SetPoint(cell.corners[0], static_cast<float>(column - this->width / 2) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2) * this->cellSize);
      SetPoint(cell.corners[1], static_cast<float>(column - this->width / 2 + 1) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2) * this->cellSize);
      SetPoint(cell.corners[2], static_cast<float>(column - this->width / 2) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
      SetPoint(cell.corners[3], static_cast<float>(column - this->width / 2 + 1) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2 + 1) * this->cellSize);

      const int topIndex = record.tiles[0];

      if (topIndex >= 0 && topIndex < resource.tileCount) {
        GroundQuad& tile = this->tiles[topIndex];
        const GroundTileRecord& tileRecord = resource.tiles[topIndex];
        tile.color = tileRecord.color;
        tile.texture = g_texMgr.Load(resource.textureNames[tileRecord.texture], 0, false, true, false);
        SetPoint(tile.vertices[0].position, static_cast<float>(column - this->width / 2) * this->cellSize, cell.heights[0], static_cast<float>(row - this->height / 2) * this->cellSize);
        SetPoint(tile.vertices[1].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, cell.heights[1], static_cast<float>(row - this->height / 2) * this->cellSize);
        SetPoint(tile.vertices[2].position, static_cast<float>(column - this->width / 2) * this->cellSize, cell.heights[2], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
        SetPoint(tile.vertices[3].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, cell.heights[3], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
        SetTileCoordinates(tile, tileRecord, this->lightmapSet);

        for (int channel = 0; channel < 3; ++channel) {
          const int value = 2 * tile.lightmap->color[channel];
          cell.color[channel] = value > 255 ? 255 : static_cast<unsigned char>(value);
        }

        NormalVector points[4];
        SetPoint(points[0].values, 0.0f, cell.heights[0], 0.0f);
        SetPoint(points[1].values, this->cellSize, cell.heights[1], 0.0f);
        SetPoint(points[2].values, 0.0f, cell.heights[2], this->cellSize);
        SetPoint(points[3].values, this->cellSize, cell.heights[3], this->cellSize);
        TriangleNormal(cellNormals.faces[0].values, points[0].values, points[1].values, points[2].values);
        NormalizeGroundNormal(cellNormals.faces[0].values);
        TriangleNormal(cellNormals.faces[1].values, points[2].values, points[1].values, points[3].values);
        NormalizeGroundNormal(cellNormals.faces[1].values);
        cell.top = &tile;
      }

      if (row < this->height - 1) {
        const GroundCellRecord& below = resource.cells[(row + 1) * this->width + column];
        const int sideIndex = record.tiles[1];

        if (sideIndex >= 0 && sideIndex < resource.tileCount) {
          GroundQuad& tile = this->tiles[sideIndex];
          const GroundTileRecord& tileRecord = resource.tiles[sideIndex];
          tile.color = tileRecord.color;
          tile.texture = g_texMgr.Load(resource.textureNames[tileRecord.texture], 0, false, true, false);
          SetPoint(tile.vertices[0].position, static_cast<float>(column - this->width / 2) * this->cellSize, record.heights[2], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
          SetPoint(tile.vertices[1].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, record.heights[3], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
          SetPoint(tile.vertices[2].position, static_cast<float>(column - this->width / 2) * this->cellSize, below.heights[0], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
          SetPoint(tile.vertices[3].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, below.heights[1], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
          SetTileCoordinates(tile, tileRecord, this->lightmapSet);

          if (below.heights[0] > record.heights[2]) {
            SetPoint(cellNormals.side2.values, 0.0f, 0.0f, -1.0f);
          } else {
            SetPoint(cellNormals.side2.values, 0.0f, 0.0f, 1.0f);
          }

          cell.side2 = &tile;
        }
      }

      if (column < this->width - 1) {
        const GroundCellRecord& right = resource.cells[row * this->width + column + 1];
        const int sideIndex = record.tiles[2];

        if (sideIndex >= 0 && sideIndex < resource.tileCount) {
          const GroundTileRecord& tileRecord = resource.tiles[sideIndex];
          GroundQuad& tile = this->tiles[sideIndex];
          tile.color = tileRecord.color;
          tile.texture = g_texMgr.Load(resource.textureNames[tileRecord.texture], 0, false, true, false);
          SetPoint(tile.vertices[0].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, record.heights[3], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
          SetPoint(tile.vertices[1].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, record.heights[1], static_cast<float>(row - this->height / 2) * this->cellSize);
          SetPoint(tile.vertices[2].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, right.heights[2], static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
          SetPoint(tile.vertices[3].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, right.heights[0], static_cast<float>(row - this->height / 2) * this->cellSize);
          SetTileCoordinates(tile, tileRecord, this->lightmapSet);

          cell.frame = 0xFFFFFFFFu;

          if (right.heights[0] > record.heights[2]) {
            SetPoint(cellNormals.side1.values, -1.0f, 0.0f, 0.0f);
          } else {
            SetPoint(cellNormals.side1.values, 1.0f, 0.0f, 0.0f);
          }

          cell.side1 = &tile;
        }
      }
    }
  }

  for (int row = 0; row < this->height; ++row) {
    for (int column = 0; column < this->width; ++column) {
      GroundCell* cells = this->cells.data();
      const int index = row * this->width + column;
      GroundCell& cell = cells[index];
      const CellNormals& cellNormals = normals[index];
      NormalVector smooth[4];
      VertexColor color;
      GroundNeighbor neighbors[DIRECTION_COUNT];

      if (column >= 1 && row >= 1) {
        const int neighbor = (row - 1) * this->width + column - 1;
        neighbors[NORTHWEST].cell = &cells[neighbor];
        neighbors[NORTHWEST].normals = &normals[neighbor];
      } else {
        neighbors[NORTHWEST].normals = nullptr;
        neighbors[NORTHWEST].cell = nullptr;
      }

      if (row >= 1) {
        const int neighbor = (row - 1) * this->width + column;
        neighbors[NORTH].cell = &cells[neighbor];
        neighbors[NORTH].normals = &normals[neighbor];
      } else {
        neighbors[NORTH].normals = nullptr;
        neighbors[NORTH].cell = nullptr;
      }

      if (column < this->width - 1 && row >= 1) {
        const int neighbor = (row - 1) * this->width + column + 1;
        neighbors[NORTHEAST].cell = &cells[neighbor];
        neighbors[NORTHEAST].normals = &normals[neighbor];
      } else {
        neighbors[NORTHEAST].normals = nullptr;
        neighbors[NORTHEAST].cell = nullptr;
      }

      if (column >= 1) {
        const int neighbor = row * this->width + column - 1;
        neighbors[WEST].cell = &cells[neighbor];
        neighbors[WEST].normals = &normals[neighbor];
      } else {
        neighbors[WEST].normals = nullptr;
        neighbors[WEST].cell = nullptr;
      }

      if (column < this->width - 1) {
        const int neighbor = row * this->width + column + 1;
        neighbors[EAST].cell = &cells[neighbor];
        neighbors[EAST].normals = &normals[neighbor];
      } else {
        neighbors[EAST].normals = nullptr;
        neighbors[EAST].cell = nullptr;
      }

      if (column >= 1 && row < this->height - 1) {
        const int neighbor = (row + 1) * this->width + column - 1;
        neighbors[SOUTHWEST].cell = &cells[neighbor];
        neighbors[SOUTHWEST].normals = &normals[neighbor];
      } else {
        neighbors[SOUTHWEST].normals = nullptr;
        neighbors[SOUTHWEST].cell = nullptr;
      }

      if (row < this->height - 1) {
        const int neighbor = (row + 1) * this->width + column;
        neighbors[SOUTH].cell = &cells[neighbor];
        neighbors[SOUTH].normals = &normals[neighbor];
      } else {
        neighbors[SOUTH].normals = nullptr;
        neighbors[SOUTH].cell = nullptr;
      }

      if (column < this->width - 1 && row < this->height - 1) {
        const int neighbor = (row + 1) * this->width + column + 1;
        neighbors[SOUTHEAST].cell = &cells[neighbor];
        neighbors[SOUTHEAST].normals = &normals[neighbor];
      } else {
        neighbors[SOUTHEAST].normals = nullptr;
        neighbors[SOUTHEAST].cell = nullptr;
      }

      SetPoint(smooth[0].values, 0.0f, 0.0f, 0.0f);
      Add(smooth[0].values, cellNormals.faces[0].values);

      if (neighbors[NORTH].cell && neighbors[NORTH].cell->heights[2] == cell.heights[0]) {
        Add(smooth[0].values, neighbors[NORTH].normals->faces[0].values);
        Add(smooth[0].values, neighbors[NORTH].normals->faces[1].values);
      }

      if (neighbors[WEST].cell && neighbors[WEST].cell->heights[1] == cell.heights[0]) {
        Add(smooth[0].values, neighbors[WEST].normals->faces[0].values);
        Add(smooth[0].values, neighbors[WEST].normals->faces[1].values);
      }

      if (neighbors[NORTHWEST].cell && neighbors[NORTHWEST].cell->heights[3] == cell.heights[0]) {
        Add(smooth[0].values, neighbors[NORTHWEST].normals->faces[1].values);
      }

      SetPoint(smooth[1].values, 0.0f, 0.0f, 0.0f);
      Add(smooth[1].values, cellNormals.faces[0].values);
      Add(smooth[1].values, cellNormals.faces[1].values);

      if (neighbors[EAST].cell && neighbors[EAST].cell->heights[0] == cell.heights[1]) {
        Add(smooth[1].values, neighbors[EAST].normals->faces[0].values);
      }

      if (neighbors[NORTH].cell && neighbors[NORTH].cell->heights[3] == cell.heights[1]) {
        Add(smooth[1].values, neighbors[NORTH].normals->faces[1].values);
      }

      if (neighbors[NORTHEAST].cell && neighbors[NORTHEAST].cell->heights[2] == cell.heights[1]) {
        Add(smooth[1].values, neighbors[NORTHEAST].normals->faces[0].values);
        Add(smooth[1].values, neighbors[NORTHEAST].normals->faces[1].values);
      }

      SetPoint(smooth[2].values, 0.0f, 0.0f, 0.0f);
      Add(smooth[2].values, cellNormals.faces[0].values);
      Add(smooth[2].values, cellNormals.faces[1].values);

      if (neighbors[WEST].cell && neighbors[WEST].cell->heights[3] == cell.heights[2]) {
        Add(smooth[2].values, neighbors[WEST].normals->faces[1].values);
      }

      if (neighbors[SOUTH].cell && neighbors[SOUTH].cell->heights[0] == cell.heights[2]) {
        Add(smooth[2].values, neighbors[SOUTH].normals->faces[0].values);
      }

      if (neighbors[SOUTHWEST].cell && neighbors[SOUTHWEST].cell->heights[1] == cell.heights[2]) {
        Add(smooth[2].values, neighbors[SOUTHWEST].normals->faces[0].values);
        Add(smooth[2].values, neighbors[SOUTHWEST].normals->faces[1].values);
      }

      SetPoint(smooth[3].values, 0.0f, 0.0f, 0.0f);
      Add(smooth[3].values, cellNormals.faces[0].values);

      if (neighbors[EAST].cell && neighbors[EAST].cell->heights[2] == cell.heights[3]) {
        Add(smooth[3].values, neighbors[EAST].normals->faces[0].values);
        Add(smooth[3].values, neighbors[EAST].normals->faces[1].values);
      }

      if (neighbors[SOUTH].cell && neighbors[SOUTH].cell->heights[1] == cell.heights[3]) {
        Add(smooth[3].values, neighbors[SOUTH].normals->faces[0].values);
        Add(smooth[3].values, neighbors[SOUTH].normals->faces[1].values);
      }

      if (neighbors[SOUTHEAST].cell && neighbors[SOUTHEAST].cell->heights[0] == cell.heights[3]) {
        Add(smooth[3].values, neighbors[SOUTHEAST].normals->faces[0].values);
      }

      if (cell.top) {
        for (int corner = 0; corner < 4; ++corner) {
          float* normal = smooth[corner].values;
          NormalizeGroundNormal(normal);
          const float dot = normal[1] * lightDirection[1] + normal[0] * lightDirection[0] + normal[2] * lightDirection[2];
          const float amount = dot > 0.0f ? dot : 0.0f;
          const float red = std::min(1.0f, amount * diffuse[0] + ambient[0]);
          const float green = std::min(1.0f, amount * diffuse[1] + ambient[1]);
          const float blue = std::min(1.0f, amount * diffuse[2] + ambient[2]);
          color.value = 0xFFFFFFFFu;
          const GroundCell* source = nullptr;

          switch (corner) {
          case 0:
            color.value = cells[index].top->color;
            break;
          case 1:
            source = neighbors[EAST].cell;
            break;
          case 2:
            source = neighbors[SOUTH].cell;
            break;
          case 3:
            source = neighbors[SOUTHEAST].cell;
            break;
          }

          if (source && source->top) {
            color.value = source->top->color;
          }

          Shade(color, red, green, blue);
          cells[index].top->vertices[corner].color = color.value;
        }
      }

      if (cells[index].side2) {
        for (int corner = 0; corner < 4; ++corner) {
          const float* normal = cellNormals.side2.values;
          const float dot = lightDirection[1] * normal[1] + normal[0] * lightDirection[0] + lightDirection[2] * normal[2];
          const float amount = dot > 0.0f ? dot : 0.0f;
          const float red = std::min(1.0f, amount * diffuse[0] + ambient[0]);
          const float green = std::min(1.0f, amount * diffuse[1] + ambient[1]);
          const float blue = std::min(1.0f, amount * diffuse[2] + ambient[2]);
          color.value = 0xFFFFFFFFu;
          const GroundCell* source = nullptr;

          switch (corner) {
          case 0:
          case 2:
            source = neighbors[SOUTH].cell;
            break;
          case 1:
          case 3:
            source = neighbors[SOUTHEAST].cell;
            break;
          }

          if (source && source->top) {
            color.value = source->top->color;
          }

          Shade(color, red, green, blue);
          cells[index].side2->vertices[corner].color = color.value;
        }
      }

      if (cells[index].side1) {
        for (int corner = 0; corner < 4; ++corner) {
          const float* normal = cellNormals.side1.values;
          const float dot = lightDirection[1] * normal[1] + normal[0] * lightDirection[0] + lightDirection[2] * normal[2];
          const float amount = dot > 0.0f ? dot : 0.0f;
          const float red = std::min(1.0f, amount * diffuse[0] + ambient[0]);
          const float green = std::min(1.0f, amount * diffuse[1] + ambient[1]);
          const float blue = std::min(1.0f, amount * diffuse[2] + ambient[2]);
          color.value = 0xFFFFFFFFu;
          const GroundCell* source = nullptr;

          switch (corner) {
          case 0:
          case 2:
            source = neighbors[SOUTHEAST].cell;
            break;
          case 1:
          case 3:
            source = neighbors[EAST].cell;
            break;
          }

          if (source && source->top) {
            color.value = source->top->color;
          }

          Shade(color, red, green, blue);
          cells[index].side1->vertices[corner].color = color.value;
        }
      }
    }
  }

  delete[] normals;
}

// OFFSET: 0x00ABFB00
// FUNCTION: fn_17557
void GroundBase::Build(CGndRes&, const float*, const float*, const float*) {
}

// OFFSET: 0x00AC0990
// FUNCTION: fn_17566
void GroundGeometry::RenderLod(int) {
}

// OFFSET: 0x00AC09A0
// FUNCTION: fn_17567
void GroundBase::RenderLod(int) {
}

// OFFSET: 0x00AC1510
// FUNCTION: fn_17582
void GroundBase::UpdateWater() {
}

// OFFSET: 0x00AC1520
// FUNCTION: fn_17583
bool GroundGeometry::IsNewVer() {
  return true;
}

// OFFSET: 0x00AC3080
// FUNCTION: fn_17598
void GroundBase::SetGndRiseAmount(float, int, int) {
}

// OFFSET: 0x00AC1530
// FUNCTION: fn_17584
bool GroundBase::IsNewVer() {
  return false;
}

// OFFSET: 0x00AC3030
// FUNCTION: fn_17596
void GroundBase::ClearGeometry() {
}

// OFFSET: 0x00AC3370
// FUNCTION: fn_17601
void GroundBase::ImportWater(const CGndRes&) {
}

// OFFSET: 0x00AC38A0
// FUNCTION: fn_17605
void GroundBase::DrawTerrainOverlay(const float*, int, int, std::uint32_t, CTexture*) const {
}
