#include "UI/Party/UISeekPartyListWnd.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Party/PartyBookingMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Script/LuaScript.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Party/UISeekPartyWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIResizer.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Dialogs/MessageBoxType.h"
#include <cstdlib>
#include <cstring>
#include "Resource/Bitmap/TextureNames.h"

// OFFSET: 0x00925D70
// FUNCTION: fn_12649
void UISeekPartyListWnd::OnCreate(int width, int height) {
  std::string label;

  {
    std::string title(LookupMessage(MSI_SEEK_PARTY_LIST));
    this->m_title = new UIStaticText();
    this->m_title->SetSize(this->geometry.width - 32, 15);
    this->m_title->SetTextFitted(title.c_str());
    this->m_title->Move(16, 2);
    this->m_title->shadow = 1;
    this->AddChild(this->m_title);
  }

  this->AddCloseButton("", 0);
  this->AddMinimizeButton("", 0);

  label = "LEVEL";
  this->m_levelLabel = new UIStaticText();
  this->m_levelLabel->SetSize(this->geometry.width - 10, 30);
  this->m_levelLabel->SetText(label.c_str(), 1);
  this->m_levelLabel->Move(10, 23);
  this->m_levelLabel->shadow = 1;
  this->AddChild(this->m_levelLabel);

  this->m_searchEdit = new UIEditCtrl();
  this->m_searchEdit->SetSize(40, 16);
  this->m_searchEdit->Move(50, 20);
  this->m_searchEdit->maximum = 5;
  this->m_searchEdit->Background(0xE8, 0xE8, 0xE8);
  this->m_searchEdit->Border(0x64, 0x64, 0x64);
  this->m_searchEdit->flat = 0;
  this->AddChild(this->m_searchEdit);

  label = "MAP";
  this->m_mapLabel = new UIStaticText();
  this->m_mapLabel->SetSize(this->geometry.width - 10, 30);
  this->m_mapLabel->SetText(label.c_str(), 1);
  this->m_mapLabel->Move(10, 45);
  this->m_mapLabel->shadow = 1;
  this->AddChild(this->m_mapLabel);

  label = "JOB";
  this->m_jobLabel = new UIStaticText();
  this->m_jobLabel->SetSize(this->geometry.width - 10, 30);
  this->m_jobLabel->SetText(label.c_str(), 1);
  this->m_jobLabel->Move(10, 70);
  this->m_jobLabel->shadow = 1;
  this->AddChild(this->m_jobLabel);

  label = LookupMessage(MSI_TALK);
  this->m_footerText = new UIStaticText();
  this->m_footerText->SetSize(this->geometry.width - 10, 30);
  this->m_footerText->SetText(label.c_str(), 0);
  this->m_footerText->Move(100, this->geometry.height - 20);
  this->AddChild(this->m_footerText);

  this->m_timeHeader = new UIStaticText();
  this->m_timeHeader->SetSize(50, 20);
  this->m_timeHeader->SetText(LookupMessage(MSI_TIME), 0);
  this->m_timeHeader->Move(33, 104);
  this->AddChild(this->m_timeHeader);

  this->m_nameHeader = new UIStaticText();
  this->m_nameHeader->SetSize(50, 20);
  this->m_nameHeader->SetText(LookupMessage(MSI_NAME), 0);
  this->m_nameHeader->Move(106, 104);
  this->AddChild(this->m_nameHeader);

  this->m_levelHeader = new UIStaticText();
  this->m_levelHeader->SetSize(50, 20);
  this->m_levelHeader->SetText(LookupMessage(MSI_LEVEL), 0);
  this->m_levelHeader->Move(220, 104);
  this->AddChild(this->m_levelHeader);

  this->m_mapHeader = new UIStaticText();
  this->m_mapHeader->SetSize(50, 20);
  this->m_mapHeader->SetText(LookupMessage(MSI_MAP), 0);
  this->m_mapHeader->Move(365, 104);
  this->AddChild(this->m_mapHeader);

  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(515, 120, SCROLLBAR_VERTICAL, 200);
  this->AddChild(this->m_scrollBar);

  this->m_jobCategoryCombo = new UIComboBoxDefWnd();
  this->m_jobCategoryCombo->dropdownHeight = 80;
  this->m_jobCategoryCombo->SetSize(150, 18);
  this->m_jobCategoryCombo->Move(50, 68);
  this->m_jobCategoryCombo->SetBorderColor(0x64, 0x64, 0x64);
  this->m_jobCategoryCombo->SetColor(0xE8, 0xE8, 0xE8);
  this->AddChild(this->m_jobCategoryCombo);

  this->m_jobCombo = new UIComboBoxDefWnd();
  this->m_jobCombo->dropdownHeight = 80;
  this->m_jobCombo->SetSize(200, 18);
  this->m_jobCombo->Move(220, 68);
  this->m_jobCombo->SetBorderColor(0x64, 0x64, 0x64);
  this->m_jobCombo->SetColor(0xE8, 0xE8, 0xE8);
  this->AddChild(this->m_jobCombo);

  this->m_regionCombo = new UIComboBoxDefWnd();
  this->m_regionCombo->dropdownHeight = 80;
  this->m_regionCombo->SetSize(150, 18);
  this->m_regionCombo->Move(50, 43);
  this->m_regionCombo->SetBorderColor(0x64, 0x64, 0x64);
  this->m_regionCombo->SetColor(0xE8, 0xE8, 0xE8);
  this->AddChild(this->m_regionCombo);

  this->m_mapCombo = new UIComboBoxDefWnd();
  this->m_mapCombo->dropdownHeight = 80;
  this->m_mapCombo->SetSize(200, 18);
  this->m_mapCombo->Move(220, 43);
  this->m_mapCombo->SetBorderColor(0x64, 0x64, 0x64);
  this->m_mapCombo->SetColor(0xE8, 0xE8, 0xE8);
  this->AddChild(this->m_mapCombo);

  this->m_alarmCheck = new UICheckBox();
  this->m_alarmCheck->SetSize(60, 20);
  this->m_alarmCheck->SetSize(100, 12);
  this->m_alarmCheck->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_ALRAM));
  this->m_alarmCheck->Move(430, 43);
  this->m_alarmCheck->SetChecked(g_session.m_partyBooking.m_alarm);
  this->AddChild(this->m_alarmCheck);

  {
    std::string path = "유저인터페이스\\";
    this->m_okButton = new UIBitmapButton();
    this->m_okButton->SetBitmap((path + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_okButton->SetBitmap((path + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_okButton->SetBitmap((path + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_okButton->SetSize(this->m_okButton->BitmapWidth(), this->m_okButton->BitmapHeight());
    this->m_okButton->Move(this->geometry.width - 45, this->geometry.height - 24);
    this->m_okButton->SetId(ID_CLOSE);
    this->AddChild(this->m_okButton);
  }

  {
    std::string path = "유저인터페이스\\";
    this->m_findButton = new UIBitmapButton();
    this->m_findButton->SetBitmap((path + "btn_find" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_findButton->SetBitmap((path + "btn_find_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_findButton->SetBitmap((path + "btn_find_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_findButton->SetSize(this->m_findButton->BitmapWidth(), this->m_findButton->BitmapHeight());
    this->m_findButton->Move(480, 37);
    this->m_findButton->SetId(ID_FIND);
    this->AddChild(this->m_findButton);
  }

  {
    std::string path = "유저인터페이스\\basic_interface\\";
    this->m_chatButton = new UIBitmapButton();
    this->m_chatButton->SetBitmap((path + "direct_chat" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_chatButton->SetBitmap((path + "direct_chat" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_chatButton->SetBitmap((path + "direct_chat" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_chatButton->SetSize(this->m_chatButton->BitmapWidth(), this->m_chatButton->BitmapHeight());
    this->m_chatButton->Move(70, this->geometry.height - 24);
    this->m_chatButton->SetId(ID_WHISPER_PARTY_LEADER);
    this->AddChild(this->m_chatButton);
  }

  this->m_refreshButton = new UITextButton();
  this->m_refreshButton->Configure(LookupMessage(MSI_PARTY_BOOKING_REQURTING), 0, 0, 0xC, 0, 0);
  this->m_refreshButton->m_hoverColor = 0xEFB700;
  this->m_refreshButton->SetTooltip(LookupMessage(MSI_PARTY_BOOKING_REQURT_TIP));
  this->m_refreshButton->Move(10, this->geometry.height - 22);
  this->m_refreshButton->SetId(SEEKPARTY_BUTTON_OPEN_RECRUIT);
  this->AddChild(this->m_refreshButton);

  {
    std::string path = "유저인터페이스\\battle_field\\btn_help";
    this->m_tabButton = new UIBitmapButton();
    this->m_tabButton->SetBitmap((path + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_tabButton->SetBitmap((path + "_a.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_tabButton->SetBitmap((path + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_tabButton->SetSize(this->m_tabButton->BitmapWidth(), this->m_tabButton->BitmapHeight());
    this->m_tabButton->Move(this->geometry.width - 110, this->geometry.height - 24);
    this->m_tabButton->SetId(ID_HELP);
    this->AddChild(this->m_tabButton);
  }

  this->m_firstRow = 0;
  this->m_hoverIndex = -1;
  this->m_columnCount = 1;
  this->m_visibleRows = 5;
  this->m_scrollable = 0;
  this->unknown_01B4 = 0;
  this->InitRegionFilter();
  this->InitJobFilter();
  this->UpdateScrollBar();
}

// OFFSET: 0x0092DE90
// FUNCTION: fn_12675
void UISeekPartyListWnd::Paint() {
  this->DrawTitleBar(true, "", 0);
  if (this->m_minimized) {
    return;
  }

  {
    unsigned red;
    unsigned green;
    unsigned blue;
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    this->FillRegion(0, 17, this->geometry.width, this->geometry.height - 38, RGB(red, green, blue));
  }

  auto& partyBooking = g_session.m_partyBooking;
  if (partyBooking.m_entries.size() != 0) {
    int drawn = 0;
    int index = 0;
    int y = 120;
    for (auto it = partyBooking.m_entries.begin(), end = partyBooking.m_entries.end(); it != end; ++it, ++index) {
      if (index < this->m_firstRow * this->m_columnCount) {
        continue;
      }

      if (drawn >= 5) {
        break;
      }

      const PartyBookingEntry entry = it->second;
      const int row = index + 1;
      if (it->second.isEnd) {
        this->FillRegion(20, y + 4, 510, 40, 0xCECECE);
        if (row + 1 == static_cast<int>(partyBooking.m_entries.size())) {
          this->FillRegion(21, y + 5, 508, 38, 0xFFFFFF);
        } else {
          this->FillRegion(21, y + 5, 508, 39, 0xFFFFFF);
        }

        this->DrawBitmap(22, y + 6, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\more_info.bmp"))), false);
      } else {
        this->FillRegion(20, y + 4, 510, 40, 0xCECECE);
        if (row == static_cast<int>(partyBooking.m_entries.size())) {
          this->FillRegion(21, y + 5, 508, 38, 0xFFFFFF);
        } else {
          this->FillRegion(21, y + 5, 508, 39, 0xFFFFFF);
        }

        if (this->m_hoverIndex == index) {
          this->FillRegion(20, y + 4, 510, 40, 0xEF9C73);
        }

        this->DrawTextAt(22, y + 7, entry.time.c_str(), 0, 0, 12, 0, 0, 0);
        this->DrawTextAt(76, y + 7, this->ClipTextToWidth(entry.charName.c_str(), 130, 0, 12, 0), 0, 0, 12, 0, 0, 0);
        this->DrawTextAt(215, y + 7, entry.level.c_str(), 0, 0, 12, 0, 0, 0);
        this->DrawTextAt(280, y + 7, entry.location.c_str(), 0, 0, 12, 0, 0, 0);
        this->DrawTextAt(22, y + 27, entry.jobs.c_str(), 0, 0, 12, 0, 0, 0);
      }

      y += 40;
      ++drawn;
    }

    this->UpdateScrollBar();
  }

  this->DrawButtonBar(2, 0, 1);
}

// OFFSET: 0x009393E0
// FUNCTION: fn_12755
int UISeekPartyListWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {

  switch (message) {
  case UM_SETINFO:
    this->m_saved = reinterpret_cast<SeekPartyListWndInfo*>(argument1);
    if (!this->m_saved->IsValid()) {
      this->m_saved->Reset();
    }

    this->Move(this->m_saved->x, this->m_saved->y);
    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM, this->m_saved->width, this->m_saved->height, 0);
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    break;
  case UM_COMMAND:
    switch (argument1) {
    case ID_MINI:
      if (this->m_minimized) {
        this->Resize(this->geometry.width, this->m_restoreHeight);
      } else {
        this->m_restoreHeight = this->geometry.height;
        this->Resize(this->geometry.width, 17);
      }
      this->m_minimized = !this->m_minimized;
      this->Invalidate();
      break;
    case ID_CHARGE:
      this->Invalidate();
      break;
    case ID_HELP:
      g_windowMgr.EnsureWindow(WID_PARTYBOOKINGHELPWND);
      break;
    case ID_FIND:
    case SEEKPARTY_SEARCH_NEXT_PAGE: {
      PACKET_CZ_PARTY_BOOKING_REQ_SEARCH packet;
      packet.packetType = ID_CZ_PARTY_BOOKING_REQ_SEARCH;
      packet.level = static_cast<short>(std::atoi(this->m_searchEdit->Text()));
      std::string text(this->m_searchEdit->Text());
      for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '/' || text[i] > '9') {
          g_windowMgr.Confirm(LookupMessage(MSI_PARTY_BOOKING_ERR4), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          return 0;
        }
      }

      if (packet.level < 0 || packet.level > g_session.m_maxLevel) {
        char buffer[260];
        std::memset(buffer, 0, sizeof(buffer));
        StringFormat(buffer, sizeof(buffer), static_cast<std::size_t>(-1), LookupMessage(MSI_PARTY_BOOKING_ERR5R2), g_session.m_maxLevel);
        g_windowMgr.Confirm(buffer, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }

      if (this->m_region == 0) {
        packet.mapId = 0;
      } else {
        packet.mapId = static_cast<short>((this->m_region << 8) | this->m_mapIndex);
      }

      const int jobOffsets[9] = {0, 1, 5, 11, 24, 30, 37, 43, 56};
      if (this->m_jobCategory == 0) {
        packet.job = -1;
      } else {
        packet.job = static_cast<short>(jobOffsets[this->m_jobCategory] - 1 + this->m_jobIndex);
      }

      if (argument1 == ID_FIND) {
        if (this->m_filter.job== packet.job && this->m_filter.level== packet.level && this->m_filter.mapId== packet.mapId) {
          break;
        }
        packet.lastIndex = 0;
        g_session.m_partyBooking.Clear();
      } else if (argument1 == SEEKPARTY_SEARCH_NEXT_PAGE) {
        if (!g_session.m_partyBooking.m_lastPage) {
          g_session.m_partyBooking.FlushPending();
          break;
        }
        packet.lastIndex = g_session.m_partyBooking.m_lastIndex;
      }

      packet.pageSize = 10;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);

      this->m_filter.job = packet.job;
      this->m_filter.level = packet.level;
      this->m_filter.mapId = packet.mapId;

      std::string title(LookupMessage(MSI_PARTY_BOOKING_SEARCH));
      if (packet.level > 0) {
        const int level = packet.level;
        if (level > 135) {
          title = title + " Level: " + IntToString(packet.level, 0);
        } else {
          title = title + " Level: " + IntToString(packet.level, 0);
        }
      }

      if (this->m_region != 0) {
        title = title + " Map: " + this->m_regionCombo->GetSelectedText() + " " + this->m_mapCombo->GetSelectedText();
      }

      if (this->m_jobCategory != 0) {
        title = title + " Job: " + this->m_jobCombo->GetSelectedText();
      }

      this->m_title->SetTextFitted(title.c_str());

      g_session.m_partyBooking.SetFilter(this->m_filter.level, this->m_filter.mapId, this->m_filter.job);
      this->Invalidate();
      break;
    }
    case ID_WHISPER_PARTY_LEADER: {
      if (this->m_hoverIndex == -1) {
        break;
      }

      int index = 0;
      auto it = g_session.m_partyBooking.m_entries.begin();
      while (it != g_session.m_partyBooking.m_entries.end()) {
        if (index < this->m_firstRow * this->m_columnCount || index != this->m_hoverIndex) {
          it++;
          index++;
          continue;
        }

        const PartyBookingEntry entry = it->second;
        if (entry.isEnd) {
          this->SendMsg(nullptr, UM_COMMAND, SEEKPARTY_SEARCH_NEXT_PAGE, 0, 0, 0);
          g_session.m_partyBooking.EraseEntry(it->first);
        } else {
          const std::string leaderName = it->second.leaderName;
          if (leaderName != g_session.DecodePlayerName()) {
            g_windowMgr.SendNotice(UIM_MAKE_WHISPER_WINDOW, reinterpret_cast<std::intptr_t>(leaderName.c_str()), 0, 0, 0, 0);
          }
        }
        break;
      }
      break;
    }
    case ID_CLOSE:
      g_session.m_partyBooking.m_alarm = this->m_alarmCheck->geometry.state != CHECKBOX_UNCHECKED;
      g_windowMgr.CloseWindow(WID_SEEKPARTYLISTWND);
      break;
    default:
      break;
    }
    break;
  case UM_TEXT_LBTN_UP:
    if (argument1 != SEEKPARTY_BUTTON_OPEN_RECRUIT || g_windowMgr.CloseWindow(WID_SEEKPARTYMBWND)) {
      break;
    }
    g_windowMgr.EnsureWindow(WID_SEEKPARTYMBWND);
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_firstRow;
    int next;
    if (message == UM_SCROLLVERTPAGEUP) {
      next = previous - this->m_visibleRows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      next = previous + this->m_visibleRows - 1;
    } else {
      next = argument1 + previous;
    }

    this->m_firstRow = next;
    if (previous != next) {
      this->UpdateScrollBar();
      this->Invalidate();
      next = this->m_firstRow;
    }
    return next - previous;
  }
  case UM_COMBOBOX_SELECTED:
    if (sender == this->m_regionCombo) {
      this->SelectRegion(argument1 + 1);
      this->m_region = argument1;
    } else if (sender == this->m_mapCombo) {
      this->m_mapIndex = argument1;
    } else if (sender == this->m_jobCategoryCombo) {
      this->SelectJobCategory(argument1);
    } else if (sender == this->m_jobCombo) {
      this->m_jobIndex = argument1 + 1;
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  return 0;
}

// OFFSET: 0x009431D0
// FUNCTION: fn_12815
void UISeekPartyListWnd::NotifyNewAd() {
  if (this->m_alarmCheck->geometry.state != CHECKBOX_UNCHECKED) {
    g_soundMgr->PlayWave("party_alarm.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
    const char* message = LookupMessage(MSI_PARTY_BOOKING_NOTIFY);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF00, CHAT_MESSAGE_SEEK_PARTY, 0, 0);
  }
}

// OFFSET: 0x009435F0
// FUNCTION: fn_12825
bool UISeekPartyListWnd::MatchesFilter(PARTY_BOOKING_AD_INFO info) {
  if (
    (this->m_filter.level > 0 && (this->m_filter.level > info.detail.level || this->m_filter.level + 15 < info.detail.level)) ||
    (this->m_filter.mapId > 0 && this->m_filter.mapId != info.detail.mapId)
  ) {
    return false;
  }

  if (this->m_filter.job> 0) {
    for (int i = 0; i < 6; ++i) {
      if (this->m_filter.job== info.detail.job[i]) {
        return true;
      }
    }
    return false;
  }

  return true;
}

// OFFSET: 0x00933630
// FUNCTION: fn_12727
void UISeekPartyListWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    int step = this->m_visibleRows - 1;
    if (step > 3) {
      step = 3;
    }
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x0091BB10
// FUNCTION: fn_12607
int UISeekPartyListWnd::HitTestRow(int x, int y) {
  if (x > this->geometry.width - 20 || x < 20 || y < 120 || y > this->geometry.height - 30) {
    return -1;
  }

  const int row = (y - 120) / 40;
  int found = 0;
  int index = 0;
  for (auto it = g_session.m_partyBooking.m_entries.begin(); it != g_session.m_partyBooking.m_entries.end(); ++it, ++index) {
    if (index < this->m_firstRow * this->m_columnCount) {
      continue;
    }

    if (found == this->m_columnCount * row) {
      return index;
    }

    ++found;
  }

  return -1;
}

// OFFSET: 0x00930720
// FUNCTION: fn_12687
void UISeekPartyListWnd::OnLBtnDblClk(int x, int y) {
  if (y < 120) {
    return;
  }

  const int previous = this->m_hoverIndex;
  const int index = this->HitTestRow(x, y);
  this->m_hoverIndex = index;
  if (previous != index) {
    this->Invalidate();
  }

  this->SendMsg(nullptr, UM_COMMAND, ID_WHISPER_PARTY_LEADER, 0, 0, 0);
}

// OFFSET: 0x00931090
// FUNCTION: fn_12698
void UISeekPartyListWnd::OnLBtnDown(int x, int y) {
  if (y < 120) {
    UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  const int previous = this->m_hoverIndex;
  const int index = this->HitTestRow(x, y);
  this->m_hoverIndex = index;
  if (previous != index) {
    this->Invalidate();
  }
}

// OFFSET: 0x00933740
// FUNCTION: fn_12729
void UISeekPartyListWnd::UpdateScrollBar() {
  if (!this->m_scrollBar) {
    return;
  }

  const int count = g_session.m_partyBooking.m_entries.size();
  const int visible = this->m_visibleRows;
  const int rows = count / this->m_columnCount + (count % this->m_columnCount != 0 ? 1 : 0);

  int range = rows - visible;
  if (range < 0) {
    range = 0;
  }

  this->m_scrollable = range != 0;
  if (range != 0) {
    this->m_scrollBar->SetRange(range, visible, rows);
    if (this->m_firstRow < 0) {
      this->m_firstRow = 0;
    }
    if (this->m_firstRow > rows - this->m_visibleRows) {
      this->m_firstRow = rows - this->m_visibleRows;
    }
    this->m_scrollBar->SetPosition(this->m_firstRow);
  } else {
    this->m_firstRow = 0;
    this->m_scrollBar->SetRange(0, visible, rows);
  }

  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x00943F40
// FUNCTION: fn_12830
void UISeekPartyListWnd::InitRegionFilter() {
  struct RegionInfo {
    int id;
    const char* name;
  };
  struct MapInfo {
    int x;
    int y;
    const char* name;
    int red;
    int green;
    int blue;
  };

  g_session.m_hotkeyScript->HasTable("map_list");
  std::string regionName;

  int region = 1;
  for (;; ++region) {
    RegionInfo info = {};
    if (g_session.m_hotkeyScript->Call("queryRegionInfo", "d>ds", region, &info.id, &info.name)) {
      if (!info.name) {
        break;
      }

      this->m_regionCombo->AddOption(info.name, 0);
    }
  }

  g_session.m_hotkeyScript->HasTable("map_list");
  for (int current = 1; current < region; ++current) {
    MapInfo info = {};
    std::vector<SeekPartyMapEntry> maps;
    for (int index = 1;; ++index) {
      if (g_session.m_hotkeyScript->Call("queryMapInfo", "dd>ddsddd", current, index, &info.x, &info.y, &info.name, &info.red, &info.green, &info.blue)) {
        if (!info.name) {
          break;
        }

        SeekPartyMapEntry entry;
        entry.name = info.name;
        entry.color = RGB(info.red, info.green, info.blue);
        maps.push_back(SeekPartyMapEntry(entry));
      }
    }

    this->m_regionMaps.insert(std::pair<const int, std::vector<SeekPartyMapEntry>>(current, maps));
  }

  this->m_regionCombo->Select(0);
  this->SelectRegion(1);
}

// OFFSET: 0x00943830
// FUNCTION: fn_12829
void UISeekPartyListWnd::InitJobFilter() {
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_ALL_SELECT), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_1), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_2), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_3_1), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_3_2), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_1PLUS), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_2PLUS), 0);
  this->m_jobCategoryCombo->AddOption(LookupMessage(MSI_PARTY_BOOKING_TYPE_ETC), 0);

  int counts[9] = {0, 0, 6, 13, 6, 7, 6, 13, 8};
  int message = 0;
  this->m_jobOptions[0].push_back(std::string(LookupMessage(MSI_PARTY_BOOKING_ALL_SELECT)));

  for (int i = 0; i < 4; ++i) {
    this->m_jobOptions[1].push_back(std::string(LookupMessage(MSI_JOB_ATTACKER + i)));
  }

  for (int category = 2; category < 9; ++category) {
    for (int i = 0; i < counts[category]; ++i) {
      this->m_jobOptions[category].push_back(std::string(LookupMessage(MSI_JOB_SWORDMAN + message)));
      ++message;
    }
  }

  this->m_jobCategoryCombo->Select(0);
  this->SelectJobCategory(0);
}

// OFFSET: 0x00945CF0
// FUNCTION: fn_12836
void UISeekPartyListWnd::SelectRegion(int region) {
  this->m_mapCombo->Clear();

  auto it = this->m_regionMaps.find(region);
  if (it == this->m_regionMaps.end()) {
    return;
  }

  std::vector<SeekPartyMapEntry> maps = it->second;
  for (auto entryIt = maps.begin(), entryEnd = maps.end(); entryIt != entryEnd; ++entryIt) {
    SeekPartyMapEntry entry = *entryIt;
    this->m_mapCombo->AddOption(entry.name.c_str(), entry.color);
  }

  this->m_mapCombo->Select(0);
  this->m_mapIndex = 0;
  this->Invalidate();
}

// OFFSET: 0x00945FB0
// FUNCTION: fn_12837
void UISeekPartyListWnd::SelectJobCategory(int category) {
  if (category == this->m_jobCategory && this->m_jobCategory != 0) {
    return;
  }

  this->m_jobCombo->Clear();
  for (auto optionIt = this->m_jobOptions[category].begin(), optionEnd = this->m_jobOptions[category].end(); optionIt != optionEnd; ++optionIt) {
    const std::string& option = *optionIt;
    this->m_jobCombo->AddOption(option, 0);
  }

  this->m_jobCombo->Select(0);
  this->m_jobCategory = category;
  this->m_jobIndex = 1;
  this->Invalidate();
}

// OFFSET: 0x00911CD0
// FUNCTION: fn_12523
UISeekPartyListWnd::UISeekPartyListWnd()
    : UIFrameWnd(0), m_title(nullptr), m_levelLabel(nullptr), m_mapLabel(nullptr), m_jobLabel(nullptr), m_timeHeader(nullptr), m_nameHeader(nullptr),
      m_levelHeader(nullptr), m_mapHeader(nullptr), unknown_00D4(nullptr), m_footerText(nullptr), m_searchEdit(nullptr), m_regionCombo(nullptr),
      m_mapCombo(nullptr), m_jobCategoryCombo(nullptr), m_jobCombo(nullptr), m_alarmCheck(nullptr), m_findButton(nullptr), m_okButton(nullptr),
      m_chatButton(nullptr), m_scrollBar(nullptr), unknown_010C(), m_regionMaps(), m_jobOptions(), m_region(0), m_jobCategory(0), m_jobIndex(0),
      unknown_0194(0), m_menuItems(), m_restoreHeight(0), m_minimized(0) {
  this->unknown_01C1 = 1;
  this->m_filter.mapId = -5;
  this->m_filter.job = -5;
  this->m_filter.level = -5;
  this->m_filter.lastIndex = 0;
  this->m_filter.pageSize = 0;
  this->m_refreshButton = nullptr;
}

// OFFSET: 0x00914620
// FUNCTION: fn_45683
UISeekPartyListWnd::~UISeekPartyListWnd() {
}

namespace {
#pragma pack(push, 1)
struct PACKET_CZ_PARTY_BOOKING_REQ_REGISTER {
  /* 0000 */ short packetType;
  /* 0002 */ PARTY_BOOKING_DETAIL detail;
};
#pragma pack(pop)
}

// OFFSET: 0x009458B0
// FUNCTION: fn_12835
void UISeekPartyMBWnd::LoadRegionMaps() {
  struct RegionInfo {
    int id;
    const char* name;
  };
  struct MapInfo {
    int id;
    int level;
    const char* name;
    int red;
    int green;
    int blue;
  };

  g_session.m_hotkeyScript->HasTable("map_list");
  std::string unused;

  int regionCount = 2;
  for (;; ++regionCount) {
    RegionInfo regionInfo = {};
    if (g_session.m_hotkeyScript->Call("queryRegionInfo", "d>ds", regionCount, &regionInfo.id, &regionInfo.name)) {
      if (!regionInfo.name) {
        break;
      }
      this->m_regionCombo->AddOption(regionInfo.name, 0);
    }
  }

  g_session.m_hotkeyScript->HasTable("map_list");
  for (int region = 2; region < regionCount; ++region) {
    MapInfo mapInfo = {};
    std::vector<SeekPartyMapEntry> maps;
    for (int index = 1;; ++index) {
      if (
        g_session.m_hotkeyScript->Call(
          "queryMapInfo", "dd>ddsddd", region, index, &mapInfo.id, &mapInfo.level, &mapInfo.name, &mapInfo.red, &mapInfo.green, &mapInfo.blue
        )
      ) {
        if (!mapInfo.name) {
          break;
        }
        SeekPartyMapEntry option;
        option.name = mapInfo.name;
        option.color = RGB(mapInfo.red, mapInfo.green, mapInfo.blue);
        maps.push_back(SeekPartyMapEntry(option));
      }
    }
    this->m_regionMaps.insert({region, maps});
  }

  this->m_regionCombo->Select(0);
  this->SendMsg(this->m_regionCombo, UM_COMBOBOX_SELECTED, 0, 0, 0, 0);
}

// OFFSET: 0x00945E60
// FUNCTION: fn_46632
void UISeekPartyMBWnd::FillMapCombo(int region) {
  this->m_mapCombo->Clear();

  auto found = this->m_regionMaps.find(region);
  if (found == this->m_regionMaps.end()) {
    return;
  }
  const std::vector<SeekPartyMapEntry> entries = found->second;
  for (auto it = entries.begin(), end = entries.end(); it != end; ++it) {
    SeekPartyMapEntry entry = *it;
    this->m_mapCombo->AddOption(entry.name.c_str(), entry.color);
  }
}

// OFFSET: 0x00939EE0
// FUNCTION: fn_12756
int UISeekPartyMBWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {

  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      for (int i = 0; i < 6; ++i) {
        this->m_registration.detail.job[i] = -1;
      }

      int count = 0;
      for (int category = 0; category < 8; ++category) {
        std::map<unsigned short, UICheckBox*>& checks = this->m_jobChecks[category];
        auto it = checks.begin();
        auto end = checks.end();
        if (it == end) {
          break;
        }

        for (; it != end; ++it) {
          if (it->second->geometry.state) {
            if (count < 6) {
              this->m_registration.detail.job[count] = it->first;
            }
            ++count;
          }
        }
      }

      if (count == 0) {
        g_windowMgr.Confirm(LookupMessage(MSI_PARTY_BOOKING_ERR2), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }

      if (count > 6) {
        char text[100];
        std::memset(text, 0, sizeof(text));
        std::sprintf(text, LookupMessage(MSI_PARTY_BOOKING_ERR3), count);
        g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }

      std::string level(this->m_levelEdit->Text());
      for (unsigned int i = 0; i < level.size(); ++i) {
        if (level[i] < '/' || level[i] > '9') {
          g_windowMgr.Confirm(LookupMessage(MSI_PARTY_BOOKING_ERR4), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          return 0;
        }
      }

      this->m_registration.detail.level = static_cast<short>(std::atoi(this->m_levelEdit->Text()));
      g_session.m_partyBookingLevelLimit = this->m_registration.detail.level;
      const int maximum = g_session.m_maxLevel;
      if (this->m_registration.detail.level >= 1 && this->m_registration.detail.level <= maximum) {
        this->m_registration.detail.mapId = static_cast<short>((this->m_region + 1) * 256 | this->m_mapIndex);
        if (!g_windowMgr.CloseWindow(WID_SEEKPARTYWND)) {
          PACKET_CZ_PARTY_BOOKING_REQ_REGISTER packet;
          packet.packetType = ID_CZ_PARTY_BOOKING_REQ_REGISTER;
          packet.detail = this->m_registration.detail;
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        }
      } else {
        char text[260];
        std::memset(text, 0, sizeof(text));
        const char* format = LookupMessage(MSI_PARTY_BOOKING_ERR5R2);
        StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), format, maximum);
        g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      break;
    }
    case ID_MINI:
      if (this->m_minimized) {
        this->Resize(this->geometry.width, this->m_restoreHeight);
      } else {
        this->m_restoreHeight = this->geometry.height;
        this->Resize(this->geometry.width, 17);
      }

      this->m_minimized = !this->m_minimized;
      this->Invalidate();
      break;
    case ID_CANCEL:
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_SEEKPARTYMBWND);
      g_windowMgr.CloseWindow(WID_JOBLISTWND);
      break;
    }
    break;
  case UM_SETINFO:
    this->m_saved = reinterpret_cast<SeekPartyMBWndInfo*>(a);
    if (!this->m_saved->IsValid()) {
      this->m_saved->Reset();
    }

    this->Move(this->m_saved->x, this->m_saved->y);
    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM, this->m_saved->width, this->m_saved->height, 0);
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    break;
  case UM_COMBOBOX_SELECTED:
    if (sender == this->m_regionCombo) {
      this->FillMapCombo(a + 2);

      this->m_region = static_cast<short>(a);
      this->m_mapCombo->Select(0);
      this->m_mapIndex = 0;
    } else if (sender == this->m_mapCombo) {
      this->m_mapIndex = static_cast<short>(a);
    } else if (sender == this->m_jobCategoryCombo) {
      this->ShowJobCategory(a);
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x00944370
// FUNCTION: fn_12831
void UISeekPartyMBWnd::CreateJobChecks() {
  int counts[8] = {4, 6, 13, 6, 7, 6, 13, 8};
  int message = 0;
  int starts[8] = {1, 5, 11, 24, 30, 37, 43, 56};

  for (int i = 0; i < 4; ++i) {
    UICheckBox* check = new UICheckBox();
    check->SetSize(110, 12);
    const int job = i + 1;
    check->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_JOB_ATTACKER + (job - 1)));
    if (i < 8) {
      check->Move(54, 99 + i * 25);
    } else {
      check->Move(180, 99 + (i - 8) * 25);
    }
    check->SetChecked(CHECKBOX_UNCHECKED);
    check->SetHidden(true);
    check->m_disabled = 1;
    this->AddChild(check);
    this->m_jobChecks[0].insert({job, check});
  }

  for (int category = 1; category < 8; ++category) {
    for (int i = 0; i < counts[category]; ++i) {
      UICheckBox* check = new UICheckBox();
      check->SetSize(110, 12);
      check->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_JOB_SWORDMAN + message));
      if (i < 8) {
        check->Move(54, 99 + i * 25);
      } else {
        check->Move(180, 99 + (i - 8) * 25);
      }
      check->SetChecked(CHECKBOX_UNCHECKED);
      check->SetHidden(true);
      check->m_disabled = 1;
      this->AddChild(check);
      this->m_jobChecks[category].insert({starts[category] + i, check});
      ++message;
    }
  }

  this->ShowJobCategory(0);
}

