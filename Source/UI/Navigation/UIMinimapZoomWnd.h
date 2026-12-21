#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UIMINIMAPZOOMWND_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UIMINIMAPZOOMWND_H

#include "UI/Window/UIFrameWnd.h"

#include <map>
#include <vector>

struct TownInfo;

class UIBitmapButton;

class UIMinimapZoomWnd : public UIFrameWnd {
public:
  ~UIMinimapZoomWnd() override;
  UIMinimapZoomWnd();
  bool IsTransmitMouseInput() override;
  void Paint() override;
  void OnCreate(int width, int height) override;
  void OnLBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void AddTownButton(int index, TownInfo town);

  /* 00B4 */ std::map<int, UIBitmapButton*> m_zoom;
  /* 00BC */ std::vector<UIBitmapButton*> m_buttons;
};

#endif
