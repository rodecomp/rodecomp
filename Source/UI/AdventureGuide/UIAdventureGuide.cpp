#include "Client/Session/Session.h"
#include "Contents/CombatTypes.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/AdventureGuide/AdventureGuideMgr.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Lists/UIListBoxTemplate.h"
#include "Render/Renderer.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Items/ItemDescription.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <cstring>
#include <format>
#include <list>
#include <regex>
#include <utility>

class CUIListBoxItemSelector {
public:
  void SetHighlighted(CUIListItem* const& item);
  void SetHighlightedEntry(CUIListItem* const& item);

private:
  /* 0000 */ void* padding_0000;
  /* 0004 */ CUIListBox<CUIListItem>* listBox;
};

template <class T, class D> class CUIListBoxExItemSelector {
public:
  void Select(CUIListItem* const& item);

private:
  /* 0000 */ void* padding_0000;
  /* 0004 */ CUIListBoxEx<T, D>* listBox;
};

template <> __declspec(noinline) void CUIListBox<AdventureGuide::CUISubTab>::SelectItem(CUIListItem* item);
template <> AdventureGuide::CUISubTab* CUIListBox<AdventureGuide::CUISubTab>::AddNewItem();
template <> AdventureGuide::CUITab* CUIListBox<AdventureGuide::CUITab>::AddNewItem();

// OFFSET: 0x009D4340
// FUNCTION: fn_52401
// OFFSET: 0x009D42B0
// FUNCTION: fn_52400
template <class T> void CUIListBox<T>::OnScroll(int position) {
  int y = 0;
  for (T* item : this->items) {
    if (position <= item->geometry.height + y && y < this->geometry.height + position) {
      item->Show(WINDOW_VISIBLE);
      item->Move(this->itemX, this->itemY - position + y);
    } else {
      item->Show(WINDOW_HIDDEN);
    }
    y += item->geometry.height;
  }
}

// OFFSET: 0x009D6610
// FUNCTION: fn_14131
template <>
void CUIListBoxExItemSelector<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::Select(CUIListItem* const& item) {
  CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>* listBox = this->listBox;
  CUIListItem* selection = item;
  if (listBox->layoutFlag) {
    return;
  }
  for (AdventureGuide::CUIItemInfo* other : listBox->items) {
    if (selection != other) {
      other->SetSelected(0);
    }
  }
  selection->SetSelected(1);
  if (selection->index == listBox->selected && listBox->selectionFlag) {
    return;
  }
  AdventureGuide::CUIItemInfo* selectedItem = dynamic_cast<AdventureGuide::CUIItemInfo*>(selection);
  if (!selectedItem) {
    return;
  }
  listBox->selected = selectedItem->index;
  if (listBox->onSelect && listBox->selected >= 0 && listBox->selected < listBox->data.size()) {
    auto node = listBox->data.begin();
    for (int count = listBox->selected; count > 0; --count) {
      ++node;
    }
    listBox->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x009D66F0
// FUNCTION: fn_14132
template <>
void CUIListBoxExItemSelector<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::Select(CUIListItem* const& item) {
  CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>* listBox = this->listBox;
  CUIListItem* selection = item;
  if (listBox->layoutFlag) {
    return;
  }
  for (AdventureGuide::CUIMonsterInfo* other : listBox->items) {
    if (selection != other) {
      other->SetSelected(0);
    }
  }
  selection->SetSelected(1);
  if (selection->index == listBox->selected && listBox->selectionFlag) {
    return;
  }
  AdventureGuide::CUIMonsterInfo* selectedItem = dynamic_cast<AdventureGuide::CUIMonsterInfo*>(selection);
  if (!selectedItem) {
    return;
  }
  listBox->selected = selectedItem->index;
  if (listBox->onSelect && listBox->selected >= 0 && listBox->selected < listBox->data.size()) {
    auto node = listBox->data.begin();
    for (int count = listBox->selected; count > 0; --count) {
      ++node;
    }
    listBox->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x009D67D0
// FUNCTION: fn_14133
template <>
void CUIListBoxExItemSelector<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::Select(CUIListItem* const& item) {
  CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>* listBox = this->listBox;
  CUIListItem* selection = item;
  if (listBox->layoutFlag) {
    return;
  }
  for (AdventureGuide::CUIQuestInfo* other : listBox->items) {
    if (selection != other) {
      other->SetSelected(0);
    }
  }
  selection->SetSelected(1);
  if (selection->index == listBox->selected && listBox->selectionFlag) {
    return;
  }
  AdventureGuide::CUIQuestInfo* selectedItem = dynamic_cast<AdventureGuide::CUIQuestInfo*>(selection);
  if (!selectedItem) {
    return;
  }
  listBox->selected = selectedItem->index;
  if (listBox->onSelect && listBox->selected >= 0 && listBox->selected < listBox->data.size()) {
    auto node = listBox->data.begin();
    for (int count = listBox->selected; count > 0; --count) {
      ++node;
    }
    listBox->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x009D68B0
// FUNCTION: fn_14134
template <>
void CUIListBoxExItemSelector<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::Select(CUIListItem* const& item) {
  CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>* listBox = this->listBox;
  CUIListItem* selection = item;
  if (listBox->layoutFlag) {
    return;
  }
  for (AdventureGuide::CUITabInfo* other : listBox->items) {
    if (selection != other) {
      other->SetSelected(0);
    }
  }
  selection->SetSelected(1);
  if (selection->index == listBox->selected && listBox->selectionFlag) {
    return;
  }
  AdventureGuide::CUITabInfo* selectedItem = dynamic_cast<AdventureGuide::CUITabInfo*>(selection);
  if (!selectedItem) {
    return;
  }
  listBox->selected = selectedItem->index;
  if (listBox->onSelect && listBox->selected >= 0 && listBox->selected < listBox->data.size()) {
    auto node = listBox->data.begin();
    for (int count = listBox->selected; count > 0; --count) {
      ++node;
    }
    listBox->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x009D8E30
// FUNCTION: fn_14272
CUIAdventureGuide::CUIAdventureGuide()
    : background(nullptr), titleBar(nullptr), characterInfo(nullptr), titleText(nullptr), intro(nullptr), quest(nullptr), monster(nullptr), item(nullptr),
      tabs(nullptr) {
}

template void CUIListBox<AdventureGuide::CUISubTab>::OnScroll(int position);
template void CUIListBox<AdventureGuide::CUITab>::OnScroll(int position);

// OFFSET: 0x009DD910
// FUNCTION: fn_52403
// OFFSET: 0x009DD8D0
// FUNCTION: fn_52402
template <class T> void CUIListBox<T>::HighlightItem(CUIListItem* item) {
  for (T* other : this->items) {
    other->SetHighlighted(item == other);
  }
}

template void CUIListBox<AdventureGuide::CUISubTab>::HighlightItem(CUIListItem* item);
template void CUIListBox<AdventureGuide::CUITab>::HighlightItem(CUIListItem* item);

// OFFSET: 0x009C28B0
// FUNCTION: fn_13993
// OFFSET: 0x009C2980
// FUNCTION: fn_13994
template <class T> void CUIListBox<T>::OnCreate(int width, int height) {
  this->scrollBar = new CUIVScrollBar();
  this->scrollBar->Show(WINDOW_HIDDEN);
  this->scrollBar->SetOnChange([this](int position) { this->OnScroll(position); });
  this->AddChild(this->scrollBar);
}

// OFFSET: 0x009C2A50
// FUNCTION: fn_13995
// OFFSET: 0x009C2B20
// FUNCTION: fn_13996
// OFFSET: 0x009C2BF0
// FUNCTION: fn_13997
// OFFSET: 0x009C2CC0
// FUNCTION: fn_13998
template <class T, class D> void CUIListBoxEx<T, D>::OnCreate(int width, int height) {
  this->scrollBar = new CUIVScrollBar();
  this->scrollBar->Show(WINDOW_HIDDEN);
  this->scrollBar->SetOnChange([this](int position) { this->OnScroll(position); });
  this->AddChild(this->scrollBar);
}

template void CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::ClearItems();
template void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::ClearItems();
template void CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::ClearItems();
template void CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::ClearItems();

// OFFSET: 0x009D2680
// FUNCTION: fn_52427
// OFFSET: 0x009D2630
// FUNCTION: fn_52426
// OFFSET: 0x009D2590
// FUNCTION: fn_52424
// OFFSET: 0x009D25E0
// FUNCTION: fn_52425
template <class T, class D> void CUIListBoxEx<T, D>::HighlightItem(CUIListItem* item) {
  for (T* other : this->items) {
    other->SetHighlighted(item == other);
  }
}

template void CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::HighlightItem(CUIListItem* item);
template void CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::HighlightItem(CUIListItem* item);
template void CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::HighlightItem(CUIListItem* item);
template void CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::HighlightItem(CUIListItem* item);

// OFFSET: 0x009C2860
// FUNCTION: fn_52415
// OFFSET: 0x009C2810
// FUNCTION: fn_52414
// OFFSET: 0x009C2770
// FUNCTION: fn_52412
// OFFSET: 0x009C27C0
// FUNCTION: fn_52413
template <class T, class D> std::optional<D*> CUIListBoxEx<T, D>::SelectedData() {
  const int index = this->selected;
  if (index >= 0 && index < this->data.size()) {
    auto node = this->data.begin();
    std::advance(node, index);
    return &*node;
  }
  return std::nullopt;
}

template std::optional<AdventureGuide::CItemData*> CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::SelectedData();
template std::optional<AdventureGuide::CMonsterData*> CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::SelectedData();
template std::optional<AdventureGuide::CQuestInfo*> CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::SelectedData();
template std::optional<Guide_Intro::Contents*> CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::SelectedData();
template int CUIListBoxEx<AdventureGuide::CUIQuestInfo, AdventureGuide::CQuestInfo>::AddData(const AdventureGuide::CQuestInfo& value, bool refresh);
template int CUIListBoxEx<AdventureGuide::CUITabInfo, Guide_Intro::Contents>::AddData(const Guide_Intro::Contents& value, bool refresh);

// OFFSET: 0x009C2D90
// FUNCTION: fn_13999
void CUIAdventureGuide::OnCreate(int width, int height) {
  this->background = new CUIStaticImage();
  this->background->SetSize(750, 468);
  this->background->Move(0, 0);
  this->background->SetImage(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\bg_guide.bmp", 0xB3CF9BEB7963DB89ULL).Text());
  this->AddChild(this->background);

  this->titleBar = new CUITitleBar();
  this->titleBar->SetSize(750, 17);
  this->titleBar->Move(0, 0);
  this->titleBar->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_left.bmp", 0x1FDB81175D1557E3ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_mid.bmp", 0xE3FB23537D2785BFULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_right.bmp", 0xB7A76BF9CD41F99FULL).Text()
  );
  this->AddChild(this->titleBar);

  CUIStaticText* title = new CUIStaticText();
  title->SetSize(100, 17);
  title->Move(18, 0);
  title->SetText("");
  title->SetFitText(0);
  title->SetAlign(TA_LEFT, TA_CENTER);
  title->SetFont(OBFUSCATE_KEY("Gulim", 0x732B390D63FD47D7ULL).Text());
  title->SetFontHeight(12);
  title->SetBold(0);
  title->SetColor(0);
  title->SetShadow(1, 0xFFFFFF);
  title->SetOutline(0, 0xFFFFFF);
  {
    CUITitleBar* titleBar = this->titleBar;
    titleBar->titleText = title;
    titleBar->AddChild(title);
  }

  CUIImageButton* menuButton = new CUIImageButton();
  menuButton->SetSize(11, 11);
  menuButton->Move(3, 3);
  menuButton->SetOnClick([this]() { this->OnButtonClick(); });
  menuButton->disabled = 0;
  menuButton->Invalidate();
  menuButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0x097389157345A787ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0x5F93A1C3A7AD7537ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0x610F7DD1EFC1C91BULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0xC5995F4B9FE96B89ULL).Text()
  );
  this->titleBar->AddChild(menuButton);

  CUIImageButton* closeButton = new CUIImageButton();
  closeButton->SetSize(11, 11);
  closeButton->Move(736, 3);
  closeButton->SetOnClick([this]() { this->OnClose(); });
  closeButton->disabled = 0;
  closeButton->Invalidate();
  closeButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0x6BF729E30729CF29ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0x3D371F5B0F7F9327ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0x1F1D51274373C1FDULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0x5DAD2D25D9259B93ULL).Text()
  );
  this->titleBar->SetSecondButton(closeButton);

  this->characterInfo = new AdventureGuide::CUICharacterInfo();
  this->characterInfo->SetSize(161, 41);
  this->characterInfo->Move(1, 19);
  this->AddChild(this->characterInfo);

  this->titleText = new CUIStaticText();
  this->titleText->SetSize(104, 20);
  this->titleText->Move(362, 28);
  this->titleText->SetText("");
  this->titleText->SetFitText(0);
  this->titleText->SetAlign(TA_CENTER, TA_CENTER);
  this->titleText->SetFont(OBFUSCATE_KEY("Gulim", 0x9D8F2D37BFFD61B7ULL).Text());
  this->titleText->SetFontHeight(14);
  this->titleText->SetBold(1);
  this->titleText->SetColor(0x89261B);
  this->titleText->SetShadow(0, 0xFFFFFF);
  this->titleText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->titleText);

  this->intro = new AdventureGuide::CUIIntro();
  this->intro->SetSize(637, 373);
  this->intro->Move(112, 63);
  this->AddChild(this->intro);

  this->quest = new AdventureGuide::CUIQuest();
  this->quest->SetSize(627, 387);
  this->quest->Move(122, 81);
  this->AddChild(this->quest);

  this->monster = new AdventureGuide::CUIMonster();
  this->monster->SetSize(627, 387);
  this->monster->Move(122, 81);
  this->AddChild(this->monster);

  this->item = new AdventureGuide::CUIItem();
  auto& item = this->item;
  item->SetSize(627, 387);
  item->Move(122, 81);
  this->AddChild(item);

  this->tabs = new CUIListBox<AdventureGuide::CUITab>();
  this->tabs->SetSize(106, 372);
  this->tabs->Move(1, 63);
  this->tabs->SetOnSelect([this](AdventureGuide::CUITab* tab) { this->OnSelectTab(tab); });
  {
    this->tabs->SetImages(
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\tab_btn_normal.bmp", 0x79DF094DD9616575ULL).Text(),
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\tab_btn_press.bmp", 0x11CB35636377DD07ULL).Text(),
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\tab_btn_over.bmp", 0x4755C1355575FD37ULL).Text(),
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\tab_btn_normal.bmp", 0x9BE3EF737387AD79ULL).Text()
    );
  }

  {
    CUIListBox<AdventureGuide::CUITab>* tabs = this->tabs;
    tabs->itemWidth = 98;
    tabs->rowHeight = 40;
  }
  {
    CUIListBox<AdventureGuide::CUITab>* tabs = this->tabs;
    tabs->itemX = 8;
    tabs->itemY = 0;
  }
  this->tabs->scrollBar->SetSize(8, 372);
  this->tabs->scrollBar->Move(0, 0);
  this->tabs->scrollBar->step = 20;
  {
    this->tabs->SetScrollBarButtonImages(
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0xB96B77B7255F8569ULL).Text(),
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0x875FCDF1E7A1795FULL).Text()
    );
  }
  {
    this->tabs->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x072D2D872D259D5BULL).Text());
  }
  {
    CUIListBox<AdventureGuide::CUITab>* tabs = this->tabs;
    tabs->SetScrollBarThumbImages(
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0xF535E561137F138DULL).Text(),
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0xD3E5516F89F161D1ULL).Text(),
      OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x5FFD7FABB5D1EF57ULL).Text()
    );
  }
  this->AddChild(this->tabs);
}

