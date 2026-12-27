#include "UI/Guild/UIGuild_Storage_Log.h"
#include "Client/Session/Session.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/WindowManagerWindows.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// OFFSET: 0x009469D0
// FUNCTION: fn_12849
UIGuild_Storage_Log::UIGuild_Storage_Log() : UIFrameWnd(0) {
  this->m_category = 0;
  this->m_offset = 0;
  this->m_row = 1;
  this->m_logTextHeight = 0;
  const auto initCounts = [this]() {
    const int first = static_cast<int>(g_session.guildStorageAllLogs.size());
    this->m_categoryCounts[0] = first;
    const int second = static_cast<int>(g_session.guildStorageDepositLogs.size());
    this->m_categoryCounts[1] = second;
    const int third = static_cast<int>(g_session.guildStorageWithdrawLogs.size());
    this->m_page = 1;
    this->m_categoryCounts[2] = third;
    this->m_pageCounts[0] = (first + 9) / 10;
    this->m_pageCounts[1] = (second + 9) / 10;
    this->m_pageCounts[2] = (third + 9) / 10;
  };
  initCounts();
}

// OFFSET: 0x00947700
// FUNCTION: fn_51108
UIGuild_Storage_Log::~UIGuild_Storage_Log() {
  this->m_category = 0;
  g_session.guildStorageAllLogs.clear();
  g_session.guildStorageDepositLogs.clear();
  g_session.guildStorageWithdrawLogs.clear();
  this->m_operations.clear();
  this->m_offset = 0;
  this->m_row = 1;
  this->m_logTextHeight = 0;
  this->m_page = 1;
  for (int i = 0; i < 3; ++i) {
    this->m_pageCounts[i] = 1;
  }
}

// INLINED
static unsigned PreviousOffset(int row, const unsigned& offset) {
  if (row == 11) {
    return std::max(0u, offset - 20);
  }
  return std::max(0u, offset - offset % 10 - 10);
}

// OFFSET: 0x00950450
// FUNCTION: fn_12941
int UIGuild_Storage_Log::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  const auto select = [this](int category) {
    this->m_category = category;
    this->m_page = 1;
    this->m_row = 1;
    this->m_logTextHeight = 0;
    this->m_offset = 0;
  };
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_GUILD_STORAGE_LOG);
      break;

    case ID_NEXT: {
      const unsigned page = this->m_page;
      if (this->m_category == 0) {
        if (page >= this->m_pageCounts[0]) {
          break;
        }
      } else if (this->m_category == 1) {
        if (page >= this->m_pageCounts[1]) {
          break;
        }
      } else if (page >= this->m_pageCounts[2]) {
        break;
      }

      this->m_row = 1;
      this->m_page = page + 1;
      this->m_logTextHeight = 0;
      this->m_operations.clear();
      this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
      return 0;
    }

    case ID_PREV: {
      const unsigned page = this->m_page;
      if (page > 1) {
        const int row = this->m_row;
        this->m_row = 1;
        this->m_logTextHeight = 0;

        this->m_offset = PreviousOffset(row, this->m_offset);
        this->m_page = std::max(1u, page - 1);
        this->m_operations.clear();
        this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
        return 0;
      }
      break;
    }
    }

    return 0;

  case UM_TAB:
    select(a);
    this->m_operations.clear();
    this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
    return 0;

  case UM_REFRESH:
    for (int i = 0; i < 10; ++i) {
      this->m_itemTexts[i]->SetText("", 0);
      this->m_countTexts[i]->SetText("", 0);
      this->m_userTexts[i]->SetText("", 0);
      this->m_timeTexts[i]->SetText("", 0);
    }

    this->Invalidate();
    return 0;

  default:
    return this->UIWindow::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x00948FE0
