#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UIROMAPWND_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UIROMAPWND_H

#include "Contents/Map/FlyingShipRouteInfo.h"
#include "Contents/World/WorldViewData.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "Utility/Math/AffineMatrix.h"

#include <cstdint>
#include <list>
#include <string>
#include <vector>
#include <windows.h>
#include <timeapi.h>

class CTexture;
class UIBitmapButton;
class UICheckBox;
class UIComboBoxDefWnd;
class UIEditCtrl;
struct ScreenPoint;

struct RoMapTooltipBox {
  // INLINED
  RoMapTooltipBox(int x, int y, int width, int height) {
    this->unknown_0010 = 1;
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
  }

  /* 0000 */ int x;
  /* 0004 */ int y;
  /* 0008 */ int width;
  /* 000C */ int height;
  /* 0010 */ int unknown_0010;
};

void SetRoMapMarker(std::string name, const WorldViewArea& area, RoMapMarker& marker);

extern CWorldViewMgr g_worldViewMgr;

class UIRoMapWnd;

struct CKafraMoveMapServiceInfo {
  CKafraMoveMapServiceInfo();
  // OFFSET: 0x00913CF0
  // FUNCTION: fn_49271
  // OFFSET: 0x00915250
  // FUNCTION: fn_12555
  virtual ~CKafraMoveMapServiceInfo() {}

  void Build(std::string mapName);
  void SetCurrentMarker(const WorldViewRecord& record);
  __declspec(noinline) void Update(UIRoMapWnd* wnd, float elapsed);
  void Draw(UIRoMapWnd* wnd);

  /* 0004 */ std::vector<RoMapMarker> markers;
  /* 0010 */ RoMapMarker current;
  /* 004C */ std::string mapName;
  /* 0064 */ float blend;
};

class UIRoMapWnd : public UIFrameWnd {
  friend struct CKafraMoveMapServiceInfo;
  friend class CFlyingShipRouteInfo;

public:
  UIRoMapWnd();
  ~UIRoMapWnd() override;
  void Paint() override;
  void OnCreate(int width, int height) override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  bool PopulateFieldNames(int x, int y);
  void SelectRecordAt(int x, int y);
  __forceinline int CenteredTextX(std::string text, int fontHeight, int bold, int left, int right);
  void OnRBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void ClearRecords();
  void ResetKafraBounds();
  __declspec(noinline) void UpdateNavigationButtons();
  void DrawHoverTooltip();
  void DrawMapNames();
  void DrawFieldLabels();
  void DrawRecordBorders();
  void DrawRecordLabels();
  __declspec(noinline) void DrawDungeonLinks();
  __declspec(noinline) void DrawMarks();
  void DrawWorldSelection();
  void DrawLevelAreas();
  void DrawPreviewOverlay();
  __declspec(noinline) void DrawRecordFaces(int unused);
  void DrawRecordAreas();
  void DrawSelectedMapPreview();
  void ApplyExceptionMiniMapOffset(WorldViewRecord* record);
  void DrawPreviewTexture();
  void DrawKafraIcon(ScreenPoint point);
  void DrawArrow(
    ScreenPoint from, ScreenPoint to, ScreenPoint startMin, ScreenPoint startMax, ScreenPoint endMin, ScreenPoint endMax, int bodyWidth, CTexture* body,
    int headWidth, CTexture* head, float progress, std::uint32_t color
  );
  void DrawDashedArrow(
    ScreenPoint start, ScreenPoint end, int stepWidth, int thickness, CTexture* body, int headSize, CTexture* head, float progress, std::uint32_t color,
    int offset
  );
  __declspec(noinline) void DrawKafraMarkers(float elapsed);
  __declspec(noinline) void DrawMapMarker(const RoMapMarker& marker, unsigned char skipSelected);
  void RefreshWorldMapMarks();
  void RefreshWorldMapSelection();
  void RefreshWorldMapLevels();
  void UpdateFlyingShipRoute(CFlyingShipRouteInfo* route, float elapsed);
  void DrawWorld();
  __declspec(noinline) void RefreshPartyRecords();
  bool AddRelatedName(std::string map, std::string name);
  __declspec(noinline) bool LocateRecord(WorldViewRecord& record);
  bool IsSelectedArea(const WorldViewArea& area) const;
  int MapPositionListAt(int x, int y) const;
  float ElapsedSeconds();
  bool IsKafraServiceMap(std::string mapName);
  void HoverRecordAt(int x, int y);
  void DrawMapPositions();

private:
  /* 00B4 */ std::list<WorldViewRecord> m_records;
  /* 00BC */ WorldViewRecord* hoveredRecord;
  /* 00C0 */ WorldViewRecord* selectedRecord;
  /* 00C4 */ RoMapTooltipBox* hoverTooltip;
  /* 00C8 */ WorldViewArea* previewArea;
  /* 00CC */ unsigned char unknown_00CC;
  /* 00D0 */ CTexture* previewTexture;
  /* 00D4 */ unsigned char m_showLabels;
  /* 00D8 */ std::uint32_t m_lastTime;
  /* 00DC */ unsigned char m_resetTime;
  /* 00E0 */ CKafraMoveMapServiceInfo m_kafraMarkers;
  /* 0148 */ CFlyingShipRouteInfo m_flyingShipRoute;
  /* 0198 */ CFlyingShipRouteInfo m_flyingShipRoute2;
  /* 01E8 */ int m_mouseX;
  /* 01EC */ int m_mouseY;
  /* 01F0 */ int m_comboHeight;
  /* 01F4 */ UIComboBoxDefWnd* m_worldCombo;
  /* 01F8 */ UICheckBox* m_labelCheck;
  /* 01FC */ std::vector<std::string> fieldNames;
  /* 0208 */ int selectedMapIndex;
  /* 020C */ UIBitmapButton* m_searchButton;
  /* 0210 */ UIBitmapButton* m_searchListButton;
  /* 0214 */ UIEditCtrl* m_searchEdit;
  /* 0218 */ RECT m_kafraBounds;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RoMapTooltipBox) == 0x14);
static_assert(sizeof(CKafraMoveMapServiceInfo) == 0x68);
static_assert(offsetof(CKafraMoveMapServiceInfo, markers) == 0x04);
static_assert(sizeof(UIRoMapWnd) == 0x228);
#endif

#endif
