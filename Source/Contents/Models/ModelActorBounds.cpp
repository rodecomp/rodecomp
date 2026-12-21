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
  __forceinline void TransformCorner(float* corner, BoundsCorner point, const matrix& transform) {
    corner[0] = transform.m[0][0] * point.values[0] + transform.m[1][0] * point.values[1] + transform.m[2][0] * point.values[2] + transform.m[3][0];
    corner[1] = transform.m[0][1] * point.values[0] + transform.m[1][1] * point.values[1] + transform.m[2][1] * point.values[2] + transform.m[3][1];
    corner[2] = transform.m[0][2] * point.values[0] + transform.m[1][2] * point.values[1] + transform.m[2][2] * point.values[2] + transform.m[3][2];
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

  const BoundsCorner* point = points;
  float* stored = this->corners[0].values;
  for (unsigned corner = 0; corner < 8; ++corner) {
    stored[0] = ((point->values[0] * this->transform.values[0] + point->values[1] * this->transform.values[3]) + point->values[2] * this->transform.values[6]) + this->transform.values[9];
    stored[1] = ((point->values[0] * this->transform.values[1] + point->values[1] * this->transform.values[4]) + point->values[2] * this->transform.values[7]) + this->transform.values[10];
    stored[2] = ((point->values[0] * this->transform.values[2] + point->values[1] * this->transform.values[5]) + point->values[2] * this->transform.values[8]) + this->transform.values[11];

    if constexpr (Modern) {
      ++point;
    }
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
    stored += 3;
    if constexpr (!Modern) {
      ++point;
    }
  }

  BoundsCorner high;
  BoundsCorner highPoint;
  highPoint.Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);
  TransformCorner(high.values, highPoint, this->transform);
  BoundsCorner low;
  BoundsCorner lowPoint;
  lowPoint.Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
  TransformCorner(low.values, lowPoint, this->transform);

if constexpr (Modern) {
  for (unsigned axis = 0; axis < 3; ++axis) {
    float& centerAxis = this->oriented.center[axis];
    centerAxis = (high.values[axis] + low.values[axis]) * 0.5f;
  }
  } else {
  for (unsigned axis = 0; axis < 3; ++axis) {
    this->oriented.center[axis] = (high.values[axis] + low.values[axis]) * 0.5f;
  }
  }

  reinterpret_cast<BoundsCorner&>(this->oriented.halfSize).Set(
    Absolute((bounds.maximum.x - bounds.minimum.x) * this->scale.x) * 0.5f,
    Absolute((bounds.maximum.y - bounds.minimum.y) * this->scale.y) * 0.5f,
    Absolute((bounds.maximum.z - bounds.minimum.z) * this->scale.z) * 0.5f);

  matrix axes;
  axes.SetScale(this->scale.x, this->scale.y, this->scale.z);
  axes.AppendYRotation(Radians(this->rotation.y));
  axes.AppendXRotation(Radians(this->rotation.x));
  axes.AppendZRotation(Radians(this->rotation.z));

if constexpr (Modern) {
  float uXY[2] = {axes.m[0][0], axes.m[0][1]};
  this->oriented.u.x = uXY[0];
  this->oriented.u.y = uXY[1];
  } else {
  this->oriented.u.x = axes.m[0][0];
  this->oriented.u.y = axes.m[0][1];
  }
  this->oriented.u.z = axes.m[0][2];
  Normalize(reinterpret_cast<BoundsCorner&>(this->oriented.u));

if constexpr (Modern) {
  float vXY[2] = {axes.m[1][0], axes.m[1][1]};
  this->oriented.v.x = vXY[0];
  this->oriented.v.y = vXY[1];
  } else {
  this->oriented.v.x = axes.m[1][0];
  this->oriented.v.y = axes.m[1][1];
  }
  this->oriented.v.z = axes.m[1][2];
  Normalize(reinterpret_cast<BoundsCorner&>(this->oriented.v));

