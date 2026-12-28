#include <algorithm>
#include "UI/Text/UIStaticText.h"
#include "Security/SecondPwdRandom.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Text/UITextViewer.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Skill/UIGraffiStrboxWnd.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"

#include <string>

// OFFSET: 0x008E1210
// FUNCTION: fn_12174
void UIGraffiStrboxWnd::OnCreate(int, int) {
  this->edit = new UIEditCtrl();
  this->edit->SetSize(240, 16);
  this->edit->Move(22, 50);
  this->edit->maximum = 20;
  this->edit->Background(242, 242, 242);
  this->AddChild(this->edit);
  g_windowMgr.SetFocus(this->edit);

  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_OK, ID_CANCEL};
  int positions[2][2] = {{189, 96}, {234, 96}};

  for (int index = 0; index < 2; ++index) {
    UIBitmapButton* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[index][0], positions[index][1]);
    button->SetId(ids[index]);
    this->AddChild(button);
  }

  this->m_message0 = ID_OK;
}

// OFFSET: 0x008C7C50
// FUNCTION: fn_11942
UIGraffiStrboxWnd::UIGraffiStrboxWnd()
    : UIFrameWnd(0) {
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
