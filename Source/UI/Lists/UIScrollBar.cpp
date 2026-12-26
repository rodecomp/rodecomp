#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Network/TextEncoding.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/FontCache.h"
#include "UI/Text/ColoredText.h"
#include "Client/Mode/ModeMgr.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/UIScrollBarVariants.h"
#include "UI/Lists/ScrollBarState.h"
#include "Contents/Items/ItemDescription.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Window/UIBasicCtrl.h"
#include "Utility/Text/FormatString.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UIImgMenu.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxEx.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Lists/UIListBoxEx.h"
#include "UI/Lists/UIListBoxID.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Lists/UITreeView.h"
#include "UI/Buttons/UITVTextButton.h"
#include "UI/Buttons/UITVBitmapButton.h"
#include "UI/Buttons/UISlotBmpButton.h"
#include "UI/Window/InputFocus.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "UI/Text/UITextViewer.h"
#include "Render/Text/TextContext.h"
#include "UI/Buttons/UIBitmapButton2.h"
#include "UI/Buttons/UINaviLinkButton.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/TipOfTheDay.h"
#include "Contents/Tables/MessageTable.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include "UI/Gauges/UIPcGage.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Skills/SkillInfo.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Input/InputCharset.h"
#include "Client/Input/Language.h"
#include "Contents/Map/MapSkyMgr.h"
#include <cstdlib>
#include <windows.h>
#include <timeapi.h>
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "Resource/MSGSTRINGID.h"

namespace {
  constexpr int scrollArrowCount = 2;
  constexpr int enabledMinimumThumbLength = 8;
}

// OFFSET: 0x0086DDA0
// FUNCTION: fn_11059
UIListBoxTitle::UIListBoxTitle() {
  this->lineHeight = 15;
  this->titleColor = 0x92C0FA;
}

// OFFSET: 0x0086DF60
// FUNCTION: fn_11062
UINaviLinkButton::UINaviLinkButton() : UITextButton() {
}

// OFFSET: 0x0086E550
// FUNCTION: fn_11073
UIScrollBar::UIScrollBar() : UIWindow(0), arrowLength(13) {
  this->maximum = 0;
  position = 0;
  this->vertical = SCROLLBAR_VERTICAL;
  this->state = SCROLLBAR_STATE_NORMAL;
  this->pressX = 0;
  this->pressY = 0;
  this->dragAmount = 0;
  this->total = 0;
  this->visible = 0;
  this->thickness = 13;
  this->minimumThumb = 1;
  this->horizontalStep = 1;
  this->verticalStep = 1;
}

// OFFSET: 0x00871830
// FUNCTION: fn_11108
UIScrollBar::~UIScrollBar() = default;

// OFFSET: 0x00871960
// FUNCTION: fn_48573
UIShowAndEditTimeCtrl::~UIShowAndEditTimeCtrl() = default;

// OFFSET: 0x008719B0
// FUNCTION: fn_48618
UISlotBmpButton::~UISlotBmpButton() = default;

// OFFSET: 0x0086E4D0
// FUNCTION: fn_11072
UIScrollBar4::UIScrollBar4() : UIScrollBar() {
  this->thickness = 6;
  this->arrowLength = 0;
  this->m_thumbLength = 12;
}

// OFFSET: 0x0086E630
// FUNCTION: fn_11074
UIScrollBar_Custom::UIScrollBar_Custom()
    : UIScrollBar(), m_trackTop(nullptr), m_trackMiddle(nullptr), m_trackBottom(nullptr), m_arrowUp(nullptr), m_arrowDown(nullptr),
      m_thumbTop(nullptr), m_thumbMiddle(nullptr), m_thumbBottom(nullptr) {
}

// OFFSET: 0x00871880
// FUNCTION: fn_51253
UIScrollBar_Custom::~UIScrollBar_Custom() = default;

// OFFSET: 0x0086F240
// FUNCTION: fn_11088
UIZeroQuestScrollBar::UIZeroQuestScrollBar() : UIScrollBar() {
  this->arrowLength = 12;
  this->thickness = 9;
}

// OFFSET: 0x00871F70
// FUNCTION: fn_51256
UIZeroQuestScrollBar::~UIZeroQuestScrollBar() = default;

