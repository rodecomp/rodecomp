#include "UI/Window/WindowId.h"
#include "Contents/Actors/GameActor.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Lists/UIDropDownBox.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include <algorithm>
#include "Client/Session/Session.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/World/World.h"
#include "Resource/World/TerrainResource.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "UI/Shop/UIMerchantShopTitle.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Dialogs/UIBookWnd.h"
#include "UI/Login/UIChangeNameWnd.h"
#include <typeinfo>

// OFFSET: 0x00AA9B30
// FUNCTION: fn_17255
void UIWindowMgr::SetCapture(UIWindow* window) {
  this->inputWindow = window;
}

// OFFSET: 0x00AA66C0
// FUNCTION: fn_17232
void UIWindowMgr::ReleaseCapture() {
  this->inputWindow = nullptr;
}

// OFFSET: 0x00A913F0
// FUNCTION: fn_17158
UIWindow* UIWindowMgr::Capture() const {
  return this->inputWindow;
}

// OFFSET: 0x00A96A20
// FUNCTION: fn_51933
bool UIWindowMgr::IsDropDownVisible() {
  if (this->dropDownBoxWnd && this->dropDownBoxWnd->geometry.visible) {
    return true;
  }

  return false;
}

// OFFSET: 0x00A96A40
// FUNCTION: fn_17191
bool UIWindowMgr::IsDropDownChild(const UIWindow* window) {
  if (!this->dropDownBoxWnd || !this->dropDownBoxWnd->geometry.visible) {
    return false;
  }

  return this->dropDownBoxWnd->HasChild(window);
}

// OFFSET: 0x00A96DB0
// FUNCTION: fn_52130
bool UIWindowMgr::IsFirstFocus(UIWindow* value) {
  return value && value->parent->PreviousFocusable(value) == nullptr;
}

