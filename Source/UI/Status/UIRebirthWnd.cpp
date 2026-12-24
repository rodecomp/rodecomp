#include "UI/Status/UIRebirthWnd.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Window/UIWindowMgr.h"

#include <windows.h>

#include <string>

// OFFSET: 0x00924A60
// FUNCTION: fn_12647
void UIRebirthWnd::OnCreate(int width, int height) {
  const std::string path = "유저인터페이스\\";
  const char* const names[5][5] = {
    {"esc_05a", "esc_05b", "esc_05c"},
    {"esc_04a", "esc_04b", "esc_04c"},
    {"esc_01a", "esc_01b", "esc_01c"},
    {"esc_03a", "esc_03b", "esc_03c"},
    {"esc_02a", "esc_02b", "esc_02c"},
  };
  const int ids[5] = {ID_REBIRTH, ID_RESTART, ID_TO_CHARACTER_SELECT, ID_QUIT, ID_CANCEL};
  const RECT positions[5] = {{29, 22}, {29, 45}, {29, 68}, {29, 91}, {29, 119}};

  for (int index = 0; index < 5; ++index) {
    UIBitmapButton* button = new UIBitmapButton();
    button->SetBitmap((path + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((path + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((path + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[index].left, positions[index].top);
    button->SetId(ids[index]);
    this->AddChild(button);
  }

  this->m_message0 = ID_TO_CHARACTER_SELECT;
}

// OFFSET: 0x00938E30
// FUNCTION: fn_12753
int UIRebirthWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case ID_REBIRTH:
    mode->SendMsg(MM_REBIRTH, 0, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_REBIRTHWND);
    break;
  case ID_RESTART:
    mode->SendMsg(MM_RESTART, 0, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_REBIRTHWND);
    break;
  case ID_TO_CHARACTER_SELECT:
    mode->SendMsg(MM_RESTART, 1, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_REBIRTHWND);
    g_windowMgr.CloseWindow(WID_ROULLETTEWND);
    break;
  case ID_QUIT:
    g_windowMgr.CloseWindow(WID_REBIRTHWND);
    mode->SendMsg(MM_QUIT_GAME, 0, 0, 0, 0);
    break;
  case ID_CANCEL:
    g_windowMgr.CloseWindow(WID_REBIRTHWND);
    break;
  }
  return 0;
}

// OFFSET: 0x00911950
// FUNCTION: fn_12521
UIRebirthWnd::UIRebirthWnd() : UIFrameWnd(0) {
}

// OFFSET: 0x00914460
// FUNCTION: fn_51304
UIRebirthWnd::~UIRebirthWnd() = default;