// OFFSET: 0x00897830
// FUNCTION: fn_11535
void UIScrollBar::Resize(int width, int height) {
  this->Invalidate();

  switch (this->vertical) {
  case SCROLLBAR_HORIZONTAL:
    height = this->thickness;
    UIWindow::Resize(width, height);
    this->OnSize(width, height);
    break;
  case SCROLLBAR_VERTICAL:
    width = this->thickness;
    break;
  }

  UIWindow::Resize(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x00882430
// FUNCTION: fn_11303
bool UIScrollBar::IsTransmitMouseInput() {
  if (this->maximum == 0 && this->parent) {
    return this->parent->IsTransmitMouseInput();
  }
  return false;
}

// OFFSET: 0x00880C50
// FUNCTION: fn_11287
int UIScrollBar4::ThumbLength() {
  return this->m_thumbLength;
}

// OFFSET: 0x00880C60
// FUNCTION: fn_11288
int UIScrollBar::ThumbLength() {
  int length = this->geometry.height;
  switch (this->vertical) {
  case SCROLLBAR_HORIZONTAL:
    length = this->geometry.width;
    break;
  case SCROLLBAR_VERTICAL:
    length = this->geometry.height;
    break;
  }
  length -= scrollArrowCount * this->arrowLength;

  if (this->total != 0) {
    length = (length * this->visible) / this->total;
  }

  if (this->minimumThumb != 0 && length < enabledMinimumThumbLength) {
    length = enabledMinimumThumbLength;
  }

  return std::max(2, length);
}

// OFFSET: 0x00880AA0
// FUNCTION: fn_11281
int UIScrollBar::Position() {
  return this->position;
}

// OFFSET: 0x00880AE0
// FUNCTION: fn_11282
int UIScrollBar::Travel() {
  int length = this->geometry.height;
  switch (this->vertical) {
  case SCROLLBAR_HORIZONTAL:
    length = this->geometry.width;
    break;
  case SCROLLBAR_VERTICAL:
    length = this->geometry.height;
    break;
  }
  return length - scrollArrowCount * this->arrowLength - this->ThumbLength();
}

// OFFSET: 0x00880C00
// FUNCTION: fn_11286
int UIScrollBar::ThumbOffset() {
  return (this->Travel() * this->position) / this->maximum;
}

// OFFSET: 0x008806E0
// FUNCTION: fn_11278
int UIScrollBar::Part(int x, int y) {
  if (this->maximum == 0) {
    return SB_NULL;
  }
  if (x < 0) {
    return SB_NULL;
  }
  if (x >= this->geometry.width) {
    return SB_NULL;
  }
  if (y < 0) {
    return SB_NULL;
  }
  if (y >= this->geometry.height) {
    return SB_NULL;
  }

  switch (this->vertical) {
  case SCROLLBAR_HORIZONTAL:
    if (x < this->arrowLength) {
      return SB_UPBTN;
    }
    if (x < this->arrowLength + this->ThumbOffset()) {
      return SB_UPPAGE;
    }
    if (x < this->arrowLength + this->ThumbLength() + this->ThumbOffset()) {
      return SB_THUMB;
    }
    if (x < this->geometry.width - this->arrowLength) {
      return SB_DNPAGE;
    }
    return SB_DNBTN;
  case SCROLLBAR_VERTICAL:
    if (y < this->arrowLength) {
      return SB_UPBTN;
    }
    if (y < this->arrowLength + this->ThumbOffset()) {
      return SB_UPPAGE;
    }
    if (y < this->arrowLength + this->ThumbLength() + this->ThumbOffset()) {
      return SB_THUMB;
    }
    if (y < this->geometry.height - this->arrowLength) {
      return SB_DNPAGE;
    }
    return SB_DNBTN;
  }

  return SB_NULL;
}

// OFFSET: 0x00890720
// FUNCTION: fn_11425
void UIScrollBar::OnLBtnDown(int x, int y) {
  if (this->maximum == 0) {
    this->parent->OnLBtnDown((x + this->geometry.x), (y + this->geometry.y));
    return;
  }

  const int previous = this->state;
  const int part = this->Part(x, y);
  this->pressY = y;
  this->pressX = x;
  this->dragAmount = 0;

  switch (this->vertical) {
  case SCROLLBAR_HORIZONTAL:
    switch (part) {
    case SB_UPBTN:
      this->parent->SendMsg(this, UM_SCROLLHORZ, -this->horizontalStep, 0, 0, 0);
      break;
    case SB_UPPAGE:
      this->parent->SendMsg(this, UM_SCROLLHORZPAGEUP, 0, 0, 0, 0);
      break;
    case SB_THUMB:
      g_windowMgr.SetCapture(this);
      this->state = SCROLLBAR_STATE_THUMB_PRESSED;
      break;
    case SB_DNPAGE:
      this->parent->SendMsg(this, UM_SCROLLHORZPAGEDOWN, 0, 0, 0, 0);
      break;
    case SB_DNBTN:
      this->parent->SendMsg(this, UM_SCROLLHORZ, this->horizontalStep, 0, 0, 0);
      break;
    }
    break;
  case SCROLLBAR_VERTICAL:
    switch (part) {
    case SB_UPBTN:
      this->parent->SendMsg(this, UM_SCROLLVERT, -this->verticalStep, 0, 0, 0);
      break;
    case SB_UPPAGE:
      this->parent->SendMsg(this, UM_SCROLLVERTPAGEUP, 0, 0, 0, 0);
      break;
    case SB_THUMB:
      g_windowMgr.SetCapture(this);
      this->state = SCROLLBAR_STATE_THUMB_PRESSED;
      break;
    case SB_DNPAGE:
      this->parent->SendMsg(this, UM_SCROLLVERTPAGEDOWN, 0, 0, 0, 0);
      break;
    case SB_DNBTN:
      this->parent->SendMsg(this, UM_SCROLLVERT, this->verticalStep, 0, 0, 0);
      break;
    }
    break;
  }

  if (previous != this->state) {
    this->Invalidate();
  }
}

// OFFSET: 0x00890260
// FUNCTION: fn_11407
void UIScrollBar::OnLBtnDblClk(int x, int y) {
  this->OnLBtnDown(x, y);

  if (this->maximum == 0) {
    this->parent->OnLBtnDblClk((x + this->geometry.x), (y + this->geometry.y));
  }
}

// OFFSET: 0x008921D0
// FUNCTION: fn_11468
void UIScrollBar::OnMouseMove(int x, int y) {
  if (this->maximum == 0) {
    this->parent->OnMouseMove((x + this->geometry.x), (y + this->geometry.y));
    return;
  }

  if (this->Travel() == 0) {
    return;
  }

  const int previous = this->state;

  switch (this->Part(x, y)) {
  case SB_UPBTN:
    this->state = SCROLLBAR_STATE_UP_HOVER;
    break;
  case SB_THUMB:
    this->state = SCROLLBAR_STATE_THUMB_HOVER;
    break;
  case SB_NULL:
  case SB_UPPAGE:
  case SB_DNPAGE:
    this->state = SCROLLBAR_STATE_NORMAL;
    break;
  case SB_DNBTN:
    this->state = SCROLLBAR_STATE_DOWN_HOVER;
    break;
  default:
    break;
  }

  if (previous != this->state) {
    this->Invalidate();
  }

  if (g_windowMgr.Capture() == this && this->parent) {
    switch (this->vertical) {
    case SCROLLBAR_HORIZONTAL: {
      const int delta = (x - this->pressX) * (this->maximum + 1) / this->Travel() - this->dragAmount;

      if (delta != 0) {
        this->dragAmount += this->parent->SendMsg(this, UM_SCROLLHORZ, delta, 0, 0, 0);
      }
      break;
    }
    case SCROLLBAR_VERTICAL: {
      const int delta = (y - this->pressY) * (this->maximum + 1) / this->Travel() - this->dragAmount;

      if (delta != 0) {
        this->dragAmount += this->parent->SendMsg(this, UM_SCROLLVERT, delta, 0, 0, 0);
      }
      break;
    }
    }
  }
}

// OFFSET: 0x00892570
// FUNCTION: fn_11474
void UIScrollBar::ResetCursor(int x, int y) {
  if (this->maximum == 0) {
    UIWindow::ResetCursor(x, y);
  } else {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
  }
}

// OFFSET: 0x00890E90
// FUNCTION: fn_11440
void UIScrollBar::OnLBtnUp(int x, int y) {
  if (this->maximum == 0) {
    this->parent->OnLBtnUp(this->geometry.x + x, this->geometry.y + y);
  } else if (g_windowMgr.Capture() == this) {
    g_windowMgr.ReleaseCapture();
  }
}

// OFFSET: 0x00892C70
// FUNCTION: fn_11491
void UIScrollBar::OnRBtnUp(int x, int y) {
  if (this->maximum == 0) {
    this->parent->OnRBtnUp((x + this->geometry.x), (y + this->geometry.y));
  }
}

// OFFSET: 0x00892F20
// FUNCTION: fn_11499
void UIScrollBar::OnWheel(int value) {
  this->parent->OnWheel(value);
}

// OFFSET: 0x0088E310
// FUNCTION: fn_11381
void UIScrollBar::Paint() {
  this->ClearSurface(0xFFFF00FFu);

  if (this->maximum == 0) {
    return;
  }

  switch (this->vertical) {
  case SCROLLBAR_HORIZONTAL: {
    if (this->state == SCROLLBAR_STATE_UP_HOVER) {
      this->DrawBitmap(1, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1left.bmp"))), false);
    } else if (this->state == SCROLLBAR_STATE_UP_PRESSED) {
      this->DrawBitmap(1, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1left.bmp"))), false);
    } else {
      this->DrawBitmap(1, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1left.bmp"))), false);
    }
    {
      CBitmapRes* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1mid.bmp")));
      const int count = (this->geometry.width - this->arrowLength - 14) / 13 + ((this->geometry.width - this->arrowLength - 14) % 13 != 0);
      for (int index = 0; index < count; ++index) {
        this->DrawBitmap(this->arrowLength + index * 13, 0, middle, false);
      }
      this->DrawBitmap(this->geometry.width - this->arrowLength - 13, 0, middle, false);
    }
    this->FillRegion(this->geometry.width - this->arrowLength, 0, 13, this->geometry.height, 0xFFFF00FFu);
    if (this->state == SCROLLBAR_STATE_DOWN_HOVER) {
      this->DrawBitmap(
        this->geometry.width - this->arrowLength - 1, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1right.bmp"))),
        true
      );
    } else if (this->state == SCROLLBAR_STATE_DOWN_PRESSED) {
      this->DrawBitmap(
        this->geometry.width - this->arrowLength - 1, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1right.bmp"))),
        true
      );
    } else {
      this->DrawBitmap(
        this->geometry.width - this->arrowLength - 1, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1right.bmp"))),
        true
      );
    }
    {
      const int thumb = this->arrowLength + this->ThumbOffset();
      this->DrawBitmap(thumb, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1bar_left.bmp"))), true);
      const int length = this->ThumbLength();
      for (int offset = thumb + 4; offset < thumb + length - 4; offset += 4) {
        this->DrawBitmap(offset, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1bar_mid.bmp"))), true);
      }
      this->DrawBitmap(thumb + length - 4, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll1bar_right.bmp"))), true);
    }
    break;
  }
  case SCROLLBAR_VERTICAL: {
    if (this->state == SCROLLBAR_STATE_UP_HOVER) {
      this->DrawBitmap(0, 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0up.bmp"))), false);
    } else if (this->state == SCROLLBAR_STATE_UP_PRESSED) {
      this->DrawBitmap(0, 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0up.bmp"))), false);
    } else {
      this->DrawBitmap(0, 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0up.bmp"))), false);
    }
    {
      CBitmapRes* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0mid.bmp")));
      const int count = (this->geometry.height - this->arrowLength - 14) / 13 + ((this->geometry.height - this->arrowLength - 14) % 13 != 0);
      for (int index = 0; index < count; ++index) {
        this->DrawBitmap(0, this->arrowLength + index * 13, middle, false);
      }
      this->DrawBitmap(0, this->geometry.height - this->arrowLength - 13, middle, false);
    }
    this->FillRegion(0, this->geometry.height - this->arrowLength, this->geometry.width, 13, 0xFFFF00FFu);
    if (this->state == SCROLLBAR_STATE_DOWN_HOVER) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength - 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0down.bmp"))),
        true
      );
    } else if (this->state == SCROLLBAR_STATE_DOWN_PRESSED) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength - 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0down.bmp"))),
        true
      );
    } else {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength - 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0down.bmp"))),
        true
      );
    }
    {
      const int thumb = this->arrowLength + this->ThumbOffset();
      this->DrawBitmap(0, thumb, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0bar_up.bmp"))), true);
      const int length = this->ThumbLength();
      for (int offset = thumb + 4; offset < thumb + length - 4; offset += 4) {
        this->DrawBitmap(0, offset, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0bar_mid.bmp"))), true);
      }
      this->DrawBitmap(0, thumb + length - 4, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\scroll0bar_down.bmp"))), true);
    }
    break;
  }
  }
}

// OFFSET: 0x0087B840
// FUNCTION: fn_51387
void UIImgMenu::Configure(int width, int height, int horizontal, int count, std::string name) {
  this->horizontal = horizontal;
  this->count = count;
  this->bitmapName = name + ".bmp";
  this->baseName = name;
  width += 3;
  height += 3;
  this->pressedItems = new bool[count];
  this->disabledItems = new bool[count];
  for (int i = 0; i < count; ++i) {
    this->pressedItems[i] = false;
    this->disabledItems[i] = false;
  }

  UIWindow::Resize(width, height);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x0087BAA0
// FUNCTION: fn_11250
void UIScrollBar::Configure(int x, int y, int vertical, int length) {
  this->vertical = vertical;

  int width;
  int height;
  switch (vertical) {
  case SCROLLBAR_HORIZONTAL:
    width = length;
    height = this->thickness;
    break;
  case SCROLLBAR_VERTICAL:
    width = this->thickness;
    height = length;
    break;
  }

  this->UIWindow::Resize(width, height);
  this->Move(x, y);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x00880800
// FUNCTION: fn_11279
int UIListBoxEx::FindLine(const std::string& text) {
  const auto it = std::find_if(this->lines.begin(), this->lines.end(), [text](const auto& entry) { return text == entry.second.text; });
  return it != this->lines.end() ? it->first : -1;
}

// OFFSET: 0x00880920
// FUNCTION: fn_11280
int UIImgMenu::ItemAt(int x, int y) {
  if (x < 1 || x >= this->geometry.width - 3 || y < 1 || y >= this->geometry.height - 3) {
    return -1;
  }

  int index;
  if (this->horizontal != 0) {
    this->itemWidth = (this->geometry.width - 3) / this->count;
    index = x / this->itemWidth;
  } else {
    this->itemHeight = (this->geometry.height - 3) / this->count;
    index = y / this->itemHeight;
  }
  return index > this->count - 1 ? this->count - 1 : index;
}

// OFFSET: 0x0086ECF0
// FUNCTION: fn_11083
UITabControl::UITabControl()
    : UIWindow(0), fontSize(12), flags() {
  this->activeTabIndex = -1;
  this->dragX = 0;
  this->dragY = 0;
}

// OFFSET: 0x00879300
// FUNCTION: fn_11215
void UITabControl::SelectTab(int index) {
  if (index < static_cast<int>(this->labels.size()) && this->activeTabIndex != index) {
    this->activeTabIndex = index;
  }

  this->edit->SetText("");
  this->edit->Move(-100, -100);

  if (this->parent) {
    this->parent->SendMsg(this, UM_TAB, this->activeTabIndex, 0, 0, 0);
    this->parent->Invalidate();
  }

  this->Invalidate();
}

// OFFSET: 0x0087A3C0
// FUNCTION: fn_11233
void UITabControl::RemoveTab(int index) {
  this->HideEdit();

  const int count = static_cast<int>(this->labels.size());

  for (int tab = 0; tab < count; ++tab) {
    if (tab == index) {
      this->colors.erase(this->colors.begin() + tab);
      this->labels.erase(this->labels.begin() + tab);
      this->widths.erase(this->widths.begin() + tab);
      this->flags.erase(this->flags.begin() + tab);
      this->activeTabIndex = 0;
      this->FitToTabs();
      return;
    }
  }
}

// OFFSET: 0x0087A520
// FUNCTION: fn_11234
void UITabControl::ClearTabs() {
  this->labels.clear();
  this->colors.clear();
  this->widths.clear();
  this->flags.clear();
  this->activeTabIndex = 0;
  this->fontSize = 12;
  this->FitToTabs();
}

// OFFSET: 0x0089C1B0
// FUNCTION: fn_11582
void UITabControl::SetFlag(int index, bool value) {
  if (index >= 0 && index < static_cast<int>(this->labels.size())) {
    this->flags[index] = value;
  }
}

// OFFSET: 0x0089C440
// FUNCTION: fn_11588
void UITabControl::AddTab(const char* label, const char* tooltip) {
  this->labels.push_back(std::string(label));
  this->tooltips.push_back("");

  if (this->parent) {
    const int tabWidth = this->parent->geometry.width / this->labels.size() - this->tabPadding;

    for (std::size_t index = 0; index < this->labels.size(); ++index) {
      if (this->TextWidth(this->labels[index].c_str(), 0, 0, this->fontSize, 0, 0) > tabWidth) {
        if (this->tooltips[index].empty() && index != this->labels.size() - 1) {
          this->tooltips[index] = this->labels[index];
        } else if (std::strlen(tooltip) != 0 && index == this->labels.size() - 1) {
          this->tooltips[index] = this->labels[index];
        }
      }

      const std::string fitted = this->FitTextToWidth(this->labels[index], tabWidth);
      this->labels[index] = "";
      this->labels[index] = fitted;
    }
  }

  this->activeTabIndex = 0;
  const std::uint32_t defaultColor = 0xFFFFFFFFu;
  this->colors.push_back(defaultColor);

  int width;
  if (this->layout == 0 || this->layout == 2) {
    width = this->VerticalTextHeight(label, 0, 0, this->fontSize, 0) + this->tabPadding;
  } else {
    width = this->TextWidth(label, 0, 0, this->fontSize, 0, 0) + this->tabPadding;
  }
  this->widths.push_back(width);

  if (std::strlen(tooltip) != 0) {
    this->tooltips[this->labels.size() - 1] = tooltip;
  }

  this->flags.push_back(false);
  this->RecalculateWidths();
}

// OFFSET: 0x00880B20
// FUNCTION: fn_11283
int UITabControl::TabCount() {
  return static_cast<int>(this->labels.size());
}

// OFFSET: 0x00880B40
// FUNCTION: fn_11284
int UITabControl::TabAt(int x, int y) {
  int offset;
  if (this->layout == 0 || this->layout == 2) {
    offset = y;
  } else {
    offset = x;
  }
  for (int index = 0; index < this->TabCount(); ++index) {
    offset -= this->widths[index];
    if (offset < 0) {
      return index;
    }
  }
  return -1;
}

// OFFSET: 0x00880BB0
// FUNCTION: fn_11285
const char* UIChatHisBox::HistoryText(unsigned int index) {
  if (index < this->history.size() && this->history[index].size() > 0) {
    return this->history[index].c_str();
  }
  return nullptr;
}

// OFFSET: 0x00882420
// FUNCTION: fn_11302
bool UIChatHisBox::IsTransmitMouseInput() {
  return true;
}

// OFFSET: 0x00879F10
// FUNCTION: fn_11222
void UIChatHisBox::Clear() {
  UIListBox::Clear();
  this->lineColors.erase(this->lineColors.begin(), this->lineColors.end());
  this->history.erase(this->history.begin(), this->history.end());
}

// OFFSET: 0x0087F430
// FUNCTION: fn_11271
void UIChatHisBox::PlaceNaviLinks(int line) {
  const int top = this->topLine;
  const unsigned int end = std::min(
    static_cast<unsigned int>(this->geometry.height / this->lineHeight - this->bottomMargin + top), this->lines.size()
  );

  for (auto it = this->naviLinks.begin(); it != this->naviLinks.end(); ++it) {
    std::vector<UINaviLinkButton*>& row = *it;
    for (unsigned int index = 0; index < row.size(); ++index) {
      UINaviLinkButton* button = row[index];
      if (button->geometry.id != ID_NAVI_LINK) {
        continue;
      }

      const int buttonLine = button->line;
      if (buttonLine < top || buttonLine > static_cast<int>(end - 1)) {
        button->Move(-100, -100);
      } else if (line == buttonLine) {
        button->Move(button->column + 1, (line - top) * this->lineHeight + 2);
      }
    }
  }
}

// OFFSET: 0x0087F520
// FUNCTION: fn_11272
void UIEditCtrl_Custom::DrawLabel(int x, int y, const char* text) {
  const std::uint32_t outline = this->secondColor;
  if (outline == 0xFFFFFFFF) {
    this->DrawTextAt(x, y, text, 0, 0, 12, this->textColor, this->labelBold, 0);
    return;
  }

  this->DrawOutlinedLabel(x, y, text, this->textColor, outline, 0, 0, 12, this->labelBold);
}

// OFFSET: 0x0089E4A0
// FUNCTION: fn_52176
void UIEditCtrl_Custom::DrawOutlinedLabel(
  int x, int y, const char* text, std::uint32_t color, std::uint32_t outline, int length, int family, int height, unsigned char bold
) {
  if (length > 0) {
    length = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  context.SetColor(color);
  context.Draw(x, y, text, length);
  context.SetColor(outline);
  context.Draw(x - 1, y, text, length);
}

// OFFSET: 0x0087E1F0
// FUNCTION: fn_11265
void UIEditCtrl_Custom::PaintText() {
  int x = this->labelOffsetX + 3;
  const int y = this->labelOffsetY + this->textY;
  std::string display;

  if (g_windowMgr.GetHoverWindow() == this) {
    this->Synchronize();
    int begin;
    int end;
    if (this->mask != 0) {
      display.assign(this->text.size(), static_cast<char>(this->mask));
      begin = std::min(this->anchor, this->cursor);
      end = std::max(this->anchor, this->cursor);
    } else {
      const char* prefix = g_serverLanguage->Prefix(false);
      display = prefix + this->text;
      begin = std::min(this->anchor, this->cursor) + static_cast<int>(std::strlen(prefix));
      end = std::max(this->anchor, this->cursor) + static_cast<int>(g_serverLanguage->candidate.size()) + static_cast<int>(std::strlen(prefix));
    }

    if (this->labelAlignment == 1) {
      x = this->geometry.width - x - this->TextWidth(display.c_str(), 0, 0, 12, this->labelBold, 0);
    } else if (this->labelAlignment == 2) {
      const float center = this->geometry.width * g_depthAverageHalf;
      x = static_cast<int>(center - this->TextWidth(display.c_str(), 0, 0, 12, this->labelBold, 0) * g_depthAverageHalf);
    }
    const int left = begin ? this->TextWidth(display.c_str(), begin, 0, 12, 0, 0) : 0;
    const int right = end ? this->TextWidth(display.c_str(), end, 0, 12, 0, 0) : 0;

    if (std::abs(g_serverLanguage->cursor - g_serverLanguage->anchor) != 0) {
      this->DrawSelection(x + left, right - left);
      this->DrawLabel(x, y, display.c_str());
    } else if (g_serverLanguage->candidate.size() != 0) {
      this->MoveCandidateWindow(left);
      this->MoveReadingWindow(right);
      if (0 == timeGetTime() / 500 % 2) {
        this->DrawSelection(x + left, std::max(right - left, 2));
      }
      this->DrawLabel(x, y, display.c_str());
    } else {
      this->DrawLabel(x, y, display.c_str());
      if (IsInputSuggestionAllowed() == true && 0 == timeGetTime() / 500 % 2) {
        this->DrawTextAt(x + left - 2, y, "|", 0, 0, 12, this->textColor, 0, 0);
      }
    }
  } else {
    if (this->mask != 0) {
      display.assign(this->text.size(), static_cast<char>(this->mask));
    } else {
      display = this->text;
    }

    if (this->labelAlignment == 1) {
      x = this->geometry.width - x - this->TextWidth(display.c_str(), 0, 0, 12, this->labelBold, 0);
    } else if (this->labelAlignment == 2) {
      const float center = this->geometry.width * g_depthAverageHalf;
      x = static_cast<int>(center - this->TextWidth(display.c_str(), 0, 0, 12, this->labelBold, 0) * g_depthAverageHalf);
    }
    this->DrawLabel(x, y, display.c_str());
  }

  if (this->invalidatesParent != 0 && this->parent) {
    this->parent->Invalidate();
  }
}

// OFFSET: 0x0087E730
// FUNCTION: fn_11266
void UIBasicItemCtrl::DrawItemIcon(int x, int y, int, bool compact) {
  const int id = std::atoi(this->m_item.itemId.c_str());
  if (id <= 0) {
    return;
  }

  char path[128];
  g_session.IconPath(FormatOwnedString("%d", id).c_str(), path, this->m_item.identified);
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
  if (bitmap) {
    this->DrawBitmap(x, y, bitmap, true);
  }

  if (this->m_item.itemIndex > 0 && this->m_item.quantity != 0) {
    const std::string count = FormatOwnedString("%d", this->m_item.quantity);
    if (compact) {
      this->DrawTextAt(x + 16, y + 20, count.c_str(), 0, 0, 11, 0, 0, 0);
    } else {
      const char* text = count.c_str();
      const int textY = y + 15;
      const int offset = this->m_item.quantity < 1000 ? 14 : 0;
      const int textX = x + offset;
      this->DrawTextAt(textX + 1, textY, text, 0, 0, 11, 0xFFFFFF, 0, 0);
      this->DrawTextAt(textX - 1, textY, count.c_str(), 0, 0, 11, 0xFFFFFF, 0, 0);
      this->DrawTextAt(textX, y + 16, count.c_str(), 0, 0, 11, 0xFFFFFF, 0, 0);
      this->DrawTextAt(textX, y + 14, count.c_str(), 0, 0, 11, 0xFFFFFF, 0, 0);
      this->DrawTextAt(textX, textY, count.c_str(), 0, 0, 11, 0, 0, 0);
    }
  }
}

// OFFSET: 0x008900D0
// FUNCTION: fn_11399
void UIChatHisBox::OnLBtnDblClk(int, int) {
  if (this->selected == -1) {
    return;
  }

  const unsigned int index = static_cast<unsigned int>(this->selected);
  if (this->HistoryText(index) != nullptr) {
    this->parent->SendMsg(this, UM_COMMAND, ID_NAME, reinterpret_cast<std::intptr_t>(this->HistoryText(index)), 0, 0);
  }
}

// OFFSET: 0x00890430
// FUNCTION: fn_11412
void UIChatHisBox::OnLBtnDown(int x, int y) {
  this->selected = this->LineAt(x, y);
}

// OFFSET: 0x00890AB0
// FUNCTION: fn_11432
void UIChatHisBox::OnLBtnUp(int, int) {
}

// OFFSET: 0x008973E0
// FUNCTION: fn_11527
void UIChatHisBox::Resize(int width, int height) {
  UIListBox::Resize(width, height);
  if (this->verticalOverflow) {
    const int visibleLines = this->geometry.height / this->lineHeight;
    this->topLine = static_cast<int>(this->lines.size()) - visibleLines + this->bottomMargin;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Move(width - 13, 0);
    this->verticalBar->Invalidate();
  } else {
    this->topLine = 0;
    this->verticalBar->position = 0;
    this->verticalBar->Move(width - 13, 0);
  }
}

// OFFSET: 0x00897C10
// FUNCTION: fn_11542
int UIChatHisBox::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  return UIListBox::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x0089C340
// FUNCTION: fn_11585
void UIChatHisBox::Show(int visible) {
  this->geometry.visible = visible;
  if (visible) {
    this->Invalidate();
  }
}

// OFFSET: 0x0089EA40
// FUNCTION: fn_52452
int UIChatHisBox::PlainTextLength(std::string text) {
  const std::string plain = this->RemoveTextColors(text.c_str());
  return plain.size();
}

// OFFSET: 0x0089EAD0
// FUNCTION: fn_11604
int UIChatHisBox::SaveChatLog(const char* path) {
  std::FILE* file = std::fopen(path, "w");
  if (!file) {
    return false;
  }

  const char newline = '\n';
  const int count = static_cast<int>(this->lines.size());

  for (int index = 0; index < count; ++index) {
    const std::string& line = this->lines[index];
    std::fwrite(line.data(), line.size(), 1, file);
    std::fwrite(&newline, 1, 1, file);
  }

  std::fclose(file);
  return true;
}

// OFFSET: 0x0089C210
// FUNCTION: fn_11583
void UIScrollBar::SetPosition(int value) {
  this->position = value;
}

// OFFSET: 0x0089C220
// FUNCTION: fn_11584
void UIScrollBar::SetRange(int maximum, int visible, int total) {
  this->maximum = maximum;
  this->visible = visible;
  this->total = total;
  this->Invalidate();

  if (this->position > this->maximum) {
    this->position = this->maximum;
  }
}

// OFFSET: 0x00895AC0
// FUNCTION: fn_11509
void UIComboBox::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  int overflow = static_cast<int>(this->lines.size()) - visible;

  if (overflow < 0) {
    overflow = 0;
  }

  this->verticalOverflow = overflow != 0;
  auto& verticalBarRef = this->verticalBar;
  auto* bar = verticalBarRef;

  if (overflow != 0) {
    bar->SetRange(this->bottomMargin + overflow, visible, static_cast<int>(this->lines.size()));

    if (this->selected < this->topLine) {
      this->topLine = this->selected;
    } else if (this->topLine + visible <= this->selected) {
      this->topLine = this->selected - visible + 1;
    }

    if (this->topLine < 0) {
      this->topLine = 0;
    }

    if (this->topLine > overflow) {
      this->topLine = overflow;
    }

    this->verticalBar->position = this->topLine;
  } else {
    bar->SetRange(0, visible, static_cast<int>(this->lines.size()));
  }

  this->verticalBar->Invalidate();
}

// OFFSET: 0x00895C30
// FUNCTION: fn_11510
void UIComboBoxEx::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  int overflow = static_cast<int>(this->lines.size()) - visible;

  if (overflow < 0) {
    overflow = 0;
  }

  this->verticalOverflow = overflow != 0;
  auto& verticalBarRef = this->verticalBar;
  auto* bar = verticalBarRef;

  if (overflow != 0) {
    bar->SetRange((this->bottomMargin + overflow), visible, static_cast<int>(this->lines.size()));

    if (this->selected < this->topLine) {
      this->topLine = this->selected;
    } else if ((this->topLine + visible) <= this->selected) {
      this->topLine = ((this->selected - visible) + 1);
    }

    if (this->topLine < 0) {
      this->topLine = 0;
    }

    if (this->topLine > overflow) {
      this->topLine = overflow;
    }

    this->verticalBar->position = this->topLine;
  } else {
    bar->SetRange(0, visible, static_cast<int>(this->lines.size()));
  }

  this->verticalBar->Invalidate();

  if (this->Root()) {
    this->Root()->Invalidate();
  }
}

// OFFSET: 0x00895D80
// FUNCTION: fn_11511
void UIComboBoxID::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  int overflow = static_cast<int>(this->lines.size()) - visible;

  if (overflow < 0) {
    overflow = 0;
  }

  this->verticalOverflow = overflow != 0;
  auto& verticalBarRef = this->verticalBar;
  auto* bar = verticalBarRef;

  if (overflow != 0) {
    bar->SetRange((this->bottomMargin + overflow), visible, static_cast<int>(this->lines.size()));

    if (this->selected < this->topLine) {
      this->topLine = this->selected;
    } else if ((this->topLine + visible) <= this->selected) {
      this->topLine = ((this->selected - visible) + 1);
    }

    if (this->topLine < 0) {
      this->topLine = 0;
    }

    if (this->topLine > overflow) {
      this->topLine = overflow;
    }

    this->verticalBar->position = this->topLine;
  } else {
    bar->SetRange(0, visible, static_cast<int>(this->lines.size()));
  }

  this->verticalBar->Invalidate();

  if (this->Root()) {
    this->Root()->Invalidate();
  }
}

// OFFSET: 0x00895ED0
// FUNCTION: fn_11512
void UIListBox::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  int overflow = static_cast<int>(this->lines.size()) - visible;
  if (overflow < 0) {
    overflow = 0;
  }
  if (overflow != 0) {
    this->verticalOverflow = 1;
  } else {
    this->verticalOverflow = 0;
  }

  if (this->verticalOverflow != 0) {
    this->verticalBar->SetRange(this->bottomMargin + overflow, visible, static_cast<int>(this->lines.size()));
  } else {
    this->verticalBar->SetRange(0, visible, static_cast<int>(this->lines.size()));
  }

  this->verticalBar->Invalidate();
}

// OFFSET: 0x00895FC0
// FUNCTION: fn_11513
void UIListBoxEx::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  int overflow = static_cast<int>(this->lines.size()) - visible;
  if (overflow < 0) {
    overflow = 0;
  }
  if (overflow != 0) {
    this->verticalOverflow = 1;
  } else {
    this->verticalOverflow = 0;
  }

  if (this->verticalOverflow != 0) {
    this->verticalBar->SetRange(this->bottomMargin + overflow, visible, static_cast<int>(this->lines.size()));
  } else {
    this->verticalBar->SetRange(0, visible, static_cast<int>(this->lines.size()));
  }

  this->verticalBar->Invalidate();
}

// OFFSET: 0x00896060
// FUNCTION: fn_11514
void UIListBoxID::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  int overflow = static_cast<int>(this->lines.size()) - visible;
  if (overflow < 0) {
    overflow = 0;
  }
  if (overflow) {
    this->verticalOverflow = 1;
  } else {
    this->verticalOverflow = 0;
  }

  if (this->verticalOverflow) {
    this->verticalBar->SetRange(this->bottomMargin + overflow, visible, static_cast<int>(this->lines.size()));
  } else {
    this->verticalBar->SetRange(0, visible, static_cast<int>(this->lines.size()));
  }
  this->verticalBar->Invalidate();
}

// OFFSET: 0x00896100
// FUNCTION: fn_11515
void UITextViewEX::Refresh() {
  const int visible = this->geometry.height / this->lineHeight;
  int overflow = static_cast<int>(this->lineLinks.size()) - visible;
  if (overflow < 0) {
    overflow = 0;
  }
  if (overflow != 0) {
    this->verticalOverflow = 1;
  } else {
    this->verticalOverflow = 0;
  }

  if (this->verticalOverflow != 0) {
    this->verticalBar->SetRange(this->bottomMargin + overflow, visible, static_cast<int>(this->lineLinks.size()));
  } else {
    this->verticalBar->SetRange(0, visible, static_cast<int>(this->lineLinks.size()));
  }

  this->verticalBar->Invalidate();
}

// OFFSET: 0x008961F0
// FUNCTION: fn_11516
void UITreeView::UpdateScrollBar() {
  const int visible = this->geometry.height / this->itemHeight;
  const int count = this->itemCount;
  const int hidden = count - visible;
  const int overflow = hidden >= 0 ? hidden : 0;
  if (overflow != 0) {
    this->verticalOverflow = 1;
  } else {
    this->verticalOverflow = 0;
  }

  if (overflow != 0) {
    this->verticalBar->SetRange(overflow, visible, count);
    this->verticalBar->Invalidate();
    return;
  }

  this->verticalBar->SetRange(0, visible, count);
  this->scrollRow = 0;
  this->itemCount = 0;
  this->verticalBar->Invalidate();

}

// OFFSET: 0x0087DF00
// FUNCTION: fn_11261
void UIBasicItemCtrl::DragAndDrop(int, int, std::intptr_t dragState) {
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(dragState);
  if (!drag->skill && drag->identified == this->m_identified) {
    this->m_item = g_session.LookupClientItemByIdentity(drag->id);
    if ((this->m_itemType == 21 && g_session.IsConsumableItemType(this->m_item.itemType)) ||
        (this->m_itemType == 22 && g_session.IsEquipItemType(this->m_item.itemType)) ||
        (this->m_itemType == 23 && g_session.IsMiscItemType(this->m_item.itemType)) || this->m_item.itemType == this->m_itemType ||
        this->m_itemType == -1) {
      if ((this->m_itemMask == -1 || (this->m_item.location & this->m_itemMask) != 0) && this->m_item.itemIndex > 0) {
        if (this->Root()) {
          this->Root()->Invalidate();
          this->Root()->InvalidateChildren();
        } else {
          this->Invalidate();
        }
      }
    }
  }
  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x0087E080
// FUNCTION: fn_11262
void UIBasicSkillCtrl::DragAndDrop(int, int, std::intptr_t dragState) {
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(dragState);
  if (drag->skill) {
    std::string name = drag->skillName;
    CSkillInfo skill = g_session.LookupSkill(drag->id);
    if (skill.level && skill.available && skill.spCost) {
      this->m_skillId = static_cast<int>(drag->id);
      this->m_level = drag->skillLevel;
      if (this->Root()) {
        this->Root()->Invalidate();
        this->Root()->InvalidateChildren();
      } else {
        this->Invalidate();
      }
    }
  }
  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x0087E190
// FUNCTION: fn_11263
void UIBitmapButton2::DragAndDrop(int argument1, int argument2, std::intptr_t argument3) {
  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    UIWindow::DragAndDrop(argument1, argument2, argument3);
  } else if (this->parent) {
    this->parent->DragAndDrop(argument1, argument2, argument3);
  }
}

// OFFSET: 0x0087E1D0
// FUNCTION: fn_11264
void UITabControl::DragAndDrop(int x, int y, std::intptr_t dragState) {
  if (this->parent) {
    this->parent->DragAndDrop(x, y, dragState);
  }
}

enum TabBorderOpening : int {
    TAB_BORDER_OPEN_RIGHT = 0,
    TAB_BORDER_OPEN_BOTTOM = 1,
    TAB_BORDER_OPEN_LEFT = 2,
    TAB_BORDER_OPEN_TOP = 3,
};

// OFFSET: 0x0087F010
// FUNCTION: fn_11269
void UITabControl::DrawVerticalTab(int index) {
  const int width = this->widths[index];
  const int textHeight =
    this->VerticalTextHeight(this->labels[index].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->fontSize, 0);
  int y = 0;
  for (int previous = 0; previous < index; ++previous) {
    y += this->widths[previous] - 1;
  }

  const int textX = (this->geometry.width - 12) / 2;
  const int x = textX + 1;
  const int textY = (width - textHeight) / 2 + (width - textHeight) % 2 + y;
  if (this->activeTabIndex == index) {
    this->FillTab(index, 0, y, this->geometry.width, width, this->activeFillColor);
    this->DrawTabBorder(0, y, this->geometry.width, width, this->activeBorderColor);
    this->DrawVerticalText(textX, textY, this->labels[index].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->fontSize, this->activeTextColor, 0);
  } else {
    if (this->layout == TAB_BORDER_OPEN_RIGHT) {
      this->FillTab(index, 1, y, this->geometry.width, width, this->inactiveFillColor);
      this->DrawTabBorder(1, y, this->geometry.width, width, this->inactiveBorderColor);
      this->FillRegion(this->geometry.width - 1, y, 1, width, this->activeBorderColor);
    } else if (this->layout == TAB_BORDER_OPEN_LEFT) {
      this->FillTab(index, 0, y, this->geometry.width - 1, width, this->inactiveFillColor);
      this->DrawTabBorder(0, y, this->geometry.width - 1, width, this->inactiveBorderColor);
      this->FillRegion(0, y, 1, width, this->activeBorderColor);
    }
    this->DrawVerticalText(x, textY, this->labels[index].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->fontSize, this->inactiveTextColor, 0);
  }
}

// OFFSET: 0x0087F1D0
// FUNCTION: fn_11270
void UITabControl::DrawTabBorder(int x, int y, int width, int height, std::uint32_t color) {
  if (this->layout == TAB_BORDER_OPEN_BOTTOM) {
    this->FillRegion(x + 2, y, width - 4, 1, color);
    this->FillRegion(x + 1, y + 1, 1, 1, color);
    this->FillRegion(x, y + 2, 1, height - 2, color);
    this->FillRegion(width - 2 + x, y + 1, 1, 1, color);
    this->FillRegion(width - 1 + x, y + 2, 1, height - 2, color);
  } else if (this->layout == TAB_BORDER_OPEN_TOP) {
    this->FillRegion(x, y, 1, height - 2, color);
    this->FillRegion(x + 1, y + height - 2, 1, 1, color);
    this->FillRegion(width - 1 + x, y, 1, height - 2, color);
    this->FillRegion(x + 2, y + height - 1, width - 4, 1, color);
    this->FillRegion(width - 2 + x, y + height - 2, 1, 1, color);
  } else if (this->layout == TAB_BORDER_OPEN_RIGHT) {
    this->FillRegion(x + 2, y, width - 2, 1, color);
    this->FillRegion(x + 1, y + 1, 1, 1, color);
    this->FillRegion(x, y + 2, 1, height - 4, color);
    this->FillRegion(x + 1, height - 2 + y, 1, 1, color);
    this->FillRegion(x + 2, height - 1 + y, width - 2, 1, color);
  } else if (this->layout == TAB_BORDER_OPEN_LEFT) {
    this->FillRegion(x, y, width - 2, 1, color);
    this->FillRegion(x + width - 2, y + 1, 1, 1, color);
    this->FillRegion(x + width - 1, y + 2, 1, height - 4, color);
    this->FillRegion(x, height - 1 + y, width - 2, 1, color);
    this->FillRegion(x + width - 2, height - 2 + y, 1, 1, color);
  }
}

// OFFSET: 0x0087F610
// FUNCTION: fn_11273
void UITabControl::DrawHorizontalTab(int index) {
  const int width = this->widths[index];
  const int textWidth =
    this->TextWidth(this->labels[index].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->fontSize, 0, 0);
  int x = 0;
  for (int previous = 0; previous < index; ++previous) {
    x += this->widths[previous] - 1;
  }

  const int textX = (width - textWidth) / 2 + (width - textWidth) % 2 + x;
  const int textY = (this->geometry.height - 12) / 2;
  const int y = textY + 1;
  if (this->activeTabIndex == index) {
    this->FillTab(index, x, 0, width, this->geometry.height, this->activeFillColor);
    this->DrawTabBorder(x, 0, width, this->geometry.height, this->activeBorderColor);
    this->DrawTextAt(textX, textY, this->labels[index].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->fontSize, this->activeTextColor, 0, 0);
  } else {
    if (this->layout == TAB_BORDER_OPEN_BOTTOM) {
      this->FillTab(index, x, 1, width, this->geometry.height, this->inactiveFillColor);
      this->DrawTabBorder(x, 1, width, this->geometry.height, this->inactiveBorderColor);
      this->FillRegion(x, this->geometry.height - 1, width, 1, this->activeBorderColor);
    } else if (this->layout == TAB_BORDER_OPEN_TOP) {
      this->FillTab(index, x, 0, width, this->geometry.height - 1, this->inactiveFillColor);
      this->DrawTabBorder(x, 0, width, this->geometry.height - 1, this->inactiveBorderColor);
      this->FillRegion(x, 0, width, 1, this->activeBorderColor);
    }
    this->DrawTextAt(textX, y, this->labels[index].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->fontSize, this->inactiveTextColor, 0, 0);
  }
}

// OFFSET: 0x008810C0
// FUNCTION: fn_11295
void UITabControl::HideEdit() {
  this->edit->SetText("");
  this->edit->Move(-100, -100);

  if (g_windowMgr.GetHoverWindow() == this->edit) {
    g_windowMgr.NotifyHoverWindow();
  }
}

// OFFSET: 0x00899A30
// FUNCTION: fn_11559
int UITabControl::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message != UM_DEFPUSH) {
    return 0;
  }

  if (sender != this->edit || this->edit->geometry.x == -100) {
    if (this->parent) {
      this->parent->SendMsg(this, UM_DEFPUSH, 0, 0, 0, 0);
    }
    return 0;
  }

  if (argument1 != 1) {
    std::string text = this->edit->Text();
    if (text.size() <= 0) {
      return 0;
    }

    if ((this->tabPadding + this->TextWidth(text.c_str(), 0, 0, this->fontSize, 0, 0)) * this->TabCount() >= this->parent->geometry.width - 90) {
      g_windowMgr.Confirm(LookupMessage(MSI_FAILED_CHANGE_TABNAME), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    } else {
      this->labels[this->activeTabIndex] = text;
      const int previousWidth = this->geometry.width;
      this->RecalculateWidths();
      if (this->parent) {
        this->parent->SendMsg(
          this, UM_CHILD_CHANGED, reinterpret_cast<std::intptr_t>(text.c_str()), this->activeTabIndex, previousWidth > this->geometry.width ? previousWidth : 0,
          0
        );
      }
    }
  }

  this->HideEdit();
  this->Invalidate();
  return 0;
}

// OFFSET: 0x0087CD70
// FUNCTION: fn_11257
void UIChatHisBox::DropOldestLines() {
  unsigned int half = this->lines.size() / 2;
  for (unsigned int index = 0; index < half; ++index) {
    this->lines[index] = this->lines[index + half];
  }
  this->lines.resize(half);

  half = this->lineColors.size() / 2;
  for (int index = 0; index < static_cast<int>(half); ++index) {
    this->lineColors[index] = this->lineColors[index + half];
  }
  this->lineColors.resize(half);

  half = this->history.size() / 2;
  for (unsigned int index = 0; index < half; ++index) {
    this->history[index] = this->history[index + half];
  }
  this->history.resize(half);

  this->Refresh();
}

// OFFSET: 0x0087D080
// FUNCTION: fn_11259
void UIChatHisBox::ShiftNaviLinks() {
  const unsigned int half = this->lines.size() / 2;
  std::list<std::vector<UINaviLinkButton*>>::iterator row = this->naviLinks.begin();
  while (row != this->naviLinks.end()) {
    bool removed = false;
    for (unsigned int index = 0; index < row->size(); ++index) {
      UINaviLinkButton* button = (*row)[index];
      if (button->geometry.id == ID_NAVI_LINK) {
        button->line -= half;
        if (button->line < 0) {
          removed = true;
          this->RemoveChild((*row)[index], 1);
        }
      }
    }

    if (removed) {
      std::vector<UINaviLinkButton*> buttons;
      buttons.swap(*row);
      row = this->naviLinks.erase(row);
    } else {
      ++row;
    }
  }
}

// OFFSET: 0x0087CA70
// FUNCTION: fn_11255
__declspec(noinline) void UIChatHisBox::ClearNaviLinks() {
  for (auto row = this->itemTags.begin(); row != this->itemTags.end();) {
    for (unsigned int index = 0; index < row->size(); ++index) {
      this->RemoveChild((*row)[index], 1);
    }
    std::vector<UIItemTagButton*> buttons;
    buttons.swap(*row);
    row = this->itemTags.erase(row);
  }
  this->itemTags.clear();
}

// OFFSET: 0x00879E80
// FUNCTION: fn_11221
void UIChatHisBox::ResetContents() {
  this->historyTexts.clear();
  this->historyColors.clear();
  this->historyItemIds.clear();
  this->Clear();
  this->ClearNaviLinks();
  this->ShiftNaviLinks();
}

// OFFSET: 0x0087CC30
// FUNCTION: fn_11256
void UIChatHisBox::DropOldestRecords() {
  unsigned int half = this->historyTexts.size() / 2;
  for (unsigned int index = 0; index < half; ++index) {
    this->historyTexts[index] = this->historyTexts[index + half];
  }
  this->historyTexts.resize(half);

  half = this->historyColors.size() / 2;
  for (int index = 0; index < static_cast<int>(half); ++index) {
    this->historyColors[index] = this->historyColors[index + half];
  }
  this->historyColors.resize(half);

  half = this->historyItemIds.size() / 2;
  for (unsigned int index = 0; index < half; ++index) {
    this->historyItemIds[index] = this->historyItemIds[index + half];
  }
  this->historyItemIds.resize(half);

  this->RebuildHistory();
}

// OFFSET: 0x0087CEC0
// FUNCTION: fn_11258
void UIChatHisBox::ShiftItemTags() {
  const unsigned int half = this->lines.size() / 2;
  std::list<std::vector<UIItemTagButton*>>::iterator row = this->itemTags.begin();
  while (row != this->itemTags.end()) {
    bool removed = false;
    for (unsigned int index = 0; index < row->size(); ++index) {
      (*row)[index]->line -= half;
      if ((*row)[index]->line < 0) {
        removed = true;
        this->RemoveChild((*row)[index], 1);
      }
    }

    if (removed) {
      std::vector<UIItemTagButton*> buttons;
      buttons.swap(*row);
      row = this->itemTags.erase(row);
    } else {
      ++row;
    }
  }
}

// OFFSET: 0x0087E9B0
// FUNCTION: fn_11267
int UITreeView::LayoutNodes(std::list<UITreeNode*>& nodes, int x, int y) {
  int rowHeight = 0;
  const int first = this->scrollRow;
  const int last = this->geometry.height / this->itemHeight + first;
  const int gap = this->itemPadding - 2;
  if (static_cast<int>(nodes.size()) > 0) {
    for (std::list<UITreeNode*>::iterator it = nodes.begin(); it != nodes.end(); ++this->itemCount, ++it) {
      int labelX = x;
      if ((*it)->collapseButton) {
        labelX = (*it)->collapseButton->BitmapWidth() + gap + x;
      }

      int bottom = y;
      if (this->itemCount >= first && this->itemCount < last) {
        if ((*it)->icon > -1) {
          auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((*it)->icons[(*it)->icon].c_str())));
          bottom = bitmap->image.height + y;
          if (bottom < this->geometry.height) {
            this->DrawBitmap(labelX, y, bitmap, true);
            labelX += bitmap->image.width + gap;
          }
        }

        if (bottom < this->geometry.height) {
          UITVTextButton* label = (*it)->labelButton;
          label->drawBackground = 0;
          label->Invalidate();
          if (this->selectedNode && this->selectedNode == *it) {
            label = (*it)->labelButton;
            label->drawBackground = 1;
            label->Invalidate();
          }

          label = (*it)->labelButton;
          label->highlighted = 0;
          label->m_highlightColor = 0;
          label->Invalidate();
          if (this->mouseInside && this->dragNode && this->dropNode) {
            const auto highlightColor = this->highlightColor;
            if (highlightColor) {
              if (this->dropNode == *it) {
                label = (*it)->labelButton;
                label->highlighted = 1;
                label->m_highlightColor = highlightColor;
                label->Invalidate();
              }
              if ((*it)->parent && (*it)->parent->labelButton && (*it)->parent->labelButton->highlighted) {
                label = (*it)->labelButton;
                label->m_highlightColor = this->highlightColor;
                label->highlighted = 1;
                label->Invalidate();
              }
            }
          }

          int maxWidth = this->geometry.width - labelX - 2;
          if (this->verticalOverflow) {
            maxWidth -= this->verticalBar->geometry.width;
          }

          (*it)->labelButton->Move(labelX, y + 2);
          label = (*it)->labelButton;
          const int height = label->geometry.height;
          if (maxWidth != label->geometry.width && std::strcmp(label->label.c_str(), "") != 0) {
            label->displayText = label->label;
            if (label->geometry.width > maxWidth) {
              const char* fitted = label->ClipTextToWidth(label->label.c_str(), maxWidth - 2, label->m_fontFamily, label->m_fontHeight, label->m_outlined);
              label->displayText = fitted;
              int width = label->m_border ? maxWidth + 2 : maxWidth;
              label->UIWindow::Resize(width, height);
            } else {
              int width = label->TextWidth(label->label.c_str(), 0, label->m_fontFamily, label->m_fontHeight, label->m_outlined, 0) + 2;
              if (label->m_border) {
                width += 2;
              }
              label->UIWindow::Resize(width, height);
            }
          }

          if (this->editNode == *it) {
            (*it)->labelButton->Move(-100, -100);
            this->edit->Resize((*it)->labelButton->geometry.width, (*it)->labelButton->geometry.height);
            this->edit->Move(labelX, y + 2);
          }

          rowHeight = (*it)->labelButton->geometry.height + this->itemPadding;
          this->itemHeight = std::max(this->itemHeight, rowHeight);
        }
      }

      if (bottom < this->geometry.height) {
        if ((*it)->expanded == 0) {
          if (this->itemCount >= first && this->itemCount < last) {
            if ((*it)->expandButton) {
              (*it)->expandButton->Move(x, y + 4);
            }
            y += rowHeight;
          }
        } else if ((*it)->expanded == 1) {
          if (this->itemCount >= first && this->itemCount < last) {
            if ((*it)->collapseButton) {
              (*it)->collapseButton->Move(x, y + 4);
            }
            y += rowHeight;
            bottom += rowHeight;
          }

          if (static_cast<int>((*it)->children.size()) > 0 && bottom < this->geometry.height) {
            if ((*it)->collapseButton) {
              x += (*it)->collapseButton->BitmapWidth() + gap;
            }
            const int next = this->LayoutNodes((*it)->children, x, y);
            if (this->itemCount >= first && this->itemCount < last) {
              y = next;
            }
            if ((*it)->collapseButton) {
              x -= (*it)->collapseButton->BitmapWidth() + gap;
            }
          }
        }
      }
    }
  }
  return y;
}

// OFFSET: 0x0087EF30
// FUNCTION: fn_11268
void UIChatHisBox::PlaceItemTags(int line) {
  const int top = this->topLine;
  const unsigned int end = std::min(
    static_cast<unsigned int>(this->geometry.height / this->lineHeight - this->bottomMargin + top), this->lines.size()
  );

  for (auto it = this->itemTags.begin(); it != this->itemTags.end(); ++it) {
    std::vector<UIItemTagButton*>& row = *it;
    for (unsigned int index = 0; index < row.size(); ++index) {
      UIItemTagButton* button = row[index];
      const int buttonLine = button->line;
      if (buttonLine < top || buttonLine > static_cast<int>(end - 1)) {
        button->Move(-100, -100);
      } else if (line == buttonLine) {
        button->Move(button->column + 1, (line - top) * this->lineHeight + 2);
      }
    }
  }
}

// OFFSET: 0x00889710
// FUNCTION: fn_11349
void UIChatHisBox::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->parent && this->geometry.x >= 0 && this->geometry.y >= 0) {
    this->parent->SendMsg(this, UM_CHILD_CHANGED, 0, 0, 0, 0);
  }

  const unsigned int lineCount = this->lines.size();
  const int top = this->topLine;
  const unsigned int visible = static_cast<unsigned int>(this->geometry.height / this->lineHeight - this->bottomMargin + top);
  const unsigned int end = lineCount < visible ? lineCount : visible;

  for (int index = top; index < static_cast<int>(end); ++index) {
    const int row = index - top;
    if (g_serviceType == ServiceUae && g_windowMgr.tipOfTheDayEnglish) {
      const int width = this->TextWidth(this->lines[index].c_str(), 0, 0, 12, 0, 0);
      this->DrawTextAt(this->geometry.width - width - 18, this->lineHeight * row + 4, this->lines[index].c_str(), 0, 0, 12, 0, 0, 0);
      this->DrawTextAt(this->geometry.width - width - 19, this->lineHeight * row + 3, this->lines[index].c_str(), 0, 0, 12, this->lineColors[index], 0, 0);
    } else {
      this->DrawTextAt(3, this->lineHeight * row + 4, this->lines[index].c_str(), 0, 0, 12, 0, 0, 0);
      this->DrawTextAt(2, this->lineHeight * row + 3, this->lines[index].c_str(), 0, 0, 12, this->lineColors[index], 0, 0);
    }
    this->PlaceNaviLinks(index);
    this->PlaceItemTags(index);
  }
}

// OFFSET: 0x0089ADD0
// FUNCTION: fn_11563
int UITreeView::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_UPPUSH:
    if (this->verticalOverflow) {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, -1, 0, 0, 0);
    }
    break;
  case UM_DOWNPUSH:
    if (this->verticalOverflow) {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, 1, 0, 0, 0);
    }
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    this->HideNodes(this->root->children);
    const int previous = this->scrollRow;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->scrollRow = previous - this->geometry.height / this->itemHeight + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      this->scrollRow = previous - 1 + this->geometry.height / this->itemHeight;
    } else {
      this->scrollRow = previous + a;
    }

    if (this->scrollRow < 0) {
      this->scrollRow = 0;
    }

    if (this->scrollRow > this->itemCount - this->geometry.height / this->itemHeight) {
      this->scrollRow = this->itemCount - this->geometry.height / this->itemHeight;
    }

    this->verticalBar->position = this->scrollRow;
    this->verticalBar->Invalidate();
    this->Invalidate();
    if (this->parent) {
      this->parent->Invalidate();
    }
    return this->scrollRow - previous;
  }
  case UM_TEXT_LBTN_DblClk:
    this->selectedNode = reinterpret_cast<UITreeNode*>(a);
    if (a) {
      this->parent->SendMsg(this, UM_TEXT_LBTN_DblClk, a, sender->geometry.x + b, sender->geometry.height / 2 + sender->geometry.y, 0);
    }
    break;
  case UM_TEXT_LBTN_UP:
  case UM_TEXT_RBTN_UP:
  case UM_BMP_LBTN_UP:
    this->dragNode = nullptr;
    this->dropNode = nullptr;
    this->selectedNode = reinterpret_cast<UITreeNode*>(a);
    if (!a) {
      break;
    }

    if (message != UM_TEXT_RBTN_UP) {
      if (this->selectedNode->children.size() > 0) {
        this->HideNodes(this->root->children);
        const int x = sender->geometry.x;
        const int y = message == UM_TEXT_LBTN_UP ? sender->geometry.y - 6 : sender->geometry.y;
        if (this->selectedNode->expanded == 0) {
          this->selectedNode->expanded = 1;
          this->selectedNode->collapseButton->Move(x, y);
        } else {
          this->selectedNode->expanded = 0;
          this->selectedNode->expandButton->Move(x, y);
        }
        this->Invalidate();
      }

      if (message == UM_TEXT_LBTN_UP) {
        this->parent->SendMsg(
          this, UM_TEXT_LBTN_UP, reinterpret_cast<std::intptr_t>(this->selectedNode), sender->geometry.x + b, sender->geometry.height / 2 + sender->geometry.y,
          0
        );
      }

      this->dragNode = nullptr;
      this->dropNode = nullptr;
    } else {
      this->parent->SendMsg(this, UM_TEXT_RBTN_UP, a, sender->geometry.x + b, sender->geometry.height / 2 + sender->geometry.y, 0);
    }
    break;
  case UM_BEGIN_DRAG_BTN:
    this->dragNode = reinterpret_cast<UITreeNode*>(a);
    this->selectedNode = reinterpret_cast<UITreeNode*>(a);
    if (this->dragNode->draggable == 0) {
      this->dragNode = nullptr;
    }
    break;
  case UM_MOUSE_HOVER_BTN:
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_DEFAULT);
    if (this->dragNode && this->dragNode->id != a) {
      UITreeNode* target = reinterpret_cast<UITreeNode*>(a);
      this->dropNode = target;
      if (target->container == 0) {
        this->dropNode = target->parent;
      }
      this->dropNode->expanded = 1;
      this->Invalidate();
    }
    break;
  case UM_END_DRAG_BTN:
    if (sender == this->parent) {
      this->dropNode = nullptr;
    }

    if (this->dragNode) {
      if (this->dragNode->parent == this->dropNode) {
        break;
      }
      if (this->dropNode && this->dropNode->parent == this->dragNode) {
        break;
      }

      g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
      UITVTextButton* label = this->dragNode->labelButton;
      this->RemoveNode(this->dragNode, true);
      UITreeNode* previousParent = this->dragNode->parent;
      this->dragNode->parent = this->dropNode;
      if (this->dropNode) {
        this->dropNode->children.push_back(this->dragNode);
      } else {
        this->root->children.push_back(this->dragNode);
      }
      this->dragNode->labelButton = label;
      if (this->parent) {
        this->parent->SendMsg(
          this, UM_END_DRAG_BTN, reinterpret_cast<std::intptr_t>(this->dragNode), reinterpret_cast<std::intptr_t>(this->dropNode),
          reinterpret_cast<std::intptr_t>(previousParent), 0
        );
      }
      this->HideNodes(this->root->children);
    }

    this->selectedNode = nullptr;
    this->dragNode = nullptr;
    this->dropNode = nullptr;
    this->Invalidate();
    break;
  case UM_CHANGE_TVITEM_TEXT:
    if (b == 0) {
      this->editNode = reinterpret_cast<UITreeNode*>(a);
      UIEditCtrl* edit = this->edit;
      edit->maximum = c;
      if (edit->maximum > 361) {
        edit->maximum = 361;
      }
      this->edit->SetText(this->editNode->name);
      g_windowMgr.SetFocus(this->edit);
      this->Invalidate();
    } else if (b == 1) {
      if (g_windowMgr.GetHoverWindow() == this->edit) {
        const std::size_t length = std::strlen(this->edit->Text());
        if (this->parent) {
          this->parent->SendMsg(this, UM_CHANGE_TVITEM_TEXT, reinterpret_cast<std::intptr_t>(this->edit->Text()), length + 1, 0, 0);
        }
      }
    } else {
      const int x = this->edit->geometry.x;
      const int y = this->edit->geometry.y;
      this->edit->Move(-100, -100);
      if (c != 0) {
        std::strcpy(this->editNode->name, this->edit->Text());
        this->editNode->labelButton->SetLabel(std::string(this->edit->Text()));
        this->editNode->labelButton->ResizeToText();
      }
      this->editNode->labelButton->Move(x, y);
      this->editNode = nullptr;
    }
    break;
  case UM_DEFPUSH:
    if (sender == this->edit && this->editNode) {
      this->SendMsg(nullptr, UM_CHANGE_TVITEM_TEXT, 0, 1, 0, 0);
    }
    break;
  default:
    break;
  }

  return 0;
}

