#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Input/Mouse.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Buttons/UISlotBmpButton.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIControl.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Login/FuncDrawWNDChar.h"
#include "Client/Application/Registry.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CLoginMode.h"
#include "Utility/Timestamp.h"
#include "Utility/Text/FormatString.h"
#include "Client/Session/Session.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Script/LuaScript.h"
#include "UI/Login/UIChangeNameWnd.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "UI/Login/UISecondPasswordEditWnd.h"
#include <windows.h>
#include <mmsystem.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>


#pragma pack(push, 1)
struct CharacterGidPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t gid;
};

struct CharacterMovePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t from;
  /* 0004 */ std::int16_t to;
  /* 0006 */ std::int16_t count;
};
#pragma pack(pop)

static_assert(sizeof(CharacterGidPacket) == 6);
static_assert(sizeof(CharacterMovePacket) == 8);


template <>
template <>
// OFFSET: 0x007D3D80
// FUNCTION: fn_09574
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, CharacterResource>>>::_Erase_tree(
  std::allocator<std::_Tree_node<std::pair<const int, CharacterResource>, void*>>& _Al, _Nodeptr _Rootnode
) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::_Tree_node<std::pair<const int, CharacterResource>, void*>::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x007D4190
// FUNCTION: fn_09577
UINewSelectCharWnd::UINewSelectCharWnd() : UIFrameWnd(0) {
  this->m_slotsPerPage = 15;
  this->m_gameStartPending = false;
  this->m_window100 = nullptr;
  this->m_textButton = nullptr;
  this->m_button416 = nullptr;
  this->m_button417 = nullptr;
  this->m_windowC0 = nullptr;
  this->m_windowC4 = nullptr;

  this->m_slotButtons.resize(12);
  this->m_slotButtons2.resize(this->m_slotsPerPage);
  this->m_characterWindows.resize(this->m_slotsPerPage);

  this->m_navigationBlocked = false;
  this->m_page = 0;
  this->m_pageSlot = 0;
  this->m_totalCharacters = this->m_maxCharacters = g_session.m_normalSlotCount + g_session.m_premiumSlotCount + g_session.m_billingSlotCount;

  const int slotCount = std::max(this->m_maxCharacters, g_modeMgr.GetLoginMode()->GetMaxCharacterSlot() + 1);
  this->m_pageCount = slotCount / this->m_slotsPerPage;
  if (slotCount % this->m_slotsPerPage != 0) {
    this->m_pageCount++;
  }
  this->m_totalSlots = this->m_slotsPerPage * this->m_pageCount;

  this->m_charSlotInfos = new CharSlotInfo[this->m_totalSlots];
  this->m_slotStatus = new char[this->m_totalSlots];
  this->m_slotShorts = new short[this->m_totalSlots];
  for (int i = 0; i < this->m_totalSlots; i++) {
    this->m_slotStatus[i] = 1;
  }

  this->m_lastTick = timeGetTime();
  this->m_slotMoveSource = -1;
}

// OFFSET: 0x007D4900
// FUNCTION: fn_51101
UINewSelectCharWnd::~UINewSelectCharWnd() {
  if (this->m_charSlotInfos != nullptr) {
    delete[] this->m_charSlotInfos;
  }
  if (this->m_slotStatus != nullptr) {
    delete[] this->m_slotStatus;
  }
  if (this->m_slotShorts != nullptr) {
    delete[] this->m_slotShorts;
  }
}

// OFFSET: 0x007D4840
// FUNCTION: fn_09582
FuncDrawWNDChar::~FuncDrawWNDChar() = default;

// OFFSET: 0x007D4A00
// FUNCTION: fn_09583
CharSlotInfo::~CharSlotInfo() = default;

// OFFSET: 0x007D4C90
// FUNCTION: fn_48723
void UINewSelectCharWnd::UpdateDeleteButton() {
  const CharacterInfo* selected = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0));
  if (selected && selected->deleteDate > 0) {
    Timestamp deleteDate(selected->deleteDate);
    if (deleteDate.IsBeforeNow() == 1) {
      auto* const window = this->m_window100;
      window->SetDisabled(0);
      window->Invalidate();
    } else {
      auto* const window = this->m_window100;
      window->SetDisabled(1);
      window->Invalidate();
    }
  }
}

// OFFSET: 0x007D4D40
// FUNCTION: fn_48724
void UINewSelectCharWnd::DrawCharacter(const CharacterInfo* info, const CharSlotInfo& slotInfo) {
  const int sex = info->sex == 99 ? g_session.m_sex : info->sex;
  FuncDrawWNDChar(
    this, slotInfo.x, slotInfo.y, sex, info->job, info->job, info->bodyCostume, info->head, info->accessory, info->accessory2, info->accessory3, info->robe,
    0, 0, info->bodyStyle, info->headPalette, slotInfo.action, slotInfo.frame, this->m_lastTick
  )
    .Draw(true);
}

// OFFSET: 0x007D4E30
// FUNCTION: fn_48725
void UINewSelectCharWnd::UpdateSlotButton(int slot) {
  int buttonIndex = slot;
  const int page = slot / this->m_slotsPerPage;
  if (page != 0) {
    buttonIndex %= page * this->m_slotsPerPage;
  }
  if (buttonIndex >= this->m_slotsPerPage || slot >= this->m_totalSlots) {
    return;
  }

  static_cast<UIButton*>(this->m_slotButtons2[buttonIndex])->Enable(1);
  if (slot >= g_session.m_producibleSlotCount) {
    if (this->m_slotStatus[slot] == 1) {
      auto* button = static_cast<UIButton*>(this->m_slotButtons2[buttonIndex]);
      button->SetDisabled(1);
      button->Invalidate();
    }
  } else {
    if (this->m_slotStatus[slot] == 1 && slot >= g_session.m_validSlotCount) {
      auto* button = static_cast<UIButton*>(this->m_slotButtons2[buttonIndex]);
      button->SetDisabled(1);
      button->Invalidate();
    }
  }
}

// OFFSET: 0x007D4ED0
// FUNCTION: fn_48726
bool UINewSelectCharWnd::UpdateDeleteState(const CharacterInfo* info, int slot) {
  if (slot >= this->m_totalSlots || !info) {
    return false;
  }

  if (info->deleteDate != 0) {
    Timestamp deleteDate(info->deleteDate);
    if (slot == this->m_pageSlot && deleteDate.IsBeforeNow() == 1 && this->m_window100->Disabled() == 1) {
      this->m_window100->Enable(1);
    }
    this->m_charSlotInfos[slot].actionBase = 16;
    this->m_charSlotInfos[slot].action = 16;
  } else {
    this->m_charSlotInfos[slot].actionBase = 0;
    this->m_charSlotInfos[slot].action = 0;
  }
  return true;
}

// OFFSET: 0x007D5000
// FUNCTION: fn_09586
void Nullsub243() {
}

