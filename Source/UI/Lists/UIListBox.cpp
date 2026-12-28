#include "UI/Items/UISwapEquipmentWnd.h"
#include "Client/Session/Session.h"
#include "Script/LuaScript.h"
#include <map>
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Text/TextContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Items/ItemLink.h"
#include "UI/Text/ColoredText.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIListBox.h"
#include "UI/EntryQueue/UIEntryQueueWnd.h"
#include "UI/Lists/UIListBoxID.h"
#include "UI/Lists/UIMemberListBox.h"
#include "Render/Text/FontCache.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Navigation/UIListBoxNavi.h"
#include "UI/SelectPackageItemBox/UIPackageBoxNameList.h"
#include "UI/Text/PixelTextWrapping.h"
#include "UI/Text/TextTags.h"
#include "UI/Window/WindowManagerWindows.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mbstring.h>

// OFFSET: 0x0086E750
// FUNCTION: fn_11076
UIServerListBox::UIServerListBox() : UIListBox(), balloon(nullptr) {
}

// OFFSET: 0x00871040
// FUNCTION: fn_11105
UIListBox::~UIListBox() = default;

// OFFSET: 0x008711A0
// FUNCTION: fn_51362
UIListBoxNavi::~UIListBoxNavi() {
  this->lineColors.clear();
}

// OFFSET: 0x00871480
// FUNCTION: fn_51365
UIPackageBoxNameList::~UIPackageBoxNameList() = default;

// OFFSET: 0x008705B0
// FUNCTION: fn_51356
UIComboBox::~UIComboBox() = default;

// OFFSET: 0x008704D0
// FUNCTION: fn_11101
UIChatHisBox::~UIChatHisBox() {
}

// OFFSET: 0x008718E0
// FUNCTION: fn_49395
// OFFSET: 0x008740F0
// FUNCTION: fn_11177
UIServerListBox::~UIServerListBox() = default;