// OFFSET: 0x00A96E60
// FUNCTION: fn_17194
bool UIWindowMgr::IsHoverParentVisible() {
  if (this->hoverWindow) {
    UIWindow* parent = this->hoverWindow->parent;
    if (parent && parent != this->chatWnd && parent->geometry.visible) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00A96E90
// FUNCTION: fn_17195
int UIWindowMgr::IsFriend(const char* name) {
  return g_session.IsFriendName(name) != 0;
}

// OFFSET: 0x00A96EB0
// FUNCTION: fn_17196
bool UIWindowMgr::IsSharedWindowId(int id) {
  switch (id) {
  case WID_TOOLTIPWND:
  case WID_OPTIONWND:
  case WID_SAYDIALOGWND:
  case WID_CHOOSEWND:
  case WID_MENUWND:
  case WID_NOTICECONFIRMWND:
  case WID_MERCHANTITEMMYSHOPWND:
  case WID_COMMANDLISTWND:
  case WID_HOMUNINFOWND:
  case WID_SKILLLISTWND_SKILLTAB_0:
  case WID_STOREPASSWORDINPUTWND:
  case WID_AUTOMESSAGEWND:
  case WID_MAILLISTWND:
  case WID_MAILVIEWWND:
  case WID_STARPLACEACCEPTWND:
  case WID_AUCTIONWND:
  case WID_AUCTIONMSGWND:
  case WID_IMGMENUWND:
  case WID_UNKNOWN_123:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00A97070
// FUNCTION: fn_17198
bool UIWindowMgr::HasNavigationBlocker() {
  return this->barterMarketWnd || this->barterItemPurchaseWnd || this->expandedBarterMarketWnd || this->expandedBarterItemPurchaseWnd;
}

// OFFSET: 0x00A97380
// FUNCTION: fn_17202
int UIWindowMgr::Window4F250Ready() {
  UIWindow* window = this->transientWnd;
  if (window == nullptr) {
    return false;
  }
  if (static_cast<UIDragMiniPartyWnd*>(window)->member.valid == 0) {
    return false;
  }
  if (window->geometry.state != 0) {
    return false;
  }
  return true;
}

// OFFSET: 0x00A973B0
// FUNCTION: fn_52131
bool UIWindowMgr::HasNpcInputWindow() {
  return this->choose3Wnd || this->chooseWarpWnd || this->npcEditDialogWnd || this->npcTextEditDialogWnd;
}

// OFFSET: 0x00A973E0
// FUNCTION: fn_52132
bool UIWindowMgr::OpensWhisperWindow(bool isFriend) {
  return (g_session.m_autoOpenWhisperWindow != 0 && !isFriend) || (g_session.m_autoOpenFriendWhisperWindow != 0 && isFriend);
}

// OFFSET: 0x00A97410
// FUNCTION: fn_17203
bool UIWindowMgr::HasPendingDialog() {
  return this->exchangeAcceptWnd || this->joinPartyAcceptWnd || this->coupleAcceptWnd || this->starPlaceAcceptWnd || this->mixAcceptWnd || this->yourItemWnd ||
         this->babyAcceptWnd || this->babyAcceptWnd2 || this->joinGuildAcceptWnd || this->allyGuildAcceptWnd || this->joinFriendAcceptWnd || this->sayDialogWnd ||
         this->sayDialogOverlayWnd;
}

// INLINED
static C3dAttr*& LocateOnTerrain(const CRenderObject* actor, int& column, int& row) {
  int x = 0;
  int y = 0;
  C3dAttr*& terrain = g_modeMgr.GetGameMode()->scene->terrain;
  terrain->SpatialCell(actor->placement.position.x, actor->placement.position.z, x, y);
  column = x;
  row = y;
  return terrain;
}

// OFFSET: 0x00A97200
// FUNCTION: fn_17201
bool UIWindowMgr::HasTitleAtActorCell(std::uint32_t aid) {
  CRenderObject* actor = g_modeMgr.GetGameMode()->scene->GetGameActorByAidIncludeMe(aid);
  if (actor == nullptr) {
    return true;
  } else {
    int titleColumn = 0;
    int titleRow = 0;
    int column;
    int row;
    C3dAttr*& terrain = LocateOnTerrain(actor, column, row);
    for (UIWindow*& window : this->rendered) {
      if (typeid(*window) == typeid(UIMerchantShopTitle)) {
        CRenderObject* owner = g_session.FindGameActor(static_cast<UIMerchantShopTitle*>(window)->ownerAid);
        if (owner == nullptr) {
          return true;
        }

        terrain->SpatialCell(owner->placement.position.x, owner->placement.position.z, titleColumn, titleRow);
        if (titleColumn == column && titleRow == row) {
          return true;
        }
      } else if (typeid(*window) == typeid(UIChatRoomTitle)) {
        const int roomId = static_cast<UIChatRoomTitle*>(window)->info.id;
        if (roomId == 0) {
          return true;
        }

        const std::uint32_t ownerAid = g_modeMgr.GetGameMode()->FindChatRoomActorId(roomId);
        if (ownerAid == 0) {
          return true;
        }

        CRenderObject* owner = g_session.FindGameActor(ownerAid);
        if (owner == nullptr) {
          return true;
        }

        terrain->SpatialCell(owner->placement.position.x, owner->placement.position.z, titleColumn, titleRow);
        if (titleColumn == column && titleRow == row) {
          return true;
        }
      }
    }

    return false;
  }
}

// OFFSET: 0x00A97490
// FUNCTION: fn_17204
void UIWindowMgr::CancelActiveDialog() {
  UIWindow* window = this->changeNameWnd ? static_cast<UIWindow*>(this->changeNameWnd) : this->bookWnd;
  if (window) {
    window->SendMsg(nullptr, UM_LEFTPUSH, 0, 0, 0, 0);
    return;
  }

  for (auto entry = this->rendered.begin(); entry != this->rendered.end(); ++entry) {
    if ((*entry)->IsFrameWnd()) {
      (*entry)->SendMsg(nullptr, UM_LEFTPUSH, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00A96C60
// FUNCTION: fn_17193
bool UIWindowMgr::HasMiniPartyMember(std::uint32_t accountId) {
  for (auto it = this->snapExcluded.begin(); it != this->snapExcluded.end(); ++it) {
    if (accountId != static_cast<UIMiniPartyWnd*>(*it)->GetMember().accountId) {
      continue;
    }
    return true;
  }
  return false;
}
