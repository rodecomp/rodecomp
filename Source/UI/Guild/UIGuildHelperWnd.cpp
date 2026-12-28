#include "UI/Guild/UIGuildHelperWnd.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Text/UIStaticText.h"
#include "Contents/Guild/GuildTip.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Text/UITextViewer.h"

#include "Resource/MSGSTRINGID.h"
#include <mbstring.h>
#include <string>
#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x00480320
// FUNCTION: fn_48956
// GLOBAL: gl_24878
static const std::string s_itemLinkOpening = "<ITEML>";

// OFFSET: 0x004802C0
// FUNCTION: fn_48957
// GLOBAL: gl_24879
static const std::string s_itemLinkClosing = "</ITEML>";

// GLOBAL: gl_25120
CGuildTip g_guildTip;

// OFFSET: 0x00953960
// FUNCTION: fn_12996
UIGuildHelperWnd::UIGuildHelperWnd() : UIFrameWnd(0) {
}

// OFFSET: 0x00953810
// FUNCTION: fn_12993
UICreateGuildWnd::UICreateGuildWnd(int mode) : m_mode(mode) {
}

// OFFSET: 0x00953A90
// FUNCTION: fn_12998
UIGuildLeaveReasonDescWnd::UIGuildLeaveReasonDescWnd()
    : UIFrameWnd(0), m_reasonEdit(nullptr), m_reasonText(nullptr) {
}

// OFFSET: 0x00953880
// FUNCTION: fn_12994
UIGuildBanReasonDescWnd::UIGuildBanReasonDescWnd() {
}

// OFFSET: 0x00954CD0
// FUNCTION: fn_49355
// OFFSET: 0x00955890
// FUNCTION: fn_13020
UICreateGuildWnd::~UICreateGuildWnd() = default;

// OFFSET: 0x00954D30
// FUNCTION: fn_49356
UIGuildBanReasonDescWnd::~UIGuildBanReasonDescWnd() = default;

// OFFSET: 0x0095FCB0
// FUNCTION: fn_13084
void UIGuildHelperWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
    if (UIWindow* window = g_windowMgr.createGuildWnd) {
      window->geometry.targetAlpha = 128;
      window->geometry.alphaStart = timeGetTime();
    }
  }
}

// OFFSET: 0x00960130
// FUNCTION: fn_13095
void UIGuildHelperWnd::OnLBtnUp(int x, int y) {
  UIFrameWnd::OnLBtnUp(x, y);
  if (UIWindow* window = g_windowMgr.createGuildWnd) {
    window->geometry.targetAlpha = 255;
    window->geometry.alphaStart = timeGetTime();
  }
}

// OFFSET: 0x009601D0
// FUNCTION: fn_13098
void UIGuildHelperWnd::OnMouseMove(int x, int y) {
  UIFrameWnd::OnMouseMove(x, y);
  if (g_windowMgr.createGuildWnd) {
    x = 0;
    y = 0;
    this->ToScreen(x, y);
    g_windowMgr.createGuildWnd->Move(x + 2 + this->geometry.width, y);
  }
}

// OFFSET: 0x0095FBE0
// FUNCTION: fn_13082
void UICreateGuildWnd::OnLBtnDown(int, int) {
}

// OFFSET: 0x009601C0
// FUNCTION: fn_13097
void UICreateGuildWnd::OnMouseMove(int, int) {
}

// OFFSET: 0x00960120
// FUNCTION: fn_13094
void UICreateGuildWnd::OnLBtnUp(int, int) {
}

// OFFSET: 0x00965650
// FUNCTION: fn_13138
void UICreateGuildWnd::StoreInfo() {
}

// OFFSET: 0x00965660
// FUNCTION: fn_13139
void UIGuildHelperWnd::StoreInfo() {
  if (this->m_saved) {
    this->m_saved->x = this->geometry.x;
    this->m_saved->y = this->geometry.y;
    this->m_saved->width = this->geometry.width;
    this->m_saved->height = this->geometry.height;
  }
}