// FUNCTION: fn_12883
void UIGuild_Storage_Log::FillRows() {
  const unsigned page = this->m_page;
  char pages[10];
  pages[9] = pages[8] = 0;
  std::memset(pages, 0, 8);
  if (this->m_category == 0) {
    std::sprintf(pages, "%02d / %02d", page, this->m_pageCounts[0]);
    this->DrawTextAt(175, 228, pages, 0, 0, 12, 0, 0, 0);
    {
  auto it = g_session.guildStorageAllLogs.begin();
  char number[256];
  std::memset(number, 0, 255);
  for (; it != g_session.guildStorageAllLogs.end(); ++this->m_row, ++it, ++this->m_offset) {
    if (static_cast<unsigned>(this->m_row) >= 11 || this->m_offset >= this->m_categoryCounts[0]) {
      break;
    }

    std::string itemName;
    itemName = g_session.guildStorageAllLogs[this->m_offset].itemName;
    this->m_operations.push_back(g_session.guildStorageAllLogs[this->m_offset].operation);
    _itoa(g_session.guildStorageAllLogs[this->m_offset].quantity, number, 10);

    if (g_session.guildStorageAllLogs[this->m_offset].category == 1) {
      this->m_itemTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_countTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_userTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_timeTexts[this->m_row - 1]->SetColor(255, 0, 0);
    } else {
      this->m_itemTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_countTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_userTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_timeTexts[this->m_row - 1]->SetColor(0, 0, 0);
    }

    this->m_itemTexts[this->m_row - 1]->SetTextFitted(itemName.c_str());
    this->m_countTexts[this->m_row - 1]->SetTextFitted(number);
    this->m_userTexts[this->m_row - 1]->SetTextFitted(g_session.guildStorageAllLogs[this->m_offset].characterName);
    this->m_timeTexts[this->m_row - 1]->SetTextFitted(g_session.guildStorageAllLogs[this->m_offset].timestamp);
    this->m_logTextHeight += 15;
  }
    }
  } else if (this->m_category == 1) {
    if (this->m_pageCounts[1] == 0) {
      std::sprintf(pages, "%02d / 01", page);
    } else {
      std::sprintf(pages, "%02d / %02d", page, this->m_pageCounts[1]);
    }
    this->DrawTextAt(175, 228, pages, 0, 0, 12, 0, 0, 0);
    {
  auto it = g_session.guildStorageDepositLogs.begin();
  char number[256];
  std::memset(number, 0, 255);
  for (; it != g_session.guildStorageDepositLogs.end(); ++this->m_row, ++it, ++this->m_offset) {
    if (static_cast<unsigned>(this->m_row) >= 11 || this->m_offset >= this->m_categoryCounts[1]) {
      break;
    }

    std::string itemName;
    itemName = g_session.guildStorageDepositLogs[this->m_offset].itemName;
    this->m_operations.push_back(g_session.guildStorageDepositLogs[this->m_offset].operation);
    _itoa(g_session.guildStorageDepositLogs[this->m_offset].quantity, number, 10);

    if (g_session.guildStorageDepositLogs[this->m_offset].category == 1) {
      this->m_itemTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_countTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_userTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_timeTexts[this->m_row - 1]->SetColor(255, 0, 0);
    } else {
      this->m_itemTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_countTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_userTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_timeTexts[this->m_row - 1]->SetColor(0, 0, 0);
    }

    this->m_itemTexts[this->m_row - 1]->SetTextFitted(itemName.c_str());
    this->m_countTexts[this->m_row - 1]->SetTextFitted(number);
    this->m_userTexts[this->m_row - 1]->SetTextFitted(g_session.guildStorageDepositLogs[this->m_offset].characterName);
    this->m_timeTexts[this->m_row - 1]->SetTextFitted(g_session.guildStorageDepositLogs[this->m_offset].timestamp);
    this->m_logTextHeight += 15;
  }
    }
  } else {
    if (this->m_pageCounts[2] == 0) {
      std::sprintf(pages, "%02d / 01", page);
    } else {
      std::sprintf(pages, "%02d / %02d", page, this->m_pageCounts[2]);
    }
    this->DrawTextAt(175, 228, pages, 0, 0, 12, 0, 0, 0);
    {
  auto it = g_session.guildStorageWithdrawLogs.begin();
  char number[256];
  std::memset(number, 0, 255);
  for (; it != g_session.guildStorageWithdrawLogs.end(); ++this->m_row, ++it, ++this->m_offset) {
    if (static_cast<unsigned>(this->m_row) >= 11 || this->m_offset >= this->m_categoryCounts[2]) {
      break;
    }

    std::string itemName;
    itemName = g_session.guildStorageWithdrawLogs[this->m_offset].itemName;
    this->m_operations.push_back(g_session.guildStorageWithdrawLogs[this->m_offset].operation);
    _itoa(g_session.guildStorageWithdrawLogs[this->m_offset].quantity, number, 10);

    if (g_session.guildStorageWithdrawLogs[this->m_offset].category == 1) {
      this->m_itemTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_countTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_userTexts[this->m_row - 1]->SetColor(255, 0, 0);
      this->m_timeTexts[this->m_row - 1]->SetColor(255, 0, 0);
    } else {
      this->m_itemTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_countTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_userTexts[this->m_row - 1]->SetColor(0, 0, 0);
      this->m_timeTexts[this->m_row - 1]->SetColor(0, 0, 0);
    }

    this->m_itemTexts[this->m_row - 1]->SetTextFitted(itemName.c_str());
    this->m_countTexts[this->m_row - 1]->SetTextFitted(number);
    this->m_userTexts[this->m_row - 1]->SetTextFitted(g_session.guildStorageWithdrawLogs[this->m_offset].characterName);
    this->m_timeTexts[this->m_row - 1]->SetTextFitted(g_session.guildStorageWithdrawLogs[this->m_offset].timestamp);
    this->m_logTextHeight += 15;
  }
    }
  }
}

// OFFSET: 0x0094D290
// FUNCTION: fn_12904
void UIGuild_Storage_Log::Paint() {
  this->DrawTitleBar(true, LookupMessage(MSI_GUILD_STORAGE_LOG_WND_NAME), 0);
  this->DrawPanelBackground(17, 0, "");
  this->DrawButtonBar(2, 0, 1);
  CBitmapRes* out = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\out.bmp")));
  CBitmapRes* in = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\in.bmp")));

  for (int tab = 0; tab < static_cast<int>(this->m_tabs->labels.size()); ++tab) {
    UITabControl* tabs = this->m_tabs;
    tabs->colors[tab] = 0xFFFFFFFF;
    tabs->Invalidate();
  }
  UITabControl* tabs = this->m_tabs;
  tabs->colors[this->m_category] = 0xC89623;
  tabs->Invalidate();

  this->DrawTextAt(234, 23, LookupMessage(MSI_GUILD_STORAGE_LOG_CAUTION), 0, 0, 11, 0xFF, 0, 0);
  this->DrawTextAt(6, 47, LookupMessage(MSI_GUILD_STORAGE_ITEM_IN_OUT), 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(70, 47, LookupMessage(MSI_GUILD_STORAGE_ITEM), 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(150, 47, LookupMessage(MSI_GUILD_STORAGE_ITEM_COUNT), 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(200, 47, LookupMessage(MSI_GUILD_STORAGE_USER_NAME), 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(320, 47, LookupMessage(MSI_GUILD_STORAGE_LOG_TIME), 0, 0, 12, 0, 0, 0);
  this->FillRows();

  int row = 0;
  for (auto it = this->m_operations.begin(); it != this->m_operations.end(); ++it, ++row) {
    this->DrawBitmap(6, 60 + 15 * row, *it != 1 ? out : in, true);
  }
}
