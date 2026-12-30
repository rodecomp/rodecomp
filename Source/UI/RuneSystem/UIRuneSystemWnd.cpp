#include "UI/Window/UIEnums.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/RuneSystem/UIRuneSystemWnd.h"
#include "Utility/Text/FormatString.h"

#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "Client/Session/Session.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Items/ItemNaming.h"
#include "Network/Connection/Connection.h"
#include "Render/Textures/TextureCache.h"
#include <format>

namespace {
enum RuneSetRewardState : int {
  RUNE_SET_REWARD_EMPTY = 0,
  RUNE_SET_REWARD_LOCKED = 1,
  RUNE_SET_REWARD_CLAIMABLE = 2,
  RUNE_SET_REWARD_CLAIMED = 3,
};
}

// GLOBAL: gl_24886
const int g_runeSetSlotX[6] = {87, 201, 19, 269, 87, 201};
// GLOBAL: gl_24887
const int g_runeSetSlotY[6] = {70, 70, 207, 207, 344, 344};

// OFFSET: 0x00816630
// FUNCTION: fn_10164
void UIRuneSetList::ScrollBy(int delta) {
  const int previous = this->position;
  int next = delta + previous;
  const int lower = next >= 0 ? next : 0;
  next = lower > this->maximum ? this->maximum : lower;
  this->position = next;
  if (previous != next) {
    this->Invalidate();
  }
}

// OFFSET: 0x00816830
// FUNCTION: fn_10166
void UIRune_Decom::Reset() {
  this->m_itemName.clear();
  this->m_itemImagePath.clear();
  this->m_ownedCount = 0;
  this->m_itemId = ITEMID_NONE;
  this->m_decomList = nullptr;
  auto* const decomButton = this->m_decomButton;
  decomButton->SetDisabled(1);
  decomButton->Invalidate();

  this->m_decomType = 0;
  for (int index = 0; index < 2; ++index) {
    this->m_radioButtons[index]->Show(WINDOW_HIDDEN);
    this->m_radioButtons[index]->Invalidate();
    this->m_radioButtons[index]->SendMsg(nullptr, UM_SETSTATE, this->m_decomType != index, 0, 0, 0);
  }
  this->Invalidate();
}

// OFFSET: 0x00816AD0
// FUNCTION: fn_10168
int UIRuneSystem_ActiveWnd::HitTestItem(int x, int y) {
  if (this->m_listId == -1 || x < 18 || y < 11 || y > 119) {
    return -1;
  }

  int column = 0;
  if (x - 18 > 0) {
    column = std::min((x - 18) / 54, this->m_columns - 1);
  }
  const int row = y - 11 > 54 ? this->m_columns : 0;
  const int index = row + column;
  if (CRuneSystemMgr::GetInstance()->GetItemListCount(this->m_listId) > index) {
    return index;
  }
  return -1;
}

// OFFSET: 0x00816B50
// FUNCTION: fn_52268
int UIRuneSystem_tagListWnd::TagIndexAt(int x) const {
  if (x < 20 || this->geometry.width - 23 < x) {
    return -1;
  }

  return (x - 20) / 27;
}

// OFFSET: 0x00816B90
// FUNCTION: fn_52269
int UIRuneSet_Info::SlotAt(int x, int y) const {
  for (int index = x >= 201; index < 6; index += 2) {
    if (g_runeSetSlotX[index] < x && g_runeSetSlotX[index] + 90 > x && g_runeSetSlotY[index] < y && g_runeSetSlotY[index] + 120 > y) {
      return index;
    }
  }

  return -1;
}

// OFFSET: 0x00816BE0
// FUNCTION: fn_10169
int UIRune_Decom::HitTestItem(int x, int y) {
  std::vector<Decom_ItemInfo>* list = this->m_decomList;
  if (!list || x < 211 || x > 411 || y < 354 || y > 446) {
    return -1;
  }

  const int offsetX = x - 211;
  const int offsetY = y - 354;
  const std::div_t cell = std::div(offsetX, 54);
  int index = cell.quot;
  if (cell.rem > 38) {
    return -1;
  }
  if (offsetY - 54 <= 0) {
    if (offsetY > 38) {
      return -1;
    }
  } else {
    index += 4;
  }

  if (list->size() > static_cast<unsigned int>(index)) {
    return index;
  }
  return -1;
}

// OFFSET: 0x00818300
// FUNCTION: fn_10174
void UIRune_Info::OnCreate(int, int) {
  this->m_activeWnd = new UIRuneSystem_ActiveWnd();
  this->AddChild(this->m_activeWnd);
  this->m_activeWnd->CreateWithSize(234, 120);
  this->m_activeWnd->Move(197, 345);

  this->m_activateButton = new UIBitmapButton();
  this->AddChild(this->m_activateButton);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_activateButton->CreateWithSize(this->m_activateButton->BitmapWidth(), this->m_activateButton->BitmapHeight());
  this->m_activateButton->Move(238, this->geometry.height - 30);
  this->m_activateButton->SetId(RUNE_BUTTON_ACTIVATE);
}

// OFFSET: 0x00819610
// FUNCTION: fn_10181
void UIRuneSetReWard::Paint() {
  this->ClearSurface(0xFFFF00FF);
  std::string_view name;
  if (this->m_state == RUNE_SET_REWARD_CLAIMED) {
    name = this->m_texts[1];
  } else if (this->m_state == RUNE_SET_REWARD_EMPTY) {
    name = this->m_texts[0];
  } else if (this->m_state == RUNE_SET_REWARD_LOCKED) {
    switch (this->geometry.state) {
    case BUTTON_STATE_NORMAL:
      name = this->m_disabledName;
      break;
    case BUTTON_STATE_HOVER:
    case BUTTON_STATE_PRESSED:
      name = this->m_texts[2];
      break;
    }
  } else {
    switch (this->geometry.state) {
    case BUTTON_STATE_NORMAL:
      name = this->m_normalName;
      break;
    case BUTTON_STATE_HOVER:
      name = this->m_hoverName;
      break;
    case BUTTON_STATE_PRESSED:
      name = this->m_pressedName;
      break;
    }
  }
  if (!name.empty()) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(name.data()))), true);
  }
  if (this->parent) {
    this->parent->Invalidate();
  }
}

// OFFSET: 0x0081A1D0
// FUNCTION: fn_10184
void UIRuneSystemTab::Paint() {
  this->DrawBitmap(
    0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(FormatOwnedString(this->m_bitmapFormat.c_str(), this->geometry.state).c_str()))), false
  );
}

// OFFSET: 0x0081BD10
// FUNCTION: fn_10194
void UIRuneSetList::DrawScrollBar(bool drawLine) {
  const int x = this->geometry.width - 7;
  this->FillRegion(x, 0, 7, this->geometry.height, 0xDCC4B1);
  this->FillRegion(x + 1, 1, 5, this->geometry.height - 2, 0xFFFFFF);
  if (drawLine) {
    this->FillRegion(0, 0, this->geometry.width, 1, 0xD1AF9E);
  }

  if (this->maximum == 0) {
    return;
  }

  this->DrawBitmap(x, 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\scrollbar_arrow_upper.bmp"))), true);
  this->DrawBitmap(
    x, this->geometry.height - this->arrowLength - 1,
    static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\scrollbar_arrow_down.bmp"))), true
  );

  const int top = this->arrowLength + 1 + this->ThumbOffset();
  this->DrawBitmap(x, top, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\scrollBar_up.bmp"))), true);

  const int bottom = this->ThumbLength() - 5 + top;
  for (int y = top + 3; y < bottom; y += 3) {
    this->DrawBitmap(x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\scrollBar_m.bmp"))), true);
  }

  this->DrawBitmap(x, bottom, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\scrollBar_down.bmp"))), true);
}

// OFFSET: 0x0081BE90
// FUNCTION: fn_10195
void UIEquipRuneSetWnd::OnLBtnDblClk(int, int) {
  this->parent->SendMsg(this, UM_SELECT_ITEM, RUNE_BUTTON_UNEQUIP, 0, 0, 0);
}

// OFFSET: 0x0081BEC0
// FUNCTION: fn_10196
void UIRuneSet_Info::OnLBtnDblClk(int x, int y) {
  RuneSetData* runeSet = this->m_runeSet;
  if (!runeSet) {
    return;
  }

  const int slot = this->SlotAt(x, y);

  if (slot != -1 && runeSet->m_slots.size() > static_cast<unsigned int>(slot) && runeSet->m_slots[slot]) {
    const int tagId = runeSet->GetTagId();
    if (tagId != CRuneSystemMgr::GetInstance()->GetSelectTag()) {
      CRuneSystemMgr::GetInstance()->SetSelectTag(this->m_runeSet->GetTagId());
      CRuneSystemMgr::GetInstance()->SendRequest(ID_CZ_RUNE_REQ_TAG_INFO, nullptr, -1);
    }
    this->parent->SendMsg(this, UM_RUNE_SELECT_TAB, RUNESYSTEM_TAB_RUNE, static_cast<std::intptr_t>(this->m_runeSet->m_slots[slot]->GetId()), 0, 0);
  }
}

// OFFSET: 0x0081BFD0
// FUNCTION: fn_10197
void UIEquipRuneSetWnd::OnLBtnDown(int, int) {
  this->parent->SendMsg(this, UM_SELECT_ITEM, ID_ITEMS, -1, 0, 0);
}

// OFFSET: 0x0081C000
// FUNCTION: fn_10198
void UIRuneSetList::OnLBtnDown(int x, int y) {
  if (y == 0) {
    return;
  }

  if (this->geometry.width - 7 > x && this->visible * this->m_itemHeight > y) {
    this->m_selected = y / this->m_itemHeight + this->position;
    this->parent->SendMsg(this, UM_SELECT_ITEM, ID_ITEMS, this->m_selected, 0, 0);
    this->Invalidate();
    return;
  }

  UIScrollBar::OnLBtnDown(x, y);
}

// OFFSET: 0x0081C080
// FUNCTION: fn_10199
void UIRuneSystemTab::OnLBtnDown(int x, int) {
  if (!this->parent) {
    return;
  }

  const int tabWidth = this->geometry.width / this->m_count;
  int index = x / tabWidth;
  index = index > 0 ? index : 0;
  index = index < this->m_count - 1 ? index : this->m_count - 1;

  if (index < 3 && this->geometry.state != index) {
    this->geometry.state = index;
    this->Invalidate();
    this->parent->SendMsg(this, UM_TAB, this->geometry.state, 0, 0, 0);
  }
}

// OFFSET: 0x0081C0E0
// FUNCTION: fn_10200
void UIRuneSystemWnd::OnLBtnDown(int, int) {
}

// OFFSET: 0x0081C0F0
// FUNCTION: fn_10201
void UIRuneSystem_tagListWnd::OnLBtnDown(int x, int) {
  const int index = this->TagIndexAt(x);
  if (index > -1 && CRuneSystemMgr::GetInstance()->GetTagCount() > index) {
    CTagData* tag = CRuneSystemMgr::GetInstance()->GetTagByIndex(index);
    if (tag) {
      CRuneSystemMgr::GetInstance()->SetSelectTag(tag->m_id);
      CRuneSystemMgr::GetInstance()->SendRequest(ID_CZ_RUNE_REQ_TAG_INFO, nullptr, -1);
      this->parent->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
      this->Invalidate();
    }
  }
}

// OFFSET: 0x0081C190
// FUNCTION: fn_10202
void UIRuneSetReWard::OnLBtnUp(int x, int y) {
  if (this->m_state == RUNE_SET_REWARD_CLAIMABLE) {
    UIBitmapButton::OnLBtnUp(x, y);
    return;
  }

  if (this->m_state == RUNE_SET_REWARD_CLAIMED) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_COMPLETE)), 0xFF, 0, 0, 0);
  }
  if (this->m_state == RUNE_SET_REWARD_EMPTY) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_EMPTY)), 0xFF, 0, 0, 0);
  }

  if (this == g_windowMgr.Capture()) {
    g_windowMgr.ReleaseCapture();
  }
}

// OFFSET: 0x0081C230
// FUNCTION: fn_10203
void UIDecomlist::OnMouseHover(int, int) {
}

// OFFSET: 0x0081C240
// FUNCTION: fn_10204
void UIEquipRuneSetWnd::OnMouseHover(int x, int y) {
  if (x >= 11 && x <= 36 && y >= 8 && y <= 27) {
    RuneSetData* runeSet = CRuneSystemMgr::GetInstance()->GetCurRuneSet();
    if (!runeSet) {
      return;
    }

    int screenX = 6;
    int screenY = -15;
    this->ToScreen(screenX, screenY);
    CMode* const mode = g_modeMgr.currentMode;
    if (!mode) {
      return;
    }

    mode->ShowTooltip(CRuneSystemMgr::GetInstance()->GetTag(runeSet->GetTagId())->m_name.c_str(), screenX, screenY, 0xFFFFFF, 0, 1);
    return;
  }

  if (x < 22 || this->geometry.width - 24 < x || y < 34 || this->geometry.height - 11 < y) {
    return;
  }

  RuneSetData* runeSet = CRuneSystemMgr::GetInstance()->GetCurRuneSet();
  if (!runeSet) {
    return;
  }

  const int column = (x - 22) / 40;
  if (x - column * 40 - 22 > 37 || runeSet->m_slots.size() <= static_cast<unsigned int>(column)) {
    return;
  }

  int screenX = column * 40 + 21;
  int screenY = 12;
  this->ToScreen(screenX, screenY);
  CMode* const mode = g_modeMgr.currentMode;
  if (!mode) {
    return;
  }

  RuneData* rune = runeSet->m_slots[column];
  if (!rune) {
    return;
  }
  mode->ShowTooltip(rune->GetName(), screenX, screenY, 0xFFFFFF, 0, 1);
}

// OFFSET: 0x0081C3D0
// FUNCTION: fn_10205
void UIRuneList::OnMouseHover(int, int) {
}

