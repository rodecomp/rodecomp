#include "UI/Party/UIMiniPartyWnd.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Input/Mouse.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Actors/Pc.h"
#include "Contents/World/World.h"
#include "File/ShortcutFilename.h"
#include "Render/Renderer.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "UI/Buttons/UITextButton.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Party/MiniPartyGrid.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "Client/Mode/CMode.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Party/UIPartySettingWnd.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Dialogs/MessageBoxType.h"
#include <windows.h>
#include <timeapi.h>
#include <new>

#include <cstdio>
#include <cstring>
#include <list>
#include <string>

// OFFSET: 0x007426F0
// FUNCTION: fn_07737
UIMiniPartyWnd::UIMiniPartyWnd()
    : UIFrameWnd(1), m_cell(-1), m_infoWnd(nullptr), m_background(nullptr), m_sizeMode(MINIPARTY_SIZE_WIDE),
      m_imageName("유저인터페이스\\renewalparty\\img_partymini_bg.tga") {
  this->geometry.id = WID_MINIPARTYWND;
}

// OFFSET: 0x00742950
// FUNCTION: fn_45751
UIMiniPartyWnd::~UIMiniPartyWnd() = default;

// OFFSET: 0x00742AA0
// FUNCTION: fn_07739
void UIMiniPartyWnd::Move(int x, int y) {
  this->geometry.x = x;
  this->geometry.y = y;
}

// OFFSET: 0x00742AC0
// FUNCTION: fn_07740
void UIMiniPartyWnd::OnCreate(int, int) {
  UIMiniPartyInfoWnd* info = new UIMiniPartyInfoWnd();
  this->m_infoWnd = info;
  info->m_owner = this;
  this->m_infoWnd->SetSize(174, 52);
  this->m_infoWnd->Move(0, 0);
  this->AddChild(this->m_infoWnd);
  this->m_widths.resize(3);
  this->m_widths[0] = 174;
  this->m_widths[1] = 101;
  this->m_widths[2] = 64;
}

// OFFSET: 0x00742BE0
// FUNCTION: fn_07741
void UIMiniPartyWnd::Paint() {
  this->m_primitives.clear();
  const int count = this->m_member.offline != 1 ? 3 : 1;
  for (int index = 0; index < count; ++index) {
    this->DrawNamed(0, 0, this->m_imageName, 0xFFFFFFFF, 0, 0);
  }
}

// OFFSET: 0x00742D80
// FUNCTION: fn_07742
void UIMiniPartyWnd::OnLBtnDown(int x, int y) {
  if (g_windowMgr.lastWindowId != this->geometry.id) {
    g_windowMgr.BringToFront(this->geometry.id);
    g_windowMgr.lastWindowId = this->geometry.id;
  }

  g_windowMgr.SetCapture(this);
  int screenX = x;
  int screenY = y;
  this->ToScreen(screenX, screenY);
  this->m_dragX = screenX;
  this->m_dragY = screenY;
  this->m_originX = this->geometry.x;
  this->m_originY = this->geometry.y;
  this->geometry.alphaStart = timeGetTime();
  g_snapMgr.CaptureOrigins(this);
}

