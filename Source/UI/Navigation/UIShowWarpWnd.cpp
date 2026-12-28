#include "UI/Navigation/UIShowWarpWnd.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Lists/UIListBox.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstring>
#include <string>
#include <string_view>

// OFFSET: 0x00947BD0
// FUNCTION: fn_51291
UIShowWarpWnd::~UIShowWarpWnd() = default;

// OFFSET: 0x0094CA20
// FUNCTION: fn_12899
void UIShowWarpWnd::OnCreate(int width, int height) {
  this->m_list = new UIListBox();
  int listWidth = width - 24;
  int listHeight = height - 50;
  if (listWidth < 20) {
    listWidth = 20;
  }
  if (listHeight < 30) {
    listHeight = 30;
  }
  this->m_list->Configure(12, 20, listWidth, listHeight, 0);
  this->m_list->backgroundRed = 0xf0;
  this->m_list->backgroundGreen = 0xf0;
  this->m_list->backgroundBlue = 0xf0;
  UIListBox* list = this->m_list;
  list->selected = -1;
  list->Invalidate();
  this->m_list->selectable = 0;
  this->AddChild(this->m_list);

  const std::string prefix = "유저인터페이스\\";
  const int closeX = this->geometry.width - 46;
  const int closeY = this->geometry.height - 24;
  auto* close = new UIBitmapButton();
  close->SetBitmap((prefix + "btn_close" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  close->SetBitmap((prefix + "btn_close_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  close->SetBitmap((prefix + "btn_close_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  close->SetSize(close->BitmapWidth(), close->BitmapHeight());
  close->Move(closeX, closeY);
  close->SetId(ID_CLOSE);
  this->AddChild(close);
  this->m_message0 = ID_OK;
}

// OFFSET: 0x0094ECE0
// FUNCTION: fn_12914
void UIShowWarpWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
}

// OFFSET: 0x00951210
// FUNCTION: fn_12949
int UIShowWarpWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_DOWNPUSH:
    this->m_list->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
    return 0;

  case UM_UPPUSH:
    this->m_list->SendMsg(nullptr, UM_UPPUSH, 0, 0, 0, 0);
    return 0;

  case UM_SETINFO: {
    const char* name = reinterpret_cast<const char*>(argument1);
    if ([](std::string_view value, const char (&literal)[7]) { return value.size() == sizeof(literal) - 1 && std::memcmp(value.data(), literal, sizeof(literal) - 1) == 0; }(std::string(name), "Random")) {
      this->m_list->AddLine(LookupMessage(MSI_RANDOM_POS));
    } else if ([](std::string_view value, const char (&literal)[7]) { return value.size() == sizeof(literal) - 1 && std::memcmp(value.data(), literal, sizeof(literal) - 1) == 0; }(std::string(name), "cancel")) {
      this->m_list->AddLine(LookupMessage(MSI_CANCEL));
    } else {
      this->m_list->AddLine(g_session.GetMapDisplayName(g_session.GatName2RswName(name)));
    }
    return 0;
  }

  case UM_COMMAND:
    this->RecordResponse(argument1, argument2, argument3, argument4);
    if (argument1 == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_SHOWWARPWND);
    }
    return 0;

  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x009470C0
// FUNCTION: fn_12858
UIShowWarpWnd::UIShowWarpWnd()
    : UIFrameWnd(0) {
}
