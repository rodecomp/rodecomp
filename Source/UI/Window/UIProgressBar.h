#ifndef RAGNAROK_SOURCE_UI_WINDOW_UIPROGRESSBAR_H
#define RAGNAROK_SOURCE_UI_WINDOW_UIPROGRESSBAR_H

#include "UI/Window/UIControl.h"

#include <cstddef>
#include <string>

enum ProgressDirection : int {
  PROGRESS_HORIZONTAL = 0,
  PROGRESS_VERTICAL = 1,
};

class CUIProgressBar : public CUIControl {
public:
  void Paint() override;
  void LoadSkin(bool resolveSkin) override;

  void SetImages(const std::string& background, const std::string& bar);

  /* 0080 */ CResPtr<CBitmapRes> background;
  /* 0084 */ CResPtr<CBitmapRes> bar;
  /* 0088 */ std::string backgroundName;
  /* 00A0 */ std::string barName;
  /* 00B8 */ ProgressDirection direction;
  /* 00BC */ int percent;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CUIProgressBar, barName) == 0xA0);
static_assert(offsetof(CUIProgressBar, percent) == 0xBC);
#endif

#endif
