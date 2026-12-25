#ifndef RAGNAROK_SOURCE_CONTENTS_MODELS_MODELSPATIAL_H
#define RAGNAROK_SOURCE_CONTENTS_MODELS_MODELSPATIAL_H

#include "Utility/Math/Vector3d.h"

struct OrientedBounds {
  /* 0098 */ ZeroVector3d halfSize;
  /* 00A4 */ ZeroVector3d center;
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

#endif
