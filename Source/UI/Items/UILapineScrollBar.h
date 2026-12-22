#ifndef RAGNAROK_SOURCE_UI_ITEMS_UILAPINESCROLLBAR_H
#define RAGNAROK_SOURCE_UI_ITEMS_UILAPINESCROLLBAR_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Items/UIIngredientInfoWnd.h"
#include "UI/Lists/UIScrollWnd.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

class UIBitmapButton;
class UILapineUpgradeBox_IngredientInfoWnd;
class UILapineBoxWnd;

class UILapineScrollBar : public UIScrollBar {
public:
  UILapineScrollBar();
  void Paint() override;
};

class UILapineUpgradeBox_IngredientListWnd : public UIScrollWnd {
public:
  // OFFSET: 0x00602F00
  // FUNCTION: fn_46541
  UILapineUpgradeBox_IngredientListWnd(int width, int height)
      : UIScrollWnd(width, height, 0), minRefine(0), maxRefine(20) {
    this->Create(width, height);
  }
  ~UILapineUpgradeBox_IngredientListWnd() override;
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnWheel(int argument) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void Create(int width, int height);
  UILapineUpgradeBox_IngredientInfoWnd* FindSelected();
  bool AddIngredient(std::uint32_t identity);
  bool CanUseIngredient(std::uint32_t identity);

  /* 00B0 */ std::vector<ITEM_INFO> materials;
  /* 00BC */ std::vector<UILapineUpgradeBox_IngredientInfoWnd*> items;
  /* 00C8 */ int minOptionCount;
  /* 00CC */ int minRefine;
  /* 00D0 */ int maxRefine;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UIScrollWnd, scrollBar) == 0x90);
static_assert(offsetof(UIScrollWnd, wheelScroll) == 0xA5);
static_assert(offsetof(UILapineUpgradeBox_IngredientListWnd, materials) == 0xB0);
static_assert(offsetof(UILapineUpgradeBox_IngredientListWnd, items) == 0xBC);
static_assert(offsetof(UILapineUpgradeBox_IngredientListWnd, maxRefine) == 0xD0);
#endif

class UILapineBox_IngredientListWnd : public UIScrollWnd {
  friend class UILapineBoxWnd;

public:
  UILapineBox_IngredientListWnd(int width, int height);
  ~UILapineBox_IngredientListWnd() override;
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void OnCreate(int width, int height) override;
  void OnWheel(int argument) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  unsigned char AddIngredient(std::uint32_t id);
  void Create(int width, int height);
  UIIngredientInfoWnd* FindSelected();
  bool TransferIngredient(std::uint32_t id, int quantity);
  bool CanUseIngredient(std::uint32_t identity);

  /* 00B0 */ std::vector<ITEM_INFO> materials;
  /* 00BC */ std::vector<UIIngredientInfoWnd*> items;
  /* 00C8 */ int minRefine;
  /* 00CC */ int maxRefine;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UILapineBox_IngredientListWnd, materials) == 0xB0);
static_assert(offsetof(UILapineBox_IngredientListWnd, items) == 0xBC);
static_assert(offsetof(UILapineBox_IngredientListWnd, minRefine) == 0xC8);
static_assert(offsetof(UILapineBox_IngredientListWnd, maxRefine) == 0xCC);
#endif

class UILapineBoxWnd : public UIFrameWnd {
  friend class UILapineBox_IngredientListWnd;

public:
  UILapineBoxWnd();
  ~UILapineBoxWnd() override;
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void OnMouseHover(int x, int y) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  bool AddIngredient(std::uint32_t id, int quantity);
  void OnLBtnDblClk(int x, int y) override;
  void OnLBtnDown(int x, int y) override;
  void NotifyWindow(int unused, int alsoUnused);
  void OnRBtnDown(int x, int y) override;
  void SetIngredient(int id);
  void AddMaterial(int id, int quantity);
  __declspec(noinline) ITEM_INFO ReadMaterial(int x, int y);
  __declspec(noinline) std::pair<int, int> MaterialPosition(int index);
  void SetWaiting(unsigned char waiting);
  // INLINED

  /* 00B4 */ UIBitmapButton* cancelButton;
  /* 00B8 */ UIBitmapButton* makeButton;
  /* 00BC */ UIBitmapButton* moveButton;
  /* 00C0 */ UILapineBox_IngredientListWnd* ingredientList;
  /* 00C4 */ int ingredientId;
  /* 00C8 */ std::string title;
  /* 00E0 */ std::vector<ITEM_INFO> items;
  /* 00EC */ int maxItems;
  /* 00F0 */ std::string description;
  /* 0108 */ std::string notice;
  /* 0120 */ std::uint32_t noticeTick;
  /* 0124 */ std::uint32_t noticeDuration;
  /* 0128 */ unsigned char waiting;
};

#endif
