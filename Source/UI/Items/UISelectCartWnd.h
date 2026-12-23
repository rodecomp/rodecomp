#ifndef RAGNAROK_SOURCE_UI_ITEMS_UISELECTCARTWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UISELECTCARTWND_H

#include "UI/Window/UIFrameWnd.h"

#include <vector>

class UISelectCartWnd : public UIFrameWnd {
public:
  // OFFSET: 0x008CB910
  // FUNCTION: fn_51270
  ~UISelectCartWnd() override {
  }

  UISelectCartWnd();
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void AddCart(int index, int type);
  void CartPosition(int index, int type, int* x, int* y);
  void ResizeForCount(int count);
  void RefreshCartTypes();
  void CollectCartTypes(int level);
  void SelectCart(int id);
  void SetCartTypes(const char* types, int count, int context);

protected:

public:
  /* 00B4 */ int selectionContext;
  /* 00B8 */ std::vector<int> cartTypes;
};

#endif
