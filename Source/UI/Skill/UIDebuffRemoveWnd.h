#ifndef RAGNAROK_SOURCE_UI_SKILL_UIDEBUFFREMOVEWND_H
#define RAGNAROK_SOURCE_UI_SKILL_UIDEBUFFREMOVEWND_H

#include "UI/Window/UIFrameWnd.h"

class UIBasicButton;

class UIDebuffRemoveWnd : public UIFrameWnd {
public:
  UIDebuffRemoveWnd();
  ~UIDebuffRemoveWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

protected:
  /* 00B4 */ UIBasicButton* m_button;
};

#endif
