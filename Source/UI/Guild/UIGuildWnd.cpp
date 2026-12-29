#include "Render/DeviceContext/DCSurface.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Guild/UIGuildWnd.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "File/ShortcutFilename.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/EmblemResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Guild/UIAgitWnd.h"
#include "UI/Guild/UIGuildHelperWnd.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Text/FormatString.h"
#include <windows.h>
#include <timeapi.h>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cstdlib>
#include <zlib.h>
#include "Contents/Guild/GuildInfo.h"

#include "Resource/MSGSTRINGID.h"
#include "Client/Application/Launcher.h"
#include "Render/Textures/Texture.h"
#include "Client/Input/Mouse.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Emblems/EmblemDataMgr.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "File/File.h"
#include "File/FileEnumeration.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Text/UITextViewer.h"
// GLOBAL: gl_24999
int g_guildMemberColumnWidths[6] = {98, 65, 53, 39, 39, 76};

// GLOBAL: gl_25001
int g_guildPositionColumnWidths[6] = {50, 100, 60, 60, 60, 60};

// GLOBAL: gl_24918
int g_guildPositionRowHeight = 19;

// GLOBAL: gl_24919
int g_guildBanishedColumnWidths[2] = {82, 292};

// GLOBAL: gl_24920
int g_guildBanishedRowHeight = 19;

// GLOBAL: gl_24921
int g_guildTotalInfoRowHeight = 19;

// GLOBAL: gl_24990
int g_guildTotalInfoColumnWidths[4] = {151, 82, 70, 70};

// OFFSET: 0x00954F40
// FUNCTION: fn_49386
// OFFSET: 0x00955B80
// FUNCTION: fn_13026
UIGuildMemberManageWnd::~UIGuildMemberManageWnd() = default;

// OFFSET: 0x00480440
// FUNCTION: fn_49106
// GLOBAL: gl_24994
std::string g_guildNamelessTag = "<NAMELESS>";

// OFFSET: 0x00957D30
// FUNCTION: fn_13044
int UIGuildBanishedMemberWnd::Tab() {
  return GUILD_TAB_BANISHED;
}

// OFFSET: 0x00957D40
// FUNCTION: fn_13045
int UIGuildInfoManageWnd::Tab() {
  return GUILD_TAB_INFO;
}

// OFFSET: 0x00957D50
// FUNCTION: fn_13046
int UIGuildMemberManageWnd::Tab() {
  return GUILD_TAB_MEMBERS;
}

// OFFSET: 0x00957D80
// FUNCTION: fn_13049
int UIGuildSkillWnd::Tab() {
  return GUILD_TAB_SKILLS;
}

// OFFSET: 0x00957D90
// FUNCTION: fn_13050
int UIGuildTotalInfoWnd::Tab() {
  return GUILD_TAB_TOTAL_INFO;
}

// OFFSET: 0x0095F860
// FUNCTION: fn_13080
void UIGuildWnd::Paint() {
  this->DrawTabs(this->Tab());

  this->DrawTitleBar(false, "", 0);
  unsigned borderRed, borderGreen, borderBlue;
  g_skinInfo.PaletteChannels(14, 6, borderRed, borderGreen, borderBlue);
  this->FillRegion(0, 41, this->geometry.width, this->geometry.height - 41, RGB(borderRed, borderGreen, borderBlue));
  g_skinInfo.PaletteChannels(2, 2, borderRed, borderGreen, borderBlue);
  this->FillRegion(1, 41, this->geometry.width - 2, this->geometry.height - 41, RGB(borderRed, borderGreen, borderBlue));
  this->DrawButtonBar(2, 0, 1);
}

// OFFSET: 0x00960020
// FUNCTION: fn_13091
void UIGuildWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  if (y <= 41) {
    const int current = this->Tab();
    this->Tab();
    const int tab = x / 66;
    if (tab < 6 && current != tab) {
      this->SendMsg(nullptr, UM_CHANGE_GUILD_TAB, tab, 0, 0, 0);
    }
  }
}

// OFFSET: 0x0095FE10
// FUNCTION: fn_13087
void UIGuildNoticeWnd::OnLBtnDown(int x, int y) {
  UIGuildWnd::OnLBtnDown(x, y);
}

// OFFSET: 0x009602E0
// FUNCTION: fn_13100
void UIGuildMemberManageWnd::OnProcess() {
  if (this->m_buttonTime != 0 && timeGetTime() > this->m_buttonTime + 400) {
    UIButton* button = this->m_button;
    this->m_buttonTime = 0;
    button->SetDisabled(0);
    button->Invalidate();
  }
}

// OFFSET: 0x00960330
// FUNCTION: fn_13101
void UIGuildPositionManageWnd::OnProcess() {
  if (this->m_buttonTime != 0 && timeGetTime() > this->m_buttonTime + 400) {
    UIButton* button = this->m_button;
    this->m_buttonTime = 0;
    button->SetDisabled(0);
    button->Invalidate();
  }
}

// OFFSET: 0x00958050
// FUNCTION: fn_13054
void UIGuildPositionManageWnd::Invalidate() {
  this->UIWindow::Invalidate();
  g_windowMgr.SetFocus(nullptr);
}

// OFFSET: 0x00957800
// FUNCTION: fn_45690
int UIGuildMemberManageWnd::MemberIndexAt(int x, int y) {
  if (x >= 5 && x <= 382 && y >= 66 && y <= 283) {
    const int index = (y - 66) / (this->m_rowSpacing + 36) + this->m_columns * this->m_scrollTop;
    if (index >= this->m_members.size()) {
      return -1;
    }
    return index;
  }
  return -1;
}

// OFFSET: 0x009603C0
// FUNCTION: fn_13103
void UIGuildMemberManageWnd::OnRBtnDown(int x, int y) {
  const int previous = this->m_hoverRow;
  const int row = this->MemberIndexAt(x, y);

  this->m_hoverRow = row;
  if (previous != row) {
    this->Invalidate();
  }
}

// OFFSET: 0x00960620
// FUNCTION: fn_13108
void UIGuildMemberManageWnd::OnRBtnUp(int, int) {
  this->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
}

// OFFSET: 0x00960640
// FUNCTION: fn_13109
void UIGuildSkillWnd::OnRBtnUp(int, int) {
  this->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
}

enum { kGuildWheelMaxRows = 3 };

// OFFSET: 0x00960960
// FUNCTION: fn_13111
void UIGuildBanishedMemberWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    const int step = std::min<int>(this->m_visibleRows - 1, kGuildWheelMaxRows);
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x009609B0
// FUNCTION: fn_13112
void UIGuildMemberManageWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    const int step = std::min<int>(this->m_visibleRows - 1, kGuildWheelMaxRows);
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00960A00
// FUNCTION: fn_13113
void UIGuildPositionManageWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    const int step = std::min<int>(this->m_visibleRows - 1, kGuildWheelMaxRows);
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00960A50
// FUNCTION: fn_13114
void UIGuildSkillWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    const int step = std::min<int>(this->m_visibleRows - 1, kGuildWheelMaxRows);
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00960AA0
// FUNCTION: fn_13115
void UIGuildTotalInfoWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    const int step = std::min<int>(this->m_visibleRows - 1, kGuildWheelMaxRows);
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00954020
// FUNCTION: fn_13005
UIGuildWnd::UIGuildWnd()
    : UIFrameWnd(0), m_saved(nullptr) {
  for (int index = 0; index < 6; ++index) {
    this->m_tabs[index] = nullptr;
  }
}

// OFFSET: 0x00955220
// FUNCTION: fn_47475
UIGuildWnd::~UIGuildWnd() = default;

// OFFSET: 0x00953900
// FUNCTION: fn_12995
UIGuildBanishedMemberWnd::UIGuildBanishedMemberWnd()
    : UIGuildWnd() {
}

// OFFSET: 0x00954D90
// FUNCTION: fn_51174
UIGuildBanishedMemberWnd::~UIGuildBanishedMemberWnd() = default;

// OFFSET: 0x009539C0
// FUNCTION: fn_12997
UIGuildInfoManageWnd::UIGuildInfoManageWnd()
    : UIGuildWnd(), emblemFiles(), emblemMenuEntries(), m_emblemData(0), m_emblemSize(0), m_guildId(g_guildInfo.m_guildId) {
}

// OFFSET: 0x00954E40
// FUNCTION: fn_51106
UIGuildInfoManageWnd::~UIGuildInfoManageWnd() {
  this->ReleaseEmblemData();
}

// OFFSET: 0x00953B00
// FUNCTION: fn_12999
UIGuildMemberManageWnd::UIGuildMemberManageWnd()
    : UIGuildWnd(), memberMenuEntries(), m_scrollTop(0), m_hoverRow(10), m_columns(1), m_visibleRows(6), selectedMemberRow(0),
      m_scrollable(0), m_rowSpacing(0), m_members(), membersByCharacterId(), m_sortOrders() {
  this->m_buttonTime = 0;
  this->m_scrollBar = nullptr;
  for (int index = 0; index < 6; ++index) {
    this->m_rowButtons[index] = nullptr;
  }
  this->m_sortColumn = -1;

  for (auto it = this->m_sortOrders.begin(); it != this->m_sortOrders.end(); ++it) {
    it->second = GuildSortOrder::None;
  }
}

// OFFSET: 0x00953D10
// FUNCTION: fn_13000
UIGuildNoticeWnd::UIGuildNoticeWnd() : UIGuildWnd() {
}

// OFFSET: 0x00954FF0
// FUNCTION: fn_51175
UIGuildNoticeWnd::~UIGuildNoticeWnd() = default;

// OFFSET: 0x00953D70
// FUNCTION: fn_13001
UIGuildPositionManageWnd::UIGuildPositionManageWnd()
    : UIGuildWnd(), m_buttonTime(0) {
  for (int index = 0; index < 11; ++index) {
    this->inviteChecks[index] = 0;
    this->expelChecks[index] = 0;
    this->storageChecks[index] = 0;
    this->positionNameEdits[index] = 0;
    this->taxEdits[index] = 0;
    this->positionNameLabels[index] = 0;
    this->taxLabels[index] = 0;
  }
}

// OFFSET: 0x00955050
// FUNCTION: fn_51178
UIGuildPositionManageWnd::~UIGuildPositionManageWnd() = default;

// OFFSET: 0x00953E80
// FUNCTION: fn_13002
UIGuildSkillWnd::UIGuildSkillWnd() : UIGuildWnd() {
  this->m_actionButtons[0] = nullptr;
  this->m_actionButtons[1] = nullptr;
  this->m_hoverIndex = -1;
  this->m_columns = 1;
  this->m_saved = nullptr;
  this->m_scrollTop = 0;
}

// OFFSET: 0x009550F0
// FUNCTION: fn_51177
UIGuildSkillWnd::~UIGuildSkillWnd() = default;

// OFFSET: 0x00956050
// FUNCTION: fn_13035
bool CompareWideText(const char* left, const char* right) {
  wchar_t wideLeft[260];
  wchar_t wideRight[260];
  memset(wideLeft, 0, sizeof(wideLeft));
  memset(wideRight, 0, sizeof(wideRight));
  MultiByteToWideChar(CP_ACP, 0, left, -1, wideLeft, 260);
  MultiByteToWideChar(CP_ACP, 0, right, -1, wideRight, 260);
  if (wcscmp(wideLeft, wideRight) < 0) {
    return true;
  }
  return false;
}

// OFFSET: 0x009578F0
// FUNCTION: fn_13039
int UIGuildSkillWnd::SkillIndexAt(int x, int y) {
  if (x >= 40 && y >= 41 && y < this->m_visibleRows * 32 + 41) {
    const int row = (y - 41) / 32;
    int visible = 0;
    int index = 0;
    for (auto skill = this->m_skills.begin(); skill != this->m_skills.end(); ++skill, ++index) {
      if (index >= this->m_scrollTop * this->m_columns) {
        if (visible == this->m_columns * row) {
          return index;
        }
        ++visible;
      }
    }
  }

  return -1;
}

// OFFSET: 0x00957850
// FUNCTION: fn_13038
int UIGuildPositionManageWnd::PositionIndexAt(int x, int y) {
  if (x <= this->geometry.width - 14 && x >= 4 && y >= g_guildPositionRowHeight + 46 && y < (this->m_visibleRows + 1) * g_guildPositionRowHeight + 46) {
    const int row = (y - g_guildPositionRowHeight - 46) / g_guildPositionRowHeight;
    int visible = 0;
    int index = 0;
    for (auto position = this->m_positions.begin(); position != this->m_positions.end(); ++position, ++index) {
      if (index >= this->m_scrollTop * this->m_columns) {
        if (visible == this->m_columns * row) {
          return index;
        }
        ++visible;
      }
    }
  }

  return -1;
}

// OFFSET: 0x00957A90
// FUNCTION: fn_13041
GuildPositionEntry& UIGuildPositionManageWnd::PositionAt(int index, int* found) {
  *found = 1;
  int current = 0;
  // GLOBAL: gl_24922
  static GuildPositionEntry s_emptyGuildPosition;

  for (auto position = this->m_positions.begin(); position != this->m_positions.end(); ++position, ++current) {
    if (index == current) {
      return *position;
    }
  }

  *found = 0;
  return s_emptyGuildPosition;
}

// OFFSET: 0x00957BB0
// FUNCTION: fn_13042
CSkillInfo UIGuildSkillWnd::SkillAt(int index) {
  int current = 0;
  CSkillInfo result(0);
  for (auto skill = this->m_skills.begin(); skill != this->m_skills.end(); ++skill, ++current) {
    if (index == current) {
      result = *skill;
      break;
    }
  }

  return result;
}

// OFFSET: 0x00957CA0
// FUNCTION: fn_13043
CSkillInfo UIGuildSkillWnd::VisibleSkillAt(int row) {
  int index = 0;
  for (auto skill = this->m_skills.begin(); skill != this->m_skills.end(); ++skill, ++index) {
    if (row + this->m_scrollTop == index) {
      return *skill;
    }
  }

  return CSkillInfo(0);
}

// OFFSET: 0x0095FE20
// FUNCTION: fn_13088
void UIGuildPositionManageWnd::OnLBtnDown(int x, int y) {
  UIGuildWnd::OnLBtnDown(x, y);
  const int previous = this->m_hoverIndex;
  this->m_hoverIndex = this->PositionIndexAt(x, y);
  if (previous != this->m_hoverIndex) {
    this->Invalidate();
  }
}

// OFFSET: 0x00960430
// FUNCTION: fn_13104
void UIGuildPositionManageWnd::OnRBtnDown(int x, int y) {
  const int previous = this->m_hoverIndex;
  this->m_hoverIndex = this->PositionIndexAt(x, y);
  if (previous != this->m_hoverIndex) {
    this->Invalidate();
  }
}

// OFFSET: 0x00960470
// FUNCTION: fn_13105
void UIGuildSkillWnd::OnRBtnDown(int x, int y) {
  const int previous = this->m_hoverIndex;
  this->m_hoverIndex = this->SkillIndexAt(x, y);
  if (previous != this->m_hoverIndex) {
    this->Invalidate();
  }
}

