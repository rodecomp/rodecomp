#include "UI/Window/WindowId.h"
#include "UI/ProbabilityTable/UIProbabilityTable.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"

#include "Network/TextEncoding.h"
#include "UI/Edit/UIEditBoxEx.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Window/UIControl.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Text/UIStaticTextControl.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Renderer.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "UI/Window/UIRegisterMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <cstring>
#include <iterator>
#include <string>
#include <string_view>

// OFFSET: 0x00496D70
// FUNCTION: fn_48949
// GLOBAL: gl_25157
static const std::string g_probabilityHighlightBegin = "^FF0000<B>";
// OFFSET: 0x00496D30
// FUNCTION: fn_48950
// GLOBAL: gl_25158
static const std::string g_probabilityHighlightEnd = "^000000</B>";

namespace {

}

struct ProbabilityTableFreezeCallback {
  virtual ~ProbabilityTableFreezeCallback() = default;

  /* 0004 */ CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>* list;

  void operator()(CUIListItem* const& item);
};

struct ProbabilityTableSelectCallback {
  virtual ~ProbabilityTableSelectCallback() = default;

  /* 0004 */ CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>* list;

  void operator()(CUIListItem* const& item);
};

// OFFSET: 0x00A4CD60
// FUNCTION: fn_16148
void ProbabilityTableFreezeCallback::operator()(CUIListItem* const& item) {
  CUIListItem* selectedItem = item;
  for (ProbabilityTable::CUIItem* row : this->list->items) {
    row->SetHighlighted(selectedItem == row);
  }
}

// OFFSET: 0x00A4CE10
// FUNCTION: fn_16152
void ProbabilityTableSelectCallback::operator()(CUIListItem* const& item) {
  CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>* list = this->list;
  CUIListItem* selectedItem = item;
  if (!list->layoutFlag) {
    for (ProbabilityTable::CUIItem* row : list->items) {
      if (selectedItem != row) {
        row->SetSelected(false);
      }
    }

    selectedItem->SetSelected(true);
    if (selectedItem->index != static_cast<int>(list->selected) || !list->selectionFlag) {
      ProbabilityTable::CUIItem* probabilityItem = dynamic_cast<ProbabilityTable::CUIItem*>(selectedItem);
      if (probabilityItem) {
        const int selectedIndex = probabilityItem->index;
        list->selected = selectedIndex;
        if (list->onSelect && selectedIndex >= 0 &&
            static_cast<unsigned int>(selectedIndex) < list->data.size()) {
          auto node = list->data.begin();
          for (int index = selectedIndex; index > 0; --index) {
            ++node;
          }
          list->onSelect(probabilityItem, *node);
        }
      }
    }
  }
}

// OFFSET: 0x00A47EF0
// FUNCTION: fn_16104
bool UnusedTrueA47EF0() {
  return true;
}

// OFFSET: 0x00A47F00
// FUNCTION: fn_16105
bool UnusedTrueA47F00() {
  return true;
}

// OFFSET: 0x00A47F10
// FUNCTION: fn_16106
bool UnusedTrueA47F10() {
  return true;
}

// OFFSET: 0x00A48810
// FUNCTION: fn_52251
template <>
std::optional<ProbabilityTable::CItemData*> CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::SelectedData() {
  const int index = static_cast<int>(this->selected);
  if (index >= 0 && index < this->data.size()) {
    auto node = this->data.begin();
    std::advance(node, index);
    return &*node;
  }
  return std::nullopt;
}

// OFFSET: 0x00A4DB20
// FUNCTION: fn_52252
template <>
int CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::EmplaceData(ProbabilityTable::CItemData&& value, bool refresh) {
  this->data.push_back(std::move(value));
  if (refresh) {
    this->UpdateScrollBar();
  }
  return this->data.size() - 1;
}

// OFFSET: 0x00A4C040
// FUNCTION: fn_52253
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::HighlightItem(CUIListItem* item) {
  for (ProbabilityTable::CUIItem* other : this->items) {
    other->SetHighlighted(item == other);
  }
}

// OFFSET: 0x00A47FA0
// FUNCTION: fn_16108
template <>
CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::CUIListBoxEx()
    : CUIControl(), scrollBar(nullptr), itemWidth(0), rowHeight(0), itemX(0), itemY(0), layoutFlag(0), selected(static_cast<unsigned int>(-1)),
      selectionFlag(1), rebind(0) {
}

