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