// OFFSET: 0x0081C3E0
// FUNCTION: fn_10206
void UIRuneSetList::OnMouseHover(int x, int y) {
  if (x < 19 || x > 256 || y < 25 || this->geometry.height - 10 < y) {
    return;
  }

  const int row = (y - 1) / this->m_itemHeight;
  const int cellY = y - row * this->m_itemHeight;
  if (cellY < 24 || cellY > 61) {
    return;
  }

  const int column = (x - 19) / 40;
  if (x - column * 40 - 19 > 37) {
    return;
  }

  RuneSetData* runeSet = dynamic_cast<RuneSetData*>(CRuneSystemMgr::GetInstance()->GetSelectedTagRune(0, this->position + row));
  if (!runeSet || runeSet->m_slots.size() <= static_cast<unsigned int>(column)) {
    return;
  }

  int screenX = column * 40 + 17;
  int screenY = row * this->m_itemHeight + 4;
  this->ToScreen(screenX, screenY);
  CMode* const mode = g_modeMgr.currentMode;
  if (!mode) {
    return;
  }

  RuneData* rune = runeSet->m_slots[column];
  if (!rune) {
    return;
  }
  mode->ShowTooltip(rune->GetName(), screenX, screenY, 0xFFFFFF, 0, 1);
}

// OFFSET: 0x0081C6F0
// FUNCTION: fn_10208
void UIRuneSet_Info::OnMouseHover(int x, int y) {
  if (!this->m_runeSet || !this->m_runeSet->GetActiveState()) {
    return;
  }

  for (unsigned int index = 0; index < this->m_runeSet->m_slots.size(); ++index) {
    if (g_runeSetSlotX[index] < x && g_runeSetSlotX[index] + 90 > x && g_runeSetSlotY[index] < y && g_runeSetSlotY[index] + 120 > y) {
      if (!this->m_runeSet->m_slots[index]) {
        break;
      }

      int screenX = g_runeSetSlotX[index] - 6;
      int screenY = g_runeSetSlotY[index] - 24;
      this->ToScreen(screenX, screenY);
      CMode* mode = g_modeMgr.currentMode;
      if (mode) {
        mode->ShowTooltip(this->m_runeSet->m_slots[index]->GetName(), screenX, screenY, 0xFFFFFF, 0, 1);
      }
    }
  }
}

// OFFSET: 0x0081C960
// FUNCTION: fn_10210
void UIRuneSystem_tagListWnd::OnMouseHover(int x, int) {
  const int index = this->TagIndexAt(x);
  if (index > -1 && CRuneSystemMgr::GetInstance()->GetTagCount() > index) {
    std::string name = CRuneSystemMgr::GetInstance()->GetTagByIndex(index)->m_name;
    if (!name.empty()) {
      int screenX = index * 24 + 19;
      int screenY = -18;
      this->ToScreen(screenX, screenY);
      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->ShowTooltip(name.c_str(), screenX, screenY, 0xFFFFFF, 0, 1);
      }
    }
  }
}

// OFFSET: 0x0081CBF0
// FUNCTION: fn_10212
void UIRuneSet_Info::OnProcess() {
  this->m_gauge->OnProcess();
}

// OFFSET: 0x0081CC00
// FUNCTION: fn_10213
void UIRuneSystemWnd::OnProcess() {
  switch (this->m_tab->geometry.state) {
  case RUNESYSTEM_TAB_RUNESET:
    this->m_runeSetInfo->OnProcess();
    break;
  case RUNESYSTEM_TAB_RUNE:
    this->m_runeInfo->OnProcess();
    break;
  case RUNESYSTEM_TAB_DECOMPOSE:
    this->m_runeDecom->OnProcess();
    break;
  }
}

// OFFSET: 0x0081CF10
// FUNCTION: fn_10217
void UIRuneSetList::OnWheel(int delta) {
  const int previous = this->position;
  int step[1] = {2 * (0 > delta) - 1};
  int next = previous + step[0];
  const int lower = next >= 0 ? next : 0;
  next = lower > this->maximum ? this->maximum : lower;
  this->position = next;
  if (previous != next) {
    this->Invalidate();
  }
}

// OFFSET: 0x0081D460
// FUNCTION: fn_10220
void UIRune_Info::UpdateActivation() {
  this->m_activeWnd->Show(WINDOW_HIDDEN);
  this->m_activateButton->Enable(0);
  if (this->m_rune && !this->m_rune->GetActiveState()) {
    this->m_activeWnd->Show(WINDOW_VISIBLE);
    this->m_activateButton->Enable(1);
    UIBitmapButton* button = this->m_activateButton;
    button->SetDisabled(!CRuneSystemMgr::GetInstance()->HasRequiredItems(this->m_rune->GetActivationItemListId()));
    button->Invalidate();
  }
  this->Invalidate();
}

// OFFSET: 0x0081E890
// FUNCTION: fn_50880
void UIRuneSetinfoList::UpdateScroll() {
  const int visible = (this->geometry.height - 60) / 15;
  const int total = static_cast<int>(this->m_lines.size());
  this->SetRange(std::max(total - visible, 0), visible, total);
  this->SetPosition(0);
}

// OFFSET: 0x0081D4F0
// FUNCTION: fn_50955
void UIRune_ViewInfo::UpdateGauge() {
  CRuneSystemMgr::GetInstance()->GetTag(-1)->UpdateActiveCount(1);
  const int total = CRuneSystemMgr::GetInstance()->GetTag(-1)->GetRuneCount(1);
  const int active = CRuneSystemMgr::GetInstance()->GetTag(-1)->m_activeCount[1];
  if (active == 0) {
    this->m_gauge->m_value = 0;
  } else {
    this->m_gauge->m_value = static_cast<int>(static_cast<float>(active) * 100.0f / static_cast<float>(total));
  }
  this->m_gauge->Invalidate();
  this->Invalidate();
}

// OFFSET: 0x0081D580
// FUNCTION: fn_10221
int UIRuneSetList::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t, std::intptr_t, std::intptr_t) {
  switch (message) {
  case UM_REFRESH:
    if (argument1 > 0 && this->total != argument1) {
      this->SetRange(std::max(argument1 - this->visible, 0), this->visible, argument1);
      this->SetPosition(0);
    }
    this->Invalidate();
    break;
  case UM_SELECT_ITEM:
    this->m_selected = argument1;
    this->Invalidate();
    break;
  }
  return 0;
}

// OFFSET: 0x0081D5F0
// FUNCTION: fn_10222
int UIRuneSetReWard::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SETINFO:
    if (argument1 >= 0 && argument1 < 3 && argument2) {
      this->m_texts[argument1] = reinterpret_cast<const char*>(argument2);
    }
    break;
  case UM_SETID:
    this->m_itemId = argument2;
    this->SetDisabled(1);
    if (argument2 == 0) {
      this->m_state = RUNE_SET_REWARD_EMPTY;
    } else {
      this->m_state = argument1;
      if (argument1 == RUNE_SET_REWARD_CLAIMABLE) {
        this->SetDisabled(0);
      }
    }
    this->Invalidate();
    break;
  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x0081DA20
// FUNCTION: fn_10224
int UIRuneSystemTab::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t, std::intptr_t, std::intptr_t) {
  switch (message) {
  case UM_SET_BITMAP:
    this->m_bitmapFormat = reinterpret_cast<const char*>(argument1);
    this->Invalidate();
    return 0;
  case UM_TAB:
    this->m_count = argument1;
    this->Invalidate();
    return 0;
  case UM_SETSTATE:
    this->geometry.state = argument1;
    this->Invalidate();
    this->parent->SendMsg(this, UM_TAB, this->geometry.state, 0, 0, 0);
    break;
  }

  return 0;
}

// OFFSET: 0x0081E520
// FUNCTION: fn_10227
int UIRuneSystem_tagListWnd::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t, std::intptr_t) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_PREV_PAGE:
      if (--this->m_firstTag < 0) {
        this->m_firstTag = 0;
      }
      this->Invalidate();
      break;
    case ID_NEXT_PAGE:
      ++this->m_firstTag;
      if (CRuneSystemMgr::GetInstance()->GetTagCount() < this->m_firstTag + 10) {
        --this->m_firstTag;
      }
      this->Invalidate();
      break;
    }
    break;
  case UM_RUNE_SELECT_TAB:
    this->Move(0, (argument1 == 0 ? argument2 : 0) + 44);
    break;
  }
  return 0;
}

// OFFSET: 0x0081E970
// FUNCTION: fn_10230
void UIRune_Decom::SelectDecomType(unsigned int type) {
  if (this->m_decomType > 1) {
    return;
  }

  if (this->m_decomType != type) {
    this->m_decomType = type;
    for (int index = 0; index < 2; ++index) {
      this->m_radioButtons[index]->SendMsg(nullptr, UM_SETSTATE, 1, 0, 0, 0);
    }
    this->m_radioButtons[this->m_decomType]->SendMsg(nullptr, UM_SETSTATE, 0, 0, 0, 0);
    this->m_decomList = CRuneSystemMgr::GetInstance()->GetDecomList(this->m_itemId, this->m_decomType);
    this->Invalidate();
  }

  {
    auto* const button = this->m_decomButton;
    button->SetDisabled(0);
    button->Invalidate();
  }
  if (this->m_decomType == 1 && static_cast<unsigned int>(CRuneSystemMgr::GetInstance()->GetDecomCount(1)) > this->m_ownedCount) {
    auto* const button = this->m_decomButton;
    button->SetDisabled(1);
    button->Invalidate();
  }
}

// OFFSET: 0x0081F090
// FUNCTION: fn_48863
void UIRuneSetList::SetScrollPosition(int value) {
  const int previous = this->position;
  const int next = value > this->maximum ? this->maximum : value;
  this->position = next;
  if (previous != next) {
    this->Invalidate();
  }
}

// OFFSET: 0x0081F230
// FUNCTION: fn_10233
void UIRuneSetList::Select(int index) {
  this->SetScrollPosition(index);
  this->m_selected = index;
  this->Invalidate();
}

// OFFSET: 0x00816470
// FUNCTION: fn_10163
void UIRuneSetinfoList::AddLine(std::string text, std::uint32_t color, bool bold) {
  const float centered =
    static_cast<float>(this->geometry.width - this->TextWidth(text.c_str(), text.size(), 0, 12, bold, 0)) *
    0.5f;
  const int x = static_cast<int>(std::max(0.0f, centered));
  RuneSetInfoLine line(text, color, bold, x);
  this->m_lines.push_back(line);
}

// OFFSET: 0x00816A40
// FUNCTION: fn_10167
void UIRuneSetinfoList::ClearLines() {
  this->m_lines.clear();
}

// OFFSET: 0x0081A100
// FUNCTION: fn_10183
void UIRuneSetinfoList::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset_desc.bmp"))), true);
  for (int row = 0; row < this->visible; ++row) {
    const int index = this->position + row;
    const int y = this->m_itemHeight * row + 30;
    if (index >= 0 && this->m_lines.size() > static_cast<unsigned int>(index)) {
      const RuneSetInfoLine& line = this->m_lines[index];
      this->DrawTextAt(line.x, y, line.text.c_str(), 0, 0, 12, line.color, line.bold, 0
      );
    }
  }
  this->DrawScrollBar(false);
}

// OFFSET: 0x0081EA50
// FUNCTION: fn_10231
void UIRuneSet_Info::RefreshDescription() {
  this->m_infoList->ClearLines();
  if (!this->m_runeSet) {
    return;
  }

  const int activeCount = this->m_runeSet->CountActiveSlots();
  for (int set = 1; set < 6; ++set) {
    const int count = set + 1;
    const int lineCount = static_cast<int>(this->m_runeSet->m_descriptions[set].size());
    if (lineCount == 0) {
      continue;
    }

    const bool reached = activeCount >= count;
    this->m_infoList->AddLine(FormatOwnedString(LookupMessage(MSI_RUNESYSTEM_RUNESET_DESC), count).c_str(), activeCount >= count ? 0xFF7B00 : 0xB0A29A, true);
    this->m_infoList->AddLine("", 0, false);
    for (int index = 0; index < lineCount; ++index) {
      this->m_infoList->AddLine(this->m_runeSet->m_descriptions[set][index].c_str(), reached ? 0 : 0xB0A29A, false);
    }
    this->m_infoList->AddLine("", 0, false);
  }

  this->m_infoList->UpdateScroll();
}

// OFFSET: 0x0081CF60
// FUNCTION: fn_10218
void UIRuneSet_Info::UpdateRewards() {
  for (UIRuneSetReWard* reward : this->m_rewards) {
    reward->SendMsg(this, UM_SETID, RUNE_SET_REWARD_EMPTY, 0, 0, 0);
  }

  if (this->m_runeSet && 0 != this->m_runeSet->m_reward.values[0]) {
    for (int index = 0; index < 7; ++index) {
      const std::int64_t itemId = this->m_runeSet->m_reward.values[index + 1];
      if (0 != itemId) {
        if (index < this->m_runeSet->m_rewardStep) {
          this->m_rewards[index]->SendMsg(this, UM_SETID, RUNE_SET_REWARD_CLAIMED, static_cast<std::intptr_t>(itemId), 0, 0);
        } else if (index == 0) {
          this->m_rewards[0]->SendMsg(
            this, UM_SETID, this->m_runeSet->GetActiveState() ? RUNE_SET_REWARD_CLAIMABLE : RUNE_SET_REWARD_LOCKED,
            static_cast<std::intptr_t>(itemId), 0, 0
          );
        } else {
          int state = RUNE_SET_REWARD_CLAIMABLE;
          if (index != 6 && this->m_runeSet->CountActiveSlots() <= index) {
            state = RUNE_SET_REWARD_LOCKED;
          } else if (this->m_runeSet->FindLastReward(index + 1) > this->m_runeSet->m_rewardStep) {
            state = RUNE_SET_REWARD_LOCKED;
          }
          this->m_rewards[index]->SendMsg(this, UM_SETID, state, static_cast<std::intptr_t>(this->m_runeSet->m_reward.values[index + 1]), 0, 0);
        }
      }
    }
  }
}

