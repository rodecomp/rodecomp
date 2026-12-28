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

namespace {
  enum : int { snapLeft = 0, snapTop = 1, snapRight = 2, snapBottom = 3, snapNoSide = -1 };
}

// STATIC: 0x01334698
// GLOBAL: gl_21916
int g_snapOppositeSide[4] = {2, 3, 0, 1};
// STATIC: 0x013346A8
// GLOBAL: gl_21918
bool g_snapEnabled = true;
// OFFSET: 0x0046FAD0
// FUNCTION: fn_48397
// GLOBAL: gl_24655
CSnapMgr g_snapMgr;

// OFFSET: 0x007E2DB0
// FUNCTION: fn_09714
bool SnapObject::ContainsUpward(SnapObject* target) {
  if (this == target) {
    return true;
  }

  for (auto next = this->edges[snapTop].begin(); next != this->edges[snapTop].end(); ++next) {
    if ((*next)->ContainsUpward(target)) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x007E21D0
// FUNCTION: fn_09694
CSnapMgr::CSnapMgr() : root(nullptr) {
}

// OFFSET: 0x007E23D0
// FUNCTION: fn_09697
CSnapMgr::~CSnapMgr() {
  this->Clear();
}

// OFFSET: 0x007E2B70
// FUNCTION: fn_51800
SnapObject* CSnapMgr::Find(const UIWindow* window) const {
  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    SnapObject* object = *entry;
    if (object->window == window) {
      return object;
    }
  }

  return nullptr;
}

// OFFSET: 0x007E28B0
// FUNCTION: fn_46504
void CSnapMgr::ResetVisited() {
  for (auto object = this->objects.begin(); object != this->objects.end(); ++object) {
    (*object)->visited = 0;
  }
}

// OFFSET: 0x007E25C0
// FUNCTION: fn_09700
void CSnapMgr::SetRoot(UIWindow* window) {
  if (!g_snapEnabled || this->Contains(window) || this->root) {
    return;
  }

  SnapObject* object = new SnapObject;
  object->window = window;
  this->root = object;
  this->objects.push_back(object);
}

// OFFSET: 0x007E2670
// FUNCTION: fn_09701
void CSnapMgr::Add(UIWindow* window) {
  if (!g_snapEnabled || (this->root && this->root->window == window) || this->Contains(window)) {
    return;
  }

  SnapObject* object = new SnapObject;
  object->window = window;
  this->UpdateLinks(object);
  this->objects.push_back(object);
}

// OFFSET: 0x007E2D00
// FUNCTION: fn_51804
bool CSnapMgr::IsRoot(const SnapObject* object) const {
  if (!this->root) {
    return false;
  }

  return this->root == object;
}

// OFFSET: 0x007E2D20
// FUNCTION: fn_09712
bool CSnapMgr::IsRoot(const UIWindow* window) const {
  if (!this->root) {
    return false;
  }

  return this->root->window == window;
}

// OFFSET: 0x007E2D80
// FUNCTION: fn_09713
bool CSnapMgr::Contains(const UIWindow* window) const {
  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    if (window == (*entry)->window) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x007E2BA0
// FUNCTION: fn_09709
bool CSnapMgr::Connected(UIWindow* from, UIWindow* to) {
  this->ResetVisited();
  SnapObject* first = nullptr;
  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    if ((*entry)->window == from) {
      first = *entry;
      break;
    }
  }
  if (!first) {
    return false;
  }

  SnapObject* second = nullptr;
  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    if ((*entry)->window == to) {
      second = *entry;
      break;
    }
  }
  if (!second) {
    return false;
  }

  return first->Connected(second);
}

// OFFSET: 0x007E2E00
// FUNCTION: fn_50867
bool CSnapMgr::RootContainsAbove(SnapObject* target) {
  return this->root->ContainsAbove(target);
}