// OFFSET: 0x00960BA0
// FUNCTION: fn_13117
void UIGuildMemberManageWnd::UpdateScroll() {
  if (!this->m_scrollBar) {
    return;
  }

  this->m_visibleRows = 6 - this->m_rowSpacing * 6 / 36;
  const int visible = this->m_visibleRows;
  const int rows = this->m_members.size() / this->m_columns + (this->m_members.size() % this->m_columns != 0);
  const int range = rows - visible < 0 ? 0 : rows - visible;

  this->m_scrollable = range != 0;
  if (range != 0) {
    this->m_scrollBar->SetRange(range, visible, rows);
    int& top = this->m_scrollTop;
    if (top < 0) {
      top = 0;
    }
    const int last = rows - this->m_visibleRows;
    if (top > last) {
      top = last;
    }
    this->m_scrollBar->SetPosition(top);
  } else {
    this->m_scrollTop = 0;
    this->m_scrollBar->SetRange(0, visible, rows);
  }

  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x00960C80
// FUNCTION: fn_13118
void UIGuildPositionManageWnd::UpdateScroll() {
  if (!this->m_scrollBar) {
    return;
  }

  const int visible = this->m_visibleRows;
  const int rows = this->m_positions.size() / this->m_columns + (this->m_positions.size() % this->m_columns != 0);
  const int range = rows - visible < 0 ? 0 : rows - visible;

  this->m_scrollable = range != 0;
  if (range != 0) {
    this->m_scrollBar->SetRange(range, visible, rows);
    int& top = this->m_scrollTop;
    if (top < 0) {
      top = 0;
    }
    const int last = rows - this->m_visibleRows;
    if (top > last) {
      top = last;
    }
    this->m_scrollBar->SetPosition(top);
  } else {
    this->m_scrollTop = 0;
    this->m_scrollBar->SetRange(0, visible, rows);
  }

  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x00960D30
// FUNCTION: fn_13119
void UIGuildSkillWnd::UpdateScroll() {
  if (!this->m_scrollBar) {
    return;
  }

  const int visible = this->m_visibleRows;
  const int rows = this->m_skills.size() / this->m_columns + (this->m_skills.size() % this->m_columns != 0);
  const int range = rows - visible < 0 ? 0 : rows - visible;

  this->m_scrollable = range != 0;
  if (range != 0) {
    this->m_scrollBar->SetRange(range, visible, rows);
    int& top = this->m_scrollTop;
    if (top < 0) {
      top = 0;
    }
    const int last = rows - this->m_visibleRows;
    if (top > last) {
      top = last;
    }
    this->m_scrollBar->SetPosition(top);
  } else {
    this->m_scrollTop = 0;
    this->m_scrollBar->SetRange(0, visible, rows);
  }

  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x00960230
// FUNCTION: fn_13099
void UIGuildInfoManageWnd::OnProcess() {
  const std::string name = g_guildMgr->GetEmblemFilename(this->m_guildId);
  CEmblemRes* emblem = static_cast<CEmblemRes*>(ResourceMgr::Instance().Load(name));
  if (emblem && emblem->gif.frameChanged == true) {
    this->Invalidate();
  }
}

// OFFSET: 0x009656F0
// FUNCTION: fn_52156
void RequestGuildInfo() {
  g_guildInfo.infoRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, GUILD_MENU_INFO, 0, 0, 0);
  g_guildInfo.membersRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, GUILD_MENU_MEMBERS, 0, 0, 0);
}

// OFFSET: 0x009656A0
// FUNCTION: fn_13140
void UIGuildWnd::StoreInfo() {
  if (this->m_saved) {
    this->m_saved->x = this->geometry.x;
    this->m_saved->y = this->geometry.y;
    this->m_saved->width = this->geometry.width;
    this->m_saved->height = this->geometry.height;
    this->m_saved->tab = this->Tab();
  }
}

// OFFSET: 0x009572E0
// FUNCTION: fn_50879
void UIGuildWnd::DrawTabs(int tab) {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(10, 2, red, green, blue);
  this->FillRegion(0, 17, this->geometry.width, 24, RGB(red, green, blue));

  for (int x = 1, index = 0; x < 397; x += 66, ++index) {
    int shade;
    int tone;
    if (tab == index) {
      shade = 2;
      tone = 2;
    } else {
      shade = 14;
      tone = 6;
    }
    g_skinInfo.PaletteChannels(shade, tone, red, green, blue);
    this->FillRegion(x, 18, 64, 23, RGB(red, green, blue));
  }
}

// OFFSET: 0x00957EF0
// FUNCTION: fn_13053
void UIGuildWnd::CreateTabs() {
  if (this->m_tabs[0]) {
    return;
  }

  if (g_guildInfo.guildTabBitmask == -1) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENUINTERFACE, 0, 0, 0, 0);
  }

  const char* names[6];
  names[0] = LookupMessage(MSI_GUILDINFOMANAGE);
  names[1] = LookupMessage(MSI_GUILDMEMBERMANAGE);
  names[2] = LookupMessage(MSI_GUILDPOSITIONMANAGE);
  names[3] = LookupMessage(MSI_GUILDSKILL);
  names[4] = LookupMessage(MSI_GUILDBANISHEDMEMBER);
  names[5] = LookupMessage(MSI_GUILDNOTICE);

  for (int index = 0; index < 6; ++index) {
    this->m_tabs[index] = new UIStaticText();
    this->m_tabs[index]->SetSize(62, 15);
    this->m_tabs[index]->SetTextFitted(names[index]);
    this->m_tabs[index]->Move(index * 66 + 3, 22);
    this->AddChild(this->m_tabs[index]);
  }

  this->AddCloseButton("Alt+G", 0);
}

// OFFSET: 0x00964D50
// FUNCTION: fn_13135
int UIGuildWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_SETINFO:
    this->m_saved = reinterpret_cast<GuildWndInfo*>(a1);
    if (!this->m_saved->IsValid()) {
      this->m_saved->Reset();
    }
    this->Move(this->m_saved->x, this->m_saved->y);
    break;
  case UM_REFRESH:
    this->InvalidateChildren();
    return 0;
  case UM_CHANGE_GUILD_TAB: {
    int permissions[7] = {0, 1, 2, 4, 16, 128, 64};
    switch (a1) {
    case GUILD_TAB_MEMBERS:
    case GUILD_TAB_POSITIONS:
    case GUILD_TAB_BANISHED:
    case GUILD_TAB_NOTICE:
      if ((permissions[a1] & g_guildInfo.guildTabBitmask) == 0) {
        return 0;
      }
      break;
    case GUILD_TAB_TOTAL_INFO:
      return 0;
    }

    g_windowMgr.CloseWindow(WID_GUILDWND);
    switch (a1) {
    case GUILD_TAB_INFO:
      g_windowMgr.EnsureWindow(WID_GUILDINFOMANAGEWND);
      return 0;
    case GUILD_TAB_MEMBERS:
      g_windowMgr.EnsureWindow(WID_GUILDMEMBERMANAGEWND);
      return 0;
    case GUILD_TAB_POSITIONS:
      g_windowMgr.EnsureWindow(WID_GUILDPOSITIONMANAGEWND);
      return 0;
    case GUILD_TAB_SKILLS:
      g_windowMgr.EnsureWindow(WID_GUILDSKILLWND);
      return 0;
    case GUILD_TAB_BANISHED:
      g_windowMgr.EnsureWindow(WID_GUILDBANISHEDMEMBERWND);
      return 0;
    case GUILD_TAB_NOTICE:
      g_windowMgr.EnsureWindow(WID_GUILDNOTICEWND);
      return 0;
    case GUILD_TAB_TOTAL_INFO:
      g_windowMgr.EnsureWindow(WID_GUILDTOTALINFOWND);
      return 0;
    }
    break;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  return 0;
}

// OFFSET: 0x00960AF0
// FUNCTION: fn_13116
void UIGuildBanishedMemberWnd::UpdateScroll() {
  if (!this->m_scrollBar) {
    return;
  }

  const int visible = this->m_visibleRows;
  const int rows = g_guildInfo.bannedMembers.size() / this->m_columns + (g_guildInfo.bannedMembers.size() % this->m_columns != 0);
  const int range = rows - visible < 0 ? 0 : rows - visible;

  this->m_scrollable = range != 0;
  if (range != 0) {
    this->m_scrollBar->SetRange(range, visible, rows);
    int& top = this->m_scrollTop;
    if (top < 0) {
      top = 0;
    }
    const int last = rows - this->m_visibleRows;
    if (top > last) {
      top = last;
    }
    this->m_scrollBar->SetPosition(top);
  } else {
    this->m_scrollTop = 0;
    this->m_scrollBar->SetRange(0, visible, rows);
  }

  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x009573B0
// FUNCTION: fn_51458
GuildInfo::BannedMember UIGuildBanishedMemberWnd::BanishedMemberAt(int index, int* found) {
  int current = 0;
  *found = 1;
  GuildInfo::BannedMember result;

  for (auto member = g_guildInfo.bannedMembers.begin(); member != g_guildInfo.bannedMembers.end(); ++member, ++current) {
    if (index == current) {
      return *member;
    }
  }

  *found = 0;
  return result;
}

// OFFSET: 0x00957760
// FUNCTION: fn_45689
int UIGuildBanishedMemberWnd::MemberIndexAt(int x, int y) {
  if (x <= this->geometry.width - 14 && x >= 4 && y >= g_guildBanishedRowHeight + 46 && y < (this->m_visibleRows + 1) * g_guildBanishedRowHeight + 46) {
    const int row = (y - g_guildBanishedRowHeight - 46) / g_guildBanishedRowHeight;
    int visible = 0;
    int index = 0;
    const auto& members = g_guildInfo.bannedMembers;
    for (auto member = members.begin(); member != members.end(); ++member, ++index) {
      if (index >= this->m_scrollTop * this->m_columns) {
        if (visible == this->m_columns * row) {
          return index;
        }
        ++visible;
      }
    }
  }
  return -1;
}

// OFFSET: 0x0095FBF0
// FUNCTION: fn_13083
void UIGuildBanishedMemberWnd::OnLBtnDown(int x, int y) {
  UIGuildWnd::OnLBtnDown(x, y);
  const int previous = this->m_hoverRow;
  const int hover = this->MemberIndexAt(x, y);

  this->m_hoverRow = hover;
  if (previous != hover) {
    this->Invalidate();
  }
}

// OFFSET: 0x00961600
// FUNCTION: fn_13125
int UIGuildBanishedMemberWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMMAND:
    if (a1 == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_GUILDWND);
      return 0;
    }
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scrollTop;
    int top;
    if (message == UM_SCROLLVERTPAGEUP) {
      top = previous - this->m_visibleRows + 1;
    } else {
      top = (message == UM_SCROLLVERTPAGEDOWN ? this->m_visibleRows - 1 : a1) + previous;
    }
    this->m_scrollTop = top;
    if (previous != top) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scrollTop - previous;
  }
  case UM_REFRESH:
    this->InvalidateChildren();
    this->UpdateScroll();
    break;
  default:
    return UIGuildWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  return 0;
}

// OFFSET: 0x00960DE0
// FUNCTION: fn_13120
void UIGuildTotalInfoWnd::UpdateScroll() {
  if (!this->m_scrollBar) {
    return;
  }

  const int visible = this->m_visibleRows;
  const int rows = g_guildInfo.guildList.size() / this->m_columns + (g_guildInfo.guildList.size() % this->m_columns != 0);
  const int range = rows - visible < 0 ? 0 : rows - visible;

  this->m_scrollable = range != 0;
  if (range != 0) {
    this->m_scrollBar->SetRange(range, visible, rows);
    int& top = this->m_scrollTop;
    if (top < 0) {
      top = 0;
    }
    const int last = rows - this->m_visibleRows;
    if (top > last) {
      top = last;
    }
    this->m_scrollBar->SetPosition(top);
  } else {
    this->m_scrollTop = 0;
    this->m_scrollBar->SetRange(0, visible, rows);
  }

  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x00957600
// FUNCTION: fn_51461
GuildTotalInfoEntry UIGuildTotalInfoWnd::GuildAt(int index, int* found) {
  int current = 0;
  *found = 1;
  GuildTotalInfoEntry result;

  for (auto guild = g_guildInfo.guildList.begin(); guild != g_guildInfo.guildList.end(); ++guild, ++current) {
    if (index == current) {
      return *guild;
    }
  }

  *found = 0;
  return result;
}

// OFFSET: 0x00957970
// FUNCTION: fn_45691
int UIGuildTotalInfoWnd::GuildIndexAt(int x, int y) {
  if (x <= this->geometry.width - 14 && x >= 4 && y >= g_guildTotalInfoRowHeight + 46 && y < (this->m_visibleRows + 1) * g_guildTotalInfoRowHeight + 46) {
    const int row = (y - g_guildTotalInfoRowHeight - 46) / g_guildTotalInfoRowHeight;
    int visible = 0;
    int index = 0;
    const auto& entries = g_guildInfo.guildList;
    for (auto entry = entries.begin(); entry != entries.end(); ++entry, ++index) {
      if (index >= this->m_scrollTop * this->m_columns) {
        if (visible == this->m_columns * row) {
          return index;
        }
        ++visible;
      }
    }
  }
  return -1;
}

// OFFSET: 0x0095FF60
// FUNCTION: fn_13090
void UIGuildTotalInfoWnd::OnLBtnDown(int x, int y) {
  UIGuildWnd::OnLBtnDown(x, y);
  const int previous = this->m_hoverRow;
  const int hover = this->GuildIndexAt(x, y);

  this->m_hoverRow = hover;
  if (previous != hover) {
    this->Invalidate();
  }
}

// OFFSET: 0x00964C90
// FUNCTION: fn_13134
int UIGuildTotalInfoWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMMAND:
    if (a1 == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_GUILDWND);
    }
    return 0;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scrollTop;
    int top;
    if (message == UM_SCROLLVERTPAGEUP) {
      top = previous - this->m_visibleRows + 1;
    } else {
      top = (message == UM_SCROLLVERTPAGEDOWN ? this->m_visibleRows - 1 : a1) + previous;
    }
    this->m_scrollTop = top;
    if (previous != top) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scrollTop - previous;
  }
  default:
    return UIGuildWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }
}

// OFFSET: 0x0095D3A0
// FUNCTION: fn_13066
void UIGuildTotalInfoWnd::OnCreate(int, int) {
  this->CreateTabs();
  if (std::strcmp(g_guildInfo.masterName.c_str(), "") == 0) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  }

  g_guildInfo.masterCharacterId = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, GUILD_MENU_UNKNOWN_5, 0, 0, 0);
  this->m_scrollTop = 0;
  this->m_hoverRow = 0;
  this->m_columns = 1;
  this->m_visibleRows = 12;
  this->m_scrollable = 0;
  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(this->geometry.width - 15, 63, SCROLLBAR_VERTICAL, this->geometry.height - 87);
  this->AddChild(this->m_scrollBar);

  for (int index = 0; index < 12; ++index) {
    this->m_rows[index] = new UIStaticText();
    this->m_rows[index]->SetSize(g_guildBanishedColumnWidths[0] - 4, 15);
    this->m_rows[index]->SetTextFitted("");
    this->m_rows[index]->Move(8, index * g_guildTotalInfoRowHeight + 63);
    this->AddChild(this->m_rows[index]);
  }

  this->UpdateScroll();
}

// OFFSET: 0x00958740
// FUNCTION: fn_13057
void UIGuildBanishedMemberWnd::OnCreate(int, int) {
  this->CreateTabs();
  if (std::strcmp(g_guildInfo.masterName.c_str(), "") == 0) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  }

  g_guildInfo.bansRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, GUILD_MENU_EXPULSIONS, 0, 0, 0);
  this->m_scrollTop = 0;
  this->m_hoverRow = 0;
  this->m_columns = 1;
  this->m_visibleRows = 11;
  this->m_scrollable = 0;
  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(this->geometry.width - 15, 63, SCROLLBAR_VERTICAL, this->geometry.height - 87);
  this->AddChild(this->m_scrollBar);

  for (int index = 0; index < 11; ++index) {
    this->m_names[index] = new UIStaticText();
    this->m_names[index]->SetSize(g_guildBanishedColumnWidths[0] - 4, 15);
    this->m_names[index]->SetTextFitted("");
    this->m_names[index]->Move(8, index * g_guildBanishedRowHeight + 63);
    this->AddChild(this->m_names[index]);

    this->m_reasons[index] = new UIStaticText();
    this->m_reasons[index]->SetSize(g_guildBanishedColumnWidths[1] - 4, 15);
    this->m_reasons[index]->SetTextFitted("");
    this->m_reasons[index]->Move(g_guildMemberColumnWidths[0] + 58, index * g_guildBanishedRowHeight + 63);
    this->AddChild(this->m_reasons[index]);
  }

  this->UpdateScroll();
}

