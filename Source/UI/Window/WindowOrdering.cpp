#include "UI/Events/UIRoulletteWnd.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Messenger/MessengerMember.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIWindowMgr.inl"
#include "UI/Window/UIWindow.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Clan/UIClanWnd.h"
#include "UI/Dialogs/UIMenuWnd.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Login/UIChangeNameWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Login/UISelCharForUServerWnd.h"
#include "UI/Login/UIWaitDBSaveWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Party/UIMiniPartyWnd.h"

#include <algorithm>

template <>
// OFFSET: 0x00A88C10
// FUNCTION: fn_52808
constexpr std::_Alloc_construct_ptr<std::allocator<std::_List_node<SessionRecord0734, void*>>>::~_Alloc_construct_ptr() {
  if (this->_Ptr) {
    this->_Al.deallocate(this->_Ptr, 1);
  }
}

// OFFSET: 0x00A8C580
// FUNCTION: fn_49107
void UIWindowMgr::RetireMiniPartyWindows() {
  auto entry = this->snapExcluded.begin();
  while (entry != this->snapExcluded.end()) {
    UIWindow* window = *entry;
    if (window == this->newSelectCharWnd) {
      this->newSelectCharWnd = nullptr;
    }

    if (window == this->selCharForUServerWnd) {
      this->selCharForUServerWnd = nullptr;
    }

    if (window == this->changeNameWnd) {
      this->changeNameWnd = nullptr;
    }

    if (window == this->previousMouseWnd) {
      this->previousMouseWnd = nullptr;
    }

    if (window == this->waitDBSaveWnd) {
      this->waitDBSaveWnd = nullptr;
    }

    this->retired.push_back(window);
    entry = this->snapExcluded.erase(entry);
  }
  this->snapExcluded.clear();
}

// OFFSET: 0x00A96090
// FUNCTION: fn_17183
void UIWindowMgr::RebuildMiniPartyWindows() {
  this->RetireMiniPartyWindows();

  const int count = g_session.PartyCount();
  std::list<SessionRecord0734> records;
  for (int index = 0; index < count; ++index) {
    MessengerMember member = g_session.PartyAt(index);
    if (member.valid == 0) {
      continue;
    }

    const SessionRecord0734 record = g_session.FindMiniPartyRecord(member.accountId);
    if (record.active == 0) {
      continue;
    }

    records.push_back(record);
  }

  g_session.ClearMiniPartyRecords();

  for (auto recordIt = records.begin(); recordIt != records.end(); ++recordIt) {
    const SessionRecord0734& record = *recordIt;
    MessengerMember member = g_session.PartyByAccount(record.id);
    if (member.valid == 0) {
      continue;
    }

    UIMiniPartyWnd* window = new UIMiniPartyWnd();
    window->SetSize(174, 52);
    window->m_cell = record.cell;
    this->AddMiniPartyWindow(window);
    window->SendMsg(nullptr, UM_REFRESHITEM, reinterpret_cast<std::intptr_t>(&member), 0, 0, 0);
    g_session.AddMiniPartyRecord(record.id, record.cell);

    UIMenuWnd* drag = this->menuWnd;
    if (drag != nullptr) {
      if (drag->m_menuId != WID_MINIPARTYWND) {
        continue;
      }
      if (drag->m_targetWindowId == record.cell) {
        const int x = drag->geometry.x;
        const int y = drag->geometry.y;
        window->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
        this->menuWnd->Move(x, y);
      }
    }
  }

  if (this->transientWnd != nullptr) {
    UIDragMiniPartyWnd* transient = static_cast<UIDragMiniPartyWnd*>(this->transientWnd);
    if (transient != nullptr && transient->member.valid != 0 && transient->geometry.state == 0) {
      {
        UIWindow* window = transient;
        if (window && !(this->roMapWnd != nullptr && this->navigationWnd != window)) {
          if (
            !this->LookupWindow(WID_NEWMAKECHARWND) && !this->LookupWindow(WID_MAKECHARWND) && !this->LookupWindow(WID_SECONDPASSWORDINPUTWND) &&
            !this->LookupWindow(WID_SECONDPASSWORDEDITWND)
          ) {
            const int id = window->geometry.id;
            int companion = -1;

            if (id == WID_ITEMCOLLECTIONWND) {
              companion = 234;
            }
            if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
              companion = 250;
            }

            if (companion != -1) {
              for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
                if ((*it)->geometry.id == companion) {
                  [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {
                    UIWindow* window = *entry;
                    mgr.rendered.erase(entry);
                    mgr.rendered.push_back(window);
                  }(*this, it);
                  break;
                }
              }
            }

            const auto end = this->rendered.end();
            const auto entry = std::find(this->rendered.begin(), end, window);

            if (entry != end) {
              this->rendered.erase(entry);
              this->rendered.push_back(window);
            }
          }
        }
      }
    }
  }

  if (this->menuWnd != nullptr) {
    {
      UIWindow* window = this->menuWnd;
      if (window && !(this->roMapWnd != nullptr && this->navigationWnd != window)) {
        if (
          !this->LookupWindow(WID_NEWMAKECHARWND) && !this->LookupWindow(WID_MAKECHARWND) && !this->LookupWindow(WID_SECONDPASSWORDINPUTWND) &&
          !this->LookupWindow(WID_SECONDPASSWORDEDITWND)
        ) {
          const int id = window->geometry.id;
          int companion = -1;

          if (id == WID_ITEMCOLLECTIONWND) {
            companion = 234;
          }
          if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
            companion = 250;
          }

          if (companion != -1) {
            for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
              if ((*it)->geometry.id == companion) {
                [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {
                  UIWindow* window = *entry;
                  mgr.rendered.erase(entry);
                  mgr.rendered.push_back(window);
                }(*this, it);
                break;
              }
            }
          }

          const auto end = this->rendered.end();
          const auto entry = std::find(this->rendered.begin(), end, window);

          if (entry != end) {
            this->rendered.erase(entry);
            this->rendered.push_back(window);
          }
        }
      }
    }
  }
}

