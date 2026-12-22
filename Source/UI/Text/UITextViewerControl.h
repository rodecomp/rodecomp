#ifndef RAGNAROK_SOURCE_UI_TEXT_UITEXTVIEWERCONTROL_H
#define RAGNAROK_SOURCE_UI_TEXT_UITEXTVIEWERCONTROL_H

#include "UI/Window/UIControl.h"

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

class CUIPadding;
class CUIVScrollBar;

class CUITextViewer : public CUIControl {
public:
  ~CUITextViewer() override;
  // OFFSET: 0x009BE300
  // FUNCTION: fn_13947
  CUITextViewer()
      : CUIControl(), textX(0), textY(0), font(0), fontHeight(12), bold(false), textColor(0), shadow(false), shadowColor(0xFFFFFF), outline(false),
        outlineColor(0xFFFFFF), lineSpacing(6), backgroundColor(0xFFFFFF), paddingLeft(3), paddingTop(3), paddingRight(3), paddingBottom(3), scrollBar(nullptr),
        padding(nullptr), lines(), contentHeight(0), childPositions() {
  }
  void OnCreate(int width, int height) override;
  void Resize(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnWheel(int value) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  void SetTextOffset(int x, int y);
  void SetBackgroundColor(std::uint32_t value);
  void SetBold(bool value);
  void SetTextColor(std::uint32_t value);
  void SetFontHeight(int value);
  void SetFont(const std::string& name);
  void SetLineSpacing(int value);
  void SetOutline(bool enabled, std::uint32_t value);
  void SetPadding(int left, int top, int right, int bottom);
  void SetScrollStep(int value);
  void SetScrollBarSize(int width, int height);
  void SetScrollBarButtonImages(const std::string& up, const std::string& down);
  void SetScrollBarThumbImages(const std::string& top, const std::string& middle, const std::string& bottom);
  void SetScrollBarThumbImage(const std::string& name);
  void SetScrollBarBackground(const std::string& name);
  void SetShadow(bool enabled, std::uint32_t value);
  void Clear();
  void AddLine(const std::string& text);
  void AddLineChild(UIWindow* child);
  void Relayout();
  void ScrollTo(int position);

  /* 0080 */ int textX;
  /* 0084 */ int textY;
  /* 0088 */ int font;
  /* 008C */ int fontHeight;
  /* 0090 */ bool bold;
  /* 0094 */ std::uint32_t textColor;
  /* 0098 */ bool shadow;
  /* 009C */ std::uint32_t shadowColor;
  /* 00A0 */ bool outline;
  /* 00A4 */ std::uint32_t outlineColor;
  /* 00A8 */ int lineSpacing;
  /* 00AC */ std::uint32_t backgroundColor;
  /* 00B0 */ int paddingLeft;
  /* 00B4 */ int paddingTop;
  /* 00B8 */ int paddingRight;
  /* 00BC */ int paddingBottom;
  /* 00C0 */ CUIVScrollBar* scrollBar;
  /* 00C4 */ CUIPadding* padding;
  /* 00C8 */ std::vector<std::string> lines;
  /* 00D4 */ int contentHeight;
  /* 00D8 */ std::map<UIWindow*, POINT> childPositions;
};

#endif