// OFFSET: 0x00A48160
// FUNCTION: fn_16109
template <>
CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::~CUIListBoxEx() {
}

// OFFSET: 0x00A48550
// FUNCTION: fn_52171
template <>
ProbabilityTable::CUIItem* CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::CreateItem() {
  ProbabilityTable::CUIItem* item = new ProbabilityTable::CUIItem();
  item->SetSize(this->itemWidth, this->rowHeight);
  item->Show(WINDOW_HIDDEN);
  item->SetImageResources(this->normalImage, this->hoverImage, this->pressedImage, this->disabledImage);
  item->SetOnHover([this](CUIListItem* listItem) {
    for (ProbabilityTable::CUIItem* other : this->items) {
      other->SetHighlighted(other == listItem);
    }
  });
  item->SetOnPress([this](CUIListItem* listItem) {
    this->SelectItem(listItem);
  });
  this->AddChild(item);
  return item;
}

// OFFSET: 0x00A486C0
// FUNCTION: fn_16114
CUIFrameWnd* CreateProbabilityTable() {
  return new CUIProbabilityTable();
}

struct UIRegistration {
  // INLINED
  __forceinline UIRegistration(int id, std::function<CUIFrameWnd*()> factory) {
    Singleton<CUIRegisterMgr>::GetInstance()->Register(id, factory);
  }
};

// OFFSET: 0x00496610
// FUNCTION: fn_45551
static UIRegistration s_probabilityTableRegistered(10012, CreateProbabilityTable);

// OFFSET: 0x00A48740
// FUNCTION: fn_16115
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::ClearItems() {
  for (ProbabilityTable::CUIItem* item : this->items) {
    this->RemoveChild(item, 1);
  }

  this->items.clear();
  this->selected = static_cast<unsigned int>(-1);
}

// OFFSET: 0x00A487D0
// FUNCTION: fn_16116
void CUIProbabilityTable::Initialize() {
  this->m_ownsBackgroundColor = false;
  this->m_ownsBorderColor = false;
  this->Resize(345, 455);
  this->Move(0, 0);
  this->OnCreate(this->geometry.width, this->geometry.height);
  this->OnInit();
}

// OFFSET: 0x00A48860
// FUNCTION: fn_16117
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::OnCreate(int width, int height) {
  this->scrollBar = new CUIVScrollBar();
  this->scrollBar->Show(WINDOW_HIDDEN);
  this->scrollBar->SetOnChange([this](int position) { this->OnScroll(position); });
  this->AddChild(this->scrollBar);
}

namespace ProbabilityTable {

// OFFSET: 0x00A4D620
// FUNCTION: fn_16190
CUIItem::CUIItem() : CUIListItem(), nameText(nullptr), probabilityText(nullptr), backgroundColor(0xFFFFFFFF) {
}

// OFFSET: 0x00A4D980
// FUNCTION: fn_51344
CUIItem::~CUIItem() = default;

// OFFSET: 0x00A48A70
// FUNCTION: fn_16118
void CUIItem::OnCreate(int width, int height) {
  this->nameText = new CUITextViewer();
  this->nameText->SetSize(231, 29);
  this->nameText->Move(1, 0);
  this->nameText->SetTextOffset(0, 6);
  this->nameText->SetFont(std::string(OBFUSCATE_KEY_TEXT("Gulim", 0xEDC74F6D13DF71EFULL)));
  this->nameText->SetFontHeight(12);
  this->nameText->SetBold(0);
  this->nameText->SetTextColor(0);
  this->nameText->SetOutline(0, 0xFFFFFF);
  this->nameText->SetLineSpacing(2);
  this->nameText->SetBackgroundColor(0xFFFFFF);
  this->nameText->SetPadding(10, 1, 0, 0);
  this->nameText->SetScrollBarSize(13, 29);
  this->nameText->SetScrollStep(29);
  this->nameText->SetScrollBarButtonImages("", "");
  this->nameText->SetScrollBarBackground("");
  this->nameText->SetScrollBarThumbImage("");
  this->AddChild(this->nameText);

  this->probabilityText = new CUITextViewer();
  this->probabilityText->SetSize(78, 29);
  this->probabilityText->Move(233, 0);
  this->probabilityText->SetTextOffset(2, 6);
  this->probabilityText->SetFont(std::string(OBFUSCATE_KEY_TEXT("Gulim", 0x03772763F96D9DA5ULL)));
  this->probabilityText->SetFontHeight(12);
  this->probabilityText->SetBold(0);
  this->probabilityText->SetTextColor(0);
  this->probabilityText->SetOutline(0, 0xFFFFFF);
  this->probabilityText->SetLineSpacing(6);
  this->probabilityText->SetBackgroundColor(0xFFFFFF);
  this->probabilityText->SetPadding(0, 1, 10, 0);
  this->probabilityText->SetScrollBarSize(13, 29);
  this->probabilityText->SetScrollStep(29);
  this->probabilityText->SetScrollBarButtonImages("", "");
  this->probabilityText->SetScrollBarBackground("");
  this->probabilityText->SetScrollBarThumbImage("");
  this->AddChild(this->probabilityText);
}

}

