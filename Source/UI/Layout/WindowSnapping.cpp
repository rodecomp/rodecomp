#include "UI/Layout/SnapMgr.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIWindow.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIFrameWnd.h"

#include <algorithm>

// OFFSET: 0x00AAB0D0
// FUNCTION: fn_17280
void UIWindowMgr::StoreSnapRectangle(UIWindow* window) {
  const auto entryEnd = this->snapExcluded.end();
  for (auto entryIt = this->snapExcluded.begin(); entryIt != entryEnd; ++entryIt) {
    UIWindow* entry = *entryIt;
    if (entry == window) {
      return;
    }
  }

  const bool snap = g_serviceOptions.Get(TT_WINDOW_SNAP_ON_OFF);
  if (!snap || !window) {
    return;
  }

  SnapRectangle& rectangle = this->snapRectangles[window];
  rectangle.Set(window->geometry.x, window->geometry.y, window->geometry.width, window->geometry.height);
}

// OFFSET: 0x00A914A0
// FUNCTION: fn_17161
void UIWindowMgr::ConstrainSnap(UIWindow* window, int& dx, int& dy, int groupMember) {
  bool needsHorizontalSnap = true, needsVerticalSnap = true;
  dx = 0;
  dy = 0;
  int screenSnapX = 0, screenSnapY = 0;
  SnapRectangle moving;
  moving.Set(window->geometry.x, window->geometry.y, window->geometry.width, window->geometry.height);
  SnapRectangle screen;
  screen.Set(0, 0, this->screenWidth, this->screenHeight);
  screen.ReverseEdges();
  screen.Snap(moving, screenSnapX, screenSnapY);

  if (screenSnapX != 0) {
    needsHorizontalSnap = false;
    dx = screenSnapX;
  }

  if (screenSnapY != 0) {
    needsVerticalSnap = false;
    dy = screenSnapY;
  }

  if (!needsHorizontalSnap && !needsVerticalSnap) {
    return;
  }

  int neighborSnapX = 0, neighborSnapY = 0;
  const bool root = g_snapMgr.IsRoot(window);

  for (auto it = this->snapRectangles.begin(); it != this->snapRectangles.end(); ++it) {
    SnapRectangle& rectangle = it->second;
    const bool connected = g_snapMgr.Connected(window, it->first);
    const bool otherRoot = g_snapMgr.IsRoot(it->first);
    UIWindow* const other = it->first;
    const bool otherConnected = g_snapMgr.ConnectedToRoot(other);

    const bool skip = groupMember != 0 ? window == other || otherRoot || connected || otherConnected
                                       : window == other || (root && (otherConnected || connected));
    if (skip) {
      continue;
    }

    rectangle.Snap(moving, neighborSnapX, neighborSnapY);
    if (neighborSnapX != 0 && needsHorizontalSnap) {
      needsHorizontalSnap = false;
      dx = neighborSnapX;
    }

    if (neighborSnapY != 0 && needsVerticalSnap) {
      needsVerticalSnap = false;
      dy = neighborSnapY;
    }

    if (!needsHorizontalSnap && !needsVerticalSnap) {
      return;
    }
  }
}

// OFFSET: 0x00AA7250
// FUNCTION: fn_17237
void UIWindowMgr::Destroy(UIWindow* window) {
  const bool snappingEnabled = g_serviceOptions.Get(TT_WINDOW_SNAP_ON_OFF);

  if (!window) {
    return;
  }

  const auto rendered = std::find(this->rendered.begin(), this->rendered.end(), window);

  if (rendered != this->rendered.end()) {
    if (snappingEnabled) {
      UIWindow* const key = window;
      if (g_serviceOptions.Get(TT_WINDOW_SNAP_ON_OFF) != 0) {
        const auto snap = this->snapRectangles.find(key);
        if (snap != this->snapRectangles.end()) {
          this->snapRectangles.erase(snap);
        }
      }
    }

    g_snapMgr.Remove(*rendered);
    (*rendered)->StoreInfo();
    delete *rendered;

    this->rendered.erase(rendered);
    return;
  }

  for (auto entry = this->overlays.begin(); entry != this->overlays.end(); ++entry) {
    if (entry->second != window) {
      continue;
    }

    entry->second->StoreInfo();
    delete entry->second;

    this->overlays.erase(entry);
    return;
  }
}
