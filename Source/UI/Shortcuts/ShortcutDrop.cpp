#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/UIMessageBoxAutoreturn.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Application/ApplicationWindow.h"
#include "Contents/Items/ItemType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Shortcuts/ShortcutDropPredicates.h"
#include "UI/Shortcuts/UIQuickSlotWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindow.h"
#include <algorithm>
#include <cstdlib>
#include <windows.h>
#include <timeapi.h>
#include "Contents/Tables/MessageTable.h"
#include "Client/Session/SessionOptionId.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/ButtonState.h"
#include "Resource/MSGSTRINGID.h"
#include <cstring>
#include <iterator>
#include <new>
template std::list<CooldownState>::iterator std::find_if<std::list<CooldownState>::iterator, SlotMatches>(std::list<CooldownState>::iterator, std::list<CooldownState>::iterator, SlotMatches);

namespace {
  // INLINED
  inline std::list<ShortcutCooldownRecord>::iterator FindCooldownRecord(std::list<ShortcutCooldownRecord>& records, const int& id) {
    if (!g_session.IsHomunculusSkill(id) && !g_session.IsMercenarySkill(id)) {
      return std::find_if(records.begin(), records.end(), [&](const ShortcutCooldownRecord& entry) { return entry.id == id; });
    }

    const int group = 9999;
    return std::find_if(records.begin(), records.end(), [&](const ShortcutCooldownRecord& entry) { return entry.id == group; });
  }
}

// OFFSET: 0x0091C4D0
// FUNCTION: fn_12614
int UIQuickSlotWnd::SlotX(int slot) {
  for (int index = 0, value = 5; value < 63; ++index, value += 29) {
    if (index == slot) {
      return value;
    }
  }

  return -1;
}

