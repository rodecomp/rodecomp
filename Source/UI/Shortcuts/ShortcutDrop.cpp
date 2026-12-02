#include "Contents/Items/ItemType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/ClientSkills.h"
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
  __forceinline void Refresh(UIWindow& window) {
    window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    window.Invalidate();
  }

  // INLINED
  __forceinline void RemoveFirst(std::list<ShortcutCooldownRecord>& cooldowns, int slot) {
    for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
      for (std::list<CooldownState>::iterator state = record->main.begin(); state != record->main.end(); ++state) {
        if (state->slot == slot) {
          record->main.erase(state);
          return;
        }
      }
    }
  }

  // INLINED
  __forceinline std::list<ShortcutCooldownRecord>::iterator FindCooldownRecord(std::list<ShortcutCooldownRecord>& records, const int& id) {
    if (!g_session.IsHomunculusSkill(id) && !g_session.IsMercenarySkill(id)) {
      return std::find_if(records.begin(), records.end(), [&](const ShortcutCooldownRecord& entry) { return entry.id == id; });
    }

    const int group = 9999;
    return std::find_if(records.begin(), records.end(), [&](const ShortcutCooldownRecord& entry) { return entry.id == group; });
  }

  struct CooldownIdMatches {
    const int& id;

    // INLINED
    bool operator()(const ShortcutCooldownRecord& record) const {
      return record.id == id;
    }
  };

  struct GroupMatches {
    const int& group;

    bool operator()(const ShortcutCooldownRecord& record) const {
      return record.id == group;
    }
  };

  struct SlotMatches {
    const int& slot;

    bool operator()(const CooldownState& state) const {
      return state.slot == slot;
    }
  };

  // INLINED
  __forceinline std::list<CooldownState>::iterator FindCooldownState(std::list<CooldownState>& states, const int& slot) {
    return std::find_if(states.begin(), states.end(), SlotMatches{slot});
  }
}

