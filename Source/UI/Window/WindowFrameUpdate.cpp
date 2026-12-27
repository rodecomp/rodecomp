#include "Client/Browser/WebBrowser.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"

// OFFSET: 0x00AA26C0
// FUNCTION: fn_17215
void UIWindowMgr::UpdateFrameWindows() {
  for (auto window = this->rendered.begin(); window != this->rendered.end(); ++window) {
    (*window)->OnProcess();
  }

  PollBrowserWindows(this->browsers);

  for (auto window = this->overlays.begin(); window != this->overlays.end(); ++window) {
    window->second->OnProcess();
  }
}

// OFFSET: 0x00A91B30
// FUNCTION: fn_17168
UIWindow* UIWindowMgr::FindRenderedUid(std::uint32_t uid) {
  for (UIWindow* window : this->rendered) {
    if (uid == window->m_uid) {
      return window;
    }
    if (UIWindow* found = window->FindUid(uid)) {
      return found;
    }
  }

  return nullptr;
}

