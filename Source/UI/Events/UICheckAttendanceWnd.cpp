#include "UI/Window/WindowId.h"
#include "UI/Buttons/ButtonState.h"
#include "Client/Mode/ModeMessage.h"
#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Events/UICheckAttendanceWnd.h"

#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Events/CheckAttendanceMgr.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Render/Renderer.h"
#include "Render/Projection/ScreenRectangle.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <windows.h>
#include <shellapi.h>
#include <timeapi.h>
#include <algorithm>
#include <cstring>
#include <ctime>
#include <list>
#include <string>

struct CheckAttendanceRequestPacket {
  /* 0000 */ std::int16_t id;
};

// OFFSET: 0x007DCF20
// FUNCTION: fn_45756
bool UICheckAttendanceWnd_Banner::HasEntries() const {
  return this->m_entries.size() != 0;
}

// OFFSET: 0x007DC6B0
// FUNCTION: fn_09631
UICheckAttendanceWnd::UICheckAttendanceWnd()
    : UIFrameWnd(0), m_blinking(0), m_checkedDays(0), m_daysLeft(0),
      m_highlight(0), m_notice(nullptr) {
  this->m_rewardCount = static_cast<int>(g_checkAttendanceMgr->m_rewards.size());
}

// OFFSET: 0x007DC9B0
// FUNCTION: fn_45754
UICheckAttendanceWnd::~UICheckAttendanceWnd() {
}

// OFFSET: 0x007DCBD0
// FUNCTION: fn_09636
void UICheckAttendanceWnd_Banner::AddBanner(std::string image, std::string url, int action, int argument) {
  AttendanceBanner entry{image, url, action, argument};
  this->m_entries.push_back(entry);
}

// OFFSET: 0x007DCCE0
// FUNCTION: fn_09637
void UICheckAttendanceWnd::VisitChildren() {
  CTexture* texture = g_texMgr.Load("유저인터페이스\\check_attendance\\bt_slot_off.tga", 0, false, true, false);
  for (int day = 0; day < this->m_checkedDays; ++day) {
    if (texture == nullptr) {
      continue;
    }

    if (day == this->m_checkedDays - 1 && this->m_blinking == 0) {
      texture = g_texMgr.Load("유저인터페이스\\check_attendance\\bt_slot_complete.tga", 0, false, true, false);
    }

    const int bannerHeight = this->BannerHeight();
    DrawTextureRegion(
      static_cast<float>(this->geometry.x + (day % 5) * 62 + 26),
      static_cast<float>(bannerHeight + 95 + (day / 5) * 64 + this->geometry.y), static_cast<float>(texture->Width()),
      static_cast<float>(texture->Height()), 0xFFFFFFFF, texture
    );
  }
}

// OFFSET: 0x007DCE60
// FUNCTION: fn_09638
int UICheckAttendanceWnd::SlotAt(int x, int y) {
  const int top = this->BannerHeight() + 95;
  if (x < 26 || x > 332 || y < top || top + 252 < y) {
    return -1;
  }

  if ((x - 26) % 62 > 58) {
    return -1;
  }
  if ((y - top) % 64 > 60) {
    return -1;
  }
  return ((y - top) / 64) % 4 * 5 + ((x - 26) / 62) % 5;
}

// OFFSET: 0x007DC750
// FUNCTION: fn_45753
UICheckAttendanceWnd_Banner::UICheckAttendanceWnd_Banner()
    : UIWindow(0), m_current(0), m_lastSwitch(timeGetTime()) {
}

// OFFSET: 0x007DCA00
// FUNCTION: fn_45755
UICheckAttendanceWnd_Banner::~UICheckAttendanceWnd_Banner() {
}

namespace {
// INLINED
inline void SetButtonText(UIBmpTextButton* button, std::string value) {
  button->text = value;
  button->Invalidate();
}
}

