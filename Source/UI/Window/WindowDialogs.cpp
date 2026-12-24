#include "Client/Application/ApplicationWindow.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Dialogs/UIMessageBoxAutoreturn.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Shortcuts/UIShortCutWnd.h"

// OFFSET: 0x00A90950
// FUNCTION: fn_17154
bool UIWindowMgr::ProcessDialogKey(int, int key) {
  if (g_session.quitBlocked == 0 || g_session.quitAllowed != 0) {
    return false;
  }

  if (!this->shortCutWnd) {
    return false;
  }

  switch (key) {
  case KEYDOWN_Q:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 1, 0, 0);
    return false;
  case KEYDOWN_W:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 1, 0, 0);
    return false;
  case KEYDOWN_E:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 1, 0, 0);
    return false;
  case KEYDOWN_R:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 1, 0, 0);
    return false;
  case KEYDOWN_T:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 1, 0, 0);
    return false;
  case KEYDOWN_Y:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 1, 0, 0);
    return false;
  case KEYDOWN_U:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 1, 0, 0);
    return false;
  case KEYDOWN_I:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 1, 0, 0);
    return false;
  case KEYDOWN_O:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 1, 0, 0);
    return false;
  case KEYDOWN_A:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 2, 0, 0);
    return false;
  case KEYDOWN_S:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 2, 0, 0);
    return false;
  case KEYDOWN_D:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 2, 0, 0);
    return false;
  case KEYDOWN_F:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 2, 0, 0);
    return false;
  case KEYDOWN_G:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 2, 0, 0);
    return false;
  case KEYDOWN_H:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 2, 0, 0);
    return false;
  case KEYDOWN_J:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 2, 0, 0);
    return false;
  case KEYDOWN_K:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 2, 0, 0);
    return false;
  case KEYDOWN_L:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 2, 0, 0);
    return false;
  case KEYDOWN_Z:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 0, 0, 0);
    return false;
  case KEYDOWN_X:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 0, 0, 0);
    return false;
  case KEYDOWN_C:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 0, 0, 0);
    return false;
  case KEYDOWN_V:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 0, 0, 0);
    return false;
  case KEYDOWN_B:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 0, 0, 0);
    return false;
  case KEYDOWN_N:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 0, 0, 0);
    return false;
  case KEYDOWN_M:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 0, 0, 0);
    return false;
  case KEYDOWN_COMMA:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 0, 0, 0);
    return false;
  case KEYDOWN_PERIOD:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 0, 0, 0);
    return false;
  default:
    return false;
  }
}

// OFFSET: 0x00A91450
// FUNCTION: fn_17160
__declspec(noinline) UIWindow* UIWindowMgr::Top() const {
  return this->modalWindows.empty() ? nullptr : this->modalWindows.back();
}

// OFFSET: 0x00A90D50
// FUNCTION: fn_52160
bool UIWindowMgr::ProcessDialogCharacter(int character, int) {
  if (g_session.quitBlocked == 0 || g_session.quitAllowed != 0) {
    return false;
  }

  if (!this->shortCutWnd) {
    return false;
  }

  switch (character) {
  case 'Q':
  case 'q':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 1, 0, 0);
    return false;
  case 'W':
  case 'w':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 1, 0, 0);
    return false;
  case 'E':
  case 'e':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 1, 0, 0);
    return false;
  case 'R':
  case 'r':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 1, 0, 0);
    return false;
  case 'T':
  case 't':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 1, 0, 0);
    return false;
  case 'Y':
  case 'y':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 1, 0, 0);
    return false;
  case 'U':
  case 'u':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 1, 0, 0);
    return false;
  case 'I':
  case 'i':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 1, 0, 0);
    return false;
  case 'O':
  case 'o':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 1, 0, 0);
    return false;
  case 'A':
  case 'a':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 2, 0, 0);
    return false;
  case 'S':
  case 's':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 2, 0, 0);
    return false;
  case 'D':
  case 'd':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 2, 0, 0);
    return false;
  case 'F':
  case 'f':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 2, 0, 0);
    return false;
  case 'G':
  case 'g':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 2, 0, 0);
    return false;
  case 'H':
  case 'h':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 2, 0, 0);
    return false;
  case 'J':
  case 'j':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 2, 0, 0);
    return false;
  case 'K':
  case 'k':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 2, 0, 0);
    return false;
  case 'L':
  case 'l':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 2, 0, 0);
    return false;
  case 'Z':
  case 'z':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 0, 0, 0);
    return false;
  case 'X':
  case 'x':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 0, 0, 0);
    return false;
  case 'C':
  case 'c':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 0, 0, 0);
    return false;
  case 'V':
  case 'v':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 0, 0, 0);
    return false;
  case 'B':
  case 'b':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 0, 0, 0);
    return false;
  case 'N':
  case 'n':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 0, 0, 0);
    return false;
  case 'M':
  case 'm':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 0, 0, 0);
    return false;
  case ',':
  case '<':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 0, 0, 0);
    return false;
  case '.':
  case '>':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 0, 0, 0);
    return false;
  default:
    return false;
  }
}