// OFFSET: 0x0087BB00
// FUNCTION: fn_11251
void UIScrollBar::Configure(int x, int y, int length, int vertical, int arrowLength, int thickness) {
  this->vertical = vertical;
  this->arrowLength = arrowLength;
  this->thickness = thickness;

  int width = 0;
  int height = 0;

  switch (vertical) {
  case SCROLLBAR_HORIZONTAL:
    width = length;
    height = thickness;
    break;
  case SCROLLBAR_VERTICAL:
    width = thickness;
    height = length;
    break;
  }

  UIWindow::Resize(width, height);
  this->Move(x, y);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x0087B640
// FUNCTION: fn_11245
void UIListBox::Configure(int x, int y, int width, int height, unsigned char value) {
  this->transparent = value;
  UIWindow::Resize(width, height);
  this->Move(x, y);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x00874E50
// FUNCTION: fn_51846
void UIChatHisBox3::AddTextWrapped(const char* text, unsigned long color, const char* prefix) {
  const int width = this->geometry.width - this->fontHeight * static_cast<int>(std::strlen(prefix)) * 2;
  std::vector<std::string> lines;
  std::vector<bool> breaks;
  this->WrapTextWithBreaks(text, &lines, &breaks, width);
  for (unsigned int index = 0; index < lines.size(); ++index) {
    const std::size_t length = std::strlen(lines[index].c_str());
    char* line = new char[length + 1];
    std::strcpy(line, lines[index].c_str());
    line[length] = 0;
    if (line[length - 2] == '\r') {
      line[length - 2] = 0;
    }

    char* buffer = new char[std::strlen(line) + std::strlen(prefix) + 1];
    std::sprintf(buffer, "%s%s", prefix, line);
    this->AddText(buffer, color);
  }
}

// OFFSET: 0x00886840
// FUNCTION: fn_11326
void UIListBox::OnCreate(int width, int height) {
  auto* vertical = new UIScrollBar();
  this->verticalBar = vertical;
  const int verticalWidth = vertical->thickness;
  vertical->vertical = SCROLLBAR_VERTICAL;
  vertical->UIWindow::Resize(verticalWidth, height);
  vertical->Move((width - 13), 0);
  vertical->OnCreate(verticalWidth, height);
  vertical->OnSize(verticalWidth, height);
  this->AddChild(this->verticalBar);

  auto* horizontal = new UIScrollBar();
  this->horizontalBar = horizontal;
  const int horizontalHeight = horizontal->thickness;
  horizontal->vertical = SCROLLBAR_HORIZONTAL;
  horizontal->UIWindow::Resize((width - 13), horizontalHeight);
  horizontal->Move(0, (height - 13));
  horizontal->OnCreate((width - 13), horizontalHeight);
  horizontal->OnSize((width - 13), horizontalHeight);
  this->AddChild(this->horizontalBar);
}

// OFFSET: 0x008976E0
// FUNCTION: fn_11532
void UIListBox::Resize(int width, int height) {
  constexpr int scrollbarThickness = 12;
  constexpr int scrollbarInset = scrollbarThickness + 1;
  UIWindow::Resize(width, height);
  this->verticalBar->Resize(scrollbarThickness, height);
  this->verticalBar->Move((width - scrollbarInset), 0);
  this->horizontalBar->Resize((width - scrollbarInset), scrollbarThickness);
  this->horizontalBar->Move(0, (height - scrollbarInset));
  this->Refresh();
  this->topLine = 0;
}

// OFFSET: 0x008750D0
// FUNCTION: fn_11197
void UIChatHisBox::AddTextWrapped(const char* text, unsigned long color, const char* style) {
  std::vector<std::string> lines;
  const int width = this->verticalBar ? (this->geometry.width - 16) : this->geometry.width;

  if (GetNavigationLinkParser()->HasLink(std::string(text))) {
    this->AddText(text, color, style);
    return;
  }

  this->WrapPixelText(text, lines, width);

  for (unsigned index = 0; index < lines.size(); ++index) {
    const std::size_t length = std::strlen(lines[index].c_str());
    char* copy = new char[length + 1];
    std::strcpy(copy, lines[index].c_str());
    copy[length] = 0;
    this->AddText(copy, color, style);
    delete[] copy;
  }
}

// OFFSET: 0x008752F0
// FUNCTION: fn_11198
void UIChatHisBox3::AddText(const char* text, unsigned long color) {
  bool atBottom;
  if (this->verticalOverflow != 0) {
    atBottom = this->topLine == ((static_cast<int>(this->lines.size()) - this->geometry.height / this->lineHeight) + this->bottomMargin);
  } else {
    atBottom = true;
  }

  if (this->lines.size() >= this->maxLines) {
    this->ShiftNaviLinks();
    this->ShiftItemTags();
    this->DropOldestLines();
  }

  this->lineColors.push_back(color);

  int mode = LINK_WRAP_WITH_BREAKS;
  const auto* bytes = reinterpret_cast<const unsigned char*>(text);

  if (
    _mbsstr(bytes, reinterpret_cast<const unsigned char*>(g_itemLinkTagBegin.c_str())) ||
    _mbsstr(bytes, reinterpret_cast<const unsigned char*>(g_itemLinkTagEnd.c_str()))
  ) {
    this->AddItemLinkLine(text, color, reinterpret_cast<int>(&mode));
  } else if (GetNavigationLinkParser()->HasLink(std::string(text))) {
    this->AddNavigationLinkLine(text, color, reinterpret_cast<int>(&mode));
  } else {
    this->UIListBox::AddLine(text);
  }

  if (this->verticalOverflow != 0 && atBottom && this->autoScroll != 0) {
    this->topLine = (static_cast<int>(this->lines.size()) - this->geometry.height / this->lineHeight) + this->bottomMargin;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Invalidate();
  }

  this->Invalidate();
}

// OFFSET: 0x00875520
// FUNCTION: fn_11199
void UIChatHisBox::AddText(const char* text, unsigned long color, const char* style) {
  bool atBottom;
  if (this->verticalOverflow != 0) {
    atBottom = this->topLine == ((static_cast<int>(this->lines.size()) - this->geometry.height / this->lineHeight) + this->bottomMargin);
  } else {
    atBottom = true;
  }

  if (this->lines.size() >= this->maxLines) {
    this->ShiftNaviLinks();
    this->ShiftItemTags();
    this->DropOldestLines();
  }

  if (style) {
    this->history.push_back(std::string(style));
  } else {
    this->history.push_back("");
  }
  this->lineColors.push_back(color);

  const auto* bytes = reinterpret_cast<const unsigned char*>(text);

  if (
    _mbsstr(bytes, reinterpret_cast<const unsigned char*>(g_itemLinkTagBegin.c_str())) ||
    _mbsstr(bytes, reinterpret_cast<const unsigned char*>(g_itemLinkTagEnd.c_str()))
  ) {
    int mode = LINK_WRAP_PIXEL_TEXT;
    this->AddItemLinkLine(text, color, reinterpret_cast<int>(&mode));
  } else if (GetNavigationLinkParser()->HasLink(std::string(text))) {
    int mode = LINK_WRAP_PIXEL_TEXT;
    this->AddNavigationLinkLine(text, color, reinterpret_cast<int>(&mode));
  } else {
    this->UIListBox::AddLine(text);
  }

  if (this->verticalOverflow != 0 && atBottom) {
    this->topLine = (static_cast<int>(this->lines.size()) - this->geometry.height / this->lineHeight) + this->bottomMargin;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Invalidate();
  }

  this->Invalidate();
}

// OFFSET: 0x00875A70
// FUNCTION: fn_11201
void UIListBox::AddLine(const char* text) {
  this->lines.push_back(std::string(text));
  const int width = this->TextWidth(text, 0, 0, 12, 0, 0);
  this->contentWidth = std::max(this->contentWidth, width);
  this->Refresh();
}

// OFFSET: 0x00879F80
// FUNCTION: fn_11223
void UIListBox::Clear() {
  this->selected = -1;
  this->contentWidth = 0;
  this->horizontalOffset = 0;
  this->topLine = 0;
  this->verticalOverflow = 0;
  this->bottomMargin = 0;
  this->lines.clear();
  this->Refresh();
  this->Invalidate();
}

// OFFSET: 0x0089C270
// FUNCTION: fn_45597
void UIListBox::SetScrollPosition(int value) {
  if (this->verticalOverflow != 0) {
    this->verticalBar->position = value;
  }
  this->Refresh();
}

// OFFSET: 0x00890570
// FUNCTION: fn_11418
void UIListBox::OnLBtnDown(int x, int y) {
  this->selected = this->LineAt(x, y);
  this->Invalidate();
}

// OFFSET: 0x00890180
// FUNCTION: fn_11403
void UIListBox::OnLBtnDblClk(int, int) {
  if (this->selected != -1) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->selected, 0, 0);
  }
}