// OFFSET: 0x009DBF20
// FUNCTION: fn_45467
void CUIAdventureGuide::OnClose() {
  g_windowMgr.CloseWindow(WID_ADVENTUREGUIDE);
}

// OFFSET: 0x009DBF30
// FUNCTION: fn_52429
int AdventureGuide::CUIItemInfo::GetEquipLocation() {
  int location;
  if (this->type == TYPE_WEAPON) {
    location = this->location <= 9 ? 2 : 0x22;
  } else if (this->type == TYPE_ARMOR) {
    switch (this->location) {
    case GUIDE_EQUIP_HEAD_TOP:
      location = EQP_HEAD_TOP;
      break;
    case GUIDE_EQUIP_HEAD_MID:
      location = EQP_HEAD_MID;
      break;
    case GUIDE_EQUIP_HEAD_LOW:
      location = EQP_HEAD_LOW;
      break;
    case GUIDE_EQUIP_ARMOR:
      location = EQP_ARMOR;
      break;
    case GUIDE_EQUIP_GARMENT:
      location = EQP_GARMENT;
      break;
    case GUIDE_EQUIP_SHIELD:
      location = EQP_HAND_L;
      break;
    case GUIDE_EQUIP_SHOES:
      location = EQP_SHOES;
      break;
    case GUIDE_EQUIP_ACCESSORY_BOTH:
      location = EQP_ACC_RL;
      break;
    case GUIDE_EQUIP_ACCESSORY_RIGHT:
      location = EQP_ACC_R;
      break;
    case GUIDE_EQUIP_ACCESSORY_LEFT:
      location = EQP_ACC_L;
      break;
    default:
      location = 0;
      break;
    }
  } else {
    location = 0;
  }
  return location;
}

// OFFSET: 0x009C14F0
// FUNCTION: fn_13991
void CUIAdventureGuide::Initialize() {
  this->m_ownsBackgroundColor = false;
  this->m_ownsBorderColor = false;
  this->Resize(750, 468);
  this->Move((g_renderer->viewport.width - this->geometry.width) / 2, (g_renderer->viewport.height - this->geometry.height) / 2);
  this->OnCreate(this->geometry.width, this->geometry.height);
  this->OnInit();
}

// OFFSET: 0x009DB710
// FUNCTION: fn_14308
void CUIAdventureGuide::OnButtonClick() {
}

// OFFSET: 0x009DBFD0
// FUNCTION: fn_14313
inline void CRenewQuestMgr::AddStatusRequest(unsigned long id) {
  this->m_statusRequests.insert(id);
}

// OFFSET: 0x009DA130
// FUNCTION: fn_49324
// OFFSET: 0x009DA760
// FUNCTION: fn_14287
CUIAdventureGuide::~CUIAdventureGuide() = default;

// OFFSET: 0x009DA180
// FUNCTION: fn_49325
// OFFSET: 0x009DA7D0
// FUNCTION: fn_14288
AdventureGuide::CUICharacterInfo::~CUICharacterInfo() = default;

// OFFSET: 0x009DA310
// FUNCTION: fn_14285
CUIListItem::~CUIListItem() {
}

// OFFSET: 0x009DAE00
// FUNCTION: fn_51406
template <>
int CUIListBoxEx<AdventureGuide::CUIItemInfo, AdventureGuide::CItemData>::AddData(const AdventureGuide::CItemData& value, bool refresh) {
  this->data.push_back(value);
  if (refresh) {
    this->UpdateScrollBar();
  }
  return this->data.size() - 1;
}

// OFFSET: 0x009DAF10
// FUNCTION: fn_52286
template <>
int CUIListBoxEx<AdventureGuide::CUIMonsterInfo, AdventureGuide::CMonsterData>::AddData(const AdventureGuide::CMonsterData& value, bool refresh) {
  this->data.push_back(value);
  if (refresh) {
    this->UpdateScrollBar();
  }
  return this->data.size() - 1;
}