// OFFSET: 0x00A4C090
// FUNCTION: fn_16122
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::AddNewItem() {
  if (this->itemWidth <= 0 || this->rowHeight <= 0) {
    return;
  }

  const auto end = this->items.end();
  for (auto it = this->items.begin(); it != end; ++it) {
    this->RemoveChild(*it, 1);
  }
  this->items.clear();
  this->selected = static_cast<unsigned int>(-1);

  if (this->geometry.height >= this->rowHeight) {
    unsigned int count = static_cast<unsigned int>(this->geometry.height / this->rowHeight) + 1;
    if (this->geometry.height % this->rowHeight >= 2) {
      ++count;
    }
    this->items.resize(count);
    for (ProbabilityTable::CUIItem*& slot : this->items) {
      slot = this->CreateItem();
    }
  }

  this->scrollBar->SetTotal(this->geometry.height);
  this->scrollBar->SetVisible(this->geometry.height);
}

// OFFSET: 0x00A4C2F0
// FUNCTION: fn_16123
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::LoadSkin(bool resolveSkin) {
  this->normalImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[0], resolveSkin));
  this->hoverImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[1], resolveSkin));
  this->pressedImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->imageNames[2], resolveSkin));
  this->disabledImage = CResPtr<CBitmapRes>(this->LoadBitmapResource(this->disabledName, resolveSkin));
  for (ProbabilityTable::CUIItem* item : this->items) {
    item->SetImageResources(this->normalImage, this->hoverImage, this->pressedImage, this->disabledImage);
  }
}

// OFFSET: 0x00A4C500
// FUNCTION: fn_16124
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->AddNewItem();
  this->scrollBar->Resize(this->scrollBar->geometry.width, height);
  this->scrollBar->SetTotal(static_cast<int>(this->data.size()) * this->rowHeight + this->itemY);
  this->scrollBar->SetVisible(this->geometry.height);
  this->scrollBar->SetPosition(this->scrollBar->position);
  this->rebind = 1;
}

// OFFSET: 0x00A4BFF0
// FUNCTION: fn_16120
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x00A4C000
// FUNCTION: fn_16121
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::OnWheel(int value) {
  if (!this->scrollBar->dragging && this->scrollBar->total > this->scrollBar->visible) {
    this->scrollBar->OnWheel(value);
  } else if (this->parent) {
    this->parent->OnWheel(value);
  }
}

// OFFSET: 0x00A4C580
// FUNCTION: fn_16125
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::OnScroll(int position) {
  if (this->items.empty()) {
    return;
  }
  if (this->data.size() == 0) {
    for (ProbabilityTable::CUIItem* item : this->items) {
      item->index = -1;
      item->Show(WINDOW_HIDDEN);
    }
    return;
  }

  const int first = this->items.front()->index;
  unsigned int row = position / this->rowHeight;
  if (first != -1) {
    if (first < static_cast<int>(row)) {
      const unsigned int shift = row - first;
      if (shift < static_cast<unsigned int>(this->items.size())) {
        std::rotate(this->items.begin(), this->items.begin() + shift, this->items.end());
      }
    } else if (first > static_cast<int>(row)) {
      const unsigned int shift = first - row;
      if (shift < static_cast<unsigned int>(this->items.size())) {
        std::rotate(this->items.begin(), this->items.end() - shift, this->items.end());
      }
    }
  }

  auto it = this->items.begin();
  for (int y = this->itemY - position % this->rowHeight; y < this->geometry.height; y += this->rowHeight, ++it, ++row) {
    if (it == this->items.end() || row >= this->data.size()) {
      break;
    }
    ProbabilityTable::CUIItem* item = *it;
    if (item) {
      if (this->rebind || row != static_cast<unsigned int>(item->index)) {
        item->index = row;
        if (this->binder) {
          auto node = this->data.begin();
          std::advance(node, static_cast<int>(row));
          this->binder(item, *node);
        }
      }
      item->SetSelected(row == this->selected);
      item->Move(this->itemX, y);
      item->Show(WINDOW_VISIBLE);
    }
  }

  for (auto end = this->items.end(); it != end; ++it) {
    ProbabilityTable::CUIItem* item = *it;
    item->index = -1;
    item->Show(WINDOW_HIDDEN);
  }
}