// OFFSET: 0x00871F00
// FUNCTION: fn_45813
UITreeView::~UITreeView() {
  this->DeleteChildNodes(this->root);
  delete this->root;
}

// OFFSET: 0x0089E570
// FUNCTION: fn_11602
bool UITreeView::DeleteChildNodes(UITreeNode* node) {
  bool deleted = false;
  if (!node) {
    return false;
  }

  int remaining = static_cast<int>(node->children.size());
  if (remaining > 0) {
    for (auto it = node->children.begin(); it != node->children.end(); ++it) {
      deleted = true;
      UITreeNode* child = *it;
      if (child->children.size() > 0) {
        this->DeleteChildNodes(child);
      }

      if ((*it)->collapseButton) {
        (*it)->collapseButton->Move(-100, -100);
        (*it)->collapseButton = nullptr;
      }

      if ((*it)->expandButton) {
        (*it)->expandButton->Move(-100, -100);
        (*it)->expandButton = nullptr;
      }

      (*it)->labelButton->Move(-100, -100);
      --remaining;
      (*it)->labelButton = nullptr;

      if (node->children.size() == 0) {
        if (node->collapseButton) {
          node->collapseButton->Move(-100, -100);
          node->collapseButton = nullptr;
        }

        if (node->expandButton) {
          node->expandButton->Move(-100, -100);
          node->expandButton = nullptr;
        }
      }

      delete *it;

      if (remaining == 0) {
        node->children.clear();
        return true;
      }
    }
  }

  return deleted;
}

