#include "Contents/Models/ModelActor.h"
#include "Contents/Models/ModelAnimation.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"

#include <array>
#include <cmath>
#include <cstring>

namespace {
  // INLINED
  float Radians(float degrees) {
    const float radians = (degrees / g_angleDivisor) * 3.141592f;
    return radians;
  }

  // INLINED
  float InverseLength(float squared) {
    return 1.0f / SquareRoot(squared);
  }

  // INLINED
  __forceinline void TransformCorner(vector3d& result, const vector3d& point, const matrix& transform) {
    result.x = point.x * *(transform.values + 0) + point.y * *(transform.values + 3) + point.z * *(transform.values + 6) + *(transform.values + 9);
    result.y = point.x * *(transform.values + 1) + point.y * *(transform.values + 4) + point.z * *(transform.values + 7) + *(transform.values + 10);
    result.z = point.x * *(transform.values + 2) + point.y * *(transform.values + 5) + point.z * *(transform.values + 8) + *(transform.values + 11);
  }

  // INLINED
  __forceinline void Normalize(vector3d& direction) {
    const float inverse = InverseLength(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    direction *= inverse;
  }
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
  this->minimum = vector3d{100000, 100000, 100000};
  this->maximum = vector3d{-100000, -100000, -100000};

  ZeroVector3d points[8];
  points[0].Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
  points[1].Set(bounds.maximum.x, bounds.minimum.y, bounds.minimum.z);
  points[2].Set(bounds.minimum.x, bounds.maximum.y, bounds.minimum.z);
  points[3].Set(bounds.maximum.x, bounds.maximum.y, bounds.minimum.z);
  points[4].Set(bounds.minimum.x, bounds.minimum.y, bounds.maximum.z);
  points[5].Set(bounds.maximum.x, bounds.minimum.y, bounds.maximum.z);
  points[6].Set(bounds.minimum.x, bounds.maximum.y, bounds.maximum.z);
  points[7].Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

  vector3d* stored = this->corners;
  for (int corner = 0; corner < 8; ++corner, ++stored) {
    const vector3d& point = points[corner];
    stored->x = point.x * this->transform.m[0][0] + point.y * this->transform.m[1][0] + point.z * this->transform.m[2][0] + this->transform.m[3][0];
    stored->y = point.x * this->transform.m[0][1] + point.y * this->transform.m[1][1] + point.z * this->transform.m[2][1] + this->transform.m[3][1];
    stored->z = point.x * this->transform.m[0][2] + point.y * this->transform.m[1][2] + point.z * this->transform.m[2][2] + this->transform.m[3][2];

    if (this->minimum.x > stored->x) {
      this->minimum.x = stored->x;
    }
    if (this->minimum.y > stored->y) {
      this->minimum.y = stored->y;
    }
    if (this->minimum.z > stored->z) {
      this->minimum.z = stored->z;
    }

    if (stored->x > this->maximum.x) {
      this->maximum.x = stored->x;
    }
    if (stored->y > this->maximum.y) {
      this->maximum.y = stored->y;
    }
    if (stored->z > this->maximum.z) {
      this->maximum.z = stored->z;
    }
  }

  ZeroVector3d high;
  ZeroVector3d low;
  ZeroVector3d highPoint;
  highPoint = bounds.maximum;
  TransformCorner(high, highPoint, this->transform);
  ZeroVector3d lowPoint;
  lowPoint = bounds.minimum;
  TransformCorner(low, lowPoint, this->transform);

  this->oriented.center.Set((high.x + low.x) * 0.5f, (high.y + low.y) * 0.5f, (high.z + low.z) * 0.5f);

  this->oriented.halfSize.Set(
    std::fabs((bounds.maximum.x - bounds.minimum.x) * this->scale.x) * 0.5f,
    std::fabs((bounds.maximum.y - bounds.minimum.y) * this->scale.y) * 0.5f,
    std::fabs((bounds.maximum.z - bounds.minimum.z) * this->scale.z) * 0.5f);

  matrix axes;
  axes.SetScale(this->scale.x, this->scale.y, this->scale.z);
  axes.AppendYRotation(Radians(this->rotation.y));
  axes.AppendXRotation(Radians(this->rotation.x));
  axes.AppendZRotation(Radians(this->rotation.z));

  this->oriented.u.x = *(axes.values + 0);
  this->oriented.u.y = *(axes.values + 1);
  this->oriented.u.z = *(axes.values + 2);
  Normalize(this->oriented.u);

  this->oriented.v.x = *(axes.values + 3);
  this->oriented.v.y = *(axes.values + 4);
  this->oriented.v.z = *(axes.values + 5);
  Normalize(this->oriented.v);

  this->oriented.w.x = *(axes.values + 6);
  this->oriented.w.y = *(axes.values + 7);
  this->oriented.w.z = *(axes.values + 8);
  Normalize(this->oriented.w);

  std::list<ModelVolume*>::iterator it;
  for (it = this->volumes.begin(); it != this->volumes.end(); it++) {
    ModelVolume* volume = *it;
    matrix& placement = volume->transform;
    placement.MakeXRotation(Radians(volume->rotation.x));
    placement.AppendYRotation(Radians(volume->rotation.y));
    placement.AppendZRotation(Radians(volume->rotation.z));
    placement.AppendTranslate(&volume->position.x);
    volume->inverseTransform.MakeInverse(placement);
    matrix combined;
    combined.Compose(placement, this->transform);

    vector3d corner;
    corner.x = -volume->size.x;
    corner.y = -volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[0], corner, combined);
    corner.x = volume->size.x;
    corner.y = -volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[1], corner, combined);
    corner.x = volume->size.x;
    corner.y = volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[2], corner, combined);
    corner.x = -volume->size.x;
    corner.y = volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[3], corner, combined);
    corner.x = -volume->size.x;
    corner.y = -volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[4], corner, combined);
    corner.x = volume->size.x;
    corner.y = -volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[5], corner, combined);
    corner.x = volume->size.x;
    corner.y = volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[6], corner, combined);
    corner.x = -volume->size.x;
    corner.y = volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[7], corner, combined);
  }

  this->dirty = 1;
}