// OFFSET: 0x00917640
// FUNCTION: fn_12589
void UIShortCutWnd::DragAndDrop(int x, int y, std::intptr_t argument) {
  UIWindow& window = *this;
  const ModeDragState& value = *reinterpret_cast<const ModeDragState*>(argument);
  const std::int64_t bank = g_session.m_options.Get(SESSION_OPTION_SHORTCUT_BANK);

  if (value.skill != 0) {
    const std::string copiedName = value.skillName;
    const std::uint32_t id = value.id;
    const int column = this->HitTestSlot(x, y);
    const int target = 9 * g_session.m_hotkeyPage + column;

    if (column != -1) {
      if (target != value.slot) {
        CSkillInfo skill = g_session.LookupSkill(id);
        const int index = 9 * g_session.m_hotkeyPage + column;
        if (skill.level == 0 && skill.available == 0) {
          g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          return;
        }

        if (this->m_grid.rows <= g_session.m_hotkeyPage) {
          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }

        g_session.AssignShortcut(1, skill.id, value.skillLevel, index, static_cast<int>(bank));

        if (value.slot != index) {
          [&](std::list<ShortcutCooldownRecord>& cooldowns, int slot) {

            for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
              for (std::list<CooldownState>::iterator state = record->main.begin(), stop = record->main.end(); state != stop; ++state) {
                if (state->slot == slot) {
                  record->main.erase(state);
                  return;
                }
              }
            }
          }(g_session.m_requestTimers, index);
        }

        std::list<ShortcutCooldownRecord>& records = g_session.m_requestTimers;
        std::list<ShortcutCooldownRecord>::iterator record;
        if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenarySkill(skill.id)) {
          record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
        } else {
          record = std::find_if(records.begin(), records.end(), [](const ShortcutCooldownRecord& entry) { return entry.id == 9999; });
        }

        if (record != records.end() && record->end > timeGetTime()) {
          const auto previous = std::find_if(record->main.begin(), record->main.end(), SlotMatches{value.slot});
          const int targetX = 29 * column + 16;
          const int targetY = 33 * g_session.m_hotkeyPage + 4;

          if (previous != record->main.end()) {
            if (previous->y == targetY) {
              previous->slot = index;
              previous->x = targetX;
            } else {
              record->main.push_back(CooldownState(index, targetX, targetY, record->duration, record->end - record->duration, 0, 0));
            }
          } else {
            record->main.push_back(CooldownState(index, targetX, targetY, record->duration, record->end - record->duration, 0, 0));
          }
        }

        window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        window.Invalidate();
      }
    } else if (value.slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(id);
      std::list<ShortcutCooldownRecord>& records = g_session.m_requestTimers;
      std::list<ShortcutCooldownRecord>::iterator record;
      if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenarySkill(skill.id)) {
        record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
      } else {
        record = std::find(records.begin(), records.end(), 9999);
      }

      if (record != records.end()) {
        const auto previous = std::find_if(record->main.begin(), record->main.end(), SlotMatches{value.slot});
        if (previous != record->main.end()) {
          record->main.erase(previous);
        }
      }

      g_session.AssignShortcut(1, 0, 0, value.slot, static_cast<int>(bank));
      window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      window.Invalidate();
    }
  } else {
    if (value.source == DRAG_ITEM_STORAGE) {
      g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return;
    }
    if (value.source == DRAG_ITEM_MERCHANT_INVENTORY) {
      g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return;
    }

    ITEM_INFO item = g_session.LookupClientItemByIdentity(value.id);
    if (item.itemIndex <= 0 || item.identified == 0) {
      g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return;
    }

    const auto itemType = item.itemType;
    switch (itemType) {
    case TYPE_EVENT:
    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL: {
      const int column = this->HitTestSlot(x, y);
      if (column != -1) {
        const int index = 9 * g_session.m_hotkeyPage + column;
        if (9 * this->m_grid.rows <= index) {
          if (g_session.ItemSlotActive()) {
            g_session.AssignItemShortcut(static_cast<std::uint32_t>(item.GetItemId()), column);
            window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
            window.Invalidate();
          }

          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }
      }
    }
    }

    switch (itemType) {
    case TYPE_ARMOR:
    case TYPE_WEAPON:
    case TYPE_BOW:
    case TYPE_BOTHHAND:
    case TYPE_ARMORTM:
    case TYPE_ARMORTB:
    case TYPE_ARMORMB:
    case TYPE_ARMORTMB:
    case TYPE_GUN:
      if (item.location == 0) {
        break;
      }
    case TYPE_HEAL:
    case TYPE_SCHANGE:
    case TYPE_SPECIAL:
    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL: {
      const int column = this->HitTestSlot(x, y);
      if (column != -1) {
        const int index = 9 * g_session.m_hotkeyPage + column;
        if (this->m_grid.rows <= g_session.m_hotkeyPage) {
          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }

        const std::uint32_t itemId = item.GetItemId();
        g_session.AssignShortcut(0, itemId, 0, index, static_cast<int>(bank));
        if (value.slot != index) {
          [&](std::list<ShortcutCooldownRecord>& cooldowns, int slot) {

            for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
              for (std::list<CooldownState>::iterator state = record->main.begin(), stop = record->main.end(); state != stop; ++state) {
                if (state->slot == slot) {
                  record->main.erase(state);
                  return;
                }
              }
            }
          }(g_session.m_requestTimers, index);
        }

        window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        window.Invalidate();
      }

      break;
    }
    }
  }

  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x00917100