// OFFSET: 0x0089E6F0
// FUNCTION: fn_11603
bool UITreeView::RemoveChildNode(UITreeNode* parent, int id, bool keepButtons) {
  if (!parent) {
    parent = this->root;
  }

  if (static_cast<int>(parent->children.size()) <= 0) {
    return false;
  }

  for (auto it = parent->children.begin(); it != parent->children.end(); ++it) {
    if ((*it)->id != id) {
      continue;
    }

    if (!keepButtons) {
      if ((*it)->children.size() > 0) {
        this->DeleteChildNodes(*it);
      }

      if ((*it)->collapseButton) {
        (*it)->collapseButton->Move(-100, -100);
        (*it)->collapseButton = nullptr;
      }

      if ((*it)->expandButton) {
        (*it)->expandButton->Move(-100, -100);
        (*it)->expandButton = nullptr;
      }
    }

    (*it)->labelButton->Move(-100, -100);
    (*it)->labelButton = nullptr;
    UITreeNode* removed = *it;
    parent->children.erase(it);
    delete removed;

    if (parent->children.size() == 0) {
      if (parent->collapseButton) {
        parent->collapseButton->Move(-100, -100);
        parent->collapseButton = nullptr;
      }

      if (parent->expandButton) {
        parent->expandButton->Move(-100, -100);
        parent->expandButton = nullptr;
      }
    }

    return true;
  }

  return false;
}