namespace AdventureGuide {

// OFFSET: 0x009DC0B0
// FUNCTION: fn_14314
void CUITab::OnSelectSubTab(CUISubTab* subTab) {
  if (subTab) {
    this->page->LoadPage(this->type, subTab->id);
  }
}

// OFFSET: 0x009DC0E0
// FUNCTION: fn_14315
void CUIIntro::OnSelectContents(CUITabInfo*, const Guide_Intro::Contents&) {
}

// OFFSET: 0x009DC210
// FUNCTION: fn_14318
void CUIItem::OnSelectItem(CUIItemInfo* item, const CItemData&) {
  if (item) {
    this->navigationTarget = item->description;
  }
  const bool selected = !this->navigationTarget.empty();
  this->findButton->Show(selected);
  this->navigationButton->Show(selected);
}

// OFFSET: 0x009DC270
// FUNCTION: fn_14319
void CUIMonster::OnSelectMonster(CUIMonsterInfo* item, const CMonsterData&) {
  if (item) {
    this->navigationTarget = item->nameText->displayText;
  }
  this->navigationButton->Show(!this->navigationTarget.empty());
}

// OFFSET: 0x009DC2C0
// FUNCTION: fn_14320
void CUIQuest::OnSelectQuest(CUIQuestInfo* item, const CQuestInfo&) {
  if (item) {
    this->navigationTarget = item->title;
  }
  const bool selected = !this->navigationTarget.empty();
  this->findButton->Show(selected);
  this->navigationButton->Show(selected);
}

// OFFSET: 0x009E02E0
// FUNCTION: fn_46590
inline void CUIItemInfo::SetSourceLines(const std::vector<std::string>& lines) {
  this->sourcesViewer->Clear();
  for (const std::string& line : lines) {
    this->sourcesViewer->AddLine(line);
  }
}

// OFFSET: 0x009E0320
// FUNCTION: fn_46591
inline void CUIQuestInfo::SetStatusLine(const std::string& line) {
  this->statusViewer->Clear();
  this->statusViewer->AddLine(line);
}

// OFFSET: 0x009DC320
// FUNCTION: fn_14321
void CUIItem::BindItem(CUIItemInfo* item, const CItemData& data) {
  ITEM_INFO info;
  info.SetItemId(data.id);
  item->location = this->location;
  info.identified = 1;
  item->itemId = data.id;
  const ITEM_DESC& desc = FindItemDescription(std::atoi(info.itemId.c_str()));
  const std::string image = "유저인터페이스\\collection\\" + std::string(desc.identifiedResource) + ".bmp";
  {
    const std::string name = desc.identifiedName;
    item->nameText->SetText(name);
  }
  item->image->SetImage(image);
  item->SetStatusLines(data.entry.firstFlag, data.entry.secondFlag, data.entry.thirdFlag);
  item->SetDescription(data.type, info.Description());
  item->SetSourceLines(data.entry.values);
  item->description = data.entry.text;
}

// OFFSET: 0x009DC770
// FUNCTION: fn_14323
void CUIQuest::BindQuestInfo(CUIQuestInfo* owner, const CQuestInfo& data) {
  switch (data.type) {
  case ADVENTURE_GUIDE_EPISODE:
    owner->SetTitle(data.id);
    owner->SetViewerLines(data.contents.values);
    owner->title = data.contents.first;
    owner->SetStatusLine(data.contents.second);
    owner->questId = data.contents.questId;
    {
      const bool isNew = g_renewQuestMgr->IsNewQuest(data.contents.questId);
      owner->stampImage->Show(isNew);
    }
    break;
  case ADVENTURE_GUIDE_QUEST:
    owner->SetTitle(data.id);
    owner->SetViewerLines(data.contents.values);
    owner->title = data.contents.first;
    owner->SetStatusLine(data.contents.second);
    owner->stampImage->Show(WINDOW_HIDDEN);
    return;
  case ADVENTURE_GUIDE_DUNGEON:
    owner->SetTip(data.id);
    owner->SetViewerLines(data.contents.values);
    owner->title = data.contents.first;
    owner->SetStatusLine(data.contents.second);
    owner->stampImage->Show(WINDOW_HIDDEN);
    return;
  }
}

// OFFSET: 0x009DC8E0
// FUNCTION: fn_14324
void CUIIntro::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x009DC8F0
// FUNCTION: fn_14325
void CUIItem::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x009DC900
// FUNCTION: fn_14326
void CUIMonster::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x009DC940
// FUNCTION: fn_14328
void CUIQuest::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x009DCFF0
// FUNCTION: fn_14331
void CUIIntro::OnInit() {
  const AdventureGuideIntroPage& intro = g_adventureGuideMgr->introPage;
  if (intro.texts.empty()) {
    return;
  }

  for (const auto& entry : intro.texts) {
    this->contents->AddData(entry.second, false);
  }

  this->contents->UpdateScrollBar();
  this->image->SetImage(intro.title);
  this->contents->scrollBar->SetHidden(1);
}

// OFFSET: 0x009DD1C0
// FUNCTION: fn_14333
void CUIItem::OnInit() {
}

// OFFSET: 0x009DD6B0
// FUNCTION: fn_14338
void CUIQuest::OnInit() {
}

// OFFSET: 0x009DD1D0
// FUNCTION: fn_14334
void CUIItemInfo::OnInit() {
  this->descriptionViewer->scrollBar->SetHidden(1);
  this->optionsViewer->scrollBar->SetHidden(1);
  this->sourcesViewer->scrollBar->SetHidden(1);
}

// OFFSET: 0x009DEF40
// FUNCTION: fn_14358
void CUIItemInfo::SetDescription(int type, const std::vector<const char*>& description) {
  this->descriptionViewer->Clear();

  if (type == ADVENTURE_GUIDE_ITEM) {
    this->type = TYPE_WEAPON;
  } else if (type == ADVENTURE_GUIDE_EQUIPMENT) {
    this->type = TYPE_ARMOR;
  }

  int lines = 0;
  for (const char* const& value : description) {
    if (lines > 6) {
      break;
    }

    std::string text(value);
    if (text.find("^" "777777") != std::string::npos) {
      std::smatch match;
      std::regex pattern("\\^000000");
      std::regex_search(text, match, pattern);
      while (!match.empty()) {
        std::string line = match.prefix().str() + match.str();
        this->descriptionViewer->AddLine(line);
        ++lines;
        text = match.suffix();
        text.erase(0, text.find_first_not_of(" \r\n\t\v\f"));
        std::regex_search(text, match, pattern);
      }
    }
  }
}

// OFFSET: 0x009DD210
// FUNCTION: fn_14335
void CUIMonster::OnInit() {
  std::list<AdventureGuideEpisode> episodes;
  g_adventureGuideMgr->GetEpisodeList(episodes);
  for (const AdventureGuideEpisode& episode : episodes) {
    CMonsterData data;
    data.name = episode.name;
    data.values = episode.info.values;
    this->monsterList->AddData(data, false);
  }
  this->monsterList->UpdateScrollBar();
}

// OFFSET: 0x009DD680
// FUNCTION: fn_14337
void CUIMonsterInfo::OnInit() {
  this->detailsViewer->scrollBar->SetHidden(1);
  this->valuesViewer->scrollBar->SetHidden(1);
}

// OFFSET: 0x009DD6C0
// FUNCTION: fn_14339
void CUIQuestInfo::OnInit() {
  this->titleViewer->scrollBar->SetHidden(1);
  CUIVScrollBar* first = this->titleViewer->scrollBar;
  first->dragging = 0;
  first->Invalidate();
  this->linesViewer->scrollBar->SetHidden(1);
  CUIVScrollBar* last = this->statusViewer->scrollBar;
  last->dragging = 1;
  last->Invalidate();
}

// OFFSET: 0x009DD720
// FUNCTION: fn_14340
void CUISubTab::OnInit() {
  this->stampImage->Show(WINDOW_HIDDEN);
}

// OFFSET: 0x009DD730
// FUNCTION: fn_14341
void CUITab::OnInit() {
}

// OFFSET: 0x009DD740
// FUNCTION: fn_14342
void CUITabInfo::OnInit() {
}

// OFFSET: 0x009DC0F0
// FUNCTION: fn_14316
void CUIIntro::BindContents(CUITabInfo* item, const Guide_Intro::Contents& contents) {
  item->titleText->SetText(contents.first);
  item->descriptionText->SetText(contents.second);
}

// OFFSET: 0x009E0350
// FUNCTION: fn_14361
void CUIQuestInfo::SetTitle(int id) {
  this->titleViewer->Clear();

  const TipBoxEntry& entry = g_itemTagOwner->GetTip(id);
  if (entry.title.empty() || entry.paragraphs.empty()) {
    this->titleViewer->AddLine(std::to_string(id));
    return;
  }

  std::string text = entry.title;
  std::smatch match;
  std::regex_search(text, match, std::regex("Q(.+)\\("));
  const std::string whitespace(" \r\n\t\v\f");
  if (match.size() > 1) {
    text = match[1];
  }

  text.erase(0, text.find_first_not_of(whitespace));
  text.erase(text.find_last_not_of(whitespace) + 1);
  this->titleViewer->SetBold(1);
  this->titleViewer->AddLine(text);

  text = entry.paragraphs[0];
  std::regex_search(text, match, std::regex("\n"));
  if (match.size() > 0) {
    text = match.prefix();
  }

  text.erase(0, text.find_first_not_of(whitespace));
  text.erase(text.find_last_not_of(whitespace) + 1);
  this->titleViewer->SetBold(0);
  this->titleViewer->AddLine(text);
}

// OFFSET: 0x009DFAD0
// FUNCTION: fn_14359
void CUIItemInfo::SetStatusLines(unsigned char first, unsigned char second, unsigned char third) {
  this->optionsViewer->Clear();
  if (first == 1) {
    this->optionsViewer->SetTextColor(0xC86464u);
    this->optionsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_REFINING_POSSIBLE)));
  } else {
    this->optionsViewer->SetTextColor(0x6464C8u);
    this->optionsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_REFINING_IMPOSSIBLE)));
  }
  if (second == 1) {
    this->optionsViewer->SetTextColor(0xC86464u);
    this->optionsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_ENCHANT_POSSIBLE)));
  } else {
    this->optionsViewer->SetTextColor(0x6464C8u);
    this->optionsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_ENCHANT_IMPOSSIBLE)));
  }
  if (third == 1) {
    this->optionsViewer->SetTextColor(0xC86464u);
    this->optionsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_GRADE_ENCHANT_POSSIBLE)));
  } else {
    this->optionsViewer->SetTextColor(0x6464C8u);
    this->optionsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_GRADE_ENCHANT_IMPOSSIBLE)));
  }
}

// OFFSET: 0x009E07B0
// FUNCTION: fn_14362
void CUIQuestInfo::SetViewerLines(const std::vector<std::string>& lines) {
  this->linesViewer->Clear();
  for (const std::string& line : lines) {
    this->linesViewer->AddLine(line);
  }
}

// OFFSET: 0x009DDA40
// FUNCTION: fn_14347
void CUIIntro::LoadPage(int, int) {
}

// OFFSET: 0x009DDA50
// FUNCTION: fn_14348
void CUIItem::LoadPage(int type, int id) {
  this->itemList->ClearData();
  this->location = id;
  std::list<std::pair<int, AdventureGuideEntry>> entries;
  g_adventureGuideMgr->GetEntryList(entries, type, id);
  for (const auto& [key, entry] : entries) {
    CItemData data;
    data.id = key;
    data.entry = entry;
    data.type = type;
    this->itemList->AddData(data, false);
  }
  this->itemList->UpdateScrollBar();
  this->findButton->Show(WINDOW_HIDDEN);
  this->navigationButton->Show(WINDOW_HIDDEN);
}

// OFFSET: 0x009E0850
// FUNCTION: fn_52297
void CUIItem::ShowButtons(int visible) {
  this->findButton->Show(visible);
  this->navigationButton->Show(visible);
}

// OFFSET: 0x009E0880
// FUNCTION: fn_52310
void CUIMonster::ShowButtons(int visible) {
  this->navigationButton->Show(visible);
}

// OFFSET: 0x009E0890
// FUNCTION: fn_52302
void CUIQuest::ShowButtons(int visible) {
  this->findButton->Show(visible);
  this->navigationButton->Show(visible);
}

// OFFSET: 0x009DDE50
// FUNCTION: fn_14350
void CUIMonster::LoadPage(int, int) {
  this->navigationButton->Show(WINDOW_HIDDEN);
}

// OFFSET: 0x009DDE60
// FUNCTION: fn_14351
void CUIQuest::LoadPage(int type, int id) {
  this->questList->ClearData();
  std::list<std::pair<int, AdventureGuideContents>> contents;
  g_adventureGuideMgr->GetContentsList(contents, type, id);
  for (const auto& [key, content] : contents) {
    CQuestInfo data;
    data.id = key;
    data.contents = content;
    data.type = type;
    this->questList->AddData(data, false);
    if (type == ADVENTURE_GUIDE_EPISODE && !g_renewQuestMgr->IsNewQuest(content.questId)) {
      g_renewQuestMgr->AddStatusRequest(content.questId);
    }
  }
  this->questList->UpdateScrollBar();
  if (type == ADVENTURE_GUIDE_EPISODE) {
    g_renewQuestMgr->SendQuestStatusRequest();
  }
  this->findButton->Show(WINDOW_HIDDEN);
  this->navigationButton->Show(WINDOW_HIDDEN);
}

// OFFSET: 0x009DE410
// FUNCTION: fn_14353
void CUITab::SetSelected(bool selected) {
  CUIListItem::SetSelected(selected);
  const bool expand = selected && this->subTabs && !this->subTabs->geometry.visible;
  if (this->subTabs) {
    this->subTabs->Show(expand);
  }
  this->Resize(this->geometry.width, this->collapsedHeight + (expand ? this->subTabs->geometry.height : 0));
  CUIListBox<CUITab>* list = dynamic_cast<CUIListBox<CUITab>*>(this->parent);
  if (list) {
    list->UpdateScrollBar();
  }
  if (this->page) {
    this->page->Show(selected);
  }
}

}

