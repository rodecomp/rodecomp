#include <cstdio>
#include <cstring>
#include "Client/Replay/Replay.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Resource/MSGSTRINGID.h"
#include <string>
#include "UI/Window/UIEnums.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Replay/UIReplayListBox.h"
#include "UI/Replay/UISelectReplayDataWnd.h"

// OFFSET: 0x008B5A50
// FUNCTION: fn_11750
void UISelectReplayDataWnd::OnCreate(int width, int height) {
  const int listWidth = width - 12;
  const int listHeight = height - 170;
  this->m_list = new UIReplayListBox();
  this->m_list->Configure(6, 127, listWidth, listHeight, 0);
  this->m_list->backgroundRed = 240;
  this->m_list->backgroundGreen = 240;
  this->m_list->backgroundBlue = 240;
  this->m_list->SetId(ID_OK);
  this->AddChild(this->m_list);

  const std::string prefix("유저인터페이스\\");
  const char* names[4][3] = {
    {"btn_ok", "btn_ok_a", "btn_ok_b"},
    {"btn_cancel", "btn_cancel_a", "btn_cancel_b"},
    {"login_interface\\btn_exit", "login_interface\\btn_exit_a", "login_interface\\btn_exit_b"},
    {"replay_interface\\btn_selectserver", "replay_interface\\btn_selectserver_a", "replay_interface\\btn_selectserver_b"},
  };
  int ids[4] = {ID_OK, ID_CANCEL, ID_EXIT, ID_SELECT_REPLAY};
  int positions[4][2] = {{189, height - 25}, {-100, -100}, {234, height - 25}, {100, height - 25}};

  for (int index = 0; index < 4; ++index) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[index][0], positions[index][1]);
    button->SetId(ids[index]);
    this->AddChild(button);
    if (ids[index] == 221) {
      this->m_serverButton = button;
    }
  }

  this->m_message0 = ID_OK;

  UIStaticText** text = this->m_texts;
  for (int y = 35; y < 110; y += 15) {
    *text = new UIStaticText();
    (*text)->SetSize(width - 12, 15);
    (*text)->SetText("", 0);
    (*text)->Move(12, y);
    (*text)->SetColor(100, 100, 200);
    this->AddChild(*text);
    ++text;
  }
}

// OFFSET: 0x008C2460
// FUNCTION: fn_11820
bool UISelectReplayDataWnd::UpdateInfo() {
  if (ReplayFileList::Instance().Select(this->m_list->selected)) {
    if (ReplayFileList::Instance().Open(REPLAY_FILE_READ, 0, 0) == 1) {
      Replay::Instance().CloseFile();
      char buffer[100];
      std::memset(buffer, 0, sizeof(buffer));
      std::string service;
      switch (Replay::Instance().header.serviceType) {
      case ServerPrimary:
        service = "Primary";
        break;
      case ServerSakray:
        service = "Sakray";
        break;
      case ServerLocal:
        service = "Local";
        break;
      default:
        service.assign("Data Error");
        this->m_texts[0]->SetTextFitted("");
        this->m_texts[1]->SetTextFitted(LookupMessage(MSI_REPLAY_NOREPLAYFILE));
        this->m_texts[2]->SetTextFitted("");
        this->m_texts[3]->SetTextFitted("");
        this->m_texts[4]->SetTextFitted("");
        return false;
      case ServerInstantEvent:
        service = "InstantEvent";
        break;
      case ServerPvp:
        service = "PVP";
        break;
      case ServerPk:
        service = "PK";
        break;
      }

      std::sprintf(buffer, LookupMessage(MSI_REPLAY_CHRVICEINFO), service.c_str());
      this->m_texts[0]->SetTextFitted(buffer);
      std::memset(buffer, 0, sizeof(buffer));

      char name[64];
      std::memcpy(name, Replay::Instance().header.characterName, sizeof(name));
      std::sprintf(buffer, LookupMessage(MSI_REPLAY_CHARACTERNAME), name);
      this->m_texts[1]->SetTextFitted(buffer);

      std::sprintf(buffer, LookupMessage(MSI_REPLAY_MAPNAME), Replay::Instance().header.mapName);
      this->m_texts[2]->SetTextFitted(buffer);

      const std::uint32_t date = Replay::Instance().header.key0;
      const std::uint32_t time = Replay::Instance().header.key1;
      const int second = static_cast<char>(time >> 24);
      const int minute = static_cast<char>(time >> 16);
      const int hour = static_cast<char>(time >> 8);
      const int day = static_cast<char>(date >> 24);
      const int month = static_cast<char>(date >> 16);
      const int year = date & 0xFFFF;
      const char* recordTimeFormat = LookupMessage(MSI_REPLAY_RECORDTIME);
      std::sprintf(buffer, recordTimeFormat, year, month, day, hour, minute, second);
      this->m_texts[3]->SetTextFitted(buffer);

      const std::uint32_t duration = Replay::Instance().Duration();
      const int seconds = static_cast<char>(duration >> 24);
      const int minutes = static_cast<char>(duration >> 16);
      const int hours = duration & 0xFFFF;
      const char* playTimeFormat = LookupMessage(MSI_REPLAY_PLAYTIME);
      std::sprintf(buffer, playTimeFormat, hours, minutes, seconds);
      this->m_texts[4]->SetTextFitted(buffer);
    } else {
      this->m_texts[0]->SetTextFitted("");
      this->m_texts[1]->SetTextFitted(LookupMessage(MSI_REPLAY_NOREPLAYFILE));
      this->m_texts[2]->SetTextFitted("");
      this->m_texts[3]->SetTextFitted("");
      this->m_texts[4]->SetTextFitted("");
    }
  } else {
    this->m_texts[0]->SetTextFitted("");
    this->m_texts[1]->SetTextFitted("");
    this->m_texts[2]->SetTextFitted("");
    this->m_texts[3]->SetTextFitted("");
    this->m_texts[4]->SetTextFitted("");
  }
  return true;
}