// OFFSET: 0x0089E840
// FUNCTION: fn_45584
bool UITreeView::RemoveNode(UITreeNode* node, bool keepButtons) {
  return this->RemoveChildNode(node->parent, node->id, keepButtons);
}

// OFFSET: 0x0089E860
// FUNCTION: fn_45585
UITreeNode* UITreeView::FindChildNode(UITreeNode* parent, int id, int secondaryId) const {
  if (!parent) {
    parent = this->root;
  }
  if (static_cast<int>(parent->children.size()) > 0) {
    for (auto child = parent->children.begin(); child != parent->children.end(); ++child) {
      if ((*child)->id == id && (*child)->secondaryId == secondaryId) {
        return *child;
      }
    }
  }
  return nullptr;
}

// OFFSET: 0x0089E8C0
// FUNCTION: fn_45586
UITreeNode* UITreeView::AddNode(UITreeNode* node, int atFront) {
  node->collapseButton = nullptr;
  node->expandButton = nullptr;
  UITreeNode* parent = node->parent;
  if (parent) {
    if (this->FindChildNode(parent, node->id, node->secondaryId)) {
      return node;
    }
    if (!parent->expandButton && !parent->collapseButton) {
      this->AddNodeButtons(parent, parent->id);
    }
    this->AddNodeLabel(node, node->id);
    if (atFront) {
      parent->children.push_front(node);
      return node;
    }
    parent->children.push_back(node);
    return node;
  } else {
    node->parent = this->root;
    if (this->FindChildNode(this->root, node->id, node->secondaryId)) {
      return node;
    }
    this->AddNodeButtons(node, node->id);
    this->AddNodeLabel(node, node->id);
    if (atFront) {
      this->root->children.push_front(node);
      return node;
    }
    this->root->children.push_back(node);
    return node;
  }
}