// FUNCTION: fn_12588
void UIQuickSlotWnd::DragAndDrop(int x, int y, std::intptr_t dragState) {
  const ModeDragState& value = *reinterpret_cast<const ModeDragState*>(dragState);
  std::list<ShortcutCooldownRecord>& records = g_session.m_requestTimers;

  if (value.skill != 0) {
    const std::string copiedName = value.skillName;
    const int slot = this->SlotAt(x, y);
    if (slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(value.id);
      if (skill.level != 0 && skill.available != 0) {
        g_session.SetHotkeyEntry(1, skill.id, value.skillLevel, slot);
        [&](std::list<ShortcutCooldownRecord>& cooldowns, const ModeDragState& value, int slot) {

          for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
            if (value.slot == slot) {
              continue;
            }

            for (std::list<CooldownState>::iterator state = record->alternate.begin(), stop = record->alternate.end(); state != stop; ++state) {
              if (state->slot == slot) {
                record->alternate.erase(state);
                return;
              }
            }
          }
        }(g_session.m_requestTimers, value, slot);

        const std::list<ShortcutCooldownRecord>::iterator record = FindCooldownRecord(records, skill.id);
        if (record != records.end() && record->end > timeGetTime()) {
          const std::list<CooldownState>::iterator previous = std::find_if(record->alternate.begin(), record->alternate.end(), SlotMatches{value.slot});
          if (previous != record->alternate.end()) {
            const int slotX = this->SlotX(slot);
            previous->slot = slot;
            previous->x = slotX;
          } else {
            for (std::list<CooldownState>::iterator state = record->alternate.begin(); state != record->alternate.end(); ++state) {
              if (state->x == this->SlotX(slot)) {
                record->alternate.erase(state);
                break;
              }
            }
          }
        }

        this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        this->Invalidate();
      }
    } else if (value.slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(value.id);
      std::list<ShortcutCooldownRecord>::iterator record;
      if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenarySkill(skill.id)) {
        record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
      } else {
        record = std::find_if(records.begin(), records.end(), [](const ShortcutCooldownRecord& entry) { return entry.id == 9999; });
      }
      if (record != records.end()) {
        std::list<CooldownState>& states = record->alternate;
        const std::list<CooldownState>::iterator previous = std::find_if(states.begin(), states.end(), SlotMatches{value.slot});
        if (previous != states.end()) {
          states.erase(previous);
        }
      }

      g_session.SetHotkeyEntry(1, 0, 0, value.slot);
      this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      this->Invalidate();
    }
  } else if (value.source != DRAG_ITEM_STORAGE && value.source != DRAG_ITEM_MERCHANT_INVENTORY) {
    ITEM_INFO item = g_session.LookupClientItemByIdentity(value.id);
    if (item.itemIndex > 0 && item.identified != 0) {
      switch (item.itemType) {
      case TYPE_ARMOR:
      case TYPE_WEAPON:
      case TYPE_BOW:
      case TYPE_BOTHHAND:
      case TYPE_ARMORTM:
      case TYPE_ARMORTB:
      case TYPE_ARMORMB:
      case TYPE_ARMORTMB:
      case TYPE_GUN:
        if (item.location == 0) {
          break;
        }
      case TYPE_HEAL:
      case TYPE_SCHANGE:
      case TYPE_SPECIAL:
      case TYPE_ARROW:
      case TYPE_AMMO:
      case TYPE_THROWWEAPON:
      case TYPE_CANNONBALL: {
        const int slot = this->SlotAt(x, y);
        if (slot != -1) {
          dragState = item.GetItemId();
          g_session.SetHotkeyEntry(0, dragState, 0, slot);
          [&](std::list<ShortcutCooldownRecord>& cooldowns, const ModeDragState& value, int slot) {

            for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
              if (value.slot == slot) {
                continue;
              }

              for (std::list<CooldownState>::iterator state = record->alternate.begin(), stop = record->alternate.end(); state != stop; ++state) {
                if (state->slot == slot) {
                  record->alternate.erase(state);
                  return;
                }
              }
            }
          }(g_session.m_requestTimers, value, slot);
          this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
          this->Invalidate();
        }

        break;
      }
      }
    }
  }

  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x0092A190