// OFFSET: 0x009DE4C0
// FUNCTION: fn_14354
template <>
void CUIListBox<AdventureGuide::CUISubTab>::SelectItem(CUIListItem* item) {
  if (this->locked) {
    return;
  }
  for (AdventureGuide::CUISubTab* entry : this->items) {
    if (item != entry) {
      entry->SetSelected(false);
    }
  }
  item->SetSelected(true);
  if (this->selected != item) {
    AdventureGuide::CUISubTab* selected = dynamic_cast<AdventureGuide::CUISubTab*>(item);
    if (selected) {
      this->selected = selected;
      if (this->onSelect) {
        this->onSelect(selected);
      }
    }
  }
}

// OFFSET: 0x009DE560
// FUNCTION: fn_14355
template <>
void CUIListBox<AdventureGuide::CUITab>::SelectItem(CUIListItem* item) {
  if (this->locked) {
    return;
  }
  for (AdventureGuide::CUITab* entry : this->items) {
    if (item != entry) {
      entry->SetSelected(false);
    }
  }
  item->SetSelected(true);
  if (this->selected != item) {
    AdventureGuide::CUITab* selected = dynamic_cast<AdventureGuide::CUITab*>(item);
    if (selected) {
      this->selected = selected;
      if (this->onSelect) {
        this->onSelect(selected);
      }
    }
  }
}

// OFFSET: 0x009E0820
// FUNCTION: fn_51383
// OFFSET: 0x009E07F0
// FUNCTION: fn_51382
template <class T> bool CUIListBox<T>::SelectListItem(T* item) {
  if (item) {
    this->SelectItem(item);
    if (item != this->selected) {
      return true;
    }
  }
  return false;
}

// OFFSET: 0x009E0A80
// FUNCTION: fn_14371
void CUIListBoxItemSelector::SetHighlighted(CUIListItem* const& item) {
  CUIListItem* const target = item;
  for (CUIListItem* entry : this->listBox->items) {
    entry->SetHighlighted(target == entry);
  }
}

// OFFSET: 0x009E0AD0
// FUNCTION: fn_14372
void CUIListBoxItemSelector::SetHighlightedEntry(CUIListItem* const& item) {
  CUIListItem* const target = item;
  for (CUIListItem* entry : this->listBox->items) {
    entry->SetHighlighted(target == entry);
  }
}

// OFFSET: 0x009DE640
// FUNCTION: fn_45710
// OFFSET: 0x009DE600
// FUNCTION: fn_45709
template <class T> __forceinline bool CUIListBox<T>::SelectFirstItem() {
  if (this->items.empty()) {
    return false;
  }
  return this->SelectListItem(this->items.front());
}

// OFFSET: 0x009DC950
// FUNCTION: fn_14329
void CUIAdventureGuide::OnInit() {
  this->titleBar->SetTitle(LookupMessage(MSI_ADVENTURE_GUIDE));

  CAdventureGuideMgr* mgr = g_adventureGuideMgr;
  if (mgr->m_intros.empty()) {
    return;
  }

  std::map<int, AdventureGuide::CUIPage*> pages = {
      {0, this->intro},
      {1, this->quest},
      {2, this->monster},
      {3, this->quest},
      {4, this->quest},
      {5, this->item},
      {6, this->item},
  };

  const int level = g_session.m_level;
  for (const auto& [type, intro] : mgr->m_intros) {
    AdventureGuide::CUITab* tab = this->tabs->AddNewItem();
    tab->type = type;
    tab->labelText->SetText(intro.text);
    tab->title = intro.title;
    tab->collapsedHeight = this->tabs->rowHeight;

    auto page = pages.find(static_cast<int>(tab->type));
    if (pages.end() != page) {
      tab->page = page->second;
    }

    if (!intro.details.empty()) {
      std::map<int, AdventureGuideDetail> details;
      std::copy_if(intro.details.begin(), intro.details.end(), std::inserter(details, details.end()),
                   [type, level](const std::pair<const int, AdventureGuideDetail>& entry) {
                     return g_adventureGuideMgr->IsAvailable(type, entry.first);
                   });
      if (details.empty()) {
        continue;
      }
      CUIListBox<AdventureGuide::CUISubTab>* subTabs = tab->CreateSubTabList();
      subTabs->Resize(subTabs->geometry.width, subTabs->rowHeight * static_cast<int>(details.size()));
      for (const auto& [id, detail] : details) {
        AdventureGuide::CUISubTab* subTab = subTabs->AddNewItem();
        subTab->labelText->SetText(detail.text);
        subTab->id = id;
        subTab->questId = detail.questId;
        if (tab->type == ADVENTURE_GUIDE_EPISODE) {
          const bool isNew = g_renewQuestMgr->IsNewQuest(detail.questId);
          subTab->stampImage->Show(isNew);
          if (!isNew) {
            g_renewQuestMgr->AddStatusRequest(detail.questId);
          }
        }
      }
      tab->Resize(tab->geometry.width, this->tabs->rowHeight + subTabs->geometry.height);
    }
  }

  this->tabs->SelectFirstItem();
  g_renewQuestMgr->SendQuestStatusRequest();
}

// OFFSET: 0x009DE7D0
// FUNCTION: fn_14356
void AdventureGuide::CUIQuestInfo::SetTip(int id) {
  this->titleViewer->Clear();

  const TipBoxEntry& tip = g_itemTagOwner->GetTip(id);
  if (tip.title.empty() || tip.paragraphs.empty()) {
    this->titleViewer->AddLine(std::to_string(id));
    return;
  }

  std::string title = tip.title;
  std::smatch match;
  std::regex_search(title, match, std::regex("\\#"));
  const std::string whitespace(" \r\n\t\v\f");
  if (!match.empty()) {
    title = match.prefix();
  }

  title.erase(0, title.find_first_not_of(whitespace));
  title.erase(title.find_last_not_of(whitespace) + 1);
  this->titleViewer->SetBold(true);
  this->titleViewer->AddLine(title);

  title = tip.paragraphs.front();
  std::regex_search(title, match, std::regex("\n"));
  if (!match.empty()) {
    title = match.prefix();
  }
  title.erase(0, title.find_first_not_of(whitespace));
  title.erase(title.find_last_not_of(whitespace) + 1);
  this->titleViewer->SetBold(false);
  this->titleViewer->AddLine(title);
}

// OFFSET: 0x009DE680
// FUNCTION: fn_45711
void AdventureGuide::CUIQuest::MarkQuest(int questId) {
  std::vector<CUIQuestInfo*> items = this->questList->items;
  auto found = std::find_if(items.begin(), items.end(), [questId](CUIQuestInfo* item) {
    return item->questId == questId;
  });
  if (found != items.end()) {
    (*found)->stampImage->Show(WINDOW_VISIBLE);
  }
}

// OFFSET: 0x009DEBF0
// FUNCTION: fn_14357
void CUIAdventureGuide::MarkQuest(int questId) {
  for (AdventureGuide::CUITab* tab : this->tabs->items) {
    if (tab->type != ADVENTURE_GUIDE_EPISODE) {
      continue;
    }

    if (auto* subTabList = tab->subTabs) {
      const std::list<AdventureGuide::CUISubTab*>& source = subTabList->items;
      std::list<AdventureGuide::CUISubTab*> subTabs = source;
      auto found = std::find_if(subTabs.begin(), subTabs.end(), [questId](AdventureGuide::CUISubTab* subTab) {
        return subTab->questId == static_cast<unsigned int>(questId);
      });
      if (found != subTabs.end()) {
        (*found)->stampImage->Show(WINDOW_VISIBLE);
      }
    }

    AdventureGuide::CUIQuest* quest = dynamic_cast<AdventureGuide::CUIQuest*>(tab->page);
    if (quest) {
      quest->MarkQuest(questId);
    }
  }
}

// OFFSET: 0x009DC140
// FUNCTION: fn_14317
void CUIAdventureGuide::OnSelectTab(AdventureGuide::CUITab* tab) {
  this->titleText->SetText(tab->title);
  AdventureGuide::CUIPage* page = tab->page;
  if (!page) {
    return;
  }

  const int type = tab->type;
  CUIListBox<AdventureGuide::CUISubTab>* subTabs = tab->subTabs;
  if (subTabs) {
    if (subTabs->SelectFirstItem()) {
      return;
    }

    if (subTabs->selected) {
      page->LoadPage(type, subTabs->selected->id);
    } else {
      page->LoadPage(type, 0);
    }
  } else {
    page->LoadPage(type, 0);
  }
}

namespace AdventureGuide {

// OFFSET: 0x009DA1E0
// FUNCTION: fn_49384
// OFFSET: 0x009DA870
// FUNCTION: fn_14290
CUIIntro::~CUIIntro() = default;

// OFFSET: 0x009DA240
// FUNCTION: fn_49385
// OFFSET: 0x009DA8E0
// FUNCTION: fn_14291
CUIItem::~CUIItem() = default;

// OFFSET: 0x009DA420
// FUNCTION: fn_49326
// OFFSET: 0x009DAA20
// FUNCTION: fn_14294
CUIMonster::~CUIMonster() = default;

// OFFSET: 0x009DA530
// FUNCTION: fn_49327
// OFFSET: 0x009DAB90
// FUNCTION: fn_14297
CUIQuest::~CUIQuest() = default;

// OFFSET: 0x009D8F50
// FUNCTION: fn_14273
__declspec(noinline) CUICharacterInfo::CUICharacterInfo() : CUIControl(), jobIcon(nullptr), level(nullptr), jobLevel(nullptr), name(nullptr) {
}

// OFFSET: 0x009D8FE0
// FUNCTION: fn_14274
__declspec(noinline) CUIIntro::CUIIntro() : CUIPage(), banner(nullptr), image(nullptr), contents(nullptr) {
}

// OFFSET: 0x009D9150
// FUNCTION: fn_14276
__declspec(noinline) CUIItemInfo::CUIItemInfo()
    : CUIListItem(), image(nullptr), nameText(nullptr), descriptionViewer(nullptr), optionsViewer(nullptr), sourcesViewer(nullptr), itemId(-1),
      type(TYPE_UNKNOWN_21), location(-1),
      description() {
}

// OFFSET: 0x009D92D0
// FUNCTION: fn_14278
CUIMonsterInfo::CUIMonsterInfo()
    : CUIListItem(), nameText(nullptr), detailsViewer(nullptr), valuesViewer(nullptr), sprite(nullptr), action(nullptr) {
}

// OFFSET: 0x009D9420
// FUNCTION: fn_14280
__declspec(noinline) CUIQuestInfo::CUIQuestInfo()
    : CUIListItem(), stampImage(nullptr), titleViewer(nullptr), linesViewer(nullptr), statusViewer(nullptr), title(), questId(0) {
}

// OFFSET: 0x009C5400
// FUNCTION: fn_14000
void CUICharacterInfo::OnCreate(int width, int height) {
  this->jobIcon = new CUIStaticImage();
  this->jobIcon->SetSize(25, 25);
  this->jobIcon->Move(10, 8);
  this->jobIcon->SetImage(std::string(""));
  this->AddChild(this->jobIcon);

  this->level = new CUIStaticText();
  this->level->SetSize(50, 12);
  this->level->Move(46, 6);
  this->level->SetText("");
  this->level->SetFitText(0);
  this->level->SetAlign(TA_LEFT, TA_TOP);
  // GLOBAL: gl_25126
  this->level->SetFont(std::string(OBFUSCATE_SOURCE_TEXT_NAMED("Gulim", 0x758F1D0B4F7705B9ULL, levelFont)));
  this->level->SetFontHeight(12);
  this->level->SetBold(0);
  this->level->SetColor(0);
  this->level->SetShadow(1, 0xFFFFFF);
  this->level->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->level);

