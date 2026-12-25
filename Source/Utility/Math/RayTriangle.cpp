#include "Utility/Math/RayTriangle.h"

#include "Render/Projection/RenderProjection.h"

// OFFSET: 0x00553B60
// FUNCTION: fn_51724
int IntersectSegmentTriangle(
  const segment3d& segment, const vector3d& first, const vector3d& second, const vector3d& third, float& u, float& v, float& distance
) {
  const vector3d edge1 = second - first;
  const vector3d edge2 = third - first;
  vector3d directionCrossEdge;
  directionCrossEdge.CrossProduct(segment.direction, edge2);
  const float determinant = edge1.DotProduct(directionCrossEdge);
  if (determinant > -0.00001f && determinant < 0.00001f) {
    return false;
  }

  const float inverse = 1.0f / determinant;
  const vector3d originOffset = segment.origin - first;
  u = originOffset.DotProduct(directionCrossEdge) * inverse;
  if (u < 0.0f || u > 1.0f) {
    return false;
  }

  vector3d originCrossEdge;
  originCrossEdge.CrossProduct(originOffset, edge1);
  v = segment.direction.DotProduct(originCrossEdge) * inverse;
  if (v < 0.0f || u + v > 1.0f) {
    return false;
  }

  distance = edge2.DotProduct(originCrossEdge) * inverse;
  if (distance > segment.length) {
    return false;
  }
  if (distance < 0) {
    return false;
  }
  return true;
}

// OFFSET: 0x00554060
// FUNCTION: fn_02020
int IntersectRayTriangle(const ray3d& ray, const vector3d& first, const vector3d& second, const vector3d& third, float& u, float& v, float& distance) {
  const vector3d edge1 = second - first;
  const vector3d edge2 = third - first;
  vector3d directionCrossEdge;
  directionCrossEdge.CrossProduct(ray.direction, edge2);
  const float determinant = edge1.DotProduct(directionCrossEdge);
  if (determinant > -0.00001f && determinant < 0.00001f) {
    return false;
  }

  const float inverse = 1.0f / determinant;
  const vector3d originOffset = ray.origin - first;
  u = originOffset.DotProduct(directionCrossEdge) * inverse;
  if (u < 0.0f || u > 1.0f) {
    return false;
  }

  vector3d originCrossEdge;
  originCrossEdge.CrossProduct(originOffset, edge1);
  v = ray.direction.DotProduct(originCrossEdge) * inverse;
  if (v < 0.0f || u + v > 1.0f) {
    return false;
  }

  distance = edge2.DotProduct(originCrossEdge) * inverse;
  return true;
}
