#ifndef RAGNAROK_SOURCE_UTILITY_MATH_RAYTRIANGLE_H
#define RAGNAROK_SOURCE_UTILITY_MATH_RAYTRIANGLE_H

#include "Utility/Math/Vector3d.h"

struct ray3d {
  vector3d origin;
  vector3d direction;
};

struct segment3d {
  /* 0000 */ vector3d origin;
  /* 000C */ vector3d direction;
  /* 0018 */ float length;
};

int IntersectSegmentTriangle(
  const segment3d& segment, const vector3d& first, const vector3d& second, const vector3d& third, float& u, float& v, float& distance
);
int IntersectRayTriangle(const ray3d& ray, const vector3d& first, const vector3d& second, const vector3d& third, float& u, float& v, float& distance);
float SquaredDistanceToLine(const ray3d& ray, const vector3d& point);

#endif
