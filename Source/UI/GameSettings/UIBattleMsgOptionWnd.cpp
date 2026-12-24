#include "UI/Window/UIWindowMgr.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/GameSettings/UIBattleMsgOptionWnd.h"

#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Window/WindowManagerWindows.h"

#include "Resource/MSGSTRINGID.h"
#include <cstring>
#include <windows.h>

// OFFSET: 0x009335E0
// FUNCTION: fn_12726
void UIBattleMsgOptionWnd::OnWheel(int delta) {
  if (this->m_scrollable != 0) {
    int step = this->m_visibleRows - 1;
    if (step > 3) {
      step = 3;
    }
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00910C40
// FUNCTION: fn_12510
UIBattleMsgOptionWnd::UIBattleMsgOptionWnd() : UIFrameWnd(0) {
  this->hoveredOption = -1;
  this->messages.push_back(LookupMessage(MSI_ST_CHAT));

  this->chatWindowIndex = -1;
  this->useMainChatOptions = 1;
  this->allChecked = 0;

  this->messages.push_back(LookupMessage(MSI_VIEW_CHAT_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_WHISPER_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_PARTY_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_GUILD_MSG));
  this->messages.push_back(LookupMessage(MSI_ALLY_CHAT_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_GET_ITEM_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_EQUIP_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_CHANGE_STATUS_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_GET_ITEM_PARTY_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_CHANGE_STATUS_PARTY_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_FAIL_SKILL_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_PARTY_SETUP_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_DAMAGED_EQUIP_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_SIEGE_INFO_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_SEEK_PARTY));
  this->messages.push_back(LookupMessage(MSI_VIEW_COMBAT_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_PARTY_COMBAT_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_GETTING_EXP_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_QUEST_INFO_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_BATTLEFIELD_INFO_MSG));
  this->messages.push_back(LookupMessage(MSI_VIEW_CLAN_MSG));
  this->messages.push_back(LookupMessage(MSI_BLOCK_CALL_NOTIFY));
  this->messages.push_back(LookupMessage(MSI_GUILD_EXP_TRIBUTE));
  this->messages.push_back(LookupMessage(MSI_VIEW_CHANGE_EQUIPMENT_PROPERTIES_MSG));

  this->text = LookupMessage(MSI_BATTLE_CHAT_WND_OPTION);
}

// OFFSET: 0x0091EC40
// FUNCTION: fn_12636
void UIBattleMsgOptionWnd::OnCreate(int, int height) {
  this->m_scrollBar = new UIScrollBar();
  this->m_scrollBar->Configure(this->geometry.width - 15, 14, SCROLLBAR_VERTICAL, this->geometry.height - 38);
  this->AddChild(this->m_scrollBar);
  this->AddBaseButton();
  this->AddCloseButton("ESC", 0);
  this->m_allCheckBox = new UICheckBox();
  this->m_allCheckBox->SetSize(70, 12);
  this->m_allCheckBox->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", " all on");
  this->m_allCheckBox->Move(20, this->geometry.height - 16);
  this->m_allCheckBox->SetChecked(this->allChecked);
  this->AddChild(this->m_allCheckBox);
  this->m_visibleRows = (height - 38) / 20;
  this->UpdateScrollBar();
}

// OFFSET: 0x0091BA20
// FUNCTION: fn_12606
int UIBattleMsgOptionWnd::RowAt(int x, int y) {
  if (x >= 0 && y >= 17 && y < this->m_visibleRows * 20 + 17) {
    const int column = x / this->geometry.width;
    const int target = (y - 17) / 20;
    int row = 0;
    int index = 0;
    for (std::vector<const char*>::iterator it = this->messages.begin(); it != this->messages.end(); ++it, ++index) {
      if (std::strcmp(LookupMessage(MSI_VIEW_SEEK_PARTY), *it) != 0 && index >= this->scrollPosition) {
        if (row == target + column) {
          return index;
        }
        ++row;
      }
    }
  }

  return -1;
}

// OFFSET: 0x009305F0
// FUNCTION: fn_12685
void UIBattleMsgOptionWnd::OnLBtnDblClk(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x00930A80
// FUNCTION: fn_12692
void UIBattleMsgOptionWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  const int previous = this->hoveredOption;
  this->hoveredOption = this->RowAt(x, y);
  if (previous != this->hoveredOption) {
    this->Invalidate();
  }

  if (this->hoveredOption != -1) {
    this->optionStates[this->hoveredOption] = this->optionStates[this->hoveredOption] == 0;
    const int& window = this->chatWindowIndex;
    const bool state = this->optionStates[this->hoveredOption];
    if (this->useMainChatOptions) {
      g_session.m_noSubChatWnds[window].options[this->hoveredOption] = state;
    } else {
      g_session.m_subChatWnds[window].options[this->hoveredOption] = state;
    }
    this->allChecked = 1;
    for (int i = 0; i < 25; ++i) {
      if (this->optionStates[i] == 0) {
        this->allChecked = 0;
        break;
      }
    }
    UICheckBox* checkBox = this->m_allCheckBox;
    checkBox->geometry.state = this->allChecked;
    checkBox->Invalidate();
    this->Invalidate();
  }
}

// OFFSET: 0x009317A0
// FUNCTION: fn_12707
void UIBattleMsgOptionWnd::OnMouseHover(int x, int y) {
  const int previous = this->hoveredOption;
  this->hoveredOption = this->RowAt(x, y);
  if (previous != this->hoveredOption) {
    this->Invalidate();
  }
}

// OFFSET: 0x00933680
// FUNCTION: fn_12728
void UIBattleMsgOptionWnd::UpdateScrollBar() {
  if (!this->m_scrollBar) {
    return;
  }

  const int visible = this->m_visibleRows;
  const int total = static_cast<int>(this->messages.size()) + (this->messages.empty() ? -1 : 0);
  const int range = total - visible < 0 ? 0 : total - visible;
  this->m_scrollable = range != 0;
  if (range != 0) {
    this->m_scrollBar->SetRange(range, visible, total);
    if (this->scrollPosition < 0) {
      this->scrollPosition = 0;
    }
    if (this->scrollPosition > total - this->m_visibleRows) {
      this->scrollPosition = total - this->m_visibleRows;
    }
    this->m_scrollBar->SetPosition(this->scrollPosition);
  } else {
    this->scrollPosition = 0;
    this->m_scrollBar->SetRange(0, visible, total);
  }
  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x0092B9C0
// FUNCTION: fn_12659
void UIBattleMsgOptionWnd::Paint() {

  const int titleHeight = this->DrawTitleBar(true, this->text.c_str(), 0);
  this->DrawPanelBackground(titleHeight, 0, "");

  const int leftHeight = this->geometry.height - 42;
  const int leftCount = leftHeight / 8 + (leftHeight % 8 != 0);
  for (int i = 0; i < leftCount; ++i) {
    auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_left.bmp")));
    this->DrawBitmap(0, 19 + i * 8, left, false);
  }

  const int rightHeight = this->geometry.height - 38;
  const int rightCount = rightHeight / 8 + (rightHeight % 8 != 0);
  for (int i = 0; i < rightCount; ++i) {
    auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_right.bmp")));
    this->DrawBitmap(this->geometry.width - right->image.width, 17 + i * 8, right, false);
  }

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(14, 6, red, green, blue);
  this->FillRegion(18, 17, 1, this->geometry.height - 21, RGB(red, green, blue));
  this->DrawButtonBar(0, 0, 1);

  int index = 0;
  std::vector<const char*>::iterator it = this->messages.begin();
  if (it == this->messages.end()) {
    return;
  }

  int row = 1;
  int y = 22;
  for (; it != this->messages.end();) {
    if (std::strcmp(LookupMessage(MSI_VIEW_SEEK_PARTY), *it) == 0 || index < this->scrollPosition) {
      ++it;
      ++index;
      continue;
    }

    if (this->hoveredOption == index) {
      unsigned selectRed, selectGreen, selectBlue;
      g_skinInfo.PaletteChannels(6, 2, selectRed, selectGreen, selectBlue);
      this->FillRegion(25, y - 3, this->geometry.width - 40, 20, RGB(selectRed, selectGreen, selectBlue));
      this->FillRegion(26, y - 2, this->geometry.width - 42, 18, 0xFFFFFF);
    }

    this->DrawTextAt(50, y, *it, 0, 0, 12, 0, 0, 0);
    const bool online = this->optionStates[index] != 0;
    auto* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(
      Resolve(!online ? "유저인터페이스\\basic_interface\\grp_offline.bmp" : "유저인터페이스\\basic_interface\\grp_online.bmp")
    ));
    this->DrawBitmap(27, y, icon, true);

    if (row == this->m_visibleRows) {
      return;
    }
    y += 20;
    ++row;
    ++it;
    ++index;
  }
}

// OFFSET: 0x00934780
// FUNCTION: fn_12742
int UIBattleMsgOptionWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OPTION: {
      if (this->chatWindowIndex == b && this->useMainChatOptions == static_cast<unsigned char>(c != 0)) {
        if (d != 2) {
          g_windowMgr.CloseWindow(WID_BATTLEMSGOPTIONWND);
          return 0;
        }
      } else if (d == 1) {
        break;
      }

      this->chatWindowIndex = b;
      this->useMainChatOptions = c != 0;
      SubChatWndInfo info;
      info = (!this->useMainChatOptions ? g_session.m_subChatWnds : g_session.m_noSubChatWnds)[this->chatWindowIndex];
      if (info.name.size() > 0) {
        this->allChecked = 1;
        for (int i = 0; i < 25; ++i) {
          this->optionStates[i] = info.options[i];
          if (!info.options[i]) {
            this->allChecked = 0;
          }
        }
        UICheckBox* allCheckBox = this->m_allCheckBox;
        allCheckBox->geometry.state = this->allChecked;
        allCheckBox->Invalidate();
        this->text = info.name;
        this->text += LookupMessage(MSI_SET_CHATINFO);
        this->Invalidate();
      }
      this->UpdateScrollBar();
    }
    break;
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_BATTLEMSGOPTIONWND);
      return 0;
    case ID_CHECK:
      this->allChecked = b;
      for (int i = 0; i < 25; ++i) {
        if (this->useMainChatOptions) {
          g_session.m_noSubChatWnds[this->chatWindowIndex].options[i] = this->optionStates[i] = this->allChecked != 0;
        } else {
          g_session.m_subChatWnds[this->chatWindowIndex].options[i] = this->optionStates[i] = this->allChecked != 0;
        }
      }
      this->Invalidate();
      return 0;
    default:
      break;
    }
    return 0;

  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->scrollPosition;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->scrollPosition = previous - this->m_visibleRows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      this->scrollPosition = previous + (this->m_visibleRows - 1);
    } else {
      this->scrollPosition = previous + a;
    }
    if (previous != this->scrollPosition) {
      this->UpdateScrollBar();
      this->Invalidate();
    }
    return this->scrollPosition - previous;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x00913F40
// FUNCTION: fn_51257
UIBattleMsgOptionWnd::~UIBattleMsgOptionWnd() = default;

