#ifndef RAGNAROK_SOURCE_CONTENTS_WORLD_WORLDMODELVIEW_H
#define RAGNAROK_SOURCE_CONTENTS_WORLD_WORLDMODELVIEW_H

#include <cstddef>
#include <list>

#include "Utility/Math/Vector3d.h"

enum ModelViewVisibility : int {
  MODEL_VIEW_OUTSIDE = 0,
  MODEL_VIEW_INSIDE = 1,
  MODEL_VIEW_CLIPPED = 2,
};

struct OrientedBounds;
struct WorldSpatialTree;
class C3dGround15;

struct ModelViewPlanes {
  /* 0010 */ float planes[6][4];
  /* 0070 */ vector3d normals[6];
};

struct WorldViewSpatial {
  WorldViewSpatial();
  ~WorldViewSpatial();

  /* 0000 */ std::list<WorldSpatialTree*> inside;
  /* 0008 */ std::list<WorldSpatialTree*> clipped;
  /* 0010 */ ModelViewPlanes planes;

  int ClassifyAxisAligned(const WorldSpatialTree& bounds) const;
  int ClassifyOriented(const OrientedBounds& bounds) const;
  void Collect(float horizontal, float vertical, const float* matrix, WorldSpatialTree& root);
  void CollectNode(WorldSpatialTree* node, int depth, bool fullyInside);
  void ClearVisibility();
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ModelViewPlanes) == 0x00A8);
static_assert(offsetof(ModelViewPlanes, normals) == 0x0060);
static_assert(offsetof(WorldViewSpatial, clipped) == 0x0008);
static_assert(offsetof(WorldViewSpatial, planes) == 0x0010);
#endif

extern int g_worldViewDrawn;
extern int g_visibleMinX;
extern int g_visibleMinY;
extern int g_visibleMaxX;
extern int g_visibleMaxY;

extern int g_groundOverlayA;
extern int g_groundOverlayB;
extern int g_groundOverlaySkip;
extern int g_groundOverlayC;

#endif