// OFFSET: 0x005C72F0
// FUNCTION: fn_03608
void UIListBox::OnRBtnDown(int, int) {
}

// OFFSET: 0x00892E60
// FUNCTION: fn_11496
void UIListBox::OnWheel(int value) {
  if (this->verticalOverflow != 0) {
    if (value < 0) {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, 3, 0, 0, 0);
    } else {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, -3, 0, 0, 0);
    }
  }
}

// OFFSET: 0x0088B770
// FUNCTION: fn_11366
void UIListBox::Paint() {
  if (this->transparent != 0) {
    this->ClearSurface(0xFFFF00FFu);

    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface(RGB(this->backgroundRed, this->backgroundGreen, this->backgroundBlue));
  }

  const int first = this->topLine;
  const int limit = ((this->geometry.height / this->lineHeight - this->bottomMargin) + first);
  const int end = static_cast<int>(std::min(static_cast<unsigned>(limit), this->lines.size()));
  std::uint32_t color = this->textColor;

  for (int index = first; index < end; ++index) {
    const int row = (index - first);

    if (index == this->selected) {
      this->FillRegion(0, (row * this->lineHeight), this->geometry.width, (this->lineHeight - 1), this->selectionColor);
    }

    const int x = (this->textInset - this->horizontalOffset);
    int y = (row * this->lineHeight);

    if (this->centerVertically == 1) {
      y = static_cast<int>(
        static_cast<float>((this->lineHeight - this->TextHeight(this->lines[index].c_str(), 0, 0, 12, 0, 0))) * 0.5f +
        static_cast<float>((row * this->lineHeight))
      );
    }

    this->DrawColoredText(x, y, this->lines[index].c_str(), this->lines[index].size(), color, 0, 12, false);
  }
}