// OFFSET: 0x00A4C780
// FUNCTION: fn_16126
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::SelectItem(CUIListItem* item) {
  if (this->layoutFlag) {
    return;
  }
  for (ProbabilityTable::CUIItem* other : this->items) {
    if (item != other) {
      other->SetSelected(0);
    }
  }
  item->SetSelected(1);
  if (item->index == static_cast<int>(this->selected) && this->selectionFlag) {
    return;
  }
  ProbabilityTable::CUIItem* selectedItem = dynamic_cast<ProbabilityTable::CUIItem*>(item);
  if (!selectedItem) {
    return;
  }
  this->selected = selectedItem->index;
  if (this->onSelect && static_cast<int>(this->selected) >= 0 && this->selected < this->data.size()) {
    auto node = this->data.begin();
    int count = static_cast<int>(this->selected);
    if (count > 0) {
      do {
        ++node;
        --count;
      } while (count > 0);
    }
    this->onSelect(selectedItem, *node);
  }
}

// OFFSET: 0x00A4E430
// FUNCTION: fn_52273
template <>
bool CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::SelectIndex(int index) {
  this->scrollBar->SetPosition(this->rowHeight * index);
  auto it = std::find_if(this->items.begin(), this->items.end(), [index](ProbabilityTable::CUIItem* item) { return index == item->index; });
  if (it != this->items.end()) {
    this->SelectItem(*it);
    return true;
  }
  return false;
}

// OFFSET: 0x00A4D6A0
// FUNCTION: fn_16191
CUIProbabilityTable::CUIProbabilityTable()
    : m_titleBar(nullptr), m_nameHeader(nullptr), m_searchEdit(nullptr), m_searchButton(nullptr), m_itemName(nullptr), m_probabilityHeader(nullptr), m_list(nullptr),
      m_itemId(0) {
}

// OFFSET: 0x00A4D9D0
// FUNCTION: fn_49364
// OFFSET: 0x00A4DAA0
// FUNCTION: fn_16193
CUIProbabilityTable::~CUIProbabilityTable() = default;

// OFFSET: 0x00A4DC90
// FUNCTION: fn_16195
void CUIProbabilityTable::OnButtonClick() {
}

// OFFSET: 0x00A4E010
// FUNCTION: fn_45473
void CUIProbabilityTable::OnClose() {
  g_windowMgr.CloseWindow(WID_PROBABILITYTABLE);
}

// OFFSET: 0x00A4DCA0
// FUNCTION: fn_16196
void CUIProbabilityTable::Search() {
  CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>* list = this->m_list;
  if (list->data.size() == 0) {
    return;
  }

  if (static_cast<int>(list->selected) >= 0 && list->selected < list->data.size()) {
    auto node = list->data.begin();
    for (int index = static_cast<int>(list->selected); index > 0; --index) {
      ++node;
    }
    RemoveAll(node->name, g_probabilityHighlightBegin);
    RemoveAll(node->name, g_probabilityHighlightEnd);
    this->m_list->RebindIndex(this->m_list->selected);
  }

  const std::string_view keyword(this->m_searchEdit->edit->Text());
  if (keyword.size() == 0) {
    this->m_lastSearch = keyword;
    return;
  }

  list = this->m_list;
  auto matches = [keyword](const ProbabilityTable::CItemData& data) {
    return FindSubstring(data.name, keyword) != -1;
  };

  auto start = list->data.begin();
  if (keyword != this->m_lastSearch) {
    start = list->data.begin();
  } else {
    int next = list->selected == list->data.size() - 1 ? 0 : static_cast<int>(list->selected) + 1;
    start = list->data.begin();
    std::advance(start, next);
  }

  auto found = std::find_if(start, list->data.end(), matches);
  if (found == list->data.end() && keyword == this->m_lastSearch) {
    found = std::find_if(list->data.begin(), list->data.end(), matches);
  }

  if (found != list->data.end()) {
    HighlightKeyword(found->name, keyword, g_probabilityHighlightBegin, g_probabilityHighlightEnd);

    this->m_list->SelectIndex(static_cast<int>(std::distance(list->data.begin(), found)));
    this->m_list->RebindIndex(this->m_list->selected);
  } else {
    g_windowMgr.Confirm(LookupMessage(MSI_NO_SEARCH_RESULTS), 0, true, false, 0, "메시지", 280, 120, 0);
  }

  this->m_lastSearch = keyword;
}

