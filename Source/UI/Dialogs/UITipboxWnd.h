#ifndef RAGNAROK_SOURCE_UI_DIALOGS_UITIPBOXWND_H
#define RAGNAROK_SOURCE_UI_DIALOGS_UITIPBOXWND_H

#include "UI/Window/UIFrameWnd.h"

#include <cstdint>
#include <string>
#include <vector>

class UIStaticText;
class UIEditCtrl;
class UIListBoxID;
class UITagTextViewer;
class UIBitmapButton;

struct TipBoxAnimation {
  /* 0000 */ std::uint32_t moveStart;
  /* 0004 */ std::uint32_t blinkStart;
  /* 0008 */ int kind;
  /* 000C */ int blink;
  /* 0010 */ float x;
  /* 0014 */ float y;
  /* 0018 */ int fromX;
  /* 001C */ int fromY;
  /* 0020 */ int toX;
  /* 0024 */ int toY;
  /* 0028 */ float duration;
  /* 002C */ bool visible;
};

struct TipBoxDot {
  /* 0000 */ float x;
  /* 0004 */ float y;
  /* 0008 */ bool visible;
};

class UITipboxWnd : public UIFrameWnd {
public:
  UITipboxWnd();
  ~UITipboxWnd() override;
  void SaveStartupPreference() const;
  void AdvanceDots();
  void ShowTip(int id);
  bool IsSearchResultsVisible() const;
  __declspec(noinline) void TrimAt(std::string& text, const char* marker);
  void ProcessAnimations();
  void UpdateAnimations();
  void UpdateBlinkingAnimations();
  void UpdateMovingAnimations();
  void UpdatePageText();
  bool BuildAnimations();
  void PaintAnimations();
  void Search(std::string& keyword);
  void RefreshTip();
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;

  /* 00B4 */ UIEditCtrl* searchEdit;
  /* 00B8 */ UIListBoxID* searchResults;
  /* 00BC */ UITagTextViewer* tipViewer;
  /* 00C0 */ UIStaticText* m_titleTexts[2];
  /* 00C8 */ UIStaticText* m_pageText;
  /* 00CC */ UIStaticText* m_pageTotalText;
  /* 00D0 */ UIBitmapButton* previousButton;
  /* 00D4 */ UIBitmapButton* nextButton;
  /* 00D8 */ UIBitmapButton* tagButton;
  /* 00DC */ std::vector<TipBoxAnimation> m_animations;
  /* 00E8 */ std::vector<TipBoxDot> m_dots;
  /* 00F4 */ std::uint32_t m_buildTime;
  /* 00F8 */ std::uint32_t m_frameTime;
  /* 00FC */ bool refreshPending;
  /* 0100 */ int showAtStartup;

private:
  enum class PageButton { Previous, Next };
  void SetPageButtonEnabled(PageButton pageButton, int enabled);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(TipBoxAnimation) == 0x30);
static_assert(sizeof(TipBoxDot) == 0xC);
#endif

#endif
