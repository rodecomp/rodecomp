#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UISHOWWARPWND_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UISHOWWARPWND_H

#include "UI/Window/UIFrameWnd.h"

class UIListBox;

class UIShowWarpWnd : public UIFrameWnd {
public:
  UIShowWarpWnd();
  ~UIShowWarpWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 00B4 */ UIListBox* m_list;
};

#endif
