#ifndef RAGNAROK_SOURCE_UI_TEXT_UIROUNDBOXTOOLTIPWND_H
#define RAGNAROK_SOURCE_UI_TEXT_UIROUNDBOXTOOLTIPWND_H

#include "UI/Lists/UIListBox.h"
#include "UI/Window/UIFrameWnd.h"

class UIColoringTextViewer : public UIListBox {
public:
  // INLINED
  ~UIColoringTextViewer() override {
  }
  UIColoringTextViewer();
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  // INLINED
  int Width() const {
    return this->geometry.width;
  }
  // INLINED
  int Height() const {
    return this->geometry.height;
  }

  /* 00D4 */ std::uint32_t color;
  /* 00D8 */ int lineLimit;
  /* 00DC */ std::uint32_t backgroundColor;
};

class UIRoundBoxTooltipWnd : public UIFrameWnd {
public:
  // OFFSET: 0x0099A0C0
  // FUNCTION: fn_51342
  ~UIRoundBoxTooltipWnd() override {
  }

  UIRoundBoxTooltipWnd();
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 00B4 */ UIColoringTextViewer* viewer;
};

#endif