// OFFSET: 0x0081D0B0
// FUNCTION: fn_10219
void UIRuneSet_Info::Refresh() {
  this->m_activeWnd->Show(WINDOW_HIDDEN);
  this->m_activateButton->Enable(0);
  this->m_equipButton->Enable(0);
  this->m_unequipButton->Enable(0);
  this->m_tab->Show(WINDOW_HIDDEN);
  this->m_gauge->Show(WINDOW_HIDDEN);
  this->m_gradeText->Show(WINDOW_HIDDEN);
  this->m_gradeItems->Show(WINDOW_HIDDEN);
  this->m_gradeButton->Enable(0);
  this->m_infoList->Show(WINDOW_HIDDEN);
  for (UIRuneSetReWard* reward : this->m_rewards) {
    reward->Enable(0);
  }
  this->UpdateRewards();

  if (this->m_runeSet) {
    if (this->m_runeSet->GetActiveState()) {
      if (this->m_runeSet == CRuneSystemMgr::GetInstance()->GetCurRuneSet()) {
        this->m_unequipButton->Enable(1);
      } else {
        this->m_equipButton->Enable(1);
      }
    } else {
      this->m_activeWnd->Show(WINDOW_VISIBLE);
      this->m_activeWnd->Invalidate();
      this->m_activateButton->Enable(1);
      UIBitmapButton* button = this->m_activateButton;
      button->SetDisabled(!CRuneSystemMgr::GetInstance()->HasRequiredItems(this->m_runeSet->GetActivationItemListId()));
      button->Invalidate();
      UIRuneSystemTab* const tabButton = this->m_tab;
      tabButton->geometry.state = 0;
      tabButton->Invalidate();
      this->m_tab->Invalidate();
    }

    this->m_tab->Show(WINDOW_VISIBLE);
    const std::uint32_t tab = this->m_tab->geometry.state;
    if (tab == RUNESYSTEM_TAB_RUNE) {
      if (this->m_runeSet->m_reward.values[0] == 1) {
        for (int index = 0; index < this->m_runeSet->CountSlots(); ++index) {
          this->m_rewards[index]->Enable(1);
        }
        this->m_rewards[6]->Enable(1);
      }
    } else if (tab == RUNESYSTEM_TAB_DECOMPOSE) {
      if (this->m_runeSet->m_grade < 15) {
        this->m_gradeText->Show(WINDOW_VISIBLE);
        this->m_gauge->m_max = false;
      } else {
        this->m_gradeText->Show(WINDOW_HIDDEN);
        this->m_gauge->m_max = true;
      }
      this->m_gauge->m_value = CRuneSystemMgr::GetInstance()->GetGradeChance(this->m_runeSet);
      this->m_gauge->Show(WINDOW_VISIBLE);
      this->m_gauge->Invalidate();
      this->m_gradeText->Invalidate();

      if (this->m_runeSet->m_grade < 15) {
        this->m_gradeItems->Show(WINDOW_VISIBLE);
        UIRuneSystem_ActiveWnd* items = this->m_gradeItems;
        items->m_listId = this->m_runeSet->GetGradeItemListId();
        items->Invalidate();
        this->m_gradeItems->Invalidate();

        this->m_gradeButton->Enable(1);
        UIBitmapButton* const enabledButton = this->m_gradeButton;
        enabledButton->SetDisabled(0);
        enabledButton->Invalidate();
        if (CRuneSystemMgr::GetInstance()->GetCurRuneSet() && CRuneSystemMgr::GetInstance()->GetCurRuneSet()->IsSame(*this->m_runeSet)) {
          UIBitmapButton* const disabledButton = this->m_gradeButton;
          disabledButton->SetDisabled(1);
          disabledButton->Invalidate();
        }
        UIBitmapButton* button = this->m_gradeButton;
        button->SetDisabled(!CRuneSystemMgr::GetInstance()->HasRequiredItems(this->m_runeSet->GetGradeItemListId()));
        button->Invalidate();
      }
    } else {
      this->m_infoList->Show(WINDOW_VISIBLE);
      this->m_infoList->Invalidate();
    }
  }

  this->Invalidate();
}

// OFFSET: 0x0081F280
// FUNCTION: fn_10234
void UIRuneSystem_ActiveWnd::DrawCount(int x, int y, int count, int total, std::uint32_t color, int fontHeight) {
  const std::string text = FormatOwnedString("%d / %d", count, total);
  this->DrawTextAt(
    static_cast<int>(static_cast<float>(x) - static_cast<float>(this->TextWidth(text.c_str(), text.size(), 0, fontHeight, 0, 0)) * 0.5f), y,
    text.c_str(), 0, 0,
    fontHeight, color, 0, 0
  );
}

// OFFSET: 0x0081F360
// FUNCTION: fn_10235
void UIRuneSetList::DrawRuneIcon(int x, int y, const char* name, bool active) {
  this->DrawBitmap(
    x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\collection_stroke_small.bmp"))), false
  );
  const std::string icon = FormatOwnedString("유저인터페이스\\runesystem\\rune_icon\\%s.bmp", name);
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(icon.c_str())));
  this->DrawBitmap(x + 1, y + 1, bitmap, false);
  if (!active) {
    this->geometry.surface->Dim(x + 1, y + 1, bitmap->image.width, bitmap->image.height, 55);
  }
}

// OFFSET: 0x008166B0
// FUNCTION: fn_10165
void UIRuneSystemWnd::SelectTab() {
  for (int index = 0; index < 3; ++index) {
    UIRuneSetList* list = this->m_lists[index];
    if (list) {
      list->Show(this->m_tab->geometry.state == static_cast<std::uint32_t>(index));
    }
  }
  this->m_equipRuneSet->Show(this->m_tab->geometry.state == RUNESYSTEM_TAB_RUNESET);
  this->m_tagList->SendMsg(this, UM_RUNE_SELECT_TAB, this->m_tab->geometry.state, this->m_equipRuneSet->geometry.height, 0, 0);
  this->m_tagList->Show(WINDOW_VISIBLE);
  this->m_tagList->Invalidate();

  switch (this->m_tab->geometry.state) {
  case RUNESYSTEM_TAB_RUNESET:
    this->m_runeSetInfo->Show(WINDOW_VISIBLE);
    this->m_runeSetInfo->RefreshDescription();
    this->m_runeInfo->Show(WINDOW_HIDDEN);
    this->m_runeDecom->Show(WINDOW_HIDDEN);
    break;
  case RUNESYSTEM_TAB_RUNE:
    this->m_runeSetInfo->Show(WINDOW_HIDDEN);
    this->m_runeInfo->Show(WINDOW_VISIBLE);
    this->m_runeDecom->Show(WINDOW_HIDDEN);
    break;
  case RUNESYSTEM_TAB_DECOMPOSE: {
    this->m_runeSetInfo->Show(WINDOW_HIDDEN);
    this->m_runeInfo->Show(WINDOW_HIDDEN);
    this->m_runeDecom->Show(WINDOW_VISIBLE);
    this->m_tagList->Show(WINDOW_HIDDEN);
    const int count = CRuneSystemMgr::GetInstance()->UpdateOwnedDecomItems();
    this->m_lists[2]->SetRange(std::max(count - 10, 0), 10, count);
    break;
  }
  }

  this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
}

// OFFSET: 0x0081E7F0
// FUNCTION: fn_10229
int UIRune_Info::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_COMMAND:
    if (argument1 == RUNE_BUTTON_ACTIVATE && (!this->parent || this->parent->SendMsg(this, UM_SET_DISABLE, 3000, 0, 0, 0) != 0) && this->m_rune) {
      CRuneSystemMgr::GetInstance()->SendRequest(ID_CZ_RUNE_REQ_ACTIVATE, this->m_rune, -1);
    }
    [[fallthrough]];
  case UM_REFRESH:
    this->m_activeWnd->Invalidate();
    this->m_activateButton->Invalidate();
    this->UpdateActivation();
    break;
  }

  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x0081CC40
// FUNCTION: fn_10214
void UIRuneSetReWard::OnRBtnDown(int, int) {
  this->Invalidate();
  ITEM_INFO item;
  item.SetItemId(this->m_itemId);
  item.identified = 1;
  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
  if (window) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x0081CD10
// FUNCTION: fn_10215
void UIRuneSystem_ActiveWnd::OnRBtnDown(int x, int y) {
  if (this->m_listId == -1) {
    return;
  }

  const int index = this->HitTestItem(x, y);
  if (index <= -1) {
    return;
  }

  const std::pair<int, int> entry = CRuneSystemMgr::GetInstance()->GetItemListEntry(this->m_listId, index);
  if (entry.first) {
    ITEM_INFO item;
    item.SetItemId(entry.first);
    item.identified = 1;
    UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
    if (window) {
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x0081CE10
// FUNCTION: fn_10216
void UIRune_Decom::OnRBtnDown(int x, int y) {
  if (!this->m_decomList) {
    return;
  }

  const int index = this->HitTestItem(x, y);
  if (index != -1) {
    ITEM_INFO item;
    item.identified = 1;
    item.SetItemId((*this->m_decomList)[index].m_itemId);
    UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
    if (window) {
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x0081AC30
// FUNCTION: fn_10189
void UIRuneSystem_Decom_RadioBtn::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->checkedBitmap.empty() || this->uncheckedBitmap.empty() || this->m_disabledBitmap.empty()) {
    return;
  }

  std::uint32_t color = this->textColor;
  CBitmapRes* bitmap;
  if (this->enabled == 0) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_disabledBitmap.c_str())));
    color = 0xECD5C4;
  } else {
    bitmap =
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->geometry.state == 0 ? this->checkedBitmap.c_str() : this->uncheckedBitmap.c_str())));
  }

  if (bitmap) {
    this->DrawBitmap(0, static_cast<int>((this->geometry.height - bitmap->image.height) * 0.5f), bitmap, true);
  }
  if (!this->text.empty()) {
    const int textHeight = this->TextHeight(this->text.c_str(), 0, 0, this->fontHeight, 0, 0);
    this->DrawTextAt(bitmap->image.width + 3, static_cast<int>((this->geometry.height - textHeight) * 0.5f), this->text.c_str(), 0, 0,
      this->fontHeight, color, 0, 0
    );
  }
}

// OFFSET: 0x0081A280
// FUNCTION: fn_10185
void UIRuneSystemWnd::Paint() {
  this->DrawBitmap(
    0, 16, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(FormatOwnedString("유저인터페이스\\runesystem\\bg_left_title.bmp").c_str()))),
    false
  );
  this->DrawBitmap(
    0, this->geometry.height - 36,
    static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(FormatOwnedString("유저인터페이스\\runesystem\\bg_left_down.bmp").c_str()))), false
  );
  this->DrawTitleBar(true, LookupMessage(MSI_RUNESYSTEM_TITLE), 0);
}

// OFFSET: 0x0081E3F0
// FUNCTION: fn_10226
int UIRuneSystem_DecomResultWnd::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t, std::intptr_t, std::intptr_t) {
  switch (message) {
  case UM_SETSTATE: {
    const RuneDecomResultPacket* packet = reinterpret_cast<const RuneDecomResultPacket*>(argument1);
    this->m_total = 0;
    for (int index = 0; index < 8; ++index) {
      this->m_itemIds[index] = packet->itemIds[index];
      this->m_counts[index] = packet->counts[index];
      this->m_total += this->m_counts[index];
    }
    this->Invalidate();
    break;
  }
  case UM_COMMAND:
    if (argument1 == ID_OK) {
      g_windowMgr.CloseWindow(WID_RUNESYSTEM_DECOMRESULTWND);
    }
    break;
  }
  return 0;
}

// OFFSET: 0x00818880
// FUNCTION: fn_10176
void UIDecomlist::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_decom_list.bmp"))), true);
  if (CRuneSystemMgr::GetInstance()->GetOwnedDecomItemCount() == 0) {
    this->DrawBitmap(56, 175, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\decom_empty.bmp"))), true);
    return;
  }

  for (int row = 0; row < this->visible; ++row) {
    const int index = this->position + row;
    const int itemId = CRuneSystemMgr::GetInstance()->GetOwnedDecomItem(index);
    if (!itemId) {
      continue;
    }

    const int rowHeight = this->m_itemHeight;
    const int selected = index == this->m_selected;
    const int y = rowHeight * row + 4;
    const std::string background = FormatOwnedString("유저인터페이스\\runesystem\\list_decom_item_1_%d.bmp", selected);
    this->DrawBitmap(0, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(background.c_str()))), true);

    ITEM_INFO item = g_session.LookupClientItem(itemId, 0);
    char text[128] = {};
    g_session.IconPath(item.itemId.c_str(), text, 1);
    CBitmapRes* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(text)));
    if (!icon) {
      icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\item\\사과.bmp")));
    }
    this->DrawBitmap(19, y + 5, icon, true);

    std::memset(text, 0, sizeof(text));
    int capacity = sizeof(text);
    item.GetIdDisplayName(text, capacity, 0);
    this->DrawTextAt(57, y + 8, text, 0, 0, 13, 0, 0, 0);
    this->DrawTextAt(58, y + 28, FormatOwnedString("%d", item.quantity).c_str(), 0, 0, 13, 0, 0, 0);
  }
  this->DrawScrollBar(false);
}

