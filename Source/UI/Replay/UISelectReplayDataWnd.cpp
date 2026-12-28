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