  this->jobLevel = new CUIStaticText();
  this->jobLevel->SetSize(50, 12);
  this->jobLevel->Move(97, 6);
  this->jobLevel->SetText("");
  this->jobLevel->SetFitText(0);
  this->jobLevel->SetAlign(TA_LEFT, TA_TOP);
  // GLOBAL: gl_25127
  this->jobLevel->SetFont(std::string(OBFUSCATE_SOURCE_TEXT_NAMED("Gulim", 0x17A9E5BF39AD4737ULL, jobLevelFont)));
  this->jobLevel->SetFontHeight(12);
  this->jobLevel->SetBold(0);
  this->jobLevel->SetColor(0);
  this->jobLevel->SetShadow(1, 0xFFFFFF);
  this->jobLevel->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->jobLevel);

  this->name = new CUIStaticText();
  this->name->SetSize(100, 12);
  this->name->Move(45, 22);
  this->name->SetText("");
  this->name->SetFitText(1);
  this->name->SetAlign(TA_LEFT, TA_TOP);
  // GLOBAL: gl_25128
  this->name->SetFont(std::string(OBFUSCATE_SOURCE_TEXT_NAMED("Gulim", 0x13E33FA1A591AB67ULL, nameFont)));
  this->name->SetFontHeight(12);
  this->name->SetBold(0);
  this->name->SetColor(0);
  this->name->SetShadow(1, 0xFFFFFF);
  this->name->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->name);
}

}

// OFFSET: 0x009C8D00
// FUNCTION: fn_14003
void AdventureGuide::CUIItemInfo::OnCreate(int width, int height) {
  this->image = new CUIStaticImage();
  this->image->SetSize(75, 100);
  this->image->Move(45, 14);
  this->image->SetImage(std::string(""));
  this->AddChild(this->image);

  this->nameText = new CUIStaticText();
  this->nameText->SetSize(280, 12);
  this->nameText->Move(165, 13);
  this->nameText->SetText("");
  this->nameText->SetFitText(0);
  this->nameText->SetAlign(TA_LEFT, TA_TOP);
  this->nameText->SetFont(OBFUSCATE_KEY("Gulim", 0x192D654D29337BE5ULL).Text());
  this->nameText->SetFontHeight(12);
  this->nameText->SetBold(1);
  this->nameText->SetColor(0xCE6B52);
  this->nameText->SetShadow(0, 0xFFFFFF);
  this->nameText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->nameText);

  this->descriptionViewer = new CUITextViewer();
  this->descriptionViewer->SetSize(173, 97);
  this->descriptionViewer->Move(165, 26);
  this->descriptionViewer->SetTextOffset(0, 6);
  this->descriptionViewer->SetFont(OBFUSCATE_KEY("Gulim", 0xB3E307A5F753D5E3ULL).Text());
  this->descriptionViewer->SetFontHeight(12);
  this->descriptionViewer->SetBold(0);
  this->descriptionViewer->SetTextColor(0);
  this->descriptionViewer->SetOutline(0, 0xFFFF00FF);
  this->descriptionViewer->SetLineSpacing(6);
  this->descriptionViewer->SetBackgroundColor(0xFFFF00FF);
  this->descriptionViewer->SetPadding(0, 0, 0, 0);
  this->descriptionViewer->SetScrollBarSize(8, 97);
  this->descriptionViewer->SetScrollStep(20);
  this->descriptionViewer->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0xDB27CB557D038759ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0x3FA3AFA7035DE3FFULL).Text()
  );
  this->descriptionViewer->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x87E3D1C50D572DEFULL).Text());
  this->descriptionViewer->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x51BB39B763BBBD8DULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0xADC51BF9C98B413DULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0xDF8117FF49CFF551ULL).Text()
  );
  this->AddChild(this->descriptionViewer);

  this->optionsViewer = new CUITextViewer();
  this->optionsViewer->SetSize(115, 90);
  this->optionsViewer->Move(338, 26);
  this->optionsViewer->SetTextOffset(0, 8);
  this->optionsViewer->SetFont(OBFUSCATE_KEY("Gulim", 0x114901C7E37F6D49ULL).Text());
  this->optionsViewer->SetFontHeight(12);
  this->optionsViewer->SetBold(0);
  this->optionsViewer->SetTextColor(0);
  this->optionsViewer->SetOutline(0, 0xFFFF00FF);
  this->optionsViewer->SetLineSpacing(6);
  this->optionsViewer->SetBackgroundColor(0xFFFF00FF);
  this->optionsViewer->SetPadding(0, 0, 0, 0);
  this->optionsViewer->SetScrollBarSize(8, 90);
  this->optionsViewer->SetScrollStep(20);
  this->optionsViewer->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x7D5D0F110B6B8371ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0xF715514F5961B75BULL).Text()
  );
  this->optionsViewer->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x4191BB5531FD3999ULL).Text());
  this->optionsViewer->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0xB19D1FA9116F39D3ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0x9569C9C7E70909AFULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0xD7A749EB27D5BF6DULL).Text()
  );
  this->AddChild(this->optionsViewer);

  this->sourcesViewer = new CUITextViewer();
  this->sourcesViewer->SetSize(108, 118);
  this->sourcesViewer->Move(480, 5);
  this->sourcesViewer->SetTextOffset(0, 6);
  this->sourcesViewer->SetFont(OBFUSCATE_KEY("Gulim", 0xB195637DAFCB0D59ULL).Text());
  this->sourcesViewer->SetFontHeight(12);
  this->sourcesViewer->SetBold(0);
  this->sourcesViewer->SetTextColor(0);
  this->sourcesViewer->SetOutline(0, 0xFFFF00FF);
  this->sourcesViewer->SetLineSpacing(6);
  this->sourcesViewer->SetBackgroundColor(0xFFFF00FF);
  this->sourcesViewer->SetPadding(0, 0, 0, 0);
  this->sourcesViewer->SetScrollBarSize(8, 118);
  this->sourcesViewer->SetScrollStep(20);
  this->sourcesViewer->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0xADADEB4DF7813B55ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0xD9452D81E5CD99C1ULL).Text()
  );
  this->sourcesViewer->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0xFD69A9B3F311818DULL).Text());
  this->sourcesViewer->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x7F2DFFC1ABE91F2BULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0xD98F5345098D630DULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x9B0F234DEFDF7593ULL).Text()
  );
  this->AddChild(this->sourcesViewer);
}

namespace AdventureGuide {

// OFFSET: 0x009CC580
// FUNCTION: fn_14005
void CUIMonsterInfo::OnCreate(int width, int height) {
  this->nameText = new CUIStaticText();
  this->nameText->SetSize(280, 12);
  this->nameText->Move(165, 19);
  this->nameText->SetText("");
  this->nameText->SetFitText(0);
  this->nameText->SetAlign(TA_LEFT, TA_TOP);
  this->nameText->SetFont(OBFUSCATE_KEY("Gulim", 0xEF6D1D893F2B2DC5ULL).Text());
  this->nameText->SetFontHeight(12);
  this->nameText->SetBold(0);
  this->nameText->SetColor(0xCE6B52);
  this->nameText->SetShadow(1, 0xDEDEDE);
  this->nameText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->nameText);

  this->detailsViewer = new CUITextViewer();
  this->detailsViewer->SetSize(288, 84);
  this->detailsViewer->Move(165, 39);
  this->detailsViewer->SetTextOffset(0, 6);
  this->detailsViewer->SetFont(OBFUSCATE_KEY("Gulim", 0x39A39F87DD5F535BULL).Text());
  this->detailsViewer->SetFontHeight(12);
  this->detailsViewer->SetBold(0);
  this->detailsViewer->SetTextColor(0);
  this->detailsViewer->SetOutline(0, 0xFFFF00FF);
  this->detailsViewer->SetLineSpacing(6);
  this->detailsViewer->SetBackgroundColor(0xFFFF00FF);
  this->detailsViewer->SetPadding(0, 0, 0, 0);
  this->detailsViewer->SetScrollBarSize(8, 84);
  this->detailsViewer->SetScrollStep(20);
  this->detailsViewer->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x6FE153231D879777ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0x33133B977BCD03CDULL).Text()
  );
  this->detailsViewer->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x2FEB8739E5975BD1ULL).Text());
  this->detailsViewer->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x6BA1C1132F033B75ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0xA12DAB392545D72FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x8783C33941E15117ULL).Text()
  );
  this->AddChild(this->detailsViewer);

  this->valuesViewer = new CUITextViewer();
  this->valuesViewer->SetSize(108, 118);
  this->valuesViewer->Move(480, 5);
  this->valuesViewer->SetTextOffset(0, 6);
  this->valuesViewer->SetFont(OBFUSCATE_KEY("Gulim", 0x271B45771F83DD9FULL).Text());
  this->valuesViewer->SetFontHeight(12);
  this->valuesViewer->SetBold(0);
  this->valuesViewer->SetTextColor(0);
  this->valuesViewer->SetOutline(0, 0xFFFF00FF);
  this->valuesViewer->SetLineSpacing(6);
  this->valuesViewer->SetBackgroundColor(0xFFFF00FF);
  this->valuesViewer->SetPadding(0, 0, 0, 0);
  this->valuesViewer->SetScrollBarSize(8, 118);
  this->valuesViewer->SetScrollStep(20);
  this->valuesViewer->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0xC70319B5EB61598FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0x0B8745519B1F95D7ULL).Text()
  );
  this->valuesViewer->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0xA597A7E7492B39D5ULL).Text());
  this->valuesViewer->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0xFFABE3D5D1BBEF73ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0x0399459DAF454F0FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0xD5A78DB38D8DAFABULL).Text()
  );
  this->AddChild(this->valuesViewer);
}

