#include "UI/SelectPackageItemBox/SelectPackageItemBox.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/WindowId.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Render/Renderer.h"
#include "UI/Items/UIGameItem.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Effects/Core/CellRangeEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Particles/Particle.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <new>

// OFFSET: 0x00A68DF0
// FUNCTION: fn_51263
CUIGameItemWithNum::~CUIGameItemWithNum() = default;

// OFFSET: 0x00A6F700
// FUNCTION: fn_49374
// OFFSET: 0x00A6F7F0
// FUNCTION: fn_16774
SelectPackageItemBox::CUIItemInfo::~CUIItemInfo() {
}

// OFFSET: 0x00A6F750
// FUNCTION: fn_49376
// OFFSET: 0x00A6F860
// FUNCTION: fn_16775
CUISelectPackageItemBox::~CUISelectPackageItemBox() {
}

// OFFSET: 0x00A6F7A0
// FUNCTION: fn_49377
// OFFSET: 0x00A6F8D0
// FUNCTION: fn_16776
SelectPackageItemBox::CUITabInfo::~CUITabInfo() {
}

// OFFSET: 0x00A6DF80
// FUNCTION: fn_52421
template <>
void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::SelectItem(CUIListItem* item) {
  if (this->layoutFlag) {
    return;
  }
  for (SelectPackageItemBox::CUIItemInfo* other : this->items) {
    if (item != other) {
      other->SetSelected(0);
    }
  }
  item->SetSelected(1);
  if (item->index == this->selected && this->selectionFlag) {
    return;
  }
  SelectPackageItemBox::CUIItemInfo* selectedItem = dynamic_cast<SelectPackageItemBox::CUIItemInfo*>(item);
  if (!selectedItem) {
    return;
  }
  this->selected = selectedItem->index;
  if (this->onSelect && this->selected >= 0 && this->selected < this->data.size()) {
    auto node = this->data.begin();
    for (int count = this->selected; count > 0; --count) {
      ++node;
    }
    this->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x00A6E060
// FUNCTION: fn_52422
template <>
void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::SelectItem(CUIListItem* item) {
  if (this->layoutFlag) {
    return;
  }
  for (SelectPackageItemBox::CUITabInfo* other : this->items) {
    if (item != other) {
      other->SetSelected(0);
    }
  }
  item->SetSelected(1);
  if (item->index == this->selected && this->selectionFlag) {
    return;
  }
  SelectPackageItemBox::CUITabInfo* selectedItem = dynamic_cast<SelectPackageItemBox::CUITabInfo*>(item);
  if (!selectedItem) {
    return;
  }
  this->selected = selectedItem->index;
  if (this->onSelect && this->selected >= 0 && this->selected < this->data.size()) {
    auto node = this->data.begin();
    for (int count = this->selected; count > 0; --count) {
      ++node;
    }
    this->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x00A69550
// FUNCTION: fn_52260
template <>
std::optional<ITEM_INFO*> CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::SelectedData() {
  const int index = this->selected;
  if (index >= 0 && index < this->data.size()) {
    auto node = this->data.begin();
    std::advance(node, index);
    return &*node;
  }
  return std::nullopt;
}

// OFFSET: 0x00A6D100
// FUNCTION: fn_52261
template <>
void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::HighlightItem(CUIListItem* item) {
  for (SelectPackageItemBox::CUIItemInfo* other : this->items) {
    other->SetHighlighted(item == other);
  }
}

// OFFSET: 0x00A695A0
// FUNCTION: fn_52262
template <>
std::optional<SelectPackageItemBox::CTabInfoData*> CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::SelectedData() {
  const int index = this->selected;
  if (index >= 0 && index < this->data.size()) {
    auto node = this->data.begin();
    std::advance(node, index);
    return &*node;
  }
  return std::nullopt;
}

// OFFSET: 0x00A6D150
// FUNCTION: fn_52263
template <>
void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::HighlightItem(CUIListItem* item) {
  for (SelectPackageItemBox::CUITabInfo* other : this->items) {
    other->SetHighlighted(item == other);
  }
}

// OFFSET: 0x00A684E0
// FUNCTION: fn_16646
template <>
CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::CUIListBoxEx()
    : CUIControl(), scrollBar(nullptr), itemWidth(0), rowHeight(0), itemX(0), itemY(0), layoutFlag(0), selected(-1),
      selectionFlag(1), rebind(0) {
}

// OFFSET: 0x00A686A0
// FUNCTION: fn_16647
template <>
CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::CUIListBoxEx()
    : CUIControl(), scrollBar(nullptr), itemWidth(0), rowHeight(0), itemX(0), itemY(0), layoutFlag(0), selected(-1),
      selectionFlag(1), rebind(0) {
}

// OFFSET: 0x00A68860
// FUNCTION: fn_16648
template <>
CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::~CUIListBoxEx() {
}

// OFFSET: 0x00A689C0
// FUNCTION: fn_16649
template <>
CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::~CUIListBoxEx() {
}

// OFFSET: 0x00A694F0
// FUNCTION: fn_16661
void CUISelectPackageItemBox::Initialize() {
  this->m_ownsBackgroundColor = false;
  this->m_ownsBorderColor = false;
  this->Resize(387, 283);
  this->Move(0, 0);
  this->OnCreate(this->geometry.width, this->geometry.height);
  this->OnInit();
  this->SetSkinColors(0, 0, 0, 0);
  this->m_buttonBarStyle = 3;
}

// OFFSET: 0x00A695F0
// FUNCTION: fn_16662
template <>
void CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::OnCreate(int width, int height) {
  this->scrollBar = new CUIVScrollBar();
  this->scrollBar->Show(WINDOW_HIDDEN);
  this->scrollBar->SetOnChange([this](int position) { this->OnScroll(position); });
  this->AddChild(this->scrollBar);
}

// OFFSET: 0x00A696C0
// FUNCTION: fn_16663
template <>
void CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::OnCreate(int width, int height) {
  this->scrollBar = new CUIVScrollBar();
  this->scrollBar->Show(WINDOW_HIDDEN);
  this->scrollBar->SetOnChange([this](int position) { this->OnScroll(position); });
  this->AddChild(this->scrollBar);
}

template <class T, class D> struct ListHighlightCallback {
  virtual ~ListHighlightCallback() = default;

  /* 0004 */ CUIListBoxEx<T, D>* list;

  void operator()(CUIListItem* const& item);
};

template <class T, class D> struct ListSelectCallback {
  virtual ~ListSelectCallback() = default;

  /* 0004 */ CUIListBoxEx<T, D>* list;

  void operator()(CUIListItem* const& item);
};

// OFFSET: 0x00A6E970
// FUNCTION: fn_16709
template <>
void ListHighlightCallback<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::operator()(CUIListItem* const& item) {
  CUIListItem* highlighted = item;
  for (SelectPackageItemBox::CUIItemInfo* entry : this->list->items) {
    entry->SetHighlighted(highlighted == entry);
  }
}

// OFFSET: 0x00A6E9C0
// FUNCTION: fn_16710
template <>
void ListHighlightCallback<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::operator()(CUIListItem* const& item) {
  CUIListItem* highlighted = item;
  for (SelectPackageItemBox::CUITabInfo* entry : this->list->items) {
    entry->SetHighlighted(highlighted == entry);
  }
}

// OFFSET: 0x00A6EA90
// FUNCTION: fn_16715
template <>
void ListSelectCallback<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::operator()(CUIListItem* const& item) {
  CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>* list = this->list;
  CUIListItem* selection = item;
  if (list->layoutFlag) {
    return;
  }

  for (SelectPackageItemBox::CUIItemInfo* entry : list->items) {
    if (selection != entry) {
      entry->SetSelected(false);
    }
  }

  selection->SetSelected(true);
  if (selection->index == list->selected && list->selectionFlag) {
    return;
  }

  SelectPackageItemBox::CUIItemInfo* selectedItem = dynamic_cast<SelectPackageItemBox::CUIItemInfo*>(selection);
  if (!selectedItem) {
    return;
  }

  const int selectedIndex = selectedItem->index;
  list->selected = selectedIndex;
  if (list->onSelect && selectedIndex >= 0 && static_cast<unsigned int>(selectedIndex) < list->data.size()) {
    auto node = list->data.begin();
    for (int index = selectedIndex; index > 0; --index) {
      ++node;
    }
    list->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x00A6EB70
// FUNCTION: fn_16716
template <>
void ListSelectCallback<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::operator()(CUIListItem* const& item) {
  CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>* list = this->list;
  CUIListItem* selection = item;
  if (list->layoutFlag) {
    return;
  }

  for (SelectPackageItemBox::CUITabInfo* entry : list->items) {
    if (selection != entry) {
      entry->SetSelected(false);
    }
  }

  selection->SetSelected(true);
  if (selection->index == list->selected && list->selectionFlag) {
    return;
  }

  SelectPackageItemBox::CUITabInfo* selectedTab = dynamic_cast<SelectPackageItemBox::CUITabInfo*>(selection);
  if (!selectedTab) {
    return;
  }

  const int selectedIndex = selectedTab->index;
  list->selected = selectedIndex;
  if (list->onSelect && selectedIndex >= 0 && static_cast<unsigned int>(selectedIndex) < list->data.size()) {
    auto node = list->data.begin();
    for (int index = selectedIndex; index > 0; --index) {
      ++node;
    }
    list->onSelect(selectedTab, *node);
  }
}

// OFFSET: 0x00A6FBC0
// FUNCTION: fn_16779
void CUISelectPackageItemBox::OnCancel() {
}

// OFFSET: 0x00A6FBD0
// FUNCTION: fn_45494
void CUISelectPackageItemBox::OnClickClose() {
  g_windowMgr.CloseWindow(WID_SELECTPACKAGEITEMBOX);
}

// OFFSET: 0x00A6FBE0
// FUNCTION: fn_16780
void CUISelectPackageItemBox::OnOk() {
  const int index = this->tabList->selected;
  if (index < 0 || static_cast<unsigned int>(index) >= this->tabList->data.size()) {
    return;
  }

  auto it = this->tabList->data.begin();
  if (index > 0) {
    int count = index;
    do {
      ++it;
      --count;
    } while (count > 0);
  }
  const int result = g_windowMgr.Confirm(
    FormatOwnedString(LookupMessage(MSI_PACKAGEITEM_SELECT), it->name.c_str()).c_str(), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0
  );
  if (result == ID_YES) {
    g_modeMgr.GetGameMode()->SendMsg(MM_USE_PACKAGEITEM, this->sourceIndex, this->packageId, index, 0);
  }
}

// OFFSET: 0x00A6FE00
// FUNCTION: fn_45493
void CUISelectPackageItemBox::OnClose() {
  this->OnClickClose();
}

// OFFSET: 0x00A6FE10
// FUNCTION: fn_16782
void CUISelectPackageItemBox::OnSelectItem(SelectPackageItemBox::CUIItemInfo*, const ITEM_INFO&) {
}

// OFFSET: 0x00A6FA60
// FUNCTION: fn_52346
template <>
int CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>::EmplaceData(SelectPackageItemBox::CTabInfoData&& value, bool refresh) {
  this->data.push_back(std::move(value));
  if (refresh) {
    this->UpdateScrollBar();
  }
  return this->data.size() - 1;
}

// OFFSET: 0x00A6F940
// FUNCTION: fn_51407
template <>
int CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>::AddData(const ITEM_INFO& value, bool refresh) {
  this->data.push_back(value);
  if (refresh) {
    this->UpdateScrollBar();
  }
  return this->data.size() - 1;
}

namespace SelectPackageItemBox {
// OFFSET: 0x00A703A0
// FUNCTION: fn_16784
void CUIItemInfo::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x00A703B0
// FUNCTION: fn_16785
void CUIItemInfo::OnInit() {
  auto* const item = this->gameItem;
  item->showOverlay = 1;
  item->Invalidate();
}

// OFFSET: 0x00A705E0
// FUNCTION: fn_16787
void CUITabInfo::OnInit() {
}
}

// OFFSET: 0x00A709E0
// FUNCTION: fn_16789
void CUISelectPackageItemBox::OnSelectTab(SelectPackageItemBox::CUITabInfo*, const SelectPackageItemBox::CTabInfoData& data) {
  this->itemList->ClearData();
  std::optional<std::vector<ITEM_INFO>*> items = CSelectPackageItemMgr::GetInstance()->FindItems(data.packageId, data.tabIndex);
  if (!items) {
    return;
  }

  for (const ITEM_INFO& item : **items) {
    this->itemList->AddData(item, false);
  }

  this->itemList->UpdateScrollBar();
}

// OFFSET: 0x00A69790
// FUNCTION: fn_16664
void SelectPackageItemBox::CUIItemInfo::OnCreate(int width, int height) {
  this->image = new CUIStaticImage();
  this->image->SetSize(200, 34);
  this->image->Move(0, 0);
  // GLOBAL: gl_25124
  this->image->SetImage(std::string(OBFUSCATE_SOURCE_TEXT("유저인터페이스\\selectpackage\\item_list.bmp", 0xD97D5DBDBB2F2709ULL)));
  this->AddChild(this->image);

  this->gameItem = new CUIGameItemWithNum;
  this->gameItem->SetMode(0);
  this->gameItem->SetScale(100);
  this->gameItem->Move(6, 5);
  this->gameItem->showNameTooltip = 1;
  this->gameItem->allowItemInfo = 1;
  this->AddChild(this->gameItem);

  this->nameText = new CUIStaticText();
  this->nameText->SetSize(148, 24);
  this->nameText->Move(45, 5);
  this->nameText->SetText("");
  this->nameText->SetFitText(1);
  this->nameText->SetAlign(TA_LEFT, TA_CENTER);
  // GLOBAL: gl_25125
  this->nameText->SetFont(std::string(OBFUSCATE_SOURCE_TEXT("Gulim", 0xED796785D1DF137FULL)));
  this->nameText->SetFontHeight(12);
  this->nameText->SetBold(0);
  this->nameText->SetColor(0);
  this->nameText->SetShadow(1, 0xE7E7E7);
  this->nameText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->nameText);
}

// OFFSET: 0x00A69DB0
// FUNCTION: fn_45491
void CUISelectPackageItemBox::OnCreate(int width, int height) {
  this->title = new CUITitleBar();
  this->title->SetSize(387, 17);
  this->title->Move(0, 0);
  this->title->SetImages(
    OBFUSCATE_DECRYPT(0xF14F79170939C7F1ULL, OBFUSCATE_SOURCE_ARRAY_CHAR("유저인터페이스\\basic_interface\\titlebar_left.bmp", 0xF14F79170939C7F1ULL)),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\titlebar_mid.bmp", 0xA5FD29D7AB6DC59FULL),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\titlebar_right.bmp", 0xDD3913D5D7F97BE1ULL)
  );
  this->AddChild(this->title);

  CUIStaticText* titleText = new CUIStaticText();
  titleText->SetSize(250, 17);
  titleText->Move(18, 0);
  titleText->SetText("");
  titleText->SetFitText(0);
  titleText->SetAlign(TA_LEFT, TA_CENTER);
  titleText->SetFont(OBFUSCATE_SOURCE_TEXT("Gulim", 0x050505679903579BULL));
  titleText->SetFontHeight(12);
  titleText->SetBold(0);
  titleText->SetColor(0);
  titleText->SetShadow(1, 0xFFFFFF);
  titleText->SetOutline(0, 0xFFFFFF);
  CUITitleBar* titleBar = this->title;
  titleBar->titleText = titleText;
  titleBar->AddChild(titleText);

  CUIImageButton* systemButton = new CUIImageButton();
  systemButton->SetSize(11, 11);
  systemButton->Move(3, 3);
  systemButton->SetOnClick([this]() { this->OnCancel(); });
  systemButton->disabled = 0;
  systemButton->Invalidate();
  systemButton->SetImages(
    OBFUSCATE_SOURCE_TEXT("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0x83EFBFBB37EDBDBDULL),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0xBF2B4B31397FF5A7ULL),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0x23BBD58F8B5FF5C9ULL),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0xC517FB932D95BB6DULL)
  );
  this->title->AddChild(systemButton);

  CUIImageButton* closeButton = new CUIImageButton();
  closeButton->SetSize(11, 11);
  closeButton->Move(373, 3);
  closeButton->SetOnClick([this]() { this->OnClose(); });
  closeButton->disabled = 0;
  closeButton->Invalidate();
  closeButton->SetImages(
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0x03772763F96D9DA5ULL),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0x0B7109397F6B1387ULL),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0x13E33FA1A591AB67ULL),
    OBFUSCATE_TEXT("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0x17A9E5BF39AD4737ULL)
  );
  this->title->SetSecondButton(closeButton);

  CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>* tabList =
    new CUIListBoxEx<SelectPackageItemBox::CUITabInfo, SelectPackageItemBox::CTabInfoData>();
  this->tabList = tabList;
  tabList->itemWidth = 159;
  tabList->rowHeight = 34;
  tabList->SetSize(172, 238);
  this->tabList->Move(1, 17);
  this->tabList->SetOnSelect([this](SelectPackageItemBox::CUITabInfo* tab, const SelectPackageItemBox::CTabInfoData& data) { this->OnSelectTab(tab, data); });
  this->tabList->SetBinder([this](SelectPackageItemBox::CUITabInfo* tab, const SelectPackageItemBox::CTabInfoData& data) { this->BindTab(tab, data); });
  this->tabList->SetImages(
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\btn_set_list.bmp", 0x9949BFD527532943ULL),
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\btn_set_press.bmp", 0xCD8F077123FB7D6FULL),
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\btn_set_list.bmp", 0x637B959D55771F69ULL),
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\btn_set_list.bmp", 0xD1413DBB01CD8B51ULL)
  );
  tabList = this->tabList;
  tabList->itemX = 13;
  tabList->itemY = 0;
  this->tabList->scrollBar->SetSize(13, 238);
  this->tabList->scrollBar->Move(0, 0);
  this->tabList->scrollBar->step = 34;
  this->tabList->SetScrollBarButtonImages(
    OBFUSCATE_TEXT("유저인터페이스\\scroll0up.bmp", 0x758F1D0B4F7705B9ULL),
    OBFUSCATE_TEXT("유저인터페이스\\scroll0down.bmp", 0x891B232D09451965ULL)
  );
  this->tabList->SetScrollBarBackground(OBFUSCATE_TEXT("유저인터페이스\\scroll0mid.bmp", 0xF161095D0DE18F95ULL));
  this->tabList->SetScrollBarThumbImages(
    OBFUSCATE_TEXT("유저인터페이스\\scroll0bar_up.bmp", 0xEDC74F6D13DF71EFULL),
    OBFUSCATE_TEXT("유저인터페이스\\scroll0bar_mid.bmp", 0x75ADC57D87EFBD8FULL),
    OBFUSCATE_TEXT("유저인터페이스\\scroll0bar_down.bmp", 0x2BAD156DE3E1F9D9ULL)
  );
  this->tabList->RebuildItems();
  this->AddChild(this->tabList);

  CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>* itemList = new CUIListBoxEx<SelectPackageItemBox::CUIItemInfo, ITEM_INFO>();
  this->itemList = itemList;
  itemList->itemWidth = 200;
  itemList->rowHeight = 34;
  itemList->SetSize(213, 238);
  this->itemList->Move(173, 17);
  this->itemList->SetOnSelect([this](SelectPackageItemBox::CUIItemInfo* item, const ITEM_INFO& data) { this->OnSelectItem(item, data); });
  this->itemList->SetBinder([this](SelectPackageItemBox::CUIItemInfo* item, const ITEM_INFO& data) { this->BindItem(item, data); });
  this->itemList->SetImages(
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\item_list.bmp", 0x2FEB8739E5975BD1ULL),
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\item_list.bmp", 0x33133B977BCD03CDULL),
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\item_list.bmp", 0xA12DAB392545D72FULL),
    OBFUSCATE_TEXT("유저인터페이스\\selectpackage\\item_list.bmp", 0x6BA1C1132F033B75ULL)
  );
  itemList = this->itemList;
  itemList->itemX = 0;
  itemList->itemY = 0;
  this->itemList->scrollBar->SetSize(13, 238);
  this->itemList->scrollBar->Move(200, 0);
  this->itemList->scrollBar->step = 34;
  this->itemList->SetScrollBarButtonImages(
    OBFUSCATE_TEXT("유저인터페이스\\scroll0up.bmp", 0xEF6D1D893F2B2DC5ULL),
    OBFUSCATE_TEXT("유저인터페이스\\scroll0down.bmp", 0x234977DDB54BC71DULL)
  );
  this->itemList->SetScrollBarBackground(OBFUSCATE_TEXT("유저인터페이스\\scroll0mid.bmp", 0x6FE153231D879777ULL));
  this->itemList->SetScrollBarThumbImages(
    OBFUSCATE_TEXT("유저인터페이스\\scroll0bar_up.bmp", 0x39A39F87DD5F535BULL),
    OBFUSCATE_TEXT("유저인터페이스\\scroll0bar_mid.bmp", 0x9171997D6963C9F7ULL),
    OBFUSCATE_TEXT("유저인터페이스\\scroll0bar_down.bmp", 0x4F99DF03C3EF31B7ULL)
  );
  this->itemList->RebuildItems();
  this->AddChild(this->itemList);

  this->okButton = new CUIBasicButton();
  this->okButton->Create(42, 20);
  this->okButton->Move(279, 259);
  this->okButton->SetOnClick([this]() { this->OnOk(); });
  CUIBasicButton* okButton = this->okButton;
  okButton->disabled = 0;
  okButton->Invalidate();
  this->okButton->SetText(OBFUSCATE_SOURCE_TEXT("확인", 0xE52DF30DCBAF7125ULL));
  this->okButton->SetAutoWidth(1);
  this->AddChild(this->okButton);

  this->cancelButton = new CUIBasicButton();
  this->cancelButton->Create(42, 20);
  this->cancelButton->Move(331, 259);
  this->cancelButton->SetOnClick([this]() { this->OnClickClose(); });
  CUIBasicButton* cancelButton = this->cancelButton;
  cancelButton->disabled = 0;
  cancelButton->Invalidate();
  this->cancelButton->SetText(OBFUSCATE_SOURCE_TEXT("닫기", 0xCFF3899D95AF355FULL));
  this->cancelButton->SetAutoWidth(1);
  this->AddChild(this->cancelButton);
}

// OFFSET: 0x00A6CDE0
// FUNCTION: fn_16665
void SelectPackageItemBox::CUITabInfo::OnCreate(int width, int height) {
  this->nameText = new CUIStaticText();
  this->nameText->SetSize(148, 34);
  this->nameText->Move(11, 0);
  this->nameText->SetText("");
  this->nameText->SetFitText(0);
  this->nameText->SetAlign(TA_LEFT, TA_CENTER);
  // GLOBAL: gl_25123
  this->nameText->SetFont(std::string(OBFUSCATE_SOURCE_TEXT("Gulim", 0xE7978FB5A94DD7FDULL)));
  this->nameText->SetFontHeight(12);
  this->nameText->SetBold(0);
  this->nameText->SetColor(0);
  this->nameText->SetShadow(0, 0xFFFFFF);
  this->nameText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->nameText);
}

// OFFSET: 0x00A6FE20
// FUNCTION: fn_16783
void CUISelectPackageItemBox::BindItem(SelectPackageItemBox::CUIItemInfo* item, const ITEM_INFO& data) {
  std::string image(OBFUSCATE_SOURCE_TEXT("유저인터페이스\\selectpackage\\item_list.bmp", 0x3F5315DFE32B4FAFULL));
  if (data.expireTime > 0) {
    if (data.optionCount > 0) {
      image = std::string(OBFUSCATE_SOURCE_TEXT("유저인터페이스\\selectpackage\\item_list_timeran.bmp", 0x31956551B311FD95ULL));
    } else {
      image = std::string(OBFUSCATE_SOURCE_TEXT("유저인터페이스\\selectpackage\\item_list_time.bmp", 0x393D916561BDC391ULL));
    }
  } else if (data.optionCount > 0) {
    image = std::string(OBFUSCATE_SOURCE_TEXT("유저인터페이스\\selectpackage\\item_list_ranop.bmp", 0xED5143E7C1B39315ULL));
  }

  item->image->SetImage(image);
  item->gameItem->SetItem(data);
  item->nameText->SetText(data.DisplayName(0));
}

// OFFSET: 0x00A703D0
// FUNCTION: fn_16786
void CUISelectPackageItemBox::OnInit() {
  this->Move((g_renderer->viewport.width - this->geometry.width) / 2, (g_renderer->viewport.height - this->geometry.height) / 2);
  auto* const list = this->itemList;
  list->layoutFlag = 1;
  list->Invalidate();
  auto* const ok = this->okButton;
  ok->disabled = 1;
  ok->Invalidate();
  this->okButton->SetText(LookupMessage(MSI_OK));
  this->cancelButton->SetText(LookupMessage(MSI_CLOSE));
}

// INLINED
static std::map<int, std::map<int, SelectPackageTab>>::iterator FindPackage(CSelectPackageItemMgr& manager, int packageId) {
  return manager.m_packages.find(packageId);
}

// OFFSET: 0x00A705F0
// FUNCTION: fn_16788
void CUISelectPackageItemBox::Open(int sourceIndex) {
  this->tabList->ClearData();
  this->itemList->ClearData();
  this->title->SetTitle("");
  this->sourceIndex = sourceIndex;
  const ITEM_INFO item = g_session.LookupClientItemByIdentity(this->sourceIndex);
  if (item.itemIndex <= 0) {
    return;
  }

  this->packageId = std::atoi(item.itemId.c_str());
  this->title->SetTitle(FindItemDescription(this->packageId).identifiedName);

  CSelectPackageItemMgr* manager = CSelectPackageItemMgr::GetInstance();
  auto package = FindPackage(*manager, this->packageId);
  if (package != manager->m_packages.end()) {
    for (const auto& tab : package->second) {
      const std::string& name = tab.second.name;
      const int tabId = tab.first;
      auto* tabList = this->tabList;
      SelectPackageItemBox::CTabInfoData data(this->packageId, tabId, name);
      tabList->EmplaceData(std::move(data), false);
    }
    this->tabList->UpdateScrollBar();
  }

  {
    auto* okButton = this->okButton;
    okButton->disabled = 0;
    okButton->Invalidate();
  }
}

// OFFSET: 0x00A70B90
// FUNCTION: fn_16790
void CUISelectPackageItemBox::BindTab(SelectPackageItemBox::CUITabInfo* tab, const SelectPackageItemBox::CTabInfoData& data) {
  tab->nameText->SetText(data.name);
}

// OFFSET: 0x00A69350
// FUNCTION: fn_16658
CUIFrameWnd* CreateSelectPackageItemBox() {
  return new CUISelectPackageItemBox();
}

struct UIRegistration {
  // INLINED
  UIRegistration(int id, std::function<CUIFrameWnd*()> factory) {
    Singleton<CUIRegisterMgr>::GetInstance()->Register(id, factory);
  }
};

// OFFSET: 0x0049B670
// FUNCTION: fn_45555
static UIRegistration s_registered(10033, CreateSelectPackageItemBox);


// OFFSET: 0x00B431B0
// FUNCTION: fn_18876
void CCellRangeEffect::SetCellTexture(CParticle* particle) {
  if (!particle) {
    return;
  }

  const int frame = (particle->elapsedFrames + particle->columnIndex) / 10 % 3 + 1;
  std::string name("");
  switch (this->id) {
  case EF_KO_ZENKAI_WATER:
    name = static_cast<const std::string&>(FormatOwnedString("effect\\water-%d.bmp", frame));
    break;
  case EF_KO_ZENKAI_LAND:
    name = static_cast<const std::string&>(FormatOwnedString("effect\\stone-%d.bmp", frame));
    break;
  case EF_KO_ZENKAI_FIRE:
    name = static_cast<const std::string&>(FormatOwnedString("effect\\fire-%d.bmp", frame));
    break;
  case EF_KO_ZENKAI_WIND:
    name = static_cast<const std::string&>(FormatOwnedString("effect\\lightning-%d.bmp", frame));
    break;
  case EF_KO_MAKIBISHI:
    name = "effect\\makibishi.bmp";
    particle->scale = 2.5f;
    particle->destinationBlend = 6;
    break;
  default:
    break;
  }

  if (!name.empty()) {
    particle->SetTexture(name);
  }
}


template std::string::basic_string(const std::string&);