// FUNCTION: fn_12654
void UIShortCutWnd::OnCreate(int, int) {
  UIBitmapButton* closeButton = this->AddCloseButton("F12", 0);
  closeButton->Move(this->geometry.width - 10, 0);

  std::memset(this->m_slots, 0, sizeof(this->m_slots));

  this->m_bank = new (std::nothrow) UICheckBox();
  this->m_bank->SetSize(10, 26);
  this->m_bank->SetImages(
    "유저인터페이스\\shortcut_2_bts.bmp",
    "유저인터페이스\\shortcut_1_bts.bmp", ""
  );
  this->m_bank->SetId(ID_CHANGE_SKILLBAR);
  this->m_bank->Move(3, 4);
  this->m_bank->SetChecked(static_cast<int>(g_session.m_options.Get(SESSION_OPTION_SHORTCUT_BANK)));
  this->m_bank->SetTooltip(LookupMessage(MSI_CHANGE_SKILLBER));
  this->AddChild(this->m_bank);

  this->m_decrease = new UIBitmapButton();
  this->m_decrease->SetBitmap("유저인터페이스\\Shortcut\\btn_minus_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_decrease->SetBitmap("유저인터페이스\\Shortcut\\btn_minus_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_decrease->SetBitmap("유저인터페이스\\Shortcut\\btn_minus_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_decrease->SetSize(this->m_decrease->BitmapWidth(), this->m_decrease->BitmapHeight());
  this->m_decrease->SetId(ID_MINUS);
  UIBitmapButton* decreaseButton = this->m_decrease;
  decreaseButton->SetDisabled(0);
  decreaseButton->Invalidate();
  this->m_decrease->Move(276, 0);
  this->m_decrease->Enable(0);
  this->AddChild(this->m_decrease);

  this->m_increase = new UIBitmapButton();
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_disable.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_increase->SetSize(this->m_increase->BitmapWidth(), this->m_increase->BitmapHeight());
  this->m_increase->SetId(ID_PLUS);
  UIBitmapButton* increaseButton = this->m_increase;
  increaseButton->SetDisabled(0);
  increaseButton->Invalidate();
  this->m_increase->Move(276, 19);
  this->m_increase->Enable(1);
  this->AddChild(this->m_increase);

  std::fill_n(this->m_itemSlots, 9, nullptr);

  this->m_showItems = new UIBitmapButton();
  this->m_showItems->SetBitmap("유저인터페이스\\Shortcut\\btn_open_itemslot_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_showItems->SetBitmap("유저인터페이스\\Shortcut\\btn_open_itemslot_normal.bmp", BUTTON_STATE_HOVER, 0);
  this->m_showItems->SetBitmap("유저인터페이스\\Shortcut\\btn_open_itemslot_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_showItems->SetSize(this->m_showItems->BitmapWidth(), this->m_showItems->BitmapHeight());
  this->m_showItems->SetId(ID_SHOW_ITEM_SLOTS);
  UIBitmapButton* showItemsButton = this->m_showItems;
  showItemsButton->SetDisabled(1);
  showItemsButton->Invalidate();
  this->m_showItems->Move(247, 33);
  this->m_showItems->Enable(0);
  this->AddChild(this->m_showItems);

  this->m_hideItems = new UIBitmapButton();
  this->m_hideItems->SetBitmap("유저인터페이스\\Shortcut\\btn_close_itemslot_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_hideItems->SetBitmap("유저인터페이스\\Shortcut\\btn_close_itemslot_normal.bmp", BUTTON_STATE_HOVER, 0);
  this->m_hideItems->SetBitmap("유저인터페이스\\Shortcut\\btn_close_itemslot_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_hideItems->SetSize(this->m_hideItems->BitmapWidth(), this->m_hideItems->BitmapHeight());
  this->m_hideItems->SetId(ID_HIDE_ITEM_SLOTS);
  UIBitmapButton* hideItemsButton = this->m_hideItems;
  hideItemsButton->SetDisabled(0);
  hideItemsButton->Invalidate();
  this->m_hideItems->Move(247, 33);
  this->m_hideItems->Enable(1);
  this->AddChild(this->m_hideItems);

  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

// OFFSET: 0x00930610
// FUNCTION: fn_12686
void UIQuickSlotWnd::OnLBtnDblClk(int x, int y) {
  if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ACTORINIT_PENDING)) > 0) {
    return;
  }

  const int slot = this->SlotAt(x, y);
  if (slot == -1) {
    return;
  }

  AutomaticSkills& automatic = g_session.m_automaticSkills;
  if (this->m_entries[slot].skill && automatic.Contains(static_cast<std::uint16_t>(this->m_entries[slot].id))) {
    const int option = automatic.CancelOption(static_cast<std::uint16_t>(this->m_entries[slot].id));
    g_session.SetOption(option, 1);
  } else {
    automatic.DisableAll();
  }

  this->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, slot, 0, 0, 0);
}

namespace {
// INLINED
inline int SessionOption(int id) {
  const auto entry = g_session.m_options.Values().find(static_cast<int>(id));
  const std::int64_t value = entry == g_session.m_options.Values().end() ? 0 : entry->second;
  return static_cast<int>(value);
}
}

// OFFSET: 0x009B2590
// FUNCTION: fn_13816
void UINewSkillListWnd::OnLBtnDblClk(int x, int y) {
  if (SessionOption(5) > 0) {
    return;
  }

  if (y < this->m_topMargin) {
    UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  if (this->m_selectedSkill == -1) {
    return;
  }

  CSkillInfo skill = this->SkillAt(this->m_selectedSkill, false);
  if (skill.available != 0 && skill.level != 0) {
    AutomaticSkills& automatic = g_session.m_automaticSkills;
    if (automatic.Contains(skill.id)) {
      const int option = automatic.CancelOption(skill.id);
      g_session.SetOption(option, 1);
    } else {
      automatic.DisableAll();
    }
    this->SendMsg(nullptr, UM_USESKILL, reinterpret_cast<std::intptr_t>(&skill), 0, 0, 0);
  }
}

// OFFSET: 0x00A90950
// FUNCTION: fn_17154
bool UIWindowMgr::ProcessDialogKey(int, int key) {
  if (g_session.quitBlocked == 0 || g_session.quitAllowed != 0 || !this->shortCutWnd) {
    return false;
  }

  switch (key) {
  case KEYDOWN_Q:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 1, 0, 0);
    return false;
  case KEYDOWN_W:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 1, 0, 0);
    return false;
  case KEYDOWN_E:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 1, 0, 0);
    return false;
  case KEYDOWN_R:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 1, 0, 0);
    return false;
  case KEYDOWN_T:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 1, 0, 0);
    return false;
  case KEYDOWN_Y:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 1, 0, 0);
    return false;
  case KEYDOWN_U:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 1, 0, 0);
    return false;
  case KEYDOWN_I:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 1, 0, 0);
    return false;
  case KEYDOWN_O:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 1, 0, 0);
    return false;
  case KEYDOWN_A:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 2, 0, 0);
    return false;
  case KEYDOWN_S:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 2, 0, 0);
    return false;
  case KEYDOWN_D:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 2, 0, 0);
    return false;
  case KEYDOWN_F:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 2, 0, 0);
    return false;
  case KEYDOWN_G:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 2, 0, 0);
    return false;
  case KEYDOWN_H:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 2, 0, 0);
    return false;
  case KEYDOWN_J:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 2, 0, 0);
    return false;
  case KEYDOWN_K:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 2, 0, 0);
    return false;
  case KEYDOWN_L:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 2, 0, 0);
    return false;
  case KEYDOWN_Z:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 0, 0, 0);
    return false;
  case KEYDOWN_X:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 0, 0, 0);
    return false;
  case KEYDOWN_C:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 0, 0, 0);
    return false;
  case KEYDOWN_V:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 0, 0, 0);
    return false;
  case KEYDOWN_B:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 0, 0, 0);
    return false;
  case KEYDOWN_N:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 0, 0, 0);
    return false;
  case KEYDOWN_M:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 0, 0, 0);
    return false;
  case KEYDOWN_COMMA:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 0, 0, 0);
    return false;
  case KEYDOWN_PERIOD:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 0, 0, 0);
    return false;
  default:
    return false;
  }
}

