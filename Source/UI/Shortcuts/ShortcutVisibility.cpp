#include "UI/Window/WindowId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Replay/Replay.h"
#include "UI/Window/WindowId.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIWindowMgr.inl"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Text/UIRoundBoxTooltipWnd.h"

#include <algorithm>

namespace {
  // INLINED
  __forceinline void RaiseEntry(std::list<UIWindow*>::iterator entry) {
    UIWindow* window = *entry;
    g_windowMgr.rendered.erase(entry);
    g_windowMgr.rendered.push_back(window);
  }

  // INLINED
  __forceinline void PromoteWindow(UIWindow* window) {
    if (!window || (g_windowMgr.modal != nullptr && g_windowMgr.navigationWnd != window)) {
      return;
    }

    if (g_windowMgr.LookupWindow(WID_NEWMAKECHARWND) || g_windowMgr.LookupWindow(WID_MAKECHARWND) || g_windowMgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) ||
        g_windowMgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
      return;
    }

    int companion = -1;
    if (window->geometry.id == WID_ITEMCOLLECTIONWND) {
      companion = 234;
    }
    if (window->geometry.id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
      companion = 250;
    }

    if (companion != -1) {
      for (auto it = g_windowMgr.rendered.begin(); it != g_windowMgr.rendered.end(); ++it) {
        if ((*it)->geometry.id == companion) {
          RaiseEntry(it);
          break;
        }
      }
    }

    const auto end = g_windowMgr.rendered.end();
    const auto entry = std::find(g_windowMgr.rendered.begin(), end, window);

    if (entry != end) {
      g_windowMgr.rendered.erase(entry);
      g_windowMgr.rendered.push_back(window);
    }
  }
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
      PromoteWindow(window);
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
      PromoteWindow(this->itemDropCntWnd);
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
      PromoteWindow(this->shortCutWnd);
    }

    if (g_serviceOptions.Get(TT_QUICK_SLOT_ON_OFF)) {
      g_windowMgr.EnsureWindow(WID_QUIKSLOTWND);
    }

    if (UIWindow* companion = g_windowMgr.LookupWindow(WID_QUIKSLOTWND)) {
      companion->Show(visible);

      if (visible != 0) {
        PromoteWindow(companion);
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
      PromoteWindow(window);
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
