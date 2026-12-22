#include "Contents/Models/ModelActor.h"
#include "Render/Projection/RenderProjection.h"
#include <cmath>
// OFFSET: 0x00553850
// FUNCTION: fn_02019
__declspec(noinline) int Intersects(const float* ray, const OrientedBounds& bounds) {
  float near = -999999.0f;
  float far = 999999.0f;
  const float d0 = bounds.u.x;
  const float d1 = bounds.u.y;
  const float d2 = bounds.u.z;
  const float deltaX = bounds.center[0] - ray[0];
  const float deltaZ = bounds.center[2] - ray[2];
  const float deltaY = bounds.center[1] - ray[1];
  const float x = deltaX * d0;
  const float y = deltaY * d1;
  const float distance = (y + x) + deltaZ * d2;
  {
    const float along = (ray[3] * d0 + ray[4] * d1) + ray[5] * d2;
    const float radius = bounds.halfSize[0];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = g_projectionDepthNumerator / along;
      const float first = (radius + distance) * inverse;
      const float second = (distance - radius) * inverse;
      if (first > second) {
        near = second > near ? second : near;
        far = first < far ? first : far;
      } else {
        near = first > near ? first : near;
        far = second < far ? second : far;
      }
      if (near > far || far < 0.0f) return 0;
    } else if (-distance - radius > 0.0f || radius - distance < 0.0f) return 0;
  }
  {
    const float deltaX = bounds.center[0] - ray[0];
    const float deltaY = bounds.center[1] - ray[1];
    const float deltaZ = bounds.center[2] - ray[2];
    const float d0 = bounds.v.x;
    const float d1 = bounds.v.y;
    const float d2 = bounds.v.z;
    const float x = deltaX * d0;
    const float y = deltaY * d1;
    const float distance = (y + x) + deltaZ * d2;
    const float along = (ray[3] * d0 + ray[4] * d1) + ray[5] * d2;
    const float radius = bounds.halfSize[1];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = g_projectionDepthNumerator / along;
      const float first = (radius + distance) * inverse;
      const float second = (distance - radius) * inverse;
      if (first > second) {
        near = second > near ? second : near;
        far = first < far ? first : far;
      } else {
        near = first > near ? first : near;
        far = second < far ? second : far;
      }
      if (near > far || far < 0.0f) return 0;
    } else if (-distance - radius > 0.0f || radius - distance < 0.0f) return 0;
  }
  {
    const float d0 = bounds.w.x;
    const float d1 = bounds.w.y;
    const float d2 = bounds.w.z;
    const float x = deltaX * d0;
    const float y = deltaY * d1;
    const float distance = (y + x) + deltaZ * d2;
    const float along = (ray[3] * d0 + ray[4] * d1) + ray[5] * d2;
    const float radius = bounds.halfSize[2];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = g_projectionDepthNumerator / along;
      const float first = (radius + distance) * inverse;
      const float second = (distance - radius) * inverse;
      if (first > second) {
        near = second > near ? second : near;
        far = first < far ? first : far;
      } else {
        near = first > near ? first : near;
        far = second < far ? second : far;
      }
      if (near > far || far < 0.0f) return 0;
    } else if (-distance - radius > 0.0f || radius - distance < 0.0f) return 0;
  }
  if (near > 0.0f) {
    if (near > ray[6]) return 0;
  } else if (far > ray[6]) return 0;
  return 1;
}
// OFFSET: 0x00AB7810
// FUNCTION: fn_17487
void C3dActor::MarkOccluded(const float* ray) {
  if (this->occlusionEnabled == 1 && Intersects(ray, this->oriented)) {
    this->occluded = 1;
  }
}
// OFFSET: 0x00553D80
// FUNCTION: fn_51693
int IntersectRayBounds(const float* ray, const OrientedBounds& bounds) {
  float near = -999999.0f;
  float far = 999999.0f;
  const float d0 = bounds.u.x;
  const float d1 = bounds.u.y;
  const float d2 = bounds.u.z;
  const float deltaX = bounds.center[0] - ray[0];
  const float deltaZ = bounds.center[2] - ray[2];
  const float deltaY = bounds.center[1] - ray[1];
  const float x = deltaX * d0;
  const float y = deltaY * d1;
  const float distance = (y + x) + deltaZ * d2;
  {
    const float along = (ray[3] * d0 + ray[4] * d1) + ray[5] * d2;
    const float radius = bounds.halfSize[0];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = g_projectionDepthNumerator / along;
      const float first = (radius + distance) * inverse;
      const float second = (distance - radius) * inverse;
      if (first > second) {
        near = second > near ? second : near;
        far = first < far ? first : far;
      } else {
        near = first > near ? first : near;
        far = second < far ? second : far;
      }
      if (near > far || far < 0.0f) return 0;
    } else if (-distance - radius > 0.0f || radius - distance < 0.0f) return 0;
  }
  {
    const float deltaX = bounds.center[0] - ray[0];
    const float deltaY = bounds.center[1] - ray[1];
    const float deltaZ = bounds.center[2] - ray[2];
    const float d0 = bounds.v.x;
    const float d1 = bounds.v.y;
    const float d2 = bounds.v.z;
    const float x = deltaX * d0;
    const float y = deltaY * d1;
    const float distance = (y + x) + deltaZ * d2;
    const float along = (ray[3] * d0 + ray[4] * d1) + ray[5] * d2;
    const float radius = bounds.halfSize[1];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = g_projectionDepthNumerator / along;
      const float first = (radius + distance) * inverse;
      const float second = (distance - radius) * inverse;
      if (first > second) {
        near = second > near ? second : near;
        far = first < far ? first : far;
      } else {
        near = first > near ? first : near;
        far = second < far ? second : far;
      }
      if (near > far || far < 0.0f) return 0;
    } else if (-distance - radius > 0.0f || radius - distance < 0.0f) return 0;
  }
  {
    const float d0 = bounds.w.x;
    const float d1 = bounds.w.y;
    const float d2 = bounds.w.z;
    const float x = deltaX * d0;
    const float y = deltaY * d1;
    const float distance = (y + x) + deltaZ * d2;
    const float along = (ray[3] * d0 + ray[4] * d1) + ray[5] * d2;
    const float radius = bounds.halfSize[2];
    if (std::fabs(along) > 0.00001f) {
      const float inverse = g_projectionDepthNumerator / along;
      const float first = (radius + distance) * inverse;
      const float second = (distance - radius) * inverse;
      if (first > second) {
        near = second > near ? second : near;
        far = first < far ? first : far;
      } else {
        near = first > near ? first : near;
        far = second < far ? second : far;
      }
      if (near > far || far < 0.0f) return 0;
    } else if (-distance - radius > 0.0f || radius - distance < 0.0f) return 0;
  }
  return 1;
}
