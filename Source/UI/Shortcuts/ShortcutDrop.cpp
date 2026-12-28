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