// INLINED
static int RightAligned(const UIWindow* window, const UIWindow* child, int margin) {
  return window->geometry.width - child->geometry.width - margin;
}

// INLINED
static int BottomAligned(const UIWindow* window, const UIWindow* child, int margin) {
  return window->geometry.height - child->geometry.height - margin;
}

// OFFSET: 0x00958FF0
// FUNCTION: fn_13059
void UIGuildInfoManageWnd::OnCreate(int, int) {
  this->CreateTabs();
  this->m_allyRow = -1;
  this->m_hostileRow = -1;
  if (std::strcmp(g_guildInfo.masterName.c_str(), "") == 0) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  }

  g_guildInfo.bansRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, GUILD_MENU_EXPULSIONS, 0, 0, 0);
  g_guildInfo.infoRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  g_guildInfo.membersRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 1, 0, 0, 0);

  {
    const std::string prefix("유저인터페이스\\");
    this->m_editButton = new UIBitmapButton();
    this->m_editButton->SetBitmap((prefix + "btn_edit" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_editButton->SetBitmap((prefix + "btn_edit_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_editButton->SetBitmap((prefix + "btn_edit_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_editButton->SetSize(this->m_editButton->BitmapWidth(), this->m_editButton->BitmapHeight());
    if (g_guildInfo.isMaster) {
      this->m_editButton->Move(RightAligned(this, this->m_editButton, 8), 69);
    } else {
      this->m_editButton->Move(-200, -200);
    }
    this->m_editButton->SetId(ID_CHANGE_GUILE_EMBLEM);
    this->AddChild(this->m_editButton);

    this->m_disbandButton = new UIBitmapButton();
    this->m_disbandButton->SetBitmap("유저인터페이스\\btn_disBand.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_disbandButton->SetBitmap("유저인터페이스\\btn_disBand_a.bmp", BUTTON_STATE_HOVER, 0);
    this->m_disbandButton->SetBitmap("유저인터페이스\\btn_disBand_b.bmp", BUTTON_STATE_PRESSED, 0);
    this->m_disbandButton->SetSize(this->m_disbandButton->BitmapWidth(), this->m_disbandButton->BitmapHeight());
    if (g_guildInfo.isMaster) {
      this->m_disbandButton->Move(RightAligned(this, this->m_disbandButton, 15), BottomAligned(this, this->m_disbandButton, 5));
    } else {
      this->m_disbandButton->Move(-200, -200);
    }
    this->m_disbandButton->SetId(ID_DISBAND_GUILD);
    this->AddChild(this->m_disbandButton);
  }

  this->m_agitList = new UIListBoxAgit;
  this->m_agitList->SetSize(95, 158);
  this->m_agitList->Move(this->TextWidth(LookupMessage(MSI_GUILD_MANAGE_LAND), 0, 0, 12, 0, 0) + 19, 129);
  this->m_agitList->lineHeight = 13;
  this->m_agitList->SetId(ID_AGIT_LIST);
  this->AddChild(this->m_agitList);

  this->m_agitMenu = new UIListBoxAgitMenu();
  this->m_agitMenu->SetSize(120, 35);
  this->m_agitMenu->SetId(ID_AGIT_MENU);
  this->m_agitMenu->Show(WINDOW_HIDDEN);
  this->m_agitMenu->AddLine(LookupMessage(MSI_GUILD_AGIT_MOVE_AGIT));
  this->m_agitMenu->AddLine(LookupMessage(MSI_GUILD_AGIT_INVESTMENT_INFO));
  this->AddChild(this->m_agitMenu);
  this->RefreshAgitList();
}

// OFFSET: 0x00957DA0
// FUNCTION: fn_13051
void UIGuildInfoManageWnd::HideAgitMenu() {
  if (this->m_agitMenu && this->m_agitMenu->geometry.visible) {
    this->m_agitMenu->Show(WINDOW_HIDDEN);
    this->m_agitMenu->m_agitIndex = -1;
    this->Invalidate();
  }
}

// OFFSET: 0x00965460
// FUNCTION: fn_51465
void UIGuildInfoManageWnd::ShowAgitMenu(int x, int y) {
  if (this->m_agitMenu) {
    this->m_agitMenu->Move(x, y);
    this->m_agitMenu->Show(WINDOW_VISIBLE);
    this->m_agitMenu->m_agitIndex = this->m_agitList->selected;
    this->Invalidate();
  }
}

// OFFSET: 0x00960380
// FUNCTION: fn_13102
void UIGuildInfoManageWnd::OnRBtnDown(int, int) {
  this->HideAgitMenu();
}

// OFFSET: 0x0095FCF0
// FUNCTION: fn_13085
void UIGuildInfoManageWnd::OnLBtnDown(int x, int y) {
  UIGuildWnd::OnLBtnDown(x, y);
  this->HideAgitMenu();
}

// OFFSET: 0x00960540
// FUNCTION: fn_13107
void UIGuildInfoManageWnd::OnRBtnUp(int x, int y) {
  if (x < 201 || x > 287) {
    return;
  }

  int top = 157;
  if (y > top && y < top + 3 * 16) {
    const int count = g_guildInfo.CountRelatedGuilds(0);
    this->m_allyRow = -1;
    this->m_hostileRow = -1;
    if (count != 0) {
      this->m_allyRow = (y - top) / 16;
      if (count > this->m_allyRow) {
        this->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
      }
    }
  } else {
    top += 74;
    if (y <= top || y >= top + 3 * 16) {
      return;
    }

    const int count = g_guildInfo.CountRelatedGuilds(1);
    this->m_allyRow = -1;
    this->m_hostileRow = -1;
    if (count != 0) {
      this->m_hostileRow = (y - top) / 16;
      if (count > this->m_hostileRow) {
        this->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
      }
    }
  }

  this->Invalidate();
}

// OFFSET: 0x00957DE0
// FUNCTION: fn_13052
void UIGuildInfoManageWnd::RefreshAgitList() {
  this->m_agitList->Clear();
  const int count = g_guildInfo.GetAgitCount();
  if (count != 0) {
    for (int index = 0; index < count; ++index) {
      const int agitId = g_guildInfo.GetAgitId(index);
      char* agitName = nullptr;
      g_session.m_hotkeyScript->Call("get_agit_name", "d>s", agitId, &agitName);
      if (strnlen(agitName, 256) != 0) {
        this->m_agitList->AddLine(agitName);
      }
    }
  }
}

// OFFSET: 0x00962310
// FUNCTION: fn_13128
int UIGuildLeaveReasonDescWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  switch (a1) {
  case ID_OK: {
    CMode* gameMode = g_modeMgr.currentMode;
    gameMode->SendMsg(MM_REQ_LEAVE_GUILD, reinterpret_cast<int>(this->m_reasonEdit->Text()), 0, 0, 0);
    g_windowMgr.CloseWindow(WID_GUILDLEAVEREASONDESCWND);
    break;
  }
  case ID_CANCEL:
    g_windowMgr.CloseWindow(WID_GUILDLEAVEREASONDESCWND);
    break;
  }

  return 0;
}

// OFFSET: 0x009652D0
// FUNCTION: fn_13137
std::string UIGuildWnd::StripNamelessTag(const std::string& name) {
  std::string result(name);
  const std::size_t position = name.find(g_guildNamelessTag);
  if (position != std::string::npos) {
    result.clear();
    result = name.substr(0, position);
  }

  return result;
}

// OFFSET: 0x0095E8A0
// FUNCTION: fn_13075
void UIGuildNoticeWnd::Paint() {
  UIGuildWnd::Paint();
  char label[64];
  std::sprintf(label, "%s:", LookupMessage(MSI_TITLE));
  this->DrawTextAt(5, 67, label, 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(5, 86, LookupMessage(MSI_CONTENTS), 0, 0, 12, 0, 0, 0);
  this->DrawRightAlignedText(this->geometry.width - 7, 266, FormatOwnedString("[%d/%d]", this->m_bodyEdit->Length(), 119).c_str(), 0, 0, 12, 0, 0);
}

// OFFSET: 0x00960E90
// FUNCTION: fn_13121
void UIGuildSkillWnd::UpdateSkillButtons() {
  int row = 0;
  for (int y = 34; y < 272; y += 34, ++row) {
    CSkillInfo skill = this->VisibleSkillAt(row);
    if (g_guildInfo.isMaster && row < this->m_visibleRows && this->m_scrollTop + row < this->m_skills.size() && g_session.m_guildSkillPoint &&
        skill.available && skill.upgradable) {
      this->m_levelUpButtons[row]->Move(78, y + 11);
    } else {
      this->m_levelUpButtons[row]->Move(-200, y - 17);
    }
    this->m_previousButtons[row]->Move(-200, y);
    this->m_nextButtons[row]->Move(-200, y);
  }
}

// OFFSET: 0x00957A10
// FUNCTION: fn_13040
bool UIGuildMemberManageWnd::GetMember(int index, GuildInfo::Member& member) {
  int current = 0;
  for (auto entry = this->m_members.begin(); entry != this->m_members.end(); ++entry, ++current) {
    if (index == current) {
      member = *entry;
      return true;
    }
  }

  return false;
}

struct GuildMemberNameOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return CompareWideText(left.name.c_str(), right.name.c_str());
  }
};

struct GuildMemberNameDescendingOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return !CompareWideText(left.name.c_str(), right.name.c_str());
  }
};

struct GuildMemberPositionOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.positionId < right.positionId;
  }
};

struct GuildMemberPositionDescendingOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.positionId > right.positionId;
  }
};

struct GuildMemberJobOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return CompareWideText(g_session.GetJobName(left.job, -1), g_session.GetJobName(right.job, -1));
  }
};

struct GuildMemberJobDescendingOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return !CompareWideText(g_session.GetJobName(left.job, -1), g_session.GetJobName(right.job, -1));
  }
};

struct GuildMemberLevelOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.level < right.level;
  }
};

struct GuildMemberLevelDescendingOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.level > right.level;
  }
};

struct GuildMemberExpRatioOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.expRatio < right.expRatio;
  }
};

struct GuildMemberExpRatioDescendingOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.expRatio > right.expRatio;
  }
};

struct GuildMemberExpOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.exp < right.exp;
  }
};

struct GuildMemberExpDescendingOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.exp > right.exp;
  }
};

// OFFSET: 0x00960660
// FUNCTION: fn_13110
void UIGuildMemberManageWnd::SortMembers(int column) {
  if (this->m_sortColumn != column) {
    this->m_sortColumn = column;
    this->m_sortOrders[this->m_sortColumn] = GuildSortOrder::Ascending;
  } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
    this->m_sortOrders[this->m_sortColumn] = GuildSortOrder::Descending;
  } else {
    this->m_sortOrders[this->m_sortColumn] = GuildSortOrder::Ascending;
  }

  switch (column) {
  case GUILD_MEMBER_COLUMN_NAME:
    if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
      this->m_members.sort(GuildMemberNameOrder());
    } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
      this->m_members.sort(GuildMemberNameDescendingOrder());
    }
    break;
  case GUILD_MEMBER_COLUMN_POSITION:
    if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
      this->m_members.sort(GuildMemberPositionOrder());
    } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
      this->m_members.sort(GuildMemberPositionDescendingOrder());
    }
    break;
  case GUILD_MEMBER_COLUMN_JOB:
    if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
      this->m_members.sort(GuildMemberJobOrder());
    } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
      this->m_members.sort(GuildMemberJobDescendingOrder());
    }
    break;
  case GUILD_MEMBER_COLUMN_LEVEL:
    if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
      this->m_members.sort(GuildMemberLevelOrder());
    } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
      this->m_members.sort(GuildMemberLevelDescendingOrder());
    }
    break;
  case GUILD_MEMBER_COLUMN_EXP_RATIO:
    if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
      this->m_members.sort(GuildMemberExpRatioOrder());
    } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
      this->m_members.sort(GuildMemberExpRatioDescendingOrder());
    }
    break;
  case GUILD_MEMBER_COLUMN_EXP:
    if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
      this->m_members.sort(GuildMemberExpOrder());
    } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
      this->m_members.sort(GuildMemberExpDescendingOrder());
    }
    break;
  }

  this->Invalidate();
}

// OFFSET: 0x0095FD40
// FUNCTION: fn_13086
void UIGuildMemberManageWnd::OnLBtnDown(int x, int y) {
  UIGuildWnd::OnLBtnDown(x, y);
  int left = 5;
  if (x >= left + 1 && x <= left + 376 && y >= 47 && y <= 66) {
    int column = 0;
    for (++left; column < 6; ++column) {
      const int right = g_guildMemberColumnWidths[column] + left;
      if (left <= x && x <= right) {
        this->SortMembers(column);
        return;
      }
      left = right + 1;
    }
    return;
  }

  const int previous = this->m_hoverRow;
  this->m_hoverRow = this->MemberIndexAt(x, y);
  if (previous != this->m_hoverRow) {
    this->Invalidate();
  }
}

