#include "UI/Lists/TableBox.h"
#include "UI/Lists/UIThumb.h"
#include "Resource/ResourceMgr.h"
#include "UI/Lists/UIVScrollBar.h"

#include <algorithm>
#include "Contents/Skin/SkinMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Lists/UIListBox.h"

// OFFSET: 0x0086C120
// FUNCTION: fn_11021
TableBox::TableBox() : UIWindow(0), unknown_007C(), borderColor(0xFFFFFF) {
}

// OFFSET: 0x0086EE30
// FUNCTION: fn_11084
UITableBox::UITableBox() : UIWindow(0) {
}

// OFFSET: 0x008A2790
// FUNCTION: fn_51545
void UITableBox::CreateCells(int columns, int rows) {
  const int cellWidth = this->geometry.width / columns;
  const int cellHeight = this->geometry.height / rows;
  for (int row = 0; row < rows; ++row) {
    for (int column = 0; column < columns; ++column) {
      TableBox* cell = new TableBox();
      cell->SetSize(cellWidth, cellHeight);
      cell->Move(column * cellWidth, row * cellHeight);
      this->AddChild(cell);
    }
  }
  this->Invalidate();
}

// OFFSET: 0x009F2B70
// FUNCTION: fn_14726
void CUIVScrollBar::SetTotal(int value) {
  this->total = std::max(1, value);
  this->visible = std::min(this->visible, this->total);
  this->maximum = this->total - this->visible;
  this->Invalidate();
}

// OFFSET: 0x009F2E80
// FUNCTION: fn_14732
void CUIVScrollBar::SetVisible(int value) {
  this->visible = std::min(value, this->total);
  this->maximum = this->total - this->visible;
  this->Invalidate();
}

// OFFSET: 0x009F2530
// FUNCTION: fn_14716
void CUIVScrollBar::SetPosition(int value) {
  const int clamped = std::clamp(value, 0, this->maximum);
  if (!this->dragging) {
    this->position = clamped;
  }
  this->Show(this->total > this->visible);
  this->UpdateThumb();
  if (this->onChange) {
    this->onChange(this->position);
  }
  this->Invalidate();
}

// OFFSET: 0x009F28F0
// FUNCTION: fn_14721
void CUIVScrollBar::SetButtonImages(const std::string& up, const std::string& down) {
  CBitmapRes* image = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(up));
  if (image) {
    this->upButton->Resize(image->image.width, image->image.height);
    this->upButton->Move(0, 0);
    this->upButton->SetImages(up, up, up, up);
    this->upButton->Show(WINDOW_VISIBLE);
  }

  image = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(down));
  if (image) {
    this->downButton->Resize(image->image.width, image->image.height);
    this->downButton->Move(0, this->geometry.height - image->image.height);
    this->downButton->SetImages(down, down, down, down);
    this->downButton->Show(WINDOW_VISIBLE);
  }

  this->Invalidate();
}

// OFFSET: 0x009F2BE0
// FUNCTION: fn_14728
void CUIVScrollBar::SetThumbImages(const std::string& top, const std::string& middle, const std::string& bottom) {
  this->trackLength = this->geometry.height - this->downButton->geometry.height - this->upButton->geometry.height;
  const int length = static_cast<int>((static_cast<float>(this->visible) / static_cast<float>(this->total)) * static_cast<float>(this->trackLength));
  this->thumb->Resize(this->geometry.width, length > 1 ? length : 1);
  this->thumb->Move(0, this->upButton->geometry.height);
  this->thumb->Show(WINDOW_VISIBLE);

  CUIThumb* bar = this->thumb;
  bar->resizable = 1;
  bar->topName = top;
  bar->middleName = middle;
  bar->bottomName = bottom;
  bar->LoadSkin(0);
  bar->Invalidate();
  this->Invalidate();
}

// OFFSET: 0x009F2D00
// FUNCTION: fn_14729
void CUIVScrollBar::SetThumbImage(const std::string& name) {
  this->trackLength = this->geometry.height - this->downButton->geometry.height - this->upButton->geometry.height;

  CBitmapRes* image = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(name));
  if (image) {
    this->thumb->Resize(image->image.width, image->image.height);
    this->thumb->Move(0, this->upButton->geometry.height);
    this->thumb->Show(WINDOW_VISIBLE);

    CUIThumb* bar = this->thumb;
    bar->resizable = 0;
    bar->middleName = name;
    bar->LoadSkin(0);
    bar->Invalidate();
  }

  this->Invalidate();
}

// OFFSET: 0x009F2E40
// FUNCTION: fn_14731
void CUIVScrollBar::SetBackground(const std::string& name) {
  this->backgroundName = name;
  this->LoadSkin(0);
  this->Invalidate();
}

// OFFSET: 0x009F1D40
// FUNCTION: fn_14703
void CUIVScrollBar::PageUp() {
  this->SetPosition(this->position - this->step);
}

// OFFSET: 0x009F1D60
// FUNCTION: fn_14704
void CUIVScrollBar::PageDown() {
  this->SetPosition(this->position + this->step);
}

// OFFSET: 0x0086D940
// FUNCTION: fn_11055
UIListBox::UIListBox() : UIWindow(0) {
  this->textColor = 0;
  this->textInset = 3;
  this->selected = 0;
  this->topLine = 0;
  this->horizontalOffset = 0;
  this->contentWidth = 0;
  this->verticalBar = nullptr;
  this->horizontalBar = nullptr;
  this->verticalOverflow = 0;
  this->bottomMargin = 0;
  this->transparent = 0;
  this->lineHeight = 16;
  this->backgroundRed = 255;
  this->backgroundGreen = 255;
  this->backgroundBlue = 255;
  const SkinPaletteCell cell = {3, 2};
  this->selectionColor = g_skinInfo.PaletteColor(cell, g_skinInfo.Selected());
  this->selectable = 1;
  this->centerVertically = 0;
}

// OFFSET: 0x008805F0
// FUNCTION: fn_11277
int UIListBox::LineAt(int x, int y) const {
  if (x < 0 || y < 0 || x >= this->geometry.width || y >= this->geometry.height || this->selectable == 0) {
    return -1;
  }

  const int index = (this->topLine + y / this->lineHeight);
  return index >= 0 && static_cast<unsigned>(index) < this->lines.size() ? index : -1;
}

// OFFSET: 0x009F2A90
// FUNCTION: fn_14724
void CUIThumb::SetImages(const std::string& top, const std::string& middle, const std::string& bottom) {
  this->resizable = 1;
  this->topName = top;
  this->middleName = middle;
  this->bottomName = bottom;
  this->LoadSkin(0);
  this->Invalidate();
}

// OFFSET: 0x009F2B20
// FUNCTION: fn_14725
void CUIThumb::SetImage(const std::string& name) {
  this->resizable = 0;
  this->middleName = name;
  this->LoadSkin(0);
  this->Invalidate();
}