// OFFSET: 0x00818B90
// FUNCTION: fn_10177
void UIEquipRuneSetWnd::Paint() {
  RuneSetData* runeSet = CRuneSystemMgr::GetInstance()->GetCurRuneSet();
  if (!runeSet) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeequip_empty.bmp"))), false);
    return;
  }

  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeequip.bmp"))), false);
  for (unsigned int index = 0; index < runeSet->m_slots.size(); ++index) {
    const int x = index * 40 + 25;
    RuneData* rune = runeSet->m_slots[index];
    if (!rune) {
      continue;
    }

    const std::string name = FormatOwnedString("유저인터페이스\\runesystem\\rune_icon\\%s.bmp", rune->GetResName());
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(name.c_str())));
    if (bitmap) {
      this->DrawBitmap(x, 35, bitmap, false);
      if (!runeSet->m_slots[index]->GetActiveState()) {
        this->geometry.surface->Dim(x, 35, bitmap->image.width, bitmap->image.height, 55);
      }
    }
  }

  int titleX = 37;
  if (runeSet->m_grade) {
    const std::string grade = FormatOwnedString("+%d", runeSet->m_grade);
    this->DrawTextAt(37, 12, grade.c_str(), 0, 0, 13, 0xFCDDE5, 1, 0);
    this->DrawTextAt(37, 11, grade.c_str(), 0, 0, 13, 0xFF7E00, 1, 0);
    titleX = runeSet->m_grade > 9 ? 62 : 55;
  }

  titleX += 2;
  const std::string title = FormatOwnedString(LookupMessage(MSI_RUNESYSTEM_RUNESET_TITLE), runeSet->GetName());
  this->DrawTextAt(titleX, 12, title.c_str(), 0, 0, 13, 0xFCDEE6, 1, 0);
  this->DrawTextAt(titleX, 11, title.c_str(), 0, 0, 13, 0x864D43, 1, 0);
  const std::string tag = FormatOwnedString("유저인터페이스\\runesystem\\tag\\bt_tag_%d_equip.bmp", runeSet->GetTagId());
  this->DrawBitmap(9, 6, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(tag.c_str()))), false);
}

// OFFSET: 0x00818EB0
// FUNCTION: fn_10178
void UIGage_Circle::Paint() {
  if (this->m_max) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_maxBitmap.c_str()))), false);
    return;
  }

  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_fullBitmap.c_str()))), false);
  CBitmapRes* empty = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(this->m_emptyBitmap.c_str())));
  this->DrawBitmapRegion(
    0, 0, empty, true, false, 0, 0, empty->image.width,
    static_cast<int>((1.0f - static_cast<float>(this->m_value) * 0.00001f) * static_cast<float>(empty->image.height))
  );

  const std::string text = FormatOwnedString("%.2f%%", static_cast<double>(static_cast<float>(this->m_value) * 0.001f));
  const int x = static_cast<int>(static_cast<float>(this->geometry.width - this->TextWidth(text.c_str(), text.size(), 0, 12, 0, 0)) * 0.5f);
  this->DrawTextAt(x, this->m_textY, text.c_str(), 0, 0, 12, 0xFFFFFF, 1, 0);
}

// OFFSET: 0x00819090
// FUNCTION: fn_10179
void UIRuneList::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_rune_list.bmp"))), true);
  for (int row = 0; row < 9; ++row) {
    const int index = this->position + row;
    RuneData* rune = CRuneSystemMgr::GetInstance()->GetSelectedTagRune(1, index);
    if (!rune) {
      continue;
    }

    const int y = this->m_itemHeight * row + 1;
    const int active = rune->IsActive();
    const std::string background = FormatOwnedString("유저인터페이스\\runesystem\\list_rune_item_%d_%d.bmp", active, index == this->m_selected);
    this->DrawBitmap(0, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(background.c_str()))), true);
    this->DrawRuneIcon(18, y + 6, rune->GetResName(), active);
    const std::string name = FormatOwnedString(LookupMessage(MSI_RUNESYSTEM_RUNE_TITLE), rune->GetName());
    this->DrawTextAt(62, y + 9, name.c_str(), 0, 0, 12, 0, 0, 0);
  }
  this->DrawScrollBar(true);
}

// OFFSET: 0x00819240
// FUNCTION: fn_10180
void UIRuneSetList::Paint() {
  this->ClearSurface(0xFF00FF);
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset_list.bmp"))), true);
  if (!CRuneSystemMgr::GetInstance()->GetTag(-1)->m_locked) {
    this->DrawBitmap(57, 100, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\loding.bmp"))), false);
    return;
  }

  for (int row = 0; row < 5; ++row) {
    const int index = this->position + row;
    RuneSetData* runeSet = dynamic_cast<RuneSetData*>(CRuneSystemMgr::GetInstance()->GetSelectedTagRune(0, index));
    if (!runeSet) {
      continue;
    }

    const int active = runeSet->IsActive();
    const int itemHeight = this->m_itemHeight;
    const int selected = index == this->m_selected;
    const int y = row * itemHeight + 1;
    const std::string background = FormatOwnedString("유저인터페이스\\runesystem\\list_runeset_item_%d_%d.bmp", active, selected);
    this->DrawBitmap(0, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(background.c_str()))), true);
    for (unsigned int slot = 0; slot < runeSet->m_slots.size(); ++slot) {
      if (runeSet->m_slots[slot]) {
        const int iconX = this->m_slotSpacing * slot + 20;
        const int iconY = y + 25;
        this->DrawRuneIcon(iconX, iconY, runeSet->m_slots[slot]->GetResName(), runeSet->m_slots[slot]->IsActive());
      }
    }

    const std::string title = FormatOwnedString(LookupMessage(MSI_RUNESYSTEM_RUNESET_TITLE), runeSet->GetName());
    const int titleWidth = this->TextWidth(title.c_str(), title.size(), 0, 12, 0, 0);
    int gradeWidth = 0;
    std::string grade;
    if (runeSet->m_grade) {
      grade = static_cast<const std::string&>(FormatOwnedString("+%d", runeSet->m_grade));
      gradeWidth = this->TextWidth(grade.c_str(), grade.size(), 0, 12, 0, 0);
    }

    int x = static_cast<int>(static_cast<float>(this->geometry.width - gradeWidth - titleWidth) * 0.5f);
    if (runeSet->m_grade) {
      this->DrawTextAt(x, y + 7, grade.c_str(), 0, 0, 12, 0xFF7E00, 0, 0);
      x += gradeWidth + 5;
    }
    this->DrawTextAt(x, y + 7, title.c_str(), 0, 0, 12, 0, 0, 0);
  }
  this->DrawScrollBar(true);
}
// OFFSET: 0x0081C7F0
// FUNCTION: fn_10209
void UIRuneSystem_ActiveWnd::OnMouseHover(int x, int y) {
  if (this->m_listId == -1) {
    return;
  }

  const int index = this->HitTestItem(x, y);
  if (index <= -1) {
    return;
  }

  const std::pair<int, int> entry = CRuneSystemMgr::GetInstance()->GetItemListEntry(this->m_listId, index);
  if (!entry.first) {
    return;
  }

  ITEM_INFO item;
  item.SetItemId(entry.first);
  item.identified = 1;
  int tipX = index % 4 * 54 + 14;
  int tipY = -10;
  if (index > 3) {
    tipY = 44;
  }
  this->ToScreen(tipX, tipY);
  CMode* tooltip = g_modeMgr.currentMode;
  if (tooltip) {
    tooltip->ShowTooltip(item.DisplayName(0).c_str(), tipX, tipY, 0xFFFFFF, 0, 1);
  }
}

// OFFSET: 0x0081CA80
// FUNCTION: fn_10211
void UIRune_Decom::OnMouseHover(int x, int y) {
  if (!this->m_decomList) {
    return;
  }

  const int index = this->HitTestItem(x, y);
  if (index == -1) {
    return;
  }

  ITEM_INFO item;
  item.identified = 1;
  item.SetItemId((*this->m_decomList)[index].m_itemId);
  int tipX = index % 4 * 54 + 211;
  int tipY = index > 3 ? 387 : 333;
  this->ToScreen(tipX, tipY);
  CMode* tooltip = g_modeMgr.currentMode;
  if (tooltip) {
    tooltip->ShowTooltip(item.DisplayName(0).c_str(), tipX, tipY, 0xFFFFFF, 0, 1);
  }
}

// OFFSET: 0x0081A390
// FUNCTION: fn_10186
void UIRuneSystem_ActiveWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->m_listId == -1) {
    return;
  }

  CBitmapRes* blue = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\iconslot_blue.bmp")));
  CBitmapRes* red = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\iconslot_red.bmp")));
  for (int row = 0; row < this->m_rows; ++row) {
    for (int column = 0; column < this->m_columns; ++column) {
      const int x = column * 54 + 18;
      const int y = row * 54 + 11;
      this->DrawBitmap(x, y, blue, true);
      const std::pair<int, int> entry = CRuneSystemMgr::GetInstance()->GetItemListEntry(this->m_listId, this->m_columns * row + column);
      if (!entry.first) {
        continue;
      }

      ITEM_INFO item;
      item.identified = 1;
      item.SetItemId(entry.first);
      char path[128] = {};
      g_session.IconPath(item.itemId.c_str(), path, 1);
      CBitmapRes* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path)));
      if (!icon) {
        icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\item\\사과.bmp")));
      }

      ITEM_INFO owned = g_session.LookupClientItem(entry.first, 0);
      const bool lacking = entry.second > owned.quantity;
      owned.identified = 1;
      this->DrawBitmap(x, y, lacking ? red : blue, true);
      if (icon) {
        this->DrawBitmap(x + 8, y + 4, icon, true);
      }
      this->DrawCount(x + 18, y + 39, std::min(owned.quantity, entry.second), entry.second, lacking ? 0xFF : 0x875F51, 10);
    }
  }
}

// OFFSET: 0x0081A6D0
// FUNCTION: fn_10187
void UIRuneSystem_DecomItemWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->m_listId == -1) {
    return;
  }

  for (int row = 0; row < this->m_rows; ++row) {
    for (int column = 0; column < this->m_columns; ++column) {
      const int x = column * 52 + 35;
      const int y = row * 69 + 51;
      const std::pair<int, int> entry = CRuneSystemMgr::GetInstance()->GetItemListEntry(this->m_listId, this->m_columns * row + column);
      if (!entry.first) {
        break;
      }

      ITEM_INFO item;
      item.identified = 1;
      item.SetItemId(entry.first);
      char path[128] = {};
      g_session.IconPath(item.itemId.c_str(), path, 1);
      CBitmapRes* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path)));
      if (!icon) {
        icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\item\\사과.bmp")));
      }

      ITEM_INFO owned = g_session.LookupClientItem(entry.first, 0);
      const bool lacking = entry.second > owned.quantity;
      owned.identified = 1;
      if (icon) {
        this->DrawBitmap(x - 9, y - 36, icon, true);
      }
      this->DrawCount(x, y, entry.second, owned.quantity, lacking ? 0xB4B4B4 : 0, 10);
    }
  }
}

// OFFSET: 0x0081A980
// FUNCTION: fn_10188
void UIRuneSystem_DecomResultWnd::Paint() {
  this->DrawBitmap(
    0, 0,
    static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(FormatOwnedString("유저인터페이스\\runesystem\\bg_decomResult_%d.bmp", this->m_total > 0).c_str()))),
    false
  );
  if (this->m_total == 0) {
    return;
  }

  for (int row = 0; row < 2; ++row) {
    for (int column = 0; column < 4; ++column) {
      const int index = row * 4 + column;
      const int x = column * 54 + 19;
      const int y = row * 54 + 77;
      if (!this->m_itemIds[index]) {
        continue;
      }

      ITEM_INFO item;
      item.SetItemId(this->m_itemIds[index]);
      item.identified = 1;
      char path[128] = {};
      g_session.IconPath(item.itemId.c_str(), path, 1);
      CBitmapRes* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path)));
      if (!icon) {
        icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\item\\사과.bmp")));
      }
      if (icon) {
        this->DrawBitmap(x + 8, y - 35, icon, true);
      }

      const std::string count = FormatOwnedString("%d", this->m_counts[index]);
      const int width = this->TextWidth(count.c_str(), count.size(), 0, 12, 0, 0);
      const int halfWidth = static_cast<int>(width * 0.5f);
      this->DrawTextAt(x - halfWidth + 19, y, count.c_str(), 0, 0, 12, 0, 0, 0);
    }
  }
}

// OFFSET: 0x0081AD80
// FUNCTION: fn_10190
void UIRuneSystem_tagListWnd::Paint() {
  const std::string background = FormatOwnedString("유저인터페이스\\runesystem\\bg_tag%d.bmp", (this->geometry.y == 44) + 1);
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(background.c_str()))), true);
  CBitmapRes* empty = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\tag\\bt_tag_bg.bmp")));
  for (int index = 0; index < this->m_visibleCount; ++index) {
    const int x = index * 27 + 22;
    CTagData* tag = CRuneSystemMgr::GetInstance()->GetTagByIndex(this->m_firstTag + index);
    if (!tag) {
      this->DrawBitmap(x, 4, empty, true);
      continue;
    }

    const std::string name =
      FormatOwnedString("유저인터페이스\\runesystem\\tag\\bt_tag_%d%s", tag->m_id, CRuneSystemMgr::GetInstance()->GetTag(-1) == tag ? "_1.bmp" : "_0.bmp");
    this->DrawBitmap(x, 4, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(name.c_str()))), true);
  }
}