// OFFSET: 0x007E2E70
// FUNCTION: fn_50868
bool SnapObject::ContainsAbove(SnapObject* target) {
  if (this == target) {
    return false;
  }

  for (auto next = this->edges[snapTop].begin(); next != this->edges[snapTop].end(); ++next) {
    if ((*next)->ContainsUpward(target)) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x007E2F60
// FUNCTION: fn_09715
bool CSnapMgr::ConnectedToRoot(UIWindow* window) {
  if (!this->root || this->root->window == window) {
    return false;
  }

  this->ResetVisited();
  SnapObject* object = this->Find(window);
  return object && object->Connected(this->root);
}

// OFFSET: 0x007E2D40
// FUNCTION: fn_51547
bool SnapObject::Overlaps(int start, int otherStart, int end, int otherEnd) const {
  return (end >= otherStart && end <= otherEnd) || (otherEnd >= start && otherEnd <= end) || (start >= otherStart && start <= otherEnd) ||
         (otherStart >= start && otherStart <= end);
}

// OFFSET: 0x007E2770
// FUNCTION: fn_09703
int SnapObject::AdjacentSide(const SnapObject& other) const {
  const int width = this->window->geometry.width;
  const int height = this->window->geometry.height;
  const int x = this->window->geometry.x;
  const int y = this->window->geometry.y;
  const int otherWidth = other.window->geometry.width;
  const int otherHeight = other.window->geometry.height;
  const int otherX = other.window->geometry.x;
  const int otherY = other.window->geometry.y;

  if (x == otherX + otherWidth && Overlaps(y, otherY, y + height, otherY + otherHeight)) {
    return snapLeft;
  }

  if (otherX == x + width && Overlaps(otherY, y, otherY + otherHeight, y + height)) {
    return snapRight;
  }

  if (y == otherY + otherHeight && Overlaps(x, otherX, x + width, otherX + otherWidth)) {
    return snapTop;
  }

  if (otherY == y + height && Overlaps(otherX, x, otherX + otherWidth, x + width)) {
    return snapBottom;
  }

  return snapNoSide;
}

// OFFSET: 0x007E28E0
// FUNCTION: fn_51806
void SnapObject::AddEdge(SnapObject* object, int side) {
  if (side != snapNoSide) {
    this->edges[side].push_back(object);
  }
}

// OFFSET: 0x007E2900
// FUNCTION: fn_51811
void SnapObject::Link(SnapObject* object, int side) {
  this->Remove(object);
  object->Remove(this);
  if (side != snapNoSide) {
    this->edges[side].push_back(object);
    object->AddEdge(this, g_snapOppositeSide[side]);
  }
}

// OFFSET: 0x007E2960
// FUNCTION: fn_09704
void SnapObject::Remove(SnapObject* object) {
  if (!object) {
    return;
  }

  const int edgeCount = sizeof(this->edges) / sizeof(this->edges[0]);
  for (int side = 0; side < edgeCount; ++side) {
    for (auto node = this->edges[side].begin(); node != this->edges[side].end(); ++node) {
      if (*node == object) {
        this->edges[side].erase(node);
        break;
      }
    }
  }
}

// OFFSET: 0x007E34C0
// FUNCTION: fn_09719
void CSnapMgr::UpdateLinks(SnapObject* object) {
  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    const int side = object->AdjacentSide(**entry);
    SnapObject* existing = *entry;
    object->Remove(existing);
    existing->Remove(object);

    if (side != -1) {
      object->edges[side].push_back(existing);
      SnapObject* linked = object;
      const int opposite = g_snapOppositeSide[side];
      if (opposite != -1) {
        existing->edges[opposite].push_back(linked);
      }
    }
  }
}

// OFFSET: 0x007E29C0
// FUNCTION: fn_09705
void CSnapMgr::Refresh(UIWindow* window) {
  if (!this->Contains(window)) {
    return;
  }

  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    this->UpdateLinks(*entry);
  }
}

// OFFSET: 0x007E2720
// FUNCTION: fn_09702
void CSnapMgr::CaptureOrigins(UIWindow* window) {
  if (!this->root || !window || window != this->root->window) {
    return;
  }

  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    UIWindow* member = (*entry)->window;
    if (member && this->ConnectedToRoot(member)) {
      member->StoreMoveOrigin();
    }
  }
}

// OFFSET: 0x007E2A10
// FUNCTION: fn_09706
void CSnapMgr::ConstrainGroup(UIWindow* window, int& dx, int& dy) {
  if (!this->root) {
    return;
  }

  int resultX = 0, resultY = 0;
  if (window == this->root->window) {
    for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
      UIWindow* member = (*entry)->window;
      if (!this->ConnectedToRoot(member)) {
        continue;
      }

      const int savedY = member->geometry.y;
      member->MoveFromOrigin(dx, dy);
      int x, y;
      g_windowMgr.ConstrainSnap(member, x, y, 1);

      member->geometry.x = savedY;
      if (std::abs(resultX) < std::abs(x)) {
        resultX = x;
      }

      if (std::abs(resultY) < std::abs(y)) {
        resultY = y;
      }
    }
  }

  dx = resultX;
  dy = resultY;
}

// OFFSET: 0x007E3390
// FUNCTION: fn_09718
void CSnapMgr::MoveConnected(UIWindow* window, int dx, int dy) {
  if (!this->root || window != this->root->window) {
    return;
  }

  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    UIWindow* member = (*entry)->window;
    if (this->ConnectedToRoot(member)) {
      member->MoveFromOrigin(dx, dy);
      g_windowMgr.StoreSnapRectangle(member);
    }
  }
}