// OFFSET: 0x009612E0
// FUNCTION: fn_13123
int UICreateGuildWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  switch (a1) {
  case ID_OK: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    std::string name = "";
    name = this->m_nameEdit->Text();
    this->m_nameEdit->SelectAll();

    if (name.empty()) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PLEASE_PUT_GUILD_NAME_IN)), 0xFF, 0, 0, 0);
    } else if (_mbsstr(reinterpret_cast<const unsigned char*>(this->m_nameEdit->Text()), reinterpret_cast<const unsigned char*>(s_itemLinkOpening.c_str())) ||
               _mbsstr(reinterpret_cast<const unsigned char*>(this->m_nameEdit->Text()), reinterpret_cast<const unsigned char*>(s_itemLinkClosing.c_str()))) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_USING_TAG_TO_NAME)), 0xFF, 0, 0, 0);
    } else if (this->m_mode == 0) {
      mode->SendMsg(MM_REQ_MAKE_GUILD, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
    } else {
      mode->SendMsg(MM_REQ_DISORGANIZE_GUILD, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
      g_windowMgr.CloseWindow(WID_CREATEGUILDWND_MODE_1);
    }
    break;
  }
  case ID_CANCEL:
    if (this->m_mode == 0) {
      g_windowMgr.CloseWindow(WID_CREATEGUILDWND_MODE_0);
    } else {
      g_windowMgr.CloseWindow(WID_CREATEGUILDWND_MODE_1);
    }
    break;
  }

  return 0;
}

// OFFSET: 0x00961540
// FUNCTION: fn_13124
int UIGuildBanReasonDescWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMMAND:
    switch (a1) {
    case ID_OK: {
      g_windowMgr.CloseWindow(WID_GUILDBANREASONDESCWND);
      CMode* mode = g_modeMgr.currentMode;
      mode->SendMsg(MM_REQ_BAN_GUILD, reinterpret_cast<int>(&this->m_target), reinterpret_cast<int>(this->m_reasonEdit->Text()), 0, 0);
      break;
    }
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_GUILDBANREASONDESCWND);
      break;
    }
    return 0;
  case UM_SETINFO: {
    const GuildBanTarget* target = reinterpret_cast<const GuildBanTarget*>(a1);
    this->m_target.guildId = target->guildId;
    this->m_target.accountId = target->accountId;
    this->m_target.characterId = target->characterId;
    return 0;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }
}

// OFFSET: 0x00961710
// FUNCTION: fn_13126
int UIGuildHelperWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMMAND:
    switch (a1) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_GUILDTIPWND);
      g_windowMgr.CloseWindow(WID_CREATEGUILDWND_MODE_0);
      g_windowMgr.CloseWindow(WID_GUILDHELPERWND);
      break;
    case ID_HELP:
      if (!g_windowMgr.CloseWindow(WID_GUILDTIPWND)) {
        g_windowMgr.EnsureWindow(WID_GUILDTIPWND);
      }
      break;
    case ID_CREATE_GUILD:
      if (!g_windowMgr.CloseWindow(WID_CREATEGUILDWND_MODE_0)) {
        g_windowMgr.EnsureWindow(WID_CREATEGUILDWND_MODE_0);
        if (g_windowMgr.createGuildWnd) {
          int x = 0;
          int y = 0;
          this->ToScreen(x, y);
          g_windowMgr.createGuildWnd->Move(x + 2 + this->geometry.width, y);
        }
      }
      break;
    }
    return 0;
  case UM_SETINFO:
    this->m_saved = reinterpret_cast<GuildHelperWndInfo*>(a1);
    if (!this->m_saved->IsValid()) {
      this->m_saved->Reset();
    }
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    this->Move(this->m_saved->x, this->m_saved->y);
    return 0;
  default:
    return UIFrameWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }
}

// OFFSET: 0x00964C60
// FUNCTION: fn_13133
int UIGuildTipWnd::SendMsg(UIWindow*, int message, std::intptr_t a1, std::intptr_t, std::intptr_t, std::intptr_t) {
  if (message == UM_COMMAND && a1 == ID_CLOSE) {
    g_windowMgr.CloseWindow(WID_GUILDTIPWND);
  }

  return 0;
}

// OFFSET: 0x00958700
// FUNCTION: fn_13056
void UIGuildBanReasonDescWnd::OnCreate(int width, int height) {
  UIGuildLeaveReasonDescWnd::OnCreate(width, height);

  if (this->m_reasonText != nullptr) {
    this->m_reasonText->SetText(LookupMessage(MSI_PELASE_INPUT_WHY_EXPEL), 0);
  }
}
