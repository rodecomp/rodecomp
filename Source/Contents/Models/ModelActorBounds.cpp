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
    return degrees / g_angleDivisor * 3.141592f;
  }
}

// OFFSET: 0x00AB9660
// FUNCTION: fn_17512
void C3dActorV1::UpdateBounds() {
  BoundingBox bounds;
  bounds.minimum.Set(100000, 100000, 100000);
  bounds.maximum.Set(-100000, -100000, -100000);

  matrix identity;
  identity.Identity();
  this->root->AccumulateBounds(&bounds.minimum.x, identity);
  this->offset.x = -(bounds.minimum.x + bounds.maximum.x) * 0.5f;
  this->offset.y = -bounds.maximum.y;
  this->offset.z = -(bounds.minimum.z + bounds.maximum.z) * 0.5f;
  this->transform.MakeTranslate(this->offset);
  this->transform.AppendScale(this->scale.x, this->scale.y, this->scale.z);
  this->transform.AppendYRotation(Radians(this->rotation.y));
  this->transform.AppendXRotation(Radians(this->rotation.x));
  this->transform.AppendZRotation(Radians(this->rotation.z));
  this->transform.AppendTranslate(&this->position.x);
  this->bounds.minimum.Set(100000, 100000, 100000);
  this->bounds.maximum.Set(-100000, -100000, -100000);

  vector3d points[8];
  points[0].Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
  points[1].Set(bounds.maximum.x, bounds.minimum.y, bounds.minimum.z);
  points[2].Set(bounds.minimum.x, bounds.maximum.y, bounds.minimum.z);
  points[3].Set(bounds.maximum.x, bounds.maximum.y, bounds.minimum.z);
  points[4].Set(bounds.minimum.x, bounds.minimum.y, bounds.maximum.z);
  points[5].Set(bounds.maximum.x, bounds.minimum.y, bounds.maximum.z);
  points[6].Set(bounds.minimum.x, bounds.maximum.y, bounds.maximum.z);
  points[7].Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

  for (int corner = 0; corner < 8; ++corner) {
    this->oriented.corners[corner].MatrixMult(points[corner], this->transform);
    if (this->bounds.minimum.x > this->oriented.corners[corner].x) {
      this->bounds.minimum.x = this->oriented.corners[corner].x;
    }
    if (this->bounds.minimum.y > this->oriented.corners[corner].y) {
      this->bounds.minimum.y = this->oriented.corners[corner].y;
    }
    if (this->bounds.minimum.z > this->oriented.corners[corner].z) {
      this->bounds.minimum.z = this->oriented.corners[corner].z;
    }
    if (this->oriented.corners[corner].x > this->bounds.maximum.x) {
      this->bounds.maximum.x = this->oriented.corners[corner].x;
    }
    if (this->oriented.corners[corner].y > this->bounds.maximum.y) {
      this->bounds.maximum.y = this->oriented.corners[corner].y;
    }
    if (this->oriented.corners[corner].z > this->bounds.maximum.z) {
      this->bounds.maximum.z = this->oriented.corners[corner].z;
    }
  }

  vector3d low;
  vector3d high;
  low.MatrixMult(bounds.minimum, this->transform);
  high.MatrixMult(bounds.maximum, this->transform);
  this->oriented.center.Set((low.x + high.x) * 0.5f, (low.y + high.y) * 0.5f, (low.z + high.z) * 0.5f);

  vector3d size{bounds.maximum.x - bounds.minimum.x, bounds.maximum.y - bounds.minimum.y, bounds.maximum.z - bounds.minimum.z};
  this->oriented.halfSize.Set(std::fabs(size.x * this->scale.x) * 0.5f, std::fabs(size.y * this->scale.y) * 0.5f, std::fabs(size.z * this->scale.z) * 0.5f);

  matrix axes;
  axes.SetScale(this->scale.x, this->scale.y, this->scale.z);
  axes.AppendYRotation(Radians(this->rotation.y));
  axes.AppendXRotation(Radians(this->rotation.x));
  axes.AppendZRotation(Radians(this->rotation.z));

  this->oriented.u.Set(axes.v11, axes.v12, axes.v13);
  this->oriented.u.Normalize();
  this->oriented.v.Set(axes.v21, axes.v22, axes.v23);
  this->oriented.v.Normalize();
  this->oriented.w.Set(axes.v31, axes.v32, axes.v33);
  this->oriented.w.Normalize();

  for (std::list<ModelVolume*>::iterator it = this->volumes.begin(); it != this->volumes.end(); ++it) {
    ModelVolume* volume = *it;
    volume->transform.MakeXRotation(Radians(volume->rotation.x));
    volume->transform.AppendYRotation(Radians(volume->rotation.y));
    volume->transform.AppendZRotation(Radians(volume->rotation.z));
    volume->transform.AppendTranslate(&volume->position.x);
    volume->inverseTransform.MakeInverse(volume->transform);

    matrix combined;
    combined.Compose(volume->transform, this->transform);

    volume->corners[0].MatrixMult(vector3d(-volume->size.x, -volume->size.y, -volume->size.z), combined);
    volume->corners[1].MatrixMult(vector3d(volume->size.x, -volume->size.y, -volume->size.z), combined);
    volume->corners[2].MatrixMult(vector3d(volume->size.x, volume->size.y, -volume->size.z), combined);
    volume->corners[3].MatrixMult(vector3d(-volume->size.x, volume->size.y, -volume->size.z), combined);
    volume->corners[4].MatrixMult(vector3d(-volume->size.x, -volume->size.y, volume->size.z), combined);
    volume->corners[5].MatrixMult(vector3d(volume->size.x, -volume->size.y, volume->size.z), combined);
    volume->corners[6].MatrixMult(vector3d(volume->size.x, volume->size.y, volume->size.z), combined);
    volume->corners[7].MatrixMult(vector3d(-volume->size.x, volume->size.y, volume->size.z), combined);
  }

  this->dirty = 1;
}