// OFFSET: 0x0081B7C0
// FUNCTION: fn_10192
void UIRune_Info::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_main.bmp"))), true);
  if (!this->m_rune) {
    return;
  }

  ResourceMgr& resources = ResourceMgr::Instance();
  CBitmapRes* bitmap =
    static_cast<CBitmapRes*>(resources.Load(ResolveUiFileName(FormatOwnedString("유저인터페이스\\runesystem\\rune\\%s.bmp", this->m_rune->GetResName()).c_str())));
  if (this->m_rune->GetActiveState()) {
    this->DrawBitmap(225, 134, bitmap, true);
    this->DrawBitmap(214, 123, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\card_stone_frame.bmp"))), true);
  } else {
    this->DrawBitmap(221, 80, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\rune_edge_big.bmp"))), true);
    this->DrawBitmap(225, 84, bitmap, true);
    this->geometry.surface->Dim(225, 84, bitmap->image.width, bitmap->image.height, 55);
  }

  const std::string name = FormatOwnedString("%s의 룬 조각", this->m_rune->GetName());
  const int width = this->TextWidth(name.c_str(), name.size(), 0, 13, 1, 0);
  const int x = static_cast<int>(static_cast<float>(this->geometry.width - width) * 0.5f + 2.0f);
  this->DrawTextAt(x, 25, name.c_str(), 0, 0, 13, 0xFFF0E1, 1, 0);
  this->DrawTextAt(x - 1, 26, name.c_str(), 0, 0, 13, 0x864D43, 1, 0);
}

// OFFSET: 0x0081BA00
// FUNCTION: fn_10193
void UIRune_ViewInfo::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\View_bg_main.bmp"))), true);
  const int total = CRuneSystemMgr::GetInstance()->GetTag(-1)->GetRuneCount(1);
  const int active = CRuneSystemMgr::GetInstance()->GetTag(-1)->m_activeCount[1];
  const int center = static_cast<int>(static_cast<float>(this->m_gauge->geometry.width) * 0.5f + static_cast<float>(this->m_gauge->geometry.x));

  const std::string activeText = FormatOwnedString("%d", active);
  const int activeWidth = this->TextWidth(activeText.c_str(), activeText.size(), 0, 12, 0, 0);
  this->DrawTextAt(center - activeWidth - 7, 406, activeText.c_str(), 0, 0, 12, 0xFF7E00, 0, 0);
  const std::string totalText = FormatOwnedString("/ %d", active, total);
  this->DrawTextAt(center - 3, 406, totalText.c_str(), 0, 0, 12, 0, 0, 0);

  const std::string title = "수집 현황";
  const int titleWidth = this->TextWidth(title.c_str(), title.size(), 0, 13, 0, 0);
  this->DrawTextAt(static_cast<int>(261.0f - static_cast<float>(titleWidth) * 0.5f), 27, title.c_str(), 0, 0, 13, 0x864D43,
    1, 0
  );

  const std::string tagName = CRuneSystemMgr::GetInstance()->GetTag(-1)->m_name;
  const int tagWidth = this->TextWidth(tagName.c_str(), tagName.size(), 0, 13, 0, 0);
  this->DrawTextAt(static_cast<int>(261.0f - static_cast<float>(tagWidth) * 0.5f), 74, tagName.c_str(), 0, 0, 13, 0xDB632A,
    1, 0
  );
}

// OFFSET: 0x00814BC0
// FUNCTION: fn_10136
UIRuneSystemTab::UIRuneSystemTab() : UIWindow(0), m_count(4), m_bitmapFormat("유저인터페이스\\runesystem\\runesystam_tab_%d.bmp") {
  this->geometry.state = 0;
}

// OFFSET: 0x00815870
// FUNCTION: fn_51117
UIRuneSystemWnd::~UIRuneSystemWnd() {
  const RuneSystemOpenPacket packet = {ID_CZ_RUNE_UI_OPEN, false};
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x00814D40
// FUNCTION: fn_10137
UIRuneSystemWnd::UIRuneSystemWnd() : UIFrameWnd(0), m_requestCooldownEnd(0) {
  const RuneSystemOpenPacket packet = {ID_CZ_RUNE_UI_OPEN, true};
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x00815800
// FUNCTION: fn_49292
// OFFSET: 0x00815F00
// FUNCTION: fn_10152
UIRuneSetinfoList::~UIRuneSetinfoList() {
}

// OFFSET: 0x00815900
// FUNCTION: fn_49293
// OFFSET: 0x008160C0
// FUNCTION: fn_10155
UIRuneSystem_ActiveWnd::~UIRuneSystem_ActiveWnd() {
}

// OFFSET: 0x00814DE0
// FUNCTION: fn_10138
UIRuneSystem_ActiveWnd::UIRuneSystem_ActiveWnd() : UIWindow(0), m_columns(4), m_rows(2), m_listId(-1) {
}

// OFFSET: 0x00814E60
// FUNCTION: fn_50953
UIRuneSystem_DecomItemWnd::UIRuneSystem_DecomItemWnd() {
}

// OFFSET: 0x00814EE0
// FUNCTION: fn_10139
UIRuneSystem_DecomResultWnd::UIRuneSystem_DecomResultWnd()
    : UIFrameWnd(0), m_total(0) {
  UIBitmapButton* button = new UIBitmapButton();
  this->AddChild(button);
  button->SetBitmap("유저인터페이스\\runesystem\\bt_ok_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\runesystem\\bt_ok_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\runesystem\\bt_ok_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetBitmap("유저인터페이스\\runesystem\\bt_ok_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  button->CreateWithSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(static_cast<int>(static_cast<float>(240 - button->geometry.width) * 0.5f), 154);
  button->SetId(ID_OK);
  std::memset(this->m_itemIds, 0, sizeof(this->m_itemIds));
  std::memset(this->m_counts, 0, sizeof(this->m_counts));
}

// OFFSET: 0x00815020
// FUNCTION: fn_10140
UIRuneSystem_Decom_RadioBtn::UIRuneSystem_Decom_RadioBtn() : UIRadioBtn() {
}

// OFFSET: 0x008150A0
// FUNCTION: fn_10141
UIRuneSystem_tagListWnd::UIRuneSystem_tagListWnd()
    : UIWindow(0), m_firstTag(0), m_visibleCount(9) {
  this->m_rightButton = new UIBitmapButton();
  this->AddChild(this->m_rightButton);
  this->m_rightButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_right_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_rightButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_right_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_rightButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_right_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_rightButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_right_disable.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_rightButton->CreateWithSize(this->m_rightButton->BitmapWidth(), this->m_rightButton->BitmapHeight());
  this->m_rightButton->Move(267, 9);
  this->m_rightButton->SetId(ID_NEXT_PAGE);

  this->m_leftButton = new UIBitmapButton();
  this->AddChild(this->m_leftButton);
  this->m_leftButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_left_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_leftButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_left_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_leftButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_left_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_leftButton->SetBitmap("유저인터페이스\\runesystem\\bt_tag_left_disable.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_leftButton->CreateWithSize(this->m_leftButton->BitmapWidth(), this->m_leftButton->BitmapHeight());
  this->m_leftButton->Move(7, 9);
  this->m_leftButton->SetId(ID_PREV_PAGE);

  if (CRuneSystemMgr::GetInstance()->GetTagCount() < this->m_visibleCount) {
    UIBitmapButton* const rightButton = this->m_rightButton;
    rightButton->SetDisabled(1);
    rightButton->Invalidate();
    UIBitmapButton* const leftButton = this->m_leftButton;
    leftButton->SetDisabled(1);
    leftButton->Invalidate();
  }
}

// OFFSET: 0x008152B0
// FUNCTION: fn_10142
UIRune_Decom::UIRune_Decom() : UIWindow(0), m_itemName(""), m_itemImagePath("") {
  this->m_ownedCount = 0;
  this->m_decomList = nullptr;
  this->m_itemId = ITEMID_NONE;
  this->m_decomType = 0;
}

// OFFSET: 0x008153A0
// FUNCTION: fn_10143
UIRune_Info::UIRune_Info() : UIWindow(0), m_rune(nullptr) {
}

// OFFSET: 0x00815400
// FUNCTION: fn_50954
UIRune_ViewInfo::UIRune_ViewInfo() : UIWindow(0) {
}

// OFFSET: 0x0081D6B0
// FUNCTION: fn_10223
int UIRuneSet_Info::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_TAB:
    if (!this->m_runeSet) {
      break;
    }
    if (!this->m_runeSet->GetActiveState()) {
      UIRuneSystemTab* tab = this->m_tab;
      tab->geometry.state = 0;
      tab->Invalidate();
      g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_RUNE_UNACTIVEDESC), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    }
    this->Refresh();
    break;
  case UM_COMMAND:
    switch (argument1) {
    case ID_EQUIP:
      if (this->m_runeSet && (!this->parent || this->parent->SendMsg(this, UM_SET_DISABLE, 1500, 0, 0, 0) != 0)) {
        this->parent->SendMsg(this, UM_SELECT_ITEM, ID_EQUIP, reinterpret_cast<std::intptr_t>(this->m_runeSet), 0, 0);
      }
      break;
    case RUNE_BUTTON_UNEQUIP:
      if (!this->parent || this->parent->SendMsg(this, UM_SET_DISABLE, 1500, 0, 0, 0) != 0) {
        this->parent->SendMsg(this, UM_SELECT_ITEM, RUNE_BUTTON_UNEQUIP, 0, 0, 0);
      }
      break;
    case RUNE_BUTTON_REWARD_1:
    case RUNE_BUTTON_REWARD_2:
    case RUNE_BUTTON_REWARD_3:
    case RUNE_BUTTON_REWARD_4:
    case RUNE_BUTTON_REWARD_5:
    case RUNE_BUTTON_REWARD_6:
    case RUNE_BUTTON_REWARD_7:
      if (!this->m_runeSet->IsNextRewardStep(argument1 - RUNE_BUTTON_REWARD_1)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_REWARD_NOTMET)), 0xFF, 0, 0, 0);
      } else {
        CRuneSystemMgr::GetInstance()->SendRequest(ID_CZ_RUNESET_REQ_REWARD, this->m_runeSet, argument1 - RUNE_BUTTON_REWARD_1 + 1);
      }
      break;
    case RUNE_BUTTON_ACTIVATE:
      if (!this->m_runeSet) {
        g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_RUNE_RUNE_NULL), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else if (!this->parent || this->parent->SendMsg(this, UM_SET_DISABLE, 100, 0, 0, 0) != 0) {
        CRuneSystemMgr::GetInstance()->SendRequest(ID_CZ_RUNESET_REQ_ACTIVATE, this->m_runeSet, -1);
      }
      break;
    case RUNE_BUTTON_GRADE:
      if (!this->m_runeSet) {
        g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_RUNE_RUNE_NULL), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else if (!this->parent || this->parent->SendMsg(this, UM_SET_DISABLE, 100, 0, 0, 0) != 0) {
        CRuneSystemMgr::GetInstance()->SendRequest(ID_CZ_RUNESET_REQ_UPGRADE, this->m_runeSet, -1);
      }
      break;
    }
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN:
    this->m_infoList->ScrollBy(argument1);
    this->Invalidate();
    break;
  case UM_REFRESH:
    this->Refresh();
    break;
  }

  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x0081ED20
// FUNCTION: fn_10232
void UIRune_Decom::SetItem(int itemId) {
  ITEM_INFO item = g_session.LookupClientItem(itemId, 0);
  item.identified = 1;
  if (this->m_itemId != itemId) {
    this->m_itemId = itemId;
    this->m_itemName = item.DisplayName(0);

    std::string resource;
    if (IsItemCard(std::atoi(item.itemId.c_str()))) {
      const ItemCardName card = FindItemCardName(std::atoi(item.itemId.c_str()));
      resource = card.name;
    } else {
      resource = item.ResourceName();
    }

    this->m_itemImagePath = static_cast<const std::string&>(FormatOwnedString("유저인터페이스\\Illust\\%s.bmp", resource.c_str()));
    if (!ResourceMgr::Instance().Exists(this->m_itemImagePath.c_str())) {
      this->m_itemImagePath = static_cast<const std::string&>(FormatOwnedString("유저인터페이스\\cardbmp\\%s.bmp", resource.c_str()));
      if (!ResourceMgr::Instance().Exists(this->m_itemImagePath.c_str())) {
        this->m_itemImagePath = "";
      }
    }

    this->m_decomList = CRuneSystemMgr::GetInstance()->GetDecomList(this->m_itemId, this->m_decomType);
    this->Invalidate();
  }

  for (int index = 0; index < 2; ++index) {
    this->m_radioButtons[index]->Show(item.quantity != 0);
  }
  if (item.quantity) {
    if (this->m_ownedCount != static_cast<unsigned int>(item.quantity)) {
      this->m_ownedCount = item.quantity;
    }
    this->SelectDecomType(this->m_decomType);
  }
}

// OFFSET: 0x008184A0
// FUNCTION: fn_10175
void UIRune_ViewInfo::OnCreate(int, int) {
  this->m_gauge = new UIGage_Circle();
  this->AddChild(this->m_gauge);
  this->m_gauge->CreateWithSize(137, 127);
  this->m_gauge->Move(192, 247);
  this->m_gauge->m_textY = 92;
  this->m_gauge->m_value = 0;
  this->m_gauge->m_emptyBitmap = "유저인터페이스\\runesystem\\view_gage_empty.bmp";
  this->m_gauge->m_fullBitmap = "유저인터페이스\\runesystem\\view_gage_full.bmp";
  this->m_gauge->m_maxBitmap = "유저인터페이스\\runesystem\\view_gage_max.bmp";

  UIStaticText* title = new UIStaticText();
  this->AddChild(title);
  std::string text = "룬타블렛-룬도감";
  int width = this->TextWidth(text.c_str(), text.size(), 0, 12, 0, 0);
  int x = static_cast<int>(261.0f - static_cast<float>(width) * 0.5f);
  title->CreateWithSize(width + 10, 20);
  title->Move(x, 298);
  title->SetText(text.c_str(), 1);
  title->SetColor(0xFF, 0xFF, 0xFF);

  UIStaticText* rate = new UIStaticText();
  this->AddChild(rate);
  text = "수집률";
  width = this->TextWidth(text.c_str(), text.size(), 0, 12, 0, 0);
  x = static_cast<int>(261.0f - static_cast<float>(width) * 0.5f);
  rate->CreateWithSize(width + 10, 20);
  rate->Move(x, 315);
  rate->SetText(text.c_str(), 1);
  rate->SetColor(0xFF, 0xFF, 0xFF);
}