// OFFSET: 0x007E33F0
// FUNCTION: fn_51561
void CSnapMgr::MoveGroup(UIWindow* window, int dx, int dy) {
  if (this->IsRoot(window)) {
    this->MoveConnected(window, dx, dy);

    int correction = 0;
    for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
      UIWindow* member = (*entry)->window;
      if (this->ConnectedToRoot(member)) {
        int x, y;
        g_windowMgr.ConstrainSnap(member, x, y, 0);
        if (x > correction) {
          correction = x;
        }
      }
    }

    window->MoveFromOrigin(dx + correction, dy + correction);
    g_windowMgr.StoreSnapRectangle(window);
    this->MoveConnected(window, dx + correction, dy + correction);
  } else {
    window->MoveFromOrigin(dx, dy);
    window->RefreshSnap();
  }
}

// OFFSET: 0x007E31C0
// FUNCTION: fn_09717
void SnapObject::MoveBranch(int dx, int dy, int side) {
  if (side == -1 || this->visited == 1) {
    return;
  }

  this->visited = 1;
  if (this->window) {
    this->window->geometry.x = (this->window->geometry.x + dx);
    this->window->geometry.y = (this->window->geometry.y + dy);
    g_windowMgr.StoreSnapRectangle(this->window);
  }

  for (auto next = this->edges[side].begin(); next != this->edges[side].end(); ++next) {
    (*next)->MoveBranch(dx, dy, side);
  }
}

// OFFSET: 0x007E2F20
// FUNCTION: fn_51555
bool CSnapMgr::AtTop(SnapObject* object) {
  int up = 0;
  object->AccumulateHeight(up, snapTop);
  return object->window->geometry.y + object->window->geometry.height - up == 0;
}

// OFFSET: 0x007E2EE0
// FUNCTION: fn_51552
bool CSnapMgr::AtBottom(SnapObject* object, int dy) {
  int down = 0;
  object->AccumulateHeight(down, 3);
  return object->window->geometry.y - dy + down == g_renderer->viewport.height;
}

// OFFSET: 0x007E3230
// FUNCTION: fn_48975
void SnapObject::MoveEdge(int dx, int dy, int side) {
  if (side == -1 || this->visited == 1) {
    return;
  }

  this->visited = 1;
  const bool top = g_snapMgr.AtTop(this);
  const bool bottom = g_snapMgr.AtBottom(this, dy);
  if (!top) {
    SnapObject* root = g_snapMgr.root;
    if (!root || root != this || bottom) {
      if (side == 3 && (g_snapMgr.RootContainsAbove(this) || bottom)) {
        side = g_snapOppositeSide[side];
        dy = -dy;
      }

      if (side == 1 && this->window) {
        this->window->geometry.x += dx;
        this->window->geometry.y = (this->window->geometry.y + dy);
        g_windowMgr.StoreSnapRectangle(this->window);
      }
    }
  }

  for (auto next = this->edges[side].begin(); next != this->edges[side].end(); ++next) {
    (*next)->MoveBranch(dx, dy, side);
  }
}

// OFFSET: 0x007E2FD0
// FUNCTION: fn_09716
void CSnapMgr::MoveEdge(UIWindow* window, int dx, int dy, int side) {
  this->ResetVisited();
  SnapObject* object = nullptr;
  for (SnapObject* entry : this->objects) {
    if (window == entry->window) {
      object = entry;
      break;
    }
  }
  if (!object) {
    return;
  }

  object->MoveEdge(dx, dy, side);
  this->Refresh(window);
}

// OFFSET: 0x007E3600
// FUNCTION: fn_09720
void CSnapMgr::Clear() {
  for (auto entry = this->objects.begin(); entry != this->objects.end(); ++entry) {
    delete *entry;
  }

  this->objects.clear();
  this->root = nullptr;
}

// OFFSET: 0x007E3670
// FUNCTION: fn_09721
void CSnapMgr::Remove(UIWindow* window) {
  if (this->root && this->root->window == window) {
    this->root = nullptr;
  }

  SnapObject* removed = nullptr;
  auto entry = this->objects.begin();
  while (entry != this->objects.end()) {
    if ((*entry)->window == window) {
      removed = *entry;
      delete removed;
      this->objects.erase(entry);
      break;
    }
    ++entry;
  }

  if (removed) {
    for (auto remaining = this->objects.begin(); remaining != this->objects.end(); ++remaining) {
      (*remaining)->Remove(removed);
    }
  }
}
