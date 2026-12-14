#ifndef RAGNAROK_SOURCE_CONTENTS_MODELS_MODELSPATIAL_H
#define RAGNAROK_SOURCE_CONTENTS_MODELS_MODELSPATIAL_H

#include "Utility/Math/Vector3d.h"

struct OrientedBounds {
  /* 0098 */ float halfSize[3];
  /* 00A4 */ float center[3];
  /* 00B0 */ vector3d u;
  /* 00BC */ vector3d v;
  /* 00C8 */ vector3d w;
};

static_assert(sizeof(OrientedBounds) == 60);

struct BoundingBox {
  /* 0000 */ vector3d minimum;
  /* 000C */ vector3d maximum;
};

static_assert(sizeof(BoundingBox) == 24);

struct BoundsCorner {
  float values[3];

  // INLINED
  BoundsCorner() {
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
  }

  // INLINED
  __forceinline void Set(float x, float y, float z) {
    values[0] = x;
    values[1] = y;
    values[2] = z;
  }
};

static_assert(sizeof(BoundsCorner) == 12);

#endif
