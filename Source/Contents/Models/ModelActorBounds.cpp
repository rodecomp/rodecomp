#include "Contents/Models/ModelActor.h"
#include "Contents/Models/ModelAnimation.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"

#include <array>
#include <cmath>
#include <cstring>

namespace {
  struct BoundingBox {
    vector3d minimum;
    vector3d maximum;
  };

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
  __forceinline void TransformCorner(float* corner, float x, float y, float z, const float* matrix) {
    corner[0] = ((x * matrix[0] + y * matrix[3]) + z * matrix[6]) + matrix[9];
    corner[1] = ((x * matrix[1] + y * matrix[4]) + z * matrix[7]) + matrix[10];
    corner[2] = ((x * matrix[2] + y * matrix[5]) + z * matrix[8]) + matrix[11];
  }

  // INLINED
  __forceinline void SetAxis(vector3d& direction, const float* row) {
    std::memcpy(&direction, row, sizeof(direction));
    const float inverse = InverseLength((direction.x * direction.x + direction.y * direction.y) + direction.z * direction.z);
    direction.x = inverse * direction.x;
    direction.y = inverse * direction.y;
    direction.z = inverse * direction.z;
  }

}

// INLINED
__forceinline void C3dActor::FinishBounds(const float* bounds, bool) {
  this->minimum[0] = 100000;
  this->minimum[1] = 100000;
  this->minimum[2] = 100000;
  this->maximum[0] = -100000;
  this->maximum[1] = -100000;
  this->maximum[2] = -100000;

  BoundsCorner points[8];
  points[0].Set(bounds[0], bounds[1], bounds[2]);
  points[1].Set(bounds[3], bounds[1], bounds[2]);
  points[2].Set(bounds[0], bounds[4], bounds[2]);
  points[3].Set(bounds[3], bounds[4], bounds[2]);
  points[4].Set(bounds[0], bounds[1], bounds[5]);
  points[5].Set(bounds[3], bounds[1], bounds[5]);
  points[6].Set(bounds[0], bounds[4], bounds[5]);
  points[7].Set(bounds[3], bounds[4], bounds[5]);

  BoundsCorner* output = this->corners;
  const BoundsCorner* point = points;
  for (unsigned corner = 0; corner < 8; ++corner) {
    float* stored = output->values;
    stored[0] = ((point->values[0] * this->transform.values[0] + point->values[1] * this->transform.values[3]) + point->values[2] * this->transform.values[6]) + this->transform.values[9];
    stored[1] = ((point->values[0] * this->transform.values[1] + point->values[1] * this->transform.values[4]) + point->values[2] * this->transform.values[7]) + this->transform.values[10];
    stored[2] = ((point->values[0] * this->transform.values[2] + point->values[1] * this->transform.values[5]) + point->values[2] * this->transform.values[8]) + this->transform.values[11];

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
    ++output;
    ++point;
  }

  BoundsCorner high;
  TransformCorner(high.values, bounds[3], bounds[4], bounds[5], this->transform.values);
  BoundsCorner low;
  TransformCorner(low.values, bounds[0], bounds[1], bounds[2], this->transform.values);

  for (unsigned axis = 0; axis < 3; ++axis) {
    this->oriented.center[axis] = (high.values[axis] + low.values[axis]) * 0.5f;
  }

  float* halfSize = this->oriented.halfSize;
  halfSize[2] = Absolute((bounds[5] - bounds[2]) * this->scale.z) * 0.5f;
  halfSize[1] = Absolute((bounds[4] - bounds[1]) * this->scale.y) * 0.5f;
  halfSize[0] = Absolute((bounds[3] - bounds[0]) * this->scale.x) * 0.5f;

  matrix axes;
  axes.SetScale(this->scale.x, this->scale.y, this->scale.z);
  axes.AppendYRotation(Radians(this->rotation.y));
  axes.AppendXRotation(Radians(this->rotation.x));
  axes.AppendZRotation(Radians(this->rotation.z));

  SetAxis(this->oriented.u, axes.values);
  SetAxis(this->oriented.v, axes.values + 3);
  SetAxis(this->oriented.w, axes.values + 6);

  for (std::list<ModelVolume*>::iterator it = this->volumes.begin(); it != this->volumes.end(); it++) {
    ModelVolume* volume = *it;
    volume->transform.MakeXRotation(Radians(volume->rotation.values[0]));
    volume->transform.AppendYRotation(Radians(volume->rotation.values[1]));
    volume->transform.AppendZRotation(Radians(volume->rotation.values[2]));
    volume->transform.AppendTranslate(volume->position.values);
    volume->inverseTransform.MakeInverse(volume->transform);
    matrix combined;
    combined.Compose(volume->transform, this->transform);

    const float* size = volume->size.values;
    TransformCorner(volume->corners[0].values, -size[0], -size[1], -size[2], combined.values);
    TransformCorner(volume->corners[1].values, size[0], -size[1], -size[2], combined.values);
    TransformCorner(volume->corners[2].values, size[0], size[1], -size[2], combined.values);
    TransformCorner(volume->corners[3].values, -size[0], size[1], -size[2], combined.values);
    TransformCorner(volume->corners[4].values, -size[0], -size[1], size[2], combined.values);
    TransformCorner(volume->corners[5].values, size[0], -size[1], size[2], combined.values);
    TransformCorner(volume->corners[6].values, size[0], size[1], size[2], combined.values);
    TransformCorner(volume->corners[7].values, -size[0], size[1], size[2], combined.values);
  }

  this->dirty = 1;
}

// OFFSET: 0x00AB9660
// FUNCTION: fn_17512
void C3dActorV1::UpdateBounds() {
  BoundingBox bounds = {{100000, 100000, 100000}, {-100000, -100000, -100000}};
  matrix identity;
  std::memcpy(identity.values, g_identityMatrix, sizeof(identity.values));
  this->root->AccumulateBounds(&bounds.minimum.x, identity);
  vector3d& offset = this->offset;
  offset.x = -(bounds.maximum.x + bounds.minimum.x) * 0.5f;
  offset.y = -bounds.maximum.y;
  offset.z = -(bounds.maximum.z + bounds.minimum.z) * 0.5f;
  this->transform.MakeTranslate(offset.x, offset.y, offset.z);
  this->transform.AppendScale(this->scale.x, this->scale.y, this->scale.z);
  this->transform.AppendYRotation(Radians(this->rotation.y));
  this->transform.AppendXRotation(Radians(this->rotation.x));
  this->transform.AppendZRotation(Radians(this->rotation.z));
  this->transform.AppendTranslate(&this->position.x);
  this->FinishBounds(&bounds.minimum.x, false);
}

// OFFSET: 0x00ABA520
// FUNCTION: fn_17513
void C3dActorV2::UpdateBounds() {
  BoundingBox bounds = {{100000, 100000, 100000}, {-100000, -100000, -100000}};
  matrix identity;
  std::memcpy(identity.values, g_identityMatrix, sizeof(identity.values));

  for (std::list<C3dNodeV2*>::iterator it = this->roots.begin(); it != this->roots.end(); it++) {
    (*it)->AccumulateBounds(&bounds.minimum.x, identity);
  }

  this->UpdateMatrix();
  this->FinishBounds(&bounds.minimum.x, true);
}