// OFFSET: 0x007DCF50
// FUNCTION: fn_09639
void UICheckAttendanceWnd::OnCreate(int, int) {
  tm end;
  end.tm_mday = g_checkAttendanceMgr->m_endDate;
  end.tm_hour = 15;
  end.tm_min = 0;
  end.tm_sec = 0;
  end.tm_year = end.tm_mday / 10000 - 1900;
  end.tm_mon = end.tm_mday % 10000 / 100 - 1;
  end.tm_mday = end.tm_mday % 100;
  __time32_t now;
  _time32(&now);
  __time32_t remaining = _mktime32(&end) - now;
  this->m_daysLeft = remaining > 0 ? _localtime32(&remaining)->tm_yday : 0;

  this->m_notice = new UIBmpTextButton();
  this->m_notice->SetBitmap("유저인터페이스\\check_attendance\\bt_ok_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_notice->SetBitmap("유저인터페이스\\check_attendance\\bt_ok_normal.bmp", BUTTON_STATE_HOVER, 0);
  this->m_notice->SetBitmap("유저인터페이스\\check_attendance\\bt_ok_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_notice->SetSize(this->m_notice->BitmapWidth(), this->m_notice->BitmapHeight());
  SetButtonText(this->m_notice, LookupMessage(MSI_CLOSE));
  this->m_notice->AddTextStyle(BUTTON_STATE_NORMAL, 14, 0x313131, 1, 1, -1000, -1000);
  this->m_notice->AddTextStyle(BUTTON_STATE_HOVER, 14, 0x313131, 1, 1, -1000, -1000);
  this->m_notice->AddTextStyle(BUTTON_STATE_PRESSED, 14, 0x313131, 1, 1, -1000, -1000);
  this->m_notice->Move(170, 376);
  this->m_notice->SetId(ID_CLOSE);
  this->AddChild(this->m_notice);

  this->m_banner = new UICheckAttendanceWnd_Banner();
  this->m_banner->SetSize(441, 41);
  this->m_banner->Move(this->geometry.width / 2 - this->m_banner->geometry.width / 2, 85);
  this->AddChild(this->m_banner);
}

namespace {
// INLINED
inline void DrawDayLabel(UIWindow* window, int x, int y, int day) {
  window->DrawCenteredText(x, y, FormatOwnedString(LookupMessage(MSI_CHECK_ATTENDANCE_DATE_COUNT), day).c_str(), 58, 0, 12, 0xA44F3B, 1);
}
}

// OFFSET: 0x007DD2E0
// FUNCTION: fn_09640
void UICheckAttendanceWnd::Paint() {

  if (this->m_banner->HasEntries()) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\check_attendance\\attendance_bg_ad.bmp"))), false);
  } else {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\check_attendance\\attendance_bg.bmp"))), false);
  }

  this->DrawCenteredText(
    0, 41, FormatOwnedString(LookupMessage(MSI_CHECK_ATTENDANCE_REWARD), g_session.m_serverName.c_str()).c_str(), this->geometry.width, 0, 13, 0x203F66, 1
  );

  const int start = g_checkAttendanceMgr->m_startDate;
  const int startMonth = start % 10000 / 100;
  const int end = g_checkAttendanceMgr->m_endDate;
  const int startDay = start % 100;
  const int endMonth = end % 10000 / 100;
  const int endDay = end % 100;
  this->DrawCenteredText(
    0, 70, FormatOwnedString(LookupMessage(MSI_CHECK_ATTENDANCE_DATE_INFO), startMonth, startDay, endMonth, endDay).c_str(), this->geometry.width, 0, 12,
    0x3950A4, 1
  );

  int bannerHeight = 0;
  if (this->m_banner->HasEntries()) {
    bannerHeight = 42;
  }
  this->DrawCenteredText(345, bannerHeight + 289, LookupMessage(MSI_CHECK_ATTENDANCE_DDAY), 109, 0, 14, 0x595939, 1);
  if (this->m_daysLeft > 0) {
    this->DrawCenteredText(368, bannerHeight + 309, IntToString(this->m_daysLeft, 0).c_str(), 54, 0, 22, 0xFFFFFF, 1);
  }
  this->DrawCenteredText(425, bannerHeight + 318, LookupMessage(MSI_DATE_DAY), 0, 0, 12, 0x595939, 1);

  {
    std::string message;
    if (this->m_blinking == 1) {
      message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_CHECK_ATTENDANCE_CHECK_BEFORE), this->m_checkedDays + 1));
    } else {
      message = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_CHECK_ATTENDANCE_CHECK_AFTER), this->m_checkedDays));
    }

    if (!message.empty()) {
      std::list<std::string> lines;
      this->WrapText(message, &lines, 112, 0, 12, 1);
      const int top = static_cast<int>((77 - lines.size() * 15) * 0.5 + 95);
      int i = 0;
      for (auto it = lines.begin(); it != lines.end(); ++it, ++i) {
        this->DrawCenteredText(343, bannerHeight + (std::max(i - 1, 0) + i * 4) * 3 + top, it->c_str(), 112, 0, 12, 0x613CA5, 1);
      }
    }
  }

  if (this->m_blinking == 1) {
    CBitmapRes* slot = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\check_attendance\\bt_slot_a.bmp")));
    switch (this->m_highlight) {
    case BUTTON_STATE_NORMAL:
      slot = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\check_attendance\\bt_slot_a.bmp")));
      break;
    case BUTTON_STATE_HOVER:
      slot = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\check_attendance\\bt_slot_b.bmp")));
      break;
    case BUTTON_STATE_PRESSED:
      slot = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\check_attendance\\bt_slot_press.bmp")));
      break;
    }
    this->DrawBitmap(this->m_checkedDays % 5 * 62 + 26, this->m_checkedDays / 5 * 64 + 95 + bannerHeight, slot, true);
  }

  for (int index = 0; index < this->m_rewardCount; ++index) {
    const int day = index + 1;
    ITEM_INFO item;
    item.SetItemId(g_checkAttendanceMgr->GetReward(day).first);
    item.quantity = g_checkAttendanceMgr->GetReward(day).second;
    g_checkAttendanceMgr->GetReward(day);

    const int y = index / 5 * 64;
    const int x = index % 5 * 62;
    this->DrawItemAndQuantity(x + 43, y + 109 + bannerHeight, item, 1, 0);
    DrawDayLabel(this, x + 26, y + 140 + bannerHeight, day);
  }
}

