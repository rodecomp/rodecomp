#include "Resource/Json/JsonCppLoader.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Shop/UISerachStoreInfoWnd.h"
#include "Contents/Items/ItemInfo.h"
#include "Network/Packets/NoticeEnums.h"
#include "UI/Buttons/UIRadioBtn.h"
#include "UI/Buttons/UITextButton.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "Contents/Items/ItemType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Session/MemorialDungeonState.h"
#include "Client/Session/Session.h"
#include "Client/Input/Mouse.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "UI/Shortcuts/ShortcutActivation.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Shortcuts/ShortcutCooldowns.h"
#include "UI/Window/UIWindowMgr.inl"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Shortcuts/UIQuickSlotWnd.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Chat/UISubChatHisWnd.h"
#include "UI/Chat/UISubChatMiniWnd.h"
#include "UI/Navigation/UIMemorialDunWnd.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Buttons/UIWindowCallBtnWnd.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Client/Application/Launcher.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/SessionOptionId.h"
#include "Contents/Navigation/NavigationManager.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "Utility/Text/FormatString.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/PixelTextWrapping.h"
#include "Network/TextEncoding.h"
#include "File/File.h"
#include "Render/Renderer.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Window/UIResizer.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/CashEmotion/UICashEmotionMiniWnd.h"
#include "UI/Dialogs/MessageBoxType.h"

#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <list>
#include <map>
#include <new>
#include <string>
#include <vector>
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"

namespace {
#pragma pack(push, 1)
struct MemorialDungeonCommandPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int command;
};
#pragma pack(pop)
}

// OFFSET: 0x009122B0
// FUNCTION: fn_12528
UIShortCutWnd::UIShortCutWnd()
    : UIFrameWnd(0), m_decrease(nullptr), m_increase(nullptr) {
}

// OFFSET: 0x009148A0
// FUNCTION: fn_50892
// OFFSET: 0x00915D90
// FUNCTION: fn_12577
UIShortCutWnd::~UIShortCutWnd() = default;

// OFFSET: 0x0091E800
// FUNCTION: fn_12629
bool UIShortCutWnd::NeedsFrameRefresh() {
  return true;
}

// OFFSET: 0x0091EA40
// FUNCTION: fn_12632
void UIShortCutWnd::Move(int x, int y) {
  this->geometry.x = x;
  this->geometry.y = y;
  g_windowMgr.ConstrainSnap(this, x, y, 0);
  this->geometry.x = (this->geometry.x + x);
  const int top = (this->geometry.y + y);
  this->geometry.y = top >= 0 ? top : 0;
  g_windowMgr.StoreSnapRectangle(this);
}

// OFFSET: 0x00940FE0
// FUNCTION: fn_12787
void UIShortCutWnd::StoreInfo() {
  if (this->m_saved) {
    this->m_saved->x = this->geometry.x;
    this->m_saved->y = this->geometry.y;
    this->m_saved->width = this->geometry.width;
    this->m_saved->height = this->geometry.height;
  }
}

// OFFSET: 0x0093D220
// FUNCTION: fn_12766
void UIShortCutWnd::Show(int visible) {
  this->geometry.visible = visible;

  if (visible) {
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    this->Invalidate();
    g_windowMgr.StoreSnapRectangle(this);
  } else {
    g_windowMgr.RemoveSnapRectangle(this);
  }
}

// OFFSET: 0x00932F30
// FUNCTION: fn_12720
void UIShortCutWnd::OnProcess() {
  const int x = (g_mouse.x - this->geometry.x);
  const int y = (g_mouse.y - this->geometry.y);
  const int hovered = this->HitTestSlot(x, y);
  if (hovered != this->m_grid.hovered) {
    this->m_grid.hovered = hovered;
  }
  this->Invalidate();
}

// OFFSET: 0x009316F0
// FUNCTION: fn_12705
void UIShortCutWnd::OnLBtnUp(int x, int y) {
  this->UIFrameWnd::OnLBtnUp(x, y);
  this->StoreInfo();
}

// INLINED
__forceinline void UIShortCutWnd::ClickControl(int id) {
  switch (id) {
  case ID_MINUS:
    if (this->m_grid.rows > 1) {
      --this->m_grid.rows;
    }

    this->SendMsg(nullptr, UM_RESIZE, 0, 0, 0, 0);
    return;

  case ID_PLUS:
    if (this->geometry.visible == 0) {
      g_windowMgr.ShowWindowById(WID_SHORTCUTWND, 1);
      return;
    }

    ++this->m_grid.rows;
    if (this->m_grid.rows > 4) {
      this->m_grid.rows = 1;
      g_windowMgr.ShowWindowById(WID_SHORTCUTWND, 0);
    }

    this->SendMsg(nullptr, UM_RESIZE, 0, 0, 0, 0);
    return;

  case ID_CLOSE:
    g_windowMgr.ShowWindowById(WID_SHORTCUTWND, 0);
    return;

  case SHORTCUT_BUTTON_BANK: {
    const int bank = g_session.GetOption(10);
    g_session.SetOption(10, !bank);
    {
      UICheckBox* checkBox = this->m_bank;
      checkBox->geometry.state = bank == 0;
      checkBox->Invalidate();
    }

    for (std::list<ShortcutCooldownRecord>::iterator record = g_session.m_requestTimers.begin(); record != g_session.m_requestTimers.end(); ++record) {
      record->main.clear();
    }

    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    return;
  }

  case SHORTCUT_BUTTON_HIDE_ITEMS:
    g_session.ItemSlotActive() = false;
    this->m_showItems->Enable(1);
    {
      UIBitmapButton* button = this->m_showItems;
      button->SetDisabled(0);
      button->Invalidate();
    }
    this->m_hideItems->Enable(0);
    {
      UIBitmapButton* button = this->m_hideItems;
      button->SetDisabled(1);
      button->Invalidate();
    }
    this->SendMsg(nullptr, UM_RESIZE, 0, 0, 0, 0);
    return;

  case SHORTCUT_BUTTON_SHOW_ITEMS:
    g_session.ItemSlotActive() = true;
    this->m_showItems->Enable(0);
    {
      UIBitmapButton* button = this->m_showItems;
      button->SetDisabled(1);
      button->Invalidate();
    }
    this->m_hideItems->Enable(1);
    {
      UIBitmapButton* button = this->m_hideItems;
      button->SetDisabled(0);
      button->Invalidate();
    }
    this->SendMsg(nullptr, UM_RESIZE, 0, 0, 0, 0);
    return;

  default:
    return;
  }
}

// INLINED
__forceinline void UIShortCutWnd::PlaceRowButtons() {
  this->m_decrease->Move(this->geometry.width - this->m_decrease->geometry.width - 2, this->m_grid.rows * 33 - 28);
  this->m_increase->Move(this->geometry.width - this->m_increase->geometry.width - 2, this->m_grid.rows * 33 - 13);
  switch (this->m_grid.rows) {
  case 1:
    this->m_decrease->Enable(0);
    this->m_increase->Enable(1);
    {
      UIBitmapButton* button = this->m_increase;
      button->SetDisabled(0);
      button->Invalidate();
    }
    break;

  case 4:
    this->m_decrease->Enable(1);
    this->m_increase->Enable(1);
    {
      UIBitmapButton* button = this->m_increase;
      button->SetDisabled(1);
      button->Invalidate();
    }
    break;

  default:
    this->m_decrease->Enable(1);
    this->m_increase->Enable(1);
    {
      UIBitmapButton* button = this->m_increase;
      button->SetDisabled(0);
      button->Invalidate();
    }
    break;
  }
}

// INLINED
__forceinline void UIShortCutWnd::ResizeRows() {
  int height = this->m_grid.rows * 33;
  int extra;
  if (g_session.ItemSlotActive()) {
    extra = 43;
  } else {
    extra = 10;
  }
  [&] { height += extra; }();
  if (height == this->geometry.height) {
    return;
  }

  this->Resize(this->geometry.width, height);

  this->m_decrease->Move(this->geometry.width - this->m_decrease->geometry.width - 2, this->m_grid.rows * 33 - 28);
  this->m_increase->Move(this->geometry.width - this->m_increase->geometry.width - 2, this->m_grid.rows * 33 - 13);
  this->m_showItems->Move(247, height - 10);
  this->m_hideItems->Move(247, height - 10);
  switch (this->m_grid.rows) {
  case 1:
    this->m_decrease->Enable(0);
    this->m_increase->Enable(1);
    {
      UIBitmapButton* button = this->m_increase;
      button->SetDisabled(0);
      button->Invalidate();
    }
    break;

  case 4:
    this->m_decrease->Enable(1);
    this->m_increase->Enable(1);
    {
      UIBitmapButton* button = this->m_increase;
      button->SetDisabled(1);
      button->Invalidate();
    }
    break;

  default:
    this->m_decrease->Enable(1);
    this->m_increase->Enable(1);
    {
      UIBitmapButton* button = this->m_increase;
      button->SetDisabled(0);
      button->Invalidate();
    }
    break;
  }
  this->StoreInfo();
}

// INLINED
__forceinline void UIShortCutWnd::RestoreLayout(NormalItemSlotWindow* value) {
  this->m_saved = value;
  if (!this->m_saved->IsValid()) {
    this->m_saved->Reset();
  }

  int height = this->m_saved->height;
  if (g_session.ItemSlotActive()) {
    height -= 43;
    this->Resize(this->geometry.width, this->m_saved->height);
    this->m_showItems->Move(247, this->m_saved->height - 10);
    this->m_hideItems->Move(247, this->m_saved->height - 10);
    this->m_showItems->Enable(0);
    {
      UIBitmapButton* button = this->m_showItems;
      button->SetDisabled(1);
      button->Invalidate();
    }
    this->m_hideItems->Enable(1);
    {
      UIBitmapButton* button = this->m_hideItems;
      button->SetDisabled(0);
      button->Invalidate();
    }
  } else {
    this->Resize(this->geometry.width, this->m_saved->height);
    this->m_showItems->Move(247, height - 10);
    this->m_hideItems->Move(247, height - 10);
    this->m_showItems->Enable(1);
    {
      UIBitmapButton* button = this->m_showItems;
      button->SetDisabled(0);
      button->Invalidate();
    }
    this->m_hideItems->Enable(0);
    {
      UIBitmapButton* button = this->m_hideItems;
      button->SetDisabled(1);
      button->Invalidate();
    }
  }

  this->m_grid.rows = height / 33;
  this->PlaceRowButtons();
  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  this->Move(this->m_saved->x, this->m_saved->y);
}

