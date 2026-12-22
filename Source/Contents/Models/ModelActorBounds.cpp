#include "Contents/Models/ModelActor.h"
#include "Contents/Models/ModelAnimation.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"

#include <array>
#include <cmath>
#include <cstring>

namespace {
  // INLINED
  float Absolute(float value) {
    return std::fabs(value);
  }

  // INLINED
  float Radians(float degrees) {
    return (degrees / g_angleDivisor) * 3.141592f;
  }

  // INLINED
  float InverseLength(float squared) {
    return 1.0f / SquareRoot(squared);
  }

  // INLINED
  __forceinline void TransformCorner(vector3d& result, const ZeroVector3d& point, const matrix& transform) {
    result.x = transform.m[1][0] * point.y + transform.m[0][0] * point.x + transform.m[2][0] * point.z + transform.m[3][0];
    result.y = transform.m[1][1] * point.y + transform.m[0][1] * point.x + transform.m[2][1] * point.z + transform.m[3][1];
    result.z = transform.m[1][2] * point.y + transform.m[0][2] * point.x + transform.m[2][2] * point.z + transform.m[3][2];
  }

  // INLINED
  __forceinline void Normalize(BoundsCorner& direction) {
    const float inverse = InverseLength((direction.values[0] * direction.values[0] + direction.values[1] * direction.values[1]) + direction.values[2] * direction.values[2]);
    for (unsigned axis = 0; axis < 3; ++axis) {
      direction.values[axis] = inverse * direction.values[axis];
    }
  }
}

// INLINED
template <bool Modern>
__forceinline void C3dActor::FinishBounds(const BoundingBox& bounds) {
  this->minimum[0] = 100000;
  this->minimum[1] = 100000;
  this->minimum[2] = 100000;
  this->maximum[0] = -100000;
  this->maximum[1] = -100000;
  this->maximum[2] = -100000;

  BoundsCorner points[8];
  points[0].Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
  points[1].Set(bounds.maximum.x, bounds.minimum.y, bounds.minimum.z);
  points[2].Set(bounds.minimum.x, bounds.maximum.y, bounds.minimum.z);
  points[3].Set(bounds.maximum.x, bounds.maximum.y, bounds.minimum.z);
  points[4].Set(bounds.minimum.x, bounds.minimum.y, bounds.maximum.z);
  points[5].Set(bounds.maximum.x, bounds.minimum.y, bounds.maximum.z);
  points[6].Set(bounds.minimum.x, bounds.maximum.y, bounds.maximum.z);
  points[7].Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

  float* stored = this->corners[0].values;
  for (int corner = 0; corner < 8; ++corner, stored += 3) {
    const BoundsCorner& point = points[corner];
    stored[0] = ((point.values[0] * this->transform.values[0] + point.values[1] * this->transform.values[3]) + point.values[2] * this->transform.values[6]) + this->transform.values[9];
    stored[1] = ((point.values[0] * this->transform.values[1] + point.values[1] * this->transform.values[4]) + point.values[2] * this->transform.values[7]) + this->transform.values[10];
    stored[2] = ((point.values[0] * this->transform.values[2] + point.values[1] * this->transform.values[5]) + point.values[2] * this->transform.values[8]) + this->transform.values[11];

    for (unsigned axis = 0; axis < 3; ++axis) {
      if (this->minimum[axis] > stored[axis]) {
        this->minimum[axis] = stored[axis];
      }
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
      if (stored[axis] > this->maximum[axis]) {
        this->maximum[axis] = stored[axis];
      }
    }
  }

  ZeroVector3d high;
  ZeroVector3d low;
  if constexpr (Modern) {
    ZeroVector3d highPoint;
    highPoint.Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);
    TransformCorner(high, highPoint, this->transform);
    ZeroVector3d lowPoint;
    lowPoint.Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
    TransformCorner(low, lowPoint, this->transform);
  } else {
    TransformCorner(high, bounds.maximum, this->transform);
    TransformCorner(low, bounds.minimum, this->transform);
  }

  this->oriented.center[0] = (high.x + low.x) * 0.5f;
  this->oriented.center[1] = (high.y + low.y) * 0.5f;
  this->oriented.center[2] = (high.z + low.z) * 0.5f;

  reinterpret_cast<BoundsCorner&>(this->oriented.halfSize).Set(
    Absolute((bounds.maximum.x - bounds.minimum.x) * this->scale.x) * 0.5f,
    Absolute((bounds.maximum.y - bounds.minimum.y) * this->scale.y) * 0.5f,
    Absolute((bounds.maximum.z - bounds.minimum.z) * this->scale.z) * 0.5f);

  matrix axes;
  axes.SetScale(this->scale.x, this->scale.y, this->scale.z);
  axes.AppendYRotation(Radians(this->rotation.y));
  axes.AppendXRotation(Radians(this->rotation.x));
  axes.AppendZRotation(Radians(this->rotation.z));

  this->oriented.u.x = axes.m[0][0];
  this->oriented.u.y = axes.m[0][1];
  this->oriented.u.z = axes.m[0][2];
  Normalize(reinterpret_cast<BoundsCorner&>(this->oriented.u));

  this->oriented.v.x = axes.m[1][0];
  this->oriented.v.y = axes.m[1][1];
  this->oriented.v.z = axes.m[1][2];
  Normalize(reinterpret_cast<BoundsCorner&>(this->oriented.v));

  this->oriented.w.x = axes.m[2][0];
  this->oriented.w.y = axes.m[2][1];
  this->oriented.w.z = axes.m[2][2];
  Normalize(reinterpret_cast<BoundsCorner&>(this->oriented.w));

  std::list<ModelVolume*>::iterator it;
  for (it = this->volumes.begin(); it != this->volumes.end(); it++) {
    ModelVolume* volume = *it;
    volume->transform.MakeXRotation(Radians(volume->rotation.values[0]));
    volume->transform.AppendYRotation(Radians(volume->rotation.values[1]));
    volume->transform.AppendZRotation(Radians(volume->rotation.values[2]));
    volume->transform.AppendTranslate(volume->position.values);
    volume->inverseTransform.MakeInverse(volume->transform);
    matrix combined;
    combined.Compose(volume->transform, this->transform);

    const ModelVolumeVector& size = volume->size;
    ZeroVector3d corner;
    corner.Set(-size.values[0], -size.values[1], -size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[0]), corner, combined);
    corner.Set(size.values[0], -size.values[1], -size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[1]), corner, combined);
    corner.Set(size.values[0], size.values[1], -size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[2]), corner, combined);
    corner.Set(-size.values[0], size.values[1], -size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[3]), corner, combined);
    corner.Set(-size.values[0], -size.values[1], size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[4]), corner, combined);
    corner.Set(size.values[0], -size.values[1], size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[5]), corner, combined);
    corner.Set(size.values[0], size.values[1], size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[6]), corner, combined);
    corner.Set(-size.values[0], size.values[1], size.values[2]);
    TransformCorner(reinterpret_cast<vector3d&>(volume->corners[7]), corner, combined);
  }

  this->dirty = 1;
}