// OFFSET: 0x0095F130
// FUNCTION: fn_13077
void UIGuildSkillWnd::Paint() {
  UIGuildWnd::Paint();
  int drawn = 0;
  int index = 0;
  auto skill = this->m_skills.begin();
  while (skill != this->m_skills.end()) {
    if (index < this->m_scrollTop * this->m_columns) {
      ++skill;
      ++index;
    } else {
      const int x = drawn % this->m_columns * 32;
      const int y = drawn / this->m_columns * 34;
      if (this->m_hoverIndex == index) {
        unsigned red, green, blue;
        g_skinInfo.PaletteChannels(6, 2, red, green, blue);
        if (skill->level == 0) {
          g_skinInfo.PaletteChannels(10, 2, red, green, blue);
        } else if (skill->spCost == 0) {
          g_skinInfo.PaletteChannels(14, 2, red, green, blue);
        }
        this->FillRegion(x + 104, y + 43, 164, 28, RGB(red, green, blue));
      }

      char text[80];
      g_session.ItemBitmapPath(skill->name, text);
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(text)));
      this->DrawBitmap(x + 44, y + 45, bitmap, true);
      unsigned gray;
      if (skill->level != 0) {
        if (g_serviceType == ServiceBrazil) {
          std::sprintf(text, "Nv : %d", skill->level);
        } else {
          std::sprintf(text, "Lv : %d", skill->level);
        }
        this->DrawTextAt(x + 113, y + 58, text, 0, 0, 12, 0, 0, 0);
        if (skill->type == SKILLTYPE_PASSIVE) {
          std::sprintf(text, LookupMessage(MSI_PASSIVE));
        } else {
          std::sprintf(text, "Sp : %d", skill->spCost);
        }
        this->DrawTextAt(x + 212, y + 58, text, 0, 0, 12, 0, 0, 0);
        gray = 0;
      } else {
        gray = 120;
      }

      this->DrawTextAt(x + 112, y + 46, skill->DisplayName(), 0, 0, 12, RGB(gray, gray, gray), 0, 0);
      ++drawn;
      ++skill;
      ++index;
      if (drawn == this->m_visibleRows * this->m_columns) {
        break;
      }
    }
  }

  char points[64];
  std::sprintf(points, "SkillPoint : %d", g_session.m_guildSkillPoint);
  this->DrawTextAt(this->geometry.width - 100, this->geometry.height - 20, points, 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x0095E9B0
// FUNCTION: fn_13076
void UIGuildPositionManageWnd::Paint() {
  UIGuildWnd::Paint();
  for (int index = 0; index < 11; ++index) {
    if (this->inviteChecks[index]) {
      this->inviteChecks[index]->Move(-200, -200);
    }
    if (this->expelChecks[index]) {
      this->expelChecks[index]->Move(-200, -200);
    }
    if (this->positionNameEdits[index]) {
      this->positionNameEdits[index]->Move(-200, -200);
    }
    if (this->taxEdits[index]) {
      this->taxEdits[index]->Move(-200, -200);
    }
    if (this->positionNameLabels[index]) {
      this->positionNameLabels[index]->Move(-200, -200);
    }
    if (this->taxLabels[index]) {
      this->taxLabels[index]->Move(-200, -200);
    }
    if (this->storageChecks[index]) {
      this->storageChecks[index]->Move(-200, -200);
    }
  }

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(14, 6, red, green, blue);
  this->FillRegion(4, 45, this->geometry.width - 22, this->geometry.height - g_guildPositionRowHeight - 69, RGB(red, green, blue));

  const int cellHeight = g_guildPositionRowHeight - 1;
  int widths[6];
  for (int i = 0; i < 6; ++i) {
    widths[i] = g_guildPositionColumnWidths[i];
  }
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  for (int row = 0; row < 12; ++row) {
    int x = 0;
    for (int column = 0; column < 6; ++column) {
      const int width = widths[column];
      this->FillRegion(x + 5, row * g_guildPositionRowHeight + 46, width, cellHeight, RGB(red, green, blue));
      x += width + 1;
    }
  }

  const char* headers[6];
  headers[0] = LookupMessage(MSI_GRADE);
  headers[1] = LookupMessage(MSI_POSITION_NAME);
  headers[2] = LookupMessage(MSI_JOIN_AUTHORITY);
  headers[3] = LookupMessage(MSI_PENALTY_AUTORITY);
  headers[4] = LookupMessage(MSI_GUILD_STORAGE_PERMISSON);
  headers[5] = LookupMessage(MSI_CONTRIBUTION_PERCENT);
  int x = 0;
  for (int column = 0; column < 6; ++column) {
    this->DrawTextAt(x + 8, 49, headers[column], 0, 0, 12, 0, 0, 0);
    x += widths[column] + 1;
  }

  int drawn = 0;
  int index = 0;
  for (auto position = this->m_positions.begin(); position != this->m_positions.end(); ++position, ++index) {
    if (index < this->m_scrollTop * this->m_columns) {
      continue;
    }

    const int y = drawn / this->m_columns * g_guildPositionRowHeight + 68;
    if (this->m_hoverIndex == index) {
      unsigned hoverRed, hoverGreen, hoverBlue;
      g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
      this->FillRegion(5, y - 3, this->geometry.width - 24, 18, RGB(hoverRed, hoverGreen, hoverBlue));
    }

    char buffer[512];
    char path[128];
    std::sprintf(buffer, "%d", position->id);
    this->DrawTextAt(8, y, buffer, 0, 0, 12, 0, 0, 0);
    if (this->positionNameEdits[drawn]) {
      this->positionNameEdits[drawn]->SetText(position->name.c_str());
      this->positionNameEdits[drawn]->Move(g_guildPositionColumnWidths[0] + 9, y - 2);
    } else if (this->positionNameLabels[drawn]) {
      this->positionNameLabels[drawn]->SetTextFitted(position->name.c_str());
      this->positionNameLabels[drawn]->Move(g_guildPositionColumnWidths[0] + 9, y - 2);
    }

    const int canInvite = position->canInvite;
    UICheckBox* inviteCheck = this->inviteChecks[drawn];
    if (inviteCheck) {
      inviteCheck->geometry.state = canInvite;
      inviteCheck->Invalidate();
      this->inviteChecks[drawn]->Move(g_guildPositionColumnWidths[1] + g_guildPositionColumnWidths[0] + 10, y);
    } else {
      std::sprintf(path, "유저인터페이스\\checkbox_%d.bmp", canInvite != 0);
      this->DrawBitmap(
        g_guildPositionColumnWidths[1] + g_guildPositionColumnWidths[0] + 10, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path))),
        false
      );
    }

    const int canExpel = position->canExpel;
    UICheckBox* expelCheck = this->expelChecks[drawn];
    if (expelCheck) {
      expelCheck->geometry.state = canExpel;
      expelCheck->Invalidate();
      this->expelChecks[drawn]->Move(g_guildPositionColumnWidths[0] + 11 + g_guildPositionColumnWidths[1] + g_guildPositionColumnWidths[2], y);
    } else {
      std::sprintf(path, "유저인터페이스\\checkbox_%d.bmp", canExpel != 0);
      this->DrawBitmap(
        g_guildPositionColumnWidths[0] + 11 + g_guildPositionColumnWidths[1] + g_guildPositionColumnWidths[2], y,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path))), false
      );
    }

    const int canStorage = position->canStorage;
    UICheckBox* storageCheck = this->storageChecks[drawn];
    if (storageCheck) {
      storageCheck->geometry.state = canStorage;
      storageCheck->Invalidate();
      this->storageChecks[drawn]->Move(
        g_guildPositionColumnWidths[0] + 12 + g_guildPositionColumnWidths[2] + g_guildPositionColumnWidths[3] + g_guildPositionColumnWidths[1], y
      );
    } else {
      std::sprintf(path, "유저인터페이스\\checkbox_%d.bmp", canStorage != 0);
      this->DrawBitmap(
        g_guildPositionColumnWidths[0] + 12 + g_guildPositionColumnWidths[2] + g_guildPositionColumnWidths[3] + g_guildPositionColumnWidths[1], y,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path))), false
      );
    }

    if (this->taxEdits[drawn]) {
      std::sprintf(buffer, "%d", position->tax);
      this->taxEdits[drawn]->SetText(buffer);
      this->taxEdits[drawn]->Move(
        g_guildPositionColumnWidths[0] + 13 + g_guildPositionColumnWidths[3] + g_guildPositionColumnWidths[4] + g_guildPositionColumnWidths[2] +
          g_guildPositionColumnWidths[1],
        y - 2
      );
      this->DrawTextAt(g_guildPositionColumnWidths[5] / 2 + g_guildPositionColumnWidths[4] + g_guildPositionColumnWidths[3] + g_guildPositionColumnWidths[2] +
          g_guildPositionColumnWidths[1] + g_guildPositionColumnWidths[0] + 13,
        y, "%", 0, 0, 12, 0, 0, 0
      );
    } else if (this->taxLabels[drawn]) {
      std::sprintf(buffer, "%d %s", position->tax, "%");
      this->taxLabels[drawn]->SetText(buffer, 0);
      this->taxLabels[drawn]->Move(
        g_guildPositionColumnWidths[0] + 13 + g_guildPositionColumnWidths[3] + g_guildPositionColumnWidths[4] + g_guildPositionColumnWidths[2] +
          g_guildPositionColumnWidths[1],
        y - 2
      );
    }

    if (drawn + 1 == this->m_visibleRows * this->m_columns) {
      return;
    }
    ++drawn;
  }
}

// OFFSET: 0x00956820
// FUNCTION: fn_51454
void UIGuildInfoManageWnd::ReleaseEmblemData() {
  if (this->m_emblemData) {
    delete[] this->m_emblemData;
    this->m_emblemData = 0;
    this->m_emblemSize = 0;
  }
}

// OFFSET: 0x00956850
// FUNCTION: fn_45688
void UIGuildInfoManageWnd::DrawEmblem() {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(6, 2, red, green, blue);
  this->FillRegion(299, 64, 26, 26, RGB(red, green, blue));
  const std::string emblemName = g_guildMgr->GetEmblemFilename(this->m_guildId);
  CEmblemRes* emblem = static_cast<CEmblemRes*>(ResourceMgr::Instance().Load(emblemName));
  if (emblem) {
    this->DrawBitmap(300, 65, &emblem->gif, true);
  }
}