// OFFSET: 0x00A4E280
// FUNCTION: fn_16203
void CUIProbabilityTable::OnInit() {
  UIWindow* anchor = g_windowMgr.LookupWindow(WID_ITEMCOLLECTIONWND);
  if (anchor) {
    this->Move(anchor->geometry.x + anchor->geometry.width, anchor->geometry.y);
  } else {
    this->Move(g_renderer->viewport.centerX, (g_renderer->viewport.height - this->geometry.height) / 2);
  }

  this->m_titleBar->SetTitle(LookupMessage(MSI_PROBABILITY_TITLE));
  this->m_nameHeader->SetText(LookupMessage(MSI_COMPONENT_SEARCH));
  this->m_probabilityHeader->SetText(LookupMessage(MSI_PROBABILITY));
}

// OFFSET: 0x00A4E030
// FUNCTION: fn_16198
void CUIProbabilityTable::OnPrepareItem(ProbabilityTable::CUIItem*, const ProbabilityTable::CItemData&) {
}

// OFFSET: 0x00A4E040
// FUNCTION: fn_16199
void CUIProbabilityTable::BindItem(ProbabilityTable::CUIItem* item, const ProbabilityTable::CItemData& data) {
  item->nameText->Clear();
  item->probabilityText->Clear();
  item->nameText->AddLine(data.name);
  item->nameText->SetBackgroundColor(data.color);
  item->probabilityText->SetBackgroundColor(data.color);
  item->probabilityText->AddLine(FormatOwnedString("%.4lf%%", data.probability));
}

// INLINED
static void SetDisabled(CUIImageButton* button, unsigned char disabled) {
  button->disabled = disabled;
  button->Invalidate();
}

// INLINED
static void SetClickHandler(CUIImageButton* button, std::function<void()> handler) {
  button->onClick = handler;
}

// INLINED
static void SetSubmitHandler(CUIEditBoxEx* edit, std::function<void()> handler) {
  edit->onSubmit = handler;
}

