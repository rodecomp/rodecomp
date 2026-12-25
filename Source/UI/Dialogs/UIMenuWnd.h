#ifndef RAGNAROK_SOURCE_UI_DIALOGS_UIMENUWND_H
#define RAGNAROK_SOURCE_UI_DIALOGS_UIMENUWND_H

#include "UI/Window/UIFrameWnd.h"

#include <cstdint>
#include <string>
#include <vector>

class UIMenuWnd : public UIFrameWnd {
public:
  UIMenuWnd();
  ~UIMenuWnd() override;
  /* 00B4 */ int m_menuId;
  /* 00B8 */ int m_selected;
  /* 00BC */ int m_itemHeight;
  /* 00C0 */ std::vector<std::string> m_items;
  /* 00CC */ std::uint32_t m_targetWindowId;
  /* 00D0 */ std::vector<unsigned long> m_colors;
  /* 00DC */ unsigned char m_ignoreRelease;

  void Move(int x, int y) override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnMouseMove(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  void AddItem(const char* text, const unsigned long& color);
  int ItemAt(int x, int y);
  int IsSeparator(int index);
  int CountSeparators(int index);
};

extern const char* g_menuSeparator;

#endif