// OFFSET: 0x009CFAF0
// FUNCTION: fn_14007
void CUIQuestInfo::OnCreate(int width, int height) {
  this->stampImage = new CUIStaticImage();
  this->stampImage->SetSize(85, 70);
  this->stampImage->Move(250, 10);
  this->stampImage->SetImage(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\stamp_completed.bmp", 0xF14F79170939C7F1ULL).Text());
  this->AddChild(this->stampImage);

  this->titleViewer = new CUITextViewer();
  this->titleViewer->SetSize(360, 57);
  this->titleViewer->Move(25, 13);
  this->titleViewer->SetTextOffset(0, 0);
  this->titleViewer->SetFont(OBFUSCATE_KEY("Gulim", 0x35E5656B5DEDCD75ULL).Text());
  this->titleViewer->SetFontHeight(12);
  this->titleViewer->SetBold(1);
  this->titleViewer->SetTextColor(0);
  this->titleViewer->SetOutline(0, 0xFFFF00FF);
  this->titleViewer->SetLineSpacing(6);
  this->titleViewer->SetBackgroundColor(0xFFFF00FF);
  this->titleViewer->SetPadding(15, 5, 5, 5);
  this->titleViewer->SetScrollBarSize(8, 87);
  this->titleViewer->SetScrollStep(20);
  this->titleViewer->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x4941FD9F21BBB9FDULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0xE7978FB5A94DD7FDULL).Text()
  );
  this->titleViewer->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0xB7FD8F670FC7B96BULL).Text());
  this->titleViewer->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x39FF7FB50DEB998FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0x2FE993D1DDE1F197ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0xAD075B8DB599F1CDULL).Text()
  );
  this->AddChild(this->titleViewer);

  this->linesViewer = new CUITextViewer();
  this->linesViewer->SetSize(200, 87);
  this->linesViewer->Move(400, 5);
  this->linesViewer->SetTextOffset(0, 6);
  this->linesViewer->SetFont(OBFUSCATE_KEY("Gulim", 0x2F8B0F37118D157FULL).Text());
  this->linesViewer->SetFontHeight(12);
  this->linesViewer->SetBold(1);
  this->linesViewer->SetTextColor(0);
  this->linesViewer->SetOutline(0, 0xFFFF00FF);
  this->linesViewer->SetLineSpacing(6);
  this->linesViewer->SetBackgroundColor(0xFFFF00FF);
  this->linesViewer->SetPadding(15, 5, 5, 5);
  this->linesViewer->SetScrollBarSize(8, 87);
  this->linesViewer->SetScrollStep(20);
  this->linesViewer->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x0F15B16B5BAFD57FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0x7DE349D717D7F123ULL).Text()
  );
  this->linesViewer->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x7321C3814F8799E1ULL).Text());
  this->linesViewer->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x7941D76335CFA14FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0xCB1D253B7FE1F563ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x7115D9F973F913C9ULL).Text()
  );
  this->AddChild(this->linesViewer);

  this->statusViewer = new CUITextViewer();
  this->statusViewer->SetSize(360, 13);
  this->statusViewer->Move(25, 73);
  this->statusViewer->SetTextOffset(0, 0);
  this->statusViewer->SetFont(OBFUSCATE_KEY("Gulim", 0xE55723712993051DULL).Text());
  this->statusViewer->SetFontHeight(12);
  this->statusViewer->SetBold(0);
  this->statusViewer->SetTextColor(0);
  this->statusViewer->SetOutline(0, 0xFFFF00FF);
  this->statusViewer->SetLineSpacing(6);
  this->statusViewer->SetBackgroundColor(0xFFFF00FF);
  this->statusViewer->SetPadding(15, 0, 3, 0);
  this->statusViewer->SetScrollBarSize(8, 12);
  this->statusViewer->SetScrollStep(1);
  this->statusViewer->SetScrollBarButtonImages("", "");
  this->statusViewer->SetScrollBarBackground("");
  this->statusViewer->SetScrollBarThumbImages("", "", "");
  this->AddChild(this->statusViewer);
}

// OFFSET: 0x009DCE10
// FUNCTION: fn_14330
void CUICharacterInfo::OnInit() {
  this->jobIcon->SetImage(std::format("유저인터페이스\\renewalparty\\icon_jobs_{}.bmp", static_cast<int>(g_session.m_job)));
  const int level = g_session.m_level;
  this->level->SetText(std::format("Lv. {}", level));
  this->jobLevel->SetText(std::format("Jv. {}", static_cast<int>(g_session.m_jobLevel)));
  this->name->SetText(g_session.DecodePlayerName());
}

// OFFSET: 0x009DD750
// FUNCTION: fn_14343
void CUIItemInfo::OnRBtnDown(int, int) {
  ITEM_INFO info;
  info.SetItemId(this->itemId);
  info.identified = 1;
  info.itemType = this->type;
  int location;
  if (this->type == TYPE_WEAPON) {
    location = this->location <= 9 ? 2 : 0x22;
  } else if (this->type == TYPE_ARMOR) {
    switch (this->location) {
    case GUIDE_EQUIP_HEAD_TOP:
      location = EQP_HEAD_TOP;
      break;
    case GUIDE_EQUIP_HEAD_MID:
      location = EQP_HEAD_MID;
      break;
    case GUIDE_EQUIP_HEAD_LOW:
      location = EQP_HEAD_LOW;
      break;
    case GUIDE_EQUIP_ARMOR:
      location = EQP_ARMOR;
      break;
    case GUIDE_EQUIP_GARMENT:
      location = EQP_GARMENT;
      break;
    case GUIDE_EQUIP_SHIELD:
      location = EQP_HAND_L;
      break;
    case GUIDE_EQUIP_SHOES:
      location = EQP_SHOES;
      break;
    case GUIDE_EQUIP_ACCESSORY_BOTH:
      location = EQP_ACC_RL;
      break;
    case GUIDE_EQUIP_ACCESSORY_RIGHT:
      location = EQP_ACC_R;
      break;
    case GUIDE_EQUIP_ACCESSORY_LEFT:
      location = EQP_ACC_L;
      break;
    default:
      location = 0;
      break;
    }
  } else {
    location = 0;
  }
  info.location = location;

  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
  if (window) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&info), 0, 0, 0);
  }
}

// OFFSET: 0x009DC720
// FUNCTION: fn_14322
void CUIMonster::BindMonster(CUIMonsterInfo* item, const CMonsterData& data) {
  item->SetMonster(data.name);
  item->valuesViewer->Clear();
  for (const std::string& value : data.values) {
    item->valuesViewer->AddLine(value);
  }
}

// OFFSET: 0x009DFCB0
// FUNCTION: fn_14360
void CUIMonsterInfo::SetMonster(const std::string& title) {
  this->detailsViewer->Clear();

  std::string name;
  std::string spriteName;
  int x = 0;
  int size = 0;
  int element = 0;
  int elementLevel = 0;
  int race = 0;
  int type = 0;
  if (!g_navigationManager.GetMobInfo(title, &name, &spriteName, &x, &size, &element, &elementLevel, &race, &type)) {
    this->nameText->SetText(title);
    return;
  }

  this->nameText->SetText(name.c_str(), name.size());
  this->sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(spriteName + ".spr"));
  this->action = static_cast<CActRes*>(ResourceMgr::Instance().Load(spriteName + ".act"));

  if (element == ELE_WATER) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY1), elementLevel));
  } else if (element == ELE_EARTH) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY2), elementLevel));
  } else if (element == ELE_FIRE) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY3), elementLevel));
  } else if (element == ELE_WIND) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY4), elementLevel));
  } else if (element == ELE_POISON) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY5), elementLevel));
  } else if (element == ELE_HOLY) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY6), elementLevel));
  } else if (element == ELE_DARK) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY7), elementLevel));
  } else if (element == ELE_GHOST) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY8), elementLevel));
  } else if (element == ELE_UNDEAD) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY9), elementLevel));
  } else {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_PROPERTY0), elementLevel));
  }

  if (race == RC_UNDEAD) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE1)));
  } else if (race == RC_BRUTE) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE2)));
  } else if (race == RC_PLANT) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE3)));
  } else if (race == RC_INSECT) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE4)));
  } else if (race == RC_FISH) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE5)));
  } else if (race == RC_DEMON) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE6)));
  } else if (race == RC_DEMIHUMAN) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE7)));
  } else if (race == RC_ANGEL) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE8)));
  } else if (race == RC_DRAGON) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE9)));
  } else {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_RACE0)));
  }

  if (size == SZ_MEDIUM) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_SCALE1)));
  } else if (size == SZ_BIG) {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_SCALE2)));
  } else {
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_SCALE0)));
  }

  if (type == NAVIGATION_OBJECT_BOSS_MOB) {
    this->detailsViewer->SetTextColor(0x6464FFu);
    this->detailsViewer->AddLine(FormatOwnedString(LookupMessage(MSI_NAVIGATION_BOSS)));
  }
}

}

// OFFSET: 0x009DC910
// FUNCTION: fn_14327
void AdventureGuide::CUIMonsterInfo::Paint() {
  CUIListItem::Paint();
  this->DrawActionSprite(this->sprite, this->action, 16, 2, 124, 124, 0, true, nullptr);
}

namespace AdventureGuide {

// OFFSET: 0x009C1550
// FUNCTION: fn_13992
CUIListBox<CUISubTab>* CUITab::CreateSubTabList() {
  this->subTabs = new CUIListBox<CUISubTab>();
  this->subTabs->SetSize(98, 26);
  this->subTabs->Move(0, 40);
  this->subTabs->SetOnSelect([this](CUISubTab* subTab) { this->OnSelectSubTab(subTab); });

  {
    this->subTabs->SetImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\tab_btn_sub_normal.bmp", 0x6BC977B3B5993503ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\tab_btn_sub_press.bmp", 0xB5F3F779237315F3ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\tab_btn_sub_over.bmp", 0x67DD5BAB1919D9D1ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\tab_btn_sub_normal.bmp", 0xB5D7B5AF4FEDFF57ULL))
    );
  }

  {
    CUIListBox<CUISubTab>* subTabs = this->subTabs;
    subTabs->itemWidth = 98;
    subTabs->rowHeight = 26;
  }
  {
    CUIListBox<CUISubTab>* subTabs = this->subTabs;
    subTabs->itemX = 0;
    subTabs->itemY = 0;
  }
  this->subTabs->scrollBar->SetSize(9, 26);
  this->subTabs->scrollBar->Move(89, 0);
  this->subTabs->scrollBar->step = 20;
  {
    this->subTabs->SetScrollBarButtonImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x9B9D51AD3515F779ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0x038535BB092533B7ULL))
    );
  }
  {
    this->subTabs->SetScrollBarBackground(std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0xFB2BC75769E777D3ULL)));
  }
  {
    this->subTabs->SetScrollBarThumbImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x71A509DB43792991ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0xDD69EDFFA18F537DULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x8BBF792B47E72173ULL))
    );
  }

  this->AddChild(this->subTabs);
  return this->subTabs;
}

}

// OFFSET: 0x009C1230
// FUNCTION: fn_13986
CUIFrameWnd* CreateAdventureGuide() {
  return new CUIAdventureGuide();
}

struct UIRegistration {
  // INLINED
  __forceinline UIRegistration(int id, std::function<CUIFrameWnd*()> factory) {
    Singleton<CUIRegisterMgr>::GetInstance()->Register(id, factory);
  }
};

// OFFSET: 0x00487B10
// FUNCTION: fn_45546
static UIRegistration s_adventureGuideRegistered(10002, CreateAdventureGuide);

