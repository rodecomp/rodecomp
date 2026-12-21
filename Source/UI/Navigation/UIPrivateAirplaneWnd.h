#ifndef RAGNAROK_SOURCE_UI_NAVIGATION_UIPRIVATEAIRPLANEWND_H
#define RAGNAROK_SOURCE_UI_NAVIGATION_UIPRIVATEAIRPLANEWND_H

#include "UI/Window/UIFrameWnd.h"

#include <string>
#include <vector>

enum PrivateAirplaneButtonId : int {
  AIRPLANE_BUTTON_DESTINATION = 500,
};

class UIBasicButton;

class UIPrivateAirplaneWnd : public UIFrameWnd {
public:
  // OFFSET: 0x005C29C0
  // FUNCTION: fn_46534
  UIPrivateAirplaneWnd() : UIFrameWnd(0) {}
  ~UIPrivateAirplaneWnd() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  /* 00B4 */ void* padding_00B4;
  /* 00B8 */ std::string m_text;
  /* 00D0 */ std::vector<UIBasicButton*> m_buttons;
};

#endif