if constexpr (Modern) {
  float wXY[2] = {axes.m[2][0], axes.m[2][1]};
  this->oriented.w.x = wXY[0];
  this->oriented.w.y = wXY[1];
  } else {
  this->oriented.w.x = axes.m[2][0];
  this->oriented.w.y = axes.m[2][1];
  }
  this->oriented.w.z = axes.m[2][2];
  Normalize(reinterpret_cast<BoundsCorner&>(this->oriented.w));

  for (std::list<ModelVolume*>::iterator it = this->volumes.begin(); it != this->volumes.end(); it++) {
    ModelVolume* volume = *it;
if constexpr (Modern) {
    const auto& rotation = volume->rotation;
    volume->transform.MakeXRotation(Radians(rotation.values[0]));
    volume->transform.AppendYRotation(Radians(rotation.values[1]));
    volume->transform.AppendZRotation(Radians(rotation.values[2]));
  } else {
    volume->transform.MakeXRotation(Radians(volume->rotation.values[0]));
    volume->transform.AppendYRotation(Radians(volume->rotation.values[1]));
    volume->transform.AppendZRotation(Radians(volume->rotation.values[2]));
  }
    volume->transform.AppendTranslate(volume->position.values);
    volume->inverseTransform.MakeInverse(volume->transform);
    matrix combined;
    combined.Compose(volume->transform, this->transform);

    const float* size = volume->size.values;
    BoundsCorner corner0;
    corner0.Set(-size[0], -size[1], -size[2]);
    TransformCorner(volume->corners[0].values, corner0, combined);
    BoundsCorner corner1;
    corner1.Set(size[0], -size[1], -size[2]);
    TransformCorner(volume->corners[1].values, corner1, combined);
    BoundsCorner corner2;
    corner2.Set(size[0], size[1], -size[2]);
    TransformCorner(volume->corners[2].values, corner2, combined);
    BoundsCorner corner3;
    corner3.Set(-size[0], size[1], -size[2]);
    TransformCorner(volume->corners[3].values, corner3, combined);
    BoundsCorner corner4;
    corner4.Set(-size[0], -size[1], size[2]);
    TransformCorner(volume->corners[4].values, corner4, combined);
    BoundsCorner corner5;
    corner5.Set(size[0], -size[1], size[2]);
    TransformCorner(volume->corners[5].values, corner5, combined);
    BoundsCorner corner6;
    corner6.Set(size[0], size[1], size[2]);
    TransformCorner(volume->corners[6].values, corner6, combined);
    BoundsCorner corner7;
    corner7.Set(-size[0], size[1], size[2]);
    TransformCorner(volume->corners[7].values, corner7, combined);
  }

  this->dirty = 1;
}

// OFFSET: 0x00AB9660
// FUNCTION: fn_17512
void C3dActorV1::UpdateBounds() {
  BoundingBox bounds = {{100000, 100000, 100000}, {-100000, -100000, -100000}};
  matrix identity;
  identity.Identity();
  this->root->AccumulateBounds(&bounds.minimum.x, identity);
  this->offset.x = -(bounds.maximum.x + bounds.minimum.x) * 0.5f;
  this->offset.y = -bounds.maximum.y;
  this->offset.z = -(bounds.maximum.z + bounds.minimum.z) * 0.5f;
  this->transform.MakeTranslate(this->offset.x, this->offset.y, this->offset.z);
  this->transform.AppendScale(this->scale.x, this->scale.y, this->scale.z);
  this->transform.AppendYRotation(Radians(this->rotation.y));
  this->transform.AppendXRotation(Radians(this->rotation.x));
  this->transform.AppendZRotation(Radians(this->rotation.z));
  this->transform.AppendTranslate(&this->position.x);
  this->FinishBounds<false>(bounds);
}

// OFFSET: 0x00ABA520
// FUNCTION: fn_17513
void C3dActorV2::UpdateBounds() {
  BoundingBox bounds = {{100000, 100000, 100000}, {-100000, -100000, -100000}};
  matrix identity;
  identity.Identity();

  for (std::list<C3dNodeV2*>::iterator it = this->roots.begin(); it != this->roots.end(); it++) {
    (*it)->AccumulateBounds(&bounds.minimum.x, identity);
  }

  this->UpdateMatrix();
  this->FinishBounds<true>(bounds);
}