// OFFSET: 0x0089E470
// FUNCTION: fn_11600
bool UIGage::CanHitTest() {
  return false;
}

// OFFSET: 0x0087C3F0
// FUNCTION: fn_11253
void UITabControl::Configure(
  int layout, int tabHeight, int tabPadding, unsigned char uniformWidths, unsigned char skipTabFill, unsigned char allowTabRename,
  std::uint32_t activeFillColor, std::uint32_t inactiveFillColor, std::uint32_t activeBorderColor, std::uint32_t inactiveBorderColor,
  std::uint32_t activeTextColor, std::uint32_t inactiveTextColor
) {
  this->OnCreate(0, 0);

  this->layout = layout;
  this->tabHeight = tabHeight;
  this->tabPadding = tabPadding;
  this->uniformWidths = uniformWidths;
  this->skipTabFill = skipTabFill;
  this->allowTabRename = allowTabRename;
  if (!activeFillColor) {
    this->activeFillColor = 0xFFFFFF;
  } else {
    this->activeFillColor = activeFillColor;
  }
  if (!inactiveFillColor) {
    this->inactiveFillColor = 0xFFFFFF;
  } else {
    this->inactiveFillColor = inactiveFillColor;
  }
  this->activeBorderColor = activeBorderColor ? activeBorderColor : 0xC3C3C3;
  if (!inactiveBorderColor) {
    this->inactiveBorderColor = 0xC3C3C3;
  } else {
    this->inactiveBorderColor = inactiveBorderColor;
  }
  this->activeTextColor = activeTextColor;
  this->inactiveTextColor = inactiveTextColor;
  this->ClearTabs();

  this->edit = new UIEditCtrl2();
  this->edit->SetSize(100, 19);
  this->edit->Move(-100, -100);
  this->AddChild(this->edit);
}

