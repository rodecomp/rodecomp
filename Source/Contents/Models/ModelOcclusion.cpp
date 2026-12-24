#include "Contents/Models/ModelActor.h"
#include "Utility/Math/RayTriangle.h"

#include <cmath>
// OFFSET: 0x00553850
// FUNCTION: fn_02019
__declspec(noinline) int Intersects(const segment3d& ray, const OrientedBounds& bounds) {
  float entry = -999999.0f;
  float exit = 999999.0f;
  const float uX = bounds.u.x;
  const float uY = bounds.u.y;
  const float uZ = bounds.u.z;
  ZeroVector3d offset;
  offset.Set(bounds.center[0] - ray.origin.x, bounds.center[1] - ray.origin.y, bounds.center[2] - ray.origin.z);
  {
    const float distance = uX * offset.x + uY * offset.y + uZ * offset.z;
    float along = ray.direction.x * uX;
    along += ray.direction.y * uY;
    along += ray.direction.z * uZ;
    const float extent = bounds.halfSize[0];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = 1.0f / along;
      const float first = (extent + distance) * inverse;
      const float second = (distance - extent) * inverse;
      if (first > second) {
        if (second > entry) entry = second;
        if (first < exit) exit = first;
      } else {
        if (first > entry) entry = first;
        if (second < exit) exit = second;
      }
      if (entry > exit || exit < 0.0f) return 0;
    } else if (-distance - extent > 0.0f || extent - distance < 0.0f) {
      return 0;
    }
  }
  {
    const float axisX = bounds.v.x;
    const float axisY = bounds.v.y;
    const float axisZ = bounds.v.z;
    ZeroVector3d offset;
    offset.Set(bounds.center[0] - ray.origin.x, bounds.center[1] - ray.origin.y, bounds.center[2] - ray.origin.z);
    const float distance = axisX * offset.x + axisY * offset.y + axisZ * offset.z;
    float along = ray.direction.x * axisX;
    along += ray.direction.y * axisY;
    along += ray.direction.z * axisZ;
    const float extent = bounds.halfSize[1];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = 1.0f / along;
      const float first = (extent + distance) * inverse;
      const float second = (distance - extent) * inverse;
      if (first > second) {
        if (second > entry) entry = second;
        if (first < exit) exit = first;
      } else {
        if (first > entry) entry = first;
        if (second < exit) exit = second;
      }
      if (entry > exit || exit < 0.0f) return 0;
    } else if (-distance - extent > 0.0f || extent - distance < 0.0f) {
      return 0;
    }
  }
  {
    const float axisX = bounds.w.x;
    const float axisY = bounds.w.y;
    const float axisZ = bounds.w.z;
    const float distance = axisX * offset.x + axisY * offset.y + axisZ * offset.z;
    float along = ray.direction.x * axisX;
    along += ray.direction.y * axisY;
    along += ray.direction.z * axisZ;
    const float extent = bounds.halfSize[2];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = 1.0f / along;
      const float first = (extent + distance) * inverse;
      const float second = (distance - extent) * inverse;
      if (first > second) {
        if (second > entry) entry = second;
        if (first < exit) exit = first;
      } else {
        if (first > entry) entry = first;
        if (second < exit) exit = second;
      }
      if (entry > exit || exit < 0.0f) return 0;
    } else if (-distance - extent > 0.0f || extent - distance < 0.0f) {
      return 0;
    }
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
  const float uX = bounds.u.x;
  const float uY = bounds.u.y;
  const float uZ = bounds.u.z;
  ZeroVector3d offset;
  offset.Set(bounds.center[0] - ray.origin.x, bounds.center[1] - ray.origin.y, bounds.center[2] - ray.origin.z);
  {
    const float distance = uX * offset.x + uY * offset.y + uZ * offset.z;
    float along = ray.direction.x * uX;
    along += ray.direction.y * uY;
    along += ray.direction.z * uZ;
    const float extent = bounds.halfSize[0];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = 1.0f / along;
      const float first = (extent + distance) * inverse;
      const float second = (distance - extent) * inverse;
      if (first > second) {
        if (second > entry) entry = second;
        if (first < exit) exit = first;
      } else {
        if (first > entry) entry = first;
        if (second < exit) exit = second;
      }
      if (entry > exit || exit < 0.0f) return 0;
    } else if (-distance - extent > 0.0f || extent - distance < 0.0f) {
      return 0;
    }
  }
  {
    const float axisX = bounds.v.x;
    const float axisY = bounds.v.y;
    const float axisZ = bounds.v.z;
    ZeroVector3d offset;
    offset.Set(bounds.center[0] - ray.origin.x, bounds.center[1] - ray.origin.y, bounds.center[2] - ray.origin.z);
    const float distance = axisX * offset.x + axisY * offset.y + axisZ * offset.z;
    float along = ray.direction.x * axisX;
    along += ray.direction.y * axisY;
    along += ray.direction.z * axisZ;
    const float extent = bounds.halfSize[1];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = 1.0f / along;
      const float first = (extent + distance) * inverse;
      const float second = (distance - extent) * inverse;
      if (first > second) {
        if (second > entry) entry = second;
        if (first < exit) exit = first;
      } else {
        if (first > entry) entry = first;
        if (second < exit) exit = second;
      }
      if (entry > exit || exit < 0.0f) return 0;
    } else if (-distance - extent > 0.0f || extent - distance < 0.0f) {
      return 0;
    }
  }
  {
    const float axisX = bounds.w.x;
    const float axisY = bounds.w.y;
    const float axisZ = bounds.w.z;
    const float distance = axisX * offset.x + axisY * offset.y + axisZ * offset.z;
    float along = ray.direction.x * axisX;
    along += ray.direction.y * axisY;
    along += ray.direction.z * axisZ;
    const float extent = bounds.halfSize[2];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = 1.0f / along;
      const float first = (extent + distance) * inverse;
      const float second = (distance - extent) * inverse;
      if (first > second) {
        if (second > entry) entry = second;
        if (first < exit) exit = first;
      } else {
        if (first > entry) entry = first;
        if (second < exit) exit = second;
      }
      if (entry > exit || exit < 0.0f) return 0;
    } else if (-distance - extent > 0.0f || extent - distance < 0.0f) {
      return 0;
    }
  }
  return 1;
}