// OFFSET: 0x0093B450
// FUNCTION: fn_12760
int UIShortCutWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_USE_SHORTEN_ITEM: {
    if (g_session.GetOption(SESSION_OPTION_ACTORINIT_PENDING) > 0) {
      return 0;
    }

    const int index = a + 9 * b;
    const NormalItemSlot* slot = this->m_slots[index];
    if (slot->itemId == ITEMID_NONE) {
      return 0;
    }

    if (slot->enabled != 0) {
      CSkillInfo skill = g_session.LookupSkill(slot->itemId);
      if (this->MatchesShortcut(skill, slot)) {
        CMode* mode = g_modeMgr.currentMode;
        int level = slot->value;
        if (IsIndexedSkill(static_cast<int>(skill.id))) {
          level = (std::min)(static_cast<int>(slot->value), skill.level);
        }

        mode->SendMsg(MM_USING_SKILL, reinterpret_cast<int>(&skill), level, 0, 0);
      }

      return 0;
    }

    ITEM_INFO item = g_session.LookupClientItem(static_cast<int>(slot->itemId), 1);
    if (item.itemIndex <= 0) {
      return 0;
    }

    CGameMode* mode = g_modeMgr.GetGameMode();
    switch (item.itemType) {
    case TYPE_HEAL:
    case TYPE_SCHANGE:
    case TYPE_SPECIAL:
      if (item.GetItemId() != ITEMID_TIME_GUARDIAN_BOX || g_windowMgr.Confirm(LookupMessage(MSI_CONFIRM_TO_OPEN_EVENT_ITEM), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) != ID_NO) {
        mode->SendMsg(MM_USEITEM, item.itemIndex, 0, 0, 0);
      }

      break;

    case TYPE_CASH_POINT_ITEM:
      if (g_session.m_manner >= 0) {
        const int result =
          g_windowMgr.Confirm(FormatOwnedString(LookupMessage(MSI_CONFIRM_TO_OPEN_CASH_ITEM), item.DisplayName(0).c_str()).c_str(), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0);
        if (result == ID_YES) {
          mode->SendMsg(MM_USEITEM, item.itemIndex, 0, 0, 0);
        }
      }

      break;

    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL:
      if (item.wearLocation == EQP_AMMO) {
        mode->SendMsg(MM_WEAR_EQUIP_ARROW, item.itemIndex, item.location, 0, 0);
      }

      break;

    default:
      if (item.location != 0 && item.wearLocation == 0 && item.identified != 0) {
        mode->SendMsg(MM_WEAR_EQUIP, item.itemIndex, item.location, 0, 0);
      }

      break;
    }
    return 0;
  }

  case UM_REFRESHITEM: {
    const int bank = g_session.GetOption(SESSION_OPTION_SHORTCUT_BANK);
    std::list<ShortcutCooldownRecord>& cooldowns = g_session.m_requestTimers;
    for (int index = 0; index < 36; ++index) {
      NormalItemSlot*& slot = this->m_slots[index];
      const int source = g_session.RotateShortcut(index, bank);
      if (bank == 0) {
        slot = &g_session.m_shortcutSlots[source];
      } else if (bank == 1) {
        slot = &g_session.m_secondaryShortcutSlots[source];
      }

      if (slot->itemId == ITEMID_NONE || slot->enabled == 0) {
        continue;
      }

      CSkillInfo skill = g_session.m_skillBundle.Lookup(slot->itemId);
      if (skill.available == 0) {
        const auto* itemId = &slot->itemId;
        const auto record = std::find_if(cooldowns.begin(), cooldowns.end(), [&](const ShortcutCooldownRecord& value) {
          return value.id == *itemId;
        });
        if (record != cooldowns.end()) {
          const auto value = std::find_if(record->main.begin(), record->main.end(), [&](const CooldownState& state) { return state.slot == index; });
          if (value != record->main.end()) {
            record->main.erase(value);
          }
        }
      }

      if (skill.available == 0) {
        skill = g_session.LookupHomunSkill(slot->itemId);
      }

      if (skill.available == 0) {
        skill = g_session.LookupMercSkill(slot->itemId);
      }

      if (skill.available == 0) {
        skill = g_session.LookupAdditionalSkill(slot->itemId);
      }

      if (skill.available != 0 && skill.level != 0 && g_session.UseLevel(static_cast<int>(skill.id)) == 0) {
        slot->value = static_cast<std::int16_t>(skill.level);
      }
    }

    for (int index = 0; index < 9; ++index) {
      this->m_itemSlots[index] = &g_session.m_normalItemSlots[index];
    }
    this->Invalidate();
    return 0;
  }

  case UM_SETINFO:
    this->RestoreLayout(reinterpret_cast<NormalItemSlotWindow*>(a));
    return 0;

  case UM_COMMAND:
    this->ClickControl(static_cast<int>(a));
    return 0;

  case UM_RESIZE:
    this->ResizeRows();
    return 0;

  case UM_ROTATE_SHORTCUT_ROWS: {
    const int amount = static_cast<int>(a);
    const int bank = static_cast<int>(b);
    if (RotateCooldownRows(g_session.m_requestTimers, amount, bank, g_session.mainShortcutRow, g_session.alternateShortcutRow)) {
      this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }

    return 0;
  }

  default:
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x0091C9B0
// FUNCTION: fn_12618
bool UINewChatWnd::GetCustomTransBoxInfo(void* output) {
  std::memcpy(output, &this->m_transBox, sizeof(this->m_transBox));
  return true;
}

// OFFSET: 0x0091E9C0
// FUNCTION: fn_12631
void UINewChatWnd::Move(int x, int y) {
  this->UIFrameWnd::Move(x, y);
  int screenX = 0;
  int screenY = 0;
  this->ToScreen(screenX, screenY);
  this->m_transBox.x = screenX + 3;
  this->m_transBox.y = this->m_inputOffsetY + screenY;

  if (UIWindow* window = g_windowMgr.subChatMiniWnd) {
    window->SendMsg(this, UM_COMMAND, ID_DIALOG, this->geometry.width + x, this->geometry.height + y, 0);
  }
}

// OFFSET: 0x0093D090
// FUNCTION: fn_12765
void UINewChatWnd::Show(int visible) {
  this->geometry.visible = visible;

  if (visible != 0) {
    this->Invalidate();
    g_windowMgr.StoreSnapRectangle(this);
  } else g_windowMgr.RemoveSnapRectangle(this);

  for (auto it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    (*it)->Show(this->geometry.visible);
  }

  for (int i = 0; i < g_windowMgr.retainedWindows.size(); ++i) {
    g_windowMgr.retainedWindows[i]->Show(this->geometry.visible);
  }
}

// OFFSET: 0x00933D20
// FUNCTION: fn_12737
void UINewChatWnd::Resize(int width, int height) {
  this->UIFrameWnd::Resize(width, height);
  this->m_transBox.width = this->geometry.width - 6;
  this->m_transBox.height = this->geometry.height - this->m_inputOffsetY;
}

// OFFSET: 0x00933E40
// FUNCTION: fn_12739
void UINewChatWnd::SaveChatWndInfo() {
  CFile file;
  file.Open("SaveData\\ChatWndInfo_U.lua", 0x1001, true, false);

  char text[500];
  sprintf(text, "CanDragWnd = %d\r\n\r\n", g_session.m_canDragWnd == 1);
  file.Write(text, std::strlen(text));

  int index = 0;
  for (std::map<int, SubChatWndInfo>::iterator it = g_session.m_noSubChatWnds.begin(); it != g_session.m_noSubChatWnds.end(); ++it, ++index) {
    sprintf(text, "ChatSubWnd_%d = {\r\n", index + 1);
    file.Write(text, std::strlen(text));
    sprintf(text, "\tXPos = 0,\r\n\tYPos = 0,\r\n");
    file.Write(text, std::strlen(text));
    sprintf(text, "\tWidth = 0,\r\n\tHeight = 0,\r\n");
    file.Write(text, std::strlen(text));
    sprintf(text, "\tTabState = \"On\",\r\n\tTabName = [[%s]],\r\n", it->second.name.c_str());
    file.Write(text, std::strlen(text));
    for (int option = 0; option < 25; ++option) {
      sprintf(text, "\toption%d = %d,\r\n", option + 1, it->second.options[option]);
      file.Write(text, std::strlen(text));
    }
    file.Write("}\r\n\r\n", 5);
  }

  index = static_cast<int>(g_session.m_noSubChatWnds.size());
  for (std::map<int, SubChatWndInfo>::iterator it = g_session.m_subChatWnds.begin(); it != g_session.m_subChatWnds.end(); ++it, ++index) {
    sprintf(text, "ChatSubWnd_%d = {\r\n", index + 1);
    file.Write(text, std::strlen(text));
    sprintf(text, "\tXPos = %d,\r\n\tYPos = %d,\r\n", it->second.x, it->second.y);
    file.Write(text, std::strlen(text));
    sprintf(text, "\tWidth = %d,\r\n\tHeight = %d,\r\n", it->second.width, it->second.height);
    file.Write(text, std::strlen(text));
    sprintf(text, "\tTabState = \"Off\",\r\n\tTabName = \"%s\",\r\n", it->second.name.c_str());
    file.Write(text, std::strlen(text));
    for (int option = 0; option < 25; ++option) {
      sprintf(text, "\toption%d = %d,\r\n", option + 1, it->second.options[option]);
      file.Write(text, std::strlen(text));
    }
    file.Write("}\r\n\r\n", 5);
  }

  file.Close();
}

// OFFSET: 0x009328F0
// FUNCTION: fn_12712
void UINewChatWnd::OnMouseMove(int x, int y) {
  if (g_windowMgr.Capture() == this && g_session.m_canDragWnd == 1) {
    this->UIFrameWnd::OnMouseMove(x, y);
  }
}

