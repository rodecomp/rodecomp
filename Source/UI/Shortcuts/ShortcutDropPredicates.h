#ifndef RAGNAROK_SOURCE_UI_SHORTCUTS_SHORTCUTDROPPREDICATES_H
#define RAGNAROK_SOURCE_UI_SHORTCUTS_SHORTCUTDROPPREDICATES_H

#include "UI/Shortcuts/ShortcutCooldowns.h"

#include <algorithm>

namespace {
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

#endif
