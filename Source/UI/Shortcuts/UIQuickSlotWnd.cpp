#include "UI/Window/WindowId.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/Shortcuts/UIQuickSlotWnd.h"
#include "UI/Window/UIEnums.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Skills/ClientSkills.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Resource/ResourceMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "UI/Window/UIBasicCtrl.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <list>
#include <string>

// OFFSET: 0x00930EB0
// FUNCTION: fn_12696
void UIQuickSlotWnd::OnLBtnDown(int x, int y) {
  if (x > 59 && x < this->geometry.width) {
    this->UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  if (g_replayAnimationScaling != 0) {
    return;
  }

  const int index = this->SlotAt(x, y);
  if (index == -1) {
    return;
  }

  const QuickSlotEntry entry = this->m_entries[index];
  if (entry.skill) {
    CSkillInfo skill = g_session.LookupSkill(entry.id);
    if (skill.available && skill.level) {
      if (CGameMode* mode = g_modeMgr.GetGameMode()) {
        mode->BeginDragSkill(DRAG_QUICKSLOT, skill.id, skill.name, entry.count, index);
      }
    }
  } else if (entry.id != 0) {
    ITEM_INFO item = g_session.LookupClientItem(static_cast<int>(entry.id), 1);
    if (item.itemIndex > 0) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      mode->BeginDragItem(DRAG_QUICKSLOT, item, item.quantity, -1);
    }
  }
}

// OFFSET: 0x00931920
// FUNCTION: fn_12709
void UIQuickSlotWnd::OnMouseHover(int x, int y) {
  const int index = this->SlotAt(x, y);

  if (index != this->m_selected) {
    this->m_selected = index;
    this->Invalidate();
  }

  if (this->m_selected == -1) {
    return;
  }

  int screenX = (x - 4) / 29 * 29 + 4;
  int screenY = -17;
  this->ToScreen(screenX, screenY);
  std::string text;
  const std::uint32_t id = this->m_entries[this->m_selected].id;
  if (id != 0) {
    if (this->m_entries[this->m_selected].skill) {
      CSkillInfo skill = g_session.LookupSkill(id);
      const int level = this->m_entries[this->m_selected].count;
      const int sp = skill.UseSpAmount(level);
      const int ap = skill.UseApAmount(level);
      if (g_session.SkillUsesPercentSp(skill.id)) {
        text = SkillUseTextPercent(skill.DisplayName(), level, sp, ap);
      } else {
        text = SkillUseTextFlat(skill.DisplayName(), level, sp, ap);
      }
    } else {
      ITEM_INFO item = g_session.LookupClientItem(static_cast<int>(id), 1);
      text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_EA2), item.DisplayName(0).c_str(), item.quantity));
    }
  } else {
    text = "";
  }

  if (!text.empty()) {
    g_modeMgr.currentMode->ShowTooltip(text.c_str(), screenX, screenY, -1, 0, 1);
  }
}

// OFFSET: 0x00932F80
// FUNCTION: fn_12722
void UIQuickSlotWnd::OnRBtnDown(int x, int y) {
  if (x > 59 && x < this->geometry.width) {
    return;
  }

  const int index = this->SlotAt(x, y);
  if (index == -1) {
    return;
  }

  const std::uint32_t id = this->m_entries[index].id;
  if (this->m_entries[index].skill) {
    WindowManagerWindows& windows = g_windowMgr;
    UIWindow* detail = windows.EnsureWindow(WID_SKILLDESCRIBEWND);
    if (detail) {
      if (static_cast<std::uint32_t>(static_cast<UISkillDescribeWnd*>(detail)->m_skillId) == id) {
        windows.CloseWindow(WID_SKILLDESCRIBEWND);
      } else {
        detail->SendMsg(nullptr, UM_SKILLDESCRIBE, id, 0, 0, 0);
      }
    }

    int originX = 0;
    int originY = 0;
    this->ToScreen(originX, originY);
    unsigned adjustment = 0;
    const unsigned screenWidth = g_configuredScreenWidth;
    const unsigned screenHeight = g_configuredScreenHeight;
    const unsigned targetX = static_cast<unsigned>(x) + originX;
    if (screenWidth - targetX < static_cast<unsigned>(detail->geometry.width)) {
      adjustment = detail->geometry.width - (screenWidth - targetX);
    }

    if (originY > screenHeight * 0.5f) {
      detail->Move(originX - adjustment + x, static_cast<unsigned>(y / 33) * 33 - detail->geometry.height + originY);
    } else {
      detail->Move(originX - adjustment + x, originY + 33u + static_cast<unsigned>(y / 33) * 33);
    }
  } else if (id != 0) {
    ITEM_INFO item = g_session.LookupClientItem(static_cast<int>(id), 1);
    if (item.itemIndex > 0) {
      UIWindow* detail = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
      detail->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x009118C0
// FUNCTION: fn_12520
UIQuickSlotWnd::UIQuickSlotWnd()
    : UIFrameWnd(0), m_selected(-1) {
  for (int i = 0; i < 2; ++i) {
    this->m_entries[i].skill = 0;
    this->m_entries[i].id = 0;
    this->m_entries[i].count = 0;
  }
}

// OFFSET: 0x00914410
// FUNCTION: fn_51298
UIQuickSlotWnd::~UIQuickSlotWnd() = default;

