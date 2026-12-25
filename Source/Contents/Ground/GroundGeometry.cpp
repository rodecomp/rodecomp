#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/World/GroundResource.h"

#include "Utility/Math/AffineMatrix.h"

#include <algorithm>

namespace {
  struct CellNormals {
    // OFFSET: 0x00ABD9A0
    // FUNCTION: fn_45866
    CellNormals() = default;

    /* 0000 */ ZeroVector3d faces[2];
    /* 0018 */ ZeroVector3d side2;
    /* 0024 */ ZeroVector3d side1;
  };

  enum GroundDirection {
    CENTER,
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

  // INLINED
  float DotProduct(const vector3d& a, const float* b) {
    return a.x * b[0] + a.y * b[1] + a.z * b[2];
  }

  // INLINED
  float Greater(float a, float b) {
    return a > b ? a : b;
  }

  // INLINED
  float Lower(float a, float b) {
    return a < b ? a : b;
  }

  // INLINED
  void SetPosition(float* position, float x, float y, float z) {
    position[0] = x;
    position[1] = y;
    position[2] = z;
  }

  // INLINED
  void NormalizeVector(vector3d& v) {
    const float inverse = 1.0f / SquareRoot(v.y * v.y + v.x * v.x + v.z * v.z);
    v *= inverse;
  }

  // INLINED
  void SetUV(float& u, float& v, float x, float y) {
    u = x;
    v = y;
  }

  // INLINED
  __forceinline void SetTileCoordinates(GroundQuad& tile, const GroundTileRecord& tileRecord, GroundLightmapSet& lightmapSet) {
    const float width = static_cast<float>(tile.texture->ImageWidth());
    const float textureWidth = static_cast<float>(tile.texture->TextureWidth());
    const float height = static_cast<float>(tile.texture->ImageHeight());
    const float textureHeight = static_cast<float>(tile.texture->TextureHeight());
    const float scaleU = width / textureWidth;
    const float scaleV = height / textureHeight;
    SetUV(tile.vertices[0].u, tile.vertices[0].v, tileRecord.u[0] * scaleU, tileRecord.v[0] * scaleV);
    SetUV(tile.vertices[1].u, tile.vertices[1].v, tileRecord.u[1] * scaleU, tileRecord.v[1] * scaleV);
    SetUV(tile.vertices[2].u, tile.vertices[2].v, tileRecord.u[2] * scaleU, tileRecord.v[2] * scaleV);
    SetUV(tile.vertices[3].u, tile.vertices[3].v, tileRecord.u[3] * scaleU, tileRecord.v[3] * scaleV);
    tile.lightmap = &lightmapSet.lightmaps[tileRecord.lightmap];
    tile.lightmapTexture = tile.lightmap->texture;
    const GroundLightmap& lightmap = *tile.lightmap;

    SetUV(tile.vertices[0].lightU, tile.vertices[0].lightV, lightmap.uv[0][0], lightmap.uv[0][1]);
    SetUV(tile.vertices[1].lightU, tile.vertices[1].lightV, lightmap.uv[1][0], lightmap.uv[1][1]);
    SetUV(tile.vertices[2].lightU, tile.vertices[2].lightV, lightmap.uv[2][0], lightmap.uv[2][1]);
    SetUV(tile.vertices[3].lightU, tile.vertices[3].lightV, lightmap.uv[3][0], lightmap.uv[3][1]);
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
  void SetPoint(vector3d& point, float x, float y, float z) {
    point.x = x;
    point.y = y;
    point.z = z;
  }

  // INLINED
  vector3d operator-(const vector3d& a, const vector3d& b) {
    const vector3d result = {a.x - b.x, a.y - b.y, a.z - b.z};
    return result;
  }

  // INLINED
  void CrossProduct(vector3d& out, const vector3d& a, const vector3d& b) {
    out.x = a.y * b.z - a.z * b.y;
    out.y = a.z * b.x - a.x * b.z;
    out.z = a.x * b.y - a.y * b.x;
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
      const GroundCellRecord& record = resource.cells[row * this->width + column];
      CellNormals& cellNormals = normals[row * this->width + column];
      GroundCell& cell = this->cells[row * this->width + column];

      for (int corner = 0; corner <= 3; ++corner) {
        cell.heights[corner] = record.heights[corner];
      }

      cell.corners[0].Set(static_cast<float>(column - this->width / 2) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2) * this->cellSize);
      cell.corners[1].Set(static_cast<float>(column - this->width / 2 + 1) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2) * this->cellSize);
      cell.corners[2].Set(static_cast<float>(column - this->width / 2) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2 + 1) * this->cellSize);
      cell.corners[3].Set(
        static_cast<float>(column - this->width / 2 + 1) * this->cellSize, 0.0f, static_cast<float>(row - this->height / 2 + 1) * this->cellSize
      );