// OFFSET: 0x0081E5D0
// FUNCTION: fn_10228
int UIRune_Decom::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_RADIOBTN:
      this->SelectDecomType(argument2);
      break;
    case RUNE_BUTTON_DECOMPOSE:
      g_windowMgr.CloseWindow(WID_RUNESYSTEM_DECOMRESULTWND);
      if (
        !CRuneSystemMgr::GetInstance()->IsRequestPending() && (!this->parent || this->parent->SendMsg(this, UM_SET_DISABLE, 50, 0, 0, 0) != 0) &&
        this->m_ownedCount
      ) {
        if (static_cast<float>(g_session.m_weight) > static_cast<float>(g_session.m_maxWeight) * 0.7f ||
            g_session.GetNumInventoryItems() + g_session.CountDistinctEquippedItems() + g_session.CountDistinctCostumeItems() + 8 >=
              g_session.extraInventorySlots + 100) {
          g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_FAILED_ITEMCREATE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        } else {
          ITEM_INFO item = g_session.LookupClientItem(this->m_itemId, 0);
          const RuneDecomRequestPacket packet = {ID_CZ_RUNE_REQ_DECOMPOSE, item.GetItemId(), item.itemIndex, static_cast<int>(this->m_decomType + 1)};
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
          CRuneSystemMgr::GetInstance()->SetRequestPending(true);
        }
      }
      break;
    }
    break;
  case UM_REFRESH:
    this->SetItem(this->m_itemId);
    break;
  }

  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x00817EA0
// FUNCTION: fn_10173
void UIRune_Decom::OnCreate(int, int) {
  this->m_decomButton = new UIBitmapButton();
  this->AddChild(this->m_decomButton);
  this->m_decomButton->SetBitmap("유저인터페이스\\runesystem\\bt_decom_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_decomButton->SetBitmap("유저인터페이스\\runesystem\\bt_decom_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_decomButton->SetBitmap("유저인터페이스\\runesystem\\bt_decom_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_decomButton->SetBitmap("유저인터페이스\\runesystem\\bt_decom_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_decomButton->CreateWithSize(this->m_decomButton->BitmapWidth(), this->m_decomButton->BitmapHeight());
  this->m_decomButton->Move(258, 493);
  this->m_decomButton->SetId(RUNE_BUTTON_DECOMPOSE);

  int index = 0;
  for (int x = 221; x < 431; x += 105, ++index) {
    this->m_radioButtons[index] = new UIRuneSystem_Decom_RadioBtn();
    this->m_radioButtons[index]->CreateWithSize(104, 14);
    this->m_radioButtons[index]->Move(x, 339);
    const std::string text = FormatOwnedString(LookupMessage(MSI_DECOM_NUM), CRuneSystemMgr::GetInstance()->GetDecomCount(index));
    this->m_radioButtons[index]->SetText(text.c_str());
    this->m_radioButtons[index]->SendMsg(this, UM_SETSTATE, index, 0, 0, 0);
    this->m_radioButtons[index]->SetBitmaps("유저인터페이스\\runesystem\\btn_radio_on.bmp", "유저인터페이스\\runesystem\\btn_radio_off.bmp");
    this->m_radioButtons[index]->SetDisabledBitmap("유저인터페이스\\runesystem\\btn_radio_disable.bmp");
    this->m_radioButtons[index]->value = index;
    this->m_radioButtons[index]->Show(WINDOW_HIDDEN);
    this->AddChild(this->m_radioButtons[index]);
  }

  this->Reset();
}

// OFFSET: 0x008177C0
// FUNCTION: fn_10172
void UIRuneSystemWnd::OnCreate(int, int) {
  this->m_tab = new UIRuneSystemTab();
  this->AddChild(this->m_tab);
  this->m_tab->CreateWithSize(265, 26);
  this->m_tab->Move(9, 18);
  this->m_tab->Show(WINDOW_VISIBLE);
  const int top = this->m_tab->geometry.height + this->m_tab->geometry.y;

  this->m_equipRuneSet = new UIEquipRuneSetWnd();
  this->AddChild(this->m_equipRuneSet);
  this->m_equipRuneSet->CreateWithSize(283, 82);
  this->m_equipRuneSet->Move(0, top);

  this->m_tagList = new UIRuneSystem_tagListWnd();
  this->AddChild(this->m_tagList);
  this->m_tagList->CreateWithSize(283, 32);
  this->m_tagList->m_firstTag = 0;

  this->m_lists[0] = new UIRuneSetList();
  this->AddChild(this->m_lists[0]);
  UIRuneSetList* list = this->m_lists[0];
  list->Create(283, 345);
  this->m_lists[0]->Move(0, this->m_equipRuneSet->geometry.height + this->m_tagList->geometry.height + top);
  int count = CRuneSystemMgr::GetInstance()->GetTag(-1)->GetRuneCount(0);
  this->m_lists[0]->SetRange(std::max(count - 5, 0), 5, count);

  this->m_lists[1] = new UIRuneList();
  this->AddChild(this->m_lists[1]);
  list = this->m_lists[1];
  list->Create(283, 427);
  this->m_lists[1]->Move(0, this->m_tagList->geometry.height + top);
  count = CRuneSystemMgr::GetInstance()->GetTag(-1)->GetRuneCount(1);
  this->m_lists[1]->SetRange(std::max(count - 9, 0), 9, count);

  this->m_lists[2] = new UIDecomlist();
  this->AddChild(this->m_lists[2]);
  list = this->m_lists[2];
  list->Create(283, 459);
  this->m_lists[2]->Move(0, top);

  this->m_runeSetInfo = new UIRuneSet_Info();
  this->AddChild(this->m_runeSetInfo);
  this->m_runeSetInfo->CreateWithSize(627, 522);
  this->m_runeSetInfo->Move(283, 17);

  this->m_runeInfo = new UIRune_Info();
  this->AddChild(this->m_runeInfo);
  this->m_runeInfo->CreateWithSize(627, 522);
  this->m_runeInfo->Move(283, 17);

  this->m_runeDecom = new UIRune_Decom();
  this->AddChild(this->m_runeDecom);
  this->m_runeDecom->CreateWithSize(627, 522);
  this->m_runeDecom->Move(283, 17);

  this->AddCloseButton(LookupMessage(MSI_CLOSE), 0);
  this->SelectTab();
  g_session.CollectCardItems();
}

// OFFSET: 0x00816C70
// FUNCTION: fn_52270
void UIRuneSetList::ResetSelection() {
  this->m_selected = -1;
  this->SetScrollPosition(0);
  this->Invalidate();
}

// OFFSET: 0x00816CB0
// FUNCTION: fn_10171
void UIRuneSet_Info::OnCreate(int, int) {
  this->m_activeWnd = new UIRuneSystem_ActiveWnd();
  this->AddChild(this->m_activeWnd);
  this->m_activeWnd->CreateWithSize(230, 140);
  this->m_activeWnd->Move(70, 342);

  this->m_activateButton = new UIBitmapButton();
  this->AddChild(this->m_activateButton);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_activateButton->SetBitmap("유저인터페이스\\runesystem\\bt_active_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_activateButton->CreateWithSize(this->m_activateButton->BitmapWidth(), this->m_activateButton->BitmapHeight());
  this->m_activateButton->Move(111, 492);
  this->m_activateButton->SetId(RUNE_BUTTON_ACTIVATE);

  this->m_equipButton = new UIBitmapButton();
  this->AddChild(this->m_equipButton);
  this->m_equipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equip_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_equipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equip_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_equipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equip_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_equipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equip_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_equipButton->CreateWithSize(this->m_equipButton->BitmapWidth(), this->m_equipButton->BitmapHeight());
  this->m_equipButton->Move(111, 492);
  this->m_equipButton->SetId(ID_EQUIP);

  this->m_unequipButton = new UIBitmapButton();
  this->AddChild(this->m_unequipButton);
  this->m_unequipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equiptakeoff_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_unequipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equiptakeoff_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_unequipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equiptakeoff_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_unequipButton->SetBitmap("유저인터페이스\\runesystem\\bt_equiptakeoff_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_unequipButton->CreateWithSize(this->m_unequipButton->BitmapWidth(), this->m_unequipButton->BitmapHeight());
  this->m_unequipButton->Move(111, 492);
  this->m_unequipButton->SetId(RUNE_BUTTON_UNEQUIP);

  this->m_tab = new UIRuneSystemTab();
  this->AddChild(this->m_tab);
  this->m_tab->CreateWithSize(196, 26);
  this->m_tab->SendMsg(this->m_tab, UM_TAB, 3, 0, 0, 0);
  this->m_tab->Move(384, 1);
  this->m_tab->m_bitmapFormat = "유저인터페이스\\runesystem\\runeset_tab_%d.bmp";

  this->m_gauge = new UIGage_Circle();
  this->AddChild(this->m_gauge);
  this->m_gauge->CreateWithSize(137, 127);
  this->m_gauge->Move(433, 81);

  this->m_gradeText = new UIStaticText();
  this->AddChild(this->m_gradeText);
  this->m_gradeText->CreateWithSize(137, 127);
  const std::string gradeTitle = LookupMessage(MSI_RUNESYSTEM_RUNE_UPGRADEPER);
  this->m_gradeText->SetText(gradeTitle.c_str(), 1);
  this->m_gradeText->SetColor(0xFF, 0xFF, 0xFF);
  const int titleWidth = this->TextWidth(gradeTitle.c_str(), 0, 0, 12, 0, 0);
  const int titleX = static_cast<int>(500.0f - static_cast<float>(titleWidth) * 0.5f);
  this->m_gradeText->Move(titleX, 130);

  this->m_gradeItems = new UIRuneSystem_ActiveWnd();
  this->AddChild(this->m_gradeItems);
  this->m_gradeItems->CreateWithSize(230, 140);
  this->m_gradeItems->Move(381, 304);

  this->m_gradeButton = new UIBitmapButton();
  this->AddChild(this->m_gradeButton);
  this->m_gradeButton->SetBitmap("유저인터페이스\\runesystem\\bt_upgrade_nomal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_gradeButton->SetBitmap("유저인터페이스\\runesystem\\bt_upgrade_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->m_gradeButton->SetBitmap("유저인터페이스\\runesystem\\bt_upgrade_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_gradeButton->SetBitmap("유저인터페이스\\runesystem\\bt_upgrade_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_gradeButton->CreateWithSize(this->m_gradeButton->BitmapWidth(), this->m_gradeButton->BitmapHeight());
  this->m_gradeButton->Move(445, this->geometry.height - 65);
  this->m_gradeButton->SetId(RUNE_BUTTON_GRADE);

  this->m_infoList = new UIRuneSetinfoList();
  this->AddChild(this->m_infoList);
  UIRuneSetinfoList* infoList = this->m_infoList;
  infoList->Create(249, 402);
  this->m_infoList->Move(377, 72);
  this->m_infoList->ClearLines();

  const int rewardX[6] = {398, 486, 540, 540, 486, 398};
  const int rewardY[6] = {97, 122, 197, 290, 365, 391};
  const int rewardIds[6] = {RUNE_BUTTON_REWARD_1, RUNE_BUTTON_REWARD_2, RUNE_BUTTON_REWARD_3, RUNE_BUTTON_REWARD_4, RUNE_BUTTON_REWARD_5, RUNE_BUTTON_REWARD_6};
  for (int index = 0; index < 6; ++index) {
    this->m_rewards[index] = new UIRuneSetReWard();
    this->AddChild(this->m_rewards[index]);
    this->m_rewards[index]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_nomal.tga", BUTTON_STATE_NORMAL, 0);
    this->m_rewards[index]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_mouseon.tga", BUTTON_STATE_HOVER, 0);
    this->m_rewards[index]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_pressed.tga", BUTTON_STATE_PRESSED, 0);
    this->m_rewards[index]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_disabled.tga", BUTTON_STATE_DISABLED, 0);
    this->m_rewards[index]->CreateWithSize(this->m_rewards[index]->BitmapWidth(), this->m_rewards[index]->BitmapHeight());
    this->m_rewards[index]->SendMsg(this, UM_SETINFO, 0, reinterpret_cast<std::intptr_t>("유저인터페이스\\runesystem\\bt_reward_empty.tga"), 0, 0);
    this->m_rewards[index]->SendMsg(this, UM_SETINFO, 1, reinterpret_cast<std::intptr_t>("유저인터페이스\\runesystem\\bt_reward_complete.tga"), 0, 0);
    this->m_rewards[index]->SendMsg(this, UM_SETINFO, 2, reinterpret_cast<std::intptr_t>("유저인터페이스\\runesystem\\bt_reward_disabled_mouseon.tga"), 0, 0);
    this->m_rewards[index]->Move(rewardX[index], rewardY[index]);
    this->m_rewards[index]->SetId(rewardIds[index]);
    this->m_rewards[index]->SendMsg(this, UM_SETID, RUNE_SET_REWARD_EMPTY, 0, 0, 0);
  }

  this->m_rewards[6] = new UIRuneSetReWard();
  this->AddChild(this->m_rewards[6]);
  this->m_rewards[6]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_l_nomal.tga", BUTTON_STATE_NORMAL, 0);
  this->m_rewards[6]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_l_mouseon.tga", BUTTON_STATE_HOVER, 0);
  this->m_rewards[6]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_l_pressed.tga", BUTTON_STATE_PRESSED, 0);
  this->m_rewards[6]->SetBitmap("유저인터페이스\\runesystem\\bt_reward_l_disabled.tga", BUTTON_STATE_DISABLED, 0);
  this->m_rewards[6]->CreateWithSize(this->m_rewards[6]->BitmapWidth(), this->m_rewards[6]->BitmapHeight());
  this->m_rewards[6]->SendMsg(this, UM_SETINFO, 0, reinterpret_cast<std::intptr_t>("유저인터페이스\\runesystem\\bt_reward_l_empty.tga"), 0, 0);
  this->m_rewards[6]->SendMsg(this, UM_SETINFO, 1, reinterpret_cast<std::intptr_t>("유저인터페이스\\runesystem\\bt_reward_l_complete.tga"), 0, 0);
  this->m_rewards[6]->SendMsg(this, UM_SETINFO, 2, reinterpret_cast<std::intptr_t>("유저인터페이스\\runesystem\\bt_reward_l_disabled_mouseon.tga"), 0, 0);
  this->m_rewards[6]->Move(377, 207);
  this->m_rewards[6]->SetId(RUNE_BUTTON_REWARD_7);
  this->m_rewards[6]->SendMsg(this, UM_SETID, RUNE_SET_REWARD_EMPTY, 0, 0, 0);

  this->Refresh();
}

// OFFSET: 0x008196D0
// FUNCTION: fn_10182
void UIRuneSet_Info::Paint() {
  if (!this->m_runeSet) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_main.bmp"))), true);
    this->DrawBitmap(244, 183, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset.bmp"))), true);
    return;
  }

  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset_center.bmp"))), true);
  std::string path = FormatOwnedString("유저인터페이스\\runesystem\\runeset\\%s.bmp", this->m_runeSet->GetResName());
  CBitmapRes* runeSetBitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(path.c_str())));
  if (this->m_runeSet->GetActiveState()) {
    this->DrawBitmap(118, 191, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset.bmp"))), true);
    this->DrawBitmap(118, 191, runeSetBitmap, true);
    for (int slot = 0; slot < 6; ++slot) {
      if (!this->m_runeSet->m_slots[slot]) {
        this->DrawBitmap(
          g_runeSetSlotX[slot] - 3, g_runeSetSlotY[slot] - 3,
          static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\rune_empty.bmp"))), true
        );
        continue;
      }

      this->DrawBitmap(
        g_runeSetSlotX[slot] - 3, g_runeSetSlotY[slot] - 3,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\rune_edge.bmp"))), true
      );
      path = static_cast<const std::string&>(FormatOwnedString("유저인터페이스\\runesystem\\rune\\%s.bmp", this->m_runeSet->m_slots[slot]->GetResName()));
      CTexture* texture = g_texMgr.Load(path.c_str(), 0, false, true, false);
      if (texture) {
        const float scale = 90.0f / static_cast<float>(texture->Width());
        this->geometry.surface->DrawScaledSurface(
          g_runeSetSlotX[slot], g_runeSetSlotY[slot], 90, 120, texture, texture->Width(), texture->Height(), scale, scale, 0xFFFFFFFF, false, 0, 0, 0, 0
        );
        if (!this->m_runeSet->m_slots[slot]->GetActiveState()) {
          this->geometry.surface->Dim(g_runeSetSlotX[slot], g_runeSetSlotY[slot], 90, 120, 55);
        }
      }
    }
  } else {
    this->DrawBitmap(118, 149, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset.bmp"))), true);
    this->DrawBitmap(118, 149, runeSetBitmap, true);
  }

  const std::uint32_t tab = this->m_tab->geometry.state;
  if (tab == RUNESYSTEM_TAB_RUNESET) {
    this->DrawBitmap(
      377, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset_desc_title.bmp"))), true
    );
    this->DrawBitmap(
      377, this->geometry.height - 72,
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset_desc_down.bmp"))), true
    );
  } else if (tab == RUNESYSTEM_TAB_RUNE) {
    this->DrawBitmap(
      377, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset_reward.bmp"))), true
    );
    if (1 == this->m_runeSet->m_reward.values[0]) {
      const int rewardX[7] = {0, 417, 505, 559, 559, 505, 417};
      const int rewardY[7] = {0, 116, 141, 216, 309, 384, 410};
      const int count = this->m_runeSet->CountSlots();
      ITEM_INFO item;
      item.identified = 1;
      for (int index = 1; index <= std::min(count, 6); ++index) {
        const std::int64_t itemId = this->m_runeSet->m_reward.values[index];
        if (0 == itemId) {
          continue;
        }

        item.SetItemId(static_cast<int>(itemId));
        char iconPath[128] = {};
        g_session.IconPath(item.itemId.c_str(), iconPath, 1);
        CBitmapRes* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(iconPath)));
        if (icon) {
          this->DrawBitmap(rewardX[index], rewardY[index], icon, true);
        }
      }

      item.SetItemId(static_cast<int>(this->m_runeSet->m_reward.values[7]));
      const char* resource = item.ResourceName();
      const std::string collection = std::format("유저인터페이스\\collection\\{}.bmp", resource);
      this->DrawBitmap(392, 225, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(collection.c_str()))), true);
      if (0 != this->m_runeSet->m_reward.values[0]) {
        this->DrawTextAt(444, 48, LookupMessage(MSI_RUNESYSTEM_REWARD_TITLE), 0, 0, 13, 0xFFF0E1, 1, 0);
        this->DrawTextAt(444, 49, LookupMessage(MSI_RUNESYSTEM_REWARD_TITLE), 0, 0, 13, 0x864D43, 1, 0);
      }
    }
  } else {
    this->DrawBitmap(
      377, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_runeset_upgrade.bmp"))), true
    );
    if (this->m_runeSet->m_grade < 15) {
      const int failValue = CRuneSystemMgr::GetInstance()->GetGradeFailValue(this->m_runeSet);
      path = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_RUNESYSTEM_RUNE_FAILDESC), static_cast<float>(failValue) * 0.001f));
    } else {
      path = LookupMessage(MSI_RUNESYSTEM_RUNE_UPGRADEMAXDESC);
    }
    const int width = this->TextWidth(path.c_str(), path.size(), 0, 12, 0, 0);
    const int halfWidth = static_cast<int>(static_cast<float>(width) * 0.5f);
    this->DrawTextAt(501 - halfWidth, 259, path.c_str(), 0, 0, 12, 0, 0, 0);
  }

  const std::string title = FormatOwnedString(LookupMessage(MSI_RUNESYSTEM_RUNESET_TITLE), this->m_runeSet->GetName());
  const int titleWidth = this->TextWidth(title.c_str(), title.size(), 0, 13, 1, 0);
  int x = static_cast<int>(186.0f - static_cast<float>(titleWidth) * 0.5f);
  if (this->m_runeSet->m_grade) {
    x += this->m_runeSet->m_grade > 9 ? 13 : 10;
  }
  this->DrawTextAt(x, 25, title.c_str(), 0, 0, 13, 0xFFF0E1, 1, 0);
  this->DrawTextAt(x, 26, title.c_str(), 0, 0, 13, 0x864D43, 1, 0);
  if (this->m_runeSet->m_grade) {
    const std::string grade = FormatOwnedString("+%d", this->m_runeSet->m_grade);
    this->DrawTextAt(x - (this->m_runeSet->m_grade > 9 ? 5 : 0) - 20, 26, grade.c_str(), 0, 0, 12, 0xFFF0E1, 1, 0
    );
    this->DrawTextAt(x - (this->m_runeSet->m_grade > 9 ? 5 : 0) - 20, 27, grade.c_str(), 0, 0, 12, 0xEC720F, 1, 0
    );
  }
}

