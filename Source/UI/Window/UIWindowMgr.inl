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

#endif