// OFFSET: 0x00930D40
// FUNCTION: fn_12695
void UINewChatWnd::OnLBtnDown(int x, int y) {
  if (y >= 1 && y <= 20) {
    if (this->geometry.state <= 0) {
      return;
    }

    if (y < 14 && x > this->m_lockButtonX && x < this->m_lockButtonX + 9) {
      g_session.m_canDragWnd = g_session.m_canDragWnd == 0;
      this->ApplyHeaderLayout();
      for (int i = 0; i < g_windowMgr.retainedWindows.size(); ++i) {
        static_cast<UISubChatHisWnd*>(g_windowMgr.retainedWindows[i])->ApplyButtonLayout();
        g_windowMgr.retainedWindows[i]->Invalidate();
      }

      RECT rectangle;
      rectangle.left = this->m_lockButtonX;
      rectangle.top = 4;
      rectangle.right = this->m_lockButtonX + 15;
      rectangle.bottom = 13;
      this->FillSurface(0xFFFF00FF, &rectangle);
      this->Invalidate();
    }

    if (g_windowMgr.chatModeChanged && y < 14 && x > this->m_chatModeX && x < this->m_chatModeX + 14) {
      g_windowMgr.inputSuggestionsEnabled = g_windowMgr.inputSuggestionsEnabled == 0;
      if (ChatWindow()) {
        ChatWindow()->ApplyInputLayout();
      }
      this->Invalidate();
    }
  } else {
    g_windowMgr.SetFocus(this->m_inputEdit);
    this->UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x0092D420
// FUNCTION: fn_12669
void UINewChatWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  this->FillRegion(4, this->geometry.height - this->m_inputAreaHeight, this->geometry.width - 8, 1, 0x8E8E8E);

  if (g_windowMgr.chatWndStickOn != 0 && this->geometry.height > this->m_inputAreaHeight + this->m_inputOffsetY) {
    const int tabsWidth = static_cast<int>(this->m_tabControl->labels.size()) * this->m_tabWidth;
    this->FillRegion(3, this->m_inputOffsetY, 1, this->geometry.height - this->m_inputOffsetY, 0xFFFFFF);
    this->FillRegion(tabsWidth + 3, this->m_inputOffsetY, this->geometry.width - tabsWidth - 10, 1, 0xFFFFFF);
    this->FillRegion(this->geometry.width - 6, this->m_inputOffsetY, 1, 1, 0x8E8E8E);
    this->FillRegion(this->geometry.width - 5, this->m_inputOffsetY + 1, 1, 1, 0x8E8E8E);
    this->FillRegion(this->geometry.width - 4, this->m_inputOffsetY + 2, 1, this->geometry.height - this->m_inputOffsetY - 2, 0x8E8E8E);
  }

  if (g_windowMgr.inputSuggestionsEnabled) {
    auto* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\dialog_bg.bmp")));
    this->DrawBitmap(0, this->geometry.height - background->image.height, background, false);
  }

  if (this->geometry.state > 0) {
    if (g_windowMgr.chatModeChanged) {
      const char* chatModeName = g_windowMgr.inputSuggestionsEnabled ? "유저인터페이스\\basic_interface\\chatmode_on.bmp" : "유저인터페이스\\basic_interface\\chatmode_off.bmp";
      auto* chatMode = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(chatModeName)));
      if (chatMode) {
        this->m_chatModeX = this->m_chatModeButton->geometry.x - chatMode->image.width - 2;
        this->DrawBitmap(this->m_chatModeX, 4, chatMode, true);
      }
    }

    const char* lockName = g_session.m_canDragWnd ? "유저인터페이스\\basic_interface\\unlock_dragwnd.bmp" : "유저인터페이스\\basic_interface\\lock_dragwnd.bmp";
    auto* lock = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(lockName)));
    if (lock) {
      this->DrawBitmap(this->m_lockButtonX, 4, lock, true);
    }
  }
}

// OFFSET: 0x009313E0
// FUNCTION: fn_12703
void UINewChatWnd::OnLBtnUp(int x, int y) {
  this->UIFrameWnd::OnLBtnUp(x, y);
}

// OFFSET: 0x009313F0
// FUNCTION: fn_12704
void UIRoMapWnd::OnLBtnUp(int x, int y) {
  const int mouseX = x;
  const int mouseY = y;
  this->fieldNames.clear();

  {
    unsigned int mapIndex = 0;
    if (CWorldViewMap* map = g_worldViewMgr.CurrentWorld()->MapAt(mapIndex, mouseX, mouseY)) {
      this->selectedMapIndex = mapIndex;
      for (std::vector<CWorldViewField*>::iterator field = map->fields.begin(), last = map->fields.end(); field != last; ++field) {
        this->fieldNames.push_back((*field)->fieldName);
      }
    }
  }

  if (!this->fieldNames.empty()) {
    if (g_windowMgr.comboBoxWnd != 0) {
      g_windowMgr.CloseWindow(WID_COMBOBOXWND);
    }

    if (!this->fieldNames.empty()) {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
      int width = 0;
      for (std::vector<std::string>::iterator name = this->fieldNames.begin(); name != this->fieldNames.end(); ++name) {
        const int textWidth = this->TextWidth(name->c_str(), 0, 0, 14, 0, 0);
        if (width < textWidth) {
          width = textWidth;
        }
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(name->c_str()), 0, 0, 0);
      }

      const int height = static_cast<int>((std::min)(160u, this->fieldNames.size() * 16));
      menu->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
      menu->Resize(width, height);
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_ROMAPWND, 0, 0, 0);

      const int below = mouseY + 1;
      const int right = mouseX + 2;
      const int menuX = this->geometry.width - right - width < 0 ? this->geometry.width - width : right;
      const int menuY = this->geometry.height - below - height < 0 ? this->geometry.height - height : below;
      menu->Move(menuX, menuY);
    }
  } else if (this->selectedRecord) {
    std::string name = this->selectedRecord->name;
    if (name.size() > 4) {
      name.resize(name.size() - 4);
    }

    g_navigationManager.expandedMap = false;
    g_navigationManager.SearchNavigation(name, NAVIGATION_SEARCH_ALL, false);
    if (g_windowMgr.navigationWnd) {
      g_windowMgr.navigationWnd->SelectRoute(0);
      g_windowMgr.navigationWnd->SelectRouteNode(0);
    }
    this->UpdateNavigationButtons();
  }
}

// OFFSET: 0x0091E960
// FUNCTION: fn_12630
void UIMemorialDunWnd::Move(int x, int y) {
  const int left = x <= g_renderer->viewport.width - this->geometry.width ? x : 0;
  const int top = y <= g_renderer->viewport.height - this->geometry.height ? y : 310;
  this->UIFrameWnd::Move(left, top);

  if (g_session.memorialWindowX != left) {
    g_session.memorialWindowX = left;
  }
  if (g_session.memorialWindowY != top) {
    g_session.memorialWindowY = top;
  }
}

// OFFSET: 0x00921260
// FUNCTION: fn_12641
void UIMemorialDunWnd::OnCreate(int, int) {
  this->AddBaseButton();
  this->AddCloseButton("Alt+B", 0);

  {
    const std::string name = "유저인터페이스\\btn_ok";
    this->m_actionButton = new UIBitmapButton();
    this->m_actionButton->SetBitmap((name + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_actionButton->SetBitmap((name + "_a.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_actionButton->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_actionButton->SetSize(this->m_actionButton->BitmapWidth(), this->m_actionButton->BitmapHeight());
    this->m_actionButton->Move(-100, -100);
    this->m_actionButton->SetId(ID_OK);
    this->AddChild(this->m_actionButton);
  }

  this->m_partyButton = new (std::nothrow) UIBasicButton();
  this->m_partyButton->Configure(125, LookupMessage(MSI_MEMORIAL_DUN_DESTROY));
  this->m_partyButton->Move(-100, -100);
  this->m_partyButton->SetId(ID_DELETE);
  this->AddChild(this->m_partyButton);
  this->ArrangeButtons();
}

// OFFSET: 0x0091CF00
// FUNCTION: fn_12621
void UIMemorialDunWnd::ResetDungeonInfo() {
  g_session.memorialDungeonName = "";
  g_session.memorialQueuePosition = 0;
  g_session.memorialCreationTime = 0;
  g_session.memorialExpirationTime = 0;
  g_session.memorialDungeonState = MEMORIAL_DUNGEON_STATE_WAITING;
}

// OFFSET: 0x0092C6B0
// FUNCTION: fn_12665
void UIMemorialDunWnd::Paint() {
  this->DrawTitleBar(true, LookupMessage(MSI_MEMORIAL_DUN), 0);
  if (this->geometry.height == 17) {
    return;
  }

  this->FillRegion(0, 17, this->geometry.width, this->geometry.height - 19, 0xFFFFFF);
  this->FillRegion(1, this->geometry.height - 2, this->geometry.width - 2, 1, 0xFFFFFF);
  this->FillRegion(2, this->geometry.height - 1, this->geometry.width - 4, 1, 0xFFFFFF);

  std::uint32_t color;
  char text[500];

  if (g_session.memorialDungeonState != MEMORIAL_DUNGEON_STATE_ENTRY_EXPIRED) {
    char nameColor[10];
    char endColor[10];
    char name[50];
    char title[100];
    sprintf(nameColor, "^%02X%02X%02X", 0x41, 0x69, 0xE1);
    sprintf(endColor, "^%02X%02X%02X", 0, 0, 0);
    sprintf(name, "%s[%s]%s", nameColor, g_session.memorialDungeonName.c_str(), endColor);
    sprintf(title, LookupMessage(g_session.memorialDungeonState + MSI_MEMORIAL_DUN_WAITING), name);
    const int width = this->ColoredTextWidth(title, 0, 0, 12, 0);
    this->DrawColoredText((this->geometry.width - width) / 2, 30, title, 0, color, 0, 12, false);
  }

  if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_WAITING) {
    sprintf(text, LookupMessage(MSI_MEMORIAL_DUN_PRIORITY), g_session.memorialQueuePosition);
    const int width = this->ColoredTextWidth(text, 0, 0, 12, 0);
    this->DrawColoredText((this->geometry.width - width) / 2, (this->geometry.height - 17) / 2, text, 0, color, 0, 12, false);
  } else if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_READY) {
    char timeText[128];
    if (g_session.memorialExpirationTime) {
      const tm* time = _localtime32(&g_session.memorialExpirationTime);
      strftime(timeText, 128, LookupMessage(MSI_TIME_TYPE2), time);
      sprintf(text, LookupMessage(MSI_MEMORIAL_DUN_NOTIFY), timeText);
      std::vector<std::string> lines;
      this->WrapPixelText(text, lines, this->geometry.width - 20);
      if (lines.size() > 1) {
        int y = static_cast<int>((this->geometry.height - lines.size() * 17 - 72) / 2) + 40;
        for (unsigned int index = 0; index < lines.size(); ++index) {
          this->DrawColoredText(10, y, lines[index].c_str(), 0, color, 0, 12, false);
          y += 17;
        }
      } else {
        const int width = this->ColoredTextWidth(text, 0, 0, 12, 0);
        this->DrawColoredText((this->geometry.width - width) / 2, 55, lines[0].c_str(), 0, color, 0, 12, false);
      }
    }
  } else if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_IN_PROGRESS) {
    char timeText[128];
    if (g_session.memorialCreationTime) {
      this->DrawTextAt(10, 55, LookupMessage(MSI_MEMORIAL_DUN_NOTIFY2), 0, 0, 12, 0, 0, 0);
      const tm* time = _localtime32(&g_session.memorialCreationTime);
      strftime(timeText, 128, LookupMessage(MSI_TIME_TYPE2), time);
      sprintf(text, "^ff0000%s^ffffff", timeText);
      const int width = this->ColoredTextWidth(text, 0, 0, 12, 0);
      this->DrawColoredText((this->geometry.width - width) / 2, 75, text, 0, color, 0, 12, false);
    }
  } else if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_ENTRY_EXPIRED) {
    std::vector<std::string> lines;
    this->WrapPixelText(LookupMessage(MSI_MEMORIAL_DUN_OUT1), lines, this->geometry.width - 20);
    for (unsigned int index = 0; index < lines.size(); ++index) {
      this->DrawColoredText(5, 55 + index * 15, lines[index].c_str(), 0, color, 0, 12, false);
    }

    this->WrapPixelText(LookupMessage(MSI_MEMORIAL_DUN_OUT2), lines, this->geometry.width - 20);
    for (unsigned int index = 0; index < lines.size(); ++index) {
      this->DrawColoredText(10, 70 + index * 15, lines[index].c_str(), 0, color, 0, 12, false);
    }
  }

  this->FillRegion(2, 0, this->geometry.width - 4, 1, 0x8E8E8E);
  this->FillRegion(1, 1, 1, 1, 0x8E8E8E);
  this->FillRegion(0, 2, 1, this->geometry.height - 4, 0x8E8E8E);
  this->FillRegion(1, this->geometry.height - 2, 1, 1, 0x8E8E8E);
  this->FillRegion(this->geometry.width - 2, 1, 1, 1, 0x8E8E8E);
  this->FillRegion(this->geometry.width - 1, 2, 1, this->geometry.height - 4, 0x8E8E8E);
  this->FillRegion(2, this->geometry.height - 1, this->geometry.width - 4, 1, 0x8E8E8E);
  this->FillRegion(this->geometry.width - 2, this->geometry.height - 2, 1, 1, 0x8E8E8E);
}

