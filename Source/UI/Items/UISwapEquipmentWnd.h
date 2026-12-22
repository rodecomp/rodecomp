#ifndef RAGNAROK_SOURCE_UI_ITEMS_UISWAPEQUIPMENTWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UISWAPEQUIPMENTWND_H

#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstdint>

struct ITEM_INFO;

enum SwapEquipmentButtonId : int {
  SWAPEQUIP_BUTTON_SWAP = 508,
};

enum SwapEquipmentSlot : int {
  SWAPEQUIP_SLOT_HEAD_TOP = 0,
  SWAPEQUIP_SLOT_WEAPON = 2,
  SWAPEQUIP_SLOT_HEAD_MID = 8,
  SWAPEQUIP_SLOT_HEAD_LOW = 9,
};


class UISwapBitmapButton : public UIBitmapButton {
public:
  using UIBitmapButton::UIBitmapButton;
  void Paint() override;
  bool UpdateBitmaps();

  /* 0120 */ std::uint32_t m_textColor;
};

class UISwapEquipmentWnd : public UIFrameWnd {
  friend class UIEquipWnd;

public:
  UISwapEquipmentWnd();
  ~UISwapEquipmentWnd() override;
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  ITEM_INFO ItemAtPoint(int x, int y);
  __declspec(noinline) ITEM_INFO GetSlotItem(int slot);
  int SlotAtPoint(int x, int y);
  int SlotFlagAtPoint(int x, int y);
  void SetSlotValue(int index, int value);
  void SetSpriteNames(std::string* actNames, std::string* sprNames, bool* robeOnTop);
  void DrawCharacter();
  void GetLayerOrder(int* order);
  void DrawSlotIcon(int x, int y, const char* id, unsigned char identified);
  void DrawEquipmentSlots();

protected:
  /* 00B4 */ std::uint32_t padding_00B4;
  /* 00B8 */ UISwapBitmapButton* m_swapButton;
  /* 00BC */ int equipmentPage;
  /* 00C0 */ std::uint32_t previewTick;
  /* 00C4 */ int topAccessory;
  /* 00C8 */ int midAccessory;
  /* 00CC */ int bottomAccessory;
  /* 00D0 */ int weaponView;
  /* 00D4 */ int hoverSlot;
  /* 00D8 */ int hoverSecondarySlot;
  /* 00DC */ int hoverTertiarySlot;
};

#endif
