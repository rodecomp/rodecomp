#include "Utility/Math/RayTriangle.h"

#include "Render/Projection/RenderProjection.h"

// INLINED
static void Subtract(vector3d& out, const vector3d& left, const vector3d& right) {
  out.x = left.x - right.x;
  out.y = left.y - right.y;
  out.z = left.z - right.z;
}

// INLINED
static void Cross(vector3d& out, const vector3d& left, const vector3d& right) {
  out.x = left.y * right.z - left.z * right.y;
  out.y = left.z * right.x - left.x * right.z;
  out.z = left.x * right.y - left.y * right.x;
}

// INLINED
static float Dot(const vector3d& left, const vector3d& right) {
  return left.x * right.x + left.y * right.y + left.z * right.z;
}

// OFFSET: 0x00553B60
// FUNCTION: fn_51724
int IntersectSegmentTriangle(
  const segment3d& segment, const vector3d& first, const vector3d& second, const vector3d& third, float& u, float& v, float& distance
) {
  vector3d edge1;
  vector3d edge2;
  vector3d directionCrossEdge;
  vector3d originOffset;
  vector3d originCrossEdge;

  Subtract(edge1, second, first);
  Subtract(edge2, third, first);

  Cross(directionCrossEdge, segment.direction, edge2);

  const float determinant = Dot(directionCrossEdge, edge1);
  if (determinant > -0.00001f && determinant < 0.00001f) {
    return false;
  }

  const float unit = g_projectionDepthNumerator;
  const float inverse = unit / determinant;
  Subtract(originOffset, segment.origin, first);

  u = Dot(originOffset, directionCrossEdge) * inverse;
  if (u < 0.0f || u > unit) {
    return false;
  }

  Cross(originCrossEdge, originOffset, edge1);

  v = Dot(originCrossEdge, segment.direction) * inverse;
  if (v < 0.0f || v + u > unit) {
    return false;
  }

  distance = Dot(originCrossEdge, edge2) * inverse;
  if (distance > segment.length || distance < 0.0f) {
    return false;
  }

  return true;
}

// OFFSET: 0x00554060
// FUNCTION: fn_02020
int IntersectRayTriangle(const ray3d& ray, const vector3d& first, const vector3d& second, const vector3d& third, float& u, float& v, float& distance) {
  vector3d edge1;
  vector3d edge2;
  vector3d directionCrossEdge;
  vector3d originOffset;
  vector3d originCrossEdge;

  Subtract(edge1, second, first);
  Subtract(edge2, third, first);

  Cross(directionCrossEdge, ray.direction, edge2);

  const float determinant = Dot(directionCrossEdge, edge1);
  if (determinant > -0.00001f && determinant < 0.00001f) {
    return false;
  }

  const float unit = g_projectionDepthNumerator;
  const float inverse = unit / determinant;
  Subtract(originOffset, ray.origin, first);

  u = Dot(originOffset, directionCrossEdge) * inverse;
  if (u < 0.0f || u > unit) {
    return false;
  }

  Cross(originCrossEdge, originOffset, edge1);

  v = Dot(originCrossEdge, ray.direction) * inverse;
  if (v < 0.0f || v + u > unit) {
    return false;
  }

  distance = Dot(originCrossEdge, edge2) * inverse;
  return true;
}