#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemLink.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "UI/Navigation/NavigationLink.h"

#include <mbstring.h>

// OFFSET: 0x0047DC60
// FUNCTION: fn_49108
// GLOBAL: gl_24662
std::string g_itemLinkTagBegin = "<ITEML>";
// OFFSET: 0x0047DC00
// FUNCTION: fn_49109
// GLOBAL: gl_24663
std::string g_itemLinkTagEnd = "</ITEML>";
// OFFSET: 0x0047DE10
// FUNCTION: fn_49110
// GLOBAL: gl_24658
std::string g_naviLinkTagBegin = "<NAVIL>";
// OFFSET: 0x0047DDB0
// FUNCTION: fn_49111
// GLOBAL: gl_24659
std::string g_naviLinkTagEnd = "</NAVIL>";
// STRING: st_16864
static const char linkOpenTag[] = "<";
// STRING: st_16865
static const char linkCloseTag[] = ">";
// STRING: st_03267
static const char titleLinkPrefix[] = "00000T";

// INLINED
static std::string ItemTagButtonLabel(const UIItemTagButton* button) {
  return button->label;
}

// OFFSET: 0x008816E0
// FUNCTION: fn_11299
bool UIChatHisBox::Name(const std::string& encoded, std::string& output) {
  if (encoded.substr(0, 6) == "00000T") {
    const int id = g_navigationLinkParser->ItemLinkMessageId(encoded);

    if (g_itemTagOwner->maxTipId >= id) {
      std::string abbreviated;
      output = g_itemTagOwner->Title(id, &abbreviated, 17);

      if (!abbreviated.empty()) {
        output = abbreviated;
        return true;
      }
    }

    return false;
  }

  std::vector<std::int32_t> fields;
  this->DecodeItemLinkFields(encoded, fields);
  ITEM_INFO item;

  if (this->ItemFromLinkFields(fields, item)) {
    output = item.DisplayName(0);
    return true;
  }

  return false;
}

// OFFSET: 0x0087FD70
// FUNCTION: fn_11275
bool UIChatHisBox::Next(std::string& remaining, std::string& encoded, unsigned& position, const char* original) {
  std::size_t close = remaining.find(g_itemLinkTagEnd.c_str(), 0, g_itemLinkTagEnd.size());

  if (close == std::string::npos) {
    return false;
  }

  while (close != std::string::npos) {
    remaining = remaining.substr(0, close);
    std::size_t begin = remaining.find(g_itemLinkTagBegin.c_str(), 0, g_itemLinkTagBegin.size());

    if (close != std::string::npos && begin == std::string::npos) {
      position += g_itemLinkTagEnd.size();
      remaining = original;
      remaining = remaining.substr(position);
      return true;
    }

    close = remaining.find(g_itemLinkTagEnd.c_str(), 0, g_itemLinkTagEnd.size());

    while (begin != std::string::npos) {
      position += begin;
      remaining = remaining.substr(begin + g_itemLinkTagBegin.size());
      begin = remaining.find(g_itemLinkTagBegin.c_str(), 0, g_itemLinkTagBegin.size());
      close = remaining.find(g_itemLinkTagEnd.c_str(), 0, g_itemLinkTagEnd.size());

      if (begin == std::string::npos) {
        encoded = remaining;
        remaining = original;
        std::string name("");

        if (!this->Name(encoded, name)) {
          position += encoded.size() + g_itemLinkTagEnd.size() + g_itemLinkTagBegin.size();
          remaining = remaining.substr(position);
          return true;
        }

        remaining = remaining.substr(position + encoded.size() + g_itemLinkTagBegin.size() + g_itemLinkTagEnd.size());
      } else {
        position += g_itemLinkTagBegin.size();
      }
    }
  }

  return true;
}

// OFFSET: 0x00879390
// FUNCTION: fn_11216
std::string UIChatHisBox::Convert(const std::string& text) {
  if (!_mbsstr(reinterpret_cast<const unsigned char*>(text.c_str()), reinterpret_cast<const unsigned char*>(g_itemLinkTagBegin.c_str()))) {
    return text;
  }

  std::string remaining = text;
  std::string result = "";
  unsigned position = 0;
  unsigned previous = 0;

  for (;;) {
    std::string encoded = "";

    if (!this->Next(remaining, encoded, position, text.c_str())) {
      break;
    }

    result += text.substr(previous, position - previous);
    std::string name = "";

    if (this->Name(encoded, name)) {
      name = this->BracketName(name);
      result += name;
      position += encoded.size() + g_itemLinkTagBegin.size() + g_itemLinkTagEnd.size();
    }

    previous = position;
  }

  result += remaining;
  return result;
}

