#include "UI/Window/UIEnums.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Render/Textures/Surface.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Items/UIMakeTargetListWnd.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Login/UIChangeNameWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Login/UISelCharForUServerWnd.h"
#include "UI/Login/UIWaitDBSaveWnd.h"
#include "UI/Navigation/UIChooseWarpWnd.h"

#include <algorithm>

// OFFSET: 0x00AA2BF0
// FUNCTION: fn_52376
void UIWindowMgr::BroadcastPageDown() {
  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if ((*it)->IsFrameWnd()) {
      (*it)->SendMsg(nullptr, UM_PAGEDOWNPUSH, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00AA2C40
// FUNCTION: fn_51902
void UIWindowMgr::BroadcastMsg3() {
  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if ((*it)->IsFrameWnd()) {
      (*it)->SendMsg(nullptr, UM_PAGEUPPUSH, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00AA2C90
// FUNCTION: fn_17219
__declspec(noinline) void UIWindowMgr::Schedule(UIWindow* window) {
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

// OFFSET: 0x00AA71E0
// FUNCTION: fn_17235
void UIWindowMgr::DismissTransient() {
  if (this->transientWnd) {
    this->Schedule(this->transientWnd);
    this->transientWnd = nullptr;
  }
}

// OFFSET: 0x00A8F840
// FUNCTION: fn_17145
void UIWindowMgr::DestroyBackgroundSurface() {
  if (this->backgroundSurface) {
    delete this->backgroundSurface;
    this->backgroundSurface = nullptr;
  }
}

// OFFSET: 0x00A8FB80
// FUNCTION: fn_17147
void UIWindowMgr::SubmitActiveDialog() {
  if (this->choose3Wnd) {
    this->choose3Wnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->sayDialogWnd) {
    this->sayDialogWnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->sayDialogOverlayWnd) {
    this->sayDialogOverlayWnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->comboBoxWnd) {
    this->comboBoxWnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->comboBoxIDWnd) {
    this->comboBoxIDWnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->chooseWarpWnd) {
    this->chooseWarpWnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->makeTargetListWnd) {
    this->makeTargetListWnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->hoverWindow) {
    this->hoverWindow->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else {
    for (auto entry = this->rendered.begin(); entry != this->rendered.end(); ++entry) {
      if ((*entry)->IsFrameWnd()) {
        (*entry)->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
      }
    }
  }
}
