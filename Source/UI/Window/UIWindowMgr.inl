#ifndef RAGNAROK_SOURCE_UI_WINDOW_UIWINDOWMGR_INL
#define RAGNAROK_SOURCE_UI_WINDOW_UIWINDOWMGR_INL

#include "Client/Replay/Replay.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"

#include <algorithm>
#include <list>

// INLINED
__forceinline void RaiseEntry(UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {
  UIWindow* window = *entry;
  mgr.rendered.erase(entry);
  mgr.rendered.push_back(window);
}

// INLINED
__forceinline void PromoteWindow(UIWindowMgr& mgr, UIWindow* window) {
  if (!window || (mgr.modal != nullptr && mgr.navigationWnd != window)) {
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
        RaiseEntry(mgr, it);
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
}

// INLINED
inline bool UIWindowMgr::ShowShortcutWindow(int value) {
  if (g_replayAnimationScaling && !Replay::Instance().header.options.showItemSlots) {
    return false;
  }

  this->m_normalItemSlotWindow.show = value;
  g_windowMgr.EnsureWindow(WID_SHORTCUTWND);
  this->shortCutWnd->Show(value);

  if (value != 0) {
    g_windowMgr.Promote(this->shortCutWnd);
  }

  if (g_serviceOptions.Get(TT_QUICK_SLOT_ON_OFF)) {
    g_windowMgr.EnsureWindow(WID_QUIKSLOTWND);
  }

  UIWindow* companion = g_windowMgr.LookupWindow(WID_QUIKSLOTWND);

  if (companion) {
    companion->Show(value);

    if (value != 0) {
      g_windowMgr.Promote(companion);
    }
  }

  return true;
}

#endif