// OFFSET: 0x007D5010
// FUNCTION: fn_48727
void UINewSelectCharWnd::DrawServiceText(int slot) {
  const int column = slot % this->m_slotsPerPage;
  if (g_session.m_premiumSlotCount > 0 && slot >= g_session.m_normalSlotCount && slot < g_session.m_normalSlotCount + g_session.m_premiumSlotCount) {
    this->DrawTextAt(column * 163 + 136, 50, "Premium ", 0, 1, 15, 0xFF, 0, 0);
    this->DrawTextAt(column * 163 + 142, 63, "Service", 0, 1, 15, 0xFF, 0, 0);
  } else if (g_session.m_billingSlotCount > 0 && slot >= g_session.m_normalSlotCount + g_session.m_premiumSlotCount && slot < g_session.m_billingSlotCount + g_session.m_normalSlotCount + g_session.m_premiumSlotCount) {
    this->DrawTextAt(column * 163 + 136, 50, "Billing ", 0, 1, 15, 0xFF, 0, 0);
    this->DrawTextAt(column * 163 + 142, 63, "Service", 0, 1, 15, 0xFF, 0, 0);
  }
}

// OFFSET: 0x007D5130
// FUNCTION: fn_09588
void UINewSelectCharWnd::DisableButtonById(int id) {
  switch (id) {
  case SELECTCHAR_BUTTON_CHANGE_SECOND_PASSWORD:
    this->m_button416->Enable(0);
    break;
  case SELECTCHAR_BUTTON_EDIT_SECOND_PASSWORD:
    this->m_button417->Enable(0);
    break;
  }
}

// OFFSET: 0x007D5180
// FUNCTION: fn_48728
void UINewSelectCharWnd::LoadCurrentSlot() {
  HKEY key;
  const LSTATUS opened = RegOpenKeyExA(HKEY_LOCAL_MACHINE, g_subKey, 0, KEY_QUERY_VALUE, &key);
  this->m_page = 0;
  this->m_pageSlot = 0;
  if (opened == ERROR_SUCCESS) {
    RegCloseKey(key);
    HKEY slotKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, g_subKey, 0, KEY_QUERY_VALUE, &slotKey) == ERROR_SUCCESS) {
      DWORD type = REG_DWORD;
      DWORD size = sizeof(DWORD);
      DWORD slot;
      RegQueryValueExA(slotKey, "CURSLOT", nullptr, &type, reinterpret_cast<LPBYTE>(&slot), &size);
      RegCloseKey(slotKey);
      this->m_page = slot / this->m_slotsPerPage;
      this->m_pageSlot = slot % this->m_slotsPerPage;
      if (this->m_page >= this->m_pageCount || this->m_page < 0) {
        this->m_page = 0;
      }
    }
  }
}

// INLINED
static CharacterInfo* QueryCharacterInfo(int slot) {
  return reinterpret_cast<CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, slot, 0, 0, 0));
}