// OFFSET: 0x00A90D50
// FUNCTION: fn_52160
bool UIWindowMgr::ProcessDialogCharacter(int character, int) {
  if (g_session.quitBlocked == 0 || g_session.quitAllowed != 0 || !this->shortCutWnd) {
    return false;
  }

  switch (character) {
  case 'Q':
  case 'q':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 1, 0, 0);
    return false;
  case 'W':
  case 'w':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 1, 0, 0);
    return false;
  case 'E':
  case 'e':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 1, 0, 0);
    return false;
  case 'R':
  case 'r':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 1, 0, 0);
    return false;
  case 'T':
  case 't':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 1, 0, 0);
    return false;
  case 'Y':
  case 'y':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 1, 0, 0);
    return false;
  case 'U':
  case 'u':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 1, 0, 0);
    return false;
  case 'I':
  case 'i':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 1, 0, 0);
    return false;
  case 'O':
  case 'o':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 1, 0, 0);
    return false;
  case 'A':
  case 'a':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 2, 0, 0);
    return false;
  case 'S':
  case 's':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 2, 0, 0);
    return false;
  case 'D':
  case 'd':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 2, 0, 0);
    return false;
  case 'F':
  case 'f':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 2, 0, 0);
    return false;
  case 'G':
  case 'g':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 2, 0, 0);
    return false;
  case 'H':
  case 'h':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 2, 0, 0);
    return false;
  case 'J':
  case 'j':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 2, 0, 0);
    return false;
  case 'K':
  case 'k':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 2, 0, 0);
    return false;
  case 'L':
  case 'l':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 2, 0, 0);
    return false;
  case 'Z':
  case 'z':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 0, 0, 0);
    return false;
  case 'X':
  case 'x':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 0, 0, 0);
    return false;
  case 'C':
  case 'c':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 0, 0, 0);
    return false;
  case 'V':
  case 'v':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 0, 0, 0);
    return false;
  case 'B':
  case 'b':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 0, 0, 0);
    return false;
  case 'N':
  case 'n':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 0, 0, 0);
    return false;
  case 'M':
  case 'm':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 0, 0, 0);
    return false;
  case ',':
  case '<':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 0, 0, 0);
    return false;
  case '.':
  case '>':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 0, 0, 0);
    return false;
  default:
    return false;
  }
}

