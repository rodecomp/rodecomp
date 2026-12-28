#ifndef RAGNAROK_SOURCE_UI_CASHEMOTION_UICASHEMOTIONPACKDERIVED_H
#define RAGNAROK_SOURCE_UI_CASHEMOTION_UICASHEMOTIONPACKDERIVED_H

#include "UI/CashEmotion/UICashEmotionPack.h"

class UICashEmotionPack_Unpurchase : public UICashEmotionPack {
  friend class UICashEmotionListChildWnd_UnPurchased;

public:
  explicit UICashEmotionPack_Unpurchase();
  ~UICashEmotionPack_Unpurchase() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  int SetPack(int packId, bool showTooltip, bool hoverable) override;

  void Select();
  void SetPressed(bool pressed, bool force);

protected:
  /* 00E0 */ bool m_pressed;
  /* 00E4 */ std::string priceText;
};

#endif