template __declspec(noinline) std::list<ShortcutCooldownRecord>::iterator std::find_if<std::list<ShortcutCooldownRecord>::iterator, CooldownIdMatches>(std::list<ShortcutCooldownRecord>::iterator, std::list<ShortcutCooldownRecord>::iterator, CooldownIdMatches);
template __declspec(noinline) std::list<ShortcutCooldownRecord>::iterator std::find_if<std::list<ShortcutCooldownRecord>::iterator, GroupMatches>(std::list<ShortcutCooldownRecord>::iterator, std::list<ShortcutCooldownRecord>::iterator, GroupMatches);
template __declspec(noinline) std::list<CooldownState>::iterator std::find_if<std::list<CooldownState>::iterator, SlotMatches>(std::list<CooldownState>::iterator, std::list<CooldownState>::iterator, SlotMatches);
template __declspec(noinline) std::list<CooldownState>::iterator std::list<CooldownState>::erase(std::list<CooldownState>::const_iterator) noexcept;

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
  ShortcutGrid& grid = this->m_grid;
  const ModeDragState& value = *reinterpret_cast<const ModeDragState*>(argument);
  const std::int64_t bank = g_session.m_options.Get(10);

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

        if (grid.rows <= g_session.m_hotkeyPage) {
          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }

        g_session.AssignShortcut(1, skill.id, value.skillLevel, index, static_cast<int>(bank));

        if (value.slot != index) {
          RemoveFirst(g_session.m_requestTimers, index);
        }

        std::list<ShortcutCooldownRecord>& records = g_session.m_requestTimers;
        std::list<ShortcutCooldownRecord>::iterator record;
        if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenarySkill(skill.id)) {
          record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
        } else {
          record = std::find_if(records.begin(), records.end(), [](const ShortcutCooldownRecord& entry) { return entry.id == 9999; });
        }

        if (record != records.end() && record->end > timeGetTime()) {
          const auto previous = FindCooldownState(record->main, value.slot);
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

        Refresh(window);
      }
    } else if (value.slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(id);
      std::list<ShortcutCooldownRecord>& records = g_session.m_requestTimers;
      std::list<ShortcutCooldownRecord>::iterator record;
      if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenarySkill(skill.id)) {
        record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
      } else {
        const int group = 9999;
        record = std::find_if(records.begin(), records.end(), GroupMatches{group});
      }

      if (record != records.end()) {
        const auto previous = FindCooldownState(record->main, value.slot);
        if (previous != record->main.end()) {
          record->main.erase(previous);
        }
      }

      g_session.AssignShortcut(1, 0, 0, value.slot, static_cast<int>(bank));
      Refresh(window);
    }
  } else if (value.source != DRAG_ITEM_STORAGE && value.source != DRAG_ITEM_MERCHANT_INVENTORY) {
    ITEM_INFO item = g_session.LookupClientItemByIdentity(value.id);
    if (item.identity[1] <= 0 || item.identified == 0) {
      g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return;
    }

    switch (item.identity[0]) {
    case TYPE_EVENT:
    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL: {
      const int column = this->HitTestSlot(x, y);
      if (column != -1 && 9 * grid.rows <= 9 * g_session.m_hotkeyPage + column) {
        if (g_session.ItemSlotActive()) {
          g_session.AssignItemShortcut(static_cast<std::uint32_t>(item.GetItemId()), column);
          Refresh(window);
        }

        if (g_modeMgr.currentMode) {
          g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        }

        return;
      }
    }
    }

    switch (item.identity[0]) {
    case TYPE_ARMOR:
    case TYPE_WEAPON:
    case TYPE_BOW:
    case TYPE_BOTHHAND:
    case TYPE_ARMORTM:
    case TYPE_ARMORTB:
    case TYPE_ARMORMB:
    case TYPE_ARMORTMB:
    case TYPE_GUN:
      if (item.identity[2] == 0) {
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
        if (grid.rows <= g_session.m_hotkeyPage) {
          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }

        const std::uint32_t itemId = item.GetItemId();
        g_session.AssignShortcut(0, itemId, 0, index, static_cast<int>(bank));
        if (value.slot != index) {
          RemoveFirst(g_session.m_requestTimers, index);
        }

        Refresh(window);
      }

      break;
    }
    }
  }

  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

namespace {
  // INLINED
  __forceinline void RemoveAlternate(std::list<ShortcutCooldownRecord>& cooldowns, const ModeDragState& value, int slot) {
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
  }
}

// OFFSET: 0x00917100
// FUNCTION: fn_12588
void UIQuickSlotWnd::DragAndDrop(int x, int y, std::intptr_t argument) {
  const ModeDragState& value = *reinterpret_cast<const ModeDragState*>(argument);
  std::list<ShortcutCooldownRecord>& records = g_session.m_requestTimers;

  if (value.skill != 0) {
    const std::string copiedName = value.skillName;
    const int slot = this->SlotAt(x, y);
    if (slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(value.id);
      if (skill.level != 0 && skill.available != 0) {
        g_session.SetHotkeyEntry(1, skill.id, value.skillLevel, slot);
        RemoveAlternate(g_session.m_requestTimers, value, slot);

        const std::list<ShortcutCooldownRecord>::iterator record = FindCooldownRecord(records, skill.id);
        if (record != records.end() && record->end > timeGetTime()) {
          const std::list<CooldownState>::iterator previous = FindCooldownState(record->alternate, value.slot);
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
        const std::list<CooldownState>::iterator previous = FindCooldownState(states, value.slot);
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
    if (item.identity[1] > 0 && item.identified != 0) {
      switch (item.identity[0]) {
      case TYPE_ARMOR:
      case TYPE_WEAPON:
      case TYPE_BOW:
      case TYPE_BOTHHAND:
      case TYPE_ARMORTM:
      case TYPE_ARMORTB:
      case TYPE_ARMORMB:
      case TYPE_ARMORTMB:
      case TYPE_GUN:
        if (item.identity[2] == 0) {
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
          argument = item.GetItemId();
          g_session.SetHotkeyEntry(0, argument, 0, slot);
          RemoveAlternate(g_session.m_requestTimers, value, slot);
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
