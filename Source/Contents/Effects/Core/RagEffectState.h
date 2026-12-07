#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECTSTATE_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_RAGEFFECTSTATE_H

#include "Resource/Effects/EZeffectResource.h"

#include <cstddef>
#include <list>
#include "Utility/Math/Vector3d.h"

class CRes;
struct EffectPrimitiveState;
struct CEffectPrim;
struct EffectActor;

struct RagEffectSegment {
  RagEffectSegment() {
    this->header[0] = 0;
    this->header[1] = 0;
    this->header[2] = 0;
    this->header[3] = 0;
    this->header[4] = 0;
    this->header[5] = 0;
  }

  /* 0000 */ std::uint32_t header[6];
  /* 0018 */ unsigned char unknown_0018[56];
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

struct RagEffectState {
  RagEffectState();

  /* 00000 */ EffectActor* parent;
  /* 00004 */ float param[4];
  /* 00014 */ float longitude;
  /* 00018 */ float latitude;
  /* 0001C */ float tlvertX;
  /* 00020 */ float tlvertY;
  /* 00024 */ float tlvertZ;
  /* 00028 */ std::uint32_t defZ;
  /* 0002C */ std::uint32_t isDirection;
  /* 00030 */ int type;
  /* 00034 */ int level;
  /* 00038 */ std::uint32_t flag;
  /* 0003C */ std::uint32_t count;
  /* 00040 */ std::int32_t stateCnt;
  /* 00044 */ int duration;
  /* 00048 */ vector3d deltaPos;
  /* 00054 */ vector3d deltaPos2;
  /* 00060 */ vector3d deltaPos3;
};

struct RagEffectScene {
  /* 00000 */ RagEffectSegment objSeg[20];
  /* 00640 */ CRes* resource;
  /* 00644 */ EZeffectData* resourceData;
  /* 00648 */ EZeffectTransform transforms[128];
  /* 04048 */ RagEffectFace vertices[512];
  /* 11848 */ int currentLayer;
  /* 1184C */ int endLayer;
  /* 11850 */ bool layerDrawn[128];
  /* 118D0 */ int currentKey[128];
  /* 11AD0 */ int loopCount;
  /* 11AD4 */ int loopLimit;
  union {
    /* 11AD8 */ EffectPrimitiveState* currentPrimitive;
    /* 11AD8 */ CEffectPrim* lastPrim;
  };
  /* 11ADC */ std::int32_t colorChannels[4];
  /* 11AEC */ unsigned char forceRender;
  /* 11AED */ unsigned char padding_11AED[3];
  /* 11AF0 */ std::uint32_t tag;
  /* 11AF4 */ unsigned char visibilityFlags;
  /* 11AF5 */ unsigned char padding_11AF5[7];
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RagEffectSegment) == 0x50);
static_assert(sizeof(RagEffectFace) == 0x6C);
static_assert(sizeof(RagEffectState) == 0x6C);
static_assert(sizeof(RagEffectScene) == 0x11AFC);
static_assert(offsetof(RagEffectScene, transforms) == 0x648);
static_assert(offsetof(RagEffectScene, loopLimit) == 0x11AD4);
#endif

#endif