// OFFSET: 0x0081AF10
// FUNCTION: fn_10191
void UIRune_Decom::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_main.bmp"))), true);
  this->DrawBitmap(221, 142, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\rune_edge_big.bmp"))), true);
  if (!this->m_decomList || this->m_itemImagePath.empty()) {
    return;
  }

  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_main.bmp"))), true);
  this->DrawBitmap(221, 71, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\rune_edge_big.bmp"))), true);
  CTexture* texture = g_texMgr.Load(this->m_itemImagePath.c_str(), 0, false, true, false);
  if (texture) {
    const float scale = 180.0f / static_cast<float>(texture->Width());
    this->geometry.surface->DrawScaledSurface(225, 75, 180, 240, texture, texture->Width(), texture->Height(), scale, scale, 0xFFFFFFFF, false, 0, 0, 0, 0);
  }

  if (this->m_itemName.size()) {
    const int nameWidth = this->TextWidth(this->m_itemName.c_str(), this->m_itemName.size(), 0, 13, 0, 0);
    const int nameX = static_cast<int>(static_cast<float>(this->geometry.width - nameWidth) * 0.5f);
    this->DrawTextAt(nameX, 25, this->m_itemName.c_str(), 0, 0, 13, 0xFFF0E1, 1, 0);
    this->DrawTextAt(nameX - 1, 26, this->m_itemName.c_str(), 0, 0, 13, 0x864D43, 1, 0);
  }

  this->DrawBitmap(200, 329, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\bg_radio2.bmp"))), true);
  for (int row = 0; row < 2; ++row) {
    const int slotY = row * 54 + 369;
    const int y = row * 54 + 375;
    for (int column = 0; column < 4; ++column) {
      const int x = 216 + column * 54;
      const unsigned int index = row * 4 + column;
      this->DrawBitmap(
        x - 1, slotY, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\runesystem\\iconslot_yellow.bmp"))), true
      );
      if (this->m_decomList->size() <= index) {
        continue;
      }

      ITEM_INFO item;
      item.identified = 1;
      item.SetItemId(this->m_decomList->data()[index].m_itemId);
      char iconPath[128] = {};
      g_session.IconPath(item.itemId.c_str(), iconPath, 1);
      CBitmapRes* icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName(iconPath)));
      if (!icon) {
        icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\item\\사과.bmp")));
      }
      if (icon) {
        this->DrawBitmap(x + 7, y, icon, true);
      }

      const int percent = this->m_decomList->data()[index].m_percent;
      const int fraction = percent % 1000;
      const int whole = static_cast<int>(static_cast<float>(percent) * 0.001f);
      std::string text;
      if (fraction > 0) {
        int decimals = 3;
        if (fraction % 10 == 0) {
          decimals = 2;
          if (percent % 100 == 0) {
            decimals = 1;
          }
        }

        const double value = static_cast<float>(fraction) * 0.001f + static_cast<float>(whole);
        if (decimals == 1) {
          text += FormatOwnedString("%.1f", value);
        } else if (decimals == 2) {
          text += FormatOwnedString("%.2f", value);
        } else {
          text += FormatOwnedString("%.3f", value);
        }
      } else {
        text = static_cast<const std::string&>(FormatOwnedString("%d", whole));
      }
      text += "%";

      int width = this->TextWidth(text.c_str(), text.size(), 0, 12, 0, 0);
      this->DrawTextAt(x - width + 35, y + 19, text.c_str(), 0, 0, 12, 0xFFF7E7, 0, 0);
      this->DrawTextAt(x - width + 34, y + 18, text.c_str(), 0, 0, 12, 0x875F51, 0, 0);

      text =
        static_cast<const std::string&>(FormatOwnedString("%d ~ %d", this->m_decomList->data()[index].m_minCount, this->m_decomList->data()[index].m_maxCount));
      width = this->TextWidth(text.c_str(), text.size(), 0, 12, 0, 0);
      const int halfWidth = static_cast<int>(static_cast<float>(width) * 0.5f);
      this->DrawTextAt(x - halfWidth + 19, y + 35, text.c_str(), 0, 0, 11, 0x875F51, 0, 0);
    }
  }
}

