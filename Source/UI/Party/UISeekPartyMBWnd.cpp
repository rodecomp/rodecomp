#include "UI/Party/UISeekPartyMBWnd.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Party/UISeekPartyWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Window/UIResizer.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// OFFSET: 0x009447D0
// FUNCTION: fn_12832
void UISeekPartyMBWnd::InitJobCategoryCombo() {
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_1), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_2), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_3_1), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_3_2), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_1PLUS), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_2PLUS), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_ETC), 0);
  this->m_jobCategoryCombo->Select(0);
}

// OFFSET: 0x00946150
// FUNCTION: fn_12838
void UISeekPartyMBWnd::ShowJobCategory(int category) {
  if (category == this->m_jobCategory) {
    return;
  }

  if (this->m_jobCategory != -1) {
    for (int i = 0; i < 8; ++i) {
      std::map<unsigned short, UICheckBox*>& checks = this->m_jobChecks[i];
      auto it = checks.begin();
      const auto end = checks.end();
      if (it == end) {
        return;
      }

      for (; it != end; ++it) {
        UICheckBox* check = it->second;
        check->SetHidden(true);
        check->m_disabled = 1;
      }
    }
  }

  std::map<unsigned short, UICheckBox*>& checks = this->m_jobChecks[category];
  auto it = checks.begin();
  const auto end = checks.end();
  if (it == end) {
    return;
  }

  for (; it != end; ++it) {
    UICheckBox* check = it->second;
    check->SetHidden(false);
    check->m_disabled = 0;
  }

  this->m_jobCategory = category;
  this->Invalidate();
}

// OFFSET: 0x00911EE0
// FUNCTION: fn_12524
UISeekPartyMBWnd::UISeekPartyMBWnd()
    : UIFrameWnd(0), m_titleText(nullptr), m_levelText(nullptr), mapLabel(nullptr), jobLabel(nullptr), m_levelEdit(nullptr), m_regionCombo(nullptr),
      m_mapCombo(nullptr), m_jobCategoryCombo(nullptr), m_jobChecks(), m_regionMaps(), cancelButton(nullptr), confirmButton(nullptr), m_jobCategory(-1),
      m_mapIndex(0), m_restoreHeight(0), m_minimized(0) {
}

// OFFSET: 0x009146D0
// FUNCTION: fn_12542
UISeekPartyMBWnd::~UISeekPartyMBWnd() = default;

// OFFSET: 0x009273B0
// FUNCTION: fn_12650
void UISeekPartyMBWnd::OnCreate(int width, int height) {
  char title[64];
  std::memset(title, 0, sizeof(title));
  std::sprintf(title, LookupMessage(MSI_SEEK_PARTY_MEMBER));

  this->m_titleText = new UIStaticText();
  this->m_titleText->SetSize(this->geometry.width - 32, 15);
  this->m_titleText->SetTextFitted(title);
  this->m_titleText->Move(16, 2);
  this->m_titleText->shadow = 1;
  this->AddChild(this->m_titleText);

  this->AddCloseButton("", 0);
  this->AddMinimizeButton("", 0);

  std::string label;
  label = "LEVEL";
  this->m_levelText = new UIStaticText();
  this->m_levelText->SetSize(this->geometry.width - 10, 30);
  this->m_levelText->SetText(label.c_str(), 1);
  this->m_levelText->Move(10, 23);
  this->m_levelText->shadow = 1;
  this->AddChild(this->m_levelText);

  label = "MAP";
  this->mapLabel = new UIStaticText();
  this->mapLabel->SetSize(this->geometry.width - 10, 30);
  this->mapLabel->SetText(label.c_str(), 1);
  this->mapLabel->Move(10, 45);
  this->mapLabel->shadow = 1;
  this->AddChild(this->mapLabel);

  label = "JOB";
  this->jobLabel = new UIStaticText();
  this->jobLabel->SetSize(this->geometry.width - 10, 30);
  this->jobLabel->SetText(label.c_str(), 1);
  this->jobLabel->Move(10, 70);
  this->jobLabel->shadow = 1;
  this->AddChild(this->jobLabel);

  {
    std::string path = "유저인터페이스\\";
    this->confirmButton = new UIBitmapButton();
    this->confirmButton->SetBitmap((path + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->confirmButton->SetBitmap((path + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->confirmButton->SetBitmap((path + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->confirmButton->SetSize(this->confirmButton->BitmapWidth(), this->confirmButton->BitmapHeight());
    this->confirmButton->Move(this->geometry.width - 93, this->geometry.height - 24);
    this->confirmButton->SetId(ID_OK);
    this->AddChild(this->confirmButton);
  }

  {
    std::string path = "유저인터페이스\\";
    this->cancelButton = new UIBitmapButton();
    this->cancelButton->SetBitmap((path + "btn_cancel" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->cancelButton->SetBitmap((path + "btn_cancel_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->cancelButton->SetBitmap((path + "btn_cancel_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->cancelButton->SetSize(this->cancelButton->BitmapWidth(), this->cancelButton->BitmapHeight());
    this->cancelButton->Move(this->geometry.width - 46, this->geometry.height - 24);
    this->cancelButton->SetId(ID_CANCEL);
    this->AddChild(this->cancelButton);
  }

  this->CreateJobChecks();

  this->m_levelEdit = new UIEditCtrl();
  this->m_levelEdit->SetSize(40, 16);
  this->m_levelEdit->Move(50, 20);
  this->m_levelEdit->maximum = 5;
  this->m_levelEdit->Background(0xE8, 0xE8, 0xE8);
  this->m_levelEdit->Border(0x64, 0x64, 0x64);
  this->m_levelEdit->flat = 0;
  UIEditCtrl* edit = this->m_levelEdit;
  if (const char* tooltip = LookupMessage(MSI_SEEK_PARTY_LEVEL_HELP)) {
    edit->tooltip = tooltip;
  }
  this->AddChild(this->m_levelEdit);

  this->m_jobCategoryCombo = new UIComboBoxDefWnd();
  this->m_jobCategoryCombo->dropdownHeight = 80;
  this->m_jobCategoryCombo->SetSize(150, 18);
  this->m_jobCategoryCombo->Move(50, 68);
  this->m_jobCategoryCombo->SetBorderColor(0x64, 0x64, 0x64);
  this->m_jobCategoryCombo->SetColor(0xE8, 0xE8, 0xE8);
  this->AddChild(this->m_jobCategoryCombo);

  this->m_regionCombo = new UIComboBoxDefWnd();
  this->m_regionCombo->dropdownHeight = 80;
  this->m_regionCombo->SetSize(100, 18);
  this->m_regionCombo->Move(50, 43);
  this->m_regionCombo->SetBorderColor(0x64, 0x64, 0x64);
  this->m_regionCombo->SetColor(0xE8, 0xE8, 0xE8);
  this->AddChild(this->m_regionCombo);

  this->m_mapCombo = new UIComboBoxDefWnd();
  this->m_mapCombo->dropdownHeight = 80;
  this->m_mapCombo->SetSize(190, 18);
  this->m_mapCombo->Move(155, 43);
  this->m_mapCombo->SetBorderColor(0x64, 0x64, 0x64);
  this->m_mapCombo->SetColor(0xE8, 0xE8, 0xE8);
  this->AddChild(this->m_mapCombo);

  this->LoadRegionMaps();
  this->InitJobCategoryCombo();
}
