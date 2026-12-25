#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECTSTATE_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECTSTATE_H

#include "Resource/Effects/EZeffectResource.h"

#include <cstddef>
#include <list>
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

class CRes;
struct EffectPrimitiveState;
struct CEffectPrim;
class CAbleToMakeEffect;

struct RagEffectSegment {
  /* 0000 */ ZeroVector3d pos;
  /* 000C */ ZeroVector3d deltaPos;
  /* 0018 */ float longitude;
  /* 001C */ float latitude;
  /* 0020 */ matrix mat;
};

class CTexture;

struct RagEffectFaceVertex {
  RagEffectFaceVertex() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
    this->rhw = 0.0f;
    this->diffuse = 0;
    this->specular = 0xFF000000u;
    this->u = 0.0f;
    this->v = 0.0f;
  }

  /* 0000 */ float x;
  /* 0004 */ float y;
  /* 0008 */ float z;
  /* 000C */ float rhw;
  /* 0010 */ std::uint32_t diffuse;
  /* 0014 */ std::uint32_t specular;
  /* 0018 */ float u;
  /* 001C */ float v;
};

struct RagEffectFace {
  RagEffectFace() {
  }

  /* 0000 */ RagEffectFaceVertex verts[3];
  /* 0060 */ CTexture* tex;
  /* 0064 */ unsigned long srcAlphaMode;
  /* 0068 */ unsigned long destAlphaMode;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RagEffectSegment) == 0x50);
static_assert(sizeof(RagEffectFace) == 0x6C);
#endif

#endif