// OFFSET: 0x00914950
// FUNCTION: fn_45681
UISubChatMiniWnd::~UISubChatMiniWnd() = default;

// OFFSET: 0x009149A0
// FUNCTION: fn_45682
UIWindowCallBtnWnd::~UIWindowCallBtnWnd() = default;

// OFFSET: 0x0092AFE0
// FUNCTION: fn_12656
void UISubChatMiniWnd::OnCreate(int, int) {
  this->Resize(this->m_rowHeight * this->rowCount, this->m_offsetY);
}

// OFFSET: 0x0093CA50
// FUNCTION: fn_12762
int UISubChatMiniWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  switch (a) {
  case ID_DIALOG:
    this->Move(b, c - this->m_offsetY);
    break;
  case ID_MINI:
    this->OnLBtnDown(this->m_rowHeight * b + 1, 0);
    break;
  }
  return 0;
}

// OFFSET: 0x00916F50
// FUNCTION: fn_51093
void UIWindowCallBtnWnd::CreateButton(int width, const char* text, int id) {
  UIBasicButton* button = new UIBasicButton();
  button->Configure(width, text);
  button->Move(0, 0);
  button->SetId(id);
  this->AddChild(button);
  this->Resize(button->geometry.width, button->geometry.height);
}

// OFFSET: 0x0093CAB0
// FUNCTION: fn_12763
int UIWindowCallBtnWnd::SendMsg(UIWindow*, int message, std::intptr_t a, std::intptr_t, std::intptr_t, std::intptr_t) {
  if (message == UM_COMMAND) {
    g_windowMgr.EnsureWindow(a);
  }
  return 0;
}

// OFFSET: 0x009305E0
// FUNCTION: fn_12684
void UIWindowCallBtnWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x00930550
// FUNCTION: fn_12683
void UISubChatMiniWnd::Paint() {
  const char* firstName = g_windowMgr.onStSubChat ? "유저인터페이스\\basic_interface\\st_a.tga" : "유저인터페이스\\basic_interface\\st_b.tga";
  auto* first = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(firstName)));
  const char* secondName = g_windowMgr.battleSubChatEnabled ? "유저인터페이스\\basic_interface\\bt_a.tga" : "유저인터페이스\\basic_interface\\bt_b.tga";
  auto* second = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(secondName)));
  this->DrawBitmap(0, 0, first, false);
  this->DrawBitmap(this->m_rowHeight, 0, second, false);
}

// OFFSET: 0x00931330
// FUNCTION: fn_12701
void UISubChatMiniWnd::OnLBtnDown(int x, int) {
  if (x > 0 && x <= this->m_rowHeight) {
    g_windowMgr.onStSubChat = !g_windowMgr.onStSubChat;
  } else {
    g_windowMgr.battleSubChatEnabled = !g_windowMgr.battleSubChatEnabled;
  }
  this->SendMsg(this, UM_COMMAND, ID_APPLY, 0, 0, 0);
  this->Invalidate();
}

// OFFSET: 0x00940EB0
// FUNCTION: fn_12782
void UINewChatWnd::StoreInfo() {
  g_windowMgr.chatWndStatus = this->geometry.state;
  g_windowMgr.chatWndHeight = this->geometry.height;
  g_windowMgr.chatWndX = this->geometry.x;
  g_windowMgr.chatWndY = this->geometry.y;
}

// OFFSET: 0x00941190
// FUNCTION: fn_12790
void UINewChatWnd::SaveChatLogs() {
  char path[2048];
  sprintf(path, "%s\\Chat", g_applicationDirectory);
  if (_access(path, 0) != 0 && _mkdir(path) != 0) {
    return;
  }

  std::string name;
  int index = 0;
  const auto& chatWindows = g_session.m_noSubChatWnds;
  for (std::vector<UIChatHisBox*>::iterator tab = this->m_tabs.begin(); tab != this->m_tabs.end(); ++tab, ++index) {
    const auto info = chatWindows.find(index);
    if (info != chatWindows.end()) {
      name = info->second.name;
    }

    if (!name.empty()) {
      int number = 0;
      sprintf(path, "%s\\Chat\\Chat_%s.txt", g_applicationDirectory, name.c_str());
      while (_access(path, 0) == 0) {
        ++number;
        sprintf(path, "%s\\Chat\\Chat_%s_%03d.txt", g_applicationDirectory, name.c_str(), number);
      }

      if ((*tab)->SaveChatLog(path)) {
        std::string message(path);
        message += " is Saved.";
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message.c_str()), 0xFF00, 0, 0, 0);
      }
    }
  }

  for (auto it = g_windowMgr.retainedWindows.cbegin(); it != g_windowMgr.retainedWindows.cend(); ++it) {
    name = static_cast<UISubChatHisWnd*>(it->second)->Name();
    int number = 0;
    sprintf(path, "%s\\Chat\\Chat_%s.txt", g_applicationDirectory, name.c_str());
    while (_access(path, 0) == 0) {
      ++number;
      sprintf(path, "%s\\Chat\\Chat_%s_%03d.txt", g_applicationDirectory, name.c_str(), number);
    }

    if (static_cast<UISubChatHisWnd*>(it->second)->ChatBox()->SaveChatLog(path)) {
      std::string message(path);
      message += " is Saved.";
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message.c_str()), 0xFF00, 0, 0, 0);
    }
  }
}

// OFFSET: 0x009166A0
// FUNCTION: fn_12584
void UINewChatWnd::RefreshTabs(bool arrange) {
  if (arrange && this->geometry.state != 0) {
    int index = 0;
    for (std::vector<UIChatHisBox*>::iterator tab = this->m_tabs.begin(); tab != this->m_tabs.end(); ++tab, ++index) {
      if (this->m_currentTab == index) {
        (*tab)->Move(5, this->m_inputOffsetY + 2);
        (*tab)->Invalidate();
      } else {
        (*tab)->Move(-100 - this->geometry.width, -100);
      }
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_BATTLEMSGOPTIONWND)) {
    window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_currentTab, 1, 2);
  }

  this->m_tabControl->Invalidate();
  this->Invalidate();
}

// OFFSET: 0x00933A80
// FUNCTION: fn_12733
void UIMemorialDunWnd::ArrangeButtons() {
  if (this->m_partyButton) {
    this->m_partyButton->Move(-100, -100);
  }

  if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_WAITING || g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_READY ||
      g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_IN_PROGRESS) {
    this->m_actionButton->Move(-100, -100);
    this->m_message0 = ID_NO_DEFAULT_PUSH;
    if (g_session.partyLeader && this->m_partyButton && g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_READY) {
      this->m_partyButton->Move(41, 115);
    }
  } else if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_ENTRY_EXPIRED) {
    this->m_actionButton->Move((this->geometry.width - this->m_actionButton->geometry.width) / 2, this->geometry.height - 30);
    this->m_message0 = ID_OK;
  }

  this->Invalidate();
}

// OFFSET: 0x00935850
// FUNCTION: fn_12747
int UIMemorialDunWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_DEFPUSH: {
    this->SendMsg(nullptr, UM_COMMAND, this->m_message0, 0, 0, 0);
    return 0;
  }
  case UM_COMMAND: {
    switch (argument1) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_MEMORIALDUNWND);
      return 0;
    case ID_CLOSE:
      this->Show(WINDOW_HIDDEN);
      if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_IN_PROGRESS) {
        g_session.memorialWindowOpen = 0;
      }
      return 0;
    case ID_CANCEL: {
      MemorialDungeonCommandPacket packet;
      packet.id = ID_CZ_MEMORIALDUNGEON_COMMAND;
      if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_WAITING) {
        packet.command = 0;
      } else if (g_session.memorialDungeonState == MEMORIAL_DUNGEON_STATE_READY) {
        packet.command = 1;
      }
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      return 0;
    }
    case ID_DELETE:
      if (g_session.partyLeader != 0) {
        g_modeMgr.GetGameMode()->SendMsg(MM_MEMORIALDUNGEON_COMMAND, 0, 0, 0, 0);
      }
      return 0;
    }
    return 0;
  }
  case UM_REFRESH: {
    this->ArrangeButtons();
    return 0;
  }
  }

  return this->UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x0093CB60