namespace AdventureGuide {

// OFFSET: 0x009D94D0
// FUNCTION: fn_14281
CUISubTab::CUISubTab() : CUIListItem(), labelText(nullptr), stampImage(nullptr), id(0), questId(0) {
}

// OFFSET: 0x009DA600
// FUNCTION: fn_51327
CUISubTab::~CUISubTab() = default;

// OFFSET: 0x009DA2B0
// FUNCTION: fn_52745
CUIItemInfo::~CUIItemInfo() = default;

// OFFSET: 0x009DA490
// FUNCTION: fn_52746
CUIMonsterInfo::~CUIMonsterInfo() = default;

// OFFSET: 0x009DA5A0
// FUNCTION: fn_52747
CUIQuestInfo::~CUIQuestInfo() = default;

// OFFSET: 0x009DA650
// FUNCTION: fn_52748
CUITab::~CUITab() = default;

// OFFSET: 0x009DA6B0
// FUNCTION: fn_52749
CUITabInfo::~CUITabInfo() = default;

// OFFSET: 0x009D9550
// FUNCTION: fn_14282
CUITab::CUITab()
    : CUIListItem(), labelText(nullptr), subTabs(nullptr), title(), type(ADVENTURE_GUIDE_UNKNOWN_7), page(nullptr), collapsedHeight(0) {
}

// OFFSET: 0x009D9600
// FUNCTION: fn_14283
CUITabInfo::CUITabInfo() : CUIListItem(), titleText(nullptr), descriptionText(nullptr) {
}

}

// OFFSET: 0x009DB280
// FUNCTION: fn_14306
template <>
AdventureGuide::CUISubTab* CUIListBox<AdventureGuide::CUISubTab>::AddNewItem() {
  AdventureGuide::CUISubTab* item = new AdventureGuide::CUISubTab();
  item->SetSize(this->itemWidth, this->rowHeight);
  item->Show(WINDOW_HIDDEN);
  item->SetImageResources(this->normalImage, this->hoverImage, this->pressedImage, this->disabledImage);
  item->SetOnHover([this](CUIListItem* listItem) {
    for (AdventureGuide::CUISubTab* other : this->items) {
      other->SetHighlighted(other == listItem);
    }
  });
  item->SetOnPress([this](CUIListItem* listItem) {
    this->SelectItem(listItem);
  });
  this->AddChild(item);
  this->items.push_back(item);
  this->UpdateScrollBar();
  this->Invalidate();
  return item;
}

// OFFSET: 0x009DB4B0
// FUNCTION: fn_14307
template <>
AdventureGuide::CUITab* CUIListBox<AdventureGuide::CUITab>::AddNewItem() {
  AdventureGuide::CUITab* item = new AdventureGuide::CUITab();
  item->SetSize(this->itemWidth, this->rowHeight);
  item->Show(WINDOW_HIDDEN);
  item->SetImageResources(this->normalImage, this->hoverImage, this->pressedImage, this->disabledImage);
  item->SetOnHover([this](CUIListItem* listItem) {
    for (AdventureGuide::CUITab* other : this->items) {
      other->SetHighlighted(other == listItem);
    }
  });
  item->SetOnPress([this](CUIListItem* listItem) {
    this->SelectItem(listItem);
  });
  this->AddChild(item);
  this->items.push_back(item);
  this->UpdateScrollBar();
  this->Invalidate();
  return item;
}

namespace AdventureGuide {

// OFFSET: 0x009DB720
// FUNCTION: fn_14309
void CUIItem::RequestNavigation() {
  std::string name;
  int x = -1;
  int y = -1;
  std::vector<std::string> parts = Split(this->navigationTarget, ",");
  if (parts.size() > 2) {
    name = parts[0];
    x = std::atoi(parts[1].c_str());
    y = std::atoi(parts[2].c_str());
  }

  if (x == -1 || y == -1) {
    g_navigationManager.StartNavigation(name, NAVIGATION_TARGET_MAP, 5, false, -1, -1, 1002);
  } else {
    g_navigationManager.StartNavigation(name, NAVIGATION_TARGET_CELL, 5, false, x, y, 1002);
  }
}

// OFFSET: 0x009DB8F0
// FUNCTION: fn_14310
void CUIQuest::RequestNavigation() {
  std::string name;
  int x = -1;
  int y = -1;
  std::vector<std::string> parts = Split(this->navigationTarget, ",");
  if (parts.size() > 2) {
    name = parts[0];
    x = std::atoi(parts[1].c_str());
    y = std::atoi(parts[2].c_str());
  }

  if (x == -1 || y == -1) {
    g_navigationManager.StartNavigation(name, NAVIGATION_TARGET_MAP, 5, false, -1, -1, 1002);
  } else {
    g_navigationManager.StartNavigation(name, NAVIGATION_TARGET_CELL, 5, false, x, y, 1002);
  }
}

// OFFSET: 0x009DBB80
// FUNCTION: fn_14311
void CUIItem::SearchNavigation() {
  const std::size_t comma = this->navigationTarget.find(',');
  if (comma == std::string::npos) {
    return;
  }

  std::string name = this->navigationTarget.substr(0, comma);
  g_navigationManager.searchText = name;
  g_navigationManager.UpdateSearchResults();
  g_navigationManager.selectedPath = 0;
  g_navigationManager.selectedPathNode = 0;
  g_navigationManager.SelectNodeState();

  UIWindow* window = g_windowMgr.LookupWindow(WID_NAVIGATIONV4WND);
  if (!window) {
    window = g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
  }
  window->SendMsg(nullptr, UM_COMMAND, NAVI_BUTTON_PRIVATE_AIRPLANE, 0, 0, 0);
}

// OFFSET: 0x009DBCB0
// FUNCTION: fn_14312
void CUIQuest::SearchNavigation() {
  const std::size_t comma = this->navigationTarget.find(',');
  if (comma == std::string::npos) {
    return;
  }

  std::string name = this->navigationTarget.substr(0, comma);
  g_navigationManager.searchText = name;
  g_navigationManager.UpdateSearchResults();
  g_navigationManager.selectedPath = 0;
  g_navigationManager.selectedPathNode = 0;
  if (!g_navigationManager.SelectNodeState()) {
    this->RequestNavigation();
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_MOVE_INDOOR_MAP)), 0, 0, 0, 0);
    return;
  }

  UIWindow* window = g_windowMgr.LookupWindow(WID_NAVIGATIONV4WND);
  if (!window) {
    window = g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
  }
  window->Invalidate();
  window->SendMsg(nullptr, UM_COMMAND, NAVI_BUTTON_PRIVATE_AIRPLANE, 0, 0, 0);
}

}

namespace AdventureGuide {

// OFFSET: 0x009D1830
// FUNCTION: fn_14008
void CUISubTab::OnCreate(int width, int height) {
  this->labelText = new CUIStaticText();
  this->labelText->SetSize(98, 26);
  this->labelText->Move(0, 0);
  this->labelText->SetText("");
  this->labelText->SetFitText(0);
  this->labelText->SetAlign(TA_CENTER, TA_CENTER);
  this->labelText->SetFont(OBFUSCATE_KEY_TEXT_NAMED("Gulim", 0xB127A19D775BF751ULL, fontName));
  this->labelText->SetFontHeight(12);
  this->labelText->SetBold(1);
  this->labelText->SetColor(0x5F3C2C);
  this->labelText->SetShadow(0, 0xFFFFFF);
  this->labelText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->labelText);

  this->stampImage = new CUIStaticImage();
  this->stampImage->SetSize(40, 26);
  this->stampImage->Move(58, 0);
  this->stampImage->SetImage(OBFUSCATE_KEY_TEXT_NAMED("유저인터페이스\\AdventureGuide\\stamp_completed_sub.bmp", 0x0F61499B4973EB5DULL, stampName));
  this->AddChild(this->stampImage);
}

// OFFSET: 0x009D1C80
// FUNCTION: fn_14009
void CUITab::OnCreate(int width, int height) {
  this->labelText = new CUIStaticText();
  this->labelText->SetSize(98, 40);
  this->labelText->Move(0, 0);
  this->labelText->SetText("");
  this->labelText->SetFitText(0);
  this->labelText->SetAlign(TA_CENTER, TA_CENTER);
  {
    CUIStaticText* text = this->labelText;
    text->SetFont(OBFUSCATE_KEY_TEXT("Gulim", 0x91493751EF33B5FDULL));
  }
  this->labelText->SetFontHeight(12);
  this->labelText->SetBold(1);
  this->labelText->SetColor(0x5F3C2C);
  this->labelText->SetShadow(0, 0xFFFFFF);
  this->labelText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->labelText);
}

// OFFSET: 0x009D1F00
// FUNCTION: fn_14010
void CUITabInfo::OnCreate(int width, int height) {
  this->titleText = new CUIStaticText();
  this->titleText->SetSize(90, 44);
  this->titleText->Move(32, 0);
  this->titleText->SetText("");
  this->titleText->SetFitText(0);
  this->titleText->SetAlign(TA_LEFT, TA_CENTER);
  this->titleText->SetFont(OBFUSCATE_KEY_TEXT_NAMED("Gulim", 0xCD8F077123FB7D6FULL, fontName));
  this->titleText->SetFontHeight(12);
  this->titleText->SetBold(1);
  this->titleText->SetColor(0x815A48);
  this->titleText->SetShadow(0, 0xFFFFFF);
  this->titleText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->titleText);

  this->descriptionText = new CUIStaticText();
  this->descriptionText->SetSize(442, 44);
  this->descriptionText->Move(140, 0);
  this->descriptionText->SetText("");
  this->descriptionText->SetFitText(1);
  this->descriptionText->SetAlign(TA_LEFT, TA_CENTER);
  this->descriptionText->SetFont(OBFUSCATE_KEY_TEXT_NAMED("Gulim", 0x9949BFD527532943ULL, fontName));
  this->descriptionText->SetFontHeight(12);
  this->descriptionText->SetBold(0);
  this->descriptionText->SetColor(0x2A435D);
  this->descriptionText->SetShadow(0, 0xFFFFFF);
  this->descriptionText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->descriptionText);
}

// OFFSET: 0x009C5BB0
// FUNCTION: fn_14001
void CUIIntro::OnCreate(int width, int height) {
  this->banner = new CUIStaticImage();
  this->banner->SetSize(630, 216);
  this->banner->Move(0, 0);
  {
    this->banner->SetImage(std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\bg_banner.bmp", 0xC517FB932D95BB6DULL)));
  }
  this->AddChild(this->banner);

  this->image = new CUIStaticImage();
  this->image->SetSize(583, 162);
  this->image->Move(22, 27);
  this->image->SetImage(std::string(""));
  this->AddChild(this->image);

  CUIListBoxEx<CUITabInfo, Guide_Intro::Contents>* contents = new CUIListBoxEx<CUITabInfo, Guide_Intro::Contents>();
  this->contents = contents;
  contents->itemWidth = 603;
  contents->rowHeight = 44;
  contents->SetSize(603, 166);
  this->contents->Move(10, 207);
  this->contents->SetOnSelect([this](CUITabInfo* item, const Guide_Intro::Contents& contents) { this->OnSelectContents(item, contents); });
  this->contents->SetBinder([this](CUITabInfo* item, const Guide_Intro::Contents& contents) { this->BindContents(item, contents); });
  {
    this->contents->SetImages(
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_1.bmp", 0x23BBD58F8B5FF5C9ULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_1.bmp", 0x0B7109397F6B1387ULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_1.bmp", 0x03772763F96D9DA5ULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_1.bmp", 0x050505679903579BULL)
    );
  }
  {
    CUIListBoxEx<CUITabInfo, Guide_Intro::Contents>* contents = this->contents;
    contents->itemX = 0;
    contents->itemY = 0;
  }
  this->contents->scrollBar->SetSize(8, 166);
  this->contents->scrollBar->Move(595, 0);
  this->contents->scrollBar->step = 44;
  {
    this->contents->SetScrollBarButtonImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0xDD3913D5D7F97BE1ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0xBF2B4B31397FF5A7ULL))
    );
  }
  {
    this->contents->SetScrollBarBackground(std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x83EFBFBB37EDBDBDULL)));
  }
  {
    this->contents->SetScrollBarThumbImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0xED796785D1DF137FULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0xD97D5DBDBB2F2709ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0xA5FD29D7AB6DC59FULL))
    );
  }
  this->contents->RebuildItems();
  this->AddChild(this->contents);
}

