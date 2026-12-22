#ifndef RAGNAROK_SOURCE_UI_SHOP_UIMERCHANTITEMWND_H
#define RAGNAROK_SOURCE_UI_SHOP_UIMERCHANTITEMWND_H

#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Items/UIItemBaseWnd.h"

#include <cstddef>

class UIBitmapButton;
class UIStaticText;

class UIMerchantItemWnd : public UIItemBaseWnd {
public:
  UIMerchantItemWnd();
  ~UIMerchantItemWnd() override;
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void StoreInfo() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void OnCreate(int width, int height) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  /* 00F0 */ MerchantItemWndInfo* saved;
  /* 00F4 */ UIBitmapButton* closeButton;
  /* 00F8 */ UIStaticText* info;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UIMerchantItemWnd, saved) == 0xF0);
#endif

#endif
