#include "Client/Replay/Replay.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowPolicy.h"

// OFFSET: 0x00A970E0
// FUNCTION: fn_17200
int UIWindowMgr::WindowPolicy(int action, int id) const {
  if (action == 3) {
    if (g_replayAnimationScaling == 0) {
      return 1;
    }
  } else {
    if (action >= 8) {
      return 0;
    }
    if (action < 0) {
      return 0;
    }
  }

  if (id >= 0 && id <= 10040) {
    return this->policy[id].actions[action];
  }

  return 0;
}

// INLINED
int WindowPolicy(const int* table, bool restricted, unsigned action, unsigned id) {
  return g_windowMgr.WindowPolicy(static_cast<int>(action), id);
}

// OFFSET: 0x00A97130
// FUNCTION: fn_51154
bool UIWindowMgr::IsReplayHotkeyAllowed(int hotkey) {
  if (hotkey == 0x8B || hotkey == 0x8C || hotkey == 0x8D) {
    return true;
  }

  const ReplayOptions& options = Replay::Instance().header.options;
  if (hotkey == 0x71 || hotkey == 0x6C || hotkey == 0x78 || hotkey == 0x67 || hotkey == 0x73) {
    return true;
  }
  if (hotkey == 0x64) {
    if (options.Get(ReplayRecordOption::BasicInfo) != 0) {
      return true;
    }
  } else if (hotkey == 0x65 || hotkey == 0x7A || hotkey == 0x7B || hotkey == 0x7C) {
    if (options.Get(ReplayRecordOption::Equip) != 0) {
      return true;
    }
  } else if (hotkey == 0x6D || hotkey == 0x6B) {
    if (options.Get(ReplayRecordOption::Item) != 0) {
      return true;
    }
  } else if (hotkey == 0x66) {
    if (options.Get(ReplayRecordOption::Skill) != 0) {
      return true;
    }
  } else if (hotkey == 0x68 || hotkey == 0x69) {
    if (options.Get(ReplayRecordOption::Party) != 0) {
      return true;
    }
  } else if (hotkey == 0x75) {
    if (options.Get(ReplayRecordOption::Shortcut) != 0) {
      return true;
    }
  } else if (hotkey == 0x76 || hotkey == 0x77) {
    if (options.Get(ReplayRecordOption::Chatting) != 0) {
      return true;
    }
  } else if (hotkey == 0x93) {
    if (options.Get(ReplayRecordOption::Status) != 0) {
      return true;
    }
  }
  return false;
}
