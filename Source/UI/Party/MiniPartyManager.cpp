#include "Client/Session/Session.h"
#include "UI/Party/MiniPartyPlacement.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"
#include "UI/Window/UIWindowMgr.h"

// OFFSET: 0x00AA9ED0
// FUNCTION: fn_17263
void UIWindowMgr::SetScreenSize(int width, int height) {
  this->screenWidth = width;
  this->screenHeight = height;
  this->chatWndX = 0;
  this->chatWndY = height - this->chatWndHeight;
  CMiniPartyWndAreaMgr::GetInstance()->BuildAvailableCells();
}

// OFFSET: 0x00AAAB20
// FUNCTION: fn_17270
void UIWindowMgr::RearrangeMiniPartyWindows() {
  const int height = this->screenHeight;
  int top = static_cast<int>(static_cast<float>(height) * 0.3f);
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
    top = window->geometry.height;
  }

  const int bottom = height - g_miniPartyCellHeight * 3;
  CMiniPartyWndSortArea area(RECT{0, top, this->screenWidth, bottom});
  const std::list<int> cells = area.GetCells();

  auto cell = cells.begin();
  auto entry = this->miniPartyWindows.begin();
  for (; cell != cells.end() && entry != this->miniPartyWindows.end(); ++cell, ++entry) {
    const MiniPartyGridPoint position = area.GetWindowPosition(*cell);
    (*entry)->Move(position.x, position.y);
    UIMiniPartyWnd* window = static_cast<UIMiniPartyWnd*>(*entry);
    window->m_cell = *cell;

    const int index = *cell;
    g_session.SetMiniPartyCell(static_cast<UIMiniPartyWnd*>(*entry)->GetMember().accountId, index);
  }
}