// OFFSET: 0x007DDA90
// FUNCTION: fn_09641
void UICheckAttendanceWnd_Banner::Paint() {
  if (this->HasEntries()) {
    this->DrawBitmap(
      0, 0,
      static_cast<CBitmapRes*>(
        ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\check_attendance\\" + this->m_entries[this->m_current].image).c_str()))
      ),
      false
    );
  }
}

// OFFSET: 0x007DDBB0
// FUNCTION: fn_09642
void UICheckAttendanceWnd::OnLBtnDown(int x, int y) {
  if (this->SlotAt(x, y) == this->m_checkedDays) {
    this->m_highlight = 2;
    this->Invalidate();
  }
}

// OFFSET: 0x007DDBF0
// FUNCTION: fn_09643
void UICheckAttendanceWnd::OnLBtnUp(int x, int y) {
  const int slot = this->SlotAt(x, y);
  if (slot == this->m_checkedDays) {
    this->SendMsg(nullptr, UM_COMMAND, ID_OK, slot, 0, 0);
  }
}

// OFFSET: 0x007DDC30
// FUNCTION: fn_09644
void UICheckAttendanceWnd_Banner::OnLBtnUp(int x, int y) {
  const std::string url = this->m_entries[this->m_current].url;
  if (!url.empty()) {
    ShellExecuteA(nullptr, "OPEN", url.c_str(), url.c_str(), nullptr, SW_SHOW);
    return;
  }

  if (g_windowMgr.LookupWindow(static_cast<WindowId>(this->m_entries[this->m_current].action))) {
    return;
  }

  if (this->m_current < this->m_entries.size()) {
    const AttendanceBanner& entry = this->m_entries[this->m_current];
    if (entry.action == 318) {
      g_modeMgr.currentMode->SendMsg(MM_REQUEST_CASH_SHOP, entry.argument, 0, 0, 0);
    } else {
      g_windowMgr.EnsureWindow(entry.action);
    }
  }
}

// OFFSET: 0x007DDD70
// FUNCTION: fn_09645
void UICheckAttendanceWnd::OnMouseHover(int x, int y) {
  const int slot = this->SlotAt(x, y);
  if (slot < 0 || slot >= this->m_rewardCount) {
    return;
  }

  ITEM_INFO item;
  item.SetItemId(g_checkAttendanceMgr->GetReward(slot + 1).first);
  item.identified = 1;

  char name[260];
  std::memset(name, 0, sizeof(name));
  int capacity = sizeof(name);
  item.GetIdDisplayName(name, capacity, 0);
  if (std::strlen(name) != 0) {
    int tipX = 0;
    int tipY = -20;
    this->ToScreen(tipX, tipY);
    const int screenY = tipY + y;
    const int screenX = tipX + x;
    g_modeMgr.currentMode->ShowTooltip(name, screenX, screenY, 0xFFFFFFFFu, 0, 1);
  }
}

