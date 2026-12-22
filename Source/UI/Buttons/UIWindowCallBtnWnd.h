#ifndef RAGNAROK_SOURCE_UI_BUTTONS_UIWINDOWCALLBTNWND_H
#define RAGNAROK_SOURCE_UI_BUTTONS_UIWINDOWCALLBTNWND_H

#include "UI/Window/UIFrameWnd.h"

class UIWindowCallBtnWnd : public UIFrameWnd {
public:
  UIWindowCallBtnWnd();
  __declspec(noinline) ~UIWindowCallBtnWnd() override;
  void CreateButton(int width, const char* text, int id);
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
};

#endif
