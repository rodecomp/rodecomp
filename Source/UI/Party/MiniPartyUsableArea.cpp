#include "UI/Window/WindowId.h"
#include "UI/Party/MiniPartyGrid.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"

// OFFSET: 0x00A918B0
// FUNCTION: fn_17166
RECT UIWindowMgr::GetMiniPartyUsableArea() {
  constexpr float defaultTopFraction = 0.3f;
  constexpr int reservedBottomRows = 3;
  const int height = this->screenHeight;
  int top = static_cast<int>(height * defaultTopFraction);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
    top = window->geometry.height;
  }

  RECT area;
  area.right = this->screenWidth;
  area.top = top;
  area.left = 0;
  area.bottom = height - g_miniPartyCellHeight * reservedBottomRows;
  return area;
}

// OFFSET: 0x007375E0
// FUNCTION: fn_07649
CMiniPartyWndAreaMgr::CMiniPartyWndAreaMgr() {
  SetRect(&this->area, 0, 0, g_windowMgr.screenWidth, g_windowMgr.screenHeight);
}
