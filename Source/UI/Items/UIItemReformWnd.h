#ifndef RAGNAROK_SOURCE_UI_ITEMS_UIITEMREFORMWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UIITEMREFORMWND_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstdint>
#include <string>
#include <vector>

class UIBasicButton;

class UIItemReformWnd_List : public UIFrameWnd {
public:
  UIItemReformWnd_List();
  ~UIItemReformWnd_List() override;
  void Move(int x, int y) override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  // INLINED
  void OnLBtnDown(int, int) override {}
  // INLINED
  void OnMouseMove(int, int) override {}
  void OnMouseHover(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void OnRBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 00B4 */ unsigned int itemHeight;
  /* 00B8 */ unsigned int visibleCount;
  /* 00BC */ unsigned int selectedIndex;
  /* 00C0 */ unsigned int hoverIndex;
  /* 00C4 */ int scrollPosition;
  /* 00C8 */ UIScrollBar* scrollBar;
  /* 00CC */ std::vector<ITEM_INFO> items;

  unsigned int IndexAt(int y) const;
  void UpdateScrollBar();
};

class UIItemReformWnd_Item : public UIWindow {
public:
  // INLINED
  ~UIItemReformWnd_Item() override {
  }
  // INLINED
  explicit UIItemReformWnd_Item() : UIWindow(0), item(nullptr) {
  }
  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;

  void SetItem(ITEM_INFO* item);

  /* 007C */ ITEM_INFO* item;
};

class UIItemReformWnd_DetailBtn : public UIButton {
public:
  // INLINED
  ~UIItemReformWnd_DetailBtn() override {
  }
  // INLINED
  UIItemReformWnd_DetailBtn() : UIButton() {
  }
  void Paint() override;
  void OnMouseEnter() override;
  void OnMouseLeave() override;
};

class UIItemReformWnd_DetailMsg : public UIWindow {
public:
  // INLINED
  ~UIItemReformWnd_DetailMsg() override {
  }
  // INLINED
  explicit UIItemReformWnd_DetailMsg() : UIWindow(0) {
  }
  void Paint() override;
  void SetText(const std::string& text);
};

class UIItemReformWnd : public UIFrameWnd {
public:
  ~UIItemReformWnd() override;
  UIItemReformWnd();

  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void SelectItem(ITEM_INFO* item);

  /* 00B4 */ UIBasicButton* reformButton;
  /* 00B8 */ UIItemReformWnd_List* list;
  /* 00BC */ UIItemReformWnd_Item* baseIcon;
  /* 00C0 */ UIItemReformWnd_Item* resultIcon;
  /* 00C4 */ std::vector<UIItemReformWnd_Item*> materialIcons;
  /* 00D0 */ UIItemReformWnd_DetailBtn* detailButton;
  /* 00D4 */ UIItemReformWnd_DetailMsg* detailMsg;
  /* 00D8 */ ITEM_INFO reformItem;
  /* 01D0 */ ITEM_INFO* selectedItem;
  /* 01D8 */ ITEM_INFO resultItem;
  /* 02D0 */ std::vector<ITEM_INFO> materials;
  /* 02DC */ std::string information;
  /* 02F4 */ std::string warning;
};

#endif
