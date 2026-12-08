#ifndef RAGNAROK_SOURCE_UI_ITEMS_UIITEMBASEWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UIITEMBASEWND_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstddef>
#include <list>

class UIResizer;
class UIScrollBar;
class UIBitmapButton;

class UIItemBaseWnd : public UIFrameWnd {
public:
  UIItemBaseWnd();
  // OFFSET: 0x0096F6C0
  // FUNCTION: fn_13234
  ~UIItemBaseWnd() override {}
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnWheel(int value) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  int GetItemIndexAt(int x, int y);
  __declspec(noinline) ITEM_INFO GetItemByIndex(int index);
  ITEM_INFO GetItemAt(int x, int y);
  void UpdateScrollBar();

  /* 00B4 */ int showQuantity;
  /* 00B8 */ int alternateButtonBar;
  /* 00BC */ UIResizer* resizer;
  /* 00C0 */ UIScrollBar* scrollBar;
  /* 00C4 */ UIBitmapButton* buttons[5];
  /* 00D8 */ int scroll;
  /* 00DC */ int visibleRows;
  /* 00E0 */ int columns;
  /* 00E4 */ int scrollOverflow;
  /* 00E8 */ std::list<ITEM_INFO> items;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UIItemBaseWnd, scroll) == 0xD8);
static_assert(offsetof(UIItemBaseWnd, items) == 0xE8);
static_assert(sizeof(UIItemBaseWnd) == 0xF0);
#endif

#endif