// OFFSET: 0x0095DB80
// FUNCTION: fn_13072
void UIGuildInfoManageWnd::Paint() {
  UIGuildWnd::Paint();
  GuildInfo& guild = g_guildInfo;
  char text[1024];
  std::sprintf(text, "%s : %s", LookupMessage(MSI_GUILDNAME), guild.guildName.c_str());
  this->DrawTextAt(8, 49, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s : %d", LookupMessage(MSI_GUILDLEVEL), guild.guildLevel);
  this->DrawTextAt(8, 65, text, 0, 0, 12, 0, 0, 0);
  {
    const std::string master = this->StripNamelessTag(g_guildInfo.masterName);
    std::sprintf(text, "%s : %s", LookupMessage(MSI_GUILD_MASTER_NAME), master.c_str());
    this->DrawTextAt(8, 81, text, 0, 0, 12, 0, 0, 0);
  }
  std::sprintf(text, "%s : %d / %d", LookupMessage(MSI_GUILD_NUM_MEMBER), guild.memberCount, guild.maxMemberCount);
  this->DrawTextAt(8, 97, text, 0, 0, 12, 0, 0, 0);

  const int width = this->TextWidth(text, 0, 0, 12, 0, 0);
  std::sprintf(text, "%s", "유저인터페이스\\basic_interface\\grp_online.bmp");
  CBitmapRes* online = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(text)));
  int x;
  if (g_serviceType == ServiceKorea) {
    this->DrawBitmap(128, 95, online, true);
    std::sprintf(text, "   %d", guild.onlineMemberCount);
    x = 138;
  } else {
    this->DrawBitmap(width + 16, 95, online, true);
    std::sprintf(text, " %d", guild.onlineMemberCount);
    this->TextWidth(LookupMessage(MSI_GUILD_MASTER_NAME), 0, 0, 12, 0, 0);
    x = online->image.width + 16 + width;
  }
  this->DrawTextAt(x, 97, text, 0, 0, 12, 0, 0, 0);

  std::sprintf(text, "%s : %d", LookupMessage(MSI_GUILD_AVG_MEMBER_LEVEL), guild.memberAverageLevel);
  this->DrawTextAt(8, 113, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s : %s", LookupMessage(MSI_GUILD_MANAGE_LAND), guild.manageLand.c_str());
  this->DrawTextAt(8, 129, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s : %d", LookupMessage(MSI_GUILD_EXP), guild.exp);
  this->DrawTextAt(200, 49, text, 0, 0, 12, guild.guildLevel >= 50 ? 0xFF : 0, 0, 0);
  std::sprintf(text, "%s", LookupMessage(MSI_GUILD_EMBLEM));
  this->DrawTextAt(200, 73, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s", LookupMessage(MSI_ALLY_GUILD));
  this->DrawTextAt(200, 139, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%s", LookupMessage(MSI_HOSTILITY_GUILD));
  this->DrawTextAt(200, 213, text, 0, 0, 12, 0, 0, 0);

  this->DrawEmblem();

  unsigned boxRed, boxGreen, boxBlue;
  g_skinInfo.PaletteChannels(14, 6, boxRed, boxGreen, boxBlue);
  this->FillRegion(200, 155, 168, 48, RGB(boxRed, boxGreen, boxBlue));
  int row = 0;
  for (auto related = guild.relatedGuilds.begin(); related != guild.relatedGuilds.end(); ++related) {
    const int y = row * 16 + 157;
    if (y >= 205) {
      break;
    }
    if (related->relation == 0) {
      if (row == this->m_allyRow) {
        unsigned hoverRed, hoverGreen, hoverBlue;
        g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
        this->FillRegion(204, y, 80, 16, RGB(hoverRed, hoverGreen, hoverBlue));
      }
      this->DrawTextAt(204, y, related->name.c_str(), 0, 0, 12, 0, 0, 0);
      ++row;
    }
  }

  g_skinInfo.PaletteChannels(14, 6, boxRed, boxGreen, boxBlue);
  this->FillRegion(200, 229, 168, 48, RGB(boxRed, boxGreen, boxBlue));
  row = 0;
  for (auto related = guild.relatedGuilds.begin(); related != guild.relatedGuilds.end(); ++related) {
    const int y = row * 16 + 231;
    if (y >= 279) {
      break;
    }
    if (related->relation == 1) {
      if (row == this->m_hostileRow) {
        unsigned hoverRed, hoverGreen, hoverBlue;
        g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
        this->FillRegion(204, y, 80, 16, RGB(hoverRed, hoverGreen, hoverBlue));
      }
      this->DrawTextAt(204, y, related->name.c_str(), 0, 0, 12, 0, 0, 0);
      ++row;
    }
  }
}

// OFFSET: 0x0095FE70
// FUNCTION: fn_13089
void UIGuildSkillWnd::OnLBtnDown(int x, int y) {
  const int previous = this->m_hoverIndex;
  this->m_hoverIndex = this->SkillIndexAt(x, y);
  if (previous != this->m_hoverIndex) {
    this->Invalidate();
  }

  if (g_replayAnimationScaling == 0) {
    CSkillInfo skill = this->SkillAt(this->m_hoverIndex);
    if (skill.available != 0 && skill.level != 0 && skill.type != SKILLTYPE_PASSIVE) {
      CGameMode* gameMode = g_modeMgr.GetGameMode();
      if (gameMode) {
        int level = g_session.UseLevel(skill.id);
        if (level == 0) {
          level = skill.level;
        }
        gameMode->BeginDragSkill(DRAG_SKILL, skill.id, skill.name, level, -1);
      }
    }

    UIGuildWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x0095F460
// FUNCTION: fn_13079
void UIGuildTotalInfoWnd::Paint() {
  UIGuildWnd::Paint();
  for (int index = 0; index < 12; ++index) {
    this->m_rows[index]->Move(-200, -200);
  }

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(14, 6, red, green, blue);
  this->FillRegion(4, 45, this->geometry.width - 22, this->geometry.height - 69, RGB(red, green, blue));

  const int cellHeight = g_guildTotalInfoRowHeight - 1;
  int widths[4];
  for (int i = 0; i < 4; ++i) {
    widths[i] = g_guildTotalInfoColumnWidths[i];
  }
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  for (int row = 0; row < 12; ++row) {
    int x = 0;
    for (int column = 0; column < 4; ++column) {
      const int width = widths[column];
      this->FillRegion(x + 5, row * g_guildTotalInfoRowHeight + 46, width, cellHeight, RGB(red, green, blue));
      x += width + 1;
    }
  }

  const char* headers[4];
  headers[0] = LookupMessage(MSI_GUILD_NAME);
  headers[1] = LookupMessage(MSI_GUILD_LEVEL);
  headers[2] = LookupMessage(MSI_GUILD_PEOPLE_COUNT);
  headers[3] = LookupMessage(MSI_RANKING);
  int x = 0;
  for (int column = 0; column < 4; ++column) {
    this->DrawTextAt(x + 8, 49, headers[column], 0, 0, 12, 0, 0, 0);
    x += widths[column] + 1;
  }

  const auto& entries = g_guildInfo.guildList;
  auto row = this->m_rows;
  int drawn = 0;
  int index = 0;
  for (auto entry = entries.begin(); entry != entries.end(); ++entry, ++index) {
    if (index < this->m_scrollTop * this->m_columns) {
      continue;
    }

    const int y = drawn / this->m_columns * g_guildBanishedRowHeight + 68;
    if (this->m_hoverRow == index) {
      unsigned hoverRed, hoverGreen, hoverBlue;
      g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
      this->FillRegion(5, y - 3, this->geometry.width - 24, 18, RGB(hoverRed, hoverGreen, hoverBlue));
    }

    char buffer[512];
    (*row)->SetTextFitted(entry->name.c_str());
    (*row)->Move(8, y);
    std::sprintf(buffer, "%d", entry->level);
    this->DrawTextAt(g_guildTotalInfoColumnWidths[0] + 9, y, buffer, 0, 0, 12, 0, 0, 0);
    std::sprintf(buffer, "%d/%d", entry->memberCount, entry->maxMembers);
    this->DrawTextAt(g_guildTotalInfoColumnWidths[0] + g_guildTotalInfoColumnWidths[1] + 10, y, buffer, 0, 0, 12, 0, 0, 0
    );
    std::sprintf(buffer, "%d", entry->ranking);
    this->DrawTextAt(g_guildTotalInfoColumnWidths[0] + g_guildTotalInfoColumnWidths[1] + g_guildTotalInfoColumnWidths[2] + 11, y, buffer, 0, 0, 12, 0, 0, 0
    );
    if (++drawn == this->m_visibleRows * this->m_columns) {
      return;
    }
    ++row;
  }
}

// OFFSET: 0x00959F10
// FUNCTION: fn_13061
void UIGuildMemberManageWnd::OnCreate(int, int) {
  this->CreateTabs();
  if (std::strcmp(g_guildInfo.masterName.c_str(), "") == 0) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  }

  g_guildInfo.membersRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 1, 0, 0, 0);
  this->m_members = g_guildInfo.m_members;
  this->m_rowSpacing += 8;

  for (int row = 0; row < 6; ++row) {
    this->m_rowTexts[1][row] = new UIStaticText();
    this->m_rowTexts[1][row]->SetSize(g_guildMemberColumnWidths[0] / 2 + 2, 15);
    this->m_rowTexts[1][row]->SetTextFitted("");
    this->m_rowTexts[1][row]->Move(8, (this->m_rowSpacing + 36) * row + 63);
    this->AddChild(this->m_rowTexts[1][row]);

    this->m_rowTexts[2][row] = new UIStaticText();
    this->m_rowTexts[2][row]->SetSize(g_guildMemberColumnWidths[1] - 16, 15);
    this->m_rowTexts[2][row]->SetTextFitted("");
    this->m_rowTexts[2][row]->Move(g_guildMemberColumnWidths[0] + 8, (this->m_rowSpacing + 36) * row + 63);
    this->AddChild(this->m_rowTexts[2][row]);

    this->m_rowTexts[3][row] = new UIStaticText();
    this->m_rowTexts[3][row]->SetSize(39, 15);
    this->m_rowTexts[3][row]->SetTextFitted("");
    this->m_rowTexts[3][row]->Move(g_guildMemberColumnWidths[0] + 58, (this->m_rowSpacing + 36) * row + 63);
    this->AddChild(this->m_rowTexts[3][row]);

    this->m_rowTexts[0][row] = new UIStaticText();
    this->m_rowTexts[0][row]->SetSize(39, 15);
    this->m_rowTexts[0][row]->SetTextFitted("");
    this->m_rowTexts[0][row]->Move(g_guildMemberColumnWidths[0] + 101, (this->m_rowSpacing + 36) * row + 63);
    this->AddChild(this->m_rowTexts[0][row]);
  }

  if (g_guildInfo.isMaster) {
    const std::string prefix("유저인터페이스\\basic_interface\\");
    for (int index = 0; index < 6; ++index) {
      UIBitmapButton** button = &this->m_rowButtons[index];
      *button = new UIBitmapButton();
      (*button)->SetBitmap((prefix + "txtbox_btn_a" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      (*button)->SetBitmap((prefix + "txtbox_btn_b" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      (*button)->SetBitmap((prefix + "txtbox_btn_c" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      (*button)->SetSize((*button)->BitmapWidth(), (*button)->BitmapHeight());
      (*button)->Move(142, index * 36 + 82);
      (*button)->SetId(ID_OPEN_MEMBER_POS_COMBO);
      this->AddChild(*button);
    }
  }

  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(this->geometry.width - 16, 43, SCROLLBAR_VERTICAL, this->m_rowSpacing + 241);
  this->AddChild(this->m_scrollBar);

  {
    const std::string prefix("유저인터페이스\\");
    int x = this->geometry.width - 61;
    int y = this->geometry.height - 23;
    this->m_button = new UIBitmapButton();
    this->m_button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_button->SetBitmap((prefix + "btn_ok_dis" + ".bmp").c_str(), BUTTON_STATE_DISABLED, 0);
    this->m_button->SetSize(this->m_button->BitmapWidth(), this->m_button->BitmapHeight());
    if (g_guildInfo.isMaster && !this->membersByCharacterId.empty()) {
      this->m_button->Move(x, y);
    } else {
      this->m_button->Move(-200, -200);
    }
    this->m_button->SetId(ID_OK);
    this->AddChild(this->m_button);
    this->m_message0 = ID_OK;
  }

  this->m_onlineCheck = new UICheckBox();
  this->m_onlineCheck->SetSize(240, 12);
  this->m_onlineCheck->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_GUILD_MEMBERLIST_SORT));
  this->m_onlineCheck->FitToText();
  this->m_onlineCheck->Move(12, this->geometry.height - 18);
  this->m_onlineCheck->SetChecked(g_session.m_guildMemberListSort);
  this->AddChild(this->m_onlineCheck);
  this->UpdateScroll();
}

// OFFSET: 0x00956130
// FUNCTION: fn_13036
void UIAgitMessageBox::InitializeMessageBox(const char* text, int width, int height) {
  this->SetSize(width, height);
  this->OnCreate(width, height);
  this->OnSize(width, height);

  UITextViewer* viewer = new UITextViewer();
  viewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned int red;
  unsigned int green;
  unsigned int blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  viewer->backgroundColor = rgb | 0xFF000000u;
  viewer->Invalidate();
  this->AddChild(viewer);
  viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), width / 6, 0, 0);

  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_YES, ID_NO};

  for (int index = 0; index < 2; ++index) {
    UIBitmapButton* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(this->geometry.width - (button->BitmapWidth() + 5) * (2 - index), height - 24);
    button->SetId(ids[index]);
    this->AddChild(button);
  }
}

// OFFSET: 0x0095D640
// FUNCTION: fn_13070
void UIGuildBanishedMemberWnd::Paint() {
  UIGuildWnd::Paint();
  for (int index = 0; index < 11; ++index) {
    this->m_names[index]->Move(-200, -200);
    this->m_reasons[index]->Move(-200, -200);
  }

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(14, 6, red, green, blue);
  this->FillRegion(4, 45, this->geometry.width - 22, this->geometry.height - g_guildBanishedRowHeight - 69, RGB(red, green, blue));

  const int cellHeight = g_guildBanishedRowHeight - 1;
  int widths[2];
  widths[0] = g_guildBanishedColumnWidths[0];
  widths[1] = g_guildBanishedColumnWidths[1];
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  for (int row = 0; row < 12; ++row) {
    int x = 0;
    for (int column = 0; column < 2; ++column) {
      const int width = widths[column];
      this->FillRegion(x + 5, row * g_guildBanishedRowHeight + 46, width, cellHeight, RGB(red, green, blue));
      x += width + 1;
    }
  }

  const char* headers[2];
  headers[0] = LookupMessage(MSI_NAME);
  headers[1] = LookupMessage(MSI_GUILD_KICK_REASON);
  int x = 0;
  for (int column = 0; column < 2; ++column) {
    this->DrawTextAt(x + 8, 49, headers[column], 0, 0, 12, 0, 0, 0);
    x += widths[column] + 1;
  }

  const auto& members = g_guildInfo.bannedMembers;
  int row = 0;
  int drawn = 0;
  int index = 0;
  for (auto member = members.begin(); member != members.end(); ++index) {
    if (index < this->m_scrollTop * this->m_columns) {
      ++member;
      continue;
    }

    const int y = drawn / this->m_columns * g_guildBanishedRowHeight + 68;
    if (this->m_hoverRow == index) {
      unsigned hoverRed, hoverGreen, hoverBlue;
      g_skinInfo.PaletteChannels(6, 2, hoverRed, hoverGreen, hoverBlue);
      this->FillRegion(5, y - 3, this->geometry.width - 24, 18, RGB(hoverRed, hoverGreen, hoverBlue));
    }

    const std::string name = this->StripNamelessTag(member->name);
    this->m_names[row]->SetTextFitted(name.c_str());
    this->m_names[row]->Move(8, y);

    char reason[260];
    memset(reason, 0, sizeof(reason));
    strncpy_s(reason, sizeof(reason), member->reason.c_str(), member->reason.size());
    if (g_forbiddenWords.Contains(reason) == true) {
      std::string masked("");
      g_forbiddenWords.Mask(reason, &masked);
    }
    this->m_reasons[row]->SetTextFitted(reason);
    this->m_reasons[row]->Move(g_guildBanishedColumnWidths[0] + 9, y);
    if (++drawn == this->m_visibleRows * this->m_columns) {
      break;
    }
    ++member;
    ++row;
  }
}

// OFFSET: 0x00956950
// FUNCTION: fn_13037
bool UIGuildMemberManageWnd::DrawMember(GuildInfo::Member& member, int& index, int row) {
  if (index < this->m_scrollTop * this->m_columns) {
    ++index;
    return false;
  }

  if (row >= 6 - this->m_rowSpacing * 6 / 36) {
    return false;
  }

  if (g_modeMgr.GetGameMode()) {
    member.name = LookupPlayerName(member.characterId);
  }
  if (member.name.size() == 0) {
    member.name = LookupMessage(MSI_NAMELESS_USER) + g_guildNamelessTag;
  }

  if (member.online == 1) {
    this->FillRegion(6, (this->m_rowSpacing + 36) * row + 67, 375, this->m_rowSpacing + 35, 0xE4FFE2);
  }

  if (this->m_hoverRow == index) {
    unsigned red, green, blue;
    g_skinInfo.PaletteChannels(6, 2, red, green, blue);
    this->FillRegion(6, (this->m_rowSpacing + 36) * row + 67, 375, this->m_rowSpacing + 35, RGB(red, green, blue));
  }

  if (member.online == 1) {
    const std::string headAct = g_session.GetHeadActName(member.job, member.sex, &member.head);
    const std::string headSpr = g_session.GetHeadSprName(member.job, member.sex, &member.head);
    CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(headAct.c_str()));
    CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(headSpr.c_str()));
    const ActionFrame& frame = action->Frame(0, 0);
    const std::uint32_t* palette = sprite->palette;
    const SpriteFrameCell& cell = frame.Cell(1);
    if (cell.image == -1) {
      return false;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    if (member.headPalette != 0) {
      const std::string headPal = g_session.GetHeadPalName(member.head, member.job, member.sex, member.headPalette);
      palette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(headPal.c_str()))->palette;
    }

    SpriteAtlasRecord record{};
    CTexture* texture;
    if (cell.imageType == 0) {
      texture = g_renderer->atlas.Find(image, palette, record);
      if (!texture) {
        texture = g_renderer->atlas.Insert(image, palette, record);
      }
    } else {
      texture = image->surface;
    }

    this->geometry.surface->DrawSurface(
      (this->m_rowSpacing - image->width + 36) / 2 + 6, (this->m_rowSpacing + 36) * row + 70, texture, static_cast<int>(record.u0 * 256.0f),
      static_cast<int>(record.v0 * 256.0f), image->width, image->height, cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
    );
  }

  {
    const int y = this->m_rowSpacing / 2 + (this->m_rowSpacing + 36) * row + 79;
    const std::string displayName = this->StripNamelessTag(member.name);
    this->m_rowTexts[1][row]->SetTextFittedCodePage(displayName.c_str());
    this->m_rowTexts[1][row]->Move(43, y - this->m_rowSpacing / 2);
    int x = g_guildMemberColumnWidths[0];
    this->m_rowTexts[2][row]->SetTextFittedCodePage(member.positionName.c_str());
    this->m_rowTexts[2][row]->Move(x + 11, y);
    if (this->m_rowButtons[row]) {
      this->m_rowButtons[row]->Move(150, y - 4);
    }

    x += g_guildMemberColumnWidths[1] + 8;
    const std::string job(g_session.GetJobName(member.job, member.sex));
    this->m_rowTexts[3][row]->SetTextFittedCodePage(job.c_str());
    this->m_rowTexts[3][row]->Move(x + 4, y);
    x += g_guildMemberColumnWidths[2] + 1;
    this->DrawRightAlignedText(g_guildMemberColumnWidths[3] + x - 4, y, FormatOwnedString("%d", member.level).c_str(), 0, 0, 12, 0, 0);
    x += g_guildMemberColumnWidths[3] + 1;
    this->DrawRightAlignedText(g_guildMemberColumnWidths[4] + x - 4, y, FormatOwnedString("%3.0f%%", member.expRatio).c_str(), 0, 0, 12, 0, 0);
    x += g_guildMemberColumnWidths[4] + 1;
    if (member.exp >= 0x7FFFFFFF) {
      this->DrawRightAlignedText(g_guildMemberColumnWidths[5] + x - 4, y, FormatOwnedString("%d", member.exp).c_str(), 0, 0, 12, 0xFF, 0);
    } else {
      this->DrawRightAlignedText(g_guildMemberColumnWidths[5] + x - 4, y, FormatOwnedString("%d", member.exp).c_str(), 0, 0, 12, 0, 0);
    }

    char lastLogin[128];
    const tm* lastOffline = _localtime32(&member.lastOfflineTime);
    strftime(lastLogin, sizeof(lastLogin), LookupMessage(MSI_TIME_TYPE4), lastOffline);
    this->DrawTextAt(8, y + 17, FormatOwnedString(LookupMessage(MSI_LAST_LOGIN), lastLogin).c_str(), 0, 0, 11, 0x404040, 0, 0);
    return true;
  }
}

// OFFSET: 0x0095ACC0
// FUNCTION: fn_13062
void UIGuildNoticeWnd::OnCreate(int, int) {
  this->CreateTabs();

  if (std::strcmp(g_guildInfo.masterName.c_str(), "") == 0) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  }

  this->m_titleEdit = new UIEditCtrlVarId();
  this->m_titleEdit->SetSize(this->geometry.width - 60, 16);
  this->m_titleEdit->Move(50, 66);
  this->m_titleEdit->maximum = 60;
  this->m_titleEdit->Background(242, 242, 242);
  this->m_titleEdit->SetId(ID_NOTICE_TITLE_EDIT);
  this->AddChild(this->m_titleEdit);
  g_windowMgr.SetFocus(this->m_titleEdit);
  this->m_titleEdit->SetText(g_guildInfo.subject.c_str());

  this->m_bodyEdit = new UIEditCtrl3();
  this->m_bodyEdit->SetSize(this->geometry.width - 10, 156);
  this->m_bodyEdit->invalidatesParent = 1;
  this->m_bodyEdit->Move(5, 104);
  this->m_bodyEdit->maximum = 119;
  this->m_bodyEdit->Background(242, 242, 242);
  this->AddChild(this->m_bodyEdit);
  this->m_bodyEdit->SetText(g_guildInfo.notice.c_str());

  const std::string prefix("유저인터페이스\\");
  this->m_sendButton = new UIBitmapButton();
  this->m_sendButton->SetBitmap((prefix + "btn_send" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->m_sendButton->SetBitmap((prefix + "btn_send_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->m_sendButton->SetBitmap((prefix + "btn_send_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  this->m_sendButton->SetSize(this->m_sendButton->BitmapWidth(), this->m_sendButton->BitmapHeight());

  if (g_guildInfo.isMaster != 0) {
    this->m_sendButton->Move(this->geometry.width - 46, this->geometry.height - 24);
  }

  this->m_sendButton->SetId(ID_SEND_GUILD_NOTICE);
  this->AddChild(this->m_sendButton);
}

// OFFSET: 0x00963BF0
// FUNCTION: fn_13130
int UIGuildNoticeWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMMAND:
    switch (a1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_GUILDWND);
      break;
    case ID_SEND_GUILD_NOTICE: {
      std::string body;
      body.assign(this->m_bodyEdit->Text());
      if (g_forbiddenWords.Contains(this->m_titleEdit->Text()) == true) {
        g_windowMgr.Confirm(LookupMessage(MSI_BAD_SENTANGE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
      if (g_forbiddenWords.Contains(body.c_str()) == true) {
        g_windowMgr.Confirm(LookupMessage(MSI_BAD_SENTANGE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
      if (g_guildInfo.isMaster) {
        CMode* gameMode = g_modeMgr.currentMode;
        gameMode->SendMsg(MM_GUILD_NOTICE, g_guildInfo.m_guildId, reinterpret_cast<int>(this->m_titleEdit->Text()), reinterpret_cast<int>(body.c_str()), 0);
      }
      this->InvalidateChildren();
      break;
    }
    }
    break;
  case UM_REFRESH:
    this->InvalidateChildren();
    break;
  default:
    return UIGuildWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  return 0;
}

// OFFSET: 0x00964500
// FUNCTION: fn_13132
int UIGuildSkillWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMMAND:
    switch (a1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_GUILDWND);
      return 0;
    case ID_OK:
      if (this->m_hoverIndex != -1) {
        CSkillInfo skill = this->SkillAt(this->m_hoverIndex);
        if (skill.level != 0) {
          this->SendMsg(nullptr, UM_USESKILL, reinterpret_cast<std::intptr_t>(&skill), 0, 0, 0);
        }
      }
      break;
    case ID_LVLUP1:
    case ID_LVLUP2:
    case ID_LVLUP3:
    case ID_LVLUP4:
    case ID_LVLUP5:
    case ID_LVLUP6:
    case ID_LVLUP7:
      if (g_session.m_guildSkillPoint != 0) {
        CSkillInfo skill = this->SkillAt(this->m_scrollTop + a1 - 239);
        if (skill.available != 0) {
          g_modeMgr.currentMode->SendMsg(MM_UPGRADE_SKILLLEVEL, skill.id, 0, 0, 0);
        }
      }
      break;
    case ID_LVLSELECTDN1:
    case ID_LVLSELECTDN2:
    case ID_LVLSELECTDN3:
    case ID_LVLSELECTDN4:
    case ID_LVLSELECTDN5:
    case ID_LVLSELECTDN6:
    case ID_LVLSELECTDN7: {
      CSkillInfo skill = this->SkillAt(this->m_scrollTop + a1 - 253);
      const int skillId = skill.id;
      if (skill.available != 0) {
        int level = g_session.UseLevel(skillId) - 1;
        if (level <= 0) {
          level = 1;
        }
        if (level > skill.level) {
          level = skill.level;
        }
        g_session.m_skillBundle.SetSkillValue(skillId, level);
        this->Invalidate();
      }
      break;
    }
    case ID_LVLSELECTUP1:
    case ID_LVLSELECTUP2:
    case ID_LVLSELECTUP3:
    case ID_LVLSELECTUP4:
    case ID_LVLSELECTUP5:
    case ID_LVLSELECTUP6:
    case ID_LVLSELECTUP7: {
      CSkillInfo skill = this->SkillAt(this->m_scrollTop + a1 - 260);
      const int skillId = skill.id;
      if (skill.available != 0) {
        int level = g_session.UseLevel(skillId) + 1;
        if (level <= 0) {
          level = 1;
        }
        if (level > skill.level) {
          level = skill.level;
        }
        g_session.m_skillBundle.SetSkillValue(skillId, level);
        this->Invalidate();
      }
      break;
    }
    }
    break;

  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scrollTop;
    int top;
    if (message == UM_SCROLLVERTPAGEUP) {
      top = previous - this->m_visibleRows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      top = this->m_visibleRows - 1 + previous;
    } else {
      top = a1 + previous;
    }
    this->m_scrollTop = top;
    if (previous != top) {
      this->UpdateScroll();
      this->UpdateSkillButtons();
      this->Invalidate();
    }
    return this->m_scrollTop - previous;
  }

  case UM_REFRESHITEM: {
    this->m_skills.erase(this->m_skills.begin(), this->m_skills.end());
    const int count = static_cast<int>(g_session.m_additionalSkills.size());
    for (int index = 0; index < count; ++index) {
      CSkillInfo skill = g_session.AdditionalSkillAt(index);
      if (skill.available != 0 && (skill.upgradable != 0 || skill.level != 0)) {
        this->m_skills.push_back(skill);
      }
    }
    this->Invalidate();
    this->UpdateScroll();
    this->UpdateSkillButtons();
    return 0;
  }

  case UM_MAKEMENU:
    this->m_menuItems.erase(this->m_menuItems.begin(), this->m_menuItems.end());
    if (g_windowMgr.menuWnd != 0) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (this->m_hoverIndex != -1) {
      CSkillInfo skill = this->SkillAt(this->m_hoverIndex);
      if (skill.available != 0) {
        this->m_menuItems.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_SEE_INFORMATION_OF_SKILL)).c_str(), MENUID_QUERYINFO));
      }
    }
    if (this->m_menuItems.size() != 0) {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
      for (std::size_t index = 0; index < this->m_menuItems.size(); ++index) {
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_menuItems[index].text.c_str()), 0, 0, 0);
      }
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_GUILDSKILLWND, 0, 0, 0);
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
      return 0;
    }
    break;

  case UM_MENU_SELECTED:
    if (this->m_hoverIndex != -1) {
      CSkillInfo skill = this->SkillAt(this->m_hoverIndex);
      if (skill.available != 0) {
        switch (this->m_menuItems[a1].value) {
        case MENUID_QUERYINFO:
          g_windowMgr.EnsureWindow(WID_SKILLDESCRIBEWND)->SendMsg(nullptr, UM_SKILLDESCRIBE, skill.id, 0, 0, 0);
          break;
        case MENUID_CHANGE_SKILL_NAME:
          g_windowMgr.EnsureWindow(WID_SKILLNAMECHANGEWND)->SendMsg(nullptr, UM_SET_SKILL_INFO, skill.id, 0, 0, 0);
          break;
        }
      }
    }
    break;

  case UM_USESKILL: {
    const CSkillInfo* skill = reinterpret_cast<const CSkillInfo*>(a1);
    if (skill->level != 0) {
      CMode* mode = g_modeMgr.currentMode;
      const int level = g_session.UseLevel(skill->id);
      mode->SendMsg(MM_USING_SKILL, a1, level, 0, 0);
    }
    break;
  }

  default:
    return UIGuildWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  return 0;
}

