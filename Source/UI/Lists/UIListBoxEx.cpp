#include "Render/DeviceContext/DeviceContext.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIEnums.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Text/ColoredText.h"
#include "UI/Lists/UIListBox.h"
#include "UI/Lists/UIComboBoxEx.h"
#include "UI/Lists/UIListBoxEx.h"
#include "UI/Lists/UIScrollBar.h"

#include <algorithm>

// OFFSET: 0x0086CD40
// FUNCTION: fn_11037
UIComboBoxEx::UIComboBoxEx() : UIListBoxEx(), targetId(10041) {
}

// OFFSET: 0x0086DA90
// FUNCTION: fn_11056
UIListBoxEx::UIListBoxEx()
    : UIWindow(0), selected(0), topLine(0), horizontalOffset(0), contentWidth(0), verticalBar(nullptr), horizontalBar(nullptr) {
  this->verticalOverflow = 0;
  this->bottomMargin = 0;
  this->transparent = 0;
  this->lineHeight = 16;
  this->backgroundRed = 255;
  this->backgroundGreen = 255;
  this->backgroundBlue = 255;
  this->selectionColor = g_skinInfo.PaletteColor({2, 2}, g_skinInfo.Selected());
}

// OFFSET: 0x0087B690
// FUNCTION: fn_11246
void UIListBoxEx::Configure(int x, int y, int width, int height, unsigned char value) {
  this->transparent = value;
  UIWindow::Resize(width, height);
  this->Move(x, y);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x00886990
// FUNCTION: fn_11327
void UIListBoxEx::OnCreate(int width, int height) {
  auto* vertical = new UIScrollBar();
  this->verticalBar = vertical;
  const int thickness = vertical->thickness;
  vertical->vertical = SCROLLBAR_VERTICAL;
  vertical->UIWindow::Resize(thickness, height);
  vertical->Move((width - 13), 0);
  vertical->OnCreate(thickness, height);
  vertical->OnSize(thickness, height);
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

// OFFSET: 0x00897580
// FUNCTION: fn_11530
void UIComboBoxEx::Resize(int width, int height) {
  this->UIListBoxEx::Resize(width, height);
  if (this->verticalOverflow != 0) {
    this->topLine = 0;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Move((width - 13), 0);
    this->verticalBar->Invalidate();
  } else {
    this->topLine = 0;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Move((width - 13), 0);
  }
}

// OFFSET: 0x00897750
// FUNCTION: fn_11533
void UIListBoxEx::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->verticalBar->Resize(12, height);
  this->verticalBar->Move((width - 13), 0);
  this->horizontalBar->Resize((width - 13), 12);
  this->horizontalBar->Move(0, (height - 13));
  this->Refresh();
}

// OFFSET: 0x00875BE0
// FUNCTION: fn_11202
void UIListBoxEx::AddLine(const char* text, std::uint32_t color) {
  this->lines.insert(std::pair<const int, ExtendedListLine>(static_cast<int>(this->lines.size()), std::make_pair(text, color)));
  const int width = this->TextWidth(text, 0, 0, 12, 0, 0);
  this->contentWidth = std::max(this->contentWidth, width);
  this->Refresh();
}

// OFFSET: 0x0087A010
// FUNCTION: fn_11224
void UIListBoxEx::Clear() {
  this->selected = -1;
  this->contentWidth = 0;
  this->horizontalOffset = 0;
  this->topLine = 0;
  this->verticalOverflow = 0;
  this->bottomMargin = 0;
  this->lines.clear();
}

// OFFSET: 0x00895FC0
// FUNCTION: fn_11513
void UIListBoxEx::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  const int count = static_cast<int>(this->lines.size());
  int overflow = count - visible;

  if (overflow < 0) {
    overflow = 0;
  }

  this->verticalOverflow = overflow != 0;
  if (overflow != 0) {
    this->verticalBar->maximum = this->bottomMargin + overflow;
  } else {
    this->verticalBar->maximum = 0;
  }

  auto* bar = this->verticalBar;

  bar->total = count;
  bar->visible = visible;
  bar->Invalidate();

  if (bar->position > bar->maximum) {
    bar->position = bar->maximum;
  }

  this->verticalBar->Invalidate();
}

// OFFSET: 0x008905A0
// FUNCTION: fn_11419
void UIListBoxEx::OnLBtnDown(int x, int y) {
  this->selected = this->LineAt(x, y);
  this->Invalidate();
}

// OFFSET: 0x008901B0
// FUNCTION: fn_11404
void UIListBoxEx::OnLBtnDblClk(int, int) {
  if (this->selected != -1) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->selected, 0, 0);
  }
}

// OFFSET: 0x00892EA0
// FUNCTION: fn_11497
void UIListBoxEx::OnWheel(int value) {
  if (this->verticalOverflow != 0) {
    if (value < 0) {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, 3, 0, 0, 0);
      return;
    }

    this->SendMsg(this->verticalBar, UM_SCROLLVERT, -3, 0, 0, 0);
  }
}