// OFFSET: 0x00898B00
// FUNCTION: fn_11552
int UIListBox::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  const int value = argument1;

  switch (message) {
  case UM_SETCURITEM:
    this->selected = value;
    if (this->selected < 0) {
      this->selected = 0;
    }
    if (this->selected > this->lines.size() - 1) {
      this->selected = this->lines.size() - 1;
    }

    if (this->selected < this->topLine) {
      this->SendMsg(nullptr, UM_SCROLLVERT, -1, 0, 0, 0);
    }
    if (this->selected > this->topLine + this->geometry.height / this->lineHeight - 1) {
      this->SendMsg(nullptr, UM_SCROLLVERT, 1, 0, 0, 0);
    }

    this->Invalidate();
    this->Refresh();
    break;

  case UM_UPPUSH:
    this->selected = (this->selected - 1);

    if (this->selected < 0) {
      this->selected = 0;
    }

    if (this->selected < this->topLine) {
      this->SendMsg(nullptr, UM_SCROLLVERT, -1, 0, 0, 0);
    }

    this->Invalidate();
    this->Refresh();
    break;

  case UM_DOWNPUSH:
    this->selected = (this->selected + 1);
    if (this->selected > this->lines.size() - 1) {
      this->selected = this->lines.size() - 1;
    }

    if (this->selected > this->topLine - 1 + this->geometry.height / this->lineHeight) {
      this->SendMsg(nullptr, UM_SCROLLVERT, 1, 0, 0, 0);
    }

    this->Invalidate();
    this->Refresh();
    break;

  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->topLine;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->topLine = previous - this->geometry.height / this->lineHeight + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      this->topLine = previous - 1 + this->geometry.height / this->lineHeight;
    } else {
      this->topLine = previous + value;
    }

    if (this->topLine < 0) {
      this->topLine = 0;
    }

    if (this->topLine > this->lines.size() - this->geometry.height / this->lineHeight + this->bottomMargin) {
      this->topLine = this->lines.size() - this->geometry.height / this->lineHeight + this->bottomMargin;
    }

    this->verticalBar->position = this->topLine;
    this->verticalBar->Invalidate();
    this->Invalidate();

    if (this->transparent != 0 && this->parent) {
      this->parent->Invalidate();
    }

    return (this->topLine - previous);
  }

  case UM_SCROLLHORZ:
  case UM_SCROLLHORZPAGEUP:
  case UM_SCROLLHORZPAGEDOWN: {
    const int previous = this->horizontalOffset;
    if (message == UM_SCROLLHORZPAGEUP) {
      this->horizontalOffset = previous - 15;
    } else if (message == UM_SCROLLHORZPAGEDOWN) {
      this->horizontalOffset = previous + 15;
    } else {
      this->horizontalOffset = previous + value;
    }

    if (this->horizontalOffset < 0) {
      this->horizontalOffset = 0;
    }

    if (this->horizontalOffset > this->verticalOverflow * 16 - this->geometry.width + this->contentWidth) {
      this->horizontalOffset = this->verticalOverflow * 16 - this->geometry.width + this->contentWidth;
    }

    this->horizontalBar->position = this->horizontalOffset;
    this->horizontalBar->Invalidate();
    this->Invalidate();

    if (this->transparent != 0 && this->parent) {
      this->parent->Invalidate();
    }

    return (this->horizontalOffset - previous);
  }

  case UM_TEXT_LBTN_UP:
    if (argument3 > 0) {
      if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)) {
        window->SendMsg(nullptr, UM_ITEMEXPLANATION, argument3, 0, 0, 0);
      }
    }

    break;

  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x00880D90
// FUNCTION: fn_11291
bool UIListBox::CopyText(char* buffer, int length) {
  if (!buffer) {
    return false;
  }

  std::string text;
  const int count = static_cast<int>(this->lines.size());

  for (int index = 0; index < count; ++index) {
    text += this->lines[index].c_str();
  }

  if (length == 0) {
    std::memcpy(buffer, text.c_str(), this->TextLength());
  } else {
    std::memcpy(buffer, text.c_str(), length);
  }
  return true;
}

