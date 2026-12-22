#include "UI/Clan/UIClanWnd.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Session/Session.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdio>
#include <cstring>
#include <windows.h>

// OFFSET: 0x0084CCD0
// FUNCTION: fn_51240
UIClanInfoManageWnd::~UIClanInfoManageWnd() = default;

// OFFSET: 0x0084CBD0
// FUNCTION: fn_10625
UIClanInfoManageWnd::UIClanInfoManageWnd() : UIClanWnd(), m_emblem(nullptr) {}

// OFFSET: 0x0084CD30
// FUNCTION: fn_47517
UIClanWnd::~UIClanWnd() {}

// OFFSET: 0x0084CEF0
// FUNCTION: fn_10628
int UIClanInfoManageWnd::Tab() {
  return 0;
}

// OFFSET: 0x0084CF00
// FUNCTION: fn_46596
inline void UIClanInfoManageWnd::CreateTitle() {
  if (!this->m_title) {
    const char* title = LookupMessage(MSI_CLAN_INFOMANAGE);
    this->m_title = new UIStaticText();
    this->m_title->SetSize(62, 15);
    this->m_title->SetTextFitted(title);
    this->m_title->Move(3, 22);
    this->AddChild(this->m_title);
    this->AddCloseButton("Ctrl+G", 0);
  }
}

// OFFSET: 0x0084CFD0
// FUNCTION: fn_10629
void UIClanInfoManageWnd::OnCreate(int width, int height) {
  this->CreateTitle();

  this->allyRow = -1;
  this->hostileRow = -1;
  if (g_clanInfo->m_hasClan) {
    g_clanInfo->allyClanCount = 1;
  }

  this->LoadEmblem();
}