// OFFSET: 0x00A91120
// FUNCTION: fn_17155
void UIWindowMgr::RestoreInput() {
  for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    UIWindow* window = *it;
    if (window->geometry.visible == 0) {
      continue;
    }

    for (std::list<UIWindow*>::iterator childIt = window->m_children.begin(); childIt != window->m_children.end(); ++childIt) {
      UIWindow* child = *childIt;
      if (!child->IsEditable() || child->geometry.x <= 0 || child->geometry.y <= 0) {
        continue;
      }

      if (this->hoverWindow) {
        this->hoverWindow->OnFinishEdit(child == nullptr ? false : child->GetEditWindow() == this->hoverWindow);
      }

      this->hoverWindow = child->GetEditWindow();

      if (this->hoverWindow) {
        this->hoverWindow->OnBeginEdit();
      }

      return;
    }
  }
}

// INLINED
static __forceinline int WaitModal(UIWindowMgr* manager) {
  if (g_modalImmediate == 0) {
    CMode* pump = g_modeMgr.currentMode;

    do {
      if (manager->modalCloseResponse != 0) {
        if (UIWindow* active = manager->Top()) {
          active->Show(WINDOW_HIDDEN);
          manager->Schedule(active);
          manager->modalWindows.pop_back();
        }

        const int response = manager->modalCloseResponse;

        if (manager->modalWindows.empty()) {
          manager->modalCloseResponse = 0;
        }

        return response;
      }

      if (manager->modalResponse != 0) {
        if (UIWindow* active = manager->Top()) {
          active->Show(WINDOW_HIDDEN);
          manager->Schedule(active);
          manager->modalWindows.pop_back();
        }

        const int response = manager->modalResponse;
        manager->modalResponse = 0;
        return response;
      }

      if (pump) {
        pump->Update();
        pump = g_modeMgr.currentMode;
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        manager->modalCloseResponse = 0;
        manager->modalResponse = 0;

        while (!manager->modalWindows.empty()) {
          manager->Schedule(manager->modalWindows.back());
          manager->modalWindows.pop_back();
        }

        break;
      }
    } while (g_modalImmediate == 0);
  }

  return ID_OK;
}

// OFFSET: 0x00A8F930
// FUNCTION: fn_49184
int UIWindowMgr::DoModal(UIWindow* window) {
  if (!window) {
    return ID_CANCEL;
  }

  this->modalResponse = 0;
  this->modalWindows.emplace_back(window);
  const int response = WaitModal(this);
  return response;
}

