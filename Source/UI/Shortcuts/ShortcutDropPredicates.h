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

  struct SlotMatches {
    const int& slot;

    bool operator()(const CooldownState& state) const {
      return state.slot == slot;
    }
  };

}

#endif