// OFFSET: 0x00AB9660
// FUNCTION: fn_17512
void C3dActorV1::UpdateBounds() {
  BoundingBox bounds;
  bounds.minimum = vector3d{100000, 100000, 100000};
  bounds.maximum = vector3d{-100000, -100000, -100000};
  matrix identity;
  identity.Identity();
  this->root->AccumulateBounds(&bounds.minimum.x, identity);
  this->offset.x = -(bounds.minimum.x + bounds.maximum.x) * 0.5f;
  this->offset.y = -bounds.maximum.y;
  this->offset.z = -(bounds.minimum.z + bounds.maximum.z) * 0.5f;
  matrix& placement = this->transform;
  placement.MakeTranslate(this->offset.x, this->offset.y, this->offset.z);
  placement.AppendScale(this->scale.x, this->scale.y, this->scale.z);
  placement.AppendYRotation(Radians(this->rotation.y));
  placement.AppendXRotation(Radians(this->rotation.x));
  placement.AppendZRotation(Radians(this->rotation.z));
  placement.AppendTranslate(&this->position.x);
  this->FinishBounds<false>(bounds);
}

// OFFSET: 0x00ABA520
// FUNCTION: fn_17513
void C3dActorV2::UpdateBounds() {
  BoundingBox bounds = {{100000, 100000, 100000}, {-100000, -100000, -100000}};
  matrix identity;
  identity.Identity();

  for (std::list<C3dNodeV2*>::iterator it = this->roots.begin(); it != this->roots.end(); ++it) {
    C3dNodeV2* node = *it;
    node->AccumulateBounds(&bounds.minimum.x, identity);
  }

  this->UpdateMatrix();
  this->FinishBounds<true>(bounds);
}
