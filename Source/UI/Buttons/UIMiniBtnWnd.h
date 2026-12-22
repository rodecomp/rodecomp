#ifndef RAGNAROK_SOURCE_UI_BUTTONS_UIMINIBTNWND_H
#define RAGNAROK_SOURCE_UI_BUTTONS_UIMINIBTNWND_H

#include "UI/Window/UIFrameWnd.h"

#include <string>

class UIMiniBtnWnd : public UIFrameWnd {
public:
  UIMiniBtnWnd();
  ~UIMiniBtnWnd() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void SetImages(const char* activeImage, const char* inactiveImage);
  void Toggle();

  /* 00B4 */ std::string m_activeImage;
  /* 00CC */ std::string m_inactiveImage;
  /* 00E4 */ int m_windowId;
};

#endif
