#include "Client/Replay/Replay.h"
#include "Render/DeviceContext/RenderSystemHolder.h"
#include "Render/Textures/Surface.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Contents/Hotkeys/InterfaceHotkey.h"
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
  if (hotkey == HK_REPLAY_STARTSTOP + 100 || hotkey == HK_REPLAY_SPEEDP + 100 || hotkey == HK_REPLAY_SPEEDN + 100) {
    return true;
  }

  const ReplayOptions& options = Replay::Instance().header.options;
  if (
    hotkey == HK_MINIMAP_ONOFF + 100 || hotkey == HK_MAPWND_ONOFF + 100 || hotkey == HK_GAGE_ONOFF + 100 || hotkey == HK_QUESTWND_ONOFF + 100 ||
    hotkey == HK_EXEWND_ONOFF + 100
  ) {
    return true;
  }
  if (hotkey == HK_BASICINFOWND_MINI + 100) {
    if (options.Get(ReplayRecordOption::BasicInfo) != 0) {
      return true;
    }
  } else if (
    hotkey == HK_EQUIPWND_ONOFF + 100 || hotkey == HK_MEMORIALWND_ONOFF + 100 || hotkey == HK_PETWND_ONOFF + 100 || hotkey == HK_HOMUNWND_ONOFF + 100
  ) {
    if (options.Get(ReplayRecordOption::Equip) != 0) {
      return true;
    }
  } else if (hotkey == HK_ITEMWND_ONOFF + 100 || hotkey == HK_CARTWND_ONOFF + 100) {
    if (options.Get(ReplayRecordOption::Item) != 0) {
      return true;
    }
  } else if (hotkey == HK_SKILLWND_ONOFF + 100) {
    if (options.Get(ReplayRecordOption::Skill) != 0) {
      return true;
    }
  } else if (hotkey == HK_FRIENDWND_ONOFF + 100 || hotkey == HK_PARTYWND_ONOFF + 100) {
    if (options.Get(ReplayRecordOption::Party) != 0) {
      return true;
    }
  } else if (hotkey == HK_SKILLBAR_ONOFF + 100) {
    if (options.Get(ReplayRecordOption::Shortcut) != 0) {
      return true;
    }
  } else if (hotkey == HK_CHATWND_ONOFF + 100 || hotkey == HK_CHATWND_ZOOM + 100) {
    if (options.Get(ReplayRecordOption::Chatting) != 0) {
      return true;
    }
  } else if (hotkey == HK_STATUSWND_ONOFF + 100) {
    if (options.Get(ReplayRecordOption::Status) != 0) {
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00AA9FD0
// FUNCTION: fn_17265
void UIWindowMgr::SetBackgroundSurface(CBitmapRes* bitmap) {
  if (!bitmap) {
    if (this->backgroundSurface) {
      delete this->backgroundSurface;
      this->backgroundSurface = nullptr;
    }
    return;
  }

  if (!this->backgroundSurface) {
    this->backgroundSurface = GetRenderSystemHolder()->CreateSurfaceOrTexture(bitmap->image.width, bitmap->image.height);
    if (!this->backgroundSurface) {
      return;
    }
  }
  this->backgroundSurface->Upload(0, 0, bitmap->image.width, bitmap->image.height, bitmap->image.pixels, 0, 0);
}

