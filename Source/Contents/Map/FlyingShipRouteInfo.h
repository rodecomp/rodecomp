#ifndef RAGNAROK_SOURCE_CONTENTS_MAP_FLYINGSHIPROUTEINFO_H
#define RAGNAROK_SOURCE_CONTENTS_MAP_FLYINGSHIPROUTEINFO_H

#include "Contents/World/WorldViewData.h"
#include "Render/Projection/ScreenGeometry.h"

#include <cstddef>
#include <string>
#include <vector>

class UIRoMapWnd;
struct WorldViewRecord;

struct RoMapMarker {
  /* 0000 */ std::string name;
  /* 0018 */ WorldViewArea area = {0, 0, 0, 0, 0};
  /* 002C */ ScreenPoint center;
  /* 0034 */ float width;
  /* 0038 */ float height;

  RoMapMarker() = default;
  // INLINED
  RoMapMarker(const RoMapMarker& other) : name(other.name), area(other.area) {
    this->center.x = other.center.x;
    this->center.y = other.center.y;
    this->width = other.width;
    this->height = other.height;
  }
  RoMapMarker(RoMapMarker&& other) noexcept;
  RoMapMarker& operator=(const RoMapMarker& other) = default;
  RoMapMarker& operator=(RoMapMarker&& other) = default;
};

class CFlyingShipRouteInfo {
public:
  CFlyingShipRouteInfo();
  // OFFSET: 0x00913C90
  // FUNCTION: fn_49270
  // OFFSET: 0x009151D0
  // FUNCTION: fn_12554
  virtual ~CFlyingShipRouteInfo() {}

  bool IsRouteMap(std::string mapName);
  void Draw(UIRoMapWnd* wnd);
  void BuildRoute(const std::vector<std::string>& mapNames);
  __declspec(noinline) bool UpdateRoute(WorldViewRecord* record);
  void UpdateAnimation(UIRoMapWnd* wnd, float elapsed);
  void Update(UIRoMapWnd* wnd, float elapsed);
  void Reset();

  /* 0004 */ std::vector<RoMapMarker> entries;
  /* 0010 */ int unknown_0010;
  /* 0014 */ int unknown_0014;
  /* 0018 */ int segmentIndex;
  /* 001C */ float segmentProgress;
  /* 0020 */ float segmentLength;
  /* 0024 */ float travelledDistance;
  /* 0028 */ unsigned char routeReset;
  /* 002C */ int routeType;
  /* 0030 */ int lineColor;
  union {
    /* 0034 */ short routeState;
    struct {
      /* 0034 */ unsigned char m_moving;
      /* 0035 */ unsigned char m_routeBuilt;
    };
  };
  /* 0038 */ std::string lineTextureName;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RoMapMarker) == 0x3C);
static_assert(offsetof(RoMapMarker, area) == 0x18);
static_assert(offsetof(RoMapMarker, center) == 0x2C);
static_assert(offsetof(RoMapMarker, height) == 0x38);
static_assert(sizeof(CFlyingShipRouteInfo) == 0x50);
static_assert(offsetof(CFlyingShipRouteInfo, entries) == 0x04);
static_assert(offsetof(CFlyingShipRouteInfo, routeReset) == 0x28);
static_assert(offsetof(CFlyingShipRouteInfo, routeState) == 0x34);
static_assert(offsetof(CFlyingShipRouteInfo, lineTextureName) == 0x38);
#endif

#endif
