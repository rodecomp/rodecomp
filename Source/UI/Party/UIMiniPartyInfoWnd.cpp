#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Party/UIPartyInfoWnd.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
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

// OFFSET: 0x00740B80
// FUNCTION: fn_07731
void UIMiniPartyInfoWnd::OnLBtnDown(int x, int y) {
  if (!g_session.m_lockMouse) {
    this->m_owner->OnLBtnDown(x, y);
  }

  if (this->m_owner->GetMember().valid && this->m_owner->GetMember().offline == 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode) {
      mode->TargetActorByAid(this->m_owner->GetMember().accountId);
    }
  }
}

// OFFSET: 0x00740D10
// FUNCTION: fn_07732
void UIMiniPartyInfoWnd::OnLBtnUp(int x, int y) {
  if (g_session.m_lockMouse != true && this == g_windowMgr.Capture()) {
    this->m_owner->OnLBtnUp(x, y);
  }
}

// OFFSET: 0x00740D40
// FUNCTION: fn_07733
void UIMiniPartyInfoWnd::OnMouseHover(int, int) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (!mode) {
    return;
  }

  if (this->m_owner->GetMember().valid == 0) {
    return;
  }

  char text[256];
  std::memset(text, 0, sizeof(text));
  std::string fitted;
  const std::string mapName = g_session.GetMapDisplayName(this->m_owner->GetMember().map.c_str());
  if (this->m_owner->m_sizeMode == MINIPARTY_SIZE_COMPACT) {
    std::sprintf(text, "%s", this->m_owner->GetMember().name.c_str());
    fitted = this->FitDisplayText(static_cast<int>(static_cast<float>(this->geometry.width) * 0.532f), text, 0, 12, 1);
  } else {
    std::sprintf(text, "Lv.%d %s(%s)", this->m_owner->GetMember().level, this->m_owner->GetMember().name.c_str(), mapName.c_str());
    fitted = this->FitDisplayText(static_cast<int>(static_cast<float>(this->geometry.width) * 0.6f), text, 0, 12, 1);
  }

  int x;
  int y;
  if (fitted.find(text) == std::string::npos) {
    x = this->geometry.x + 15;
    y = this->geometry.y - 12;
    this->ToScreen(x, y);
    mode->ShowTooltip(text, x, y, 0xFFFFFFFF, 0, 1);
  }
}

// OFFSET: 0x00741280
// FUNCTION: fn_07734
void UIMiniPartyInfoWnd::OnRBtnUp(int, int) {
  if (!g_session.m_lockMouse) {
    this->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
  }
}