// OFFSET: 0x0084D0D0
// FUNCTION: fn_10630
void UIClanInfoManageWnd::Paint() {
  UIClanWnd::Paint();
  char text[1024];
  std::memset(text, 0, sizeof(text));
  std::sprintf(text, "%s : %s", LookupMessage(MSI_CLAN_NAME), g_clanInfo->m_clanName.c_str());
  this->DrawTextAt(8, 49, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s : %d", LookupMessage(MSI_CLAN_LEVEL), g_clanInfo->allyClanCount);
  this->DrawTextAt(8, 65, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s : %s", LookupMessage(MSI_CLAN_MASTER_NAME), g_clanInfo->m_masterName.c_str());
  this->DrawTextAt(8, 81, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s : ", LookupMessage(MSI_CLAN_NUM_MEMBER));
  this->DrawTextAt(8, 97, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s", "유저인터페이스\\basic_interface\\grp_online.bmp");
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(text)));
  this->DrawBitmap(128, 95, bitmap, true);
  std::sprintf(text, "   %d", g_clanInfo->m_connectedMembers);
  this->DrawTextAt(138, 97, text, 0, 0, 12, 0, 0, 0);

  {
    std::string map = g_clanInfo->m_mapName;
    if (map.size() > 4) {
      map.replace(map.find(".gat"), std::string(".rsw").size(), ".rsw");
    }
    map = g_session.GetMapDisplayName(map.c_str());
    std::sprintf(text, "%s : %s", LookupMessage(MSI_CLAN_MANAGE_LAND), map.c_str());
    this->DrawTextAt(8, 113, text, 0, 0, 12, 0, 0, 0);
  }

  if (g_clanInfo->m_clanId != 0) {
    char path[256];
    std::memset(path, 0, sizeof(path));
    std::sprintf(path, "유저인터페이스\\clan_system\\clan_illust%02d.bmp", g_clanInfo->m_clanId);
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
    if (!bitmap) {
      bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\illust\\펫_포포링.bmp")));
    }
    this->DrawBitmap(8, 145, bitmap, true);
  } else {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\illust\\펫_포포링.bmp")));
    this->DrawBitmap(50, 145, bitmap, true);
  }

  std::sprintf(text, "%s", LookupMessage(MSI_CLAN_MARK));
  this->DrawTextAt(200, 65, text, 0, 0, 12, 0, 0, 0);
  {
    unsigned red, green, blue;
    g_skinInfo.PaletteChannels(6, 2, red, green, blue);
    this->FillRegion(279, 64, 26, 26, RGB(red, green, blue));
  }
  if (g_clanInfo->m_clanId != 0) {
    this->DrawBitmap(280, 65, this->m_emblem, true);
  }
  std::sprintf(text, "%s", LookupMessage(MSI_ALLY_CLAN));
  this->DrawTextAt(200, 139, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s", LookupMessage(MSI_HOSTILITY_CLAN));
  this->DrawTextAt(200, 213, text, 0, 0, 12, 0, 0, 0);

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(14, 6, red, green, blue);
  this->FillRegion(200, 155, 168, 48, RGB(red, green, blue));
  int row = 0;
  for (auto relation = g_clanInfo->m_relations.begin(); relation != g_clanInfo->m_relations.end(); ++relation) {
    const int y = 157 + row * 16;
    if (y >= 205) {
      break;
    }
    if (relation->kind == 0) {
      if (row == this->allyRow) {
        unsigned rowRed, rowGreen, rowBlue;
        g_skinInfo.PaletteChannels(6, 2, rowRed, rowGreen, rowBlue);
        this->FillRegion(204, y, 80, 16, RGB(rowRed, rowGreen, rowBlue));
      }
      this->DrawTextAt(204, y, relation->name.c_str(), 0, 0, 12, 0, 0, 0);
      ++row;
    }
  }

  g_skinInfo.PaletteChannels(14, 6, red, green, blue);
  this->FillRegion(200, 229, 168, 48, RGB(red, green, blue));
  row = 0;
  for (auto relation = g_clanInfo->m_relations.begin(); relation != g_clanInfo->m_relations.end(); ++relation) {
    const int y = 231 + row * 16;
    if (y >= 279) {
      break;
    }
    if (relation->kind == 1) {
      if (row == this->hostileRow) {
        unsigned rowRed, rowGreen, rowBlue;
        g_skinInfo.PaletteChannels(6, 2, rowRed, rowGreen, rowBlue);
        this->FillRegion(204, y, 80, 16, RGB(rowRed, rowGreen, rowBlue));
      }
      this->DrawTextAt(204, y, relation->name.c_str(), 0, 0, 12, 0, 0, 0);
      ++row;
    }
  }
}

// OFFSET: 0x0084CE60
// FUNCTION: fn_46595
inline void UIClanWnd::DrawTabBackground() {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(10, 2, red, green, blue);
  this->FillRegion(0, 17, this->geometry.width, 24, RGB(red, green, blue));
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(1, 18, 64, 23, RGB(red, green, blue));
}

// OFFSET: 0x0084D8F0
// FUNCTION: fn_10631
void UIClanWnd::Paint() {
  this->DrawTabBackground();
  this->DrawTitleBar(false, "", 0);

  unsigned bodyRed, bodyGreen, bodyBlue;
  g_skinInfo.PaletteChannels(14, 6, bodyRed, bodyGreen, bodyBlue);
  this->FillRegion(0, 41, this->geometry.width, this->geometry.height - 41, RGB(bodyRed, bodyGreen, bodyBlue));
  g_skinInfo.PaletteChannels(2, 2, bodyRed, bodyGreen, bodyBlue);
  this->FillRegion(1, 41, this->geometry.width - 2, this->geometry.height - 41, RGB(bodyRed, bodyGreen, bodyBlue));
  this->DrawButtonBar(2, 0, 1);
}

// OFFSET: 0x0084DA30
// FUNCTION: fn_10632
void UIClanInfoManageWnd::OnLBtnDown(int x, int y) {
  UIFrameWnd::OnLBtnDown(x, y);
}

// OFFSET: 0x0084DA40
// FUNCTION: fn_10633
int UIClanInfoManageWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMMAND:
    if (a1 == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_CLANINFOMANAGEWND);
    }
    return 0;
  case UM_REFRESH:
    this->LoadEmblem();
    this->InvalidateChildren();
    return 0;
  }

  return UIClanWnd::SendMsg(sender, message, a1, a2, a3, a4);
}

// OFFSET: 0x0084DAE0
// FUNCTION: fn_10634
int UIClanWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_REFRESH:
    this->InvalidateChildren();
    return 0;
  case UM_SETINFO:
    this->m_saved = reinterpret_cast<ClanWndInfo*>(a1);
    if (!this->m_saved->IsValid()) {
      this->m_saved->Reset();
    }
    this->Move(this->m_saved->x, this->m_saved->y);
    return 0;
  }

  return UIFrameWnd::SendMsg(sender, message, a1, a2, a3, a4);
}

// OFFSET: 0x0084DB50
// FUNCTION: fn_10635
void UIClanInfoManageWnd::LoadEmblem() {
  if (g_clanInfo->m_hasClan == true) {
    char path[256];
    std::memset(path, 0, sizeof(path));
    std::sprintf(path, "유저인터페이스\\clan_system\\clan_emblem%02d.bmp", g_clanInfo->m_clanId);
    this->m_emblem = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
    if (!this->m_emblem) {
      this->m_emblem = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\clan_system\\clan_emblem01.bmp")));
    }
  }
}

// OFFSET: 0x0084DC00
// FUNCTION: fn_10636
void UIClanWnd::StoreInfo() {
  if (this->m_saved) {
    this->m_saved->x = this->geometry.x;
    this->m_saved->y = this->geometry.y;
    this->m_saved->width = this->geometry.width;
    this->m_saved->height = this->geometry.height;
  }
}