// OFFSET: 0x007DDEF0
// FUNCTION: fn_09646
void UICheckAttendanceWnd_Banner::ResetCursor(int, int) {
  g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
}

// OFFSET: 0x007DDF00
// FUNCTION: fn_09647
void UICheckAttendanceWnd::OnProcess() {
  if (this->m_blinking != 0) {
    const int highlight = timeGetTime() / 100 & 1;
    if (this->m_highlight != 2 && this->m_highlight != highlight) {
      this->m_highlight = highlight;
      this->Invalidate();
    }
  }
}

// OFFSET: 0x007DDF50
// FUNCTION: fn_09648
void UICheckAttendanceWnd_Banner::OnProcess() {
  if (this->m_lastSwitch + 5000 < timeGetTime()) {
    const unsigned int next = this->m_current + 1 < this->m_entries.size() ? this->m_current + 1 : 0;
    this->SendMsg(this->m_buttons[next], UM_COMMAND, ID_RADIOBTN, 0, 0, 0);
  }
}

// OFFSET: 0x007DDFC0
// FUNCTION: fn_09649
void UICheckAttendanceWnd::OnRBtnDown(int x, int y) {
  const int slot = this->SlotAt(x, y);
  if (slot < 0 || slot >= this->m_rewardCount) {
    return;
  }

  if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)) {
    ITEM_INFO item;
    CCheckAttendanceMgr* manager = g_checkAttendanceMgr;
    item.SetItemId(manager->GetReward(slot + 1).first);
    item.identified = 1;
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x007DE0C0
// FUNCTION: fn_09650
void UICheckAttendanceWnd_Banner::CreateButtons() {
  if (this->m_entries.size() > 1) {
    int index = 0;
    for (auto it = this->m_entries.begin(); it != this->m_entries.end(); ++it) {
      UIBmpRadioBtn* button = new UIBmpRadioBtn();
      button->SetBitmap("유저인터페이스\\check_attendance\\btn_ad_off.bmp", BUTTON_STATE_NORMAL);
      button->SetBitmap("유저인터페이스\\check_attendance\\btn_ad_off.bmp", BUTTON_STATE_HOVER);
      button->SetBitmap("유저인터페이스\\check_attendance\\btn_ad_on.bmp", BUTTON_STATE_PRESSED);
      button->Move(this->geometry.width + (index - static_cast<int>(this->m_entries.size())) * 12 - 12, 41);
      button->SendMsg(this, UM_SETSTATE, index == static_cast<int>(this->m_current), 0, 0, 0);
      this->AddChild(button);
      this->m_buttons.emplace_back(button);
      ++index;
    }
    this->Invalidate();
  }
}

// OFFSET: 0x007DE250
// FUNCTION: fn_09651
int UICheckAttendanceWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SETINFO:
    if (g_session.m_hotkeyScript->Call("set_checkAttendance_banner", "") == true) {
      this->m_banner->CreateButtons();
    }
    if (this->m_banner->HasEntries()) {
      this->m_banner->Show(WINDOW_VISIBLE);
      this->Resize(488, 455);
      this->m_notice->Move(170, 418);
    } else {
      this->m_banner->Show(WINDOW_HIDDEN);
      this->Resize(488, 413);
      this->m_notice->Move(170, 376);
    }
    this->m_checkedDays = argument1 / 10;
    this->m_blinking = argument1 == this->m_checkedDays * 10;
    if (this->m_rewardCount <= this->m_checkedDays) {
      this->m_blinking = false;
    }
    this->Invalidate();
    break;
  case UM_COMMAND:
    switch (argument1) {
    case ID_OK:
      if (this->m_blinking) {
        CheckAttendanceRequestPacket packet = {0xAEF};
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      }
      break;
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_CHECKATTENDANCEWND);
      break;
    }
  }
  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x007DE460
// FUNCTION: fn_09652
int UICheckAttendanceWnd_Banner::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message == UM_COMMAND && argument1 == ID_RADIOBTN) {
    for (unsigned int index = 0; index < this->m_buttons.size(); ++index) {
      if (sender == this->m_buttons[index]) {
        this->m_buttons[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        this->m_current = index;
      } else {
        this->m_buttons[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
      }
    }
    this->m_lastSwitch = timeGetTime();
    this->Invalidate();
  }
  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}
