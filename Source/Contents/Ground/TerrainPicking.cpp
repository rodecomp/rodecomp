#include <algorithm>
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/RayTriangle.h"

// OFFSET: 0x00749300
// FUNCTION: fn_07842
float C3dAttr::RayDistance(const float* ray, int column, int row) const {
  float nearestDistance = 999999.0f;
  const TerrainHeightCell* cell = this->CellAt(column, row);
  if (!cell) {
    return 0.0f;
  }

  struct Point {
    // INLINED
    Point() : x(0), y(0), z(0) {
    }

    float x;
    float y;
    float z;
  };
  Point corners[4];
  corners[0].y = cell->heights[0];
  const float cellExtent = static_cast<float>(this->cellSize);
  const int columnOffset = column - this->width / 2;
  const int rowOffset = row - this->height / 2;
  corners[0].x = static_cast<float>(columnOffset) * cellExtent;
  corners[0].z = static_cast<float>(rowOffset) * cellExtent;
  corners[1].y = cell->heights[1];
  corners[1].x = static_cast<float>(columnOffset + 1) * cellExtent;
  corners[1].z = static_cast<float>(rowOffset) * cellExtent;
  const float bottomLeft = cell->heights[2];
  corners[2].x = static_cast<float>(columnOffset) * cellExtent;
  corners[2].y = bottomLeft;
  corners[2].z = static_cast<float>(rowOffset + 1) * cellExtent;
  const float bottomRight = cell->heights[3];
  corners[3].x = static_cast<float>(columnOffset + 1) * cellExtent;
  corners[3].y = bottomRight;
  corners[3].z = static_cast<float>(rowOffset + 1) * cellExtent;
  float barycentricU;
  float barycentricV;
  float distance;
  const ray3d& line = *reinterpret_cast<const ray3d*>(ray);
  const vector3d* points = reinterpret_cast<const vector3d*>(corners);

  if (IntersectRayTriangle(line, points[0], points[1], points[2], barycentricU, barycentricV, distance)) {
    nearestDistance = std::min(nearestDistance, distance);
  }

  if (IntersectRayTriangle(line, points[1], points[3], points[2], barycentricU, barycentricV, distance)) {
    nearestDistance = std::min(nearestDistance, distance);
  }

  return nearestDistance;
}