// OFFSET: 0x00A493D0
// FUNCTION: fn_16119
void CUIProbabilityTable::OnCreate(int width, int height) {
  this->m_titleBar = new CUITitleBar();
  this->m_titleBar->SetSize(345, 17);
  this->m_titleBar->Move(0, 0);
  this->m_titleBar->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_left.bmp", 0x0B7109397F6B1387ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_mid.bmp", 0x23BBD58F8B5FF5C9ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_right.bmp", 0xC517FB932D95BB6DULL).DecryptedText());
  this->AddChild(this->m_titleBar);

  CUIStaticText* title = new CUIStaticText();
  title->SetSize(310, 17);
  title->Move(18, 0);
  title->SetText(OBFUSCATE_KEY("확률 공개", 0x9949BFD527532943ULL).DecryptedText());
  title->SetFitText(0);
  title->SetAlign(0, 6);
  title->SetFont(OBFUSCATE_KEY("Gulim", 0xCD8F077123FB7D6FULL).DecryptedText());
  title->SetFontHeight(12);
  title->SetBold(0);
  title->SetColor(0);
  title->SetShadow(1, 0xFFFFFF);
  title->SetOutline(0, 0xFFFFFF);
  CUITitleBar* titleBar = this->m_titleBar;
  titleBar->titleText = title;
  titleBar->AddChild(title);

  CUIImageButton* systemButton = new CUIImageButton();
  systemButton->SetSize(11, 11);
  systemButton->Move(3, 3);
  SetClickHandler(systemButton,[this]() { this->OnButtonClick(); });
  SetDisabled(systemButton, 0);
  systemButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0x13E33FA1A591AB67ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0x17A9E5BF39AD4737ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0xF14F79170939C7F1ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0xA5FD29D7AB6DC59FULL).DecryptedText()
  );
  this->m_titleBar->AddChild(systemButton);

  CUIImageButton* closeButton = new CUIImageButton();
  closeButton->SetSize(11, 11);
  closeButton->Move(331, 3);
  closeButton->SetOnClick([this]() { this->OnClose(); });
  SetDisabled(closeButton, 0);
  closeButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0xD97D5DBDBB2F2709ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0xED796785D1DF137FULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0x83EFBFBB37EDBDBDULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0xBF2B4B31397FF5A7ULL).DecryptedText()
  );
  this->m_titleBar->SetSecondButton(closeButton);

  this->m_nameHeader = new CUIStaticText();
  this->m_nameHeader->SetSize(160, 18);
  this->m_nameHeader->Move(10, 30);
  this->m_nameHeader->SetText(OBFUSCATE_KEY("구성품 검색", 0xDD3913D5D7F97BE1ULL).DecryptedText());
  this->m_nameHeader->SetFitText(0);
  this->m_nameHeader->SetAlign(2, 6);
  this->m_nameHeader->SetFont(OBFUSCATE_KEY("Gulim", 0x050505679903579BULL).DecryptedText());
  this->m_nameHeader->SetFontHeight(12);
  this->m_nameHeader->SetBold(0);
  this->m_nameHeader->SetColor(0);
  this->m_nameHeader->SetShadow(0, 0xFFFFFF);
  this->m_nameHeader->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->m_nameHeader);

  this->m_searchEdit = new CUIEditBoxEx();
  this->m_searchEdit->Create(130, 18, false);
  this->m_searchEdit->Move(180, 30);
  this->m_searchEdit->SetText("");
  this->m_searchEdit->SetTextColor(0);
  this->m_searchEdit->SetBackgroundColor(0xF7F7F7);
  this->m_searchEdit->SetBorderColor(0xC6C6C6);
  this->m_searchEdit->SetBorderWidth(1);
  this->m_searchEdit->SetMaximum(8);
  this->m_searchEdit->SetEditBounds(0, 0, 0, 0);
  this->m_searchEdit->SetMask(0);
  this->m_searchEdit->SetAlignment(0);
  SetSubmitHandler(this->m_searchEdit,[this]() { this->Search(); });
  this->AddChild(this->m_searchEdit);

  this->m_searchButton = new CUIImageButton();
  this->m_searchButton->SetSize(25, 18);
  this->m_searchButton->Move(310, 30);
  this->m_searchButton->SetOnClick([this]() { this->Search(); });
  SetDisabled(this->m_searchButton, 0);
  this->m_searchButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\navigation_interface3\\btn_searchbar_normal.bmp", 0x2F8B0F37118D157FULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\navigation_interface3\\btn_searchbar_press.bmp", 0xAD075B8DB599F1CDULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\navigation_interface3\\btn_searchbar_over.bmp", 0x2FE993D1DDE1F197ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\navigation_interface3\\btn_searchbar_normal.bmp", 0x39FF7FB50DEB998FULL).DecryptedText()
  );
  this->AddChild(this->m_searchButton);

  this->m_itemName = new CUIStaticText();
  this->m_itemName->SetSize(220, 24);
  this->m_itemName->Move(16, 61);
  this->m_itemName->SetText("");
  this->m_itemName->SetFitText(1);
  this->m_itemName->SetAlign(6, 6);
  this->m_itemName->SetFont(OBFUSCATE_KEY("Gulim", 0xB7FD8F670FC7B96BULL).DecryptedText());
  this->m_itemName->SetFontHeight(12);
  this->m_itemName->SetBold(1);
  this->m_itemName->SetColor(0);
  this->m_itemName->SetShadow(0, 0xFFFFFF);
  this->m_itemName->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->m_itemName);

  this->m_probabilityHeader = new CUIStaticText();
  this->m_probabilityHeader->SetSize(68, 24);
  this->m_probabilityHeader->Move(248, 61);
  this->m_probabilityHeader->SetText(OBFUSCATE_KEY("확률", 0xE7978FB5A94DD7FDULL).DecryptedText());
  this->m_probabilityHeader->SetFitText(1);
  this->m_probabilityHeader->SetAlign(6, 6);
  this->m_probabilityHeader->SetFont(OBFUSCATE_KEY("Gulim", 0x4941FD9F21BBB9FDULL).DecryptedText());
  this->m_probabilityHeader->SetFontHeight(12);
  this->m_probabilityHeader->SetBold(0);
  this->m_probabilityHeader->SetColor(0);
  this->m_probabilityHeader->SetShadow(0, 0xFFFFFF);
  this->m_probabilityHeader->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->m_probabilityHeader);

  CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>* listBox = new CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>();
  this->m_list = listBox;
  listBox->itemWidth = 312;
  listBox->rowHeight = 30;
  listBox->SetSize(325, 360);
  this->m_list->Move(10, 85);
  this->m_list->SetOnSelect([this](ProbabilityTable::CUIItem* item, const ProbabilityTable::CItemData& data) { this->OnPrepareItem(item, data); });
  this->m_list->SetBinder([this](ProbabilityTable::CUIItem* item, const ProbabilityTable::CItemData& data) { this->BindItem(item, data); });
  this->m_list->SetImages("", "", "", "");
  {
    CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>* list = this->m_list;
    list->itemX = 0;
    list->itemY = 0;
  }
  this->m_list->scrollBar->SetSize(13, 360);
  this->m_list->scrollBar->Move(312, 0);
  this->m_list->scrollBar->step = 30;
  this->m_list->SetScrollBarButtonImages(OBFUSCATE_KEY("유저인터페이스\\scroll0up.bmp", 0x35E5656B5DEDCD75ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\scroll0down.bmp", 0x793F370985ED674FULL).DecryptedText());
  this->m_list->SetScrollBarBackground(OBFUSCATE_KEY("유저인터페이스\\scroll0mid.bmp", 0xE55723712993051DULL).DecryptedText());
  this->m_list->SetScrollBarThumbImages(
    OBFUSCATE_KEY("유저인터페이스\\scroll0bar_up.bmp", 0x7115D9F973F913C9ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\scroll0bar_mid.bmp", 0xCB1D253B7FE1F563ULL).DecryptedText(),
    OBFUSCATE_KEY("유저인터페이스\\scroll0bar_down.bmp", 0x7941D76335CFA14FULL).DecryptedText()
  );
  this->m_list->AddNewItem();
  this->AddChild(this->m_list);
}

namespace ProbabilityTable {

// OFFSET: 0x00A4E110
// FUNCTION: fn_16200
void CUIItem::Paint() {
  this->ClearSurface(this->backgroundColor);
  this->FillRegion(0, this->geometry.height - 1, this->geometry.width, 1, 0xFFCEADA5);
  this->FillRegion(0, 0, 1, this->geometry.height, 0xFFCEADA5);
  this->FillRegion(232, 0, 1, this->geometry.height, 0xFFCEADA5);
  this->FillRegion(this->geometry.width - 1, 0, 1, this->geometry.height, 0xFFCEADA5);
}

}

// OFFSET: 0x00A4E180
// FUNCTION: fn_16201
void CUIProbabilityTable::Paint() {
  this->DrawFilledRoundedOutline(0, 0, this->geometry.width, this->geometry.height, 0xFFFFFFFF);
  this->DrawRoundedOutline(0, 0, this->geometry.width, this->geometry.height, 0xFF808080);
  this->FillRegion(10, 60, 312, 25, 0xFF99E5FF);
  this->FillRegion(10, 60, 312, 1, 0xFFCEADA5);
  for (int y = 84; y <= 444; y += 30) {
    this->FillRegion(10, y, 312, 1, 0xFFCEADA5);
  }
  this->FillRegion(10, 60, 1, 385, 0xFFCEADA5);
  this->FillRegion(242, 60, 1, 385, 0xFFCEADA5);
  this->FillRegion(321, 60, 1, 385, 0xFFCEADA5);
}

namespace ProbabilityTable {

// OFFSET: 0x00A4E250
// FUNCTION: fn_16202
void CUIItem::OnInit() {
  this->nameText->scrollBar->SetHidden(1);
  this->probabilityText->scrollBar->SetHidden(1);
}

// OFFSET: 0x00A4E350
// FUNCTION: fn_16204
void CUIItem::OnLBtnDown(int, int) {
}

}
