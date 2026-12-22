#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UILISTBOXNAVI_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UILISTBOXNAVI_H

#include "UI/Lists/UIListBox.h"

#include <cstdint>
#include <vector>

class UIListBoxNavi : public UIListBox {
public:
  ~UIListBoxNavi() override;
  UIListBoxNavi();
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void AddLine(const char* text) override;
  void Clear() override;
  /* 00D4 */ std::uint32_t defaultLineColor;
  /* 00D8 */ std::vector<std::uint32_t> lineColors;
  /* 00E4 */ int lineOffset;

  void SetDefaultLineColor(std::uint32_t color);
  void SetLineColor(int line, std::uint32_t color);
  void ResetLineColors();
  void SetLineOffset(int offset);
  int LineOffset();
};

#endif