// OFFSET: 0x00880F60
// FUNCTION: fn_11292
int UIListBox::TextLength() {
  const int count = static_cast<int>(this->lines.size());
  int length = 0;

  for (int index = 0; index < count; ++index) {
    length += static_cast<int>(this->lines[index].size());
  }

  return length;
}

// OFFSET: 0x0087AAF0
// FUNCTION: fn_11238
void UIChatHisBox::CopyHistory(const UIChatHisBox& other) {
  this->historyTexts = other.historyTexts;
  this->historyColors = other.historyColors;
  this->historyItemIds = other.historyItemIds;
  this->RebuildHistory();
}

// OFFSET: 0x00875860
// FUNCTION: fn_11200
void UIComboBoxID::AddLine(const char* text, int id, int data) {
  const int index = static_cast<int>(this->lines.size());
  this->lines.insert({index, std::make_pair(id, text)});
  const int width = this->TextWidth(text, 0, 0, 12, 0, 0);
  this->contentWidth = std::max(this->contentWidth, width);
  this->Refresh();

  if (data != 0) {
    this->lineData.insert({index, data});
  }
}

// OFFSET: 0x00875DD0
// FUNCTION: fn_11203
void UIListBoxID::AddLine(const char* text, int id) {
  this->lines.insert({static_cast<int>(this->lines.size()), std::make_pair(id, text)});
  const int width = this->TextWidth(text, 0, 0, 12, 0, 0);
  this->contentWidth = std::max(this->contentWidth, width);
  this->Refresh();
}

// OFFSET: 0x0086D8C0
// FUNCTION: fn_11054
UIListBox2::UIListBox2() : UIListBox(), fontFamily(0), fontHeight(12), bold(0), italic(0) {
}

// OFFSET: 0x00870FD0
// FUNCTION: fn_49394
// OFFSET: 0x00873600
// FUNCTION: fn_11155
UIListBox2::~UIListBox2() = default;

// OFFSET: 0x0089BC80
// FUNCTION: fn_45602
void UIListBox2::SetFont(int family, int height, unsigned char boldValue, unsigned char italicValue) {
  this->fontFamily = family;
  this->fontHeight = height;
  this->bold = boldValue;
  this->italic = italicValue;
  this->Invalidate();
}

// OFFSET: 0x00BA42E0
// FUNCTION: fn_19684
UIEntryQueueListBox::UIEntryQueueListBox() : UIListBox() {
}


// OFFSET: 0x0086DBD0
// FUNCTION: fn_11057
UIListBoxID::UIListBoxID()
    : UIWindow(0), lines(), selected(0), topLine(0), horizontalOffset(0), contentWidth(0), verticalBar(nullptr),
      horizontalBar(nullptr) {
  this->verticalOverflow = 0;
  this->bottomMargin = 0;
  this->transparent = 0;
  this->lineHeight = 16;
  for (int i = 0; i < 3; ++i) {
    this->backgroundColor[i] = 255;
  }
  this->selectionColor = g_skinInfo.PaletteColor({3, 2}, g_skinInfo.Selected());
}

// OFFSET: 0x0082F720
// FUNCTION: fn_52121
void UISwapEquipmentWnd::GetLayerOrder(int* order) {
  for (int index = 0; index < 8; ++index) {
    order[index] = index;
  }

  std::map<int, int> layers;
  for (int layer = 4; layer <= 6; ++layer) {
    int view = 0;
    int type = 0;
    switch (layer) {
    case 4:
      view = this->midAccessory;
      type = 4;
      break;
    case 5:
      view = this->topAccessory;
      type = 3;
      break;
    case 6:
      view = this->bottomAccessory;
      type = 2;
      break;
    }

    int priority = -1;
    g_session.m_hotkeyScript->Call("GetLayerPriority", "ddd>d", 0, type, view, &priority);
    const std::pair<int, int> entry(priority, layer);
    layers.insert(entry);
  }

  int index = 4;
  for (std::map<int, int>::iterator layer = layers.begin(); layer != layers.end(); ++layer, ++index) {
    order[index] = layer->second;
  }
}

