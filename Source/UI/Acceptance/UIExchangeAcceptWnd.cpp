#include <algorithm>
#include "UI/Text/UIStaticText.h"
#include "Security/SecondPwdRandom.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Client/Session/Session.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/CMode.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Network/Packets/NoticeEnums.h"
#include "Render/Renderer.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Replay/Replay.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "File/ShortcutFilename.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/WindowManagerWindows.h"

#include "Resource/MSGSTRINGID.h"
#include <cstring>
#include <format>

namespace {
  // INLINED
  void SetExchangeName(CGameMode* mode, std::string name) {
    mode->exchangeName = name;
  }
}

// OFFSET: 0x008E0380
// FUNCTION: fn_12172
void UIExchangeAcceptWnd::OnCreate(int width, int height) {
  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_OK, ID_CANCEL};
  int positions[2][2] = {{189, 96}, {234, 96}};

  for (int i = 0; i < 2; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }

  this->m_message0 = ID_OK;
  this->viewer = new UITextViewer();
  this->viewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  this->viewer->SetBackgroundColor(rgb | 0xFF000000u);
  this->AddChild(this->viewer);
  this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>("deal"), 38, 0, 0);
}

// OFFSET: 0x008FA8C0
// FUNCTION: fn_12343
int UIExchangeAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO:
    this->saved = reinterpret_cast<ExchangeAcceptWndInfo*>(a);
    if (!this->saved->IsValid()) {
      this->saved->Reset();
    }
    this->Move(this->saved->x, this->saved->y);
    return 0;
  case UM_SET_EXCHANGE_CHAR_NAME: {
    std::string text = "(";
    text += reinterpret_cast<const char*>(a);
    text += ")";
    text += LookupMessage(MSI_SUGGEST_DEAL);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 138, 0, 0);
    const std::string code = std::format("C-Code : {}     {}{}",
                                         g_session.ShortcutFilename(static_cast<std::uint32_t>(b)), g_serviceType == ServiceBrazil ? "Nv." : "Lv.", c);
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(code.c_str()), 138, 0, 0);
    return 0;
  }
  case UM_COMMAND:
    this->RecordResponse(a, b, c, d);
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_EXCHANGEACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_ACK_EXCHANGE_ITEM, TRADE_ACK_ACCEPT, 0, 0, 0);
      return 0;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_EXCHANGEACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_ACK_EXCHANGE_ITEM, TRADE_ACK_CANCEL, 0, 0, 0);
      return 0;
    }
    break;
  case UM_REPLAY_FRAMED_DATA: {
    const auto* bytes = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes);
    unsigned offset = 6;
    if (REPLAY_CHUNK_EXCHANGE_ACCEPT_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes + offset);
      offset += 6;
      switch (header.id) {
      case REPLAY_CHUNK_EXCHANGE_ACCEPT_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_EXCHANGE_ACCEPT_TEXT: {
        char text[260] = {};
        std::memcpy(text, bytes + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_SET_EXCHANGE_CHAR_NAME, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
        const std::string name = text;
        CGameMode* mode = g_modeMgr.GetGameMode();
        SetExchangeName(mode, name);
        break;
      }
      default:
        offset += header.bytes;
        break;
      }
    }
    break;
  }
  default:
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x00909EC0
// FUNCTION: fn_12405
void UIExchangeAcceptWnd::StoreInfo() {
  if (this->saved) {
    this->saved->x = this->geometry.x;
    this->saved->y = this->geometry.y;
    this->saved->width = this->geometry.width;
    this->saved->height = this->geometry.height;
  }
}

// OFFSET: 0x00868880
// FUNCTION: fn_10965
void UIStaticText::SetTextFitted(const char* value) {
  this->tooltip = value;
  this->tooltipEnabled = 0;

  if (this->geometry.surface != nullptr) {
    int width = this->TextWidth(value, 0, this->fontFamily, this->fontHeight, this->bold, 0);
    this->TextWidth("...", 0, this->fontFamily, this->fontHeight, this->bold, 0);

    if (this->geometry.width >= width) {
      this->text = value;
    } else {
      this->tooltipEnabled = 1;
      this->text = value;
      std::string truncated = value;
      while (this->geometry.width < width) {
        if (truncated.size() <= 1) {
          this->text = truncated + "...";
          break;
        }

        if (truncated.size() >= 2) {
          const std::size_t size = truncated.size();
          if (truncated[size - 2] < 0 && truncated[size - 1] < 0) {
            truncated.resize(size - 2);
          } else {
            truncated.resize(size - 1);
          }
        }

        this->text = truncated + "...";
        width = this->TextWidth(this->text.c_str(), 0, this->fontFamily, this->fontHeight, this->bold, 0);
      }
    }
  } else {
    this->text = value;
  }

  this->Invalidate();
}