// OFFSET: 0x00882460
// FUNCTION: fn_11305
std::string UIChatHisBox::RenderItemLinks(const char* lineText, std::string& source) {
  if (source.find(g_itemLinkTagBegin) == std::string::npos) {
    return lineText;
  }

  std::string remaining = source;
  std::string result = "";
  unsigned previous = 0;
  unsigned position = 0;
  std::vector<UIItemTagButton*> buttons;
  UIItemTagButton* button;

  while (true) {
    std::string encoded = "";
    previous = position;
    if (!this->Next(remaining, encoded, position, source.c_str())) {
      break;
    }
    if (result.size() >= std::strlen(lineText)) {
      break;
    }

    const std::string prefix = source.substr(previous, position - previous);
    if (result.size() + prefix.size() > std::strlen(lineText)) {
      const int available = static_cast<int>(std::strlen(lineText) - result.size());
      if (available > 0) {
        result += prefix.substr(0, available);
        previous += available;
        break;
      }
    }
    result += prefix;

    if (encoded.substr(0, 6) == "00000T") {
      const int titleId = g_navigationLinkParser->ItemLinkMessageId(encoded);
      if (g_itemTagOwner->maxTipId >= titleId) {
        std::string label;
        const std::string title = g_itemTagOwner->Title(titleId, &label, 17);
        if (!title.empty() && (button = this->CreateItemTagButton(title, label, titleId, this, 0x7F00E4)) != nullptr) {
          buttons.push_back(button);
          button->line = static_cast<int>(this->lines.size());
          button->column = this->TextWidth(result.c_str(), 0, 0, 12, 0, 0) - this->horizontalOffset;
          result += ItemTagButtonLabel(button);
        }
        position += encoded.size() + g_itemLinkTagEnd.size() + g_itemLinkTagBegin.size();
        continue;
      }
    }

    std::vector<std::int32_t> fields;
    this->DecodeItemLinkFields(encoded, fields);
    ITEM_INFO item;
    if (this->ItemFromLinkFields(fields, item)) {
      const std::string label = this->BracketName(item.DisplayName(0));
      if (label.size() + result.size() > std::strlen(lineText)) {
        previous += prefix.size();
        break;
      }

      button = new (std::nothrow) UIItemTagButton();
      button->item = item;
      button->Configure(label.c_str(), 0x82F2E1, 0, 12, 0, 0);
      button->SetTooltip(item.DisplayName(0).c_str());
      button->m_hoverColor = 0x82F2E1;
      button->SetId(ID_ITEM_TAG);
      const int buttonHeight = button->geometry.height;
      const int buttonWidth = this->TextWidth(label.c_str(), 0, 0, 12, 0, 0) + 1;
      button->ResizeToTextClipped(buttonWidth, buttonHeight);

      const std::string namelessUserName = LookupMessage(MSI_NAMELESS_USER);
      if (label.find(namelessUserName) != std::string::npos) {
        std::uint32_t creator[2];
        std::memcpy(creator, &item.cards[2], sizeof(creator));
        const std::uint32_t creatorId = creator[0] + (creator[1] << 16);
        button->tipId = creatorId;
        g_session.AddPendingActorName(creatorId);
      }

      this->AddChild(button);
      buttons.push_back(button);
      button->line = static_cast<int>(this->lines.size());
      button->column = this->TextWidth(result.c_str(), 0, 0, 12, 0, 0) - this->horizontalOffset;
      result += label;
      position += encoded.size() + g_itemLinkTagEnd.size() + g_itemLinkTagBegin.size();
    }
  }

  if (result.size() < std::strlen(lineText)) {
    const int available = static_cast<int>(std::strlen(lineText) - result.size());
    if (available > 0 && remaining.size() >= static_cast<unsigned>(available)) {
      result.append(remaining.substr(0, available));
      previous += available;
    }
  }

  source = source.substr(previous);
  this->itemTags.push_back(buttons);
  return result;
}

// OFFSET: 0x00883460
// FUNCTION: fn_11306
std::string UIChatHisBox::RenderNavigationLinks(const char* text, std::string& source) {
  if (_mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(linkOpenTag)) == nullptr &&
      _mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(linkCloseTag)) == nullptr) {
    const std::size_t position = source.find(text);
    if (position != std::string::npos) {
      source = source.substr(position + std::strlen(text));
    }
    return std::string(text);
  }

  std::vector<UINaviLinkButton*> buttons;
  std::string remaining = source;
  std::string result;
  std::string link;

  while (true) {
    const std::size_t begin = remaining.find(g_naviLinkTagBegin.c_str(), 0, g_naviLinkTagBegin.size());
    if (begin == std::string::npos) {
      break;
    }

    result.clear();
    result += remaining.substr(0, begin);
    source = source.substr(begin);
    link = remaining.substr(begin);
    const std::size_t end = link.find(g_naviLinkTagEnd.c_str(), 0, g_naviLinkTagEnd.size());
    if (end == std::string::npos) {
      break;
    }
    link = link.substr(0, end + g_naviLinkTagEnd.size());

    const std::string name = GetNavigationLinkParser()->FormatNavigationLink(link, false);
    std::string label(linkOpenTag);
    label += this->FitTextToWidth(name, this->geometry.width / 2);
    label += linkCloseTag;

    std::string tail;
    const std::string line(text);
    const std::size_t position = line.find(label);
    if (position != std::string::npos) {
      tail = line.substr(position + label.size());
    }

    UINaviLinkButton* button = new (std::nothrow) UINaviLinkButton();
    button->link = link;
    button->Configure(label.c_str(), 0x82F2E1, 0, 12, 0, 0);
    if (name.size() > label.size() - 2) {
      button->SetTooltip(name.c_str());
    }
    button->m_hoverColor = 0x82F2E1;
    button->SetId(ID_NAVI_LINK);
    const int height = button->geometry.height;
    const int width = this->TextWidth(label.c_str(), 0, 0, 12, 0, 0) + 1;
    button->ResizeToTextClipped(width, height);
    this->AddChild(button);
    UINaviLinkButton* const added = button;
    buttons.push_back(added);
    button->line = static_cast<int>(this->lines.size());
    button->column = this->TextWidth(result.c_str(), 0, 0, 12, 0, 0) - this->horizontalOffset;

    result += label;
    result += tail;
    source = source.substr(tail.size() + label.size());
    remaining = source;
  }

  if (buttons.size() != 0) {
    this->naviLinks.push_back(buttons);
  }
  return result;
}

// OFFSET: 0x00894090
// FUNCTION: fn_11508
void UIChatHisBox::RewrapLinkLines(std::vector<std::string>& wrapped, int mode) {
  const std::string open = "<";
  const std::string close = ">";
  std::string remaining = "";
  for (unsigned int line = 0; line < wrapped.size(); ++line) {
    if (wrapped.size() > 23) {
      break;
    }
    std::vector<std::string> split;

    this->WrapLinkText(mode, &split, wrapped[line]);
    if (split.size() > 1) {
      for (unsigned int part = 0; part < split.size(); ++part) {
        if (part == 0) {
          wrapped[line] = split[part];
        }
        if (line + part < wrapped.size() && part == split.size() - 1) {
          std::string& following = wrapped[line + part];
          following.swap(split[part].append(following));
        } else if (part != 0) {
          std::vector<std::string> rebuilt;
          for (unsigned int index = 0; index < wrapped.size(); ++index) {
            const std::string& entry = wrapped[index];
            if (!entry.empty()) {
              rebuilt.push_back(entry);
            }
          }
          if (!split[part].empty()) {
            rebuilt.push_back(split[part]);
          }
          for (unsigned int next = line + 1; next < wrapped.size(); ++next) {
            const std::string& entry = wrapped[next];
            if (!entry.empty()) {
              rebuilt.push_back(entry);
            }
          }
          wrapped.swap(rebuilt);
        }
      }
    }

    remaining = wrapped[line];
    unsigned int offset = 0;
    std::size_t position = remaining.find(close);
    while (position != std::string::npos) {
      ++position;
      offset += position;
      remaining = remaining.substr(position);
      position = remaining.find(close);
    }

    position = remaining.find(open);
    if (position != std::string::npos) {
      offset += position;
      remaining = remaining.substr(position);
      std::string tail = remaining.substr(1);
      position = tail.find(open);
      while (position != std::string::npos) {
        offset += position;
        remaining = tail;
        tail = remaining.substr(1);
        position = tail.find(open);
      }

      if (line + 1 < wrapped.size()) {
        std::string& next = wrapped[line + 1];
        if (next.find(close) != std::string::npos) {
          remaining.append(next);
          wrapped[line + 1].swap(remaining);
          wrapped[line] = wrapped[line].substr(0, offset);
        }
      }
    }
  }
}

// OFFSET: 0x0089DC30
// FUNCTION: fn_11598
void UIChatHisBox::AddItemLinkLine(const char* text, unsigned long& color, int mode) {
  if (!_mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(g_itemLinkTagBegin.c_str())) ||
      !_mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(g_itemLinkTagEnd.c_str()))) {
    this->UIListBox::AddLine(text);
    return;
  }

  std::vector<std::string> wrapped;
  const std::string converted = this->Convert(text);
  this->WrapLinkText(mode, &wrapped, converted);
  this->RewrapLinkLines(wrapped, mode);
  std::string source = text;
  for (unsigned int line = 0; line < wrapped.size(); ++line) {
    wrapped[line] = this->RenderItemLinks(wrapped[line].c_str(), source);
    if (line > 0) {
      this->lineColors.push_back(color);
      this->history.push_back("");
    }
    this->UIListBox::AddLine(wrapped[line].c_str());
  }
}

// OFFSET: 0x0089E0F0
// FUNCTION: fn_11599
void UIChatHisBox::AddNavigationLinkLine(const char* text, unsigned long& color, int mode) {
  if (!GetNavigationLinkParser()->HasLink(text)) {
    this->UIListBox::AddLine(text);
    return;
  }

  std::vector<std::string> wrapped;
  std::string display = GetNavigationLinkParser()->DisplayNavigationLink(text);
  this->WrapLinkText(mode, &wrapped, display);
  this->RewrapLinkLines(wrapped, mode);
  std::string source = text;
  for (unsigned int line = 0; line < wrapped.size(); ++line) {
    wrapped[line] = this->RenderNavigationLinks(wrapped[line].c_str(), source);
    if (line > 0) {
      this->lineColors.push_back(color);
    }
    this->UIListBox::AddLine(wrapped[line].c_str());
  }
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

// OFFSET: 0x0087C2A0
// FUNCTION: fn_11252
void UIString::SetText(int width, int height, std::string text) {
  this->SetSize(width, height);
  if (text == "\n") {
    this->Resize(5, 5);
    this->text = text;
    return;
  }

  this->ParseTags(text);
  if (this->image.size() != 0) {
    this->Resize(this->TextWidth(this->text.c_str(), this->text.size(), 0, 12, 0, 0) + 24, 24);
  } else {
    this->Resize(
      this->TextWidth(this->text.c_str(), this->text.size(), 0, 12, 0, 0),
      this->TextHeight(this->text.c_str(), this->text.size(), 0, 12, 0, 0)
    );
  }
}

// OFFSET: 0x00871C50
// FUNCTION: fn_51276
UITabControl::~UITabControl() = default;
