#ifndef RAGNAROK_SOURCE_UI_ITEMS_UIILLUSTWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UIILLUSTWND_H

#include "UI/Window/UIFrameWnd.h"

#include <string>

enum IllustrationWindowInfo : int {
  ILLUSTRATION_INFO_ENABLE_TITLE = -2,
  ILLUSTRATION_INFO_HIDE_CHROME = 5,
};

class UIIllustWnd : public UIFrameWnd {
public:
  UIIllustWnd();
  ~UIIllustWnd() override;
  bool CanHitTest() override;
  void OnCreate(int width, int height) override;
  void OnDestroy() override;
  void Paint() override;
  void OnMouseMove(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  /* 00B4 */ int m_titled;
  /* 00B8 */ int m_closable;
  /* 00BC */ std::string m_bitmapName;
};

class UIMultiIllustWnd : public UIFrameWnd {
public:
  UIMultiIllustWnd();
  ~UIMultiIllustWnd() override;
  bool CanHitTest() override;
  void OnCreate(int width, int height) override;
  void OnDestroy() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  /* 00B4 */ int m_titled;
  /* 00B8 */ int m_closable;
  /* 00BC */ std::string m_bitmapName;
  /* 00D4 */ int m_state;
};

#endif