// OFFSET: 0x007D52B0
// FUNCTION: fn_09590
void UINewSelectCharWnd::OnCreate(int width, int height) {
  this->LoadCurrentSlot();

  g_session.m_options.Values()[6] = 1;
  g_charInfo.slot = static_cast<unsigned char>(this->m_slotsPerPage * this->m_page + this->m_pageSlot);

  for (int index = 0; index < this->m_slotsPerPage; ++index) {
    const int slot = this->m_page * this->m_slotsPerPage + index;
    UISlotBmpButton* button = new UISlotBmpButton(index, true);
    button->SetBitmap("유저인터페이스\\select_character_ver3\\img_slot2_normal.bmp", 0, 0);
    button->SetBitmap("유저인터페이스\\select_character_ver3\\img_slot2_over.bmp", 1, 0);
    button->SetBitmap("유저인터페이스\\select_character_ver3\\img_slot2_press.bmp", 2, 0);
    button->SetBitmap("유저인터페이스\\select_character_ver3\\img_slot_lock.bmp", 3, 0);
    button->SetSize(161, 197);
    button->Move((index % 5) * 157 + 10, (index / 5) * 195 + 21);
    button->SetId(ID_SLOT);
    button->SetSlot(slot, -1);
    this->AddChild(button);
    this->m_slotButtons2[index] = button;
    button->SendMsg(this, UM_SETSTATE, index == this->m_pageSlot, 0, 0, 0);
  }

  UIStaticBitmap* info = new UIStaticBitmap();
  info->SetBitmap("유저인터페이스\\select_character_ver3\\img_info.bmp");
  info->SetSize(info->geometry.width, info->geometry.height);
  info->Move(809, 26);
  this->AddChild(info);

  UIBitmapButton* closeButton = new UIBitmapButton();
  closeButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_close2_normal.bmp", 0, 0);
  closeButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_close2_over.bmp", 1, 0);
  closeButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_close2_press.bmp", 2, 0);
  closeButton->SetSize(closeButton->BitmapWidth(), closeButton->BitmapHeight());
  closeButton->Move(this->geometry.width - 52, 5);
  closeButton->SetId(ID_CANCEL);
  this->AddChild(closeButton);

  this->m_textButton = new UIBmpTextButton();
  this->m_textButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_normal.bmp", 0, 0);
  this->m_textButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_over.bmp", 1, 0);
  this->m_textButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_press.bmp", 2, 0);
  this->m_textButton->SetSize(this->m_textButton->BitmapWidth(), this->m_textButton->BitmapHeight());
  this->m_textButton->Move(830, 351);
  this->m_textButton->SetText(LookupMessage(MSI_SELECTCHARWND_NOTICE));
  this->m_textButton->AddTextStyle(0, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_textButton->AddTextStyle(1, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_textButton->AddTextStyle(2, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_textButton->SetId(ID_NOTICE);
  this->m_textButton->Enable(0);
  this->AddChild(this->m_textButton);

  this->m_windowC0 = new UIBmpTextButton();
  this->m_windowC0->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_normal.bmp", 0, 0);
  this->m_windowC0->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_over.bmp", 1, 0);
  this->m_windowC0->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_press.bmp", 2, 0);
  this->m_windowC0->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_normal.bmp", 3, 0);
  this->m_windowC0->SetSize(this->m_windowC0->BitmapWidth(), this->m_windowC0->BitmapHeight());
  this->m_windowC0->Move(830, 322);
  this->m_windowC0->SetText(LookupMessage(MSI_SELECTCHARWND_RESERVE_TO_DEL_CHAR));
  this->m_windowC0->AddTextStyle(0, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_windowC0->AddTextStyle(1, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_windowC0->AddTextStyle(2, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_windowC0->AddTextStyle(3, 12, 0x909090, 0, 0, -1000, -1000);
  this->m_windowC0->SetId(SELECTCHAR_BUTTON_DELETE);
  this->AddChild(this->m_windowC0);
  const char* pageStatus = &this->m_slotStatus[this->m_slotsPerPage * this->m_page];
  if (pageStatus[this->m_pageSlot] == 1) {
    auto* button = this->m_windowC0;
    button->SetDisabled(1);
    button->Invalidate();
  }

  this->m_windowC4 = new UIBmpTextButton();
  this->m_windowC4->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_normal.bmp", 0, 0);
  this->m_windowC4->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_over.bmp", 1, 0);
  this->m_windowC4->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_press.bmp", 2, 0);
  this->m_windowC4->SetSize(this->m_windowC4->BitmapWidth(), this->m_windowC4->BitmapHeight());
  this->m_windowC4->Move(830, 322);
  this->m_windowC4->SetText(LookupMessage(MSI_SELECTCHARWND_CANCEL_TO_RESERVE_CHAR));
  this->m_windowC4->AddTextStyle(0, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_windowC4->AddTextStyle(1, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_windowC4->AddTextStyle(2, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_windowC4->SetId(SELECTCHAR_BUTTON_CANCEL_DELETE);
  this->m_windowC4->Enable(0);
  this->AddChild(this->m_windowC4);

  this->m_windowFC = new UIBmpTextButton();
  this->m_windowFC->SetBitmap("유저인터페이스\\select_character_ver3\\bt_gameStart_off.bmp", 0, 0);
  this->m_windowFC->SetBitmap("유저인터페이스\\select_character_ver3\\bt_gameStart_over.bmp", 1, 0);
  this->m_windowFC->SetBitmap("유저인터페이스\\select_character_ver3\\bt_gameStart_press.bmp", 2, 0);
  this->m_windowFC->SetBitmap("유저인터페이스\\select_character_ver3\\bt_gameStart_off.bmp", 3, 0);
  this->m_windowFC->SetSize(this->m_windowFC->BitmapWidth(), this->m_windowFC->BitmapHeight());
  this->m_windowFC->Move(816, 407);
  this->m_windowFC->SetId(ID_OK);
  this->m_windowFC->SetText(LookupMessage(MSI_SELECTCHARWND_START_GAME));
  this->m_windowFC->AddTextStyle(0, 18, 0xFFFFFF, 1, 1, -1000, 57);
  this->m_windowFC->AddTextStyle(1, 18, 0xFFFFFF, 1, 1, -1000, 57);
  this->m_windowFC->AddTextStyle(2, 18, 0xFFFFFF, 1, 1, -1000, 57);
  this->m_windowFC->AddTextStyle(3, 18, 0x7F74DC, 1, 0, -1000, 57);
  this->AddChild(this->m_windowFC);

  this->m_window100 = new UIBmpTextButton();
  this->m_window100->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_normal.bmp", 0, 0);
  this->m_window100->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_over.bmp", 1, 0);
  this->m_window100->SetBitmap("유저인터페이스\\select_character_ver3\\bt_info_press.bmp", 2, 0);
  this->m_window100->SetSize(this->m_window100->BitmapWidth(), this->m_window100->BitmapHeight());
  this->m_window100->Move(830, 351);
  this->m_window100->SetText(LookupMessage(MSI_SELECTCHARWND_DELETE));
  this->m_window100->AddTextStyle(0, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_window100->AddTextStyle(1, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_window100->AddTextStyle(2, 12, 0x313131, 0, 1, -1000, -1000);
  this->m_window100->SetId(ID_DELETE);
  this->m_window100->Enable(0);
  this->AddChild(this->m_window100);

  this->m_button416 = new UIBitmapButton();
  this->m_button416->SetBitmap("유저인터페이스\\btn_make.bmp", 0, 0);
  this->m_button416->SetBitmap("유저인터페이스\\btn_make_a.bmp", 1, 0);
  this->m_button416->SetBitmap("유저인터페이스\\btn_make_b.bmp", 2, 0);
  this->m_button416->SetSize(this->m_button416->BitmapWidth(), this->m_button416->BitmapHeight());
  this->m_button416->Move(200, 334);
  this->m_button416->SetId(SELECTCHAR_BUTTON_CHANGE_SECOND_PASSWORD);
  this->m_button416->Enable(0);
  this->AddChild(this->m_button416);

  this->m_button417 = new UIBitmapButton();
  this->m_button417->SetBitmap("유저인터페이스\\btn_del.bmp", 0, 0);
  this->m_button417->SetBitmap("유저인터페이스\\btn_del_a.bmp", 1, 0);
  this->m_button417->SetBitmap("유저인터페이스\\btn_del_b.bmp", 2, 0);
  this->m_button417->SetSize(this->m_button417->BitmapWidth(), this->m_button417->BitmapHeight());
  this->m_button417->Move(200, 334);
  this->m_button417->SetId(SELECTCHAR_BUTTON_EDIT_SECOND_PASSWORD);
  this->m_button417->Enable(0);
  this->AddChild(this->m_button417);
  this->m_button416->Enable(0);
  this->m_button417->Enable(0);

  this->m_prevPageButton = new UIBitmapButton();
  if (this->m_page == 0) {
    this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_off.bmp", 0, 0);
    this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_off.bmp", 1, 0);
    this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_off.bmp", 2, 0);
  } else {
    this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_on.bmp", 0, 0);
    this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_over.bmp", 1, 0);
    this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_press.bmp", 2, 0);
  }
  this->m_prevPageButton->SetSize(this->m_prevPageButton->BitmapWidth(), this->m_prevPageButton->BitmapHeight());
  this->m_prevPageButton->Move(830, 558);
  this->m_prevPageButton->SetId(ID_PREV_PAGE);
  this->AddChild(this->m_prevPageButton);

  this->m_nextPageButton = new UIBitmapButton();
  if (this->m_page >= this->m_pageCount - 1) {
    this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_off.bmp", 0, 0);
    this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_off.bmp", 1, 0);
    this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_off.bmp", 2, 0);
  } else {
    this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_on.bmp", 0, 0);
    this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_over.bmp", 1, 0);
    this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_press.bmp", 2, 0);
  }
  this->m_nextPageButton->SetSize(this->m_nextPageButton->BitmapWidth(), this->m_nextPageButton->BitmapHeight());
  this->m_nextPageButton->Move(939, 558);
  this->m_nextPageButton->SetId(ID_NEXT_PAGE);
  this->AddChild(this->m_nextPageButton);

  UIStaticText* pageTitle = new UIStaticText();
  const int titleWidth = this->TextWidth(LookupMessage(MSI_SELECTCHARWND_CHARACTER_LIST), 0, 0, 12, 1, 0);
  pageTitle->SetSize(titleWidth, this->TextHeight(LookupMessage(MSI_SELECTCHARWND_CHARACTER_LIST), 0, 0, 12, 1, 0));
  pageTitle->SetText(LookupMessage(MSI_SELECTCHARWND_CHARACTER_LIST), 0);
  pageTitle->SetColor(0x57, 0x66, 0x91);
  pageTitle->Move(896 - titleWidth / 2, 538);
  this->AddChild(pageTitle);

  char pageText[16] = {};
  std::sprintf(pageText, "%d / %d", this->m_page + 1, this->m_pageCount);
  this->m_pageText = new UIStaticText();
  const int pageWidth = this->TextWidth(pageText, 0, 0, 18, 1, 0);
  this->m_pageText->SetSize(pageWidth, this->TextHeight(pageText, 0, 0, 18, 1, 0));
  this->m_pageText->SetText(pageText, 0);
  this->m_pageText->SetFont(0, 18, 1, 0);
  this->m_pageText->SetColor(0xFF, 0xFF, 0xFF);
  this->m_pageText->Move(896 - pageWidth / 2, 564);
  this->AddChild(this->m_pageText);

  for (int index = 0; index < 12; ++index) {
    this->m_slotButtons[index] = new UIStaticText();
    this->m_slotButtons[index]->SetFont(0, 11, 0, 0);
    if (index == 11) {
      this->m_slotButtons[index]->SetSize(107, 15);
      this->m_slotButtons[index]->Move(868, 116);
    } else {
      this->m_slotButtons[index]->SetSize(107, 15);
      this->m_slotButtons[index]->Move(868, index * 17 + 133);
    }
    this->AddChild(this->m_slotButtons[index]);
  }

  for (int index = 0; index < this->m_totalSlots; ++index) {
    CharacterInfo* character = QueryCharacterInfo(index);
    if (character != nullptr) {
      if (character->sex == 'c') {
        character->sex = static_cast<unsigned char>(g_session.m_sex);
      }

      if (g_session.IsListedId(character->job, character->sex) == 1) {
        char message[260];
        std::memset(message, 0, sizeof(message));
        std::sprintf(message, LookupMessage(MSI_CHARACTERERROR_JOB), index, 0x9C41);
        g_windowMgr.Confirm(message, 0, true, false, 0, "메시지", 280, 120, 0);
        g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
        break;
      }

      this->m_slotMap[index] = character->gid;
      const int slot = character->slot;
      if (slot < this->m_totalSlots) {
        this->m_slotStatus[slot] = 0;
        int column = slot;
        if (slot / this->m_slotsPerPage != 0) {
          column = index % ((slot / this->m_slotsPerPage) * this->m_slotsPerPage);
        }
        this->m_charSlotInfos[slot].x = (column % 5) * 157 + 90;
        this->m_charSlotInfos[slot].y = (column / 5) * 195 + 158;
        this->m_charSlotInfos[slot].job = character->job;
        this->m_charSlotInfos[slot].robe = character->robe;
        if (character->deleteDate > 0) {
          this->m_charSlotInfos[slot].actionBase = 0x10;
          this->m_charSlotInfos[slot].action = 0x10;
        } else {
          this->m_charSlotInfos[slot].actionBase = 0;
          this->m_charSlotInfos[slot].action = 0;
        }
        this->m_charSlotInfos[slot].frame = 0;

        this->m_charSlotInfos[slot].actionNames[0] = static_cast<const std::string&>(g_session.GetBodyActionResourceName(character->job, character->sex, character->bodyCostume, 0));
        this->m_charSlotInfos[slot].spriteNames[0] = static_cast<const std::string&>(g_session.GetBodySprName(character->job, character->sex, character->bodyCostume, 0));
        int head = character->head;
        this->m_charSlotInfos[slot].actionNames[1] = static_cast<const std::string&>(g_session.GetHeadActName(character->job, character->sex, &head));
        this->m_charSlotInfos[slot].spriteNames[1] = static_cast<const std::string&>(g_session.GetHeadSprName(character->job, character->sex, &head));
        this->m_charSlotInfos[slot].actionNames[2] = static_cast<const std::string&>(g_session.GetAccessoryActName(character->job, character->sex, head, character->accessory3));
        this->m_charSlotInfos[slot].spriteNames[2] = static_cast<const std::string&>(g_session.GetAccessorySprName(character->job, character->sex, head, character->accessory3));
        character->head = static_cast<std::int16_t>(head);
        this->m_charSlotInfos[slot].actionNames[3] = static_cast<const std::string&>(g_session.GetAccessoryActName(character->job, character->sex, head, character->accessory2));
        this->m_charSlotInfos[slot].spriteNames[3] = static_cast<const std::string&>(g_session.GetAccessorySprName(character->job, character->sex, head, character->accessory2));
        this->m_slotShorts[slot] = character->accessory2;
        this->m_charSlotInfos[slot].actionNames[4] = static_cast<const std::string&>(g_session.GetAccessoryActName(character->job, character->sex, head, character->accessory));
        this->m_charSlotInfos[slot].spriteNames[4] = static_cast<const std::string&>(g_session.GetAccessorySprName(character->job, character->sex, head, character->accessory));

        this->m_charSlotInfos[slot].bodyPalette = g_session.GetBodyStyle(character->job, character->bodyStyle, character->bodyCostume);
        if (this->m_charSlotInfos[slot].bodyPalette != 0) {
          this->m_charSlotInfos[slot].bodyPaletteName = static_cast<const std::string&>(g_session.GetBodyPalName(character->job, character->sex, this->m_charSlotInfos[slot].bodyPalette, character->bodyCostume, 0, 0));
        }

        this->m_charSlotInfos[slot].headPalette = character->headPalette;
        if (this->m_charSlotInfos[slot].headPalette != 0) {
          this->m_charSlotInfos[slot].headPaletteName = static_cast<const std::string&>(g_session.GetHeadPalName(head, character->job, character->sex, this->m_charSlotInfos[slot].headPalette));
        }

        this->m_charSlotInfos[slot].imfName = g_session.GetBodyImfName(character->job, character->sex, character->head, character->bodyCostume);
      }
    }
  }

  for (int index = 0; index < this->m_totalSlots; ++index) {
    if (this->m_page != index / this->m_slotsPerPage) {
      continue;
    }

    int column = index;
    if (this->m_page != 0) {
      column = index % (this->m_page * this->m_slotsPerPage);
    }
    UIStaticText* name = new UIStaticText();
    name->SetSize(100, 20);
    name->Move((column % 5) * 157 + 88, (column / 5) * 195 + 21);
    name->SetFont(0, 11, 1, 0);
    name->SetColor(0x37, 0x41, 0x77);
    this->AddChild(name);
    this->m_characterWindows[column] = name;

    const CharacterInfo* character = QueryCharacterInfo(index);
    if (character != nullptr) {
      name->SetTextFitted(character->name);
      name->Move((column % 5) * 157 + 88 - this->TextWidth(name->GetText().c_str(), 0, 0, 12, 0, 0) / 2, (column / 5) * 195 + 189);
    }
  }

  this->UpdateCharacterInfo();
  this->m_message0 = ID_OK;
}

// OFFSET: 0x007D7330
// FUNCTION: fn_09591
void UINewSelectCharWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);

  for (int index = 0; index < this->m_slotsPerPage; ++index) {
    const int slot = this->m_page * this->m_slotsPerPage + index;
    if (slot >= this->m_totalSlots) {
      continue;
    }

    const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, slot, 0, 0, 0));
    this->DrawServiceText(slot);

    if (this->m_slotStatus[slot] == 0 && info) {
      this->DrawCharacter(info, this->m_charSlotInfos[slot]);
    }

    this->UpdateSlotButton(slot);
    this->UpdateDeleteState(info, slot);
  }

  this->UpdateDeleteButton();
}

// OFFSET: 0x007D7740
// FUNCTION: fn_09592
void UINewSelectCharWnd::OnLBtnDown(int, int) {
}

// OFFSET: 0x007D7750
// FUNCTION: fn_09593
void UINewSelectCharWnd::OnProcess() {
  if (g_mouse.buttons[0] == MOUSE_BUTTON_RELEASED) {
    if (g_windowMgr.menuWnd != 0) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
  }
  if (g_mouse.buttons[0] != MOUSE_BUTTON_IDLE) {
    this->Invalidate();
  }

  UIWindow* wnd = g_windowMgr.LookupWindow(WID_NOTICEWND);
  if (wnd) {
    g_windowMgr.Promote(wnd);
  }

  if (this->m_slotButtons2[this->m_pageSlot]) {
    this->m_slotButtons2[this->m_pageSlot]->OnProcess();
    this->m_slotButtons2[this->m_pageSlot]->InvalidateChildren();
  }
}

// OFFSET: 0x007D77D0
// FUNCTION: fn_09594
int UINewSelectCharWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (g_windowMgr.secondPasswordEditWnd != nullptr || g_windowMgr.secondPasswordInputWnd != nullptr || g_windowMgr.LookupWindow(WID_NEWMAKECHARWND) != nullptr) {
    return 0;
  }

  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_OK: {
      if (this->m_gameStartPending) {
        break;
      }

      CharacterInfo* info =
        reinterpret_cast<CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0));
      if (info != nullptr) {
        if (info->deleteDate > 0) {
          break;
        }

        g_session.SetPlayerNameKey(reinterpret_cast<const unsigned char*>(info->name));
        if (info->sex != 'c') {
          g_session.SetFlag(info->sex);
        } else {
          g_session.SetFlag(g_session.m_sex);
        }
        this->m_navigationBlocked = true;
        const BlockedCharacter* blocked = g_session.m_blockedCharacters;
        for (int index = 0; index < g_session.blockedCharacterCount; ++index) {
          if (info->gid == blocked[index].gid) {
            char text[260];
            std::memset(text, 0, sizeof(text));
            std::sprintf(text, LookupMessage(MSI_BLOCKED), blocked[index].expireDate);
            g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0);
            this->m_navigationBlocked = false;
            return 0;
          }
        }

        g_soundMgr->PlayWave("버튼소리.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
        g_modeMgr.currentMode->SendMsg(MM_COMMAND, LMM_TRANSFERCHARACTER, 0, 0, 0);
        this->m_gameStartPending = true;
        if (this->m_windowFC != nullptr) {
          this->m_windowFC->SetBitmap("유저인터페이스\\select_character_ver3\\bt_gameStart_on.bmp", BUTTON_STATE_NORMAL, 0);
          this->m_windowFC->SetBitmap("유저인터페이스\\select_character_ver3\\bt_gameStart_on.bmp", BUTTON_STATE_HOVER, 0);
          this->m_windowFC->SetBitmap("유저인터페이스\\select_character_ver3\\bt_gameStart_on.bmp", BUTTON_STATE_PRESSED, 0);
        }
      } else {
        this->SendMsg(nullptr, UM_COMMAND, ID_MAKE, this->m_pageSlot, 0, 0);
      }
      break;
    }
    case ID_MAKE:
      if (this->m_pageSlot != argument2) {
        this->m_pageSlot = argument2;
        this->SendMsg(this->m_slotButtons2[this->m_pageSlot], UM_COMMAND, ID_SLOT, 0, 0, 0);
      }
      if (this->m_slotStatus[g_charInfo.slot] == 1 && g_charInfo.slot < g_session.m_producibleSlotCount &&
          g_windowMgr.EnsureWindow(WID_NEWMAKECHARWND) != nullptr) {
        g_windowMgr.CloseWindow(WID_NEWSELECTCHARWND);
      }
      break;
    case SELECTCHAR_BUTTON_DELETE: {
      if (this->m_slotStatus[g_charInfo.slot] == 1) {
        break;
      }

      const CharacterInfo* info =
        reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0));
      CharacterGidPacket packet;
      packet.id = ID_CH_DELETE_CHAR3_RESERVED;
      packet.gid = info->gid;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      break;
    }
    case SELECTCHAR_BUTTON_CANCEL_DELETE: {
      CharacterGidPacket packet;
      packet.id = ID_CH_DELETE_CHAR3_CANCEL;
      packet.gid = this->m_slotMap[g_charInfo.slot];
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      break;
    }
    case ID_DELETE: {
      if (this->m_slotStatus[g_charInfo.slot] == 1) {
        break;
      }

      const CharacterInfo* info =
        reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0));
      const BlockedCharacter* blocked = g_session.m_blockedCharacters;
      for (int index = 0; index < g_session.blockedCharacterCount; ++index) {
        if (info->gid == blocked[index].gid) {
          char text[260];
          std::memset(text, 0, sizeof(text));
          std::sprintf(text, LookupMessage(MSI_BLOCKED), blocked[index].expireDate);
          g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, true, 0, "메시지", 280, 120, 0);
          return 0;
        }
      }

      if (g_windowMgr.Confirm(LookupMessage(MSI_DELETE_CHARACTER), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        this->m_navigationBlocked = true;
        if (g_windowMgr.RunEmailAddress() == ID_OK) {
          g_modeMgr.currentMode->SendMsg(MM_COMMAND, LMM_DELETE_CHARACTER, 0, 0, 0);
          g_windowMgr.Schedule(this);
        }
        this->m_navigationBlocked = false;
      }
      break;
    }
    case ID_CANCEL:
      g_accountLinkedUserDataMgr->Save();
      if (g_session.m_loginModeFlag == 1) {
        if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_WANT_TO_BACK_LOGINWND), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
          g_modeMgr.currentMode->SendMsg(LMM_GOTO_LOGIN, 0, 0, 0, 0);
        }
      } else if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_TO_QUIT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
        g_windowMgr.Schedule(this);
      }
      break;
    case ID_SLOT: {
      if (this->m_gameStartPending || g_windowMgr.HasModalWindow() == 1) {
        break;
      }

      for (int index = 0; index < this->m_slotsPerPage; ++index) {
        UIWindow* button = this->m_slotButtons2[index];
        if (sender == button) {
          this->m_pageSlot = index;
          g_charInfo.slot = static_cast<unsigned char>(this->m_page * this->m_slotsPerPage + index);
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
          if (argument2 != 0xE2 && this->m_slotStatus[g_charInfo.slot] != 0 &&
              static_cast<UISlotBmpButton*>(this->m_slotButtons2[index])->m_displayMode == 0) {
            this->SendMsg(nullptr, UM_COMMAND, ID_MAKE, this->m_pageSlot, 0, 0);
            break;
          }
        } else {
          button->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }

      if (argument2 == 0xE2) {
        bool shown = false;
        const CharacterInfo* info =
          reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0));
        const int selected = g_charInfo.slot;
        if (this->m_slotMoveSource != selected && selected < this->m_maxCharacters) {
          if (info != nullptr) {
            if (info->slotChangeCount > 0) {
              shown = g_modeMgr.GetLoginMode()->ShowNotice(LOGIN_NOTICE_RESERVE_CHANGE_CHARACTER_SLOT, false);
            }
          } else if (this->m_slotMoveSource != -1) {
            g_modeMgr.GetLoginMode()->ShowNotice(LOGIN_NOTICE_CHARACTER_SLOT_CHANGE, false);
          }
        }

        if (info != nullptr && info->nameChangeCount > 0) {
          g_modeMgr.GetLoginMode()->ShowNotice(LOGIN_NOTICE_CHANGE_CHARACTER_NAME, shown);
        }
      }

      this->UpdateCharacterInfo();
      this->SaveCurrentSlot();
      this->Invalidate();
      break;
    }
    case ID_CHARGE:
    case ID_NOTICE: {
      char text[260];
      std::memset(text, 0, sizeof(text));
      g_modeMgr.currentMode->SendMsg(LMM_GET_BILLING_INFO, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
      g_windowMgr.Confirm(text, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      break;
    }
    case ID_CHANGE_NAME: {
      if (g_windowMgr.changeNameWnd != nullptr) {
        g_windowMgr.CloseWindow(WID_CHANGENAMEWND);
      }
      const std::intptr_t info = g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0);
      UIWindow* window = g_windowMgr.EnsureWindow(WID_CHANGENAMEWND);
      if (window != nullptr) {
        window->SendMsg(nullptr, UM_SETINFO, info, 0, 0, 0);
      }
      break;
    }
    case ID_CHANGE_NAME_SUCCESS: {
      CharacterInfo* info =
        reinterpret_cast<CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, g_charInfo.slot, 0, 0, 0));
      if (info->gid != g_session.m_renameGid) {
        break;
      }

      std::memcpy(info->name, g_session.m_renameName, sizeof(info->name));
      const int column = g_charInfo.slot - this->m_slotsPerPage * this->m_page;
      this->m_characterWindows[column]->SetTextFitted(info->name);
      UIStaticText* name = this->m_characterWindows[column];
      name->Move(
        (column % 5) * 157 - this->TextWidth(name->GetText().c_str(), 0, 0, 12, 0, 0) / 2 + 88,
        (column / 5) * 195 + 189
      );
      break;
    }
    case SELECTCHAR_BUTTON_CHANGE_SECOND_PASSWORD:
      g_windowMgr.EnsureWindow(WID_SECONDPASSWORDEDITWND);
      g_windowMgr.secondPasswordEditWnd->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_STORE_PASSWORD, 0, 0, 0);
      g_windowMgr.secondPasswordEditWnd->SendMsg(nullptr, UM_COMMAND, ID_OK, 1, 0, 0);
      break;
    case SELECTCHAR_BUTTON_EDIT_SECOND_PASSWORD:
      g_windowMgr.EnsureWindow(WID_SECONDPASSWORDEDITWND);
      break;
    case SELECTCHAR_BUTTON_CHECK_SECOND_PASSWORD: {
      CharacterGidPacket packet;
      packet.id = ID_CH_AVAILABLE_SECOND_PASSWD;
      packet.gid = g_session.m_aid;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      break;
    }
    case SELECTCHAR_BUTTON_SLOT_MOVE_1:
      this->m_slotButtons2[0]->OnLBtnDown(0, 0);
      this->SendMsg(nullptr, UM_COMMAND, SELECTCHAR_BUTTON_SLOT_MOVE_BEGIN, 0, 0, 0);
      break;
    case SELECTCHAR_BUTTON_SLOT_MOVE_2:
      this->m_slotButtons2[1]->OnLBtnDown(0, 0);
      this->SendMsg(nullptr, UM_COMMAND, SELECTCHAR_BUTTON_SLOT_MOVE_BEGIN, 0, 0, 0);
      break;
    case SELECTCHAR_BUTTON_SLOT_MOVE_3:
      this->m_slotButtons2[2]->OnLBtnDown(0, 0);
      this->SendMsg(nullptr, UM_COMMAND, SELECTCHAR_BUTTON_SLOT_MOVE_BEGIN, 0, 0, 0);
      break;
    case SELECTCHAR_BUTTON_SLOT_MOVE_BEGIN:
      this->m_slotMoveSource = g_charInfo.slot;
      break;
    case SELECTCHAR_BUTTON_SLOT_MOVE_CONFIRM: {
      const int selected = g_charInfo.slot;
      if (g_windowMgr.Confirm(LookupMessage(MSI_CHANGE_CHARACTER_SLOT), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, this->m_slotMoveSource, 0, 0, 0));
        if (info != nullptr) {
          CharacterMovePacket packet;
          packet.id = ID_CH_REQ_CHANGE_CHARACTER_SLOT;
          packet.from = static_cast<std::int16_t>(this->m_slotMoveSource);
          packet.to = selected;
          packet.count = static_cast<std::int16_t>(info->slotChangeCount);
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
        }
      }
      this->m_slotMoveSource = -1;
      break;
    }
    case ID_PREV_PAGE: {
      if (this->m_page <= 0) {
        break;
      }

      --this->m_page;
      if (this->m_page == 0) {
        this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_off.bmp", BUTTON_STATE_NORMAL, 0);
        this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_off.bmp", BUTTON_STATE_HOVER, 0);
        this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_off.bmp", BUTTON_STATE_PRESSED, 0);
      } else {
        this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_on.bmp", BUTTON_STATE_NORMAL, 0);
        this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_over.bmp", BUTTON_STATE_HOVER, 0);
        this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_press.bmp", BUTTON_STATE_PRESSED, 0);
      }
      this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_on.bmp", BUTTON_STATE_NORMAL, 0);
      this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_over.bmp", BUTTON_STATE_HOVER, 0);
      this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_press.bmp", BUTTON_STATE_PRESSED, 0);
      if (this->m_pageText != nullptr) {
        char pageText[16] = {};
        std::sprintf(pageText, "%d / %d", this->m_page + 1, this->m_pageCount);
        this->m_pageText->SetText(pageText, 0);
      }

      for (unsigned index = 0; index < static_cast<unsigned>(this->m_totalSlots); ++index) {
        if (static_cast<unsigned>(this->m_page) != index / this->m_slotsPerPage) {
          continue;
        }

        int column = index;
        if (this->m_page != 0) {
          column = index % (this->m_page * this->m_slotsPerPage);
        }
        if (this->m_slotStatus[index] == 1) {
          static_cast<UISlotBmpButton*>(this->m_slotButtons2[column])->SetSlot(-1, index);
          this->m_characterWindows[column]->SetText("", 0);
          UISlotBmpButton* button = static_cast<UISlotBmpButton*>(this->m_slotButtons2[column]);
          if (index >= static_cast<unsigned>(g_session.m_producibleSlotCount)) {
            button->SetDisabled(1);
            button->Invalidate();
          } else {
            button->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 0, 0, 0, 0);
          }
          continue;
        }

        static_cast<UISlotBmpButton*>(this->m_slotButtons2[column])->SetSlot(index, -1);
        this->m_slotButtons2[column]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
        const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, index, 0, 0, 0));
        if (info != nullptr) {
          const char* characterName = info->name;
          this->m_characterWindows[column]->SetTextFitted(characterName);
          UIStaticText* name = this->m_characterWindows[column];
          name->Move(
            (column % 5) * 157 - this->TextWidth(name->GetText().c_str(), 0, 0, 12, 0, 0) / 2 + 88,
            (column / 5) * 195 + 189
          );
        }
      }

      this->InvalidateChildren();
      this->UpdateCharacterInfo();
      break;
    }
    case ID_NEXT_PAGE: {
      if (this->m_page >= this->m_pageCount - 1) {
        break;
      }

      ++this->m_page;
      if (this->m_page >= this->m_pageCount - 1) {
        this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_off.bmp", BUTTON_STATE_NORMAL, 0);
        this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_off.bmp", BUTTON_STATE_HOVER, 0);
        this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_off.bmp", BUTTON_STATE_PRESSED, 0);
      } else {
        this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_on.bmp", BUTTON_STATE_NORMAL, 0);
        this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_over.bmp", BUTTON_STATE_HOVER, 0);
        this->m_nextPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_right_press.bmp", BUTTON_STATE_PRESSED, 0);
      }
      this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_on.bmp", BUTTON_STATE_NORMAL, 0);
      this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_over.bmp", BUTTON_STATE_HOVER, 0);
      this->m_prevPageButton->SetBitmap("유저인터페이스\\select_character_ver3\\bt_left_press.bmp", BUTTON_STATE_PRESSED, 0);
      if (this->m_pageText != nullptr) {
        char pageText[16] = {};
        std::sprintf(pageText, "%d / %d", this->m_page + 1, this->m_pageCount);
        this->m_pageText->SetText(pageText, 0);
      }

      for (unsigned index = 0; index < static_cast<unsigned>(this->m_totalSlots); ++index) {
        if (static_cast<unsigned>(this->m_page) != index / this->m_slotsPerPage) {
          continue;
        }

        int column = index;
        if (this->m_page != 0) {
          column = index % (this->m_page * this->m_slotsPerPage);
        }
        if (this->m_slotStatus[index] == 1) {
          static_cast<UISlotBmpButton*>(this->m_slotButtons2[column])->SetSlot(-1, index);
          this->m_characterWindows[column]->SetText("", 0);
          UISlotBmpButton* button = static_cast<UISlotBmpButton*>(this->m_slotButtons2[column]);
          if (index >= static_cast<unsigned>(g_session.m_producibleSlotCount)) {
            button->SetDisabled(1);
            button->Invalidate();
          } else {
            button->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 0, 0, 0, 0);
          }
          continue;
        }

        static_cast<UISlotBmpButton*>(this->m_slotButtons2[column])->SetSlot(index, -1);
        this->m_slotButtons2[column]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
        const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, index, 0, 0, 0));
        if (info != nullptr) {
          const char* characterName = info->name;
          this->m_characterWindows[column]->SetTextFitted(characterName);
          UIStaticText* name = this->m_characterWindows[column];
          name->Move(
            (column % 5) * 157 - this->TextWidth(name->GetText().c_str(), 0, 0, 12, 0, 0) / 2 + 88,
            (column / 5) * 195 + 189
          );
        }
      }

      this->InvalidateChildren();
      this->UpdateCharacterInfo();
      break;
    }
    }
    break;
  case UM_DELETE:
    this->SendMsg(nullptr, UM_COMMAND, ID_DELETE, 0, 0, 0);
    break;
  case UM_SETSTATE:
    if (!this->m_gameStartPending) {
      this->m_pageSlot = argument1;
    }
    break;
  case UM_LEFTPUSH:
    if (this->m_gameStartPending) {
      break;
    }
    if (g_windowMgr.menuWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (g_windowMgr.HasModalWindow() != 1 && this->m_navigationBlocked != true) {
      if (--this->m_pageSlot < 0) {
        if (this->m_page <= 0) {
          this->m_pageSlot = 0;
          break;
        }
        this->SendMsg(nullptr, UM_COMMAND, ID_PREV_PAGE, 0, 0, 0);
        this->m_pageSlot = this->m_slotsPerPage - 1;
      }
      for (int index = 0; index < this->m_slotsPerPage; ++index) {
        if (index == this->m_pageSlot) {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        } else {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      g_charInfo.slot = static_cast<unsigned char>(this->m_page * this->m_slotsPerPage + this->m_pageSlot);
      this->UpdateCharacterInfo();
      this->SaveCurrentSlot();
    }
    break;
  case UM_RIGHTPUSH:
    if (this->m_gameStartPending) {
      break;
    }
    if (g_windowMgr.menuWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (g_windowMgr.HasModalWindow() != 1 && this->m_navigationBlocked != true) {
      const int previous = this->m_pageSlot;
      this->m_pageSlot = previous + 1;
      if (this->m_page * this->m_slotsPerPage + this->m_pageSlot >= this->m_maxCharacters) {
        this->m_pageSlot = previous;
        break;
      }
      if (this->m_pageSlot >= this->m_slotsPerPage) {
        if (this->m_page < this->m_pageCount - 1) {
          this->SendMsg(nullptr, UM_COMMAND, ID_NEXT_PAGE, 0, 0, 0);
        }
        this->m_pageSlot %= this->m_slotsPerPage * this->m_page;
      }
      for (int index = 0; index < this->m_slotsPerPage; ++index) {
        if (index == this->m_pageSlot) {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        } else {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      g_charInfo.slot = static_cast<unsigned char>(this->m_page * this->m_slotsPerPage + this->m_pageSlot);
      this->UpdateCharacterInfo();
      this->SaveCurrentSlot();
    }
    break;
  case UM_UPPUSH:
    if (this->m_gameStartPending) {
      break;
    }
    if (g_windowMgr.menuWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (g_windowMgr.HasModalWindow() != 1 && this->m_navigationBlocked != true) {
      int& slot = this->m_pageSlot;
      const int previous = slot;
      slot -= 5;
      if (slot < 0) {
        if (this->m_page <= 0) {
          slot = previous;
          break;
        }
        this->SendMsg(nullptr, UM_COMMAND, ID_PREV_PAGE, 0, 0, 0);
        this->m_pageSlot += this->m_slotsPerPage;
      }
      for (int index = 0; index < this->m_slotsPerPage; ++index) {
        if (index == slot) {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        } else {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      g_charInfo.slot = static_cast<unsigned char>(this->m_page * this->m_slotsPerPage + slot);
      this->UpdateCharacterInfo();
      this->SaveCurrentSlot();
    }
    break;
  case UM_DOWNPUSH:
    if (this->m_gameStartPending) {
      break;
    }
    if (g_windowMgr.menuWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }
    if (g_windowMgr.HasModalWindow() != 1 && this->m_navigationBlocked != true) {
      this->m_pageSlot += 5;
      if (this->m_page * this->m_slotsPerPage + this->m_pageSlot >= this->m_maxCharacters) {
        this->m_pageSlot -= 5;
        break;
      }
      if (this->m_pageSlot >= this->m_slotsPerPage) {
        if (this->m_page < this->m_pageCount - 1) {
          this->SendMsg(nullptr, UM_COMMAND, ID_NEXT_PAGE, 0, 0, 0);
        }
        this->m_pageSlot %= this->m_slotsPerPage * this->m_page;
      }
      for (int index = 0; index < this->m_slotsPerPage; ++index) {
        if (index == this->m_pageSlot) {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        } else {
          this->m_slotButtons2[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      g_charInfo.slot = static_cast<unsigned char>(this->m_page * this->m_slotsPerPage + this->m_pageSlot);
      this->UpdateCharacterInfo();
      this->SaveCurrentSlot();
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x007D9090
// FUNCTION: fn_09595
void UINewSelectCharWnd::EnableButtonById(int id) {
  switch (id) {
  case SELECTCHAR_BUTTON_CHANGE_SECOND_PASSWORD:
    this->m_button416->Enable(1);
    break;
  case SELECTCHAR_BUTTON_EDIT_SECOND_PASSWORD:
    this->m_button417->Enable(1);
    break;
  }
}

// OFFSET: 0x007D90E0
// FUNCTION: fn_09596
__declspec(noinline) void UINewSelectCharWnd::UpdateDeleteButtons() {
  const int slot = this->m_slotsPerPage * this->m_page + this->m_pageSlot;
  if (slot >= this->m_totalSlots) {
    return;
  }

  if (this->m_slotStatus[slot] == 1) {
    UIButton* button = this->m_windowC0;
    button->SetDisabled(1);
    button->Invalidate();
    this->m_windowC4->Enable(0);
    this->m_window100->Enable(0);
    return;
  }

  const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, slot, 0, 0, 0));
  if (!info) {
    return;
  }

  if (info->deleteDate > 0) {
    UIButton* button = this->m_windowC0;
    button->SetDisabled(1);
    button->Invalidate();
    this->m_window100->Enable(1);
    this->m_windowC4->Enable(1);
    Timestamp deleteDate(info->deleteDate);
    if (deleteDate.IsBeforeNow() == 1) {
      this->m_window100->Enable(1);
    } else {
      this->m_window100->Enable(0);
    }
  } else {
    UIButton* button = this->m_windowC0;
    button->SetDisabled(0);
    button->Invalidate();
    this->m_window100->Enable(0);
    this->m_windowC4->Enable(0);
  }
}

// OFFSET: 0x007D9260
// FUNCTION: fn_09597
void UINewSelectCharWnd::UpdateSlotButtons() {
  for (int index = 0; index < this->m_slotsPerPage; ++index) {
    const int slot = this->m_page * this->m_slotsPerPage + index;
    if (slot >= this->m_totalSlots) {
      continue;
    }

    static_cast<UISlotBmpButton*>(this->m_slotButtons2[index])->SetSlot(this->m_slotStatus[slot] ? -1 : slot, slot);
    if (slot >= g_session.m_producibleSlotCount) {
      this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
    } else if (this->m_slotStatus[slot] == 1) {
      if (slot < g_session.m_validSlotCount) {
        this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 0, 0, 0, 0);
      } else {
        this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
      }
    } else {
      this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
    }
  }

  this->InvalidateChildren();
}

// OFFSET: 0x007D9310
// FUNCTION: fn_09598
void UINewSelectCharWnd::UpdateCharacterInfo() {
  const int current = this->m_page * this->m_slotsPerPage + this->m_pageSlot;
  if (current >= this->m_totalSlots) {
    return;
  }

  const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, current, 0, 0, 0));
  if (info) {
    this->m_slotButtons[0]->SetTextFitted(g_session.GetJobName(info->job, info->sex));
    this->m_slotButtons[1]->SetTextFitted(FormatOwnedString("%d", info->level).c_str());
    this->m_slotButtons[2]->SetTextFitted(FormatOwnedString("%lld", info->exp).c_str());
    this->m_slotButtons[3]->SetTextFitted(FormatOwnedString("%lld", info->hp).c_str());
    this->m_slotButtons[4]->SetTextFitted(FormatOwnedString("%lld", info->sp).c_str());
    auto& stats = info->stats;
    this->m_slotButtons[5]->SetTextFitted(FormatOwnedString("%d", stats[0]).c_str());
    this->m_slotButtons[6]->SetTextFitted(FormatOwnedString("%d", stats[1]).c_str());
    this->m_slotButtons[7]->SetTextFitted(FormatOwnedString("%d", stats[2]).c_str());
    this->m_slotButtons[8]->SetTextFitted(FormatOwnedString("%d", stats[3]).c_str());
    this->m_slotButtons[9]->SetTextFitted(FormatOwnedString("%d", stats[4]).c_str());
    this->m_slotButtons[10]->SetTextFitted(FormatOwnedString("%d", stats[5]).c_str());
    this->m_slotButtons[11]->SetTextFitted(g_session.GetMapDisplayName(info->mapName));
  } else {
    for (int index = 0; index < 12; ++index) {
      this->m_slotButtons[index]->SetText("", 0);
    }
  }

  UIButton* button = this->m_windowFC;
  const char status = this->m_slotStatus[current];
  if (status == 1) {
    button->SetDisabled(status);
    button->Invalidate();
  } else {
    button = this->m_windowFC;
    button->SetDisabled(0);
    button->Invalidate();
  }

  for (int index = 0; index < this->m_slotsPerPage; ++index) {
    const int slot = this->m_page * this->m_slotsPerPage + index;
    if (slot >= this->m_totalSlots) {
      continue;
    }

    static_cast<UISlotBmpButton*>(this->m_slotButtons2[index])->SetSlot(this->m_slotStatus[slot] ? -1 : slot, slot);
    if (slot >= g_session.m_producibleSlotCount) {
      this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
    } else if (this->m_slotStatus[slot] == 1) {
      if (slot < g_session.m_validSlotCount) {
        this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 0, 0, 0, 0);
      } else {
        this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
      }
    } else {
      this->m_slotButtons2[index]->SendMsg(nullptr, UM_SET_CHARACTER_SLOT_STYLE, 1, 0, 0, 0);
    }
  }

  this->InvalidateChildren();
  this->UpdateDeleteButtons();
}

// OFFSET: 0x007D97B0
// FUNCTION: fn_09599
void UINewSelectCharWnd::SaveCurrentSlot() {
  HKEY key;
  DWORD disposition = 0;
  if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, g_subKey, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
    DWORD slot = this->m_slotsPerPage * this->m_page + this->m_pageSlot;
    RegSetValueExA(key, "CURSLOT", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&slot), sizeof(slot));
    RegCloseKey(key);
  }
}