// OFFSET: 0x00742E10
// FUNCTION: fn_07743
void UIMiniPartyWnd::OnLBtnUp(int x, int y) {
  const int cell = CMiniPartyWndAreaMgr::Instance()->FindCell(this->geometry.x, this->geometry.y);
  if (cell != -1) {
    UIMiniPartyWnd* other = static_cast<UIMiniPartyWnd*>(g_windowMgr.FindSnapExcludedWindow(cell));
    if (other) {
      other->m_cell = this->m_cell;
      g_session.SetRecord0734Value(other->GetMember().accountId, this->m_cell);
      this->m_cell = cell;
      g_session.SetRecord0734Value(this->m_member.accountId, cell);
    } else {
      CMiniPartyWndAreaMgr* area = CMiniPartyWndAreaMgr::Instance();
      if (cell >= 0 && cell < area->rows * area->columns) {
        this->m_cell = cell;
        g_session.SetRecord0734Value(this->m_member.accountId, cell);
      } else {
        g_windowMgr.Confirm(LookupMessage(MSI_CANNOT_MOVE_MINI_PARTYWND), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      }
    }
  }

  UIFrameWnd::OnLBtnUp(x, y);
  g_windowMgr.ArrangeMiniPartyWindows();
}

// OFFSET: 0x00743020
// FUNCTION: fn_46344
void UIMiniPartyWnd::SetSizeMode(int mode) {
  this->m_sizeMode = mode;
  switch (mode) {
  case MINIPARTY_SIZE_WIDE:
    this->Resize(this->m_widths[MINIPARTY_SIZE_WIDE], this->geometry.height);
    if (this->m_infoWnd) {
      this->m_infoWnd->Resize(this->geometry.width, this->geometry.height);
    }
    this->m_imageName = "유저인터페이스\\renewalparty\\img_partymini_bg.tga";
    this->m_background->Move(this->m_widths[this->m_sizeMode] - 35, 25);
    break;
  case MINIPARTY_SIZE_COMPACT:
    this->Resize(this->m_widths[MINIPARTY_SIZE_COMPACT], this->geometry.height);
    if (this->m_infoWnd) {
      this->m_infoWnd->Resize(this->geometry.width, this->geometry.height);
    }
    this->m_imageName = "유저인터페이스\\renewalparty\\img_partymini_bg_mini.tga";
    this->m_background->Move(this->m_widths[this->m_sizeMode] - 23, 25);
    break;
  case MINIPARTY_SIZE_MINIMAL:
    this->Resize(this->m_widths[MINIPARTY_SIZE_MINIMAL], this->geometry.height);
    if (this->m_infoWnd) {
      this->m_infoWnd->Resize(this->geometry.width, this->geometry.height);
    }
    this->m_imageName = "유저인터페이스\\renewalparty\\img_partymini_bg_maxmini.tga";
    this->m_background->Move(this->m_widths[this->m_sizeMode] - 35, 25);
    break;
  }
  this->Invalidate();
}

// OFFSET: 0x00743130
// FUNCTION: fn_07744
int UIMiniPartyWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_REFRESHITEM: {
    const MessengerMember* member = reinterpret_cast<const MessengerMember*>(argument1);
    if (member && member->valid) {
      this->m_member = *member;
      if (this->m_infoWnd) {
        this->m_infoWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
    }
    break;
  }
  case UM_MENU_SELECTED:
    this->m_infoWnd->SendMsg(sender, message, argument1, argument2, argument3, argument4);
    break;
  case UM_COMMAND:
    if (argument1 == 34 && this->m_member.accountId == static_cast<std::uint32_t>(argument2) && this->m_member.offline == 0 && this->m_infoWnd) {
      this->m_infoWnd->SendMsg(sender, message, 34, argument2, argument3, argument4);
      this->InvalidateChildren();
    }
    break;
  case UM_RESIZE: {
    if (argument1 != 7) {
      break;
    }
    const int previous = this->m_sizeMode;
    const int wideWidth = this->m_widths[MINIPARTY_SIZE_WIDE];
    const int normalWidth = this->m_widths[MINIPARTY_SIZE_COMPACT];
    if (argument2 <= this->m_widths[MINIPARTY_SIZE_MINIMAL]) {
      this->m_sizeMode = MINIPARTY_SIZE_MINIMAL;
    } else if (argument2 <= normalWidth) {
      this->m_sizeMode = MINIPARTY_SIZE_COMPACT;
    } else if (argument2 <= wideWidth) {
      this->m_sizeMode = MINIPARTY_SIZE_WIDE;
    } else {
      break;
    }
    if (previous == this->m_sizeMode) {
      break;
    }

    const int count = g_session.PartyCount();
    std::list<SessionRecord0734> records;
    for (int index = 0; index < count; ++index) {
      const MessengerMember member = g_session.PartyAt(index);
      if (!member.valid) {
        continue;
      }
      UIMiniPartyWnd* window = static_cast<UIMiniPartyWnd*>(g_windowMgr.FindItemWindow(member.accountId));
      if (!window) {
        continue;
      }
      window->m_sizeMode = this->m_sizeMode;
      switch (window->m_sizeMode) {
      case MINIPARTY_SIZE_WIDE:
        window->Resize(window->m_widths[MINIPARTY_SIZE_WIDE], window->geometry.height);
        if (window->m_infoWnd) {
          window->m_infoWnd->Resize(window->geometry.width, window->geometry.height);
        }
        window->m_imageName = "유저인터페이스\\renewalparty\\img_partymini_bg.tga";
        window->m_background->Move(window->m_widths[window->m_sizeMode] - 35, 25);
        break;
      case MINIPARTY_SIZE_COMPACT:
        window->Resize(window->m_widths[MINIPARTY_SIZE_COMPACT], window->geometry.height);
        if (window->m_infoWnd) {
          window->m_infoWnd->Resize(window->geometry.width, window->geometry.height);
        }
        window->m_imageName = "유저인터페이스\\renewalparty\\img_partymini_bg_mini.tga";
        window->m_background->Move(window->m_widths[window->m_sizeMode] - 23, 25);
        break;
      case MINIPARTY_SIZE_MINIMAL:
        window->Resize(window->m_widths[MINIPARTY_SIZE_MINIMAL], window->geometry.height);
        if (window->m_infoWnd) {
          window->m_infoWnd->Resize(window->geometry.width, window->geometry.height);
        }
        window->m_imageName = "유저인터페이스\\renewalparty\\img_partymini_bg_maxmini.tga";
        window->m_background->Move(window->m_widths[window->m_sizeMode] - 35, 25);
        break;
      }
      window->Invalidate();
      window->Invalidate();
    }
    return 0;
  }
  case UM_MAKEMENU:
    if (this->m_infoWnd) {
      this->m_infoWnd->SendMsg(sender, message, argument1, argument2, argument3, argument4);
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x007435C0
// FUNCTION: fn_07745
CMiniPartyWndAreaMgr* CMiniPartyWndAreaMgr::Instance() {
  if (!g_miniPartyWndAreaMgr) {
    g_miniPartyWndAreaMgr = new (std::nothrow) CMiniPartyWndAreaMgr;
  }
  return g_miniPartyWndAreaMgr;
}