// OFFSET: 0x0090C9C0
// FUNCTION: fn_12453
void UISecondPasswordInputWnd::CreateKeypad(unsigned int seed) {
  this->activeInputY = 91;
  this->currentPasswordY = 91;
  this->newPasswordY = 130;
  this->confirmPasswordY = 168;
  for (int i = 0; i < 10; ++i) {
    this->m_digits[i] = static_cast<unsigned char>(i);
  }

  std::shuffle(this->m_digits, this->m_digits + 10, CSecondPwdRandom(seed));

  const char* const commandNames[5][5] = {
    {"btn_big_ok", "btn_big_ok_a", "btn_big_ok_b", "btn_big_ok_b", nullptr},
    {"btn_big_change", "btn_big_change_a", "btn_big_change_b", "btn_big_change_c", nullptr},
    {"btn_big_unused", "btn_big_unused_a", "btn_big_unused_b", "btn_big_unused_c", nullptr},
    {"btn_big_next", "btn_big_next_a", "btn_big_next_b", "btn_big_next_b", nullptr},
    {"btn_big_cancel", "btn_big_cancel_a", "btn_big_cancel_b", "btn_big_cancel_b", nullptr},
  };
  std::string prefix = "유저인터페이스\\";
  {
    const int commandIds[5] = {ID_OK, ID_CHANGE_STORE_PASSWORD, ID_SECOND_PASSWORD_NOT_USED, ID_NEXT, ID_CANCEL};
    const int commandPositions[5][2] = {{414, 192}, {414, 220}, {414, 248}, {414, 192}, {414, 276}};

    for (int i = 0; i < 5; ++i) {
      this->actionButtons[i] = new UIBitmapButton();
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][3] + ".bmp").c_str(), BUTTON_STATE_DISABLED, 0);
      this->actionButtons[i]->SetSize(this->actionButtons[i]->BitmapWidth(), this->actionButtons[i]->BitmapHeight());
      this->actionButtons[i]->Move(commandPositions[i][0], commandPositions[i][1]);
      this->actionButtons[i]->SetId(commandIds[i]);
      this->AddChild(this->actionButtons[i]);
    }
  }

  prefix = "유저인터페이스\\basic_interface\\";
  {
    const int keyIds[11] = {ID_STORE_PASSWORD_NUM0, ID_STORE_PASSWORD_NUM1, ID_STORE_PASSWORD_NUM2,     ID_STORE_PASSWORD_NUM3,
                            ID_STORE_PASSWORD_NUM4, ID_STORE_PASSWORD_NUM5, ID_STORE_PASSWORD_NUM6,     ID_STORE_PASSWORD_NUM7,
                            ID_STORE_PASSWORD_NUM8, ID_STORE_PASSWORD_NUM9, ID_STORE_PASSWORD_NUM_RESET};
    const char* const keyNames[11][3] = {
      {"0-a", "0-b", "0-c"}, {"1-a", "1-b", "1-c"}, {"2-a", "2-b", "2-c"}, {"3-a", "3-b", "3-c"},
      {"4-a", "4-b", "4-c"}, {"5-a", "5-b", "5-c"}, {"6-a", "6-b", "6-c"}, {"7-a", "7-b", "7-c"},
      {"8-a", "8-b", "8-c"}, {"9-a", "9-b", "9-c"}, {"reset-a", "reset-b", "reset-c"},
    };
    const int keyPositions[11][2] = {
      {219, 78}, {279, 78}, {339, 78}, {219, 138}, {279, 138}, {339, 138}, {219, 198}, {279, 198}, {339, 198}, {219, 258}, {279, 258},
    };

    for (int i = 0; i < 10; ++i) {
      const int digit = this->m_digits[i];
      this->keypadButtons[i] = new UIBitmapButton();
      this->keypadButtons[i]->SetBitmap((prefix + keyNames[digit][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      this->keypadButtons[i]->SetBitmap((prefix + keyNames[digit][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      this->keypadButtons[i]->SetBitmap((prefix + keyNames[digit][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      this->keypadButtons[i]->SetSize(this->keypadButtons[i]->BitmapWidth(), this->keypadButtons[i]->BitmapHeight());
      this->keypadButtons[i]->Move(keyPositions[i][0], keyPositions[i][1]);
      this->keypadButtons[i]->SetId(keyIds[digit]);
      this->AddChild(this->keypadButtons[i]);
    }

    this->keypadButtons[10] = new UIBitmapButton();
    this->keypadButtons[10]->SetBitmap((prefix + keyNames[10][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->keypadButtons[10]->SetBitmap((prefix + keyNames[10][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->keypadButtons[10]->SetBitmap((prefix + keyNames[10][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->keypadButtons[10]->SetSize(this->keypadButtons[10]->BitmapWidth(), this->keypadButtons[10]->BitmapHeight());
    this->keypadButtons[10]->Move(keyPositions[10][0], keyPositions[10][1]);
    this->keypadButtons[10]->SetId(keyIds[10]);
    this->AddChild(this->keypadButtons[10]);
  }

  this->actionButtons[0]->Enable(0);

  switch (g_session.m_passwordWndMode) {
  case PASSWORDWND_MODE_ASK:
    this->actionButtons[0]->Enable(1);
    this->actionButtons[3]->Enable(0);
    break;
  case PASSWORDWND_MODE_NOTSET:
  case PASSWORDWND_MODE_NEW: {
    UIButton* button = this->actionButtons[1];
    button->SetDisabled(1);
    button->Invalidate();
    button = this->actionButtons[2];
    button->SetDisabled(1);
    button->Invalidate();
    break;
  }
  }
  this->actionButtons[2]->Enable(0);

  this->instructionText = new UIStaticText();
  this->instructionText->SetSize(300, 15);
  this->instructionText->SetText(LookupMessage(MSI_SECOND_PASSWORD_INFO_1), 0);
  this->instructionText->Move(200, 30);
  this->AddChild(this->instructionText);

  UIStaticText* notice = new UIStaticText();
  notice->SetSize(320, 15);
  notice->SetText(LookupMessage(MSI_SECOND_PASSWORD_INFO_2), 0);
  notice->Move(200, 50);
  this->AddChild(notice);
}