// FUNCTION: fn_12764
bool UINavigationWnd::LoadRoute(int index) {
  if (this->m_routeFiles.empty() || static_cast<unsigned int>(index) > this->m_routeFiles.size() || index < 0) {
    return false;
  }

  std::string name = this->m_routeFiles[index].c_str();
  if (name.size() == 0) {
    return false;
  }

  std::string path = FormatOwnedString("%s\\Navigationdata\\%s", g_applicationDirectory, name.c_str());
  FILE* file = fopen(path.c_str(), "rb");
  if (!file) {
    return false;
  }

  g_navigationManager.ClearStates();
  char delimiters[] = "\t ,\t\n";
  char line[1024];
  std::memset(line, 0, sizeof(line));
  std::vector<std::string> tokens;
  while (!feof(file)) {
    fgets(line, 1024, file);
    for (char* token = strtok(line, delimiters); token; token = strtok(nullptr, delimiters)) {
      tokens.emplace_back(std::string(token));
    }
    g_navigationManager.AddState(tokens);
    tokens.erase(tokens.begin(), tokens.end());
  }
  fclose(file);

  if (g_navigationManager.StateCount() > 0) {
    this->RecordData(0x38F, g_navigationManager.WriteStates());
  }

  this->FillSearchResults();
  this->SendMsg(this, UM_COMMAND, ID_BUTTON2, 0, 0, 0);
  return true;
}

// OFFSET: 0x00911490
// FUNCTION: fn_12515
UIMemorialDunWnd::UIMemorialDunWnd()
    : UIFrameWnd(0), m_partyButton(nullptr) {
}

// OFFSET: 0x009141C0
// FUNCTION: fn_50891
UIMemorialDunWnd::~UIMemorialDunWnd() = default;

// OFFSET: 0x00912460
// FUNCTION: fn_12530
UISubChatMiniWnd::UISubChatMiniWnd()
    : UIFrameWnd(0), rowCount(2), m_rowHeight(32), m_offsetY(32) {
}

// OFFSET: 0x009124E0
// FUNCTION: fn_51092
UIWindowCallBtnWnd::UIWindowCallBtnWnd() : UIFrameWnd(0) {
}

// OFFSET: 0x00911700
// FUNCTION: fn_12518
UINewChatWnd::UINewChatWnd() : UIFrameWnd(0) {
  this->m_chatEdit = nullptr;
  this->m_whisperEdit = nullptr;
  this->m_inputEdit = nullptr;
  this->m_inputResizer = nullptr;
  this->m_maxTabs = 10;
  g_windowMgr.chatWndStickOn = 1;
  this->geometry.state = 0;
  this->m_menuMode = 0;
  this->m_currentTab = 0;
  this->m_savedRowCount = 0;
  this->m_inputOffsetY = 16;
  this->m_tabWidth = 71;
  this->m_inputAreaHeight = 24;
  switch (g_serviceType) {
  case ServiceGermany:
    this->m_tabWidth = 71;
    break;
  case ServiceFrance:
    this->m_tabWidth = 90;
    break;
  case ServiceAmerica:
  case ServicePhilippine:
  case ServiceIndia:
    this->m_tabWidth = 110;
    break;
  }
  this->m_suggestions = nullptr;
}

// OFFSET: 0x00914350
// FUNCTION: fn_49333
// OFFSET: 0x00915890
// FUNCTION: fn_12567
UINewChatWnd::~UINewChatWnd() {
  SaveChatWndInfo();
}

// OFFSET: 0x00933D60
// FUNCTION: fn_12738
void UISubChatHisWnd::Resize(int width, int height) {
  this->UIFrameWnd::Resize(width, height);
  this->m_chatBox->Resize(this->geometry.width - 8, this->geometry.height - this->headerHeight - this->m_inputHeight - 4, true);
  this->m_resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
  this->m_miniButton->Move(this->m_inputWidth + 26, 5);
  this->m_transBox.width = this->geometry.width;
  this->m_transBox.height = this->geometry.height - this->m_inputHeight;
  g_session.m_subChatWnds[this->m_index].width = this->geometry.width;
  g_session.m_subChatWnds[this->m_index].height = this->geometry.height;
}

#include "UI/Edit/UIEditCtrl.h"

#include <mbstring.h>

// OFFSET: 0x0093C210
// FUNCTION: fn_12761
int UISubChatHisWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_DEFPUSH:
    if (sender == this->m_edit && this->m_edit->geometry.x != -100) {
      std::string local(this->m_edit->Text());
      const int previousWidth = this->m_inputWidth;
      if (local.size() > 0) {
        if (this->TextWidth(local.c_str(), 0, 0, 12, 0, 0) + 10 < this->geometry.width - 50) {
          this->m_name = local;
          g_session.m_subChatWnds[this->m_index].name = this->m_name;
          const int renamed = this->TextWidth(local.c_str(), 0, 0, 12, 0, 0);
          this->m_inputWidth = renamed + 10;
          if (this->m_inputWidth < 25) {
            this->m_inputWidth = 25;
          }
        }
      }
      if (this->TextWidth(local.c_str(), 0, 0, 12, 0, 0) + 10 >= this->geometry.width - 50) {
        g_windowMgr.Confirm(LookupMessage(MSI_FAILED_CHANGE_TABNAME), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      }
      this->m_edit->Move(-100, -100);
      this->m_edit->SetText("");
      this->Invalidate();
      this->ApplyButtonLayout();
      g_windowMgr.SetFocus(ChatWindow());
      RECT rectangle;
      rectangle.left = 0;
      rectangle.top = 0;
      rectangle.right = (previousWidth < this->m_inputWidth ? this->m_inputWidth : previousWidth) + 50;
      rectangle.bottom = this->m_inputHeight + 10;
      this->FillSurface(0xFFFF00FF, &rectangle);
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_index, 0, 2);
      }
      return 0;
    }
    if (ChatWindow() != nullptr) {
      ChatWindow()->SendMsg(this, UM_DEFPUSH, 0, 0, 0, 0);
      return 0;
    }
    return 0;
  case UM_CHILD_CHANGED:
    if (sender == this->m_chatBox && this->geometry.height > this->m_inputHeight) {
      RECT rectangle;
      rectangle.left = this->m_chatBox->geometry.x;
      rectangle.top = this->m_chatBox->geometry.y;
      rectangle.right = this->geometry.width - 3;
      rectangle.bottom = this->geometry.height - this->headerHeight;
      this->FillSurface(0xFFFF00FF, &rectangle);
      return 0;
    }
    return 0;
  case UM_SETINFO: {
    this->m_saved = reinterpret_cast<SubChatHisWndInfo*>(argument1);
    if (this->m_saved->IsValid() == 0) {
      this->m_saved->Reset(this->geometry.id);
    }
    this->Move(this->m_saved->x, this->m_saved->y);
    this->Resize(this->m_saved->width, this->m_saved->height);
    return 0;
  }
  case UM_ADDCHAT: {
    char detail[25];
    std::memset(detail, 0, sizeof(detail));
    if (argument3 != 0) {
      std::strcpy(detail, reinterpret_cast<const char*>(argument3));
    }
    const char* text = reinterpret_cast<const char*>(argument1);
    this->m_chatBox->AddLinkRecord(text, argument2, detail);
    if (_mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(s_chatItemLinkOpening.c_str())) != nullptr) {
      this->m_chatBox->AddText(text, argument2, detail);
    } else {
      this->m_chatBox->AddTextWrapped(text, argument2, detail);
    }
    return 0;
  }
  case UM_RESIZE:
    if (g_session.m_canDragWnd != 0 && argument1 == 7) {
      int width = argument2;
      int height = argument3;
      if (width > 512) {
        width = 512;
      }
      if (height > 384) {
        height = 384;
      }
      if (width < 280) {
        width = 280;
      }
      if (height < 74) {
        height = 74;
      }
      width = (width - 280) / 32 * 32 + 280;
      height = (height - 74) / 32 * 32 + 74;
      if (width != this->geometry.width || height != this->geometry.height) {
        this->Resize(width, height);
        this->m_resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
        this->ApplyButtonLayout();
        return 0;
      }
    }
    return 0;
  case UM_PAGEDOWNPUSH:
    if (this->m_chatBox->verticalOverflow != 0) {
      this->m_chatBox->SendMsg(nullptr, UM_SCROLLVERTPAGEDOWN, 0, 0, 0, 0);
      return 0;
    }
    return 0;
  case UM_PAGEUPPUSH:
    if (this->m_chatBox->verticalOverflow != 0) {
      this->m_chatBox->SendMsg(nullptr, UM_SCROLLVERTPAGEUP, 0, 0, 0, 0);
      return 0;
    }
    return 0;
  case UM_COMMAND:
    switch (argument1) {
    case ID_NAME:
      g_windowMgr.SelectWhisperName(reinterpret_cast<const char*>(argument2));
      return 0;
    case ID_OPTION:
      if (UIWindow* window = g_windowMgr.EnsureWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_index, 0, 0);
        return 0;
      }
      return 0;
    case ID_STICK_ON:
      if (ChatWindow() != nullptr) {
        ChatWindow()->SendMsg(this, UM_ATTACH_CHAT_TAB, 0, 0, 0, 0);
        return 0;
      }
      return 0;
    case ID_MINI: {
      std::map<int, SubChatWndInfo>& names = g_session.m_subChatWnds;
      std::map<int, SubChatWndInfo>::iterator it = names.find(this->m_index);
      if (it == names.end()) {
        return 0;
      }
      const int key = it->first;
      names.erase(it);
      if (key != static_cast<int>(names.size())) {
        std::map<int, SubChatWndInfo> saved(names);
        names.clear();
        int index = 0;
        for (it = saved.begin(); it != saved.end(); ++it, ++index) {
          names[index] = it->second;
        }
      }
      g_windowMgr.ReleaseRetainedWindow(this->m_index);
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_index, 0, 1);
      }
      std::map<int, UIWindow*>& retained = g_windowMgr.retainedWindows;
      if (this->m_index != static_cast<int>(retained.size())) {
        const std::map<int, UIWindow*> saved(retained);
        retained.clear();
        int index = 0;
        for (std::map<int, UIWindow*>::const_iterator it = saved.begin(); it != saved.end(); ++it, ++index) {
          static_cast<UISubChatHisWnd*>(it->second)->m_index = index;
          retained[index] = it->second;
        }
      }
      return 0;
    }
    default:
      return 0;
    }
  default:
    break;
  }
  return this->UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x009230A0
