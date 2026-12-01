#include "Contents/Ground/GroundGeometry.h"
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/RayTriangle.h"

#include <cstring>

// OFFSET: 0x00AC1010
// FUNCTION: fn_17574
void GroundGeometry::CellBounds(int column, int row, float& minimum, float& maximum) const {
  if (column < 0 || column >= this->width || row < 0 || row >= this->height) {
    minimum = 0.0f;
    maximum = 0.0f;
    return;
  }

  float high = -999999.0f;
  minimum = 999999.0f;
  maximum = high;
  const GroundQuad* quad = this->cells[static_cast<unsigned>(column) + static_cast<unsigned>(row) * static_cast<unsigned>(this->width)].top;

  if (quad) {
    const float height0 = quad->vertices[0].position[1];
    const float height1 = quad->vertices[1].position[1];
    const float height2 = quad->vertices[2].position[1];
    const float height3 = quad->vertices[3].position[1];

    if (height0 > high) {
      maximum = height0;
      high = height0;
    }

    if (height1 > high) {
      maximum = height1;
      high = height1;
    }

    if (height2 > high) {
      maximum = height2;
      high = height2;
    }

    if (height3 > high) {
      maximum = height3;
    }

    float low = minimum;

    if (low > height0) {
      minimum = height0;
      low = height0;
    }

    if (low > height1) {
      minimum = height1;
      low = height1;
    }

    if (low > height2) {
      minimum = height2;
      low = height2;
    }

    if (low > height3) {
      minimum = height3;
    }
  }
}

// OFFSET: 0x00AC1110
// FUNCTION: fn_17575
void GroundBase::HeightBounds(const int*, float&, float&) const {
}

// OFFSET: 0x00AC1120
// FUNCTION: fn_17576
void GroundBase::CellBounds(int, int, float&, float&) const {
}

// OFFSET: 0x00AC0E30
// FUNCTION: fn_17572
bool GroundBase::CellVertices(float* vertices, int column, int row) const {
  const TerrainHeightCell* cell = this->terrain->CellAt(column, row);
  if (!cell) {
    return false;
  }

  vertices[1] = cell->heights[0];
  vertices[4] = cell->heights[1];
  vertices[7] = cell->heights[2];
  vertices[10] = cell->heights[3];

  return true;
}

// OFFSET: 0x00AC0D40
// FUNCTION: fn_17571
bool GroundGeometry::CellVertices(float* vertices, int column, int row) const {
  if (column < 0 || (column >> 1) >= this->width || row < 0 || (row >> 1) >= this->height) {
    return false;
  }

  const GroundQuad* quad = this->cells[static_cast<unsigned>(column >> 1) + static_cast<unsigned>(row >> 1) * static_cast<unsigned>(this->width)].top;

  if (!quad) {
    return false;
  }

  for (unsigned corner = 0; corner < 4; ++corner) {
    for (unsigned axis = 0; axis < 3; ++axis) {
      vertices[corner * 3 + axis] = quad->vertices[corner].position[axis];
    }
  }

  GroundBase::CellVertices(vertices, column, row);
  return true;
}

namespace {
  struct PickVertex {
    // INLINED
    PickVertex() {
      this->x = 0.0f;
      this->y = 0.0f;
      this->z = 0.0f;
    }

    float x;
    float y;
    float z;
  };
}

// INLINED
static __forceinline void MarkQuadRay(const float* ray, GroundCell* cells, unsigned index, GroundQuad* GroundCell::* member, float limit, float& u, float& v, float& distance) {
  if (!(cells[index].*member)) {
    return;
  }

  PickVertex vertices[4];

  for (unsigned corner = 0; corner < 4; ++corner) {
    vertices[corner].x = (cells[index].*member)->vertices[corner].position[0];
    vertices[corner].y = (cells[index].*member)->vertices[corner].position[1];
    vertices[corner].z = (cells[index].*member)->vertices[corner].position[2];
  }

  if (IntersectRayTriangle(ray, &vertices[0].x, &vertices[1].x, &vertices[2].x, u, v, distance) && limit > distance) {
    (cells[index].*member)->selected = 1;
  }

  if ((cells[index].*member)->selected == 0 && IntersectRayTriangle(ray, &vertices[1].x, &vertices[3].x, &vertices[2].x, u, v, distance) && limit > distance) {
    (cells[index].*member)->selected = 1;
  }
}

// OFFSET: 0x00ABFD60
// FUNCTION: fn_17560
void GroundGeometry::MarkRay(const float* ray, int column, int row, float limit) {
  if (column < 0 || column >= this->width || row < 0 || row >= this->height) {
    return;
  }

  GroundCell* const cells = this->cells.data();
  const unsigned index = static_cast<unsigned>(column) + static_cast<unsigned>(row) * static_cast<unsigned>(this->width);
  float u;
  float v;
  float distance;
  MarkQuadRay(ray, cells, index, &GroundCell::top, limit, u, v, distance);
  MarkQuadRay(ray, cells, index, &GroundCell::side2, limit, u, v, distance);
  MarkQuadRay(ray, cells, index, &GroundCell::side1, limit, u, v, distance);
}

// OFFSET: 0x00AC0170
// FUNCTION: fn_17561
void GroundBase::MarkRay(const float*, int, int, float) {
}
