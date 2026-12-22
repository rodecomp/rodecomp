#ifndef RAGNAROK_SOURCE_UI_BUTTONS_UISTATICITEM_H
#define RAGNAROK_SOURCE_UI_BUTTONS_UISTATICITEM_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Window/UIWindow.h"

#include "UI/Window/WindowManagerWindows.h"

class UIStaticItem : public UIWindow {
public:
  UIStaticItem();
  ~UIStaticItem() override;
  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void Configure(const ITEM_INFO& item);
  void Configure(int itemId, bool identified);
  void SetItem(int itemId, bool identified);

protected:
  /* 0080 */ ITEM_INFO m_item;
};

class UIStaticItem_Illust : public UIStaticItem {
public:
  UIStaticItem_Illust();
  ~UIStaticItem_Illust() override;
  void Configure(const ITEM_INFO& item);
  void Paint() override;
  void OnMouseHover(int x, int y) override;
};

#endif
