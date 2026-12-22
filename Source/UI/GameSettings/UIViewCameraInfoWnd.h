#ifndef RAGNAROK_SOURCE_UI_GAMESETTINGS_UIVIEWCAMERAINFOWND_H
#define RAGNAROK_SOURCE_UI_GAMESETTINGS_UIVIEWCAMERAINFOWND_H

#include "UI/Window/UIFrameWnd.h"

#include <cstdint>

class UIViewCameraInfoWnd : public UIFrameWnd {
public:
  UIViewCameraInfoWnd();
  ~UIViewCameraInfoWnd() override;
  bool IsTransmitMouseInput() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
};

#endif