// OFFSET: 0x00953F60
// FUNCTION: fn_13003
UIGuildTipWnd::UIGuildTipWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x00955170
// FUNCTION: fn_51171
UIGuildTipWnd::~UIGuildTipWnd() = default;

// OFFSET: 0x00953FC0
// FUNCTION: fn_13004
UIGuildTotalInfoWnd::UIGuildTotalInfoWnd()
    : UIGuildWnd() {
}

// OFFSET: 0x009551C0
// FUNCTION: fn_51176
UIGuildTotalInfoWnd::~UIGuildTotalInfoWnd() = default;

// OFFSET: 0x00954120
// FUNCTION: fn_13006
UIListBoxAgitMenu::UIListBoxAgitMenu() : UIListBox() {
}

// OFFSET: 0x009552C0
// FUNCTION: fn_51173
UIListBoxAgitMenu::~UIListBoxAgitMenu() = default;

// OFFSET: 0x0095BF90
// FUNCTION: fn_13064
void UIGuildSkillWnd::OnCreate(int, int height) {
  this->CreateTabs();
  if (std::strcmp(g_guildInfo.masterName.c_str(), "") == 0) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  }

  g_guildInfo.skillsRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, GUILD_MENU_SKILLS, 0, 0, 0);
  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(this->geometry.width - 15, 41, SCROLLBAR_VERTICAL, this->geometry.height - 70);
  this->AddChild(this->m_scrollBar);
  this->m_columns = 1;
  this->m_visibleRows = (height - 62) / 32;

  {
    int ids[7] = {ID_LVLUP1, ID_LVLUP2, ID_LVLUP3, ID_LVLUP4, ID_LVLUP5, ID_LVLUP6, ID_LVLUP7};
    std::string normal("유저인터페이스\\basic_interface\\skill_up_a.bmp");
    std::string hover("유저인터페이스\\basic_interface\\skill_up_b.bmp");
    std::string pressed("유저인터페이스\\basic_interface\\skill_up_c.bmp");
    for (int index = 0; index < 7; ++index) {
      this->m_levelUpButtons[index] = new UIBitmapButton();
      this->m_levelUpButtons[index]->SetBitmap(normal.c_str(), BUTTON_STATE_NORMAL, 0);
      this->m_levelUpButtons[index]->SetBitmap(hover.c_str(), BUTTON_STATE_HOVER, 0);
      this->m_levelUpButtons[index]->SetBitmap(pressed.c_str(), BUTTON_STATE_PRESSED, 0);
      this->m_levelUpButtons[index]->SetSize(this->m_levelUpButtons[index]->BitmapWidth(), this->m_levelUpButtons[index]->BitmapHeight());
      this->m_levelUpButtons[index]->Move(78, index * 34 + 45);
      this->m_levelUpButtons[index]->SetId(ids[index]);
      this->AddChild(this->m_levelUpButtons[index]);
    }
  }

  {
    int ids[7] = {ID_LVLSELECTDN1, ID_LVLSELECTDN2, ID_LVLSELECTDN3, ID_LVLSELECTDN4, ID_LVLSELECTDN5, ID_LVLSELECTDN6, ID_LVLSELECTDN7};
    std::string bitmap("유저인터페이스\\basic_interface\\arw_left.bmp");
    for (int index = 0; index < 7; ++index) {
      this->m_previousButtons[index] = new UIBitmapButton();
      this->m_previousButtons[index]->SetBitmap(bitmap.c_str(), BUTTON_STATE_NORMAL, 0);
      this->m_previousButtons[index]->SetBitmap(bitmap.c_str(), BUTTON_STATE_HOVER, 0);
      this->m_previousButtons[index]->SetBitmap(bitmap.c_str(), BUTTON_STATE_PRESSED, 0);
      this->m_previousButtons[index]->SetSize(this->m_previousButtons[index]->BitmapWidth(), this->m_previousButtons[index]->BitmapHeight());
      this->m_previousButtons[index]->Move(112, index * 34 + 58);
      this->m_previousButtons[index]->SetId(ids[index]);
      this->AddChild(this->m_previousButtons[index]);
    }
  }

  {
    int ids[7] = {ID_LVLSELECTUP1, ID_LVLSELECTUP2, ID_LVLSELECTUP3, ID_LVLSELECTUP4, ID_LVLSELECTUP5, ID_LVLSELECTUP6, ID_LVLSELECTUP7};
    std::string bitmap("유저인터페이스\\basic_interface\\arw_right.bmp");
    for (int index = 0; index < 7; ++index) {
      this->m_nextButtons[index] = new UIBitmapButton();
      this->m_nextButtons[index]->SetBitmap(bitmap.c_str(), BUTTON_STATE_NORMAL, 0);
      this->m_nextButtons[index]->SetBitmap(bitmap.c_str(), BUTTON_STATE_HOVER, 0);
      this->m_nextButtons[index]->SetBitmap(bitmap.c_str(), BUTTON_STATE_PRESSED, 0);
      this->m_nextButtons[index]->SetSize(this->m_nextButtons[index]->BitmapWidth(), this->m_nextButtons[index]->BitmapHeight());
      this->m_nextButtons[index]->Move(192, index * 34 + 58);
      this->m_nextButtons[index]->SetId(ids[index]);
      this->AddChild(this->m_nextButtons[index]);
    }
  }

  {
    const std::string prefix("유저인터페이스\\");
    const char* names[2][3] = {
        {"btn_use", "btn_use_a", "btn_use_b"},
        {"btn_close", "btn_close_a", "btn_close_b"},
    };
    int ids[2] = {ID_OK, ID_CLOSE};
    int positions[2][2] = {
        {46, this->geometry.height - 24},
        {92, this->geometry.height - 24},
    };
    for (int index = 0; index < 2; ++index) {
      UIBitmapButton** button = &this->m_actionButtons[index];
      *button = new UIBitmapButton();
      (*button)->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      (*button)->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      (*button)->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      (*button)->SetSize((*button)->BitmapWidth(), (*button)->BitmapHeight());
      (*button)->Move(positions[index][0], positions[index][1]);
      (*button)->SetId(ids[index]);
      this->AddChild(*button);
    }

    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00963E10
// FUNCTION: fn_13131
int UIGuildPositionManageWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scrollTop;
    int top;
    if (message == UM_SCROLLVERTPAGEUP) {
      top = previous - this->m_visibleRows + 1;
    } else {
      top = message == UM_SCROLLVERTPAGEDOWN ? this->m_visibleRows - 1 : a1;
      top += previous;
    }
    this->m_scrollTop = top;
    if (previous != top) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scrollTop - previous;
  }

  case UM_COMMAND:
    switch (a1) {
    case ID_OK:
      if (this->m_positionMap.size() != 0) {
        CMode* gameMode = g_modeMgr.currentMode;
        g_guildInfo.pendingPositionChanges = this->m_positionMap;
        gameMode->SendMsg(MM_REQ_CHANGE_GUILD_POSITIONINFO, 0, 0, 0, 0);
        this->m_positionMap.clear();
        this->m_button->Move(-200, -200);
        UIBitmapButton* button = this->m_button;
        button->SetDisabled(1);
        button->Invalidate();
        this->m_buttonTime = timeGetTime();
        this->InvalidateChildren();
        return 0;
      }
      break;
    case ID_CHECK:
      if (this->inviteChecks[0] && this->expelChecks[0] && this->storageChecks[0]) {
        for (int index = 0; index < 11; ++index) {
          if (this->inviteChecks[index] == sender) {
            const int row = this->m_scrollTop + index;
            int found;
            GuildPositionEntry& position = this->PositionAt(row, &found);
            if (found) {
              position.canInvite = a2;
              this->m_positionMap[position.positionId] = position;
            }
          }
          if (this->expelChecks[index] == sender) {
            const int row = this->m_scrollTop + index;
            int found;
            GuildPositionEntry& position = this->PositionAt(row, &found);
            if (found) {
              position.canExpel = a2;
              this->m_positionMap[position.positionId] = position;
            }
          }
          if (this->storageChecks[index] == sender) {
            const int row = this->m_scrollTop + index;
            int found;
            GuildPositionEntry& position = this->PositionAt(row, &found);
            if (found) {
              position.canStorage = a2;
              this->m_positionMap[position.positionId] = position;
            }
          }
        }
        const POINT button = {this->geometry.width - 61, this->geometry.height - 23};
        if (g_guildInfo.isMaster && this->m_positionMap.size()) {
          this->m_button->Move(button.x, button.y);
        } else {
          this->m_button->Move(-200, -200);
        }
        this->InvalidateChildren();
        return 0;
      }
      break;
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_GUILDWND);
      return 0;
    case ID_POSNAME_EDIT:
      if (this->positionNameEdits[0]) {
        int row = a1 - 275;
        for (int index = 0; index < 11; ++index) {
          if (this->positionNameEdits[index] == sender) {
            row = index;
            break;
          }
        }

        const int positionIndex = this->m_scrollTop + row;
        int found;
        GuildPositionEntry& position = this->PositionAt(positionIndex, &found);
        if (found) {
          position.name = this->positionNameEdits[row]->Text();
          this->m_positionMap[position.positionId] = position;
        }
        const POINT button = {this->geometry.width - 61, this->geometry.height - 23};
        if (g_guildInfo.isMaster && this->m_positionMap.size()) {
          this->m_button->Move(button.x, button.y);
        } else {
          this->m_button->Move(-200, -200);
        }
        this->InvalidateChildren();
        return 0;
      }
      break;
    case ID_PAYRATE_EDIT:
      if (this->taxEdits[0]) {
        int row = a1 - 276;
        for (int index = 0; index < 11; ++index) {
          if (this->taxEdits[index] == sender) {
            row = index;
            break;
          }
        }

        const int positionIndex = this->m_scrollTop + row;
        int found;
        GuildPositionEntry& position = this->PositionAt(positionIndex, &found);
        if (found) {
          position.tax = std::atoi(this->taxEdits[row]->Text());
          if (position.tax < 0 || position.tax > 50) {
            g_windowMgr.SendNotice(
              UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString(LookupMessage(MSI_CANNOT_OFFER_GUILD_EXP_MAX_RATE), 50, 0).c_str()),
              0xFF, 0, 0, 0
            );
            position.tax = position.tax < 0 ? 0 : (position.tax > 50 ? 50 : position.tax);
          }
          this->m_positionMap[position.positionId] = position;
        }
        const POINT button = {this->geometry.width - 61, this->geometry.height - 23};
        if (g_guildInfo.isMaster && this->m_positionMap.size()) {
          this->m_button->Move(button.x, button.y);
        } else {
          this->m_button->Move(-200, -200);
        }
        this->InvalidateChildren();
        return 0;
      }
      break;
    }
    break;

  case UM_REFRESH:
    this->m_positions = g_guildInfo.positions;
    this->InvalidateChildren();
    if (g_guildInfo.isMaster && this->m_positionMap.size()) {
      this->m_button->Move(this->geometry.width - 61, this->geometry.height - 23);
    } else {
      this->m_button->Move(-200, -200);
    }
    this->UpdateScroll();
    break;

  default:
    return UIGuildWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }
  return 0;
}

