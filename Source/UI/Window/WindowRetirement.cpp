#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Items/UIMakeTargetListWnd.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Navigation/UIChooseWarpWnd.h"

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
void UIWindowMgr::BroadcastPageUp() {
  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if ((*it)->IsFrameWnd()) {
      (*it)->SendMsg(nullptr, UM_PAGEUPPUSH, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00AA71E0
// FUNCTION: fn_17235
void UIWindowMgr::DiscardDraggedPartyMember() {
  if (this->draggedPartyMemberWnd) {
    this->RetireWindow(this->draggedPartyMemberWnd);
    this->draggedPartyMemberWnd = nullptr;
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
void UIWindowMgr::SendDownPush() {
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
  } else if (this->focusWindow) {
    this->focusWindow->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else {
    for (auto entry = this->rendered.begin(); entry != this->rendered.end(); ++entry) {
      if ((*entry)->IsFrameWnd()) {
        (*entry)->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
      }
    }
  }
}
