#ifndef RAGNAROK_SOURCE_CONTENTS_MOVEMENT_MOVEMENTROUTEINTERPOLATION_H
#define RAGNAROK_SOURCE_CONTENTS_MOVEMENT_MOVEMENTROUTEINTERPOLATION_H

#include <cstddef>
#include <cstdint>
#include <vector>

struct PathNode {
  /* 0000 */ std::int32_t x;
  /* 0004 */ std::int32_t y;
  /* 0008 */ PathNode* parent;
  /* 000C */ int cost;
  /* 0010 */ int estimatedCost;
  /* 0014 */ int state;
  /* 0018 */ int metadata;
};

struct PathCell {
  /* 0000 */ std::int32_t x = 0;
  /* 0004 */ std::int32_t y = 0;
  /* 0008 */ int metadata = 0;
  /* 000C */ std::uint32_t tick = 0;
};

struct MovementRouteInterpolation {
  MovementRouteInterpolation();
  // OFFSET: 0x00B92E80
  // FUNCTION: fn_19557
  ~MovementRouteInterpolation() = default;

  /* 0000 */ std::vector<PathCell> points;
  /* 000C */ std::uint32_t segment;
  /* 0010 */ float startX;
  /* 0014 */ float startY;

  bool Point(int index, std::int32_t* x, std::int32_t* y) const;
  std::uint32_t* EndTick(std::uint32_t* tick) const;
  int EndMetadata() const;
  int NextPoint(std::uint32_t tick, std::uint32_t* nextTick, float* x, float* y) const;
  int Sample(std::uint32_t tick, float* x, float* y, int* metadata);
  std::uint32_t Segment() const;
  float StartX() const;
  float StartY() const;
  void Clear();
  void ResetSegment();
  void SetSegment(std::uint32_t segment);
  void SetStartX(float startX);
  void SetStartY(float startY);
  std::uint32_t Duration() const;
  bool Empty() const;
};

static_assert(sizeof(PathCell) == 16);
#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(PathNode) == 28);
static_assert(offsetof(PathNode, metadata) == 0x18);
static_assert(sizeof(MovementRouteInterpolation) == 24);
static_assert(offsetof(MovementRouteInterpolation, segment) == 0xC);
static_assert(offsetof(MovementRouteInterpolation, startX) == 0x10);
static_assert(offsetof(MovementRouteInterpolation, startY) == 0x14);
#endif

#endif
