#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Browser/WebBrowser.h"
#include "Client/Input/Mouse.h"
#include "Client/Replay/Replay.h"
#include "Contents/Messenger/MessengerMember.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Lists/UIDropDownBox.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Layout/WindowCoordinates.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/CashEmotion/UICashEmotionListWnd.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UISecondCostumeWnd.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Login/UISelCharForUServerWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Shop/UInCash_CallWnd.h"
#include "UI/Skill/UINewSkillListWnd.h"
#include "UI/Text/UITextViewer.h"

// INLINED
static MessengerMember PartyMember(UIMiniPartyWnd* window) {
  return window->m_member;
}

// OFFSET: 0x00A91B70
// FUNCTION: fn_45428
void __stdcall WindowScreenPosition(const UIWindow* window, int& x, int& y) {
  int horizontal = 0;
  int vertical = 0;

  for (const UIWindow* node = window; node; node = node->parent) {
    horizontal = (horizontal + node->geometry.x);
    vertical = (vertical + node->geometry.y);
  }

  x = horizontal;
  y = vertical;
}

// OFFSET: 0x00A91BA0
// FUNCTION: fn_45429
void __stdcall WindowScreenBounds(const UIWindow* window, int& left, int& top, int& right, int& bottom) {
  bottom = 0;
  right = 0;
  top = 0;
  left = 0;

  WindowScreenPosition(window, left, top);
  if (window) {
    right = (window->geometry.width + left);
    bottom = (window->geometry.height + top);
  }
}

// OFFSET: 0x00A90130
// FUNCTION: fn_49567
void UIWindowMgr::DeleteDeferredWindows() {
  for (UIWindow* window : this->deferredDeletion) {
    if (window) {
      delete window;
    }
  }
  this->deferredDeletion.clear();
}

