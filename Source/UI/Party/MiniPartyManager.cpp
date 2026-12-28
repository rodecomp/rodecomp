#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/MessengerMember.h"
#include "UI/Party/MiniPartyGrid.h"
#include "UI/Party/MiniPartyPlacement.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowManagerWindows.h"
#include <new>
#include "UI/GameSettings/TalkType.h"
#include "Client/Replay/Replay.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIWindowMgr.inl"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Text/UIRoundBoxTooltipWnd.h"
#include <algorithm>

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
  auto entry = this->snapExcluded.begin();
  for (; cell != cells.end() && entry != this->snapExcluded.end(); ++cell, ++entry) {
    const MiniPartyGridPoint position = area.GetWindowPosition(*cell);
    (*entry)->Move(position.x, position.y);
    UIMiniPartyWnd* window = static_cast<UIMiniPartyWnd*>(*entry);
    window->m_cell = *cell;

    const int index = *cell;
    g_session.SetRecord0734Value(static_cast<UIMiniPartyWnd*>(*entry)->GetMember().accountId, index);
  }
}