// OFFSET: 0x00ABA520
// FUNCTION: fn_17513
void C3dActorV2::UpdateBounds() {
  BoundingBox bounds = {{100000, 100000, 100000}, {-100000, -100000, -100000}};

  matrix identity;
  identity.Identity();
  for (std::list<C3dNodeV2*>::iterator it = this->roots.begin(); it != this->roots.end(); ++it) {
    (*it)->AccumulateBounds(&bounds.minimum.x, identity);
  }

  this->UpdateMatrix();
  this->bounds.minimum.Set(100000, 100000, 100000);
  this->bounds.maximum.Set(-100000, -100000, -100000);

  vector3d points[8];
  points[0].Set(bounds.minimum.x, bounds.minimum.y, bounds.minimum.z);
  points[1].Set(bounds.maximum.x, bounds.minimum.y, bounds.minimum.z);
  points[2].Set(bounds.minimum.x, bounds.maximum.y, bounds.minimum.z);
  points[3].Set(bounds.maximum.x, bounds.maximum.y, bounds.minimum.z);
  points[4].Set(bounds.minimum.x, bounds.minimum.y, bounds.maximum.z);
  points[5].Set(bounds.maximum.x, bounds.minimum.y, bounds.maximum.z);
  points[6].Set(bounds.minimum.x, bounds.maximum.y, bounds.maximum.z);
  points[7].Set(bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

  for (int corner = 0; corner < 8; ++corner) {
    this->oriented.corners[corner].MatrixMult(points[corner], this->transform);
    if (this->bounds.minimum.x > this->oriented.corners[corner].x) {
      this->bounds.minimum.x = this->oriented.corners[corner].x;
    }
    if (this->bounds.minimum.y > this->oriented.corners[corner].y) {
      this->bounds.minimum.y = this->oriented.corners[corner].y;
    }
    if (this->bounds.minimum.z > this->oriented.corners[corner].z) {
      this->bounds.minimum.z = this->oriented.corners[corner].z;
    }
    if (this->oriented.corners[corner].x > this->bounds.maximum.x) {
      this->bounds.maximum.x = this->oriented.corners[corner].x;
    }
    if (this->oriented.corners[corner].y > this->bounds.maximum.y) {
      this->bounds.maximum.y = this->oriented.corners[corner].y;
    }
    if (this->oriented.corners[corner].z > this->bounds.maximum.z) {
      this->bounds.maximum.z = this->oriented.corners[corner].z;
    }
  }

  vector3d low;
  vector3d high;
  low.MatrixMult(bounds.minimum, this->transform);
  high.MatrixMult(bounds.maximum, this->transform);
  this->oriented.center.Set((low.x + high.x) * 0.5f, (low.y + high.y) * 0.5f, (low.z + high.z) * 0.5f);

  vector3d size{bounds.maximum.x - bounds.minimum.x, bounds.maximum.y - bounds.minimum.y, bounds.maximum.z - bounds.minimum.z};
  this->oriented.halfSize.Set(std::fabs(size.x * this->scale.x) * 0.5f, std::fabs(size.y * this->scale.y) * 0.5f, std::fabs(size.z * this->scale.z) * 0.5f);

  matrix axes;
  axes.SetScale(this->scale.x, this->scale.y, this->scale.z);
  axes.AppendYRotation(Radians(this->rotation.y));
  axes.AppendXRotation(Radians(this->rotation.x));
  axes.AppendZRotation(Radians(this->rotation.z));

  this->oriented.u.Set(axes.v11, axes.v12, axes.v13);
  this->oriented.u.Normalize();
  this->oriented.v.Set(axes.v21, axes.v22, axes.v23);
  this->oriented.v.Normalize();
  this->oriented.w.Set(axes.v31, axes.v32, axes.v33);
  this->oriented.w.Normalize();

  for (std::list<ModelVolume*>::iterator it = this->volumes.begin(); it != this->volumes.end(); ++it) {
    ModelVolume* volume = *it;
    volume->transform.MakeXRotation(Radians(volume->rotation.x));
    volume->transform.AppendYRotation(Radians(volume->rotation.y));
    volume->transform.AppendZRotation(Radians(volume->rotation.z));
    volume->transform.AppendTranslate(&volume->position.x);
    volume->inverseTransform.MakeInverse(volume->transform);

    matrix combined;
    combined.Compose(volume->transform, this->transform);

    volume->corners[0].MatrixMult(vector3d(-volume->size.x, -volume->size.y, -volume->size.z), combined);
    volume->corners[1].MatrixMult(vector3d(volume->size.x, -volume->size.y, -volume->size.z), combined);
    volume->corners[2].MatrixMult(vector3d(volume->size.x, volume->size.y, -volume->size.z), combined);
    volume->corners[3].MatrixMult(vector3d(-volume->size.x, volume->size.y, -volume->size.z), combined);
    volume->corners[4].MatrixMult(vector3d(-volume->size.x, -volume->size.y, volume->size.z), combined);
    volume->corners[5].MatrixMult(vector3d(volume->size.x, -volume->size.y, volume->size.z), combined);
    volume->corners[6].MatrixMult(vector3d(volume->size.x, volume->size.y, volume->size.z), combined);
    volume->corners[7].MatrixMult(vector3d(-volume->size.x, volume->size.y, volume->size.z), combined);
  }

  this->dirty = 1;
}
