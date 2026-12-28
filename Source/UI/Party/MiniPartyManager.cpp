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

// OFFSET: 0x00AA2510
// FUNCTION: fn_17214
void UIWindowMgr::ArrangeMiniPartyWindows() {
  for (UIWindow* window : this->snapExcluded) {
    const MiniPartyGridPoint position = CMiniPartyWndAreaMgr::GetInstance()
      ->GetCellPosition(static_cast<UIMiniPartyWnd*>(window)->m_cell);
    window->Move(position.x, position.y);
  }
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

// OFFSET: 0x00A8AF20
// FUNCTION: fn_17119
void UIWindowMgr::AddMiniPartyWindow(UIWindow* window) {
  UIWindow* added = window;
  this->rendered.push_back(added);
  this->snapExcluded.emplace_back(window);
  this->ArrangeMiniPartyWindows();
}

// OFFSET: 0x00AAA310
// FUNCTION: fn_17269
bool UIWindowMgr::ShowWindowById(int id, int visible) {
  switch (id) {
  case WID_CHATWND: {
    if (g_replayAnimationScaling && !Replay::Instance().header.options.recordRestricted) {
      break;
    }

    this->chatWndVisible = visible;

    if (!this->chatWnd) {
      g_windowMgr.EnsureWindow(WID_CHATWND);
    }

    this->chatWnd->Show(visible);
    UIWindow* window = this->chatWnd;

    if (visible != 0) {
      [&](UIWindowMgr& mgr, UIWindow* window) {
        if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
          return;
        }

        if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
          return;
        }

        const int id = window->geometry.id;
        int companion = -1;

        if (id == WID_ITEMCOLLECTIONWND) {
          companion = 234;
        }
        if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
          companion = 250;
        }

        if (companion != -1) {
          for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
            if ((*it)->geometry.id == companion) {
              [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

                UIWindow* window = *entry;

                mgr.rendered.erase(entry);

                mgr.rendered.push_back(window);

              }(mgr, it);
              break;
            }
          }
        }

        const auto end = mgr.rendered.end();
        const auto entry = std::find(mgr.rendered.begin(), end, window);

        if (entry != end) {
          mgr.rendered.erase(entry);
          mgr.rendered.push_back(window);
        }
      }(g_windowMgr, window);
    } else {
      window->StoreInfo();
    }

    return true;
  }

  case WID_ITEMDROPCNTWND:
    g_windowMgr.EnsureWindow(WID_ITEMDROPCNTWND);

    if (this->itemDropCntWnd->geometry.visible != visible) {
      this->itemDropCntWnd->Show(visible);
    }

    if (visible != 0) {
      [&](UIWindowMgr& mgr, UIWindow* window) {
        if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
          return;
        }

        if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
          return;
        }

        const int id = window->geometry.id;
        int companion = -1;

        if (id == WID_ITEMCOLLECTIONWND) {
          companion = 234;
        }
        if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
          companion = 250;
        }

        if (companion != -1) {
          for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
            if ((*it)->geometry.id == companion) {
              [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

                UIWindow* window = *entry;

                mgr.rendered.erase(entry);

                mgr.rendered.push_back(window);

              }(mgr, it);
              break;
            }
          }
        }

        const auto end = mgr.rendered.end();
        const auto entry = std::find(mgr.rendered.begin(), end, window);

        if (entry != end) {
          mgr.rendered.erase(entry);
          mgr.rendered.push_back(window);
        }
      }(g_windowMgr, this->itemDropCntWnd);
    }

    return false;

  case WID_SHORTCUTWND:
    if (g_replayAnimationScaling && !Replay::Instance().header.options.showItemSlots) {
      break;
    }

    this->m_normalItemSlotWindow.show = visible;
    g_windowMgr.EnsureWindow(WID_SHORTCUTWND);
    this->shortCutWnd->Show(visible);

    if (visible != 0) {
      [&](UIWindowMgr& mgr, UIWindow* window) {
        if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
          return;
        }

        if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
          return;
        }

        const int id = window->geometry.id;
        int companion = -1;

        if (id == WID_ITEMCOLLECTIONWND) {
          companion = 234;
        }
        if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
          companion = 250;
        }

        if (companion != -1) {
          for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
            if ((*it)->geometry.id == companion) {
              [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

                UIWindow* window = *entry;

                mgr.rendered.erase(entry);

                mgr.rendered.push_back(window);

              }(mgr, it);
              break;
            }
          }
        }

        const auto end = mgr.rendered.end();
        const auto entry = std::find(mgr.rendered.begin(), end, window);

        if (entry != end) {
          mgr.rendered.erase(entry);
          mgr.rendered.push_back(window);
        }
      }(g_windowMgr, this->shortCutWnd);
    }

    if (g_serviceOptions.Get(TT_QUICK_SLOT_ON_OFF)) {
      g_windowMgr.EnsureWindow(WID_QUIKSLOTWND);
    }

    if (UIWindow* companion = g_windowMgr.LookupWindow(WID_QUIKSLOTWND)) {
      companion->Show(visible);

      if (visible != 0) {
        [&](UIWindowMgr& mgr, UIWindow* window) {
          if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
            return;
          }

          if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
            return;
          }

          const int id = window->geometry.id;
          int companion = -1;

          if (id == WID_ITEMCOLLECTIONWND) {
            companion = 234;
          }
          if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
            companion = 250;
          }

          if (companion != -1) {
            for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
              if ((*it)->geometry.id == companion) {
                [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

                  UIWindow* window = *entry;

                  mgr.rendered.erase(entry);

                  mgr.rendered.push_back(window);

                }(mgr, it);
                break;
              }
            }
          }

          const auto end = mgr.rendered.end();
          const auto entry = std::find(mgr.rendered.begin(), end, window);

          if (entry != end) {
            mgr.rendered.erase(entry);
            mgr.rendered.push_back(window);
          }
        }(g_windowMgr, companion);
      }
    }

    return true;

  case WID_SKILLDESCRIBEWND: {
    this->skillDescriptionVisible = visible;

    if (!this->skillDescribeWnd) {
      if (visible == 0) {
        return true;
      }

      g_windowMgr.EnsureWindow(WID_SKILLDESCRIBEWND);

      if (!this->skillDescribeWnd) {
        return true;
      }
    }

    this->skillDescribeWnd->Show(visible);
    UIWindow* window = this->skillDescribeWnd;

    if (visible != 0) {
      [&](UIWindowMgr& mgr, UIWindow* window) {
        if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
          return;
        }

        if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
          return;
        }

        const int id = window->geometry.id;
        int companion = -1;

        if (id == WID_ITEMCOLLECTIONWND) {
          companion = 234;
        }
        if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
          companion = 250;
        }

        if (companion != -1) {
          for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
            if ((*it)->geometry.id == companion) {
              [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

                UIWindow* window = *entry;

                mgr.rendered.erase(entry);

                mgr.rendered.push_back(window);

              }(mgr, it);
              break;
            }
          }
        }

        const auto end = mgr.rendered.end();
        const auto entry = std::find(mgr.rendered.begin(), end, window);

        if (entry != end) {
          mgr.rendered.erase(entry);
          mgr.rendered.push_back(window);
        }
      }(g_windowMgr, window);
    } else {
      window->StoreInfo();
    }

    return true;
  }

  case WID_MINIMAPWND:
    this->LookupWindow(WID_MINIMAPWND)->Show(visible);
    return true;

  case WID_ROUNDBOXTOOLTIPWND:
    this->roundBoxTooltipVisible = visible;

    if (!this->roundBoxTooltipWnd) {
      if (visible == 0) {
        return true;
      }

      g_windowMgr.EnsureWindow(WID_ROUNDBOXTOOLTIPWND);

      if (!this->roundBoxTooltipWnd) {
        return true;
      }
    }

    this->roundBoxTooltipWnd->Show(visible);
    return true;

  default:
    return false;
  }

  return false;
}