// OFFSET: 0x0088B920
// FUNCTION: fn_11367
void UIListBoxEx::Paint() {
  if (this->transparent != 0) {
    this->ClearSurface(0xFFFF00FF);

    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface(RGB(this->backgroundRed, this->backgroundGreen, this->backgroundBlue));
  }

  const int first = this->topLine;
  const int visible = this->geometry.height / this->lineHeight - this->bottomMargin;
  const unsigned end = std::min(static_cast<unsigned>(visible + first), static_cast<unsigned>(this->lines.size()));

  for (int index = first; index < static_cast<int>(end); ++index) {
    if (index == this->selected) {
      this->FillRegion(0, (index - first) * this->lineHeight, this->geometry.width, this->lineHeight - 1, this->selectionColor);
    }

    const int x = 3 - this->horizontalOffset;
    const int y = (index - first) * this->lineHeight;
    std::uint32_t color = this->lines[index].color;
    this->DrawColoredText(
      x, y, this->lines[index].text.c_str(), static_cast<unsigned>(this->lines[index].text.size()), color, 0, 12, false
    );
  }
}

// OFFSET: 0x00898EB0
// FUNCTION: fn_11553
int UIListBoxEx::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  const int value = static_cast<int>(a);

  switch (message) {
  case UM_SETCURITEM:
    this->selected = value;

    if (this->selected < 0) {
      this->selected = 0;
    }

    if (static_cast<unsigned>(this->selected) > this->lines.size() - 1) {
      this->selected = static_cast<int>(this->lines.size()) - 1;
    }

    if (this->selected < this->topLine) {
      this->SendMsg(nullptr, UM_SCROLLVERT, -1, 0, 0, 0);
    }

    if (this->selected > this->topLine + this->geometry.height / this->lineHeight - 1) {
      this->SendMsg(nullptr, UM_SCROLLVERT, 1, 0, 0, 0);
    }

    break;

  case UM_UPPUSH:
    if (--this->selected < 0) {
      this->selected = 0;
    }

    if (this->selected < this->topLine) {
      this->SendMsg(nullptr, UM_SCROLLVERT, -1, 0, 0, 0);
    }

    break;

  case UM_DOWNPUSH:
    ++this->selected;

    if (static_cast<unsigned>(this->selected) > this->lines.size() - 1) {
      this->selected = static_cast<int>(this->lines.size()) - 1;
    }

    if (this->selected > this->topLine + this->geometry.height / this->lineHeight - 1) {
      this->SendMsg(nullptr, UM_SCROLLVERT, 1, 0, 0, 0);
    }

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

    if (this->Root()) {
      this->Root()->Invalidate();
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

    if (this->horizontalOffset > 16 * this->verticalOverflow - this->geometry.width + this->contentWidth) {
      this->horizontalOffset = 16 * this->verticalOverflow - this->geometry.width + this->contentWidth;
    }

    this->horizontalBar->position = this->horizontalOffset;
    this->horizontalBar->Invalidate();
    this->Invalidate();

    if (this->transparent != 0 && this->parent) {
      this->parent->Invalidate();
    }

    return (this->horizontalOffset - previous);
  }

  default:
    return UIWindow::SendMsg(sender, message, a, b, c, d);
  }

  this->Invalidate();
  this->Refresh();
  return 0;
}

// OFFSET: 0x00889E50
// FUNCTION: fn_11353
void UIComboBoxEx2::Paint() {
  this->ClearSurface(0xC59582u);
  auto& geometryRef = this->geometry;
  this->FillRegion(1, 1, (geometryRef.width - 2), (geometryRef.height - 2), 0xFCF4F0u);

  const int end = static_cast<int>(std::min(
    static_cast<unsigned>((this->topLine + (geometryRef.height / this->lineHeight - this->bottomMargin))), static_cast<unsigned>(this->lines.size())
  ));

  int visibleRow = 0;
  for (int row = this->topLine; row < end; ++row, ++visibleRow) {
    if (row == this->selected) {
      this->FillRegion(3, this->lineHeight * visibleRow + 1, geometryRef.width - 6, this->lineHeight - 2, 0xF8D5C4u);
    }
  }

  for (int row = this->topLine; row < end; ++row) {
    if (this->alignment == 0) {
      this->DrawTextAt(3 - this->horizontalOffset, this->lineHeight * (row - this->topLine) + 2, lines[row].text.c_str(), 0, 0, 12, lines[row].color, 0, 0);
    } else if (this->alignment == 1) {
      const int x = static_cast<int>(
        static_cast<float>(geometryRef.width) * 0.5f -
        static_cast<float>(this->TextWidth(lines[row].text.c_str(), 0, 0, 12, 0, 0)) * 0.5f
      );
      this->DrawTextAt(x, this->lineHeight * (row - this->topLine) + 2, lines[row].text.c_str(), 0, 0, 12, lines[static_cast<int>(row)].color, 0, 0);
    }
  }

  if (this->parent) {
    this->parent->Invalidate();
  }
}
