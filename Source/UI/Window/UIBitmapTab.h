#ifndef RAGNAROK_SOURCE_UI_WINDOW_UIBITMAPTAB_H
#define RAGNAROK_SOURCE_UI_WINDOW_UIBITMAPTAB_H

#include "UI/Window/UIWindow.h"

#include <map>
#include <string>
#include <vector>

struct BitmapTabEntry {
  BitmapTabEntry(int height, const char* name)
      : height(height), name(name) {
  }

  /* 0000 */ int height;
  /* 0004 */ std::string name;
};

class UIBitmapTab : public UIWindow {
public:
  UIBitmapTab();
  void DragAndDrop(int argument1, int argument2, std::intptr_t argument3) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int TabAt(int x, int y);
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 007C */ std::vector<BitmapTabEntry> tabs;
  /* 0088 */ std::map<int, bool> tabStates;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(BitmapTabEntry) == 0x1C);
static_assert(sizeof(UIBitmapTab) == 0x90);
#endif

#endif