      const int topIndex = record.tiles[0];

      if (topIndex >= 0 && topIndex < resource.tileCount) {
        GroundQuad& tile = this->tiles[topIndex];
        const GroundTileRecord& tileRecord = resource.tiles[topIndex];
        tile.color = tileRecord.color;
        tile.texture = g_texMgr.Load(resource.textureNames[tileRecord.texture], 0, false, true, false);
        SetPosition(
          tile.vertices[0].position, static_cast<float>(column - this->width / 2) * this->cellSize, cell.heights[0],
          static_cast<float>(row - this->height / 2) * this->cellSize
        );
        SetPosition(
          tile.vertices[1].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, cell.heights[1],
          static_cast<float>(row - this->height / 2) * this->cellSize
        );
        SetPosition(
          tile.vertices[2].position, static_cast<float>(column - this->width / 2) * this->cellSize, cell.heights[2],
          static_cast<float>(row - this->height / 2 + 1) * this->cellSize
        );
        SetPosition(
          tile.vertices[3].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, cell.heights[3],
          static_cast<float>(row - this->height / 2 + 1) * this->cellSize
        );
        SetTileCoordinates(tile, tileRecord, this->lightmapSet);

        for (int channel = 0; channel < 3; ++channel) {
          const int value = 2 * tile.lightmap->color[channel];
          cell.color[channel] = value > 255 ? 255 : static_cast<unsigned char>(value);
        }

        ZeroVector3d points[4];
        SetPoint(points[0], 0.0f, cell.heights[0], 0.0f);
        SetPoint(points[1], this->cellSize, cell.heights[1], 0.0f);
        SetPoint(points[2], 0.0f, cell.heights[2], this->cellSize);
        SetPoint(points[3], this->cellSize, cell.heights[3], this->cellSize);
        const vector3d second = points[2] - points[0];
        const vector3d first = points[2] - points[1];
        CrossProduct(cellNormals.faces[0], first, second);
        NormalizeVector(cellNormals.faces[0]);
        const vector3d fourth = points[3] - points[2];
        const vector3d third = points[3] - points[1];
        CrossProduct(cellNormals.faces[1], third, fourth);
        NormalizeVector(cellNormals.faces[1]);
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
          SetPosition(
            tile.vertices[0].position, static_cast<float>(column - this->width / 2) * this->cellSize, record.heights[2],
            static_cast<float>(row - this->height / 2 + 1) * this->cellSize
          );
          SetPosition(
            tile.vertices[1].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, record.heights[3],
            static_cast<float>(row - this->height / 2 + 1) * this->cellSize
          );
          SetPosition(
            tile.vertices[2].position, static_cast<float>(column - this->width / 2) * this->cellSize, below.heights[0],
            static_cast<float>(row - this->height / 2 + 1) * this->cellSize
          );
          SetPosition(
            tile.vertices[3].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, below.heights[1],
            static_cast<float>(row - this->height / 2 + 1) * this->cellSize
          );
          SetTileCoordinates(tile, tileRecord, this->lightmapSet);

          if (below.heights[0] > record.heights[2]) {
            cellNormals.side2.Set(0.0f, 0.0f, -1.0f);
          } else {
            cellNormals.side2.Set(0.0f, 0.0f, 1.0f);
          }

          cell.side2 = &tile;
        }
      }

      if (column < this->width - 1) {
        const GroundCellRecord& right = resource.cells[row * this->width + column + 1];
        const int sideIndex = record.tiles[2];

        if (sideIndex >= 0 && sideIndex < resource.tileCount) {
          GroundQuad& tile = this->tiles[sideIndex];
          const GroundTileRecord& tileRecord = resource.tiles[sideIndex];
          tile.color = tileRecord.color;
          tile.texture = g_texMgr.Load(resource.textureNames[tileRecord.texture], 0, false, true, false);
          SetPosition(
            tile.vertices[0].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, record.heights[3],
            static_cast<float>(row - this->height / 2 + 1) * this->cellSize
          );
          SetPosition(
            tile.vertices[1].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, record.heights[1],
            static_cast<float>(row - this->height / 2) * this->cellSize
          );
          SetPosition(
            tile.vertices[2].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, right.heights[2],
            static_cast<float>(row - this->height / 2 + 1) * this->cellSize
          );
          SetPosition(
            tile.vertices[3].position, static_cast<float>(column - this->width / 2 + 1) * this->cellSize, right.heights[0],
            static_cast<float>(row - this->height / 2) * this->cellSize
          );
          SetTileCoordinates(tile, tileRecord, this->lightmapSet);

          cell.frame = 0xFFFFFFFFu;

          if (right.heights[0] > record.heights[2]) {
            cellNormals.side1.Set(-1.0f, 0.0f, 0.0f);
          } else {
            cellNormals.side1.Set(1.0f, 0.0f, 0.0f);
          }

          cell.side1 = &tile;
        }
      }
    }
  }

  for (int row = 0; row < this->height; ++row) {
    for (int column = 0; column < this->width; ++column) {
      CellNormals* neighborNormals[DIRECTION_COUNT];
      GroundCell* neighborCells[DIRECTION_COUNT];
      neighborCells[CENTER] = &this->cells[row * this->width + column];
      GroundCell* cell = neighborCells[CENTER];
      neighborNormals[CENTER] = &normals[row * this->width + column];
      ZeroVector3d smooth[4];
      if (column >= 1 && row >= 1) {
        neighborCells[NORTHWEST] = &this->cells[(row - 1) * this->width + column - 1];
        neighborNormals[NORTHWEST] = &normals[column - 1 + (row - 1) * this->width];
      } else {
        neighborNormals[NORTHWEST] = nullptr;
        neighborCells[NORTHWEST] = nullptr;
      }

      if (row >= 1) {
        neighborCells[NORTH] = &this->cells[(row - 1) * this->width + column];
        neighborNormals[NORTH] = &normals[column + (row - 1) * this->width];
      } else {
        neighborNormals[NORTH] = nullptr;
        neighborCells[NORTH] = nullptr;
      }

      if (column < this->width - 1 && row >= 1) {
        neighborCells[NORTHEAST] = &this->cells[(row - 1) * this->width + column + 1];
        neighborNormals[NORTHEAST] = &normals[column + 1 + (row - 1) * this->width];
      } else {
        neighborNormals[NORTHEAST] = nullptr;
        neighborCells[NORTHEAST] = nullptr;
      }

      if (column >= 1) {
        neighborCells[WEST] = &this->cells[row * this->width + column - 1];
        neighborNormals[WEST] = &normals[column - 1 + row * this->width];
      } else {
        neighborNormals[WEST] = nullptr;
        neighborCells[WEST] = nullptr;
      }

      if (column < this->width - 1) {
        neighborCells[EAST] = &this->cells[row * this->width + column + 1];
        neighborNormals[EAST] = &normals[column + 1 + row * this->width];
      } else {
        neighborNormals[EAST] = nullptr;
        neighborCells[EAST] = nullptr;
      }

      if (column >= 1 && row < this->height - 1) {
        neighborCells[SOUTHWEST] = &this->cells[(row + 1) * this->width + column - 1];
        neighborNormals[SOUTHWEST] = &normals[column - 1 + (row + 1) * this->width];
      } else {
        neighborNormals[SOUTHWEST] = nullptr;
        neighborCells[SOUTHWEST] = nullptr;
      }

      if (row < this->height - 1) {
        neighborCells[SOUTH] = &this->cells[(row + 1) * this->width + column];
        neighborNormals[SOUTH] = &normals[column + (row + 1) * this->width];
      } else {
        neighborNormals[SOUTH] = nullptr;
        neighborCells[SOUTH] = nullptr;
      }

      if (column < this->width - 1 && row < this->height - 1) {
        neighborCells[SOUTHEAST] = &this->cells[(row + 1) * this->width + column + 1];
        neighborNormals[SOUTHEAST] = &normals[column + 1 + (row + 1) * this->width];
      } else {
        neighborNormals[SOUTHEAST] = nullptr;
        neighborCells[SOUTHEAST] = nullptr;
      }

      smooth[0].Set(0.0f, 0.0f, 0.0f);
      smooth[0] += neighborNormals[CENTER]->faces[0];
      if (neighborCells[NORTH]) {
        if (neighborCells[NORTH]->heights[2] == neighborCells[CENTER]->heights[0]) {
          smooth[0] += neighborNormals[NORTH]->faces[0];
          smooth[0] += neighborNormals[NORTH]->faces[1];
        }
      }

      if (neighborCells[WEST]) {
        if (neighborCells[WEST]->heights[1] == neighborCells[CENTER]->heights[0]) {
          smooth[0] += neighborNormals[WEST]->faces[0];
          smooth[0] += neighborNormals[WEST]->faces[1];
        }
      }

      if (neighborCells[NORTHWEST]) {
        if (neighborCells[NORTHWEST]->heights[3] == neighborCells[CENTER]->heights[0]) {
          smooth[0] += neighborNormals[NORTHWEST]->faces[1];
        }
      }

      smooth[1].Set(0.0f, 0.0f, 0.0f);
      smooth[1] += neighborNormals[CENTER]->faces[0];
      smooth[1] += neighborNormals[CENTER]->faces[1];
      if (neighborCells[EAST]) {
        if (neighborCells[EAST]->heights[0] == neighborCells[CENTER]->heights[1]) {
          smooth[1] += neighborNormals[EAST]->faces[0];
        }
      }

      if (neighborCells[NORTH]) {
        if (neighborCells[NORTH]->heights[3] == neighborCells[CENTER]->heights[1]) {
          smooth[1] += neighborNormals[NORTH]->faces[1];
        }
      }

      if (neighborCells[NORTHEAST]) {
        if (neighborCells[NORTHEAST]->heights[2] == neighborCells[CENTER]->heights[1]) {
          smooth[1] += neighborNormals[NORTHEAST]->faces[0];
          smooth[1] += neighborNormals[NORTHEAST]->faces[1];
        }
      }

      smooth[2].Set(0.0f, 0.0f, 0.0f);
      smooth[2] += neighborNormals[CENTER]->faces[0];
      smooth[2] += neighborNormals[CENTER]->faces[1];
      if (neighborCells[WEST]) {
        if (neighborCells[WEST]->heights[3] == neighborCells[CENTER]->heights[2]) {
          smooth[2] += neighborNormals[WEST]->faces[1];
        }
      }

      if (neighborCells[SOUTH]) {
        if (neighborCells[SOUTH]->heights[0] == neighborCells[CENTER]->heights[2]) {
          smooth[2] += neighborNormals[SOUTH]->faces[0];
        }
      }

      if (neighborCells[SOUTHWEST]) {
        if (neighborCells[SOUTHWEST]->heights[1] == neighborCells[CENTER]->heights[2]) {
          smooth[2] += neighborNormals[SOUTHWEST]->faces[0];
          smooth[2] += neighborNormals[SOUTHWEST]->faces[1];
        }
      }

      smooth[3].Set(0.0f, 0.0f, 0.0f);
      smooth[3] += neighborNormals[CENTER]->faces[0];
      if (neighborCells[EAST]) {
        if (neighborCells[EAST]->heights[2] == neighborCells[CENTER]->heights[3]) {
          smooth[3] += neighborNormals[EAST]->faces[0];
          smooth[3] += neighborNormals[EAST]->faces[1];
        }
      }

      if (neighborCells[SOUTH]) {
        if (neighborCells[SOUTH]->heights[1] == neighborCells[CENTER]->heights[3]) {
          smooth[3] += neighborNormals[SOUTH]->faces[0];
          smooth[3] += neighborNormals[SOUTH]->faces[1];
        }
      }

      if (neighborCells[SOUTHEAST]) {
        if (neighborCells[SOUTHEAST]->heights[0] == neighborCells[CENTER]->heights[3]) {
          smooth[3] += neighborNormals[SOUTHEAST]->faces[0];
        }
      }

      float red, green, blue;
      if (cell->top) {
        for (int corner = 0; corner < 4; ++corner) {
          NormalizeVector(smooth[corner]);
          const float intensity = Greater(DotProduct(smooth[corner], lightDirection), 0.0f);
          red = Lower(intensity * diffuse[0] + ambient[0], 1.0f);
          green = Lower(intensity * diffuse[1] + ambient[1], 1.0f);
          blue = Lower(intensity * diffuse[2] + ambient[2], 1.0f);
          VertexColor color;
          color.value = 0xFFFFFFFFu;
          switch (corner) {
          case 0:
            color.value = neighborCells[CENTER]->top->color;
            break;
          case 1:
            if (neighborCells[EAST] && neighborCells[EAST]->top) {
              color.value = neighborCells[EAST]->top->color;
            }
            break;
          case 2:
            if (neighborCells[SOUTH] && neighborCells[SOUTH]->top) {
              color.value = neighborCells[SOUTH]->top->color;
            }
            break;
          case 3:
            if (neighborCells[SOUTHEAST] && neighborCells[SOUTHEAST]->top) {
              color.value = neighborCells[SOUTHEAST]->top->color;
            }
            break;
          }

          color.alpha = 255;
          color.red = static_cast<unsigned char>(color.red * red);
          color.green = static_cast<unsigned char>(color.green * green);
          color.blue = static_cast<unsigned char>(color.blue * blue);
          cell->top->vertices[corner].color = color.value;
        }
      }

      if (cell->side2) {
        for (int corner = 0; corner < 4; ++corner) {
          const float intensity = Greater(DotProduct(neighborNormals[CENTER]->side2, lightDirection), 0.0f);
          red = Lower(intensity * diffuse[0] + ambient[0], 1.0f);
          green = Lower(intensity * diffuse[1] + ambient[1], 1.0f);
          blue = Lower(intensity * diffuse[2] + ambient[2], 1.0f);
          VertexColor color;
          color.value = 0xFFFFFFFFu;
          switch (corner) {
          case 0:
          case 2:
            if (neighborCells[SOUTH] && neighborCells[SOUTH]->top) {
              color.value = neighborCells[SOUTH]->top->color;
            }
            break;
          case 1:
          case 3:
            if (neighborCells[SOUTHEAST] && neighborCells[SOUTHEAST]->top) {
              color.value = neighborCells[SOUTHEAST]->top->color;
            }
            break;
          }

          color.alpha = 255;
          color.red = static_cast<unsigned char>(color.red * red);
          color.green = static_cast<unsigned char>(color.green * green);
          color.blue = static_cast<unsigned char>(color.blue * blue);
          cell->side2->vertices[corner].color = color.value;
        }
      }

      if (cell->side1) {
        for (int corner = 0; corner < 4; ++corner) {
          const float intensity = Greater(DotProduct(neighborNormals[CENTER]->side1, lightDirection), 0.0f);
          red = Lower(intensity * diffuse[0] + ambient[0], 1.0f);
          green = Lower(intensity * diffuse[1] + ambient[1], 1.0f);
          blue = Lower(intensity * diffuse[2] + ambient[2], 1.0f);
          VertexColor color;
          color.value = 0xFFFFFFFFu;
          switch (corner) {
          case 0:
          case 2:
            if (neighborCells[SOUTHEAST] && neighborCells[SOUTHEAST]->top) {
              color.value = neighborCells[SOUTHEAST]->top->color;
            }
            break;
          case 1:
          case 3:
            if (neighborCells[EAST] && neighborCells[EAST]->top) {
              color.value = neighborCells[EAST]->top->color;
            }
            break;
          }

          color.alpha = 255;
          color.red = static_cast<unsigned char>(color.red * red);
          color.green = static_cast<unsigned char>(color.green * green);
          color.blue = static_cast<unsigned char>(color.blue * blue);
          cell->side1->vertices[corner].color = color.value;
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