// OFFSET: 0x00A901E0
// FUNCTION: fn_17153
int UIWindowMgr::Confirm(
  const char* text, int type, int defaultAccept, int replace, int timeout, const char* caption, int width, int height, unsigned char protect
) {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  if (gameMode && static_cast<CGameMode*>(gameMode)->isInitializing == 1) {
    return ID_CANCEL;
  }

  if (UIWindow* active = this->modalWindows.empty() ? nullptr : this->modalWindows.back()) {
    if (active->SendMsg(nullptr, UM_IS_MESSAGE_PROTECTED, 0, 0, 0, 0) == 0 && replace) {
      active->SendMsg(nullptr, UM_CHANGEMSG, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
    }

    return ID_CANCEL;
  }

  auto* box = new UIMessageBox();
  this->replayMessageBoxWnd = box;
  box->Configure(text, type, defaultAccept, timeout, caption, width, height, 1, nullptr);

  if (protect == 1) {
    box->SendMsg(nullptr, UM_SET_MESSAGE_PROTECTED, 1, 0, 0, 0);
  }

  this->rendered.insert(this->rendered.end(), box);

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }

  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }

  this->hoverWindow = nullptr;

  int response;
  if (box == nullptr) {
    response = ID_CANCEL;
  } else {
    this->modalResponse = 0;
    this->modalWindows.push_back(box);
    for (;;) {
      if (g_modalImmediate != 0) {
        response = ID_OK;
        break;
      }

      if (this->modalCloseResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalCloseResponse;

        if (this->modalWindows.empty()) {
          this->modalCloseResponse = 0;
        }

        break;
      }

      if (this->modalResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalResponse;
        this->modalResponse = 0;
        break;
      }

      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->Update();
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        this->modalCloseResponse = 0;
        this->modalResponse = 0;

        while (!this->modalWindows.empty()) {
          this->Schedule(this->modalWindows.back());
          this->modalWindows.pop_back();
        }

        response = ID_OK;
        break;
      }
    }
  }

  this->RestoreInput();
  return response;
}

// OFFSET: 0x00A905D0
// FUNCTION: fn_48560
int UIWindowMgr::ConfirmAutoreturn(const char* text, int timeout, bool hide) {
  if (!this->modalWindows.empty() && this->modalWindows.back()) {
    return ID_CANCEL;
  }

  auto* box = new UIMessageBoxAutoreturn();
  this->replayMessageBoxWnd = box;
  box->Configure(text, timeout);

  if (hide) {
    box->Show(WINDOW_HIDDEN);
  }

  this->rendered.insert(this->rendered.end(), box);

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }
  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }
  this->hoverWindow = nullptr;

  int response;
  if (box == nullptr) {
    response = ID_CANCEL;
  } else {
    this->modalResponse = 0;
    this->modalWindows.emplace_back(box);
    for (;;) {
      if (g_modalImmediate != 0) {
        response = ID_OK;
        break;
      }

      if (this->modalCloseResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalCloseResponse;

        if (this->modalWindows.empty()) {
          this->modalCloseResponse = 0;
        }

        break;
      }

      if (this->modalResponse != 0) {
        if (UIWindow* active = this->Top()) {
          active->Show(WINDOW_HIDDEN);
          this->Schedule(active);
          this->modalWindows.pop_back();
        }

        response = this->modalResponse;
        this->modalResponse = 0;
        break;
      }

      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->Update();
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        this->modalCloseResponse = 0;
        this->modalResponse = 0;

        while (!this->modalWindows.empty()) {
          this->Schedule(this->modalWindows.back());
          this->modalWindows.pop_back();
        }

        response = ID_OK;
        break;
      }
    }
  }

  this->RestoreInput();
  return response;
}

// OFFSET: 0x00AA20F0
// FUNCTION: fn_17211
void UIWindowMgr::AddMessageBox(
  const char* text, int type, int defaultAccept, int, int timeout, const char* caption, int width, int height, const char* icon, bool track
) {
  if (this->messageBoxes.size() > 5) {
    MessageBoxA(hWnd, "Max MessageBox Count", "ERROR", 0);
    return;
  }

  auto* box = new UIMessageBox();
  box->Configure(text, type, defaultAccept, timeout, caption, width, height, 0, icon);
  this->rendered.push_back(box);

  if (track) {
    this->messageBoxes.push_back(box);
  }

  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }

  this->hoverWindow = nullptr;
}

// OFFSET: 0x00AA2230
// FUNCTION: fn_17212
int UIWindowMgr::RunModal(UIWindow* window) {
  if (!window) {
    return ID_CANCEL;
  }

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }

  this->inputWindow = nullptr;

  if (this->hoverWindow) {
    this->hoverWindow->OnFinishEdit(0);
  }

  this->hoverWindow = nullptr;
  this->modalResponse = 0;
  this->modalWindows.push_back(window);

  const int response = WaitModal(this);
  this->RestoreInput();
  return response;
}