// OFFSET: 0x009C6F50
// FUNCTION: fn_14002
void CUIItem::OnCreate(int width, int height) {
  CUIListBoxEx<CUIItemInfo, CItemData>* itemList = new CUIListBoxEx<CUIItemInfo, CItemData>();
  this->itemList = itemList;
  itemList->itemWidth = 603;
  itemList->rowHeight = 128;
  itemList->SetSize(627, 355);
  this->itemList->Move(0, 0);
  this->itemList->SetOnSelect([this](CUIItemInfo* item, const CItemData& data) { this->OnSelectItem(item, data); });
  this->itemList->SetBinder([this](CUIItemInfo* item, const CItemData& data) { this->BindItem(item, data); });
  {
    this->itemList->SetImages(
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_3_normal.bmp", 0xC9712D676B5B3943ULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_3_press.bmp", 0xED15938D333D2DB9ULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_3_over.bmp", 0xBD2BA1C11B01E73BULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_3_normal.bmp", 0x4B755DB19953E311ULL)
    );
  }
  {
    CUIListBoxEx<CUIItemInfo, CItemData>* itemList = this->itemList;
    itemList->itemX = 0;
    itemList->itemY = 0;
  }
  this->itemList->scrollBar->SetSize(8, 355);
  this->itemList->scrollBar->Move(619, 0);
  this->itemList->scrollBar->step = 20;
  {
    this->itemList->SetScrollBarButtonImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x4331A17F33095FEBULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0xD1056FF94D4D2773ULL))
    );
  }
  {
    this->itemList->SetScrollBarBackground(std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x0F97E779A933D917ULL)));
  }
  {
    this->itemList->SetScrollBarThumbImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x3789496BE3E1D141ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0x41CFCB831F6B6B91ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x5DE7712FAB613F75ULL))
    );
  }
  this->itemList->RebuildItems();
  this->AddChild(this->itemList);

  this->findButton = new CUIImageButton();
  this->findButton->SetSize(62, 20);
  this->findButton->Move(471, 363);
  this->findButton->SetOnClick([this]() { this->RequestNavigation(); });
  {
    CUIImageButton* button = this->findButton;
    button->disabled = 0;
    button->Invalidate();
  }
  {
    this->findButton->SetImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_normal.bmp", 0x81F58DED5D470D01ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_press.bmp", 0x454D31872BB3EDCBULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_over.bmp", 0x85E1F5A7A5755B7FULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_disable.bmp", 0xAD6153019F93A527ULL))
    );
  }
  this->AddChild(this->findButton);

  this->navigationButton = new CUIImageButton();
  this->navigationButton->SetSize(62, 20);
  this->navigationButton->Move(540, 363);
  this->navigationButton->SetOnClick([this]() { this->SearchNavigation(); });
  {
    CUIImageButton* button = this->navigationButton;
    button->disabled = 0;
    button->Invalidate();
  }
  {
    this->navigationButton->SetImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_normal.bmp", 0xBFF5C517A1A77F59ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_press.bmp", 0x659975C121557D3DULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_over.bmp", 0xB7A96F8701BB4B6BULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_disable.bmp", 0xA31F69E7EFED01C9ULL))
    );
  }
  this->AddChild(this->navigationButton);
}

// OFFSET: 0x009CDD40
// FUNCTION: fn_14006
void CUIQuest::OnCreate(int width, int height) {
  CUIListBoxEx<CUIQuestInfo, CQuestInfo>* questList = new CUIListBoxEx<CUIQuestInfo, CQuestInfo>();
  this->questList = questList;
  questList->itemWidth = 603;
  questList->rowHeight = 97;
  questList->SetSize(627, 355);
  this->questList->Move(0, 0);
  this->questList->SetOnSelect([this](CUIQuestInfo* item, const CQuestInfo& data) { this->OnSelectQuest(item, data); });
  this->questList->SetBinder([this](CUIQuestInfo* item, const CQuestInfo& data) { this->BindQuestInfo(item, data); });
  {
    this->questList->SetImages(
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_2_normal.bmp", 0x793F370985ED674FULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_2_press.bmp", 0x176F138D5DD7F365ULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_2_over.bmp", 0xFBD599E117C547C1ULL),
      OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\list_2_normal.bmp", 0x0F41EBBDA32D1B17ULL)
    );
  }
  {
    CUIListBoxEx<CUIQuestInfo, CQuestInfo>* questList = this->questList;
    questList->itemX = 0;
    questList->itemY = 0;
  }
  this->questList->scrollBar->SetSize(8, 355);
  this->questList->scrollBar->Move(619, 0);
  this->questList->scrollBar->step = 20;
  {
    this->questList->SetScrollBarButtonImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x2D51E3B7236175EDULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0xF3CB6F7711A71B6DULL))
    );
  }
  {
    this->questList->SetScrollBarBackground(std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0x839B27DF8F5967B3ULL)));
  }
  {
    this->questList->SetScrollBarThumbImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x9FED7DA189490D5DULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0x452FEF0D7FC95565ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x4F637DC51307B759ULL))
    );
  }
  this->questList->RebuildItems();
  this->AddChild(this->questList);

  this->findButton = new CUIImageButton();
  this->findButton->SetSize(62, 20);
  this->findButton->Move(471, 363);
  this->findButton->SetOnClick([this]() { this->RequestNavigation(); });
  {
    CUIImageButton* button = this->findButton;
    button->disabled = 0;
    button->Invalidate();
  }
  {
    this->findButton->SetImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_normal.bmp", 0x2DCB7567394DC1ABULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_press.bmp", 0xB39FA7917BCFBB8DULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_over.bmp", 0x8D1D0FF1AF2B13F7ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_find_disable.bmp", 0x4F99DF03C3EF31B7ULL))
    );
  }
  this->AddChild(this->findButton);

  this->navigationButton = new CUIImageButton();
  this->navigationButton->SetSize(62, 20);
  this->navigationButton->Move(540, 363);
  this->navigationButton->SetOnClick([this]() { this->SearchNavigation(); });
  {
    CUIImageButton* button = this->navigationButton;
    button->disabled = 0;
    button->Invalidate();
  }
  {
    this->navigationButton->SetImages(
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_normal.bmp", 0x9171997D6963C9F7ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_press.bmp", 0xCFF3899D95AF355FULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_over.bmp", 0xE52DF30DCBAF7125ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\AdventureGuide\\btn_move_disable.bmp", 0x234977DDB54BC71DULL))
    );
  }
  this->AddChild(this->navigationButton);
}

// OFFSET: 0x009CAE30
// FUNCTION: fn_14004
void CUIMonster::OnCreate(int width, int height) {
  CUIListBoxEx<CUIMonsterInfo, CMonsterData>* monsterList = new CUIListBoxEx<CUIMonsterInfo, CMonsterData>();
  this->monsterList = monsterList;
  monsterList->itemWidth = 603;
  monsterList->rowHeight = 128;
  monsterList->SetSize(627, 355);
  this->monsterList->Move(0, 0);
  this->monsterList->SetOnSelect([this](CUIMonsterInfo* item, const CMonsterData& data) { this->OnSelectMonster(item, data); });
  this->monsterList->SetBinder([this](CUIMonsterInfo* item, const CMonsterData& data) { this->BindMonster(item, data); });
  this->monsterList->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\list_3_normal.bmp", 0xE33F2FF779878559ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\list_3_press.bmp", 0xF15F8785CDE369BFULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\list_3_over.bmp", 0x792FFD1325418FB5ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\list_3_normal.bmp", 0x49D33529F1556333ULL).Text()
  );
  {
    CUIListBoxEx<CUIMonsterInfo, CMonsterData>* monsterList = this->monsterList;
    monsterList->itemX = 0;
    monsterList->itemY = 0;
  }
  this->monsterList->scrollBar->SetSize(8, 355);
  this->monsterList->scrollBar->Move(619, 0);
  this->monsterList->scrollBar->step = 20;
  this->monsterList->SetScrollBarButtonImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_up.bmp", 0x01CB4F1DF9D3F931ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_arrow_down.bmp", 0xC5B1BBCD9BC9C997ULL).Text()
  );
  this->monsterList->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_bg_mid.bmp", 0xC1BB8111EDD183E1ULL).Text());
  this->monsterList->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_up.bmp", 0x1767DDE18D779D8BULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_mid.bmp", 0x0B23D10F2F49D72BULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\scroll_thumb_down.bmp", 0x136F2F9915D1DBCFULL).Text()
  );
  this->monsterList->RebuildItems();
  this->AddChild(this->monsterList);

  this->navigationButton = new CUIImageButton();
  this->navigationButton->SetSize(62, 20);
  this->navigationButton->Move(540, 363);
  this->navigationButton->SetOnClick([this]() { this->SearchNavigation(); });
  {
    CUIImageButton* button = this->navigationButton;
    button->disabled = 0;
    button->Invalidate();
  }
  this->navigationButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\btn_navi_normal.bmp", 0x6BDF334F2BFDAD51ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\btn_navi_press.bmp", 0x674D9F3975573D41ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\btn_navi_over.bmp", 0x79E915E9AF6F55DDULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\AdventureGuide\\btn_navi_disbale.bmp", 0xB7AFBD2FD9FD7501ULL).Text()
  );
  this->AddChild(this->navigationButton);
}

// OFFSET: 0x009DBAC0
// FUNCTION: fn_45477
void CUIMonster::SearchNavigation() {
  g_navigationManager.searchText = this->navigationTarget;
  g_navigationManager.UpdateSearchResults();
  g_navigationManager.selectedPath = 0;
  g_navigationManager.selectedPathNode = 0;
  g_navigationManager.SelectNodeState();
  if (g_windowMgr.LookupWindow(WID_NAVIGATIONV4WND)) {
    g_navigationManager.SetViewMode(NAVIGATION_VIEW_SEARCH);
    g_navigationManager.ClearSavedTarget();
    g_windowMgr.CloseWindow(WID_NAVIGATIONRUIDEWND);
    g_windowMgr.navigationWnd->RefreshLayout();
    g_windowMgr.Promote(g_windowMgr.LookupWindow(WID_NAVIGATIONV4WND));
  } else {
    g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
  }
}

}