// OFFSET: 0x00A91120
// FUNCTION: fn_17155
void UIWindowMgr::RestoreInput() {
  for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    UIWindow* window = *it;
    if (window->geometry.visible == 0) {
      continue;
    }

    for (std::list<UIWindow*>::iterator childIt = window->m_children.begin(); childIt != window->m_children.end(); ++childIt) {
      UIWindow* child = *childIt;
      if (!child->IsEditable() || child->geometry.x <= 0 || child->geometry.y <= 0) {
        continue;
      }

      if (this->hoverWindow) {
        this->hoverWindow->OnFinishEdit(child == nullptr ? false : child->GetEditWindow() == this->hoverWindow);
      }

      this->hoverWindow = child->GetEditWindow();

      if (this->hoverWindow) {
        this->hoverWindow->OnBeginEdit();
      }

      return;
    }
  }
}

// INLINED
static __forceinline int WaitModal(UIWindowMgr* manager) {
  if (g_modalImmediate == 0) {
    CMode* pump = g_modeMgr.currentMode;

    do {
      if (manager->modalCloseResponse != 0) {
        if (UIWindow* active = manager->Top()) {
          active->Show(WINDOW_HIDDEN);
          manager->Schedule(active);
          manager->modalWindows.pop_back();
        }

        const int response = manager->modalCloseResponse;

        if (manager->modalWindows.empty()) {
          manager->modalCloseResponse = 0;
        }

        return response;
      }

      if (manager->modalResponse != 0) {
        if (UIWindow* active = manager->Top()) {
          active->Show(WINDOW_HIDDEN);
          manager->Schedule(active);
          manager->modalWindows.pop_back();
        }

        const int response = manager->modalResponse;
        manager->modalResponse = 0;
        return response;
      }

      if (pump) {
        pump->Update();
        pump = g_modeMgr.currentMode;
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        manager->modalCloseResponse = 0;
        manager->modalResponse = 0;

        while (!manager->modalWindows.empty()) {
          manager->Schedule(manager->modalWindows.back());
          manager->modalWindows.pop_back();
        }

        break;
      }
    } while (g_modalImmediate == 0);
  }

  return ID_OK;
}

// OFFSET: 0x00A8F930
// FUNCTION: fn_49184
int UIWindowMgr::DoModal(UIWindow* window) {
  if (!window) {
    return ID_CANCEL;
  }

  this->modalResponse = 0;
  this->modalWindows.emplace_back(window);
  const int response = WaitModal(this);
  return response;
}

