#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UILISTBOXNAVI_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UILISTBOXNAVI_H

#include "UI/Lists/UIListBox.h"

class UIListBoxNavi : public UIListBox {
public:
  ~UIListBoxNavi() override;
  UIListBoxNavi();
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void AddLine(const char* text) override;
  void Clear() override;
  /* 00D4 */ std::uint32_t markedLineColor;
  /* 00D8 */ std::vector<int> lineMarks;
  /* 00E4 */ int lineOffset;

  void SetMarkedLineColor(std::uint32_t color);
  void SetLineMark(int line, std::uint32_t mark);
  void ClearLineMarks();
  void SetLineOffset(int offset);
  int LineOffset();
};

#endif
