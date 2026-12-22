#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UINAVIGATIONHELPWND_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UINAVIGATIONHELPWND_H

#include "UI/Window/UIFrameWnd.h"

class UITextViewer;

class UINavigationHelpWnd : public UIFrameWnd {
public:
  UINavigationHelpWnd();
  ~UINavigationHelpWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

protected:
  /* 00B4 */ UITextViewer* m_viewer;
  /* 00B8 */ int helpState;
};

#endif