// FUNCTION: fn_12644
void UINewChatWnd::OnCreate(int width, int height) {
  if (height <= this->m_inputAreaHeight) {
    this->geometry.state = 0;
  } else {
    const int reserved = this->geometry.state + (this->m_inputOffsetY + 74);
    this->geometry.state = (height - reserved) / 42 + 1;
    if (this->geometry.state > 4) {
      this->geometry.state = 4;
    }
  }

  this->m_tabWidth = 0;
  this->m_lockButtonX = width - 20;

  this->m_tabControl = new UITabControl();
  this->m_tabControl->Configure(1, this->m_inputOffsetY, 10, 1, 1, 1, 0, 0, 0xFFFFFF, 0x8E8E8E, 0xFFFFFF, 0xFFFFFF);
  this->m_tabControl->Move(3, 0);
  this->AddChild(this->m_tabControl);
  this->m_tabControl->activeTabIndex = 0;

  {
    std::string name = "유저인터페이스\\basic_interface\\stickoff";
    this->m_headerButton = new UIBitmapButton();
    this->m_headerButton->SetBitmap((name + "_a.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_headerButton->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_headerButton->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_headerButton->SetSize(this->m_headerButton->BitmapWidth(), this->m_headerButton->BitmapHeight());
    this->m_headerButton->Move(this->m_tabWidth * 2 + 4, 4);
    this->m_headerButton->SetId(ID_STICK_OFF);
    this->AddChild(this->m_headerButton);
  }

  {
    std::string name = "유저인터페이스\\basic_interface\\battle_option";
    name.append("2", 1);
    this->m_chatModeButton = new UIBitmapButton();
    this->m_chatModeButton->SetBitmap((name + "_a.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_chatModeButton->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_chatModeButton->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_chatModeButton->SetSize(this->m_chatModeButton->BitmapWidth(), this->m_chatModeButton->BitmapHeight());
    this->m_chatModeButton->Move(this->m_tabWidth * 2 + 19, 5);
    this->m_chatModeButton->SetId(ID_OPTION);
    this->AddChild(this->m_chatModeButton);
  }

  {
    std::string name = "유저인터페이스\\basic_interface\\battle_option";
    this->m_headerButtons[0] = new UIBitmapButton();
    this->m_headerButtons[0]->SetBitmap((name + "_a.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_headerButtons[0]->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_headerButtons[0]->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_headerButtons[0]->SetSize(this->m_headerButtons[0]->BitmapWidth(), this->m_headerButtons[0]->BitmapHeight());
    this->m_headerButtons[0]->Move(this->m_tabWidth * 2 + 34, 5);
    this->m_headerButtons[0]->SetId(ID_ADD_CHAT_TAB);
    this->AddChild(this->m_headerButtons[0]);
  }

  {
    std::string name = "유저인터페이스\\basic_interface\\wnd_mini";
    this->m_headerButtons[1] = new UIBitmapButton();
    this->m_headerButtons[1]->SetBitmap((name + "_a.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_headerButtons[1]->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_headerButtons[1]->SetBitmap((name + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_headerButtons[1]->SetSize(this->m_headerButtons[1]->BitmapWidth(), this->m_headerButtons[1]->BitmapHeight());
    this->m_headerButtons[1]->SetId(ID_MINI);
    this->AddChild(this->m_headerButtons[1]);
  }

  for (std::map<int, SubChatWndInfo>::iterator it = g_session.m_noSubChatWnds.begin(); it != g_session.m_noSubChatWnds.end(); ++it) {
    this->m_tabControl->AddTab(it->second.name.c_str(), "");
    UIChatHisBox* chatBox = new UIChatHisBox();
    chatBox->Configure(0, 0, this->geometry.width - 8, 70, 0);
    chatBox->Move(-100 - this->geometry.width, -100);
    chatBox->SetId(ID_CHAT_EDIT);
    this->AddChild(chatBox);
    this->m_tabs.push_back(chatBox);
  }

  if (g_session.m_noSubChatWnds.size() != 0) {
    this->m_tabWidth = static_cast<unsigned>(this->m_tabControl->geometry.width) / g_session.m_noSubChatWnds.size();
  }

  int subIndex = 0;
  for (std::map<int, SubChatWndInfo>::iterator it = g_session.m_subChatWnds.begin(); it != g_session.m_subChatWnds.end(); ++it, ++subIndex) {
    g_windowMgr.OpenSubChatWindow(subIndex, it->second.x, it->second.y, it->second.width, it->second.height);
  }

  this->m_chatEdit = new UIChatEditCtrl();
  this->m_chatEdit->SetSize(460, 16);
  this->m_chatEdit->Move(110, this->geometry.height - this->m_inputAreaHeight + 4);
  this->m_chatEdit->maximum = 70;
  this->m_chatEdit->Background(240, 240, 240);
  this->AddChild(this->m_chatEdit);
  this->m_inputEdit = this->m_chatEdit;
  g_windowMgr.SetFocus(this->m_chatEdit);
  this->m_chatEdit->SetId(ID_CHAT_EDIT);

  this->m_whisperEdit = new UIWhisperEditCtrl();
  this->m_whisperEdit->SetSize(90, 16);
  this->m_whisperEdit->Move(6, this->geometry.height - this->m_inputAreaHeight + 4);
  this->m_whisperEdit->maximum = 24;
  this->m_whisperEdit->Background(240, 240, 240);
  this->AddChild(this->m_whisperEdit);
  this->m_message0 = ID_OK;

  this->m_inputResizer = new UIResizer();
  this->m_inputResizer->SetBitmapName("유저인터페이스\\basic_interface\\dialog_mid.bmp");
  this->m_inputResizer->SetSize(this->m_inputResizer->geometry.width, this->m_inputResizer->geometry.height);
  this->m_inputResizer->SetDirection(RESIZE_LEFT);
  this->m_inputResizer->Move(2, this->geometry.height - this->m_inputResizer->geometry.height);
  this->AddChild(this->m_inputResizer);

  std::string basePath = "유저인터페이스\\basic_interface\\";
  const int base = this->geometry.height - this->m_inputAreaHeight;
  const char* const buttonNames[3][4] = {
    {"dialog_btn0", "dialog_btn1", "dialog_btn2", nullptr},
    {"sys_base_off", "sys_base_on", "sys_base_on", nullptr},
    {"sys_base_off", "sys_base_on", "sys_base_on", nullptr},
  };
  const int buttonIds[3] = {0xE1, 0xD4, 0xEE};
  const int buttonPositions[3][2] = {{0x61, base + 3}, {0x24A, base + 7}, {0x23C, base + 7}};
  const char* const tooltips[3] = {LookupMessage(MSI_CHATWND_RECEIVER_LIST), LookupMessage(MSI_CHATWND_CHANGE_SIZE), LookupMessage(MSI_CHATWND_RECEPTIVE_GROUP_LIST)};
  for (int index = 0; index < 3; ++index) {
    this->m_inputButtons[index] = new UIBitmapButton();
    this->m_inputButtons[index]->SetBitmap((basePath + buttonNames[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_inputButtons[index]->SetBitmap((basePath + buttonNames[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_inputButtons[index]->SetBitmap((basePath + buttonNames[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    UIBitmapButton* bitmap = this->m_inputButtons[index];
    bitmap->SetSize(bitmap->BitmapWidth(), bitmap->BitmapHeight());
    this->m_inputButtons[index]->Move(buttonPositions[index][0], buttonPositions[index][1]);
    this->m_inputButtons[index]->SetId(buttonIds[index]);
    this->m_inputButtons[index]->SetTooltip(tooltips[index]);
    this->AddChild(this->m_inputButtons[index]);
  }

  UIResizer* splitter = new UIResizer();
  splitter->SetSize(this->geometry.width - 26, 6);
  splitter->SetDirection(RESIZE_TOP);
  splitter->Move(3, this->m_inputOffsetY);
  splitter->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->AddChild(splitter);

  int screenX = 0;
  int screenY = 0;
  this->ToScreen(screenX, screenY);
  this->m_transBox.x = screenX + 3;
  this->m_transBox.color = 0x66000000;
  this->m_transBox.y = screenY + this->m_inputOffsetY;
  this->m_transBox.flags = 0;
  this->m_transBox.width = this->geometry.width - 6;
  this->m_transBox.borderStyle = 0;
  this->m_transBox.height = this->geometry.height - this->m_inputOffsetY - this->m_inputAreaHeight;
  g_windowMgr.OnChatWndCreated();

  if (!g_windowMgr.chatModeChanged) {
    g_windowMgr.inputSuggestionsEnabled = 1;
    this->ApplyInputLayout();
    g_windowMgr.SetFocus(this->m_inputEdit);
  }

  if (this->m_chatEdit) {
    this->m_suggestions = new (std::nothrow) UICashEmotionMiniWnd();
    if (this->m_suggestions) {
      this->m_suggestions->SetSize(192, 44);
      this->m_suggestions->Move(this->m_chatEdit->geometry.x, this->m_chatEdit->geometry.y - this->m_suggestions->Height());
      this->AddChild(this->m_suggestions);
      if (this->m_suggestions) {
        this->m_suggestions->Show(WINDOW_HIDDEN);
      }
    }
  }
}

// OFFSET: 0x00938850
// FUNCTION: fn_12752
int UIQuickSlotWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_USE_SHORTEN_ITEM: {
    const QuickSlotEntry entry = this->m_entries[argument1];
    if (entry.skill == 0) {
      if (entry.id == 0) {
        return 0;
      }

      ITEM_INFO item = g_session.LookupClientItem(static_cast<int>(entry.id), 1);
      if (item.itemIndex > 0) {
        CGameMode* mode = g_modeMgr.GetGameMode();
        switch (item.itemType) {
        case UM_DEFPUSH:
        case UM_CANCELPUSH:
        case UM_TOGGLEPUSH:
          mode->SendMsg(MM_USEITEM, item.itemIndex, 0, 0, 0);
          break;
        case UM_UPPUSH:
          if (g_session.m_manner >= 0) {
            if (g_windowMgr.Confirm(FormatOwnedString(LookupMessage(MSI_CONFIRM_TO_OPEN_CASH_ITEM), item.DisplayName(0).c_str()).c_str(), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
              mode->SendMsg(MM_USEITEM, item.itemIndex, 0, 0, 0);
            }
          }
          break;
        case UM_SCROLLVERTPAGEDOWN:
        case UM_OPENCHATWND:
        case UM_LOADINGPERCENT:
        case UM_DOWNPUSH:
          if (item.wearLocation == EQP_AMMO) {
            mode->SendMsg(MM_TAKE_OFF_EQUIP, EQUIP_SLOT_AMMO, 0, 0, 0);
            mode->SendMsg(MM_WEAR_EQUIP_ARROW, item.itemIndex, item.location, 0, 0);
          }
          break;
        default:
          if (item.location != 0 && item.wearLocation == 0 && item.identified != 0) {
            mode->SendMsg(MM_WEAR_EQUIP, item.itemIndex, item.location, 0, 0);
          }
          break;
        }
      }
      return 0;
    }

    CSkillInfo skill = g_session.LookupSkill(entry.id);
    if (skill.level != 0 && skill.available != 0) {
      g_modeMgr.currentMode->SendMsg(MM_USING_SKILL, reinterpret_cast<int>(&skill), entry.count, 0, 0);
    }
    return 0;
  }

  case UM_REFRESHITEM: {
    const NormalItemSlot* saved = &g_session.quickSlot;
    for (int index = 0; index < 2; ++index) {
      const std::uint32_t itemId = saved[index].itemId;
      const std::uint8_t enabled = saved[index].enabled;
      const int value = saved[index].value;
      this->m_entries[index].id = 0;
      this->m_entries[index].skill = 0;
      this->m_entries[index].count = 0;
      if (itemId == ITEMID_NONE) {
        continue;
      }

      if (enabled != 0) {
        CSkillInfo skill = g_session.m_skillBundle.Lookup(itemId);
        if (skill.available == 0) {
          std::list<ShortcutCooldownRecord>& records = g_session.m_requestTimers;
          const auto record = std::find_if(records.begin(), records.end(), [itemId](const ShortcutCooldownRecord& value) { return value.id == itemId; });
          if (record != records.end()) {
            const auto state = std::find_if(record->alternate.begin(), record->alternate.end(), [index](const CooldownState& value) { return value.slot == index; });
            if (state != record->alternate.end()) {
              record->alternate.erase(state);
            }
          }
        }
        if (skill.available == 0) {
          skill = g_session.LookupHomunSkill(itemId);
        }
        if (skill.available == 0) {
          skill = g_session.LookupMercSkill(itemId);
        }
        if (skill.available == 0) {
          skill = g_session.LookupAdditionalSkill(itemId);
        }

        if (skill.available != 0 && skill.level != 0) {
          const int skillId = skill.id;
          this->m_entries[index].id = skillId;
          this->m_entries[index].skill = 1;
          int count;
          if (g_session.UseLevel(skillId) == 0) {
            count = skill.level;
          } else {
            count = value;
          }
          this->m_entries[index].count = static_cast<std::int16_t>(count);
        }
      } else {
        ITEM_INFO item = g_session.LookupClientItem(static_cast<int>(itemId), 1);
        if (item.itemIndex > 0 && item.identified != 0) {
          this->m_entries[index].id = itemId;
        }
      }
    }
    this->Invalidate();
    return 0;
  }

  case UM_SETINFO:
    this->m_saved = reinterpret_cast<QuickSlotWndInfo*>(argument1);
    if (!this->m_saved->IsValid()) {
      this->m_saved->Reset();
    }
    this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    this->Move(this->m_saved->x, this->m_saved->y);
    return 0;
  }
  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

#pragma pack(push, 1)
struct SearchStoreRequestHeader {
  /* 0000 */ std::int16_t packetType;
};

struct SearchStoreQueryPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int16_t packetLength;
  /* 0004 */ unsigned char searchType;
  /* 0005 */ int maxPrice;
  /* 0009 */ int minPrice;
  /* 000D */ unsigned char itemCount;
  /* 000E */ unsigned char cardCount;
  /* 000F */ int ids[508];
};
#pragma pack(pop)

static_assert(offsetof(SearchStoreQueryPacket, ids) == 0xF);

// OFFSET: 0x00914840
// FUNCTION: fn_45693
UISerachStoreInfoWnd::~UISerachStoreInfoWnd() = default;

// OFFSET: 0x009121F0
// FUNCTION: fn_12527
UISerachStoreInfoWnd::UISerachStoreInfoWnd()
    : UIFrameWnd(0), m_page(1), m_hoverRow(-1),
      m_searchType(0), m_rowHeight(25), m_searchPending(0), m_partialMatch(1), m_statusText("") {
}

// OFFSET: 0x0091BBC0
// FUNCTION: fn_12608
ITEM_INFO UISerachStoreInfoWnd::ItemAt(int x, int y) {
  ITEM_INFO item(0);
  this->m_hoverRow = -1;
  if (g_session.storeSearchResults.empty()) {
    return item;
  }

  if (x > 5 && x < this->geometry.width - 10 && y > 100 && y < (this->m_rowHeight + 10) * 10) {
    const int row = (y - 100) / this->m_rowHeight;
    this->m_hoverRow = row;
    const int page = this->m_page;
    if (static_cast<unsigned int>(row + (page - 1) * 10) >= g_session.storeSearchResults.size()) {
      return item;
    }

    std::vector<SearchStoreResult>::iterator it = g_session.storeSearchResults.begin() + (row + (page - 1) * 10);
    if (it != g_session.storeSearchResults.end()) {
      item = it->item;
    }
  }
  return item;
}

// OFFSET: 0x009296E0
// FUNCTION: fn_12653
void UISerachStoreInfoWnd::OnCreate(int width, int height) {
  UIRadioBtn** radio = this->m_radios;
  for (int x = 10; x < 90; x += 40) {
    *radio = new UIRadioBtn();
    (*radio)->SetSize(this->geometry.width / 2, 12);
    (*radio)->Move(x, 40);
    this->AddChild(*radio);
    ++radio;
  }
  this->m_radios[0]->SetText(LookupMessage(MSI_SELL));
  this->m_radios[1]->SetText(LookupMessage(MSI_BUY));
  this->m_radios[this->m_searchType]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);

  this->m_edits[1] = new UIEditCtrl();
  this->m_edits[1]->SetSize(76, 16);
  this->m_edits[1]->Move(100, 36);
  this->m_edits[1]->maximum = 50;
  this->m_edits[1]->Background(0xE8, 0xE8, 0xE8);
  this->m_edits[1]->Border(0xC0, 0xC0, 0xC0);
  this->m_edits[1]->flat = 0;
  this->AddChild(this->m_edits[1]);

  this->m_edits[0] = new UIEditCtrl();
  this->m_edits[0]->SetSize(76, 16);
  this->m_edits[0]->Move(187, 36);
  this->m_edits[0]->maximum = 50;
  this->m_edits[0]->Background(0xE8, 0xE8, 0xE8);
  this->m_edits[0]->Border(0xC0, 0xC0, 0xC0);
  this->m_edits[0]->flat = 0;
  UIEditCtrl* edit = this->m_edits[0];
  if (const char* tooltip = LookupMessage(MSI_SSI_TOOLTIP_OF_SERACHING_THE_CARD)) {
    edit->tooltip = tooltip;
  }
  edit = this->m_edits[0];
  edit->disabled = 1;
  edit->Invalidate();
  this->m_edits[0]->invalidatesParent = 1;
  this->AddChild(this->m_edits[0]);

  this->m_edits[2] = new UIEditCtrl();
  this->m_edits[2]->SetSize(76, 16);
  this->m_edits[2]->Move(275, 36);
  this->m_edits[2]->maximum = 50;
  this->m_edits[2]->Background(0xE8, 0xE8, 0xE8);
  this->m_edits[2]->Border(0xC0, 0xC0, 0xC0);
  this->m_edits[2]->flat = 0;
  edit = this->m_edits[2];
  edit->disabled = 1;
  edit->Invalidate();
  this->AddChild(this->m_edits[2]);

  this->m_edits[3] = new UIEditCtrl();
  this->m_edits[3]->SetSize(76, 16);
  this->m_edits[3]->Move(364, 36);
  this->m_edits[3]->maximum = 50;
  this->m_edits[3]->Background(0xE8, 0xE8, 0xE8);
  this->m_edits[3]->Border(0xC0, 0xC0, 0xC0);
  this->m_edits[3]->flat = 0;
  edit = this->m_edits[3];
  edit->disabled = 1;
  edit->Invalidate();
  this->AddChild(this->m_edits[3]);

  UICheckBox* check = new UICheckBox();
  check->SetSize(160, 12);
  check->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_SEARCH_INCLUDED));
  check->Move(100, 60);
  check->SetChecked(this->m_partialMatch);
  this->AddChild(check);

  {
    std::string path = "유저인터페이스\\";
    this->m_findButton = new UIBitmapButton();
    this->m_findButton->SetBitmap((path + "btn_find" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_findButton->SetBitmap((path + "btn_find_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_findButton->SetBitmap((path + "btn_find_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_findButton->SetSize(this->m_findButton->BitmapWidth(), this->m_findButton->BitmapHeight());
    this->m_findButton->Move(this->geometry.width - 45, 56);
    this->m_findButton->SetId(ID_FIND);
    this->AddChild(this->m_findButton);
  }

  this->m_prevButton = new UITextButton();
  this->m_prevButton->Configure(LookupMessage(MSI_PREV_PAGE), 0x8E8E8E, 0, 0xC, 0, 0);
  this->m_prevButton->m_hoverColor = 0xEFB700;
  this->m_prevButton->Move(
      this->geometry.width / 2 - this->TextWidth(LookupMessage(MSI_PREV_PAGE), 0, 0, 12, 0, 0) - 0x14,
      this->geometry.height - 0x15);
  this->m_prevButton->SetTooltip(LookupMessage(MSI_PREV_PAGE));
  this->m_prevButton->SetId(ID_PREV_PAGE);
  this->AddChild(this->m_prevButton);

  this->m_nextButton = new UITextButton();
  this->m_nextButton->Configure(LookupMessage(MSI_NEXT_PAGE), 0x8E8E8E, 0, 0xC, 0, 0);
  this->m_nextButton->m_hoverColor = 0xEFB700;
  this->m_nextButton->Move(this->geometry.width / 2 + 20, this->geometry.height - 21);
  this->m_nextButton->SetTooltip(LookupMessage(MSI_NEXT_PAGE));
  this->m_nextButton->SetId(ID_NEXT_PAGE);
  this->AddChild(this->m_nextButton);

  this->AddBaseButton();
  this->AddCloseButton("", 0);
  this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
  g_windowMgr.SetFocus(this->m_edits[1]);
  this->m_message0 = ID_FIND;
}

// OFFSET: 0x009331F0
// FUNCTION: fn_12723
void UISerachStoreInfoWnd::OnRBtnDown(int x, int y) {
  ITEM_INFO item = this->ItemAt(x, y);
  if (item.itemId.size() != 0 && ((x > 160 && x < 330) || static_cast<unsigned int>(x - 6) <= 43)) {
    g_modeMgr.GetGameMode();
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x0093A9F0
// FUNCTION: fn_12759
int UISerachStoreInfoWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_CHECK:
      this->m_partialMatch = argument2 != 0;
      break;
    case ID_CLOSE: {
      SearchStoreRequestHeader packet;
      packet.packetType = ID_CZ_CLOSE_SEARCH_STORE_INFO;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      g_session.storeSearchX = -1;
      g_session.storeSearchY = -1;
      g_session.storeSearchOwnerAid = INVALID_AID;
      g_session.storeSearchResults.clear();
      g_windowMgr.CloseWindow(WID_SEARCH_STORE_INFO);
      break;
    }
    case ID_RADIOBTN:
      for (int index = 0; index < 2; ++index) {
        this->m_radios[index]->Invalidate();
        if (sender == this->m_radios[index]) {
          this->m_searchType = index;
          this->m_radios[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        } else {
          this->m_radios[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      break;
    case ID_FIND: {
      this->m_searchPending = 1;
      UIBitmapButton* findButton = this->m_findButton;
      findButton->SetDisabled(1);
      findButton->Invalidate();
      std::string cardName = this->m_edits[0]->Text();
      std::string itemName = this->m_edits[1]->Text();
      if (itemName.size() == 0) {
        this->m_searchPending = 0;
        this->m_statusText = LookupMessage(MSI_SSI_FAILED_ENTER_THE_NAME_OF_ITEM);
      }
      if (this->m_searchPending != 0) {
        std::list<int> itemIds;
        std::list<int> cardIds;
        itemIds = static_cast<const std::list<int>&>(SearchItemIds(itemName, 0, this->m_partialMatch));
        if (itemIds.size() == 0) {
          this->m_searchPending = 0;
          this->m_statusText = LookupMessage(MSI_SSI_FAILED_ITEM_DOES_NOT_EXIST);
        } else if (cardName.size() != 0) {
          cardIds = static_cast<const std::list<int>&>(SearchItemIds(cardName, 1, this->m_partialMatch));
          if (cardIds.size() == 0) {
            this->m_searchPending = 0;
            this->m_statusText = LookupMessage(MSI_SSI_FAILED_NAME_OF_CARD_DOES_NOT_EXIST);
          }
        }

        const int count = static_cast<int>(itemIds.size() + cardIds.size());
        if (this->m_searchPending != 0) {
          if (count > 20) {
            this->SendMsg(this, UM_REFRESH, 1, 1, 0, 0);
            return 0;
          }

          int minPrice = std::atoi(this->m_edits[2]->Text());
          int maxPrice = std::atoi(this->m_edits[3]->Text());
          const int maxLength = static_cast<int>(std::strlen(this->m_edits[3]->Text()));
          if (minPrice > maxPrice && maxLength > 0) {
            this->m_searchPending = 0;
          }
          if (std::strlen(this->m_edits[2]->Text()) != 0) {
            std::string text = FormatOwnedString("%d", minPrice);
            if (text != this->m_edits[2]->Text()) {
              this->m_searchPending = 0;
            }
          }
          if (maxLength > 0) {
            std::string text = FormatOwnedString("%d", maxPrice);
            if (text != this->m_edits[3]->Text()) {
              this->m_searchPending = 0;
            }
          }
          if (this->m_searchPending == 0) {
            this->m_statusText = LookupMessage(MSI_SSI_FAILED_PRICE_ISNOT_VALID);
          }
        }
        if (this->m_searchPending != 0) {
          const short length = count * 4 + 15;
          const int maxPrice = std::atoi(this->m_edits[3]->Text());
          const int minPrice = std::atoi(this->m_edits[2]->Text());
          const unsigned char searchType = static_cast<unsigned char>(this->m_searchType);
          if (0x800 < length) {
            this->m_searchPending = 0;
          }
          if (this->m_searchPending != 0) {
            char buffer[0x800];
            SearchStoreQueryPacket* packet = reinterpret_cast<SearchStoreQueryPacket*>(buffer);
            packet->packetType = ID_CZ_SEARCH_STORE_INFO;
            packet->packetLength = count * 4 + 15;
            packet->searchType = searchType;
            packet->maxPrice = maxPrice;
            packet->minPrice = minPrice;
            packet->itemCount = static_cast<unsigned char>(itemIds.size());
            packet->cardCount = static_cast<unsigned char>(cardIds.size());
            int index = 0;
            for (std::list<int>::iterator it = itemIds.begin(); it != itemIds.end(); ++it) {
              packet->ids[index++] = *it;
            }
            index = itemIds.size();
            for (std::list<int>::iterator it = cardIds.begin(); it != cardIds.end(); ++it) {
              packet->ids[index++] = *it;
            }
            GetRagConnection().Send(static_cast<short>(count * 4 + 15), buffer);
          }
        }
      }
      if (this->m_searchPending == 0) {
        UIBitmapButton* findButton = this->m_findButton;
        findButton->SetDisabled(0);
        findButton->Invalidate();
        this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
      }
      break;
    }
    }
    break;

  case UM_REFRESH:
    if (argument1 != 0) {
      this->m_statusText = "";
      switch (argument2) {
      case ID_FIRST_PAGE:
        this->m_page = 1;
        break;
      case SSI_FAILED_NOTHING_SEARCH_ITEM:
        this->m_page = 1;
        g_session.storeSearchResults.clear();
        g_session.m_storeSearchHasNext = 0;
        this->m_statusText = LookupMessage(MSI_SSI_FAILED_SEARCH_STORE);
        --g_session.storeSearchCount;
        break;
      case SSI_FAILED_OVER_MAXCOUNT:
        this->m_statusText = LookupMessage(MSI_SSI_FAILED_OVER_MAXCOUNT);
        break;
      case SSI_FAILED_SEARCH_CNT:
        this->m_statusText = LookupMessage(MSI_SSI_FAILED_SEARCH_CNT);
        break;
      case SSI_FAILED_LIMIT_SEARCH_TIME:
        g_windowMgr.Confirm(LookupMessage(MSI_SSI_FAILED_LIMIT_SERACH_TIME), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      case SSI_FAILED_SSILIST_CLICK_TO_OPEN_STORE:
        g_session.storeSearchX = -1;
        g_session.storeSearchY = -1;
        g_session.storeSearchOwnerAid = INVALID_AID;
        g_windowMgr.Confirm(LookupMessage(MSI_FAIL_OPEN_STORE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
      this->m_searchPending = 0;
      UIBitmapButton* findButton = this->m_findButton;
      findButton->SetDisabled(0);
      findButton->Invalidate();
    } else if (g_session.storeSearchResults.empty() && this->m_searchPending != 0) {
      this->m_statusText = LookupMessage(MSI_SEARCHING_ITEM);
    }
    if (this->m_page == 1) {
      this->m_prevButton->Enable(0);
    } else {
      this->m_prevButton->Enable(1);
    }
    this->m_nextButton->Enable(g_session.m_storeSearchHasNext);
    if (static_cast<unsigned int>(this->m_page * 10) < g_session.storeSearchResults.size()) {
      this->m_nextButton->Enable(1);
    }
    this->Invalidate();
    return 0;

  case UM_TEXT_LBTN_UP:
    switch (argument1) {
    case ID_PREV_PAGE:
      if (this->m_page > 1) {
        this->m_hoverRow = -1;
        --this->m_page;
        this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
        break;
      }
      break;
    case ID_NEXT_PAGE: {
      const int page = this->m_page;
      this->m_hoverRow = -1;
      if (static_cast<unsigned int>(page * 10) < g_session.storeSearchResults.size()) {
        this->m_page = page + 1;
        this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
        return 0;
      }
      if (g_session.m_storeSearchHasNext != 0) {
        this->m_page = page + 1;
        SearchStoreRequestHeader packet;
        packet.packetType = ID_CZ_SEARCH_STORE_INFO_NEXT_PAGE;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        return 0;
      }
      break;
    }
    }
    return 0;
  }
  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

#pragma pack(push, 1)
struct SearchStoreClickPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ int accountId;
  /* 0006 */ int storeId;
  /* 000A */ int itemId;
};
#pragma pack(pop)

// OFFSET: 0x00930780
// FUNCTION: fn_12688
void UISerachStoreInfoWnd::OnLBtnDblClk(int x, int y) {
  ITEM_INFO item = this->ItemAt(x, y);
  if (item.itemId.size() == 0 || x < 51 || x > 159) {
    return;
  }

  std::vector<SearchStoreResult>::iterator it = g_session.storeSearchResults.begin() + (this->m_page - 1) * 10 + this->m_hoverRow;
  if (it == g_session.storeSearchResults.end()) {
    return;
  }

  const bool confirmed = g_session.m_storeSearchEffect == 0 || g_windowMgr.Confirm(LookupMessage(MSI_OPEN_SEARCH_STORE), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES;
  if (!confirmed) {
    return;
  }

  const SearchStoreResult* entry = &*it;

  g_session.storeSearchX = -1;
  g_session.storeSearchY = -1;
  g_session.storeSearchOwnerAid = INVALID_AID;

  SearchStoreClickPacket packet;
  packet.packetType = ID_CZ_SSILIST_ITEM_CLICK;
  packet.accountId = entry->accountId;
  packet.storeId = entry->storeId;
  packet.itemId = entry->item.GetItemId();
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
  g_session.storeSearchOwnerAid = entry->accountId;
}