// OFFSET: 0x00A966E0
// FUNCTION: fn_17184
void UIWindowMgr::InvalidateAll() {
  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    (*it)->InvalidateChildren();
  }
}

// OFFSET: 0x00A96710
// FUNCTION: fn_17185
void UIWindowMgr::RefreshClanWnd() {
  if (this->clanInfoManageWnd) {
    this->clanInfoManageWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00A96730
// FUNCTION: fn_17186
void UIWindowMgr::RefreshGuildWindows() {
  if (this->guildInfoManageWnd) {
    this->guildInfoManageWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  if (this->guildMemberManageWnd) {
    this->guildMemberManageWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  if (this->guildPositionManageWnd) {
    this->guildPositionManageWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  if (this->guildSkillWnd) {
    this->guildSkillWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  if (this->guildBanishedMemberWnd) {
    this->guildBanishedMemberWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  if (this->guildNoticeWnd) {
    this->guildNoticeWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  if (this->guildTotalInfoWnd) {
    this->guildTotalInfoWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00A96810
// FUNCTION: fn_17187
void UIWindowMgr::RefreshRouletteWnd() {
  if (this->roulletteWnd) {
    this->roulletteWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00A96830
// FUNCTION: fn_17188
void UIWindowMgr::EnableRouletteWnd() {
  if (this->roulletteWnd) {
    this->roulletteWnd->m_enabled = 1;
  }
}

// OFFSET: 0x00A96850
// FUNCTION: fn_17189
void UIWindowMgr::UpdateSnapRectangles() {
  this->snapRectangles.clear();

  const bool snapOn = ServiceOptions::Get(TT_WINDOW_SNAP_ON_OFF);
  if (snapOn) {
    for (auto windowIt = this->rendered.begin(); windowIt != this->rendered.end(); ++windowIt) {
      if ((*windowIt)->geometry.visible == 0) {
        continue;
      }

      UIWindow* window = *windowIt;

      if (std::find(this->snapExcluded.begin(), this->snapExcluded.end(), window) != this->snapExcluded.end()) {
        continue;
      }

      if (ServiceOptions::Get(TT_WINDOW_SNAP_ON_OFF) != 0 && window) {
        this->snapRectangles[window].Set(window->geometry.x, window->geometry.y, window->geometry.width, window->geometry.height);
      }
    }
  }
}

// OFFSET: 0x00A976C0
// FUNCTION: fn_17206
void UIWindowMgr::Promote(UIWindow* window) {
  if (!window || (this->roMapWnd != nullptr && this->navigationWnd != window)) {
    return;
  }

  if (
    this->LookupWindow(WID_NEWMAKECHARWND) || this->LookupWindow(WID_MAKECHARWND) || this->LookupWindow(WID_SECONDPASSWORDINPUTWND) ||
    this->LookupWindow(WID_SECONDPASSWORDEDITWND)
  ) {
    return;
  }

  const int id = window->geometry.id;
  int companion = -1;

  if (id == WID_ITEMCOLLECTIONWND) {
    companion = 234;
  }
  if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
    companion = 250;
  }

  if (companion != -1) {
    for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      if ((*it)->geometry.id == companion) {
        [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {
          UIWindow* window = *entry;
          mgr.rendered.erase(entry);
          mgr.rendered.push_back(window);
        }(*this, it);
        break;
      }
    }
  }

  const auto end = this->rendered.end();
  const auto entry = std::find(this->rendered.begin(), end, window);

  if (entry != end) {
    this->rendered.erase(entry);
    this->rendered.push_back(window);
  }
}

// OFFSET: 0x00A97510
// FUNCTION: fn_51928
void UIWindowMgr::SendToBack(UIWindow* window) {
  if (!window) {
    return;
  }

  const auto end = this->rendered.end();
  const auto entry = std::find(this->rendered.begin(), end, window);

  if (entry != end) {
    this->rendered.erase(entry);
    this->rendered.push_front(window);
  }
}

// OFFSET: 0x00A97800
// FUNCTION: fn_51930
bool UIWindowMgr::RaiseOverlays() {
  bool raised = false;
  auto transientEntry = std::find(this->rendered.begin(), this->rendered.end(), this->privateAirplaneWnd);
  if (this->rendered.end() != transientEntry) {
    this->rendered.erase(transientEntry);
    this->rendered.push_back(this->privateAirplaneWnd);
    raised = true;
  }

  auto topEntry = std::find_if(this->rendered.begin(), this->rendered.end(), [](const UIWindow* entry) {
    return entry->geometry.id == ID_PAY_CONFIRM_WND;
  });
  if (this->rendered.end() != topEntry) {
    [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {
      UIWindow* window = *entry;
      mgr.rendered.erase(entry);
      mgr.rendered.push_back(window);
    }(*this, topEntry);
    return true;
  }

  return raised;
}

// OFFSET: 0x00AA2D10
// FUNCTION: fn_51931
void UIWindowMgr::RaiseCompanion(UIWindow* window) {
  if (!window) {
    return;
  }

  const int id = window->geometry.id;
  int companion = -1;

  if (id == WID_ITEMCOLLECTIONWND) {
    companion = 234;
  }
  if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
    companion = 250;
  }

  if (companion != -1) {
    for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      if ((*it)->geometry.id == companion) {
        [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {
          UIWindow* window = *entry;
          mgr.rendered.erase(entry);
          mgr.rendered.push_back(window);
        }(*this, it);
        break;
      }
    }
  }
}

// OFFSET: 0x00A969D0
// FUNCTION: fn_17190
void UIWindowMgr::InvalidateFrames() {
  if (this->framesInvalidated != 0) {
    return;
  }

  this->framesInvalidated = 1;

  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if ((*it)->NeedsFrameRefresh()) {
      (*it)->InvalidateChildren();
    }
  }
}