struct GuildMemberOnlineOrder {
  // INLINED
  bool operator()(const GuildInfo::Member& left, const GuildInfo::Member& right) const {
    return left.online > right.online;
  }
};

// OFFSET: 0x0095E320
// FUNCTION: fn_13074
void UIGuildMemberManageWnd::Paint() {
  UIGuildWnd::Paint();
  for (int row = 0; row < 6; ++row) {
    this->m_rowTexts[1][row]->Move(-200, -200);
    this->m_rowTexts[2][row]->Move(-200, -200);
    this->m_rowTexts[3][row]->Move(-200, -200);
    this->m_rowTexts[0][row]->Move(-200, -200);
    if (this->m_rowButtons[row]) {
      this->m_rowButtons[row]->Move(-200, -200);
    }
  }

  if (g_session.m_guildMemberListSort) {
    this->m_members.sort(GuildMemberOnlineOrder());
  }

  const int spacing = this->m_rowSpacing * 6;
  {
    unsigned red, green, blue;
    g_skinInfo.PaletteChannels(14, 6, red, green, blue);
    this->DrawRectOutline(5, 46, 377, this->m_rowSpacing / 2 + 237, RGB(red, green, blue));
    this->FillRegion(5, 66, 377, 1, RGB(red, green, blue));
    const int rows = 6 - spacing / 36;
    for (int row = 1; row <= rows; ++row) {
      this->FillRegion(5, (this->m_rowSpacing + 36) * row + 66, 377, 1, RGB(red, green, blue));
    }

    if (this->m_sortColumn == 0) {
      this->FillRegion(6, 47, g_guildMemberColumnWidths[0], 19, 0xEBD8CE);
    }

    int x = 0;
    for (int column = 1; column < 6; ++column) {
      x += g_guildMemberColumnWidths[column - 1] + 1;
      this->FillRegion(x + 5, 46, 1, this->m_rowSpacing / 2 + 237, RGB(red, green, blue));
      if (column == this->m_sortColumn) {
        this->FillRegion(x + 6, 47, g_guildMemberColumnWidths[this->m_sortColumn], 19, 0xEBD8CE);
      }
    }
  }

  int textX = 10;
  const char* headers[6];
  headers[0] = LookupMessage(MSI_NAME);
  headers[1] = LookupMessage(MSI_POSITION);
  headers[2] = LookupMessage(MSI_JOB);
  headers[3] = LookupMessage(MSI_LEVEL);
  headers[4] = LookupMessage(MSI_CONTRIBUTION);
  headers[5] = LookupMessage(MSI_EXP_CONTIRIBUTION);
  for (int column = 0; column < 6; ++column) {
    const char* header = headers[column];
    this->DrawTextAt(textX, 51, header, 0, 0, 12, 0, 0, 0);
    if (column == this->m_sortColumn) {
      const int arrowX = this->TextWidth(header, 0, 0, 12, 0, 0) + textX;
      if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
        this->DrawBitmap(arrowX, 53, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\guild\\guild_arrow_up.bmp"))), 1);
      } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
        this->DrawBitmap(arrowX, 53, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\guild\\guild_arrow_down.bmp"))), 1);
      }
    }
    textX += g_guildMemberColumnWidths[column] + 1;
  }

  int index = 0;
  int row = 0;
  for (auto member = this->m_members.begin(); member != this->m_members.end(); ++member) {
    if (this->DrawMember(*member, index, row)) {
      ++index;
      ++row;
    }
  }
}

// OFFSET: 0x009654B0
// FUNCTION: fn_49014
void UIGuildMemberManageWnd::ReverseSortOrder() {
  if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
    this->m_sortOrders[this->m_sortColumn] = GuildSortOrder::Descending;
  } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
    this->m_sortOrders[this->m_sortColumn] = GuildSortOrder::Ascending;
  }
  this->SortMembers(GUILD_MEMBER_COLUMN_POSITION);
  g_guildInfo.ClearMembers();
  for (auto it = this->m_members.begin(); it != this->m_members.end(); ++it) {
    const GuildInfo::Member member = *it;
    g_guildInfo.AddMember(member);
  }
}