// OFFSET: 0x00ABA520
// FUNCTION: fn_17513
void C3dActorV2::UpdateBounds() {
  BoundingBox bounds = {{100000, 100000, 100000}, {-100000, -100000, -100000}};
  matrix identity;
  identity.Identity();
  for (std::list<C3dNodeV2*>::iterator it = this->roots.begin(); it != this->roots.end(); it++) {
    C3dNodeV2* node = *it;
    node->AccumulateBounds(&bounds.minimum.x, identity);
  }

  this->UpdateMatrix();
  this->minimum.Set(100000, 100000, 100000);
  this->maximum.Set(-100000, -100000, -100000);

  ZeroVector3d points[8];
  points[0].Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
  points[1].Set(bounds.maximum.x, bounds.minimum.y, bounds.minimum.z);
  points[2].Set(bounds.minimum.x, bounds.maximum.y, bounds.minimum.z);
  points[3].Set(bounds.maximum.x, bounds.maximum.y, bounds.minimum.z);
  points[4].Set(bounds.minimum.x, bounds.minimum.y, bounds.maximum.z);
  points[5].Set(bounds.maximum.x, bounds.minimum.y, bounds.maximum.z);
  points[6].Set(bounds.minimum.x, bounds.maximum.y, bounds.maximum.z);
  points[7].Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

  vector3d* stored = this->corners;
  for (int corner = 0; corner < 8; ++corner, ++stored) {
    const vector3d& point = points[corner];
    stored->x = point.x * this->transform.v11 + point.y * this->transform.v21 + point.z * this->transform.v31 + this->transform.v41;
    stored->y = point.x * this->transform.v12 + point.y * this->transform.v22 + point.z * this->transform.v32 + this->transform.v42;
    stored->z = point.x * this->transform.v13 + point.y * this->transform.v23 + point.z * this->transform.v33 + this->transform.v43;

    if (this->minimum.x > stored->x) {
      this->minimum.x = stored->x;
    }
    if (this->minimum.y > stored->y) {
      this->minimum.y = stored->y;
    }
    if (this->minimum.z > stored->z) {
      this->minimum.z = stored->z;
    }

    if (stored->x > this->maximum.x) {
      this->maximum.x = stored->x;
    }
    if (stored->y > this->maximum.y) {
      this->maximum.y = stored->y;
    }
    if (stored->z > this->maximum.z) {
      this->maximum.z = stored->z;
    }
  }

  ZeroVector3d high;
  ZeroVector3d low;
  ZeroVector3d point;
  point.Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);
  TransformCorner(high, point, this->transform);
  point.Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
  TransformCorner(low, point, this->transform);

  this->oriented.center.Set((high.x + low.x) * 0.5f, (high.y + low.y) * 0.5f, (high.z + low.z) * 0.5f);

  this->oriented.halfSize.Set(
    std::fabs((bounds.maximum.x - bounds.minimum.x) * this->scale.x) * 0.5f,
    std::fabs((bounds.maximum.y - bounds.minimum.y) * this->scale.y) * 0.5f,
    std::fabs((bounds.maximum.z - bounds.minimum.z) * this->scale.z) * 0.5f);

  matrix axes;
  axes.SetScale(this->scale.x, this->scale.y, this->scale.z);
  axes.AppendYRotation(Radians(this->rotation.y));
  axes.AppendXRotation(Radians(this->rotation.x));
  axes.AppendZRotation(Radians(this->rotation.z));

  this->oriented.u.x = axes.values[0];
  this->oriented.u.y = axes.values[1];
  this->oriented.u.z = axes.values[2];
  Normalize(this->oriented.u);

  this->oriented.v.x = axes.values[3];
  this->oriented.v.y = axes.values[4];
  this->oriented.v.z = axes.values[5];
  Normalize(this->oriented.v);

  this->oriented.w.x = axes.values[6];
  this->oriented.w.y = axes.values[7];
  this->oriented.w.z = axes.values[8];
  Normalize(this->oriented.w);

  std::list<ModelVolume*>::iterator it;
  for (it = this->volumes.begin(); it != this->volumes.end(); it++) {
    ModelVolume* volume = *it;
    volume->transform.MakeXRotation(Radians(volume->rotation.x));
    volume->transform.AppendYRotation(Radians(volume->rotation.y));
    volume->transform.AppendZRotation(Radians(volume->rotation.z));
    volume->transform.AppendTranslate(&volume->position.x);
    volume->inverseTransform.MakeInverse(volume->transform);
    matrix combined;
    combined.Compose(volume->transform, this->transform);

    ZeroVector3d corner;
    corner.x = -volume->size.x;
    corner.y = -volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[0], corner, combined);
    corner.x = volume->size.x;
    corner.y = -volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[1], corner, combined);
    corner.x = volume->size.x;
    corner.y = volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[2], corner, combined);
    corner.x = -volume->size.x;
    corner.y = volume->size.y;
    corner.z = -volume->size.z;
    TransformCorner(volume->corners[3], corner, combined);
    corner.x = -volume->size.x;
    corner.y = -volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[4], corner, combined);
    corner.x = volume->size.x;
    corner.y = -volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[5], corner, combined);
    corner.x = volume->size.x;
    corner.y = volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[6], corner, combined);
    corner.x = -volume->size.x;
    corner.y = volume->size.y;
    corner.z = volume->size.z;
    TransformCorner(volume->corners[7], corner, combined);
  }

  this->dirty = 1;
}