// OFFSET: 0x00A901E0
// FUNCTION: fn_17153
int UIWindowMgr::Confirm(
  const char* text, int type, int defaultAccept, int replace, int timeout, const char* caption, int width, int height, unsigned char protect
) {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  if (gameMode && static_cast<CGameMode*>(gameMode)->isInitializing == 1) {
    return ID_CANCEL;
  }

  if (UIWindow* active = this->modalWindows.empty() ? nullptr : this->modalWindows.back()) {
    if (active->SendMsg(nullptr, UM_IS_MESSAGE_PROTECTED, 0, 0, 0, 0) == 0 && replace) {
      active->SendMsg(nullptr, UM_CHANGEMSG, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
    }

    return ID_CANCEL;
  }

  auto* box = new UIMessageBox();
  this->replayMessageBoxWnd = box;
  box->Configure(text, type, defaultAccept, timeout, caption, width, height, 1, nullptr);

  if (protect == 1) {
    box->SendMsg(nullptr, UM_SET_MESSAGE_PROTECTED, 1, 0, 0, 0);
  }

  this->rendered.insert(this->rendered.end(), box);

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }

  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }

  this->hoverWindow = nullptr;

  int response;
  if (box == nullptr) {
    response = ID_CANCEL;
  } else {
    this->modalResponse = 0;
    this->modalWindows.push_back(box);
    for (;;) {
      if (g_modalImmediate != 0) {
        response = ID_OK;
        break;
      }

      if (this->modalCloseResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalCloseResponse;

        if (this->modalWindows.empty()) {
          this->modalCloseResponse = 0;
        }

        break;
      }

      if (this->modalResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalResponse;
        this->modalResponse = 0;
        break;
      }

      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->Update();
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        this->modalCloseResponse = 0;
        this->modalResponse = 0;

        while (!this->modalWindows.empty()) {
          this->Schedule(this->modalWindows.back());
          this->modalWindows.pop_back();
        }

        response = ID_OK;
        break;
      }
    }
  }

  this->RestoreInput();
  return response;
}

// OFFSET: 0x00A905D0
// FUNCTION: fn_48560
int UIWindowMgr::ConfirmAutoreturn(const char* text, int timeout, bool hide) {
  if (!this->modalWindows.empty() && this->modalWindows.back()) {
    return ID_CANCEL;
  }

  auto* box = new UIMessageBoxAutoreturn();
  this->replayMessageBoxWnd = box;
  box->Configure(text, timeout);

  if (hide) {
    box->Show(WINDOW_HIDDEN);
  }

  this->rendered.insert(this->rendered.end(), box);

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }
  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }
  this->hoverWindow = nullptr;

  int response;
  if (box == nullptr) {
    response = ID_CANCEL;
  } else {
    this->modalResponse = 0;
    this->modalWindows.emplace_back(box);
    for (;;) {
      if (g_modalImmediate != 0) {
        response = ID_OK;
        break;
      }

      if (this->modalCloseResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalCloseResponse;

        if (this->modalWindows.empty()) {
          this->modalCloseResponse = 0;
        }

        break;
      }

      if (this->modalResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalResponse;
        this->modalResponse = 0;
        break;
      }

      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->Update();
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        this->modalCloseResponse = 0;
        this->modalResponse = 0;

        while (!this->modalWindows.empty()) {
          this->Schedule(this->modalWindows.back());
          this->modalWindows.pop_back();
        }

        response = ID_OK;
        break;
      }
    }
  }

  this->RestoreInput();
  return response;
}

// OFFSET: 0x00AA20F0
// FUNCTION: fn_17211
void UIWindowMgr::AddMessageBox(
  const char* text, int type, int defaultAccept, int, int timeout, const char* caption, int width, int height, const char* icon, bool track
) {
  if (this->messageBoxes.size() > 5) {
    MessageBoxA(hWnd, "Max MessageBox Count", "ERROR", 0);
    return;
  }

  auto* box = new UIMessageBox();
  box->Configure(text, type, defaultAccept, timeout, caption, width, height, 0, icon);
  this->rendered.push_back(box);

  if (track) {
    this->messageBoxes.push_back(box);
  }

  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }

  this->hoverWindow = nullptr;
}

// OFFSET: 0x00AA2230
// FUNCTION: fn_17212
int UIWindowMgr::RunModal(UIWindow* window) {
  if (!window) {
    return ID_CANCEL;
  }

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }

  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }

  this->hoverWindow = nullptr;
  this->modalResponse = 0;
  this->modalWindows.push_back(window);

  const int response = WaitModal(this);
  this->RestoreInput();
  return response;
}
