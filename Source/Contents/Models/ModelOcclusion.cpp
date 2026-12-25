#include "Contents/Models/ModelActor.h"
#include "Utility/Math/RayTriangle.h"

#include <cmath>
// OFFSET: 0x00553850
// FUNCTION: fn_02019
__declspec(noinline) int Intersects(const segment3d& ray, const OrientedBounds& bounds) {
  float entry = -999999.0f;
  float exit = 999999.0f;
  const vector3d offset = bounds.center - ray.origin;
  float distance;
  float along;

  distance = offset.DotProduct(bounds.u);
  along = ray.direction.DotProduct(bounds.u);
  if (std::fabs(along) > 0.00001f) {
    const float inverse = 1.0f / along;
    const float first = (distance + bounds.halfSize.x) * inverse;
    const float second = (distance - bounds.halfSize.x) * inverse;
    if (first > second) {
      if (second > entry) entry = second;
      if (first < exit) exit = first;
    } else {
      if (first > entry) entry = first;
      if (second < exit) exit = second;
    }
    if (entry > exit) return 0;
    if (exit < 0) return 0;
  } else if (-distance - bounds.halfSize.x > 0 || -distance + bounds.halfSize.x < 0) {
    return 0;
  }

  distance = offset.DotProduct(bounds.v);
  along = ray.direction.DotProduct(bounds.v);
  if (std::fabs(along) > 0.00001f) {
    const float inverse = 1.0f / along;
    const float first = (distance + bounds.halfSize.y) * inverse;
    const float second = (distance - bounds.halfSize.y) * inverse;
    if (first > second) {
      if (second > entry) entry = second;
      if (first < exit) exit = first;
    } else {
      if (first > entry) entry = first;
      if (second < exit) exit = second;
    }
    if (entry > exit) return 0;
    if (exit < 0) return 0;
  } else if (-distance - bounds.halfSize.y > 0 || -distance + bounds.halfSize.y < 0) {
    return 0;
  }

  distance = offset.DotProduct(bounds.w);
  along = ray.direction.DotProduct(bounds.w);
  if (std::fabs(along) > 0.00001f) {
    const float inverse = 1.0f / along;
    const float first = (distance + bounds.halfSize.z) * inverse;
    const float second = (distance - bounds.halfSize.z) * inverse;
    if (first > second) {
      if (second > entry) entry = second;
      if (first < exit) exit = first;
    } else {
      if (first > entry) entry = first;
      if (second < exit) exit = second;
    }
    if (entry > exit) return 0;
    if (exit < 0) return 0;
  } else if (-distance - bounds.halfSize.z > 0 || -distance + bounds.halfSize.z < 0) {
    return 0;
  }

  if (entry > 0.0f) {
    if (entry > ray.length) return 0;
  } else if (exit > ray.length) {
    return 0;
  }
  return 1;
}
// OFFSET: 0x00AB7810
// FUNCTION: fn_17487
void C3dActor::MarkOccluded(const float* ray) {
  if (this->occlusionEnabled == 1 && Intersects(*reinterpret_cast<const segment3d*>(ray), this->oriented)) {
    this->occluded = 1;
  }
}
// OFFSET: 0x00553D80
// FUNCTION: fn_51693
int IntersectRayBounds(const ray3d& ray, const OrientedBounds& bounds) {
  float entry = -999999.0f;
  float exit = 999999.0f;
  const vector3d offset = bounds.center - ray.origin;
  float distance;
  float along;

  distance = offset.DotProduct(bounds.u);
  along = ray.direction.DotProduct(bounds.u);
  if (std::fabs(along) > 0.00001f) {
    const float inverse = 1.0f / along;
    const float first = (distance + bounds.halfSize.x) * inverse;
    const float second = (distance - bounds.halfSize.x) * inverse;
    if (first > second) {
      if (second > entry) entry = second;
      if (first < exit) exit = first;
    } else {
      if (first > entry) entry = first;
      if (second < exit) exit = second;
    }
    if (entry > exit) return 0;
    if (exit < 0) return 0;
  } else if (-distance - bounds.halfSize.x > 0 || -distance + bounds.halfSize.x < 0) {
    return 0;
  }

  distance = offset.DotProduct(bounds.v);
  along = ray.direction.DotProduct(bounds.v);
  if (std::fabs(along) > 0.00001f) {
    const float inverse = 1.0f / along;
    const float first = (distance + bounds.halfSize.y) * inverse;
    const float second = (distance - bounds.halfSize.y) * inverse;
    if (first > second) {
      if (second > entry) entry = second;
      if (first < exit) exit = first;
    } else {
      if (first > entry) entry = first;
      if (second < exit) exit = second;
    }
    if (entry > exit) return 0;
    if (exit < 0) return 0;
  } else if (-distance - bounds.halfSize.y > 0 || -distance + bounds.halfSize.y < 0) {
    return 0;
  }

  distance = offset.DotProduct(bounds.w);
  along = ray.direction.DotProduct(bounds.w);
  if (std::fabs(along) > 0.00001f) {
    const float inverse = 1.0f / along;
    const float first = (distance + bounds.halfSize.z) * inverse;
    const float second = (distance - bounds.halfSize.z) * inverse;
    if (first > second) {
      if (second > entry) entry = second;
      if (first < exit) exit = first;
    } else {
      if (first > entry) entry = first;
      if (second < exit) exit = second;
    }
    if (entry > exit) return 0;
    if (exit < 0) return 0;
  } else if (-distance - bounds.halfSize.z > 0 || -distance + bounds.halfSize.z < 0) {
    return 0;
  }

  return 1;
}