// OFFSET: 0x00962380
// FUNCTION: fn_13129
int UIGuildMemberManageWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_COMBOBOX_SELECTED: {
    int index = 0;
    for (auto member = this->m_members.begin(); member != this->m_members.end(); ++member, ++index) {
      if (this->m_hoverRow == index) {
        const int valid = a1 != 0 && member->positionId != 0;
        if (member->positionId != a1 && valid) {
          member->positionId = a1;
          member->positionName = g_guildInfo.m_positions[member->positionId];
          this->membersByCharacterId[member->characterId].accountId = member->accountId;
          this->membersByCharacterId[member->characterId].characterId = member->characterId;
          this->membersByCharacterId[member->characterId].positionId = member->positionId;
        }
        break;
      }
    }
    const POINT button = {this->geometry.width - 61, this->geometry.height - 23};
    if (g_guildInfo.isMaster && !this->membersByCharacterId.empty()) {
      this->m_button->Move(button.x, button.y);
    } else {
      this->m_button->Move(-200, -200);
    }
    this->Invalidate();
    break;
  }
  case UM_COMMAND:
    switch (a1) {
    case ID_OK:
      if (!this->membersByCharacterId.empty()) {
        CMode* mode = g_modeMgr.currentMode;
        g_guildInfo.pendingMemberPositions = this->membersByCharacterId;
        mode->SendMsg(MM_REQ_CHANGE_MEMBERPOS, 0, 0, 0, 0);
        this->membersByCharacterId.clear();
        UIButton* button = this->m_button;
        button->SetDisabled(1);
        button->Invalidate();
        this->m_buttonTime = timeGetTime();
        break;
      }
      break;
    case ID_OPEN_MEMBER_POS_COMBO:
      if (this->m_rowButtons[0]) {
        int row = 0;
        int index;
        for (index = 0; index < 6; ++index) {
          if (this->m_rowButtons[index] == sender) {
            row = index;
            break;
          }
        }
        this->m_hoverRow = this->selectedMemberRow = this->m_scrollTop + row;
        this->Invalidate();
        if (g_windowMgr.comboBoxWnd != nullptr) {
          g_windowMgr.CloseWindow(WID_COMBOBOXWND);
        }
        UIWindow* menu = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
        index = 0;
        const int count = static_cast<int>(g_guildInfo.m_positions.size());
        for (; index < count; ++index) {
          char text[64];
          std::sprintf(text, "%s", g_guildInfo.m_positions[index].c_str());
          menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
        }
        const int height = index * 16;
        menu->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
        menu->Resize(150, height > 80 ? 80 : height);
        menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_GUILDMEMBERMANAGEWND, 0, 0, 0);
        int x = 88;
        int y = (this->m_rowSpacing + 36) * row + this->m_rowSpacing + 101;
        this->ToScreen(x, y);
        menu->Move(x + 1, y + 1);
        break;
      }
      break;
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_GUILDWND);
      break;
    case ID_CHECK:
      g_session.m_guildMemberListSort = !g_session.m_guildMemberListSort;
      this->Invalidate();
      break;
    }
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scrollTop;
    int top;
    if (message == UM_SCROLLVERTPAGEUP) {
      top = previous - this->m_visibleRows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      top = this->m_visibleRows - 1 + previous;
    } else {
      top = this->m_scrollTop + a1;
    }
    this->m_scrollTop = top;
    if (previous != top) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scrollTop - previous;
  }
  case UM_MAKEMENU:
    this->memberMenuEntries.clear();
    if (g_windowMgr.menuWnd != 0) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (this->m_hoverRow != -1) {
      GuildInfo::Member member;
      if (this->GetMember(this->m_hoverRow, member) == true) {
        if (member.characterId == g_session.m_gid) {
          if (g_guildInfo.masterCharacterId != 0) {
            if (member.characterId != g_guildInfo.masterCharacterId) {
              this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_LEAVE_GUILD), MENUID_LEAVE_GUILD));
            }
          } else if (!(member.name == g_guildInfo.masterName)) {
            this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_LEAVE_GUILD), MENUID_LEAVE_GUILD));
          }
        } else {
          if (g_guildInfo.masterCharacterId != 0) {
            if (g_guildInfo.masterCharacterId == g_session.m_gid) {
              this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_EXPEL_GUILD), MENUID_REMOVE_GUILE_MEMBER));
              this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_CHANGE_GUILD_MASTER), MENUID_CHANGE_GUILD_MASTER));
            } else if (g_guildInfo.canExpel != 0 && member.characterId != g_guildInfo.masterCharacterId) {
              this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_EXPEL_GUILD), MENUID_REMOVE_GUILE_MEMBER));
            }
          } else if (g_guildInfo.masterName == g_session.DecodePlayerName()) {
            this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_EXPEL_GUILD), MENUID_REMOVE_GUILE_MEMBER));
            this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_CHANGE_GUILD_MASTER), MENUID_CHANGE_GUILD_MASTER));
          } else if (g_guildInfo.canExpel != 0 && !(member.name == g_guildInfo.masterName)) {
            this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_EXPEL_GUILD), MENUID_REMOVE_GUILE_MEMBER));
          }

          if (member.online == 1) {
            const bool invite = g_session.partyLeader != 0 &&
                                g_session.PartyByName(member.name.c_str()).valid == 0;
            if (invite) {
              this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_REQ_JOIN_PARTY3), MENUID_INVITE_IN_PARTY));
            }
            this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_DIRECT_CHAT), MENUID_MAKE_WHISPER_WINDOW));
          }
          this->memberMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_SEND_RODEX), MENUID_WRITE_RODEX));
        }
      }
    }
    if (this->memberMenuEntries.size() != 0) {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
      for (std::size_t index = 0; index < this->memberMenuEntries.size(); ++index) {
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->memberMenuEntries[index].text.c_str()), 0, 0, 0);
      }
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_GUILDMEMBERMANAGEWND, 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);

      int x = std::max(1, g_mouse.x + 1);
      x = std::min(g_renderer->viewport.width - menu->geometry.width, x);
      int y = std::max(1, g_mouse.y + 1);
      y = std::min(g_renderer->viewport.height - menu->geometry.height, y);
      menu->Move(x, y);
      break;
    }
    break;
  case UM_MENU_SELECTED: {
    GuildInfo::Member member;
    if (this->GetMember(this->m_hoverRow, member) && member.name.find(g_guildNamelessTag, 0) != std::string::npos) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CALLING_USERNAME)), 0xFF, 0, 0, 0);
      break;
    }
    if (!g_playerNameDictionary->Contains(member.characterId)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CALLING_USERNAME)), 0xFF, 0, 0, 0);
      break;
    }
    switch (this->memberMenuEntries[a1].value) {
    case MENUID_REMOVE_GUILE_MEMBER: {
      GuildInfo::Member target;
      if (this->GetMember(this->m_hoverRow, target)) {
        struct {
          std::uint32_t guildId;
          int accountId;
          std::uint32_t characterId;
        } request = {g_guildInfo.m_guildId, target.accountId, target.characterId};
        g_windowMgr.EnsureWindow(WID_GUILDBANREASONDESCWND)->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&request), 0, 0, 0);
      }
      break;
    }
    case MENUID_LEAVE_GUILD: {
      GuildInfo::Member target;
      if (this->GetMember(this->m_hoverRow, target) && target.accountId == static_cast<int>(g_session.m_aid)) {
        g_session.m_guildTargetCharacter = static_cast<float>(target.characterId);
        g_windowMgr.EnsureWindow(WID_GUILDLEAVEREASONDESCWND);
      }
      break;
    }
    case MENUID_VIEW_GUILD_MEMBER_INFO: {
      GuildInfo::Member target;
      if (this->GetMember(this->m_hoverRow, target)) {
        g_modeMgr.currentMode->SendMsg(MM_REQ_OPEN_MEMBER_INFO, target.accountId, 0, 0, 0);
      }
      break;
    }
    case MENUID_INVITE_IN_PARTY: {
      GuildInfo::Member target;
      if (this->GetMember(this->m_hoverRow, target)) {
        g_modeMgr.currentMode->SendMsg(MM_REQ_JOIN_GROUP, reinterpret_cast<int>(target.name.c_str()), 0, 0, 0);
      }
      break;
    }
    case MENUID_MAKE_WHISPER_WINDOW: {
      GuildInfo::Member target;
      if (this->GetMember(this->m_hoverRow, target) == true) {
        const char* relation = nullptr;
        if (g_windowMgr.IsFriend(target.name.c_str()) == true) {
          relation = LookupMessage(MSI_FRIEND);
        } else if (g_session.IsGuildMemberCharacter(target.characterId) == 1) {
          relation = "GuildMember";
        }
        g_windowMgr.SendNotice(UIM_MAKE_WHISPER_WINDOW, reinterpret_cast<std::intptr_t>(target.name.c_str()), reinterpret_cast<std::intptr_t>(relation),
                               reinterpret_cast<std::intptr_t>(g_session.ShortcutFilename(target.characterId).c_str()), 0, 0);
      }
      break;
    }
    case MENUID_WRITE_RODEX: {
      GuildInfo::Member target;
      if (this->GetMember(this->m_hoverRow, target) == true) {
        g_modeMgr.GetGameMode()->SendMsg(MM_OPEN_WRITE_RODEX, reinterpret_cast<int>(target.name.c_str()), 0, 0, 0);
      }
      break;
    }
    case MENUID_CHANGE_GUILD_MASTER: {
      GuildInfo::Member target;
      if (this->GetMember(this->m_hoverRow, target) == true) {
        const std::string text = FormatOwnedString(LookupMessage(MSI_CONFIRM_CHANGING_GUILD_MASTER), target.name.c_str(), target.name.c_str());
        if (g_windowMgr.Confirm(text.c_str(), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) != ID_NO) {
          target.positionId = 0;
          target.positionName = g_guildInfo.m_positions[target.positionId];
          this->membersByCharacterId[target.characterId].accountId = target.accountId;
          this->membersByCharacterId[target.characterId].characterId = target.characterId;
          this->membersByCharacterId[target.characterId].positionId = target.positionId;
          g_guildInfo.pendingMemberPositions.clear();
          g_guildInfo.pendingMemberPositions = this->membersByCharacterId;
          g_modeMgr.GetGameMode()->SendMsg(MM_REQ_CHANGE_MEMBERPOS, 0, 0, 0, 0);
        }
      }
      break;
    }
    }
    break;
  }
  case UM_REFRESH: {
    this->membersByCharacterId.clear();
    this->m_members = g_guildInfo.m_members;
    this->InvalidateChildren();
    const POINT button = {this->geometry.width - 61, this->geometry.height - 23};
    if (g_guildInfo.isMaster && !this->membersByCharacterId.empty()) {
      this->m_button->Move(button.x, button.y);
    } else {
      this->m_button->Move(-200, -200);
    }
    this->UpdateScroll();
    break;
  }
  case UM_SET_DISABLE: {
    this->m_members = g_guildInfo.m_members;
    const bool enabled = g_guildInfo.isMaster != 0;
    for (int index = 0; index < 6; ++index) {
      if (this->m_rowButtons[index]) {
        this->m_rowButtons[index]->Enable(enabled);
      } else {
        const std::string prefix("유저인터페이스\\basic_interface\\");
        this->m_rowButtons[index] = new UIBitmapButton();
        this->m_rowButtons[index]->SetBitmap((prefix + "txtbox_btn_a" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
        this->m_rowButtons[index]->SetBitmap((prefix + "txtbox_btn_b" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
        this->m_rowButtons[index]->SetBitmap((prefix + "txtbox_btn_c" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
        this->m_rowButtons[index]->SetSize(this->m_rowButtons[index]->BitmapWidth(), this->m_rowButtons[index]->BitmapHeight());
        this->m_rowButtons[index]->Move(142, (this->m_rowSpacing + 36) * index + this->m_rowSpacing + 82);
        this->m_rowButtons[index]->SetId(ID_OPEN_MEMBER_POS_COMBO);
        this->AddChild(this->m_rowButtons[index]);
      }
    }
    if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Ascending) {
      this->m_sortOrders[this->m_sortColumn] = GuildSortOrder::Descending;
    } else if (this->m_sortOrders[this->m_sortColumn] == GuildSortOrder::Descending) {
      this->m_sortOrders[this->m_sortColumn] = GuildSortOrder::Ascending;
    }
    this->SortMembers(GUILD_MEMBER_COLUMN_POSITION);
    g_guildInfo.ClearMembers();
    for (auto it = this->m_members.begin(); it != this->m_members.end(); ++it) {
      const GuildInfo::Member member = *it;
      g_guildInfo.AddMember(member);
    }
    break;
  }
  default:
    return UIGuildWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  return 0;
}

// INLINED
static void ClearCheck(UICheckBox* check) {
  check->geometry.state = 0;
  check->Invalidate();
}

// OFFSET: 0x0095B380
// FUNCTION: fn_13063
void UIGuildPositionManageWnd::OnCreate(int, int) {
  this->CreateTabs();
  this->m_positions = g_guildInfo.positions;
  if (std::strcmp(g_guildInfo.masterName.c_str(), "") == 0) {
    g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, 0, 0, 0, 0);
  }

  g_guildInfo.positionsRequested = 1;
  g_modeMgr.currentMode->SendMsg(MM_REQ_GUILD_MENU, GUILD_MENU_POSITIONS, 0, 0, 0);
  this->m_scrollTop = 0;
  this->m_hoverIndex = 0;
  this->m_columns = 1;
  this->m_visibleRows = 11;
  this->m_scrollable = 0;
  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(this->geometry.width - 15, 41, SCROLLBAR_VERTICAL, this->geometry.height - 70);
  this->AddChild(this->m_scrollBar);

  if (g_guildInfo.isMaster) {
    for (int row = 0; row < 11; ++row) {
      this->inviteChecks[row] = new UICheckBox();
      this->inviteChecks[row]->SetSize(12, 12);
      this->inviteChecks[row]->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", "");
      this->inviteChecks[row]->Move(this->geometry.width - 148, row * g_guildPositionRowHeight + 66);
      ClearCheck(this->inviteChecks[row]);
      this->AddChild(this->inviteChecks[row]);
    }

    for (int row = 0; row < 11; ++row) {
      this->expelChecks[row] = new UICheckBox();
      this->expelChecks[row]->SetSize(12, 12);
      this->expelChecks[row]->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", "");
      this->expelChecks[row]->Move(this->geometry.width - 48, row * g_guildPositionRowHeight + 66);
      ClearCheck(this->expelChecks[row]);
      this->AddChild(this->expelChecks[row]);
    }

    for (int row = 0; row < 11; ++row) {
      this->storageChecks[row] = new UICheckBox();
      this->storageChecks[row]->SetSize(12, 12);
      this->storageChecks[row]->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", "");
      this->storageChecks[row]->Move(this->geometry.width - 124, row * g_guildPositionRowHeight + 66);
      ClearCheck(this->storageChecks[row]);
      this->AddChild(this->storageChecks[row]);
    }
  }

  if (g_guildInfo.isMaster) {
    for (int row = 0; row < 11; ++row) {
      this->positionNameEdits[row] = new UIEditCtrlVarId();
      this->positionNameEdits[row]->SetSize(g_guildPositionColumnWidths[1] - 4, 16);
      this->positionNameEdits[row]->Move(g_guildPositionColumnWidths[0] + 9, row * g_guildPositionRowHeight + 66);
      this->positionNameEdits[row]->maximum = 30;
      this->positionNameEdits[row]->Background(242, 242, 242);
      this->positionNameEdits[row]->SetId(ID_POSNAME_EDIT);
      this->AddChild(this->positionNameEdits[row]);
    }

    for (int row = 0; row < 11; ++row) {
      this->taxEdits[row] = new UIEditCtrlVarId();
      this->taxEdits[row]->SetSize(g_guildPositionColumnWidths[4] / 2 - 4, 16);
      this->taxEdits[row]->Move(
        g_guildPositionColumnWidths[1] + 12 + g_guildPositionColumnWidths[0] + g_guildPositionColumnWidths[2] + g_guildPositionColumnWidths[3],
        row * g_guildPositionRowHeight + 66
      );
      this->taxEdits[row]->maximum = 2;
      this->taxEdits[row]->Background(242, 242, 242);
      this->taxEdits[row]->SetId(ID_PAYRATE_EDIT);
      this->AddChild(this->taxEdits[row]);
    }
  } else {
    for (int row = 0; row < 11; ++row) {
      this->positionNameLabels[row] = new UIStaticText();
      this->positionNameLabels[row]->SetSize(g_guildPositionColumnWidths[1] - 4, 15);
      this->positionNameLabels[row]->SetTextFitted("");
      this->positionNameLabels[row]->Move(g_guildPositionColumnWidths[0] + 9, row * g_guildPositionRowHeight + 66);
      this->AddChild(this->positionNameLabels[row]);
    }

    for (int row = 0; row < 11; ++row) {
      this->taxLabels[row] = new UIStaticText();
      this->taxLabels[row]->SetSize(g_guildPositionColumnWidths[4] / 2 - 4, 15);
      this->taxLabels[row]->SetTextFitted("");
      this->taxLabels[row]->Move(
        g_guildPositionColumnWidths[1] + 12 + g_guildPositionColumnWidths[0] + g_guildPositionColumnWidths[2] + g_guildPositionColumnWidths[3],
        row * g_guildPositionRowHeight + 66
      );
      this->AddChild(this->taxLabels[row]);
    }
  }

  {
    const std::string prefix("유저인터페이스\\");
    int x = this->geometry.width - 61;
    int y = this->geometry.height - 23;
    this->m_button = new UIBitmapButton();
    this->m_button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_button->SetBitmap((prefix + "btn_ok_dis" + ".bmp").c_str(), BUTTON_STATE_DISABLED, 0);
    this->m_button->SetSize(this->m_button->BitmapWidth(), this->m_button->BitmapHeight());
    if (g_guildInfo.isMaster && !this->m_positionMap.empty()) {
      this->m_button->Move(x, y);
    } else {
      this->m_button->Move(-200, -200);
    }
    this->m_button->SetId(ID_OK);
    this->AddChild(this->m_button);
    this->m_message0 = ID_OK;
  }

  this->UpdateScroll();
}

// OFFSET: 0x00960F90
// FUNCTION: fn_48378
void UIGuildInfoManageWnd::CompressEmblem(const char* name) {
  this->ReleaseEmblemData();

  char path[128];
  std::sprintf(path, "..\\emblem\\%s", name);
  CFile file;
  if (!file.Open(path, 0, true, false)) {
    return;
  }

  CBitmapRes bitmap;
  const std::uint32_t size = file.GetSize();
  if (!bitmap.Decode(name, file.GetData(), size, false)) {
    return;
  }
  if (bitmap.image.width != 24 || bitmap.image.height != 24) {
    return;
  }
  this->m_emblemSize = compressBound(size);
  this->m_emblemData = new unsigned char[this->m_emblemSize];
  compress(this->m_emblemData, &this->m_emblemSize, static_cast<const Bytef*>(file.GetData()), size);
}

// OFFSET: 0x009611B0
// FUNCTION: fn_45692
void UIGuildInfoManageWnd::RefreshEmblemFiles() {
  this->emblemFiles.clear();
  char directory[256];
  std::sprintf(directory, "%s\\emblem\\", g_applicationDirectory);
  EnumerateFileNames(this->emblemFiles, directory, "*.bmp");
  EnumerateFileNames(this->emblemFiles, directory, "*.gif");
}

// OFFSET: 0x00961880
// FUNCTION: fn_13127
int UIGuildInfoManageWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a1, std::intptr_t a2, std::intptr_t a3, std::intptr_t a4) {
  switch (message) {
  case UM_MENU_SELECTED: {
    CGameMode* gameMode = g_modeMgr.GetGameMode();
    if (this->emblemMenuEntries[a1].value != 27) {
      break;
    }

    if (this->m_allyRow != -1) {
      int row = 0;
      for (std::list<GuildInfo::RelatedGuild>::iterator it = g_guildInfo.relatedGuilds.begin(); it != g_guildInfo.relatedGuilds.end(); ++it) {
        if (row >= 3) {
          break;
        }
        if (it->relation == 0) {
          if (row == this->m_allyRow) {
            if (it->guildId == 0) {
              break;
            }
            gameMode->SendMsg(MM_REQ_DELETE_RELATED_GUILD, it->guildId, 0, 0, 0);
            return 0;
          }
          ++row;
        }
      }
    } else if (this->m_hostileRow != -1) {
      int row = 0;
      for (std::list<GuildInfo::RelatedGuild>::iterator it = g_guildInfo.relatedGuilds.begin(); it != g_guildInfo.relatedGuilds.end(); ++it) {
        if (row >= 3) {
          break;
        }
        if (it->relation == 1) {
          if (row == this->m_hostileRow) {
            if (it->guildId == 0) {
              break;
            }
            gameMode->SendMsg(MM_REQ_DELETE_RELATED_GUILD, it->guildId, 1, 0, 0);
            return 0;
          }
          ++row;
        }
      }
    }
    break;
  }
  case UM_MAKEMENU:
    this->emblemMenuEntries.erase(this->emblemMenuEntries.begin(), this->emblemMenuEntries.end());
    if (g_windowMgr.menuWnd != 0) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (g_guildInfo.isMaster != 0) {
      this->emblemMenuEntries.push_back(MiniPartyInfoEntry(LookupMessage(MSI_DELETE), 27));
    }
    if (this->emblemMenuEntries.size() != 0) {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
      for (std::size_t index = 0; index < this->emblemMenuEntries.size(); ++index) {
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->emblemMenuEntries[index].text.c_str()), 0, 0, 0);
      }
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_GUILDINFOMANAGEWND, 0, 0, 0);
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
      break;
    }
    break;
  case UM_COMMAND:
    switch (a1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_GUILDWND);
      break;
    case ID_CHANGE_GUILE_EMBLEM: {
      if (g_windowMgr.comboBoxWnd != 0) {
        g_windowMgr.CloseWindow(WID_COMBOBOXWND);
      }
      this->RefreshEmblemFiles();
      const int count = static_cast<int>(this->emblemFiles.size());
      if (count == 0) {
        g_windowMgr.Confirm(LookupMessage(MSI_EMBLEM_CHANGE), MESSAGE_BOX_OK, true, false, 0, "Caution", 280, 120, 0);
        break;
      }

      UIWindow* menu = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
      for (std::list<std::string>::iterator it = this->emblemFiles.begin(); it != this->emblemFiles.end(); ++it) {
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(it->c_str()), 0, 0, 0);
      }
      const int height = count * 16;
      menu->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
      menu->Resize(160, height < 160 ? height : 160);
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_GUILDINFOMANAGEWND, 0, 0, 0);
      int x = this->geometry.width - 163;
      int y = 86;
      this->ToScreen(x, y);
      menu->Move(x + 1, y + 1);
      break;
    }
    case ID_DISBAND_GUILD:
      g_windowMgr.Confirm(LookupMessage(MSI_GUILD_STORAGE_WARNING), MESSAGE_BOX_OK, false, false, 0, "메시지", 280, 120, 0);
      g_windowMgr.EnsureWindow(WID_CREATEGUILDWND_MODE_1);
      break;
    }
    break;
  case UM_SETSTATE:
    break;
  case UM_COMBOBOX_SELECTED: {
    if (this->emblemFiles.size() == 0) {
      break;
    }

    std::string name;
    int index = 0;
    for (std::list<std::string>::iterator it = this->emblemFiles.begin(); it != this->emblemFiles.end(); ++it) {
      if (a1 == index) {
        name = it->c_str();
        break;
      }
      ++index;
    }

    if (name.size() != 0) {
      std::string path = FormatOwnedString("..\\..\\emblem\\%s", name.c_str());
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path.c_str())));
      if (!bitmap) {
        g_windowMgr.Confirm(LookupMessage(MSI_EMBLEM_REGIST_FAILED_INCORRECT_SIZE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }

      if (bitmap->image.width == 24 && bitmap->image.height == 24) {
        CFile file;
        if (file.Open(FormatOwnedString("..\\emblem\\%s", name.c_str()).c_str(), 0, true, false) == true) {
          if (g_guildMgr->m_maxEmblemSize < file.GetSize()) {
            g_windowMgr.Confirm(LookupMessage(MSI_EMBLEM_REGIST_FAILED_INCORRECT_SIZE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
            break;
          }
          std::string uploadPath = FormatOwnedString("emblem\\%s", name.c_str());
          CEmblemDataMgr* emblemManager = g_emblemDataMgr;
          const int guildId = this->m_guildId;
          if (!emblemManager->Upload(guildId, uploadPath)) {
            g_windowMgr.Confirm(LookupMessage(MSI_EMBLEM_UPLOAD_FAILED_BUSY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          }
        }
      } else {
        g_windowMgr.Confirm(LookupMessage(MSI_EMBLEM_REGIST_FAILED_INCORRECT_SIZE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
    }
    break;
  }
  case UM_REFRESH:
    this->m_guildId = g_guildInfo.m_guildId;
    if (g_guildInfo.isMaster != 0) {
      this->m_editButton->Move(this->geometry.width - this->m_editButton->geometry.width - 8, 69);
      this->m_disbandButton->Move(
        this->geometry.width - this->m_disbandButton->geometry.width - 15, this->geometry.height - this->m_disbandButton->geometry.height - 5
      );
    } else {
      this->m_editButton->Move(-200, -200);
      this->m_disbandButton->Move(-200, -200);
    }
    this->RefreshAgitList();
    this->InvalidateChildren();
    break;
  case UM_SHOW_AGIT_MENU:
    if (this->m_agitMenu) {
      this->m_agitMenu->Move(a1, a2);
      this->m_agitMenu->Show(WINDOW_VISIBLE);
      this->m_agitMenu->m_agitIndex = this->m_agitList->selected;
      this->Invalidate();
      break;
    }
    break;
  case UM_HIDE_AGIT_MENU:
    this->HideAgitMenu();
    break;
  default:
    return UIGuildWnd::SendMsg(sender, message, a1, a2, a3, a4);
  }

  return 0;
}
