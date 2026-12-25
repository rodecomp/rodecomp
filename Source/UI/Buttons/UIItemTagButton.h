#ifndef RAGNAROK_SOURCE_UI_BUTTONS_UIITEMTAGBUTTON_H
#define RAGNAROK_SOURCE_UI_BUTTONS_UIITEMTAGBUTTON_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Buttons/UITextButton.h"

#include <cstddef>

class UIItemTagButton : public UITextButton {
  friend class UIItemTagCtrl;
  friend class UIWindow;

public:
  // INLINED
  ~UIItemTagButton() override {
  }
  UIItemTagButton();

  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseHover(int x, int y) override;

  /* 00F8 */ ITEM_INFO item;
  /* 01F0 */ int column;
  /* 01F4 */ int line;
  /* 01F8 */ int tipId;
  /* 01FC */ int textY;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UIItemTagButton, item) == 0xF8);
static_assert(offsetof(UIItemTagButton, column) == 0x1F0);
static_assert(offsetof(UIItemTagButton, line) == 0x1F4);
#endif

#endif