// OFFSET: 0x007412A0
// FUNCTION: fn_07735
int UIMiniPartyInfoWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_REFRESHITEM: {
    if (this->m_owner->GetMember().valid) {
      if (!this->m_owner->GetMember().valid) {
        break;
      }
    }
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (!this->m_owner->GetMember().offline) {
      int current = 0;
      int maximum = 0;
      const bool self = this->m_owner->GetMember().accountId == g_session.m_aid;
      CWorld* world = mode->scene;
      CRenderObject* actor;
      if (self) {
        actor = world->player;
        current = g_session.hp;
        maximum = g_session.maxHp;
      } else {
        actor = world->GetGameActorByAID(this->m_owner->GetMember().accountId);
        if (actor) {
          UIPcGage* gauge = static_cast<CPc*>(actor)->gaugeWindow;
          if (gauge) {
            current = gauge->current;
            maximum = gauge->maximum;
          } else {
            current = 0;
            maximum = 0;
          }
        }
      }
      if (actor) {
        this->m_gauge->Move(52, 32);
        this->m_gauge->SetValues(current, maximum);
        break;
      }
      this->m_gauge->Move(-100, -100);
      break;
    }
    this->m_gauge->Move(-100, -100);
    break;
  }
  case UM_MAKEMENU:
    this->m_entries.erase(this->m_entries.begin(), this->m_entries.end());
    if (g_windowMgr.menuWnd) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (this->m_owner->GetMember().valid) {
      this->m_entries.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_SEND_RODEX)).c_str(), MENUID_WRITE_RODEX));
      if (this->m_owner->GetMember().name == g_session.DecodePlayerName()) {
        this->m_entries.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_LEAVE_PARTY)).c_str(), MENUID_LEAVE));
      } else {
        this->m_entries.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_OPEN_1ON1_WINDOW)).c_str(), MENUID_TALKONLYTWO));
        if (g_session.partyLeader) {
          this->m_entries.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_EXPEL)).c_str(), MENUID_EXPEL));
          this->m_entries.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_YIELD_PARTYMASTER)).c_str(), MENUID_YIELD_PARTYMASTER));
        }
      }
      this->m_entries.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_DELETE_MINI_PARTYWND)).c_str(), MENUID_CLOSE_MINIPARTY));
    }
    if (this->m_entries.size()) {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
      menu->SendMsg(nullptr, UM_CLEAR_ITEM, 0, 0, 0, 0);
      for (unsigned index = 0; index < this->m_entries.size(); ++index) {
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_entries[index].text.c_str()), 0, 0, 0);
      }
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_MINIPARTYWND, this->m_owner->m_cell, 0, 0);
      menu->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);
      int x = g_mouse.x + 1;
      int y = g_mouse.y + 1;
      if (x < 1) {
        x = 1;
      }
      if (x > g_renderer->viewport.width - menu->geometry.width) {
        x = g_renderer->viewport.width - menu->geometry.width;
      }
      if (y < 1) {
        y = 1;
      }
      if (y > g_renderer->viewport.height - menu->geometry.height) {
        y = g_renderer->viewport.height - menu->geometry.height;
      }
      menu->Move(x, y);
    }
    break;
  case UM_MENU_SELECTED:
    if (!this->m_owner->GetMember().valid) {
      break;
    }
    if (this->m_entries.empty()) {
      g_windowMgr.Confirm(LookupMessage(MSI_GET_OFF_MINI_PARTYWND), MESSAGE_BOX_OK, false, false, 0, "메시지", 280, 120, 0);
    } else {
      switch (this->m_entries[argument1].value) {
    case MENUID_SEND_MSG:
      this->SendMsg(nullptr, UM_COMMAND, ID_SENDMSG, 0, 0, 0);
      break;
    case MENUID_TALKONLYTWO:
      this->SendMsg(nullptr, UM_COMMAND, ID_TALK, 0, 0, 0);
      break;
    case MENUID_QUERYINFO:
      this->SendMsg(nullptr, UM_COMMAND, ID_FRIEND_INFO, 0, 0, 0);
      break;
    case MENUID_EXPEL:
    case MENUID_DELETE_WHISPER_NAME:
      this->SendMsg(nullptr, UM_COMMAND, ID_DELETE_FRIEND, 0, 0, 0);
      break;
    case MENUID_LEAVE:
      this->SendMsg(nullptr, UM_COMMAND, ID_LEAVE, 0, 0, 0);
      break;
    case MENUID_MAKE_WHISPER_WINDOW:
      this->SendMsg(nullptr, UM_MAKE_WHISPER_WINDOW, 0, 0, 0, 0);
      break;
    case MENUID_INVITE_IN_PARTY:
      if (this->m_owner->m_cell != -1) {
        if (this->m_owner->GetMember().valid) {
          CMode* mode = g_modeMgr.currentMode;
          mode->SendMsg(MM_REQ_JOIN_GROUP, reinterpret_cast<int>(this->m_owner->GetMember().name.c_str()), 0, 0, 0);
        }
      }
      break;
    case MENUID_YIELD_PARTYMASTER:
      if (this->m_owner->m_cell != -1) {
        if (this->m_owner->GetMember().valid && this->m_owner->GetMember().offline == 0) {
          if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_YIELD_PARTYMASTER), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
            CMode* mode = g_modeMgr.currentMode;
            mode->SendMsg(MM_GROUP_CHANGE_MASTER, this->m_owner->GetMember().accountId, 0, 0, 0);
          }
        } else {
          g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
          const char* message = LookupMessage(MSI_CANNOT_YIELD_PARTYMASTER);
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 255, CHAT_MESSAGE_PARTY, 0, 0);
        }
      }
      break;
    case MENUID_WRITE_RODEX:
      if (this->m_owner->GetMember().valid) {
        CMode* mode = g_modeMgr.currentMode;
        mode->SendMsg(MM_OPEN_WRITE_RODEX, reinterpret_cast<int>(this->m_owner->GetMember().name.c_str()), 0, 0, 0);
      }
      break;
    case MENUID_CLOSE_MINIPARTY:
      if (this->m_owner->GetMember().valid) {
        g_windowMgr.CloseMiniPartyWindow(this->m_owner->GetMember().accountId);
      }
      break;
      }
    }
    break;
  case UM_COMMAND:
    switch (argument1) {
    case ID_SENDMSG:
      if (!g_session.m_lockMouse) {
        if (!this->m_owner->GetMember().valid) {
          break;
        }
      }
      break;
    case ID_TALK:
      if (!g_session.m_lockMouse) {
        if (this->m_owner->GetMember().valid && !(this->m_owner->GetMember().name == g_session.DecodePlayerName())) {
          const char* group = nullptr;
          if (g_windowMgr.IsFriend(this->m_owner->GetMember().name.c_str())) {
            group = LookupMessage(MSI_FRIEND);
          } else if (g_session.IsGuildMemberCharacter(this->m_owner->GetMember().characterId)) {
            group = "GuildMember";
          }
          g_windowMgr.SendNotice(
            UIM_MAKE_WHISPER_WINDOW, reinterpret_cast<std::intptr_t>(this->m_owner->GetMember().name.c_str()), reinterpret_cast<std::intptr_t>(group),
            reinterpret_cast<std::intptr_t>(g_session.ShortcutFilename(this->m_owner->GetMember().characterId).c_str()), 0, 0
          );
        }
      }
      break;
    case ID_FRIEND_INFO:
      if (!g_session.m_lockMouse) {
        if (this->m_owner->GetMember().valid) {
          g_windowMgr.Confirm(LookupMessage(MSI_NOTSUPPORTEDYET), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        }
      }
      break;
    case ID_PARTY_SETTING:
      if (!g_session.m_lockMouse) {
        if (g_windowMgr.partyInvitationToWnd) {
          g_windowMgr.CloseWindow(WID_PARTYINVITATIONTOWND);
        }
        if (!g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT) && g_session.PartyCount()) {
          g_windowMgr.EnsureWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
        }
        g_windowMgr.CloseWindow(WID_FRIENDOPTIONWND);
        UIWindow* window = static_cast<UIWindow*>(g_windowMgr.partySettingWnd);
        if (window) {
          int x = 0;
          int y = 0;
          this->ToScreen(x, y);
          window->Move(x + 2 + this->geometry.width, y);
        }
      }
      break;
    case ID_DELETE_FRIEND:
      if (!g_session.m_lockMouse) {
        if (this->m_owner->GetMember().valid) {
          if (!(this->m_owner->GetMember().name == g_session.DecodePlayerName())) {
            if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_EXPEL), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
              CMode* mode = g_modeMgr.currentMode;
              mode->SendMsg(MM_REQ_EXPEL_GROUP_MEMBER, reinterpret_cast<int>(this->m_owner->GetMember().name.c_str()), 0, 0, 0);
            }
          }
        }
      }
      break;
    case ID_LEAVE:
      if (!g_session.m_lockMouse) {
        if (!this->m_owner->GetMember().valid || !(this->m_owner->GetMember().name == g_session.DecodePlayerName())) {
          break;
        }
        if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_LEAVE), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
          g_modeMgr.currentMode->SendMsg(MM_REQ_LEAVE_GROUP, 0, 0, 0, 0);
        }
      }
      break;
    case ID_UPDATE_MEMBER_HP: {
      CWorld* world = g_modeMgr.GetGameMode()->scene;
      CRenderObject* actor;
      if (static_cast<std::uint32_t>(argument2) == g_session.m_aid) {
        actor = world->player;
      } else {
        actor = world->GetGameActorByAID(argument2);
      }
      if (actor) {
        this->m_gauge->Move(52, 32);
        this->m_gauge->SetValues(argument3, argument4);
        this->Invalidate();
        break;
      }
      this->m_gauge->Move(-100, -100);
      this->Invalidate();
      break;
    }
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x00740300
// FUNCTION: fn_07730
void UIMiniPartyInfoWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  std::string directory = "유저인터페이스\\renewalparty\\";
  if (this->m_owner->GetMember().valid == 0) {
    return;
  }

  char path[256];
  const int job = this->m_owner->GetMember().job;
  int dead = 0;
  if (this->m_owner->GetMember().dead == 1) {
    dead = 1;
  } else if (g_session.m_aid == this->m_owner->GetMember().accountId) {
    if (g_modeMgr.GetGameMode()->isPlayerDead == 1) {
      dead = 1;
    }
  }

  const int leader = this->m_owner->GetMember().leader;
  if (dead == 0) {
    std::sprintf(path, "%sicon_jobs_%d.bmp", directory.c_str(), job);
  } else {
    std::sprintf(path, "%sicon_jobs_%d_die.bmp", directory.c_str(), job);
  }
  CRes* icon = ResourceMgr::Instance().Load(Resolve(path));
  int offline = this->m_owner->GetMember().offline;
  const int iconY = leader == 0 ? 8 : 6;
  if (offline == 1) {
    this->DrawAuxiliary(1, 7, iconY, static_cast<CBitmapRes*>(icon), true, false);
  } else {
    this->DrawBitmap(7, iconY, static_cast<CBitmapRes*>(icon), true);
  }

  if (this->m_owner->GetMember().leader == 0) {
    std::sprintf(path, "%sico_partyCrown.bmp", directory.c_str());
    CRes* crown = ResourceMgr::Instance().Load(Resolve(path));
    offline = this->m_owner->GetMember().offline;
    if (offline == 1) {
      this->DrawAuxiliary(1, 9, 0, static_cast<CBitmapRes*>(crown), true, false);
    } else {
      this->DrawBitmap(9, 0, static_cast<CBitmapRes*>(crown), true);
    }
  }

  UIPcGage* gauge = this->m_gauge;
  if (this->m_owner->m_sizeMode == MINIPARTY_SIZE_WIDE) {
    gauge->Move(35, 23);
  } else {
    gauge->Move(-1000, -1000);
  }

  if (this->m_owner->m_sizeMode == MINIPARTY_SIZE_MINIMAL) {
    return;
  }

  char text[256];
  std::memset(text, 0, sizeof(text));
  std::string mapName = g_session.GetMapDisplayName(this->m_owner->GetMember().map.c_str());
  std::string fitted = text;
  if (this->m_owner->m_sizeMode == MINIPARTY_SIZE_COMPACT) {
    std::sprintf(text, "%s", this->m_owner->GetMember().name.c_str());
    fitted = this->FitDisplayText(static_cast<int>(static_cast<float>(this->geometry.width) * 0.532f), text, 0, 12, 1);
  } else {
    std::sprintf(text, "Lv.%d %s(%s)", this->m_owner->GetMember().level, this->m_owner->GetMember().name.c_str(), mapName.c_str());
    fitted = this->FitDisplayText(static_cast<int>(static_cast<float>(this->geometry.width) * 0.6f), text, 0, 12, 1);
  }

  offline = this->m_owner->GetMember().offline;
  if (offline == 1) {
    this->DrawTextAt(35, 9, fitted.c_str(), 0, 0, 12, 0xAAAAAA, 1, 0);
  } else {
    this->DrawTextAt(35, 9, fitted.c_str(), 0, 0, 12, 0xFFFFFF, 1, 0);
  }
}

// OFFSET: 0x007BBF00
// FUNCTION: fn_09294
const char* UIPartyInfoWnd::TypeName(int value) {
  switch (value) {
  case ADVEN_PARTY_ALL:
    return LookupMessage(MSI_ALL_AREA);
  case ADVEN_PARTY_QUEST:
    return LookupMessage(MSI_ADVEN_QUEST);
  case ADVEN_PARTY_FIELD:
    return LookupMessage(MSI_ADVEN_FIELD);
  case ADVEN_PARTY_DUNGEON:
    return LookupMessage(MSI_ADVEN_DUNJUN);
  case ADVEN_PARTY_MEMORIAL_DUNGEON:
    return LookupMessage(MSI_ADVEN_MD);
  case ADVEN_PARTY_EDEN_GROUP:
    return LookupMessage(MSI_ADVEN_EDEN_GROUP);
  case ADVEN_PARTY_OTHER:
    return LookupMessage(MSI_ADVEN_ETC);
  default:
    return "";
  }
}

