#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Login/UIChangeNameWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Login/UISelCharForUServerWnd.h"
#include "UI/Login/UIWaitDBSaveWnd.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Dialogs/UIBookWnd.h"

// OFFSET: 0x00A8B060
// FUNCTION: fn_17120
void UIWindowMgr::RegisterWindow(UIWindow* window) {
  for (UIWindow* existing : this->registeredWindows) {
    if (existing == window) {
      return;
    }
  }

  this->registeredWindows.push_back(window);
}

// OFFSET: 0x00AA7200
// FUNCTION: fn_17236
void UIWindowMgr::UnregisterWindow(UIWindow* window) {
  for (auto entry = this->registeredWindows.begin(); entry != this->registeredWindows.end(); ++entry) {
    if (*entry == window) {
      this->registeredWindows.erase(entry);
      return;
    }
  }
}

// OFFSET: 0x00AA6650
// FUNCTION: fn_17231
void UIWindowMgr::InvalidateRegisteredWindows() {
  for (auto entry = this->registeredWindows.begin(); entry != this->registeredWindows.end(); ++entry) {
    (*entry)->Invalidate();
  }

  this->registeredWindows.clear();
}

// OFFSET: 0x00A91450
// FUNCTION: fn_17160
UIWindow* UIWindowMgr::Top() const {
  return this->modalWindows.empty() ? nullptr : this->modalWindows.back();
}


// OFFSET: 0x00A91C70
// FUNCTION: fn_17171
UIWindow* UIWindowMgr::HitTestWindows(int x, int y) {
  for (auto entry = this->rendered.rbegin(); entry != this->rendered.rend(); ++entry) {
    UIWindow* hit = (*entry)->HitTest(x, y);

    if (hit && hit->geometry.visible != 0) {
      this->previousHitUid = this->currentHitUid;
      this->currentHitUid = hit->Uid();
      if (this->previousHitUid != this->currentHitUid) {
        hit->OnMouseEnter();

        if (UIWindow* old = this->FindRenderedUid(this->previousHitUid)) {
          old->OnMouseLeave();
        }
      }

      return hit;
    }
  }

  for (auto entry = this->overlays.rbegin(); entry != this->overlays.rend(); ++entry) {
    UIWindow* hit = entry->second->HitTest(x, y);
    if (hit && hit->geometry.visible != 0) {
      return hit;
    }
  }

  this->previousHitUid = this->currentHitUid;
  this->currentHitUid = 0;
  if (this->previousHitUid != 0) {
    if (UIWindow* old = this->FindRenderedUid(this->previousHitUid)) {
      old->OnMouseLeave();
    }
  }

  return nullptr;
}

// OFFSET: 0x00A8B9D0
// FUNCTION: fn_17125
void UIWindowMgr::AddRendered(UIWindow* window) {
  this->rendered.push_back(window);
}

// OFFSET: 0x00AA2C90
// FUNCTION: fn_17219
void UIWindowMgr::Schedule(UIWindow* window) {
  if (window == this->newSelectCharWnd) {
    this->newSelectCharWnd = nullptr;
  }

  if (window == this->selCharForUServerWnd) {
    this->selCharForUServerWnd = nullptr;
  }

  if (window == this->changeNameWnd) {
    this->changeNameWnd = nullptr;
  }

  if (window == this->previousMouseWnd) {
    this->previousMouseWnd = nullptr;
  }

  if (window == this->waitDBSaveWnd) {
    this->waitDBSaveWnd = nullptr;
  }

  this->retired.push_back(window);
}

// OFFSET: 0x00A8C150
// FUNCTION: fn_17129
void UIWindowMgr::ShowWindows189(unsigned char show) {
  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if ((*it)->geometry.id != WID_MERCHANTSHOPTITLE) {
      continue;
    }

    if (show == 1) {
      if (!g_serviceOptions.Get(TT_SHOW_MERCHANT_SHOP_ON_OFF)) {
        (*it)->Show(WINDOW_HIDDEN);
      } else {
        (*it)->Show(WINDOW_VISIBLE);
      }
    } else {
      (*it)->Show(WINDOW_HIDDEN);
    }
  }
}

// OFFSET: 0x00AA8F50
// FUNCTION: fn_17252
void UIWindowMgr::BroadcastMessage21() {
  if (this->changeNameWnd) {
    this->changeNameWnd->SendMsg(nullptr, UM_RIGHTPUSH, 0, 0, 0, 0);
  } else if (this->bookWnd) {
    this->bookWnd->SendMsg(nullptr, UM_RIGHTPUSH, 0, 0, 0, 0);
  } else {
    for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      if ((*it)->IsFrameWnd()) {
        (*it)->SendMsg(nullptr, UM_RIGHTPUSH, 0, 0, 0, 0);
      }
    }
  }
}