// OFFSET: 0x00816910
// FUNCTION: fn_52271
void UIRuneSetList::Create(int width, int height) {
  this->vertical = 1;
  UIWindow::Resize(width, height);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x00816950
// FUNCTION: fn_48864
void UIRuneSystemWnd::PlayRewardEffect(int index) {
  const vector3d positions[7] = {{712.0f, 144.0f, 0.0f}, {799.0f, 169.0f, 0.0f}, {853.0f, 244.0f, 0.0f}, {853.0f, 337.0f, 0.0f},
                                 {799.0f, 412.0f, 0.0f}, {711.0f, 438.0f, 0.0f}, {712.0f, 290.0f, 0.0f}};
  const int effects[7] = {0x975, 0x975, 0x975, 0x975, 0x975, 0x975, 0x976};
  CEffectMgr* effectMgr = g_effectMgr;
  CEffect* effect = effectMgr->Spawn(g_session.m_aid, effects[index], vector3d(), 0, -1, 0, 0);
  if (effect) {
    effect->SetWindowOffset(positions[index], 1, WID_RUNESYSTEMWND);
  }
}

// OFFSET: 0x0081E8F0
// FUNCTION: fn_48865
void UIRuneSystemWnd::SetRequestCooldown(std::int64_t delay) {
  this->m_requestCooldownEnd = timeGetTime() + delay;
}

// OFFSET: 0x00816670
// FUNCTION: fn_48866
bool UIRuneSystemWnd::TryStartRequestCooldown(std::int64_t delay) {
  const std::int64_t now = timeGetTime();
  if (this->m_requestCooldownEnd < now) {
    this->m_requestCooldownEnd = now + delay;
    return true;
  }
  return false;
}

// OFFSET: 0x0081E920
// FUNCTION: fn_48867
void UIRune_Info::SetRune(RuneData* rune) {
  if (rune) {
    this->m_rune = rune;
    UIRuneSystem_ActiveWnd* activeWnd = this->m_activeWnd;
    activeWnd->m_listId = rune->GetActivationItemListId();
    activeWnd->Invalidate();
    this->UpdateActivation();
    this->Invalidate();
  }
}

// OFFSET: 0x0081F0C0
// FUNCTION: fn_48868
void UIRuneSet_Info::SetRuneSet(RuneSetData* runeSet) {
  if (!runeSet) {
    return;
  }

  this->m_runeSet = runeSet;
  UIRuneSystem_ActiveWnd* activeWnd = this->m_activeWnd;
  activeWnd->m_listId = runeSet->GetActivationItemListId();
  activeWnd->Invalidate();
  UIRuneSystem_ActiveWnd* gradeItems = this->m_gradeItems;
  gradeItems->m_listId = this->m_runeSet->GetGradeItemListId();
  gradeItems->Invalidate();
  this->RefreshDescription();
  const int slotCount = this->m_runeSet->CountSlots();
  const int activeCount = this->m_runeSet->CountActiveSlots();
  for (int index = 0; index < 7; ++index) {
    if (0 == this->m_runeSet->m_reward.values[0]) {
      this->m_rewards[index]->SendMsg(this, UM_SETID, RUNE_SET_REWARD_EMPTY, 0, 0, 0);
    }

    if (index < this->m_runeSet->m_rewardStep) {
      this->m_rewards[index]->SendMsg(this, UM_SETID, RUNE_SET_REWARD_CLAIMED, static_cast<int>(this->m_runeSet->m_reward.values[index + 1]), 0, 0);
    } else if (index == 0) {
      this->m_rewards[index]->SendMsg(
        this, UM_SETID, this->m_runeSet->GetActiveState() ? RUNE_SET_REWARD_CLAIMABLE : RUNE_SET_REWARD_LOCKED,
        static_cast<int>(this->m_runeSet->m_reward.values[index + 1]), 0, 0
      );
    } else if (index == 6) {
      this->m_rewards[index]->SendMsg(
        this, UM_SETID, slotCount == activeCount ? RUNE_SET_REWARD_CLAIMABLE : RUNE_SET_REWARD_LOCKED,
        static_cast<int>(this->m_runeSet->m_reward.values[index + 1]), 0, 0
      );
    } else {
      this->m_rewards[index]->SendMsg(
        this, UM_SETID, index < activeCount ? RUNE_SET_REWARD_CLAIMABLE : RUNE_SET_REWARD_LOCKED,
        static_cast<int>(this->m_runeSet->m_reward.values[index + 1]), 0, 0
      );
    }
  }
  this->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
}

// OFFSET: 0x0081DAB0
// FUNCTION: fn_10225
int UIRuneSystemWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_RUNE_REWARD_EFFECT:
    if (argument1 == RUNE_REWARD_EFFECT_PLAY) {
      this->PlayRewardEffect(argument2);
    }
    break;
  case UM_TEXT_LBTN_DblClk:
    if (CRuneSystemMgr::GetInstance()->GetSelectedTagRune(0, argument2)) {
      g_windowMgr.Confirm("보상을 지급 받으시겠습니까?", MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0);
    }
    break;
  case UM_SET_PRESSED:
    this->SetRequestCooldown(argument1);
    break;
  case UM_SET_DISABLE:
    return this->TryStartRequestCooldown(argument1);
  case UM_RUNE_SELECT_TAB: {
    UIRuneSystemTab* tab = this->m_tab;
    tab->geometry.state = argument1;
    tab->Invalidate();
    this->SelectTab();
    switch (argument1) {
    case RUNESYSTEM_TAB_RUNESET:
      if (CRuneSystemMgr::GetInstance()->GetSelectedTagRune(0, argument2)) {
        this->m_lists[0]->Select(argument2);
        this->SendMsg(this, UM_SELECT_ITEM, ID_ITEMS, argument2, 0, 0);
      }
      this->Invalidate();
      break;
    case RUNESYSTEM_TAB_RUNE: {
      unsigned int index = 0;
      if (CRuneSystemMgr::GetInstance()->FindRune(-1, 1, argument2, &index)) {
        this->m_lists[1]->Select(index);
        this->SendMsg(this, UM_SELECT_ITEM, ID_ITEMS, index, 0, 0);
      }
      this->Invalidate();
      break;
    }
    }
    break;
  }
  case UM_SELECT_ITEM:
    switch (argument1) {
    case ID_ITEMS:
      switch (this->m_tab->geometry.state) {
      case RUNESYSTEM_TAB_RUNESET: {
        RuneData* rune = argument2 == -1 ? CRuneSystemMgr::GetInstance()->GetCurRuneSet() : CRuneSystemMgr::GetInstance()->GetSelectedTagRune(0, argument2);
        if (!rune) {
          break;
        }

        {
          UIRuneSet_Info* info = this->m_runeSetInfo;
          RuneSetData* runeSet = static_cast<RuneSetData*>(rune);
          if (runeSet) {
            info->m_runeSet = runeSet;
            UIRuneSystem_ActiveWnd* activeWnd = info->m_activeWnd;
            activeWnd->m_listId = runeSet->GetActivationItemListId();
            activeWnd->Invalidate();
            UIRuneSystem_ActiveWnd* gradeItems = info->m_gradeItems;
            gradeItems->m_listId = info->m_runeSet->GetGradeItemListId();
            gradeItems->Invalidate();
            info->RefreshDescription();
            const int slotCount = info->m_runeSet->CountSlots();
            const int activeCount = info->m_runeSet->CountActiveSlots();
            for (int index = 0; index < 7; ++index) {
              if (0 == info->m_runeSet->m_reward.values[0]) {
                info->m_rewards[index]->SendMsg(info, UM_SETID, RUNE_SET_REWARD_EMPTY, 0, 0, 0);
              }

              if (index < info->m_runeSet->m_rewardStep) {
                info->m_rewards[index]->SendMsg(info, UM_SETID, RUNE_SET_REWARD_CLAIMED, static_cast<int>(info->m_runeSet->m_reward.values[index + 1]), 0, 0);
              } else if (index == 0) {
                info->m_rewards[index]->SendMsg(
                  info, UM_SETID, info->m_runeSet->GetActiveState() ? RUNE_SET_REWARD_CLAIMABLE : RUNE_SET_REWARD_LOCKED,
                  static_cast<int>(info->m_runeSet->m_reward.values[index + 1]), 0, 0
                );
              } else if (index == 6) {
                info->m_rewards[index]->SendMsg(
                  info, UM_SETID, slotCount == activeCount ? RUNE_SET_REWARD_CLAIMABLE : RUNE_SET_REWARD_LOCKED,
                  static_cast<int>(info->m_runeSet->m_reward.values[index + 1]), 0, 0
                );
              } else {
                info->m_rewards[index]->SendMsg(
                  info, UM_SETID, index < activeCount ? RUNE_SET_REWARD_CLAIMABLE : RUNE_SET_REWARD_LOCKED,
                  static_cast<int>(info->m_runeSet->m_reward.values[index + 1]), 0, 0
                );
              }
            }
            info->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
          }
        }
        this->m_runeSetInfo->Invalidate();
        break;
      }
      case RUNESYSTEM_TAB_RUNE: {
        RuneData* rune = CRuneSystemMgr::GetInstance()->GetSelectedTagRune(1, argument2);
        this->m_runeInfo->SetRune(rune);
        this->m_runeInfo->Invalidate();
        break;
      }
      case RUNESYSTEM_TAB_DECOMPOSE:
        this->m_runeDecom->SetItem(CRuneSystemMgr::GetInstance()->GetOwnedDecomItem(argument2));
        this->m_runeDecom->Invalidate();
        break;
      }
      this->Invalidate();
      break;
    case ID_EQUIP:
      if (CRuneSystemMgr::GetInstance()->GetCurRuneSet()) {
        g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_EQUIP_PUTERR), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else if (!argument2) {
        g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_EQUIP_NOTPUT), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else {
        RuneData* rune = reinterpret_cast<RuneData*>(argument2);
        RuneSetEquipPacket packet;
        packet.id = ID_CZ_RUNESET_REQ_EQUIP;
        packet.runeId = static_cast<int>(rune->GetId());
        packet.tagId = static_cast<std::uint16_t>(rune->GetTagId());
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      }
      break;
    case RUNE_BUTTON_UNEQUIP: {
      RuneSetData* runeSet = CRuneSystemMgr::GetInstance()->GetCurRuneSet();
      if (!runeSet) {
        g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_EQUIP_NOT), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else if (g_windowMgr.Confirm(LookupMessage(MSI_RUNESYSTEM_EQUIP_OUT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) != ID_NO) {
        RuneSetEquipPacket packet;
        packet.id = ID_CZ_RUNESET_REQ_EQUIP;
        packet.tagId = static_cast<std::uint16_t>(runeSet->GetTagId());
        packet.runeId = 0;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      }
      break;
    }
    }
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN:
    if (this->m_lists[this->m_tab->geometry.state]) {
      this->m_lists[this->m_tab->geometry.state]->ScrollBy(argument1);
      this->Invalidate();
    }
    break;
  case UM_TAB:
    g_windowMgr.CloseWindow(WID_RUNESYSTEM_DECOMRESULTWND);
    this->SelectTab();
    break;
  case UM_COMMAND:
    if (argument1 == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_RUNESYSTEMWND);
    }
    break;
  case UM_REFRESH: {
    UIRuneSetList* list = this->m_lists[this->m_tab->geometry.state];
    if (!list) {
      break;
    }

    list->Invalidate();
    switch (this->m_tab->geometry.state) {
    case RUNESYSTEM_TAB_RUNESET:
      this->m_equipRuneSet->Invalidate();
      this->m_runeSetInfo->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
      this->m_lists[0]->SendMsg(this, UM_REFRESH, CRuneSystemMgr::GetInstance()->GetTag(-1)->GetRuneCount(0), 0, 0, 0);
      break;
    case RUNESYSTEM_TAB_RUNE:
      this->m_runeInfo->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
      this->m_lists[1]->SendMsg(this, UM_REFRESH, CRuneSystemMgr::GetInstance()->GetTag(-1)->GetRuneCount(1), 0, 0, 0);
      break;
    case RUNESYSTEM_TAB_DECOMPOSE: {
      const int count = CRuneSystemMgr::GetInstance()->UpdateOwnedDecomItems();
      UIRuneSetList* decomList = this->m_lists[2];
      if (decomList->total != count) {
        decomList->SetRange(std::max(count - 10, 0), 10, count);
        decomList = this->m_lists[2];
        decomList->m_selected = -1;
        const int previous = decomList->position;
        const int next = 0 > decomList->maximum ? decomList->maximum : 0;
        decomList->position = next;
        if (previous != next) {
          decomList->Invalidate();
        }
        decomList->Invalidate();
        this->m_runeDecom->Reset();
      } else {
        this->m_runeDecom->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
      }
      break;
    }
    }
    this->Invalidate();
    break;
  }
  }

  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x00814330
// FUNCTION: fn_52351
RuneSetInfoLine::RuneSetInfoLine(std::string value, std::uint32_t lineColor, bool lineBold, int lineX) {
  this->bold = lineBold;
  this->color = lineColor;
  this->text = value;
  this->x = lineX;
}

// OFFSET: 0x008143D0
// FUNCTION: fn_52352
RuneSetInfoLine::RuneSetInfoLine() {
  this->bold = false;
  this->color = 0;
}

// OFFSET: 0x00814440
// FUNCTION: fn_10128
UIDecomlist::UIDecomlist() : UIRuneSetList() {
  this->m_itemHeight = 45;
}

// OFFSET: 0x008144E0
// FUNCTION: fn_10129
UIEquipRuneSetWnd::UIEquipRuneSetWnd() : UIWindow(0) {
}

// OFFSET: 0x00814540
// FUNCTION: fn_10130
UIGage_Circle::UIGage_Circle()
  : UIWindow(0), m_textY(69), m_value(0), m_max(false), m_emptyBitmap("유저인터페이스\\runesystem\\gage_empty.bmp"),
    m_fullBitmap("유저인터페이스\\runesystem\\gage_full.bmp"), m_maxBitmap("유저인터페이스\\runesystem\\gage_max.bmp") {
}

// OFFSET: 0x008148A0
// FUNCTION: fn_10131
UIRuneList::UIRuneList() : UIRuneSetList() {
  this->m_itemHeight = 47;
}

// OFFSET: 0x00814940
// FUNCTION: fn_10132
UIRuneSetList::UIRuneSetList() : UIScrollBar(), m_itemHeight(68), m_slotSpacing(40), m_selected(-1) {
  this->arrowLength = 6;
}

// OFFSET: 0x008156F0
// FUNCTION: fn_47473
UIRuneSetList::~UIRuneSetList() = default;

// OFFSET: 0x008149C0
// FUNCTION: fn_10133
UIRuneSetReWard::UIRuneSetReWard() : UIBitmapButton(), m_itemId(0), m_state(RUNE_SET_REWARD_EMPTY) {
}

// OFFSET: 0x00814A50
// FUNCTION: fn_10134
UIRuneSet_Info::UIRuneSet_Info() : UIWindow(0), m_runeSet(nullptr), m_rewards{nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr} {
}

// OFFSET: 0x00814B00
// FUNCTION: fn_10135
UIRuneSetinfoList::UIRuneSetinfoList() : UIRuneSetList() {
  this->m_itemHeight = 15;
}

// OFFSET: 0x008155E0
// FUNCTION: fn_52728
UIDecomlist::~UIDecomlist() = default;

// OFFSET: 0x00815640
// FUNCTION: fn_52729
UIEquipRuneSetWnd::~UIEquipRuneSetWnd() = default;

// OFFSET: 0x00815690
// FUNCTION: fn_52730
UIRuneList::~UIRuneList() = default;

// OFFSET: 0x00815740
// FUNCTION: fn_52731
UIRuneSetReWard::~UIRuneSetReWard() = default;

// OFFSET: 0x008157B0
// FUNCTION: fn_52732
UIRuneSet_Info::~UIRuneSet_Info() = default;

// OFFSET: 0x00815950
// FUNCTION: fn_52733
UIRuneSystem_DecomItemWnd::~UIRuneSystem_DecomItemWnd() = default;

// OFFSET: 0x008159B0
// FUNCTION: fn_52740
UIRuneSystem_DecomResultWnd::~UIRuneSystem_DecomResultWnd() = default;

// OFFSET: 0x00815A00
// FUNCTION: fn_52741
UIRuneSystem_Decom_RadioBtn::~UIRuneSystem_Decom_RadioBtn() = default;

// OFFSET: 0x00815A60
// FUNCTION: fn_52742
UIRuneSystem_tagListWnd::~UIRuneSystem_tagListWnd() = default;

// OFFSET: 0x00815AB0
// FUNCTION: fn_52743
UIRune_Decom::~UIRune_Decom() = default;

// OFFSET: 0x00815B20
// FUNCTION: fn_52744
UIRune_Info::~UIRune_Info() = default;

// OFFSET: 0x00815B70
// FUNCTION: fn_52756
UIRune_ViewInfo::~UIRune_ViewInfo() = default;
