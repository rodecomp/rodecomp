#ifndef RAGNAROK_SOURCE_UI_ITEMS_UIEQUIPWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UIEQUIPWND_H

#include "UI/Window/UIFrameWnd.h"

struct EquipWndInfo;
struct ITEM_INFO;
class UITabControl;
class UIListBoxTitle;
class UIBitmapButton;
class UICheckBox;
class UIRadioBtn;

class UISwapEquipmentWnd;
class UIScrollBar;

class UIEquipWnd : public UIFrameWnd {
public:
  UIEquipWnd();
  ~UIEquipWnd() override;
  const char* OptionOffTooltip();
  const char* CartTooltip();
  bool IsCartHidden() const;
  bool IsOptionOffButtonHidden() const;
  int DamageSkinSlotAt(int x, int y) const;
  bool NeedsFrameRefresh() override;
  void Move(int x, int y) override;
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void StoreInfo() override;
  void Paint() override;
  void OnCreate(int width, int height) override;
  /* 00B4 */ int m_viewOther;
  /* 00B8 */ int m_highlight[3];
  /* 00C4 */ int m_restoreHeight;
  /* 00C8 */ EquipWndInfo* m_placement;
  /* 00CC */ UIBitmapButton* m_optionOffButton;
  /* 00D0 */ UIBitmapButton* m_cartButton;
  /* 00D4 */ std::uint32_t m_updateTick;
  /* 00D8 */ int contentOffset;
  /* 00DC */ UICheckBox* allowViewCheck;
  /* 00E0 */ UICheckBox* swapModeCheck;
  /* 00E4 */ unsigned char padding_00E4[0x08];
  /* 00EC */ UITabControl* m_tabs;
  /* 00F0 */ int m_page;
  /* 00F4 */ int m_contentTop;
  /* 00F8 */ int displayJob;
  /* 00FC */ int displaySex;
  /* 0100 */ int displayHead;
  /* 0104 */ int lowerHeadgear;
  /* 0108 */ int upperHeadgear;
  /* 010C */ int middleHeadgear;
  /* 0110 */ int bodyPalette;
  /* 0114 */ int headPalette;
  /* 0118 */ int robeId;
  /* 011C */ int costumeJob;
  /* 0120 */ UIListBoxTitle* m_titleList;
  /* 0124 */ UISwapEquipmentWnd* swapWindow;
  /* 0128 */ int swapState;
  /* 012C */ UIBitmapButton* swapButton;
  /* 0130 */ UIBitmapButton* unequipButton;
  /* 0134 */ UIScrollBar* m_scrollBar;
  /* 0138 */ UIBitmapButton* damageSkinButtons[2];
  /* 0140 */ UIRadioBtn* damageSkinRadios[4];
  /* 0150 */ int padding_0150;
  /* 0154 */ int m_firstSlot;
  /* 0158 */ int m_selectedSlot;
  /* 015C */ int damageSkinMode;
  /* 0160 */ std::vector<std::string> m_damageSkinNames;
  /* 016C */ std::vector<std::string> m_damageSkinIcons;
  /* 0178 */ UIBitmapButton* abilityButton;

  void OnProcess() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  // INLINED
  int GetJob() const {
    return this->displayJob;
  }

  // INLINED
  int GetSex() const {
    return this->displaySex;
  }

  // INLINED
  int GetHead() const {
    return this->displayHead;
  }

  // INLINED
  int GetLowerHeadgear() const {
    return this->lowerHeadgear;
  }

  // INLINED
  int GetUpperHeadgear() const {
    return this->upperHeadgear;
  }

  // INLINED
  int GetMiddleHeadgear() const {
    return this->middleHeadgear;
  }

  // INLINED
  int GetCostumeJob() const {
    return this->costumeJob;
  }

  void DrawDamageSkinPage();
  void DrawCharacter();
  void DrawEquipSlots();
  void RefreshTitleList();
  void RefreshSwapWindow();
  void RequestOptionOff(int reset);
  void RefreshLook();
  ITEM_INFO GetSlotItem(int slot);
  ITEM_INFO ItemIconAt(int x, int y);
  ITEM_INFO ItemEntryAt(int x, int y);
};

#endif
