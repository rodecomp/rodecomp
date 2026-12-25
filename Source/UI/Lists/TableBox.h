#ifndef RAGNAROK_SOURCE_UI_LISTS_TABLEBOX_H
#define RAGNAROK_SOURCE_UI_LISTS_TABLEBOX_H

#include "UI/Window/UIWindow.h"

#include <vector>

class TableBox : public UIWindow {
public:
  TableBox();
  ~TableBox() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 007C */ unsigned char unknown_007C[0x4];
  /* 0080 */ std::uint32_t borderColor;
};

class UITableBox : public UIWindow {
public:
  // INLINED
  ~UITableBox() override {
  }
  UITableBox();
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void CreateCells(int columns, int rows);

  /* 007C */ std::vector<int> rows;
  /* 0088 */ unsigned char unknown_0088[0x8];
};

#endif