// OFFSET: 0x00AA4730
// FUNCTION: fn_17222
int UIWindowMgr::ProcessMouse() {
  int handled = 0;
  const int x = g_mouse.x;
  const int y = g_mouse.y;

  if (!this->HasModalWindow()) {
    for (auto entry = this->retired.begin(); entry != this->retired.end(); ++entry) {
      UIWindow* window = *entry;
      if (this->replayMessageBoxWnd == window) {
        this->replayMessageBoxWnd = nullptr;
      }
      if (this->inputWindow && (this->inputWindow == window || this->inputWindow->IsDescendantOf(window))) {
        this->inputWindow = nullptr;
      }
      if (this->hoverWindow && (this->hoverWindow == window || this->hoverWindow->IsDescendantOf(window))) {
        this->hoverWindow = nullptr;
      }
      if (this->previousMouseWnd && (this->previousMouseWnd == window || this->previousMouseWnd->IsDescendantOf(window))) {
        this->previousMouseWnd = nullptr;
      }
      this->Destroy(window);
    }
    this->retired.erase(this->retired.begin(), this->retired.end());
  }

  this->DeleteDeferredWindows();

  for (auto account = this->closedMiniPartyIds.begin(); account != this->closedMiniPartyIds.end(); ++account) {
    for (auto entry = this->snapExcluded.begin(); entry != this->snapExcluded.end();) {
      const int accountId = PartyMember(static_cast<UIMiniPartyWnd*>(*entry)).accountId;
      if (*account != accountId) {
        ++entry;
      } else {
        this->Destroy(*entry);
        entry = this->snapExcluded.erase(entry);
      }
    }
  }
  this->closedMiniPartyIds.clear();

  if (g_mouse.buttons[0] == 1 && this->chatWnd) {
    UINewChatWnd* suggestions = this->chatWnd;
    if (suggestions->SuggestionsVisible() == 1) {
      int left;
      int top;
      int right;
      int bottom;
      WindowScreenBounds(suggestions->m_suggestions, left, top, right, bottom);
      bool outside = false;
      if (left > x || right < x || top > y || bottom < y) {
        outside = true;
      }
      bool outsideCompanion = false;
      WindowScreenBounds(this->cashEmotionListWnd, left, top, right, bottom);
      if (left > x || right < x || top > y || bottom < y) {
        outsideCompanion = true;
      }
      if (outside && outsideCompanion) {
        suggestions->ShowSuggestions(0);
        if (suggestions->m_chatEdit) {
          suggestions->m_chatEdit->SetText("");
        }
        suggestions->ToggleInput();
      }
    }
  }

  if (this->inputWindow) {
    handled = 1;
    int left;
    int top;
    WindowScreenPosition(this->inputWindow, left, top);

    if (g_mouse.buttons[0] == 1) {
      UIWindow* root = this->inputWindow->Root();
      if (root && root->IsFrameWnd()) {
        [](UIWindowMgr* manager, UIWindow* window) {
    if (!window || (manager->roMapWnd != nullptr && manager->navigationWnd != window)) {
      return;
    }
    if (
      manager->LookupWindow(WID_NEWMAKECHARWND) || manager->LookupWindow(WID_MAKECHARWND) || manager->LookupWindow(WID_SECONDPASSWORDINPUTWND) ||
      manager->LookupWindow(WID_SECONDPASSWORDEDITWND)
    ) {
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
      [](UIWindowMgr* manager, int id) {
        for (auto entry = manager->rendered.begin(); entry != manager->rendered.end(); ++entry) {
          if ((*entry)->geometry.id == id) {
            UIWindow* value = *entry;
            manager->rendered.erase(entry);
            manager->rendered.push_back(value);
            break;
          }
        }
      }(manager, companion);
    }
    for (auto entry = manager->rendered.begin(); entry != manager->rendered.end(); ++entry) {
      if (*entry == window) {
        manager->rendered.erase(entry);
        manager->rendered.push_back(window);
        break;
      }
    }
  }(this, root);
      }

      this->inputWindow->OnLBtnDown(x - left, y - top);
    }

    if (g_mouse.buttons[0] == 4 && (g_replayAnimationScaling == 0 || g_modeMgr.state == MT_LOGIN)) {
      this->inputWindow->OnLBtnDown(x - left, y - top);
      this->inputWindow->OnLBtnDblClk(x - left, y - top);
    }

    this->inputWindow->ResetCursor(x - left, y - top);
    if (this->previousMouseX == x && this->previousMouseY == y) {
      this->inputWindow->OnMouseHover(x - left, y - top);
    } else {
      this->inputWindow->OnMouseMove(x - left, y - top);
    }

    if (g_mouse.wheel != 0) {
      this->inputWindow->OnWheel(g_mouse.wheel);
    }

    if (g_mouse.buttons[0] == 3) {
      this->inputWindow->OnLBtnUp(x - left, y - top);
    }
  } else {
    UIWindow* window = this->HitTestWindows(x, y);

    if (this->HasModalWindow() && window) {
      UIWindow* modalWindow = this->modalWindows.back();
      if (modalWindow != window && !window->IsDescendantOf(modalWindow)) {
        window = nullptr;
      }
    }

    if (g_mouse.buttons[0] == 1) {
      if (window == nullptr) {
        this->keyboardCommandRootWnd = window;
      } else {
        UIWindow* root = window;
        while (window && root->parent) {
          root = root->parent;
        }
        this->keyboardCommandRootWnd = root;
      }
    }

    if (window) {
      handled = window->IsTransmitMouseInput() ? 2 : 1;
      int left;
      int top;
      WindowScreenPosition(window, left, top);

      if (g_mouse.buttons[0] == 4 && (g_replayAnimationScaling == 0 || g_modeMgr.state == MT_LOGIN)) {
        window->OnLBtnDblClk(x - left, y - top);
      }

      if (g_mouse.buttons[1] == 4) {
        window->OnRBtnDblClk(x - left, y - top);
      }

      if (g_mouse.buttons[0] == 1) {
        UIWindow* root = window->Root();
        if (root && root->IsFrameWnd()) {
          [](UIWindowMgr* manager, UIWindow* window) {
    if (!window || (manager->roMapWnd != nullptr && manager->navigationWnd != window)) {
      return;
    }
    if (
      manager->LookupWindow(WID_NEWMAKECHARWND) || manager->LookupWindow(WID_MAKECHARWND) || manager->LookupWindow(WID_SECONDPASSWORDINPUTWND) ||
      manager->LookupWindow(WID_SECONDPASSWORDEDITWND)
    ) {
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
      [](UIWindowMgr* manager, int id) {
        for (auto entry = manager->rendered.begin(); entry != manager->rendered.end(); ++entry) {
          if ((*entry)->geometry.id == id) {
            UIWindow* value = *entry;
            manager->rendered.erase(entry);
            manager->rendered.push_back(value);
            break;
          }
        }
      }(manager, companion);
    }
    for (auto entry = manager->rendered.begin(); entry != manager->rendered.end(); ++entry) {
      if (*entry == window) {
        manager->rendered.erase(entry);
        manager->rendered.push_back(window);
        break;
      }
    }
  }(this, root);
        }

        CUIDropDownBox* popup = this->dropDownBoxWnd;
        if (popup && window != popup && root != popup && !popup->HasOwnerChild(window)) {
          this->CloseDropDown();
        }

        window->OnLBtnDown(x - left, y - top);
      }

      if (g_mouse.buttons[1] == 1) {
        UIWindow* root = window->Root();
        if (root && root->IsFrameWnd()) {
          [](UIWindowMgr* manager, UIWindow* window) {
    if (!window || (manager->roMapWnd != nullptr && manager->navigationWnd != window)) {
      return;
    }
    if (
      manager->LookupWindow(WID_NEWMAKECHARWND) || manager->LookupWindow(WID_MAKECHARWND) || manager->LookupWindow(WID_SECONDPASSWORDINPUTWND) ||
      manager->LookupWindow(WID_SECONDPASSWORDEDITWND)
    ) {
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
      [](UIWindowMgr* manager, int id) {
        for (auto entry = manager->rendered.begin(); entry != manager->rendered.end(); ++entry) {
          if ((*entry)->geometry.id == id) {
            UIWindow* value = *entry;
            manager->rendered.erase(entry);
            manager->rendered.push_back(value);
            break;
          }
        }
      }(manager, companion);
    }
    for (auto entry = manager->rendered.begin(); entry != manager->rendered.end(); ++entry) {
      if (*entry == window) {
        manager->rendered.erase(entry);
        manager->rendered.push_back(window);
        break;
      }
    }
  }(this, root);
        }

        window->OnRBtnDown(x - left, y - top);
      }

      window->ResetCursor(x - left, y - top);
      if (this->previousMouseX == x && this->previousMouseY == y) {
        window->OnMouseHover(x - left, y - top);
      } else {
        window->OnMouseMove(x - left, y - top);
      }

      if (g_mouse.wheel != 0) {
        window->OnWheel(g_mouse.wheel);
      }

      if (g_mouse.buttons[1] == 3) {
        window->OnRBtnUp(x - left, y - top);
      }

      if (g_mouse.buttons[0] == 3) {
        window->OnLBtnUp(x - left, y - top);
      }
    }

    if (g_mouse.buttons[0] == 1) {
      if (this->comboBoxWnd && (!window || (window != this->comboBoxWnd && !window->IsDescendantOf(this->comboBoxWnd)))) {
        this->CloseWindow(WID_COMBOBOXWND);
      }

      if (this->comboBoxIDWnd) {
        if (window) {
          if (window != this->comboBoxIDWnd && !window->IsDescendantOf(this->comboBoxIDWnd)) {
            this->CloseWindow(WID_COMBOBOXIDWND);
          }
        } else {
          this->CloseWindow(WID_COMBOBOXIDWND);
        }
      }
      if (!window && this->dropDownBoxWnd && this->dropDownBoxWnd->geometry.visible != 0) {
        this->dropDownBoxWnd->Detach();
        this->dropDownBoxWnd->Show(WINDOW_HIDDEN);
      }
    }

    if (this->newSelectCharWnd) {
      this->newSelectCharWnd->Invalidate();
    }
    if (this->equipWnd) {
      this->equipWnd->Invalidate();
    }
    if (this->nCashWnd) {
      this->nCashWnd->Invalidate();
    }
    if (this->otherEquipWnd) {
      this->otherEquipWnd->Invalidate();
    }
    if (this->selCharForUServerWnd) {
      this->selCharForUServerWnd->Invalidate();
    }
    if (this->skillListWnd && g_session.m_simplifiedSkillList == 0) {
      this->skillListWnd->Invalidate();
    }
    if (this->secondCostumeWnd) {
      this->secondCostumeWnd->Invalidate();
    }

    if (window) {
      if (this->previousMouseWnd && window != this->previousMouseWnd) {
        int left = 0;
        int top = 0;
        this->previousMouseWnd->ToScreen(left, top);
        this->previousMouseWnd->OnMouseMove(x - left, y - top);
        this->previousMouseWnd->ResetCursor(x - left, y - top);
      }

      this->previousMouseWnd = window;
    }
  }

  if (this->hoverWindow) {
    this->hoverWindow->Invalidate();
    UIWindow* root = this->hoverWindow->Root();
    if (root && root != this->guildPositionManageWnd) {
      root->Invalidate();
    }
  }

  this->previousMouseX = x;
  this->previousMouseY = y;

  if (this->HasModalWindow()) {
    handled = 1;
  }

  for (auto entry = this->browsers.begin(); entry != this->browsers.end(); entry++) {
    auto* browser = entry->second;
    if (browser && browser->cursorState != 0) {
      handled = 1;
      break;
    }
  }

  for (auto entry = this->rendered.rbegin(); entry != this->rendered.rend(); ++entry) {
    (*entry)->OnMouseCheck(x, y);
  }

  return handled;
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
