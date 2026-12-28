#include "UI/Lists/UIComboBoxEx.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include <algorithm>
#include "UI/Buttons/ButtonState.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Render/Renderer.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Replay/Replay.h"
#include "UI/Window/WindowPolicy.h"
#include "Render/Text/FontCache.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "Render/Text/TextContext.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Items/UIItemMoveInfo.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Lists/UIImgMenu.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Lists/UITreeView.h"
#include "UI/Buttons/UIStaticItem.h"
#include "Client/Session/Session.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Window/UIBasicCtrl.h"
#include "Utility/Text/FormatString.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Buttons/UIBitmapButton2.h"
#include "UI/Buttons/UISlotBmpButton.h"
#include "UI/Buttons/UIStaticBitmap.h"
template std::_Tree_find_result<std::_Tree_node<std::pair<const int, IdListLine>, void*>*>
IdListLineTree::_Find_lower_bound<int>(const int&) const;
#include "UI/Buttons/UITVBitmapButton.h"
#include "UI/Buttons/UITVTextButton.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxV2Wnd.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/SelectPackageItemBox/UIPackageBoxNameList.h"
#include "UI/Lists/UIListBoxEx.h"
#include "UI/Lists/UIListBoxID.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Lists/UIScrollBarVariants.h"
#include "UI/Lists/TableBox.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Text/UIString.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "Client/Input/Language.h"
#include "Utility/Text/GroupedInteger.h"
#include "Client/Input/Mouse.h"
#include "Contents/Items/ItemDescription.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Navigation/UIListBoxNavi.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/WindowBorder.h"
#include "Resource/Bitmap/SkinPalette.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "Resource/MSGSTRINGID.h"

enum TextButtonSurfaceColor : std::uint32_t {
  TEXT_BUTTON_SURFACE_CLEAR = 0xFFFF00FF,
};

template std::map<int, IdListLine>::map(const std::map<int, IdListLine>&);

// OFFSET: 0x0086D400
// FUNCTION: fn_45618
UIImgMenu::UIImgMenu()
    : UIWindow(0) {
  this->callerWindowId = 0x2739;
  this->itemWidth = 0;
  this->itemHeight = 0;
  this->hovered = -1;
}

// OFFSET: 0x0086EEB0
// FUNCTION: fn_11085
UITextButton::UITextButton() : UIButton() {
  this->m_value = 0;
  this->m_outlineColor = 0xFFFFFF;
}

// OFFSET: 0x00871D60
// FUNCTION: fn_11110
UITextButton::~UITextButton() = default;

// OFFSET: 0x00870B90
// FUNCTION: fn_51354
UIItemMoveInfo::~UIItemMoveInfo() = default;

// OFFSET: 0x00870B20
// FUNCTION: fn_49351
// OFFSET: 0x00873130
// FUNCTION: fn_11146
UIImgMenu::~UIImgMenu() = default;

// OFFSET: 0x00871B10
// FUNCTION: fn_49350
// OFFSET: 0x008743B0
// FUNCTION: fn_11182
UIString::~UIString() = default;

// OFFSET: 0x00871BA0
// FUNCTION: fn_48577
UITVBitmapButton::~UITVBitmapButton() = default;

// OFFSET: 0x00871BF0
// FUNCTION: fn_49352
// OFFSET: 0x008744D0
// FUNCTION: fn_11184
UITVTextButton::~UITVTextButton() = default;

namespace {
  // INLINED
  void SetButtonLabel(UIButton& button, std::string text) {
    button.label = text;
  }
}

// OFFSET: 0x00880AB0
// FUNCTION: fn_45582
int UITabControl::TabOffset(int count) const {
  int offset = 0;

  for (int index = 0; index < count; ++index) {
    offset += this->widths[index] - 1;
  }

  return offset;
}

// OFFSET: 0x0087C590
// FUNCTION: fn_11254
void UITextButton::Configure(const char* text, std::uint32_t color, int family, int height, unsigned char outline, unsigned char underline) {
  SetButtonLabel(*this, text);
  this->m_text = this->label;
  this->m_normalColor = color;
  this->m_hoverColor = color;
  this->m_color = color;
  this->m_family = family;
  this->m_height = height;
  this->m_outline = outline;
  this->m_underline = underline;
  const auto extent = static_cast<std::uint32_t>(height) * std::strlen(text);
  const int newHeight = height + 2;
  this->UIWindow::Resize(static_cast<int>(extent / 2) + 4 * outline + 12, newHeight);
  this->OnCreate(static_cast<int>(extent / 2) + 4 * outline + 12, newHeight);
  this->OnSize(static_cast<int>(extent / 2) + 4 * outline + 12, newHeight);
}

// OFFSET: 0x0088F820
// FUNCTION: fn_11392
void UITextButton::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  if (this->parent) {
    this->parent->Invalidate();
  }

  if (this->m_outline) {
    this->DrawOutlinedText(1, 1, this->m_text.c_str(), 0, this->m_color, this->m_outlineColor, this->m_family, this->m_height, 1, 0);
  } else {
    this->DrawTextAt(1, 1, this->m_text.c_str(), 0, this->m_family, this->m_height, this->m_color, 0, 0);
  }

  if (this->m_underline) {
    this->FillRegion(0, (this->geometry.height - 1), this->geometry.width, 1, this->m_color);
  }
}

// OFFSET: 0x00892450
// FUNCTION: fn_11471
void UITextButton::OnMouseMove(int x, int y) {
  if (this->m_disabled != 0) {
    return;
  }

  if (g_windowMgr.Capture() == this) {
    if (x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height) {
      this->m_color = this->m_hoverColor;
      if (this->geometry.state != BUTTON_STATE_PRESSED) {
        this->geometry.state = BUTTON_STATE_PRESSED;
        this->Invalidate();
      }
    } else {
      this->m_color = this->m_normalColor;
      if (this->geometry.state != BUTTON_STATE_NORMAL) {
        this->geometry.state = BUTTON_STATE_NORMAL;
        this->Invalidate();
      }
    }
  } else if (x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height) {
    this->m_color = this->m_hoverColor;
    if (this->geometry.state != BUTTON_STATE_HOVER) {
      this->geometry.state = BUTTON_STATE_HOVER;
      this->Invalidate();
    }
  } else {
    this->m_color = this->m_normalColor;
    if (this->geometry.state != BUTTON_STATE_NORMAL) {
      this->geometry.state = BUTTON_STATE_NORMAL;
      this->Invalidate();
    }
  }
}

// OFFSET: 0x00892000
// FUNCTION: fn_11461
void UITextButton::OnMouseHover(int x, int y) {
  if (this->parent) {
    this->parent->OnMouseHover((x + this->geometry.x), (y + this->geometry.y));
  }

  UIButton::OnMouseHover(x, y);
}

// OFFSET: 0x00891140
// FUNCTION: fn_11445
void UITextButton::OnLBtnUp(int x, int y) {
  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;

    if (this->parent) {
      this->parent->SendMsg(this, UM_TEXT_LBTN_UP, this->geometry.id, this->m_value, 0, 0);
      g_windowMgr.ReleaseCapture();
      return;
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x00892B60
// FUNCTION: fn_11487
void UITextButton::OnRBtnDown(int, int) {
  if (this->m_disabled == 0) {
    if (this->parent) {
      this->parent->SendMsg(this, UM_TEXT_RBTN_UP, this->geometry.id, this->m_value, 0, 0);
    }

    this->Invalidate();
  }
}

// OFFSET: 0x00892D60
// FUNCTION: fn_11494
void UITextButton::OnRBtnUp(int x, int y) {

  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;

    if (this->parent) {
      this->parent->SendMsg(this, UM_TEXT_RBTN_UP, this->geometry.id, this->m_value, 0, 0);
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x00892F30
// FUNCTION: fn_11500
void UITextButton::OnWheel(int value) {
  if (this->parent) {
    this->parent->OnWheel(value);
  }
}

// OFFSET: 0x008911D0
// FUNCTION: fn_11446
void UITreeView::OnLBtnUp(int x, int y) {
  if (x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height) {
    this->selectedNode = 0;
  }

  this->dragNode = 0;
  this->dropNode = 0;
  this->mouseInside = 0;
  this->Invalidate();

  if (this->parent) {
    this->parent->OnLBtnUp(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x00891A80
// FUNCTION: fn_11455
void UIItemTagButton::OnMouseHover(int x, int y) {
  std::string tag = "<";
  tag += this->m_tooltip;
  tag += ">";

  if (this->label != tag) {
    UIButton::OnMouseHover(x, y);
  }
}

// OFFSET: 0x00891F10
// FUNCTION: fn_11459
void UIStaticItem_Illust::OnMouseHover(int, int) {
}

// OFFSET: 0x00891810
// FUNCTION: fn_11450
void UIBmpRadioBtn::OnMouseHover(int, int) {
  if (!this->m_tooltip.empty()) {
    int screenX = 0, screenY = -20;
    this->ToScreen(screenX, screenY);

    g_modeMgr.currentMode->ShowTooltip(this->m_tooltip.c_str(), screenX, screenY, -1, false, true);
  }
}

// OFFSET: 0x0089B640
// FUNCTION: fn_11570
bool UIBmpRadioBtn::SetBitmap(const char* name, int state) {
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  if (!bitmap) {
    return false;
  }

  if (bitmap->image.width > this->geometry.width) {
    this->geometry.width = bitmap->image.width;
  }

  if (bitmap->image.height > this->geometry.height) {
    this->geometry.height = bitmap->image.height;
  }

  this->Resize(this->geometry.width, this->geometry.height);

  switch (state) {
  case BUTTON_STATE_NORMAL:
    this->m_normalName = name;
    break;
  case BUTTON_STATE_HOVER:
    this->m_hoverName = name;
    break;
  case BUTTON_STATE_PRESSED:
    this->m_pressedName = name;
    break;
  case BUTTON_STATE_DISABLED:
    this->m_disabledName = name;
    break;
  }

  return true;
}

// OFFSET: 0x0089BA00
// FUNCTION: fn_11573
void UITextButton::CenterIn(int width, int height) {
  UIWindow::Move(
    static_cast<int>((width - this->geometry.width) * 0.5 + this->geometry.x), static_cast<int>((height - this->geometry.height) * 0.5 + this->geometry.y)
  );
}

// OFFSET: 0x0089CA70
// FUNCTION: fn_11590
void UITVTextButton::SetLabel(std::string text) {
  this->label = text;
  this->ResizeToText();
}

// OFFSET: 0x0089CC30
// FUNCTION: fn_11592
void UIBmpRadioBtn::AddText(int id, int height, std::uint32_t color, bool bold, bool drawShadow, int x, int y) {
  UIBmpRadioBtnText text;
  text.id = id;
  text.x = x;
  text.y = y;
  text.height = height;
  text.color = color;
  text.bold = bold;
  text.drawShadow = drawShadow;

  if (x == -1000) {
    const int textWidth =
      this->TextWidth(this->m_label.c_str(), this->m_label.size(), 0, height, bold, 0);
    text.x = static_cast<int>((this->geometry.width - textWidth) * 0.5);
  }

  if (y == -1000) {
    const int textHeight =
      this->TextHeight(this->m_label.c_str(), this->m_label.size(), 0, height, bold, 0);
    text.y = static_cast<int>((this->geometry.height - textHeight) * 0.5);
  }

  const auto it = std::find_if(this->m_texts.begin(), this->m_texts.end(), [id](const UIBmpRadioBtnText& entry) { return id == entry.id; });

  if (this->m_texts.end() != it) {
    *it = text;
  }

  this->m_texts.push_back(text);
}

// OFFSET: 0x008816B0
// FUNCTION: fn_11298
void UIBmpRadioBtn2::Invalidate() {
  UIWindow::Invalidate();

  if (this->parent != nullptr && !this->parent->IsCached()) {
    this->parent->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x007C7CA0
// FUNCTION: fn_09408
void UIBmpRadioBtn2::OnMouseEnter() {
  this->m_hovered = true;
  this->Invalidate();
}

// OFFSET: 0x007C7CB0
// FUNCTION: fn_09409
void UIBmpRadioBtn2::OnMouseLeave() {
  this->m_hovered = false;
  this->Invalidate();
}

// OFFSET: 0x00891870
// FUNCTION: fn_11451
void UICaptchaImage::OnMouseHover(int, int) {
  if (this->m_tooltip.size() > 0) {
    int screenX = 0, screenY = -20;
    this->ToScreen(screenX, screenY);

    g_modeMgr.currentMode->ShowTooltip(this->m_tooltip.c_str(), screenX, screenY, -1, false, true);
  }
}

// OFFSET: 0x00891240
// FUNCTION: fn_11447
void UIBarGraph4::OnMouseHover(int, int) {
  if (!this->m_current || !this->m_maximum || *this->m_maximum < *this->m_current || *this->m_maximum == 0) {
    return;
  }

  int screenX = 0, screenY = -16;

  this->ToScreen(screenX, screenY);

  char text[260];
  std::memset(text, 0, sizeof(text));
  const int permille = static_cast<int>(static_cast<float>(*this->m_current) / static_cast<float>(*this->m_maximum) * 1000.0f);
  std::sprintf(text, "%.1f %%", static_cast<float>(permille) * 0.1f);
  g_modeMgr.currentMode->ShowTooltip(text, screenX, screenY, -1, false, true);
}

// OFFSET: 0x008918D0
// FUNCTION: fn_11452
void UIINT64BarGraph::OnMouseHover(int, int) {
  if (this->m_maximum < this->m_current || 0 == this->m_maximum || this->m_maximum == 99999999) {
    return;
  }

  int screenX = 0, screenY = -16;

  this->ToScreen(screenX, screenY);

  char text[260];
  std::memset(text, 0, sizeof(text));
  const int permille = static_cast<int>(static_cast<double>(this->m_current) / static_cast<double>(this->m_maximum) * 1000.0);
  std::sprintf(text, "%.1f %%", static_cast<float>(permille) * 0.1f);
  g_modeMgr.currentMode->ShowTooltip(text, screenX, screenY, -1, false, true);
}

// OFFSET: 0x00891A40
// FUNCTION: fn_11454
void UIItemMoveInfo::OnMouseHover(int, int) {
  g_windowMgr.EnsureWindow(WID_ROUNDBOXTOOLTIPWND)->SendMsg(nullptr, UM_SET_ITEM_MOVE_TOOLTIP, this->m_itemId, 0, 0, 0);
}

// OFFSET: 0x00891A10
// FUNCTION: fn_11453
void UIImgMenu::OnMouseHover(int x, int y) {
  const int previous = this->hovered;
  this->hovered = this->ItemAt(x, y);
  if (previous != this->hovered) {
    this->Invalidate();
  }
}

// OFFSET: 0x00891F20
// FUNCTION: fn_11460
void UITabControl::OnMouseHover(int x, int y) {
  int index = this->TabAt(x, y);

  if (index != -1) {
    int screenX;
    int screenY;
    if (!this->tooltips[index].empty() && this->labels[index] != this->tooltips[index]) {
      screenX = this->TabOffset(index);
      screenY = -20;
      this->ToScreen(screenX, screenY);
      g_modeMgr.currentMode->ShowTooltip(this->tooltips[index].c_str(), screenX, screenY, -1, false, true);
    }
  }
}

// OFFSET: 0x00891350
// FUNCTION: fn_11448
void UIBasicItemCtrl::OnMouseHover(int, int) {
  std::string text;

  if (std::atoi(this->m_item.itemId.c_str()) <= 0) {
    text = this->m_tooltip;
  } else if (this->m_item.itemIndex > 0) {
    if (this->m_item.optionCount != 0) {
      text = static_cast<const std::string&>(
        FormatOwnedString(LookupMessage(MSI_EA5), this->m_item.DisplayName(0).c_str(), this->m_item.optionCount, this->m_item.quantity)
      );
    } else {
      text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_EA2), this->m_item.DisplayName(0).c_str(), this->m_item.quantity));
    }
  } else {
    text = this->m_item.DisplayName(0).c_str();
  }

  int screenX = 0, screenY = 0;

  this->ToScreen(screenX, screenY);

  if (!text.empty()) {
    g_modeMgr.currentMode->ShowTooltip(text.c_str(), screenX, screenY, -1, false, true);
  }
}

// OFFSET: 0x008915E0
// FUNCTION: fn_11449
void UIBasicSkillCtrl::OnMouseHover(int, int) {
  if (this->m_skillId < 0) {
    return;
  }

  int screenX = 0, screenY = 0;

  this->ToScreen(screenX, screenY);

  CSkillInfo skill = g_session.LookupSkill(static_cast<std::uint32_t>(this->m_skillId));
  const int sp = skill.UseSpAmount(skill.level);
  const int ap = skill.UseApAmount(skill.level);
  std::string text;

  if (g_session.SkillUsesPercentSp(skill.id)) {
    text = SkillUseTextPercent(skill.DisplayName(), skill.level, sp, ap);
  } else {
    text = SkillUseTextFlat(skill.DisplayName(), skill.level, sp, ap);
  }

  if (!text.empty()) {
    g_modeMgr.currentMode->ShowTooltip(text.c_str(), screenX, screenY, -1, false, true);
  }
}

// OFFSET: 0x00891CC0
// FUNCTION: fn_11457
void UIServerListBox::OnMouseHover(int x, int y) {
  const int index = this->LineAt(x, y);
  const int height = g_mouse.y;
  if (this->balloonTexts.begin() != this->balloonTexts.end()) {
    if (index != -1 && this->balloonTexts[index].size() != 0) {
      int screenX = 0;
      int screenY = 0;
      if (this->balloon != nullptr) {
        g_windowMgr.Schedule(this->balloon);
        this->balloon = nullptr;
      }

      this->balloon = new UIColorTransBalloonText();
      this->balloon->SetSize(8, 8);
      this->ToScreen(screenX, screenY);
      this->balloon->Move(screenX + 80, height - 6);
      g_windowMgr.AddRendered(this->balloon);
      this->balloon->SetText(this->balloonTexts[index].c_str(), 50);
      return;
    }

    g_windowMgr.Schedule(this->balloon);
    this->balloon = nullptr;
  }
}

// OFFSET: 0x00891BC0
// FUNCTION: fn_11456
void UIMemberListBox::OnMouseHover(int, int y) {
  const int first = this->topLine;
  const unsigned count = this->lines.size();
  auto& lineHeightRef = this->lineHeight;
  const int lineHeight = lineHeightRef;
  const unsigned end = this->geometry.height / lineHeight - this->bottomMargin + first;
  const int line = y / lineHeight + first;
  if (line < first || line >= static_cast<int>(std::min(end, count))) {
    return;
  }

  const char* text = this->lines[line].c_str();
  const int width = this->TextWidth(text, 0, 0, 12, 0, 0);
  if (width <= this->geometry.width - this->verticalOverflow * 15) {
    return;
  }

  int screenX = -4;
  y -= y % lineHeightRef;
  this->ToScreen(screenX, y);
  g_modeMgr.currentMode->ShowTooltip(this->lines[line].c_str(), screenX, y, -1, false, true);
}

// OFFSET: 0x00891E40
// FUNCTION: fn_11458
void UIStaticItem::OnMouseHover(int, int) {
  char text[260];
  std::memset(text, 0, sizeof(text));
  int capacity = sizeof(text);
  this->m_item.GetIdDisplayName(text, capacity, 0);

  if (std::strlen(text) == 0) {
    return;
  }

  int screenX = 0, screenY = -20;

  this->ToScreen(screenX, screenY);

  g_modeMgr.currentMode->ShowTooltip(text, screenX, screenY, -1, false, true);
}

// OFFSET: 0x00892040
// FUNCTION: fn_11462
void UIItemMoveInfo::OnMouseLeave() {
  g_windowMgr.ShowWindowById(WID_ROUNDBOXTOOLTIPWND, 0);
  this->Invalidate();
}

// OFFSET: 0x0087B550
// FUNCTION: fn_11242
void UIComboBox::Configure(int x, int y, int width, int height, unsigned char value) {
  this->transparent = value;
  UIWindow::Resize(width, height);
  this->Move(x, y);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x008974A0
// FUNCTION: fn_11528
void UIComboBox::Resize(int width, int height) {
  UIListBox::Resize(width, height);
  if (this->verticalOverflow) {
    this->topLine = 0;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Move(width - 13, 0);
    this->verticalBar->Invalidate();
  } else {
    this->topLine = 0;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Move(width - 13, 0);
  }
}

// OFFSET: 0x00885240
// FUNCTION: fn_11317
void UIComboBox::OnCreate(int width, int height) {
  UIListBox::OnCreate(width, height);
}

// OFFSET: 0x008970F0
// FUNCTION: fn_11524
void UIChatHisBox::Resize(int width, int height, bool flag) {
  const int oldWidth = this->geometry.width;
  this->Resize(width, height);
  if (oldWidth != this->geometry.width && flag) {
    this->RebuildHistory();
  }
}

// OFFSET: 0x00897370
// FUNCTION: fn_11526
void UIChatHisBox3::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->verticalBar->Resize(9, height);
  this->verticalBar->Move(width - 10, 0);
  this->horizontalBar->Resize(width - 10, 9);
  this->horizontalBar->Move(0, height - 10);
  this->Refresh();
}

// OFFSET: 0x00897120
// FUNCTION: fn_45599
void UITVTextButton::ResizeToTextClipped(int width, int height) {
  if (width != this->geometry.width && std::strcmp(this->label.c_str(), "") != 0) {
    this->displayText = this->label;
    if (this->geometry.width > width) {
      this->displayText = this->ClipTextToWidth(this->label.c_str(), width - 2, this->m_fontFamily, this->m_fontHeight, this->m_outlined);
      this->UIWindow::Resize(this->m_border ? width + 2 : width, height);
    } else {
      width = this->TextWidth(this->label.c_str(), 0, this->m_fontFamily, this->m_fontHeight, this->m_outlined, 0) + 2;
      this->UIWindow::Resize(this->m_border ? width + 2 : width, height);
    }
  }
}

// OFFSET: 0x008978A0
// FUNCTION: fn_11536
void UITVTextButton::ResizeToText() {
  if (std::strcmp(this->label.c_str(), "") == 0) {
    return;
  }

  this->displayText = this->label;
  const int width =
    this->TextWidth(this->label.c_str(), 0, this->m_fontFamily, this->m_fontHeight, this->m_outlined, 0);
  int resizedWidth = width + 2;
  int resizedHeight = this->m_fontHeight + 2;
  if (this->m_border) {
    resizedWidth += 2;
    resizedHeight += 2;
  }
  UIWindow::Resize(resizedWidth, resizedHeight);
}

// OFFSET: 0x00897960
// FUNCTION: fn_11537
void UITextButton::ResizeToText() {
  if (std::strcmp(this->label.c_str(), "") == 0) {
    return;
  }

  this->m_text = this->label;
  const int width = this->TextWidth(this->label.c_str(), 0, this->m_family, this->m_height, this->m_outline, 0);
  UIWindow::Resize(width + 2, this->m_height + 2);
}

// OFFSET: 0x00897230
// FUNCTION: fn_11525
void UITextButton::ResizeToTextClipped(int width, int height) {
  if (std::strcmp(this->label.c_str(), "") == 0) {
    return;
  }

  this->ResizeToText();
  if (this->geometry.width > width) {
    this->m_text = this->ClipTextToWidth(this->label.c_str(), width, this->m_family, this->m_height, this->m_outline);
    UIWindow::Resize(width, height);
  }
}

// OFFSET: 0x00897A50
// FUNCTION: fn_11539
void UITabControl::FitToTabs() {
  if (this->layout != 0 && this->layout != 2) {
    this->Resize(this->TabOffset(static_cast<int>(this->labels.size())) + 1, this->tabHeight + 1);
  } else {
    this->Resize(this->tabHeight + 1, this->TabOffset(static_cast<int>(this->labels.size())) + 1);
  }

  this->Invalidate();
}

// OFFSET: 0x00897BE0
// FUNCTION: fn_11540
int TableBox::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x008984E0
// FUNCTION: fn_11547
int UIComboBoxV2Wnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND: {
    if (argument1 != 273) {
      return 0;
    }

    this->Resize(
      this->geometry.width, this->geometry.height > this->openButton->geometry.height ? this->openButton->geometry.height
                                                                                      : this->openButton->geometry.height + this->list->geometry.height
    );

    if (this->parent) {
      this->parent->Invalidate();
    }

    this->Invalidate();
    return 0;
  }

  case UM_COMBOBOX_SELECTED:
    if (g_windowMgr.WindowPolicy(3, this->parent->geometry.id) == 0) {
      return 0;
    }

    this->SendMsg(nullptr, UM_COMMAND, ID_OPEN_MEMBER_POS_COMBO, 0, 0, 0);
    this->selected = argument1;

    if (this->parent) {
      this->parent->SendMsg(this, UM_COMBOBOX_SELECTED, argument1, 0, 0, 0);
    }

    this->Invalidate();
    return 0;

  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x00898730
// FUNCTION: fn_11550
int UIImgMenu::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_SETINFO: {
    this->horizontal = argument1;
    this->count = argument2;
    std::string name(reinterpret_cast<const char*>(argument3));
    this->bitmapName = name + ".bmp";
    this->baseName = name;
    this->pressedItems = new bool[this->count];
    this->disabledItems = new bool[this->count];

    for (int index = 0; index < this->count; ++index) {
      this->pressedItems[index] = false;
      this->disabledItems[index] = false;
    }

    this->Invalidate();
    break;
  }

  case UM_SETID:
    this->geometry.id = argument1;
    break;

  case UM_SET_CALLER_WID:
    this->callerWindowId = argument1;
    break;

  case UM_SET_PRESSED:
    if (argument2) {
      this->pressedItems[argument1 - 1] = true;
    } else {
      this->pressedItems[argument1 - 1] = false;
    }
    break;

  case UM_SET_DISABLE:
    if (argument2) {
      this->disabledItems[argument1 - 1] = true;
    } else {
      this->disabledItems[argument1 - 1] = false;
    }
    break;

  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  return 0;
}

// OFFSET: 0x00897BF0
// FUNCTION: fn_11541
int UIBmpRadioBtn::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t, std::intptr_t, std::intptr_t) {
  if (message == UM_SETSTATE) {
    this->geometry.state = argument1;
    this->Invalidate();
  }
  return 0;
}

// OFFSET: 0x00892060
// FUNCTION: fn_11463
void UIComboBox::OnMouseMove(int x, int y) {
  const int previous = this->selected;
  this->selected = this->LineAt(x, y);

  if (previous != this->selected) {
    this->Invalidate();
  }
}

// OFFSET: 0x00892100
// FUNCTION: fn_11465
void UIComboBoxID::OnMouseMove(int x, int y) {
  const int previous = this->selected;
  int line;

  if (x < 0 || y < 0 || x >= this->geometry.width || y >= this->geometry.height) {
    line = -1;
  } else {
    const int index = y / this->lineHeight + this->topLine;
    line = index >= 0 && static_cast<unsigned>(index) < this->lines.size() ? index : -1;
  }

  this->selected = line;

  if (previous != line) {
    this->Invalidate();
  }
}

// OFFSET: 0x00892160
// FUNCTION: fn_11466
void UIImgMenu::OnMouseMove(int x, int y) {
  this->OnMouseHover(x, y);
}

// OFFSET: 0x00892170
// FUNCTION: fn_11467
void UIItemStoreComboBox::OnMouseMove(int x, int y) {
  const int previous = this->selected;
  int line;

  if (x < 0 || y < 0 || x >= this->geometry.width || y >= this->geometry.height) {
    line = -1;
  } else {
    const int index = y / this->lineHeight + this->topLine;
    line = index >= 0 && static_cast<unsigned>(index) < this->lines.size() ? index : -1;
  }

  this->selected = line;

  if (previous != line) {
    this->Invalidate();
  }
}

// OFFSET: 0x00892340
// FUNCTION: fn_11469
void UITVTextButton::OnMouseMove(int x, int y) {
  if (this->m_disabled != 0) {
    return;
  }

  if (x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height) {
    if (this->geometry.state != BUTTON_STATE_HOVER) {
      this->geometry.state = BUTTON_STATE_HOVER;

      if (this->parent && this->mousePressed == 0) {
        this->parent->SendMsg(this, UM_MOUSE_HOVER_BTN, this->m_value, 0, 0, 0);
      }
    }
  } else if (this->geometry.state != BUTTON_STATE_NORMAL) {
    this->geometry.state = BUTTON_STATE_NORMAL;
    this->Invalidate();
    this->drawBackground = 0;
    this->highlighted = 0;
  }
}

// OFFSET: 0x008923D0
// FUNCTION: fn_11470
void UITabControl::OnMouseMove(int x, int y) {
  if (g_windowMgr.Capture() != this) {
    return;
  }

  if ((this->dragX == 0 && this->dragY == 0) || this->dragX - x > 5 || this->dragY - y > 5) {
    if (this->parent) {
      this->parent->SendMsg(this, UM_DETACH_CHAT_TAB, this->activeTabIndex, 0, 0, 0);
    }

    this->dragX = x;
    this->dragY = y;
  }
}

// OFFSET: 0x00892520
// FUNCTION: fn_11472
void UITreeView::OnMouseMove(int x, int y) {
  this->mouseInside = x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height;
}

// OFFSET: 0x00892560
// FUNCTION: fn_11473
void UIImgMenu::ResetCursor(int, int) {
  g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
}

// OFFSET: 0x008925A0
// FUNCTION: fn_11475
void UIString::ResetCursor(int, int) {
  if (!this->link.empty() || !this->image.empty()) {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
  }
}

// OFFSET: 0x0086EA50
// FUNCTION: fn_11080
UIString::UIString() : UIWindow(0), enabled(1), red(0), green(0), blue(0) {
  this->link.clear();
  this->image.clear();
  this->fontName.clear();
  this->text.clear();
}

// OFFSET: 0x008925D0
// FUNCTION: fn_11476
void UITVTextButton::ResetCursor(int x, int y) {
  if (this->m_disabled != 0) {
    UIWindow::ResetCursor(x, y);
  } else {
    g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_DEFAULT);
  }
}

// OFFSET: 0x00892600
// FUNCTION: fn_11477
void UIEditCtrl_Currency::OnProcess() {
  if (this->formattedLength == this->text.size()) {
    return;
  }

  int anchor;
  int cursor;
  g_serverLanguage->Selection(anchor, cursor);

  std::string digits = this->text;
  int index = 0;
  int separators = 0;

  for (auto it = digits.begin(); it != digits.end(); ++it) {
    if (this->text[index] == ',' && anchor > index) {
      ++separators;
    }

    if (*it < '0' || *it > '9') {
      it = digits.erase(it);

      if (it == digits.end()) {
        break;
      }
    }
    ++index;
  }

  char formatted[260];
  std::memset(formatted, 0, sizeof(formatted));
  FormatGroupedInteger(_atoi64(digits.c_str()), formatted, sizeof(formatted));
  this->text = formatted;
  this->Trim();

  g_serverLanguage->ResetInput();
  g_serverLanguage->ReplaceInput(this->text.c_str());

  const int length = static_cast<int>(this->text.size());
  const int totalSeparators = length / 4;
  const int anchorCount = totalSeparators - (length - anchor) / 4;
  const int cursorCount = totalSeparators - (length - cursor) / 4;
  anchor += anchorCount - separators;
  cursor += cursorCount - separators;

  if (digits.empty()) {
    cursor = 1;
    anchor = 1;
  }

  g_serverLanguage->Select(anchor, cursor);
  this->formattedLength = this->text.size();
  this->Invalidate();
}

// OFFSET: 0x00892910
// FUNCTION: fn_11478
void UISlotBmpButton::OnProcess() {
  ++this->m_animationTick;

  if (this->m_animationTick / this->m_frameInterval > 7) {
    this->m_animationTick = 0;
  }
}

// OFFSET: 0x00892940
// FUNCTION: fn_11479
void UIBasicItemCtrl::OnRBtnDown(int, int) {
  if (std::atoi(this->m_item.itemId.c_str()) > 0) {
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&this->m_item), 0, 0, 0);
  }
}

// OFFSET: 0x00892A10
// FUNCTION: fn_11481
void UIBitmapButton2::OnRBtnDown(int, int) {
  if (this->m_disabled == 0) {
    if (this->parent) {
      this->parent->SendMsg(this, UM_BMP_RBTN_UP, this->geometry.id, 0, 0, 0);
    }

    this->Invalidate();
  }
}

// OFFSET: 0x00892A50
// FUNCTION: fn_11482
void UIMemberListBox::OnRBtnDown(int x, int y) {
  UIMemberListBox::OnLBtnDown(x, y);
}

// OFFSET: 0x00892A80
// FUNCTION: fn_11483
void UISlotBmpButton::OnRBtnDown(int, int) {
  if (this->parent) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, 226, 0, 0);
  }
}

// OFFSET: 0x00892AB0
// FUNCTION: fn_11484
void UIStaticItem::OnRBtnDown(int, int) {
  g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&this->m_item), 0, 0, 0);
}

// OFFSET: 0x00892AE0
// FUNCTION: fn_11485
void UITVBitmapButton::OnRBtnDown(int, int) {
  if (this->m_disabled == 0) {
    if (this->parent) {
      this->parent->SendMsg(this, UM_BMP_RBTN_UP, this->m_value, 0, 0, 0);
    }

    this->Invalidate();
  }
}

// OFFSET: 0x00892B20
// FUNCTION: fn_11486
void UITVTextButton::OnRBtnDown(int x, int y) {
  if (this->m_disabled == 0) {
    if (this->parent) {
      this->parent->SendMsg(this, UM_TEXT_RBTN_UP, this->m_value, x, y, 0);
    }

    this->Invalidate();
  }
}

// OFFSET: 0x00892BA0
// FUNCTION: fn_11488
void UIBitmapButton2::OnRBtnUp(int x, int y) {
  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;

    if (this->parent) {
      this->parent->SendMsg(this, UM_BMP_RBTN_UP, this->geometry.id, 0, 0, 0);
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x00882410
// FUNCTION: fn_11301
bool UIChatHisBox2::IsTransmitMouseInput() {
  return false;
}

// OFFSET: 0x0087B4B0
// FUNCTION: fn_11240
void UIChatHisBox2::Configure(int x, int y, int width, int height, unsigned char) {
  this->transparent = 0;
  UIWindow::Resize(width, height);
  this->Move(x, y);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x00892C20
// FUNCTION: fn_11489
void UIChatHisBox2::OnRBtnUp(int x, int y) {
  this->parent->OnRBtnUp(x + this->geometry.x, y + this->geometry.y);
}

// OFFSET: 0x00892C50
// FUNCTION: fn_11490
void UIMemberListBox::OnRBtnUp(int, int) {
  if (this->parent) {
    this->parent->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00892CA0
// FUNCTION: fn_11492
void UITVBitmapButton::OnRBtnUp(int x, int y) {
  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;

    if (this->parent) {
      this->parent->SendMsg(this, UM_BMP_RBTN_UP, this->m_value, 0, 0, 0);
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x00892D20
// FUNCTION: fn_11493
void UITVTextButton::OnRBtnUp(int x, int y) {
  if (this->m_disabled == 0) {
    if (this->parent) {
      this->parent->SendMsg(this, UM_TEXT_RBTN_UP, this->m_value, x, y, 0);
    }

    this->Invalidate();
  }
}

// OFFSET: 0x00892DE0
// FUNCTION: fn_11495
void UIComboBoxV2Wnd::OnWheel(int value) {
  int selected = this->selected + (0 > value ? 1 : -1);
  this->selected = selected;

  const int count = static_cast<int>(this->list->lines.size());
  if (count <= selected) {
    selected = count - 1;
    this->selected = selected;
  }

  if (selected < 0) {
    this->selected = 0;
    selected = 0;
  }

  if (this->parent) {
    this->parent->SendMsg(this, UM_COMBOBOX_SELECTED, selected, 0, 0, 0);
  }

  this->Invalidate();
}

// OFFSET: 0x0087A080
// FUNCTION: fn_11225
void UIListBoxID::Clear() {
  this->selected = -1;
  this->contentWidth = 0;
  this->horizontalOffset = 0;
  this->topLine = 0;
  this->verticalOverflow = 0;
  this->bottomMargin = 0;
  this->lines.clear();
}

// OFFSET: 0x008977C0
// FUNCTION: fn_11534
void UIListBoxID::Resize(int width, int height) {
  constexpr int scrollbarThickness = 12;
  constexpr int scrollbarInset = scrollbarThickness + 1;
  UIWindow::Resize(width, height);
  this->verticalBar->Resize(scrollbarThickness, height);
  this->verticalBar->Move(width - scrollbarInset, 0);
  this->horizontalBar->Resize(width - scrollbarInset, scrollbarThickness);
  this->horizontalBar->Move(0, height - scrollbarInset);
  this->Refresh();
}

// OFFSET: 0x00897630
// FUNCTION: fn_11531
void UIComboBoxID::Resize(int width, int height) {
  UIListBoxID::Resize(width, height);
  if (this->verticalOverflow != 0) {
    this->topLine = 0;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Move(width - 13, 0);
    this->verticalBar->Invalidate();
  } else {
    this->topLine = 0;
    this->verticalBar->position = this->topLine;
    this->verticalBar->Move(width - 13, 0);
  }
}

// OFFSET: 0x00892EE0
// FUNCTION: fn_11498
void UIListBoxID::OnWheel(int value) {
  if (this->verticalOverflow != 0) {
    if (value < 0) {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, 3, 0, 0, 0);
    } else {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, -3, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00892F50
// FUNCTION: fn_11501
void UITreeView::OnWheel(int value) {
  if (this->verticalOverflow != 0) {
    if (value < 0) {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, 3, 0, 0, 0);
    } else {
      this->SendMsg(this->verticalBar, UM_SCROLLVERT, -3, 0, 0, 0);
    }
  }
}

// OFFSET: 0x008861E0
// FUNCTION: fn_11324
void UIItemStoreComboBox::OnCreate(int width, int height) {
  this->UIListBoxEx::OnCreate(width, height);
  this->lineHeight = 15;
}

// OFFSET: 0x00897A10
// FUNCTION: fn_11538
void UITreeView::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->verticalBar->Move(this->geometry.width - 10, 0);
  this->verticalBar->Resize(this->verticalBar->geometry.width, height);
  this->UpdateScrollBar();
}

// OFFSET: 0x00892F90
// FUNCTION: fn_11502
void UITabControl::FillTab(int index, int x, int y, int width, int height, std::uint32_t color) {
  if (this->skipTabFill != 0) {
    return;
  }

  const std::uint32_t tabColor = this->colors[index];

  if (tabColor != 0xFFFFFFFFu) {
    color = tabColor;
  }

  if (this->layout == 1) {
    this->FillRegion(x + 1, y + 1, width - 2, height - 1, color);
  } else if (this->layout == 3) {
    this->FillRegion(x + 1, y, width - 2, height - 1, color);
  } else if (this->layout == 0) {
    this->FillRegion(x + 1, y + 1, width - 1, height - 2, color);
  } else if (this->layout == 2) {
    this->FillRegion(x, y + 1, width - 1, height - 2, color);
  }
}

// OFFSET: 0x0088F100
// FUNCTION: fn_11386
void UIStaticItem::Paint() {
  char path[260];
  std::memset(path, 0, sizeof(path));
  g_session.IconPath(this->m_item.itemId.c_str(), path, this->m_item.identified);

  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
  if (!bitmap) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\item\\사과.bmp")));
    if (!bitmap) {
      return;
    }
  }

  this->DrawBitmap(0, 0, bitmap, true);
}

// OFFSET: 0x0088F5C0
// FUNCTION: fn_11389
void UITVTextButton::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);

  if (this->parent) {
    this->parent->Invalidate();
  }

  const int inset = this->m_border != 0;

  if (this->drawBackground != 0) {
    if (this->m_border != 0) {
      this->DrawRoundedOutline(inset - 1, 0, this->geometry.width, this->geometry.height, this->m_borderColor);
    }

    if (this->m_fill != 0) {
      this->FillRegion(inset, 1, this->geometry.width - inset * 2, this->geometry.height - 2, this->m_fillColor);
    }
  }

  const int textX = inset + 1;
  std::uint32_t color = this->m_textColor;

  if (this->highlighted != 0) {
    color = this->m_highlightColor;
  }

  if (this->m_outlined != 0) {
    this->DrawOutlinedText(textX, 2, this->displayText.c_str(), 0, color, this->m_outlineColor, this->m_fontFamily, this->m_fontHeight, 1, 0);
  } else {
    this->DrawTextAt(textX, 2, this->displayText.c_str(), 0, this->m_fontFamily, this->m_fontHeight, color, 0, 0);
  }
}

// OFFSET: 0x0088FFB0
// FUNCTION: fn_11397
void UIBasicItemCtrl::OnLBtnDblClk(int, int) {
  this->m_item = ITEM_INFO(0);

  if (this->Root()) {
    this->Root()->Invalidate();
    this->Root()->InvalidateChildren();
  } else {
    this->Invalidate();
  }
}

// OFFSET: 0x00890080
// FUNCTION: fn_11398
void UIBasicSkillCtrl::OnLBtnDblClk(int, int) {
  this->m_skillId = -1;

  if (this->Root()) {
    this->Root()->Invalidate();
    this->Root()->InvalidateChildren();
  } else {
    this->Invalidate();
  }
}

// OFFSET: 0x00890150
// FUNCTION: fn_11400
void UIComboBox::OnLBtnDblClk(int, int) {
}

// OFFSET: 0x00890170
// FUNCTION: fn_11402
void UIComboBoxID::OnLBtnDblClk(int, int) {
}

// OFFSET: 0x008902A0
// FUNCTION: fn_11408
void UISlotBmpButton::OnLBtnDblClk(int x, int y) {
  UIBitmapButton::OnLBtnDblClk(x, y);

  if (this->parent) {
    this->parent->SendMsg(this, UM_COMMAND, ID_OK, 0, 0, 0);
  }
}

// OFFSET: 0x008902E0
// FUNCTION: fn_11409
void UITVTextButton::OnLBtnDblClk(int x, int y) {
  if (this->m_disabled != 0) {
    return;
  }

  this->geometry.state = BUTTON_STATE_HOVER;

  if (this->parent) {
    this->parent->SendMsg(this, UM_TEXT_LBTN_DblClk, this->m_value, x, y, 0);
  }

  this->Invalidate();
}

// OFFSET: 0x00890400
// FUNCTION: fn_11411
void UIBmpRadioBtn::OnLBtnDown(int, int) {
  if (this->parent) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->m_value, 0, 0);
  }
}

// OFFSET: 0x00890450
// FUNCTION: fn_11413
void UIComboBox::OnLBtnDown(int, int) {
}

// OFFSET: 0x00890470
// FUNCTION: fn_11415
void UIComboBoxID::OnLBtnDown(int, int) {
}

// OFFSET: 0x008905F0
// FUNCTION: fn_11420
void UIListBoxID::OnLBtnDown(int x, int y) {
  int line;

  if (x < 0 || y < 0 || x >= this->geometry.width || y >= this->geometry.height) {
    line = -1;
  } else {
    const int index = y / this->lineHeight + this->topLine;
    line = index >= 0 && static_cast<unsigned>(index) < this->lines.size() ? index : -1;
  }

  this->selected = line;
  this->Invalidate();
}

// OFFSET: 0x00890640
// FUNCTION: fn_11421
void UIListBoxNavi::OnLBtnDown(int x, int y) {
  if (g_replayAnimationScaling != 0) {
    return;
  }

  this->selected = this->LineAt(x, y);

  if (this->selected != -1) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->selected, 0, 0);
  }

  this->Invalidate();
}

// OFFSET: 0x00890690
// FUNCTION: fn_11422
void UIMemberListBox::OnLBtnDown(int x, int y) {
  this->selected = this->LineAt(x, y);
  this->Invalidate();
}

// OFFSET: 0x008908A0
// FUNCTION: fn_11426
void UISlotBmpButton::OnLBtnDown(int x, int y) {
  UIBitmapButton::OnLBtnDown(x, y);

  if (this->parent) {
    this->parent->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, 0, 0, 0);
  }
}

// OFFSET: 0x008908F0
// FUNCTION: fn_11427
void UITVTextButton::OnLBtnDown(int, int) {
  if (this->m_disabled != 0) {
    return;
  }

  this->geometry.state = BUTTON_STATE_PRESSED;
  this->Invalidate();

  if (this->parent) {
    this->parent->SendMsg(this, UM_BEGIN_DRAG_BTN, this->m_value, 0, 0, 0);
    this->mousePressed = 1;
  }
}

// OFFSET: 0x00890940
// FUNCTION: fn_11428
void UITabControl::OnLBtnDown(int x, int y) {
  const int index = this->TabAt(x, y);

  if (index == -1) {
    return;
  }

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
  g_windowMgr.SetCapture(this);
}

// OFFSET: 0x00890A00
// FUNCTION: fn_11430
void UITreeView::OnLBtnDown(int x, int y) {
  if (this->parent) {
    this->parent->OnLBtnDown(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x00890A30
// FUNCTION: fn_11431
void UIBitmapButton2::OnLBtnUp(int x, int y) {
  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;

    if (this->parent) {
      this->parent->SendMsg(this, UM_BMP_LBTN_UP, this->geometry.id, 0, 0, 0);
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x00890DA0
// FUNCTION: fn_11437
void UIComboBoxV2Wnd::OnLBtnUp(int, int) {
  this->SendMsg(nullptr, UM_COMMAND, ID_OPEN_MEMBER_POS_COMBO, 0, 0, 0);
}

// OFFSET: 0x00890E30
// FUNCTION: fn_11439
void UIItemStoreComboBox::OnLBtnUp(int x, int y) {
  int line;

  if (x < 0 || y < 0 || x >= this->geometry.width || y >= this->geometry.height) {
    line = -1;
  } else {
    const int index = y / this->lineHeight + this->topLine;
    line = index >= 0 && static_cast<unsigned>(index) < this->lines.size() ? index : -1;
  }

  this->selected = line;

  if (this->parent) {
    this->parent->SendMsg(nullptr, UM_COMBOBOX_SELECTED, line, 0, 0, 0);
  }
}

// OFFSET: 0x00891050
// FUNCTION: fn_11442
void UITVBitmapButton::OnLBtnUp(int x, int y) {
  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;

    if (this->parent) {
      this->parent->SendMsg(this, UM_BMP_LBTN_UP, this->m_value, 0, 0, 0);
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x008910D0
// FUNCTION: fn_11443
void UITVTextButton::OnLBtnUp(int x, int y) {
  if (this->m_disabled != 0) {
    return;
  }

  if (this->parent) {
    if (this->mousePressed != 0) {
      this->parent->SendMsg(this, UM_TEXT_LBTN_UP, this->m_value, x, y, 0);
    } else {
      this->parent->SendMsg(this, UM_END_DRAG_BTN, this->m_value, 0, 0, 0);
    }

    this->mousePressed = 0;
  }

  this->Invalidate();
}

// OFFSET: 0x00891130
// FUNCTION: fn_11444
void UITabControl::OnLBtnUp(int, int) {
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x0088AD00
// FUNCTION: fn_11359
void UIINT64BarGraph::Paint() {
  if (this->m_maximum < this->m_current || this->m_maximum == 99999999) {
    return;
  }

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(26, 2, red, green, blue);
  this->ClearSurface((green & 255) << 16 | (green & 255) << 8 | (red & 255));
  g_skinInfo.PaletteChannels(30, 2, red, green, blue);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, (blue & 255) << 16 | (green & 255) << 8 | (red & 255));

  if (0 == this->m_maximum) {
    return;
  }

  const double ratio = static_cast<double>(this->m_current) / static_cast<double>(this->m_maximum);

  if (0.0 == ratio) {
    return;
  }

  g_skinInfo.PaletteChannels(2, 6, red, green, blue);

  if (this->m_plainColor == 0 && 25.0 > ratio * 100.0) {
    red = 255;
    green = 0;
    blue = 0;
  }

  this->FillRegion(
    1, 1, static_cast<int>((this->geometry.width - 2) * ratio), this->geometry.height - 2, (blue & 255) << 16 | (green & 255) << 8 | (red & 255)
  );
}

// OFFSET: 0x0088B070
// FUNCTION: fn_11361
void UIItemMoveInfo::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);

  if (this->parent) {
    this->parent->Invalidate();
  }

  if (this->m_outline != 0) {
    this->DrawOutlinedText(1, 1, this->m_text.c_str(), 0, this->m_color, this->m_outlineColor, this->m_family, this->m_height, 1, 0);
  } else {
    this->DrawTextAt(1, 1, this->m_text.c_str(), 0, this->m_family, this->m_height, this->m_color, 0, 0);
  }

  if (this->m_underline != 0) {
    this->FillRegion(0, this->geometry.height - 1, this->geometry.width, 1, this->m_color);
  }
}

// OFFSET: 0x0088B4E0
// FUNCTION: fn_11364
void UIItemTagButton::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);

  if (this->parent) {
    this->parent->Invalidate();
  }

  const int textY = this->textY;
  if (this->m_outline != 0) {
    this->DrawOutlinedText(1, textY, this->m_text.c_str(), 0, this->m_color, this->m_outlineColor, this->m_family, this->m_height, 1, 0);
  } else {
    this->DrawTextAt(1, textY, this->m_text.c_str(), 0, this->m_family, this->m_height, this->m_color, 0, 0);
  }

  if (this->m_underline != 0) {
    this->FillRegion(0, this->geometry.height - 1, this->geometry.width, 1, this->m_color);
  }
}

// OFFSET: 0x0088BFB0
// FUNCTION: fn_11369
void UIListBoxNavi::Paint() {
  if (this->transparent != 0) {
    this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);

    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface(RGB(this->backgroundRed, this->backgroundGreen, this->backgroundBlue));
  }

  const int first = this->topLine;
  const int limit = ((this->geometry.height / this->lineHeight - this->bottomMargin) + first);
  const int end = static_cast<int>(std::min(static_cast<unsigned>(limit), this->lines.size()));
  std::uint32_t color = 0;

  for (int index = first; index < end; ++index) {
    const int row = (index - first);

    if (this->lineColors[index] == 1) {
      color = this->defaultLineColor;
    }

    if (index == this->selected) {
      this->FillRegion(0, (row * this->lineHeight), this->geometry.width, (this->lineHeight - 1), this->selectionColor);
    }

    const int x = (3 - this->horizontalOffset);
    const int y = (row * this->lineHeight);
    this->DrawColoredText(x, y, this->lines[index].c_str(), this->lines[index].size(), color, TEXT_FONT_FAMILY_DEFAULT, 12, false);

    if (this->lineColors[index] == 1) {
      color = 0;
    }
  }
}

// OFFSET: 0x0088B4A0
// FUNCTION: fn_11363
void UIItemStoreComboBoxWnd::Paint() {
  auto* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\bg_setting.bmp")));
  this->DrawBitmap(0, this->geometry.height - background->image.height, background, false);
}

// OFFSET: 0x00884700
// FUNCTION: fn_11308
void UIImgMenu::Move(int x, int y) {
  UIWindow::Move(x, y);
}

// OFFSET: 0x00899A20
// FUNCTION: fn_11558
int UIString::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x009B4EF0
// FUNCTION: fn_13834
const std::string& UITextButton::GetLine(std::size_t index) const {
  try {
    return this->m_lines.at(index);
  } catch (...) {
    return g_emptyString;
  }
}

// OFFSET: 0x0086E410
// FUNCTION: fn_11070
UIScrollBar2::UIScrollBar2() : UIScrollBar() {
  this->arrowLength = 10;
}

// OFFSET: 0x0086E470
// FUNCTION: fn_11071
UIScrollBar3::UIScrollBar3() : UIScrollBar() {
  this->arrowLength = 9;
}

// OFFSET: 0x0088D750
// FUNCTION: fn_11378
void UIScrollBar2::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  if (this->maximum == 0) {
    return;
  }

  std::string path = "유저인터페이스\\basic_interface\\";
  switch (this->vertical) {
  case SCROLLBAR_VERTICAL: {
    this->FillRegion(0, 11, 10, this->geometry.height - 21, 0);
    if (this->state == SCROLLBAR_STATE_UP_HOVER) {
      this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_up.bmp").c_str()))), false);
    } else if (this->state == SCROLLBAR_STATE_UP_PRESSED) {
      this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_up.bmp").c_str()))), false);
    } else {
      this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_up.bmp").c_str()))), false);
    }

    const int thumb = this->ThumbOffset() + this->arrowLength;
    this->FillRegion(0, thumb + 1, 10, this->ThumbLength() - 1, 0xAFAAA5);
    if (this->state == SCROLLBAR_STATE_DOWN_HOVER) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength - 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_down.bmp").c_str()))),
        false
      );
    } else if (this->state == SCROLLBAR_STATE_DOWN_PRESSED) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength - 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_down.bmp").c_str()))),
        false
      );
    } else {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength - 1, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_down.bmp").c_str()))),
        false
      );
    }
    break;
  }
  }
}

// OFFSET: 0x0088DBF0
// FUNCTION: fn_11379
void UIScrollBar3::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  if (this->maximum == 0) {
    return;
  }

  std::string path = "유저인터페이스\\basic_interface\\";
  switch (this->vertical) {
  case SCROLLBAR_VERTICAL: {
    this->FillRegion(0, 10, 9, this->geometry.height - 20, 0xF1F1F1);
    if (this->state == SCROLLBAR_STATE_UP_HOVER) {
      this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_up1.bmp").c_str()))), false);
    } else if (this->state == SCROLLBAR_STATE_UP_PRESSED) {
      this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_up1.bmp").c_str()))), false);
    } else {
      this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_up1.bmp").c_str()))), false);
    }

    int thumb = this->ThumbOffset() + this->arrowLength;
    if (thumb < 9) {
      thumb = 9;
    }

    int length = this->ThumbLength();
    if (length > this->geometry.height - 20) {
      length = 1;
    }

    this->FillRegion(0, thumb + 1, 9, length - 1, 0xE9E9E9);
    if (this->state == SCROLLBAR_STATE_DOWN_HOVER) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_down1.bmp").c_str()))),
        false
      );
    } else if (this->state == SCROLLBAR_STATE_DOWN_PRESSED) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_down1.bmp").c_str()))),
        false
      );
    } else {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "dialscr_down1.bmp").c_str()))),
        false
      );
    }
    break;
  }
  }

  this->minimumThumb = 0;
}

// OFFSET: 0x0088E0B0
// FUNCTION: fn_11380
void UIScrollBar4::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  if (this->maximum == 0) {
    return;
  }

  std::string path = "유저인터페이스\\basic_interface\\";
  if (this->vertical == SCROLLBAR_HORIZONTAL) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "scrollbar.bmp").c_str()))), true);

    const int offset = this->ThumbOffset();
    this->DrawBitmap(offset, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((path + "scroll_bar.bmp").c_str()))), true);
  }

  this->minimumThumb = 0;
}

// OFFSET: 0x0088E730
// FUNCTION: fn_11382
void UIScrollBar_Custom::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  if (this->maximum == 0) {
    return;
  }

  switch (this->vertical) {
  case SCROLLBAR_VERTICAL: {
    int middle = 0;
    int top = 0;
    if (this->m_trackTop) {
      top = this->m_trackTop->image.height;
      this->DrawBitmap(0, 0, this->m_trackTop, false);
    }

    if (this->m_trackMiddle) {
      middle = this->m_trackMiddle->image.height;
      for (int index = 0; index < (this->geometry.height - top) / middle; ++index) {
        this->DrawBitmap(0, top + index * middle, this->m_trackMiddle, false);
      }
    }

    if (this->m_trackBottom && (this->geometry.height - top) % middle > 0) {
      this->DrawBitmap(0, this->geometry.height - this->m_trackBottom->image.height, this->m_trackBottom, false);
    }

    if (this->m_arrowUp) {
      this->DrawBitmap(0, 0, this->m_arrowUp, true);
    }

    if (this->m_arrowDown) {
      this->DrawBitmap(0, this->geometry.height - this->m_arrowDown->image.height, this->m_arrowDown, true);
    }

    int length = this->geometry.height;
    switch (this->vertical) {
    case SCROLLBAR_HORIZONTAL:
      length = this->geometry.width;
      break;
    case SCROLLBAR_VERTICAL:
      length = this->geometry.height;
      break;
    }
    const int thumb = this->arrowLength + ((length - 2 * this->arrowLength - this->ThumbLength()) * this->position) / this->maximum;
    const int thumbLength = this->ThumbLength();

    int thumbTop = 0;
    if (this->m_thumbTop) {
      thumbTop = this->m_thumbTop->image.height;
      this->DrawBitmap(0, thumb, this->m_thumbTop, true);
    }

    if (this->m_thumbMiddle) {
      const int step = this->m_thumbMiddle->image.height;
      for (int index = 0; index < (thumbLength - thumbTop) / step; ++index) {
        this->DrawBitmap(0, thumb + thumbTop + index * step, this->m_thumbMiddle, true);
      }
    }

    if (this->m_thumbBottom) {
      this->DrawBitmap(0, thumbLength - this->m_thumbBottom->image.height + thumb, this->m_thumbBottom, true);
    }
    break;
  }
  }
}

// OFFSET: 0x0088FE20
// FUNCTION: fn_11396
void UIZeroQuestScrollBar::Paint() {
  this->ClearSurface(0xFFD9C8B8);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, 0xFFFFFFFF);

  if (this->maximum == 0) {
    return;
  }

  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\UIRenewal\\questui\\btn_scroll_arrow_up.bmp"))), true);

  this->DrawBitmap(
    0, this->geometry.height - this->arrowLength,
    static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\UIRenewal\\questui\\btn_scroll_arrow_down.bmp"))), true
  );

  int extent = this->geometry.height;
  switch (this->vertical) {
  case SCROLLBAR_HORIZONTAL:
    extent = this->geometry.width;
    break;
  case SCROLLBAR_VERTICAL:
    extent = this->geometry.height;
    break;
  }
  int y = this->arrowLength + (this->position * (extent - this->arrowLength * 2 - this->ThumbLength())) / this->maximum;

  this->DrawBitmap(0, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\UIRenewal\\questui\\btn_scroll_thumb_up.bmp"))), true);

  const int bottom = y + this->ThumbLength() - 4;
  for (int row = y + 4; row < bottom; row += 4) {
    this->DrawBitmap(0, row, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\UIRenewal\\questui\\btn_scroll_thumb_mid.bmp"))), true);
  }

  this->DrawBitmap(0, bottom, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\UIRenewal\\questui\\btn_scroll_thumb_down.bmp"))), true);
}

// OFFSET: 0x00884DD0
// FUNCTION: fn_11313
void TableBox::OnCreate(int, int) {
}

// OFFSET: 0x00884DE0
// FUNCTION: fn_11314
void UIChatHisBox2::OnCreate(int width, int height) {
  auto* vertical = new UIScrollBar();
  this->verticalBar = vertical;
  const int verticalWidth = vertical->thickness;
  vertical->vertical = SCROLLBAR_VERTICAL;
  vertical->UIWindow::Resize(verticalWidth, height);
  vertical->Move(width - 13, 0);
  vertical->OnCreate(verticalWidth, height);
  vertical->OnSize(verticalWidth, height);
  this->AddChild(this->verticalBar);

  auto* horizontal = new UIScrollBar2();
  this->horizontalBar = horizontal;
  const int horizontalHeight = horizontal->thickness;
  horizontal->vertical = SCROLLBAR_HORIZONTAL;
  horizontal->UIWindow::Resize(width - 13, horizontalHeight);
  horizontal->Move(0, height - 13);
  horizontal->OnCreate(width - 13, horizontalHeight);
  horizontal->OnSize(width - 13, horizontalHeight);
  this->AddChild(this->horizontalBar);
}

// OFFSET: 0x00884F40
// FUNCTION: fn_11315
void UIChatHisBox3::OnCreate(int width, int height) {
  auto* vertical = new UIScrollBar3();
  this->verticalBar = vertical;
  const int verticalWidth = vertical->thickness;
  vertical->vertical = SCROLLBAR_VERTICAL;
  vertical->UIWindow::Resize(verticalWidth, height);
  vertical->Move(width - 10, 0);
  vertical->OnCreate(verticalWidth, height);
  vertical->OnSize(verticalWidth, height);
  this->AddChild(this->verticalBar);

  auto* horizontal = new UIScrollBar3();
  this->horizontalBar = horizontal;
  const int horizontalHeight = horizontal->thickness;
  horizontal->vertical = SCROLLBAR_HORIZONTAL;
  horizontal->UIWindow::Resize(width - 10, horizontalHeight);
  horizontal->Move(0, height - 10);
  horizontal->OnCreate(width - 10, horizontalHeight);
  horizontal->OnSize(width - 10, horizontalHeight);
  this->AddChild(this->horizontalBar);
}

// OFFSET: 0x008850C0
// FUNCTION: fn_11316
void UIChatHisBox::OnCreate(int width, int height) {
  auto* vertical = new UIScrollBar2();
  this->verticalBar = vertical;
  const int verticalWidth = vertical->thickness;
  vertical->vertical = SCROLLBAR_VERTICAL;
  vertical->UIWindow::Resize(verticalWidth, height);
  vertical->Move(width - 13, 0);
  vertical->OnCreate(verticalWidth, height);
  vertical->OnSize(verticalWidth, height);
  this->AddChild(this->verticalBar);

  auto* horizontal = new UIScrollBar2();
  this->horizontalBar = horizontal;
  const int horizontalHeight = horizontal->thickness;
  horizontal->vertical = SCROLLBAR_HORIZONTAL;
  horizontal->UIWindow::Resize(width - 13, horizontalHeight);
  horizontal->Move(0, height - 13);
  horizontal->OnCreate(width - 13, horizontalHeight);
  horizontal->OnSize(width - 13, horizontalHeight);
  this->AddChild(this->horizontalBar);
}

// OFFSET: 0x0088C530
// FUNCTION: fn_11371
void UIMemberListBox::Paint() {
  this->ClearSurface(RGB(this->backgroundRed, this->backgroundGreen, this->backgroundBlue));

  const int first = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + first), this->lines.size());

  for (int index = first; index < static_cast<int>(end); ++index) {
    const int row = index - first;
    if (index == this->selected) {
      this->FillRegion(0, row * this->lineHeight + 1, this->geometry.width, this->lineHeight, 0xC8C832);
    }

    this->DrawTextAt(2, this->lineHeight * row + 3, this->lines[index].c_str(), 0, 0, 12, this->lineColors[index], 0, 0
    );
  }
}

// OFFSET: 0x0087EEC0
// FUNCTION: fn_45583
void UIBasicItemCtrl::DrawItemBackground(int x, int y) {
  const char* name = std::atoi(this->m_item.itemId.c_str()) <= 0 || this->m_item.itemIndex > 0
    ? "유저인터페이스\\basic_interface\\itemwin_mid.bmp"
    : "유저인터페이스\\ExMacro\\no_item.bmp";
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
  this->DrawBitmap(x, y, bitmap, false);
}

// OFFSET: 0x00888C10
// FUNCTION: fn_11343
void UIBasicItemCtrl::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  this->DrawItemBackground(0, 0);
  this->DrawItemIcon(4, 0, 0, false);
}

// OFFSET: 0x00888C90
// FUNCTION: fn_11344
void UIBasicSkillCtrl::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  bool drawn = false;
  if (this->m_skillId >= 0) {
    CSkillInfo skill = g_session.LookupSkill(static_cast<std::uint32_t>(this->m_skillId));
    if (skill.available != 0) {
      drawn = true;
      if (this->m_level > 0) {
        skill.level = this->m_level;
      }

      char text[1024];
      g_session.ItemBitmapPath(skill.name, text);
      auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(text)));
      this->DrawBitmap(0, 0, bitmap, true);
      if (skill.level != 0) {
        std::sprintf(text, "%d", skill.level);
        const int x = this->geometry.width - this->TextWidth(text, 0, 0, 11, 0, 0) - 1;
        this->DrawTextAt(x + 1, 15, text, 0, 0, 11, 0xFFFFFF, 0, 0);
        this->DrawTextAt(x - 1, 15, text, 0, 0, 11, 0xFFFFFF, 0, 0);
        this->DrawTextAt(x, 16, text, 0, 0, 11, 0xFFFFFF, 0, 0);
        this->DrawTextAt(x, 14, text, 0, 0, 11, 0xFFFFFF, 0, 0);
        this->DrawTextAt(x, 15, text, 0, 0, 11, 0, 0, 0);
      }
    }
  }

  if (!drawn) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\no_skill.bmp"))), false);
  }
}

// OFFSET: 0x00888EA0
// FUNCTION: fn_11345
void UIBmpRadioBtn::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  CBitmapRes* bitmap;
  if (this->m_disabled == true) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_disabledName.c_str())));
  } else if (this->geometry.state == 1) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_pressedName.c_str())));
  } else if (this->m_hovered == true) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_hoverName.c_str())));
  } else {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_normalName.c_str())));
  }

  this->DrawBitmap(0, 0, bitmap, false);
  if (this->m_label.size() == 0) {
    return;
  }

  if (this->m_disabled == true) {
    const auto it = std::find_if(this->m_texts.begin(), this->m_texts.end(), [](const auto& text) { return text.id == 3; });
    if (it != this->m_texts.end()) {
      if (it->drawShadow == true) {
        this->DrawTextAt(it->x, it->y, this->m_label.c_str(), 0, 0, it->height, 0xE2E2E2, 0, 0);
      }
      this->DrawTextAt(it->x + 1, it->y + 1, this->m_label.c_str(), 0, 0, it->height, it->color, it->bold, 0);
    } else {
      const int x = static_cast<int>((this->geometry.width - this->TextWidth(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      const int y = static_cast<int>((this->geometry.height - this->TextHeight(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      this->DrawTextAt(x, y, this->m_label.c_str(), 0, 0, 12, 0xE2E2E2, 0, 0);
      this->DrawTextAt(x + 1, y + 1, this->m_label.c_str(), 0, 0, 12, 0x6F6F6F, 0, 0);
    }
  } else if (this->geometry.state == 1) {
    const auto it = std::find_if(this->m_texts.begin(), this->m_texts.end(), [](const auto& text) { return text.id == 2; });
    if (it != this->m_texts.end()) {
      if (it->drawShadow == true) {
        this->DrawTextAt(it->x, it->y, this->m_label.c_str(), 0, 0, it->height, 0xFFFFFF, it->bold, 0);
      }
      this->DrawTextAt(it->x + 1, it->y + 1, this->m_label.c_str(), 0, 0, it->height, it->color, it->bold, 0);
    } else {
      const int x = static_cast<int>((this->geometry.width - this->TextWidth(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      const int y = static_cast<int>((this->geometry.height - this->TextHeight(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      this->DrawTextAt(x, y, this->m_label.c_str(), 0, 0, 12, 0xFFFFFF, 0, 0);
      this->DrawTextAt(x + 1, y + 1, this->m_label.c_str(), 0, 0, 12, 0, 0, 0);
    }
  } else if (this->m_hovered == true) {
    const auto it = std::find_if(this->m_texts.begin(), this->m_texts.end(), [](const auto& text) { return text.id == 1; });
    if (it != this->m_texts.end()) {
      if (it->drawShadow == true) {
        this->DrawTextAt(it->x + 1, it->y + 1, this->m_label.c_str(), 0, 0, it->height, 0xC7A796, it->bold, 0);
      }
      this->DrawTextAt(it->x, it->y, this->m_label.c_str(), 0, 0, it->height, it->color, it->bold, 0);
    } else {
      const int x = static_cast<int>((this->geometry.width - this->TextWidth(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      const int y = static_cast<int>((this->geometry.height - this->TextHeight(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      this->DrawTextAt(x + 1, y + 1, this->m_label.c_str(), 0, 0, 12, 0xC7A796, 0, 0);
      this->DrawTextAt(x, y, this->m_label.c_str(), 0, 0, 12, 0, 0, 0);
    }
  } else {
    const auto it = std::find_if(this->m_texts.begin(), this->m_texts.end(), [](const auto& text) { return text.id == 0; });
    if (it != this->m_texts.end()) {
      if (it->drawShadow == true) {
        this->DrawTextAt(it->x + 1, it->y + 1, this->m_label.c_str(), 0, 0, it->height, 0xD7D7D7, it->bold, 0);
      }
      this->DrawTextAt(it->x, it->y, this->m_label.c_str(), 0, 0, it->height, it->color, it->bold, 0);
    } else {
      const int x = static_cast<int>((this->geometry.width - this->TextWidth(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      const int y = static_cast<int>((this->geometry.height - this->TextHeight(this->m_label.c_str(), 0, 0, 12, 0, 0)) * 0.5);
      this->DrawTextAt(x + 1, y + 1, this->m_label.c_str(), 0, 0, 12, 0xD7D7D7, 0, 0);
      this->DrawTextAt(x, y, this->m_label.c_str(), 0, 0, 12, 0, 0, 0);
    }
  }
}

// OFFSET: 0x008894A0
// FUNCTION: fn_11346
void UICaptchaImage::Paint() {
  this->DrawBitmap(0, 0, &this->m_bitmap, true);
}

// OFFSET: 0x00889900
// FUNCTION: fn_11350
void UIComboBox::Paint() {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(6, 6, red, green, blue);
  this->ClearSurface(RGB(red, green, blue));
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, RGB(red, green, blue));

  auto* leftUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_lu.bmp")));
  this->DrawBitmap(0, 0, leftUp, false);
  auto* leftDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ld.bmp")));
  this->DrawBitmap(0, this->geometry.height - leftDown->image.height, leftDown, false);
  auto* rightUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ru.bmp")));
  this->DrawBitmap(this->geometry.width - rightUp->image.width, 0, rightUp, false);
  auto* rightDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_rd.bmp")));
  this->DrawBitmap(this->geometry.width - rightDown->image.width, this->geometry.height - rightDown->image.height, rightDown, false);

  const int first = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + first), this->lines.size());

  for (int index = first; index < static_cast<int>(end); ++index) {
    const int row = index - first;
    if (index == this->selected) {
      g_skinInfo.PaletteChannels(6, 2, red, green, blue);
      this->FillRegion(3, row * this->lineHeight + 1, this->geometry.width - 6, this->lineHeight - 2, RGB(red, green, blue));
    }

    this->DrawTextAt(3 - this->horizontalOffset, this->lineHeight * row + 2, this->lines[index].c_str(), 0, 0, 12, 0, 0, 0
    );
  }

  if (this->verticalOverflow != 0) {
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    this->FillRegion(this->geometry.width - 16, 0, 16, this->geometry.height, RGB(red, green, blue));
  }

  this->parent->Invalidate();
}

// OFFSET: 0x0088F1C0
// FUNCTION: fn_11387
void UIStaticItem_Illust::Paint() {
  const std::string path = "유저인터페이스\\collection\\" + std::string(this->m_item.ResourcePath()) + ".bmp";
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path.c_str())));
  if (!bitmap) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\collection\\사과.bmp")));
  }

  if (bitmap) {
    this->DrawBitmap(0, 0, bitmap, 1);
  }
}

// OFFSET: 0x0088F810
// FUNCTION: fn_11391
void UITableBox::Paint() {
  this->ClearSurface(0);
}

// OFFSET: 0x008906D0
// FUNCTION: fn_11424
void UIPackageBoxNameList::OnLBtnDown(int x, int y) {
  this->selected = this->LineAt(x, y);
  if (this->selected != -1) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->selected, 0, 0);
  }

  this->Invalidate();
}

// OFFSET: 0x00886AE0
// FUNCTION: fn_11328
void UIListBoxID::OnCreate(int width, int height) {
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

// OFFSET: 0x00887280
// FUNCTION: fn_11332
void UITableBox::OnCreate(int, int) {
}

// OFFSET: 0x008872B0
// FUNCTION: fn_11335
void UITreeView::OnCreate(int width, int height) {
  auto* vertical = new UIScrollBar3();
  this->verticalBar = vertical;
  const int verticalWidth = vertical->thickness;
  vertical->vertical = SCROLLBAR_VERTICAL;
  vertical->UIWindow::Resize(verticalWidth, height);
  vertical->Move((width - 10), 0);
  vertical->OnCreate(verticalWidth, height);
  vertical->OnSize(verticalWidth, height);
  this->AddChild(this->verticalBar);

  this->edit = new UIEditCtrl2();
  this->edit->SetSize(100, 19);
  this->edit->Move(-100, -100);
  this->AddChild(this->edit);
}

// OFFSET: 0x008873F0
// FUNCTION: fn_11336
void TableBox::Paint() {
  constexpr int borderInset = 1;
  const RECT rectangle = {borderInset, borderInset, this->geometry.width - borderInset, this->geometry.height - borderInset};
  this->FillSurface(this->borderColor, &rectangle);
}

// OFFSET: 0x008870B0
// FUNCTION: fn_11331
void UISlotBmpButton::OnCreate(int, int) {
  const std::string path = "유저인터페이스\\renewalparty\\";
  char name[256];
  std::sprintf(name, "%sicon_jobs_%d.bmp", path.c_str(), 0);
  this->icon = new UIStaticBitmap();
  this->icon->SetBitmap(name);
  this->icon->SetSize(this->icon->geometry.width, this->icon->geometry.height);
  this->icon->Move(118, 14);
  this->AddChild(this->icon);
}

// OFFSET: 0x00899BE0
// FUNCTION: fn_11560
int UITableBox::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x008805E0
// FUNCTION: fn_11276
int UIListBoxNavi::LineOffset() {
  return this->lineOffset;
}

// OFFSET: 0x0088AB70
// FUNCTION: fn_11356
void UIComboBoxV2Wnd::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);

  if (!this->text.empty()) {
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->text.c_str()))), false);
  }

  this->DrawTextAt(2, 3, this->SelectedText().c_str(), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x00880CC0
// FUNCTION: fn_11289
std::string UIComboBoxV2Wnd::SelectedText() {
  const int selected = this->selected;

  if (selected < 0 || static_cast<int>(this->list->lines.size()) <= selected) {
    return std::string();
  }

  int index = selected;
  return this->list->lines[index].text;
}

// OFFSET: 0x00880FF0
// FUNCTION: fn_11293
void UITreeView::HideNodes(std::list<UITreeNode*>& nodes) {
  if (static_cast<int>(nodes.size()) <= 0) {
    return;
  }

  for (std::list<UITreeNode*>::iterator it = nodes.begin(); it != nodes.end(); ++it) {
    if ((*it)->collapseButton) {
      (*it)->collapseButton->Move(-100, -100);
    }

    if ((*it)->expandButton) {
      (*it)->expandButton->Move(-100, -100);
    }

    (*it)->labelButton->Move(-100, -100);

    if (static_cast<int>((*it)->children.size()) > 0) {
      this->HideNodes((*it)->children);
    }
  }
}

// OFFSET: 0x00881110
// FUNCTION: fn_11296
void UITreeView::AddNodeButtons(UITreeNode* node, int id) {
  const char* names[] = {"battle_option_b.bmp", "wnd_mini_b.bmp", nullptr};
  std::string path = "유저인터페이스\\basic_interface\\";

  for (int index = 0; index < 2; ++index) {
    UITVBitmapButton* button = new UITVBitmapButton();
    button->SetBitmap((path + names[index]).c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((path + names[index]).c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((path + names[index]).c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(-100, -100);
    button->SetId(id);
    button->m_value = reinterpret_cast<int>(node);
    this->AddChild(button);

    const int buttonHeight = this->itemPadding + button->BitmapHeight();
    if (this->itemHeight < buttonHeight) {
      this->itemHeight = buttonHeight;
    }

    if (index == 0) {
      node->expandButton = button;
    } else {
      node->collapseButton = button;
    }
  }
}

// OFFSET: 0x008814C0
// FUNCTION: fn_11297
void UITreeView::AddNodeLabel(UITreeNode* node, int id) {
  UITVTextButton* button = new UITVTextButton();
  button->SetSize(1, 1);
  button->SetLabel(node->name);
  button->ResizeToText();
  button->Move(-100, -100);
  button->SetId(id);
  button->m_value = reinterpret_cast<int>(node);
  this->AddChild(button);

  const int height = this->itemPadding + button->geometry.height;
  if (this->itemHeight < height) {
    this->itemHeight = height;
  }

  node->labelButton = button;
}

// OFFSET: 0x0089E480
// FUNCTION: fn_11601
int UITextButton::GetLinesCount() const {
  return static_cast<int>(this->m_lines.size());
}

// OFFSET: 0x00884710
// FUNCTION: fn_11309
void UIItemTagCtrl::PlaceTagButton(UIWindow*, const std::string&, const int&, const int&) {
}

#include "UI/Login/UIDescriptRace.h"
#include "UI/Window/InputFocus.h"

// OFFSET: 0x008901E0
// FUNCTION: fn_11405
void UIListBoxID::OnLBtnDblClk(int, int) {
  if (this->selected != -1) {
    this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->lines[this->selected].id, 0, 0);
  }
}

// OFFSET: 0x00890230
// FUNCTION: fn_11406
void UINewComboBoxCtrl::OnLBtnDblClk(int, int) {
  if (this->parent) {
    this->parent->SendMsg(this, UM_COMBOBOX_DBLCLK, this->selected, 0, 0, 0);
  }
}

// OFFSET: 0x00890480
// FUNCTION: fn_11416
void UIDescriptRace::OnLBtnDown(int, int) {
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_NEWMAKECHARWND)) {
    window->SendMsg(this, UM_COMMAND, ID_SLOT, 0, 0, 0);
  }
}

// OFFSET: 0x0088ACF0
// FUNCTION: fn_11358
void UIDescriptRace::Paint() {
  UIBitmapButton::Paint();
  this->DrawRaceDescription();
}

// OFFSET: 0x00890330
// FUNCTION: fn_11410
void UITabControl::OnLBtnDblClk(int, int) {
  if (this->layout == 0 || this->layout == 2 || !this->allowTabRename) {
    return;
  }

  this->edit->SetText(this->labels[this->activeTabIndex].c_str());
  this->edit->Resize(this->widths[this->activeTabIndex] - 4, this->geometry.height - 2);

  this->edit->Move(this->TabOffset(this->activeTabIndex) + 2, 2);
  g_windowMgr.SetFocus(this->edit);
}

// OFFSET: 0x0088C6E0
// FUNCTION: fn_11373
void UINewComboBoxCtrl::Paint() {
  this->FillRegion(0, 0, this->geometry.width, this->geometry.height, RGB(this->red, this->green, this->blue));

  if (!this->borderless) {
    this->DrawRectOutline(0, 0, this->geometry.width, this->geometry.height, RGB(this->borderRed, this->borderGreen, this->borderBlue));
  }
}

// OFFSET: 0x0088EB70
// FUNCTION: fn_11384
void UIShowAndEditTimeCtrl::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  this->DrawTextAt(22, 3, "m", 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(60, 3, "s", 0, 0, 12, 0, 0, 0);
}

#include "UI/Buttons/UINaviLinkButton.h"

// OFFSET: 0x008906C0
// FUNCTION: fn_11423
void UINaviLinkButton::OnLBtnDown(int, int) { this->OpenNavigation(); }

// OFFSET: 0x0088AEC0
// FUNCTION: fn_11360
void UIImgMenu::Paint() {
  this->FillRegion(0, 0, this->geometry.width, this->geometry.height, 0x99A8AC);
  auto* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->bitmapName.c_str())));
  this->DrawBitmap(1, 1, background, false);

  if (this->hovered <= -1) {
    return;
  }

  char suffix[12];
  std::sprintf(suffix, "_%d.bmp", this->hovered);
  const std::string path = this->baseName + suffix;
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path.c_str())));

  const int offset = this->pressedItems[this->hovered] == 0 ? 0 : 3;

  if (this->disabledItems[this->hovered] == 0) {
    if (this->horizontal != 0) {
      this->DrawBitmap(this->itemWidth * this->hovered + 1 + offset, 1, bitmap, false);
    } else {
      this->DrawBitmap(1, this->itemHeight * this->hovered + 1 + offset, bitmap, false);
    }
  }
}

// OFFSET: 0x0089B820
// FUNCTION: fn_45600
void UIScrollBar_Custom::SetTrackBitmaps(std::string top, std::string middle, std::string bottom) {
  this->m_trackTop = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(top.c_str())));
  this->m_trackMiddle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(middle.c_str())));
  this->m_trackBottom = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(bottom.c_str())));
  this->Invalidate();
}

// OFFSET: 0x0089B760
// FUNCTION: fn_11571
void UIScrollBar_Custom::SetArrowBitmaps(std::string up, std::string down) {
  this->m_arrowUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(up.c_str())));
  this->m_arrowDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(down.c_str())));
  this->Invalidate();
}

// OFFSET: 0x0089B910
// FUNCTION: fn_11572
void UIScrollBar_Custom::SetThumbBitmaps(std::string top, std::string middle, std::string bottom) {
  this->m_thumbTop = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(top.c_str())));
  this->m_thumbMiddle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(middle.c_str())));
  this->m_thumbBottom = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(bottom.c_str())));
  this->Invalidate();
}

#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "Client/Mode/CLoginMode.h"

#include <fmt/core.h>
#include <format>

// OFFSET: 0x00884720
// FUNCTION: fn_11310
void UIItemTagOnChat::PlaceTagButton(UIWindow* button, const std::string& name, const int& x, const int&) {
  UIEditCtrl* edit = static_cast<UIEditCtrl*>(g_windowMgr.GetHoverWindow());
  if (!edit) {
    return;
  }

  const int y = edit->textY;
  if (x != 0) {
    button->Move(x, y - 1);
  } else {
    int bytes = 0;
    button->Move(edit->MeasureText(name.c_str(), bytes) + 2, y - 1);
  }
}

// OFFSET: 0x00884C40
// FUNCTION: fn_11312
void UIItemTagOnMegaPhone::PlaceTagButton(UIWindow* button, const std::string& name, const int& x, const int&) {
  if (!g_windowMgr.npcTextEditDialogWnd || g_windowMgr.npcTextEditDialogWnd->edit->geometry.id != ID_NPC_TEXT_EDIT) {
    return;
  }

  const int left = g_windowMgr.npcTextEditDialogWnd->edit->geometry.x;
  const int top = g_windowMgr.npcTextEditDialogWnd->edit->geometry.y;
  int position = x;
  UINpcTextEditDialogWnd* owner = g_windowMgr.npcTextEditDialogWnd;
  unsigned bytes = 0;
  const int width = owner->MeasureText(name.c_str(), bytes);
  if (this->textWidth + width > g_windowMgr.npcTextEditDialogWnd->edit->geometry.width) {
    position = 1000;
  }

  if (position != 0) {
    button->Move(position, top + 1);
  } else {
    button->Move(left + 2 + width, top + 1);
  }
}

// OFFSET: 0x0088AC80
// FUNCTION: fn_11357
void UIComboBox_BmpWnd::Paint() {
  this->ClearSurface(RGB(this->red, this->green, this->blue));
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->name.c_str()))), false);
}

// OFFSET: 0x008904C0
// FUNCTION: fn_11417
void UIItemTagButton::OnLBtnDown(int x, int y) {
  if (this->m_disabled != 0) {
    return;
  }

  if (this->m_value == 517) {
    if (UITipboxWnd* tipbox = static_cast<UITipboxWnd*>(g_windowMgr.EnsureWindow(WID_TIPBOXWND))) {
      tipbox->ShowTip(this->tipId);
    }
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = BUTTON_STATE_NORMAL;
  } else {
    this->geometry.state = BUTTON_STATE_HOVER;
    if (this->parent) {
      this->parent->SendMsg(this, UM_TEXT_LBTN_UP, this->geometry.id, this->m_value, reinterpret_cast<std::intptr_t>(&this->item), 0);
      this->Invalidate();
      return;
    }
  }

  this->Invalidate();
}

// OFFSET: 0x00890AC0
// FUNCTION: fn_11433
void UIComboBox::OnLBtnUp(int x, int y) {
  this->selected = this->LineAt(x, y);
  if (UIWindow* target = g_windowMgr.LookupWindow(static_cast<WindowId>(this->targetId))) {
    target->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->selected, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_COMBOBOXWND);
    return;
  }

  if (this->parent) {
    this->parent->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->selected, 0, 0, 0);
  }

  g_windowMgr.CloseWindow(WID_COMBOBOXWND);
}

// OFFSET: 0x00890C20
// FUNCTION: fn_11436
void UIComboBoxID::OnLBtnUp(int x, int y) {
  int line;

  if (x < 0 || y < 0 || x >= this->geometry.width || y >= this->geometry.height) {
    line = -1;
  } else {
    const int index = y / this->lineHeight + this->topLine;
    line = index >= 0 && static_cast<unsigned>(index) < this->lines.size() ? index : -1;
  }

  this->selected = line;

  if (UIWindow* target = g_windowMgr.LookupWindow(static_cast<WindowId>(this->targetId))) {
    const auto found = this->lineData.find(this->selected);
    if (found != this->lineData.end()) {
      target->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->lines[this->selected].id, found->second, 0, 0);
    } else {
      target->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->lines[this->selected].id, 0, 0, 0);
    }
  } else if (this->parent) {
    const auto found = this->lineData.find(this->selected);
    if (found != this->lineData.end()) {
      this->parent->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->lines[this->selected].id, found->second, 0, 0);
    } else {
      this->parent->SendMsg(nullptr, UM_COMBOBOX_SELECTED, this->lines[this->selected].id, 0, 0, 0);
    }
  }

  g_windowMgr.CloseWindow(WID_COMBOBOXWND);
}

// OFFSET: 0x00892990
// FUNCTION: fn_11480
void UIBasicSkillCtrl::OnRBtnDown(int x, int y) {
  if (this->m_skillId < 0) {
    return;
  }

  UIWindow* window = g_windowMgr.EnsureWindow(WID_SKILLDESCRIBEWND);
  window->SendMsg(nullptr, UM_SKILLDESCRIBE, this->m_skillId, 0, 0, 0);
  int screenX = 0;
  int screenY = 0;
  this->ToScreen(screenX, screenY);
  window->Move(screenX + x + 24, screenY + y);
}

// OFFSET: 0x0089BA90
// FUNCTION: fn_11576
void UISlotBmpButton::SetSlot(int slot, int fallback) {
  this->m_slot = slot;
  this->m_inRange = g_session.IsRestrictedCharacterSlot(slot == -1 ? fallback : slot);
  if (this->m_slot < 0) {
    this->icon->Show(WINDOW_HIDDEN);
    return;
  }

  const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, this->m_slot, 0, 0, 0));
  if (!info) {
    this->icon->Show(WINDOW_HIDDEN);
    return;
  }

  const std::string directory = "유저인터페이스\\renewalparty\\";
  char path[256];
  std::sprintf(path, "%sicon_jobs_%d.bmp", directory.c_str(), info->job);
  this->icon->Show(WINDOW_VISIBLE);
  this->icon->SetBitmap(path);
}

#include "Network/TextEncoding.h"

// OFFSET: 0x0088BCD0
// FUNCTION: fn_11368
void UIListBoxID::Paint() {
  if (this->transparent != 0) {
    this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface(RGB(this->backgroundColor[0], this->backgroundColor[1], this->backgroundColor[2]));
  }

  const int first = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + first), this->lines.size());
  std::uint32_t color = 0;

  for (int index = first; index < static_cast<int>(end); ++index) {
    if (index == this->selected) {
      this->FillRegion(0, (index - first) * this->lineHeight, this->geometry.width, this->lineHeight - 1, this->selectionColor);
    }

    const int x = 3 - this->horizontalOffset;
    const int y = (index - first) * this->lineHeight;
    this->DrawColoredText(
      x, y, this->lines[index].text.c_str(),
      this->lines[index].text.size(), color, 0, 12, false
    );
  }
}

// OFFSET: 0x0088C110
// FUNCTION: fn_11370
void UIListBoxTitle::Paint() {
  if (this->transparent == 1) {
    this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface(RGB(this->backgroundColor[0], this->backgroundColor[1], this->backgroundColor[2]));
  }

  const int first = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + first),
    this->lines.size());
  std::uint32_t color = 0;

  for (int index = first; index < static_cast<int>(end); ++index) {
    if (index == this->selected) {
      this->FillRegion(0, (index - first) * this->lineHeight, this->geometry.width, this->lineHeight - 1, this->selectionColor);
    } else if (g_session.achievementIds.end() != std::find(g_session.achievementIds.begin(), g_session.achievementIds.end(), this->lines[index].id)) {
      this->FillRegion(0, (index - first) * this->lineHeight, this->geometry.width, this->lineHeight - 1, this->titleColor);
    }

    const int x = 3 - this->horizontalOffset;
    const int y = (index - first) * this->lineHeight;
    this->DrawColoredText(
      x, y, this->lines[index].text.c_str(),
      this->lines[index].text.size(), color, 0, 12, false
    );
  }
}

// OFFSET: 0x0088A7D0
// FUNCTION: fn_11355
void UIComboBoxID::Paint() {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(6, 6, red, green, blue);
  this->ClearSurface(RGB(red, green, blue));
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, RGB(red, green, blue));

  auto* leftUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_lu.bmp")));
  this->DrawBitmap(0, 0, leftUp, false);
  auto* leftDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ld.bmp")));
  this->DrawBitmap(0, this->geometry.height - leftDown->image.height, leftDown, false);
  auto* rightUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ru.bmp")));
  this->DrawBitmap(this->geometry.width - rightUp->image.width, 0, rightUp, false);
  auto* rightDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_rd.bmp")));
  this->DrawBitmap(this->geometry.width - rightDown->image.width, this->geometry.height - rightDown->image.height, rightDown, false);

  const int first = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + first),
    this->lines.size());

  for (int index = first; index < static_cast<int>(end); ++index) {
    if (index == this->selected) {
      g_skinInfo.PaletteChannels(6, 2, red, green, blue);
      this->FillRegion(3, (index - first) * this->lineHeight + 1, this->geometry.width - 6, this->lineHeight - 2, RGB(red, green, blue));
    }

    this->DrawTextAt(3 - this->horizontalOffset, (index - first) * this->lineHeight + 2, this->lines[index].text.c_str(), 0, 0, 12,
      0, 0, 0
    );
  }

  if (this->verticalOverflow != 0) {
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    this->FillRegion(this->geometry.width - 16, 0, 16, this->geometry.height, RGB(red, green, blue));
  }

  this->parent->Invalidate();
}

// OFFSET: 0x0088B120
// FUNCTION: fn_11362
void UIItemStoreComboBox::Paint() {
  char path[260];
  const int first = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + first),
    this->lines.size());

  for (int index = first; index < static_cast<int>(end); ++index) {
    if (index == this->selected) {
      if (!this->pink) {
        std::sprintf(path, "유저인터페이스\\basic_interface\\combobox_blue%d.bmp", this->selected);
      } else if (this->pink == true) {
        std::sprintf(path, "유저인터페이스\\basic_interface\\combobox_pink%d.bmp", this->selected);
      }

      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
      this->DrawBitmap(0, 0, bitmap, false);
    }
  }

  for (int index = first; index < static_cast<int>(end); ++index) {
    this->DrawTextAt(3 - this->horizontalOffset, (index - first) * this->lineHeight + 2, this->lines[index].text.c_str(), 0,
      0, 12, this->lines[index].color, 0, 0
    );
  }

  this->Invalidate();
}

// OFFSET: 0x0088B5A0
// FUNCTION: fn_11365
void UIListBox2::Paint() {
  if (this->transparent != 0) {
    this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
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

    const int x = (3 - this->horizontalOffset);
    int y = (row * this->lineHeight);

    if (this->centerVertically == 1) {
      y = static_cast<int>(
        static_cast<float>((this->lineHeight - this->TextHeight(this->lines[index].c_str(), 0, 0, 12, 0, 0))) * 0.5f +
        static_cast<float>((row * this->lineHeight))
      );
    }

    this->DrawStyledColoredText(
      x, y, this->lines[index].c_str(), this->lines[index].size(), color, this->fontFamily, this->fontHeight, this->bold, this->italic, false
    );
  }
}

#include "UI/Gauges/UIPcGage.h"

// OFFSET: 0x0088C630
// FUNCTION: fn_11372
void UIMonsterGage::Paint() {
  this->ClearSurface(this->colors[0]);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, this->colors[1]);
  if (this->maximum > 0) {
    const float percent = static_cast<float>(this->current) * 100.0f / static_cast<float>(this->maximum);
    if (percent <= 0.0f) {
      return;
    }
    const std::uint32_t color = static_cast<float>(this->m_threshold) > percent ? this->colors[4] : this->colors[2];
    this->FillRegion(1, 1, static_cast<int>(static_cast<float>(this->geometry.width - 2) * percent / 100.0f), this->geometry.height - 2, color);
  }
}

// OFFSET: 0x0088C750
// FUNCTION: fn_11374
void UIPcGage::Paint() {
  this->ClearSurface(this->colors[0]);
  if (this->displayMode == 0) {
    this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, this->colors[1]);
    if (this->maximum != 0) {
      const float percent = static_cast<float>(this->current * 100 / this->maximum);
      if (0.0f != percent) {
        if (25.0f > percent) {
          this->FillRegion(
            1, 1, static_cast<int>(static_cast<float>(this->geometry.width) * percent / 100.0f - 2.0f), this->geometry.height - 2, this->colors[4]
          );
        } else {
          this->FillRegion(
            1, 1, static_cast<int>(static_cast<float>(this->geometry.width) * percent / 100.0f - 2.0f), this->geometry.height - 2, this->colors[2]
          );
        }
      }
    }
  } else {
    this->FillRegion(1, 1, this->geometry.width - 2, (this->geometry.height - 3) / 2, this->colors[1]);
    this->FillRegion(1, this->geometry.height / 2 + 1, this->geometry.width - 2, (this->geometry.height - 3) / 2, this->colors[1]);
    if (this->maximum != 0 && this->secondaryMaximum != 0) {
      const float percent = static_cast<float>(this->current * 100 / this->maximum);
      const float second = static_cast<float>(this->secondaryValue * 100 / this->secondaryMaximum);
      if (percent != 0.0f) {
        if (25.0f > percent) {
          this->FillRegion(
            1, 1, static_cast<int>(static_cast<float>(this->geometry.width) * percent / 100.0f - 2.0f), (this->geometry.height - 3) / 2, this->colors[4]
          );
        } else {
          this->FillRegion(
            1, 1, static_cast<int>(static_cast<float>(this->geometry.width) * percent / 100.0f - 2.0f), (this->geometry.height - 3) / 2, this->colors[2]
          );
        }
      }
      if (second != 0.0f) {
        this->FillRegion(
          1, this->geometry.height / 2 + 1, static_cast<int>(static_cast<float>(this->geometry.width) * second / 100.0f - 2.0f),
          (this->geometry.height - 3) / 2, this->colors[3]
        );
      }
    }
  }
}

// OFFSET: 0x0088D6C0
// FUNCTION: fn_11377
void UIRechargeGage::Paint() {
  this->ClearSurface(this->colors[0]);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, this->colors[1]);
  if (this->maximum != 0) {
    const float percent = static_cast<float>(this->current * 100 / this->maximum);
    if (0.0f != percent) {
      this->FillRegion(
        1, 1, static_cast<int>(static_cast<float>(this->geometry.width) * percent / 100.0f - 2.0f), this->geometry.height - 2, this->colors[2]
      );
    }
  }
}

// OFFSET: 0x00890DC0
// FUNCTION: fn_11438
void UIImgMenu::OnLBtnUp(int x, int y) {
  this->hovered = this->ItemAt(x, y);
  if (this->hovered != -1 && !this->disabledItems[this->hovered]) {
    if (UIWindow* target = g_windowMgr.LookupWindow(static_cast<WindowId>(this->callerWindowId))) {
      target->SendMsg(nullptr, UM_MENU_SELECTED, this->hovered, this->geometry.id, 0, 0);
    }
    g_windowMgr.CloseWindow(WID_IMGMENUWND);
  }
}

#include "Contents/Items/ItemInfo.h"

// OFFSET: 0x00890EE0
// FUNCTION: fn_11441
void UIString::OnLBtnUp(int, int) {
  if (!this->link.empty()) {
    UIWindow* window = g_windowMgr.EnsureWindow(WID_MONSTERDISPLAYWND);
    window->SendMsg(nullptr, UM_CARDITEMILLUSTRATE, reinterpret_cast<std::intptr_t>(this->link.c_str()), 1, 0, 0);
    UIWindow* frame = g_windowMgr.LookupWindow(WID_RENEWQUESTUI);
    window->Move(
      frame->geometry.x + (this->parent->geometry.x + 100 + this->geometry.x), frame->geometry.y + (this->parent->geometry.y - 60 + this->geometry.y)
    );
  } else if (!this->image.empty()) {
    ITEM_INFO item;
    item.itemId = this->image;
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x0088F6C0
// FUNCTION: fn_11390
void UITabControl::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  if (this->parent) {
    this->parent->SendMsg(this, UM_CHILD_CHANGED, 0, 0, 0, 0);
  }

  for (int index = 0; index < static_cast<int>(this->labels.size()); ++index) {
    const int layout = this->layout;
    if (layout == 1 || layout == 3) {
      this->DrawHorizontalTab(index);
    } else if (layout == 0 || layout == 2) {
      this->DrawVerticalTab(index);
    }

    if (this->flags.size() >= this->labels.size() && this->flags[index]) {
      const int offset = this->TabOffset(index);

      auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\icon_new.bmp")));
      this->DrawBitmap(1, static_cast<unsigned short>(offset) + 2, bitmap, false);
    }
  }
}

#include "UI/Text/UITextViewer.h"

namespace {
  // INLINED
  std::string StringText(const UIString& string) {
    return string.text;
  }

  // INLINED
  std::string StringImage(const UIString& string) {
    return string.image;
  }
}

// OFFSET: 0x0088F8D0
// FUNCTION: fn_11393
void UITextViewEX::Paint() {
  if (this->transparent) {
    this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface(this->backgroundColor);
  }

  const int top = this->topLine;
  auto it = this->lineLinks.begin();
  const auto end = this->lineLinks.end();
  int y = 7;
  int line = 0;
  for (; it != end; ++it, ++line) {
    std::vector<UIString*> buttons = *it;
    if (line >= top) {
      auto buttonIt = buttons.begin();
      const auto buttonEnd = buttons.end();
      if (buttonIt != buttonEnd) {
        int x = 0;
        do {
          UIString* text = *buttonIt;
          if (StringText(*text) != "\n") {
            text->Show(WINDOW_VISIBLE);
            if (text->enabled != 0) {
              x -= 5;
            }
            if (x < 0) {
              x = 0;
            }
            if (!StringImage(*text).empty()) {
              text->Move(x, y - 7);
            } else {
              text->Move(x, y);
            }
            x += text->geometry.width + 5;
          }
        } while (++buttonIt != buttonEnd);
      }
      y += 21;
    } else {
      for (auto buttonIt = buttons.begin(), buttonEnd = buttons.end(); buttonIt != buttonEnd; ++buttonIt) {
        UIString* button = *buttonIt;
        button->Show(WINDOW_HIDDEN);
      }
    }
  }

  this->Refresh();
}

#include "UI/Dialogs/UIRPImageWnd.h"

// OFFSET: 0x0088D560
// FUNCTION: fn_11376
void UIRPImageWnd::Paint() {
  this->SetSolid(this->geometry.width, this->geometry.height, 0);
  for (int i = 0; i < this->m_imageCount; ++i) {
    this->DrawNamed(0, 0, this->m_imageName, 0xFFFFFFFF, 0, 0);
  }
}

// OFFSET: 0x0086EBB0
// FUNCTION: fn_11081
UITVBitmapButton::UITVBitmapButton()
    : UIBitmapButton(), m_value(0) {
}

// OFFSET: 0x0086EC10
// FUNCTION: fn_11082
UITVTextButton::UITVTextButton() : UIButton() {
  this->drawBackground = 0;
  this->highlighted = 0;
  this->mousePressed = 0;
  this->m_border = 0;
  this->m_value = 0;
  this->m_fill = 0;
  this->m_fillColor = 0xFFFFFF;
  this->m_textColor = 0;
  this->m_outlineColor = 0xFFFFFF;
  this->m_highlightColor = 0;
  this->m_outlined = 0;
  this->m_fontHeight = 12;
  this->m_fontFamily = 0;
}

#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/TipOfTheDay.h"

// OFFSET: 0x008894B0
// FUNCTION: fn_11347
void UIChatHisBox2::Paint() {
  this->ClearSurface(RGB(this->backgroundRed, this->backgroundGreen, this->backgroundBlue));

  const int top = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + top), this->lines.size());

  for (int index = top; index < static_cast<int>(end); ++index) {
    const int row = index - top;
    if (g_serviceType == ServiceUae && g_windowMgr.tipOfTheDayEnglish) {
      const int width = this->TextWidth(this->lines[index].c_str(), 0, 0, 12, 0, 0);
      this->DrawTextAt(this->geometry.width - width - 19, this->lineHeight * row + 3, this->lines[index].c_str(), 0, 0, 12, this->lineColors[index], 0, 0);
    } else {
      this->DrawTextAt(2, this->lineHeight * row + 3, this->lines[index].c_str(), 0, 0, 12, this->lineColors[index], 0, 0);
    }
    this->PlaceNaviLinks(index);
    this->PlaceItemTags(index);
  }
}

// OFFSET: 0x00889600
// FUNCTION: fn_11348
void UIChatHisBox3::Paint() {
  if (this->transparent) {
    this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
    if (this->parent) {
      this->parent->Invalidate();
    }
  } else {
    this->ClearSurface(RGB(this->UIListBox::backgroundRed, this->UIListBox::backgroundGreen, this->UIListBox::backgroundBlue));
  }

  const int top = this->topLine;
  const unsigned end = std::min(static_cast<unsigned>(this->geometry.height / this->lineHeight - this->bottomMargin + top), this->lines.size());

  for (int index = top; index < static_cast<int>(end); ++index) {
    this->DrawTextAt(2, this->lineHeight * (index - top) + 3, this->lines[index].c_str(), 0, 0, this->fontHeight, this->lineColors[index], 0, 0);
    this->PlaceNaviLinks(index);
    this->PlaceItemTags(index);
  }
}

// OFFSET: 0x0088FDC0
// FUNCTION: fn_11395
void UITreeView::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  if (this->parent) {
    this->parent->Invalidate();
  }

  this->HideNodes(this->root->children);
  this->itemCount = 0;
  this->LayoutNodes(this->root->children, 0, 0);
  this->UpdateScrollBar();
}

// OFFSET: 0x0088F450
// FUNCTION: fn_11388
void UIString::Paint() {
  if (this->text.empty()) {
    return;
  }

  std::uint32_t color = RGB(this->red, this->green, this->blue);

  const char* cur = this->text.c_str();
  const char* end = cur + this->text.size();

  if (!this->image.empty()) {
    char path[128];
    std::memset(path, 0, sizeof(path));
    g_session.IconPath(this->image.c_str(), path, 0);
    CRes* res = ResourceMgr::Instance().Load(Resolve(path));
    if (!res) {
      return;
    }
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(res), true);
    while (cur < end) {
      cur = ParseColorCode(SegmentEnd(cur, end), color);
    }
    this->DrawColoredText(24, 7, this->text.c_str(), this->text.size(), color, 0, 12, false);
  } else {
    this->DrawColoredText(0, 0, this->text.c_str(), this->text.size(), color, 0, 12, false);
  }
}

// OFFSET: 0x00899780
// FUNCTION: fn_11557
int UISlotBmpButton::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SETSTATE:
    this->m_selected = argument1 != 0;
    break;

  case UM_SET_CHARACTER_SLOT_STYLE: {
    this->m_displayMode = argument1;
    const char* slot = this->m_displayMode == 0 ? "slot2" : "slot";
    const char* img = this->m_inRange ? "img_buy" : "img_";
    const std::string base = fmt::format("유저인터페이스\\select_character_ver3\\{}{}_", img, slot).c_str();

    this->SetBitmap(fmt::format("{}normal.bmp", base).c_str(), BUTTON_STATE_NORMAL, 0);
    this->SetBitmap(fmt::format("{}over.bmp", base).c_str(), BUTTON_STATE_HOVER, 0);
    this->SetBitmap(fmt::format("{}press.bmp", base).c_str(), BUTTON_STATE_PRESSED, 0);
    break;
  }

  default:
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

#include "UI/Text/TextWrapping.h"
#include "Utility/Timestamp.h"

// OFFSET: 0x0088EBC0
// FUNCTION: fn_11385
void UISlotBmpButton::Paint() {
  this->ClearSurface(TEXT_BUTTON_SURFACE_CLEAR);
  this->UIBitmapButton::Paint();

  if (this->m_disabled == 0) {
    if (this->m_displayMode == 0) {
      if (this->m_selected == 1) {
        CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\select_character_ver3\\img_slot2_select.bmp")));
        if (this->m_inRange) {
          bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\select_character_ver3\\img_buyslot2_select.bmp")));
        }
        if (bitmap) {
          this->DrawBitmap(0, 0, bitmap, false);
        }
      }
    } else if (this->m_displayMode == 1 && this->m_selected == 1) {
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(
        fmt::format(
          "유저인터페이스\\select_character_ver3\\img_{}_select{}.bmp", this->m_inRange ? "buyslot" : "slot", this->m_animationTick / this->m_frameInterval
        )
          .c_str()
      )));
      if (bitmap) {
        this->DrawBitmap(0, 0, bitmap, false);
      }
    }
  }

  if (this->m_index == 0 && g_session.characterSlotState == 0) {
    this->DrawBitmap(
      this->geometry.width / 2 - 46, 26, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\select_character_ver3\\balloon.bmp"))),
      false
    );

    std::vector<std::string> lines;
    WrapPlainText(LookupMessage(MSI_CREATE_CHARACTER), lines, 20);
    for (unsigned index = 0; index < lines.size(); ++index) {
      this->DrawCenteredText(33, index * 13 + 34, lines[index].c_str(), 92, 0, 11, 0xffffff, 0);
    }
  }

  if (this->m_slot >= 0) {
    CharacterInfo* info = reinterpret_cast<CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, this->m_slot, 0, 0, 0));
    if (info) {
      if (info->nameChangeCount > 0 || info->slotChangeCount > 0) {
        if (this->m_inRange) {
          this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\select_character_ver3\\buyslot_add_ons.bmp"))), true);
        } else {
          this->DrawBitmap(19, 25, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Add_Ons.bmp"))), false);
        }
      }

      if (info->deleteDate != 0) {
        Timestamp expiry(info->deleteDate);
        std::uint32_t color = 0xff;
        if (expiry.IsBeforeNow()) {
          color = 0xff0000;
        }

        const TIMESTAMP_STRUCT date = expiry.ToSqlTimestamp();
        const std::string period = FormatOwnedString(LookupMessage(MSI_DATE_MM_DD), date.month, date.day);
        const std::string time = FormatOwnedString(LookupMessage(MSI_DATE_HH_MM_SS), date.hour, date.minute, date.second);
        this->DrawTextAt(79 - this->TextWidth(period.c_str(), 0, 0, 11, 0, 0) / 2, 40, period.c_str(), 0, 0, 11, color, 0, 0);
        this->DrawTextAt(79 - this->TextWidth(time.c_str(), 0, 0, 11, 0, 0) / 2, 52, time.c_str(), 0, 0, 11, color, 0, 0);
      }
    }
  }
}

// OFFSET: 0x0088A360
// FUNCTION: fn_11354
void UIComboBoxEx::Paint() {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(6, 6, red, green, blue);
  this->ClearSurface(RGB(red, green, blue));
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->FillRegion(1, 1, (this->geometry.width - 2), (this->geometry.height - 2), RGB(red, green, blue));

  auto* leftUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_lu.bmp")));
  this->DrawBitmap(0, 0, leftUp, false);
  auto* leftDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ld.bmp")));
  this->DrawBitmap(0, (this->geometry.height - leftDown->image.height), leftDown, false);
  auto* rightUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ru.bmp")));
  this->DrawBitmap((this->geometry.width - rightUp->image.width), 0, rightUp, false);
  auto* rightDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_rd.bmp")));
  this->DrawBitmap(
    (this->geometry.width - rightDown->image.width), (this->geometry.height - rightDown->image.height), rightDown, false
  );

  const int top = this->topLine;
  const int end = static_cast<int>(std::min(
    static_cast<unsigned>((top + (this->geometry.height / this->lineHeight - this->bottomMargin))), this->lines.size()
  ));

  for (int row = top; row < end; ++row) {
    if (row == this->selected) {
      g_skinInfo.PaletteChannels(6, 2, red, green, blue);
      this->FillRegion(3, ((this->lineHeight * (row - top)) + 1), (this->geometry.width - 6), (this->lineHeight - 2), RGB(red, green, blue));
    }
    this->DrawTextAt(3 - this->horizontalOffset, this->lineHeight * (row - top) + 2, this->lines[row].text.c_str(), 0, 0, 12, this->lines[row].color, 0, 0);
  }

  if (this->verticalOverflow != 0) {
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    this->FillRegion((this->geometry.width - 16), 0, 16, this->geometry.height, RGB(red, green, blue));
  }

  this->parent->Invalidate();
}

// OFFSET: 0x00885920
// FUNCTION: fn_11319
void UIComboBoxDefWnd::OnCreate(int, int) {
  const std::string path = "유저인터페이스\\basic_interface\\";

  this->button = new UIBitmapButton();
  this->button->SetBitmap((path + "txtbox_btn_a" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->button->SetBitmap((path + "txtbox_btn_b" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->button->SetBitmap((path + "txtbox_btn_c" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);

  this->button->SetSize(this->button->BitmapWidth(), this->button->BitmapHeight());
  this->button->Move((this->geometry.width - this->button->BitmapWidth()), 0);
  this->button->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->button);

  this->list = new UIComboBoxEx();
  this->list->SetSize(this->geometry.width, this->dropdownHeight);
  this->list->Move(0, this->button->BitmapHeight());
  this->AddChild(this->list);

  {
    char text[12] = {};
    std::sprintf(text, "(NO SELECT)");
    this->label = new UIStaticText();
    this->label->SetSize((this->geometry.width - this->button->BitmapWidth()), this->button->BitmapHeight());
    this->label->SetText(text, 0);
  }
  this->label->Move(2, 3);
  this->label->shadow = 1;
  this->AddChild(this->label);
}

// OFFSET: 0x00878DF0
// FUNCTION: fn_11213
void UIComboBox_BmpWnd::Create(int width, int height, const char* path, const char* name) {
  UIWindow::Resize(width, height);
  this->name = name;
  const std::string base(path);

  this->button = new UIBitmapButton();
  this->button->SetBitmap((base + "_out.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->button->SetBitmap((base + "_over.bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->button->SetBitmap((base + "_press.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  this->button->SetSize(this->button->BitmapWidth(), this->button->BitmapHeight());
  this->button->Move((this->geometry.width - this->button->BitmapWidth()), 0);
  this->button->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->button);

  this->list = new UIComboBoxEx();
  this->list->SetSize(this->geometry.width, this->dropdownHeight);
  this->list->Move(0, this->button->BitmapHeight());
  this->AddChild(this->list);

  {
    char text[12] = {};
    std::sprintf(text, "(NO SELECT)");
    this->label = new UIStaticText();
    this->label->SetSize((this->geometry.width - this->button->BitmapWidth()), this->button->BitmapHeight());
    this->label->SetText(text, 0);
  }
  this->label->Move(2, 3);
  this->label->shadow = 1;
  this->AddChild(this->label);
}

// OFFSET: 0x00885250
// FUNCTION: fn_11318
void UIComboBoxDef2Wnd::OnCreate(int width, int) {
  std::string path = "유저인터페이스\\UIadventurerAgency\\";
  if (this->skin == 1) {
    path = "유저인터페이스\\login_interface\\";
  }

  this->button = new UIBitmapButton();
  this->button->SetBitmap((path + "btn_dropdown_out" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->button->SetBitmap((path + "btn_dropdown_over" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->button->SetBitmap((path + "btn_dropdown_press" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);

  this->button->SetSize(this->button->BitmapWidth(), this->button->BitmapHeight());
  this->button->Move((this->geometry.width - this->button->BitmapWidth()), 0);
  this->button->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->button);

  auto* list = new UIComboBoxEx2();
  this->list = list;
  list->alignment = this->alignment;
  this->list->SetSize(width, (this->dropdownHeight + 2));
  this->list->Move(0, this->button->BitmapHeight());
  this->AddChild(this->list);

  this->label = new UIStaticText();
  this->label->SetSize((this->geometry.width - this->button->BitmapWidth()), (this->button->BitmapHeight() - 6));
  this->label->SetText("", 0);

  if (this->alignment == 0) {
    this->label->Move(2, (this->textOffset + 3));
  } else if (this->alignment == 1) {
    this->label->Move(
      static_cast<int>(
        static_cast<float>(this->geometry.width) * 0.5f - static_cast<float>(this->TextWidth(this->label->GetText().c_str(), 0, 0, 12, 0, 0)) * 0.5f
      ),
      (this->textOffset + 3)
    );
  }

  this->label->shadow = 1;
  this->AddChild(this->label);
}

// OFFSET: 0x00886C30
// FUNCTION: fn_11329
void UINewComboBoxCtrl::OnCreate(int, int) {
  const std::string base = "유저인터페이스\\basic_interface\\txtbox_btn_";
  this->button = new UIBitmapButton();
  this->button->SetBitmap((base + "a.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->button->SetBitmap((base + "b.bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->button->SetBitmap((base + "c.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  this->button->SetSize(this->button->BitmapWidth(), this->button->BitmapHeight());
  this->button->Move((this->geometry.width - this->button->BitmapWidth()), 0);
  this->button->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->button);

  this->label = new UIStaticText();
  this->label->SetSize((this->geometry.width - this->button->BitmapWidth()), this->button->BitmapHeight());
  this->label->SetText("(No Select)", 0);
  this->label->Move(2, 3);
  this->label->shadow = 1;
  this->AddChild(this->label);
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

extern "C" {
#include <lualib.h>
}
#include "Contents/Messenger/EquipmentProperties.h"
#include "UI/Chat/UINewChatWnd.h"

// GLOBAL: gl_24770
const COLORREF g_equipmentClearColor = RGB(255, 0, 0);


// OFFSET: 0x0068A340
// FUNCTION: fn_05603
EquipmentPropertyStore::EquipmentPropertyStore() = default;

// OFFSET: 0x0068B490
// FUNCTION: fn_05610
EquipmentProperties::CEquipmentProperties::~CEquipmentProperties() {
}


// OFFSET: 0x00689F30
// FUNCTION: fn_47494
EquipmentProperties::CEquipment::CEquipment(const int& id) : m_id(id), m_info(nullptr), m_pretend(false) {
}

// OFFSET: 0x00689FA0
// FUNCTION: fn_49010
EquipmentProperties::CEquipmentAttachable::CEquipmentAttachable(const int& id, const int& index, CEquipment* owner)
    : CEquipment(id), m_slotIndex(index), m_owner(owner) {
}

// OFFSET: 0x0068A0C0
// FUNCTION: fn_05600
EquipmentProperties::CEquipmentCombiitem::CEquipmentCombiitem(const int& id) : CEquipment(id) {
}

// OFFSET: 0x0068B250
// FUNCTION: fn_52737
EquipmentProperties::CEquipmentAttachable::~CEquipmentAttachable() {
}

// OFFSET: 0x0068B2C0
// FUNCTION: fn_51228
EquipmentProperties::CEquipmentCombiitem::~CEquipmentCombiitem() {
}

// OFFSET: 0x0068A140
// FUNCTION: fn_05601
EquipmentProperties::CEquipmentExpansion::CEquipmentExpansion(const int& id, const int& kind) : CEquipment(id), m_kind(kind) {
  this->m_pretend = true;
}

// OFFSET: 0x0068B330
// FUNCTION: fn_51227
EquipmentProperties::CEquipmentExpansion::~CEquipmentExpansion() {
}

// OFFSET: 0x0068B1F0
// FUNCTION: fn_47495
// OFFSET: 0x0068B6C0
// FUNCTION: fn_05612
EquipmentProperties::CEquipment::~CEquipment() {
  this->m_properties.Clear();
}

// OFFSET: 0x0068CE10
// FUNCTION: fn_05638
void EquipmentProperties::CEquipment::Clear() {
  this->m_properties.Clear();
}

// OFFSET: 0x0068C020
// FUNCTION: fn_05624
int EquipmentProperties::CEquipment::GetValue(const int& key) {
  if (this->m_info == nullptr) {
    return -1;
  }

  const auto found = this->m_info->values.find(key);
  return this->m_info->values.end() != found ? found->second : 0;
}

// OFFSET: 0x0068C0F0
// FUNCTION: fn_05628
int& EquipmentProperties::CEquipment::GetId() {
  return this->m_id;
}

// OFFSET: 0x0068C140
// FUNCTION: fn_05633
EquipmentPropertyStore& EquipmentProperties::CEquipment::GetProperties() {
  return this->m_properties;
}

// GLOBAL: gl_30461
const int g_armorRefiningDefense[21] = {0, 1, 2, 3, 4, 6, 8, 10, 12, 15, 18, 21, 24, 28, 32, 36, 40, 45, 50, 55, 60};

// OFFSET: 0x0068C150
// FUNCTION: fn_52082
int GetArmorRefiningDefense(int level) {
  if (level >= 1 && level <= 20) {
    return g_armorRefiningDefense[level];
  }

  return 0;
}

// OFFSET: 0x0068C100
// FUNCTION: fn_05629
int EquipmentProperties::CEquipmentAttachable::GetType() {
  if (this->m_owner == nullptr) {
    return 0;
  }
  return this->m_owner->GetType();
}

// OFFSET: 0x0068C110
// FUNCTION: fn_05630
int EquipmentProperties::CEquipmentCombiitem::GetType() {
  return 0;
}

// OFFSET: 0x0068C120
// FUNCTION: fn_05631
int EquipmentProperties::CEquipmentExpansion::GetType() {
  return 0;
}

// OFFSET: 0x0068C130
// FUNCTION: fn_05632
int EquipmentProperties::CEquipmentWearable::GetType() {
  return this->m_type;
}

// OFFSET: 0x0068C010
// FUNCTION: fn_05623
std::vector<EquipmentProperties::CEquipmentAttachable>& EquipmentProperties::CEquipmentWearable::GetAttachables() {
  return this->m_attachables;
}

// OFFSET: 0x0068C080
// FUNCTION: fn_05625
EquipmentProperties::CEquipment* EquipmentProperties::CEquipmentAttachable::GetOwner() {
  return this->m_owner;
}

// OFFSET: 0x0068C0E0
// FUNCTION: fn_05627
bool EquipmentProperties::CEquipmentWearable::IsActive() {
  return this->m_active;
}

// OFFSET: 0x0068C090
// FUNCTION: fn_05626
std::string_view EquipmentProperties::CEquipmentExpansion::GetSuffix() {
  switch (this->m_kind) {
  case EQUIP_EXPANSION_PET:
    return "(P)";
  case EQUIP_EXPANSION_RUNE:
    return "(R)";
  default:
    return "";
  }
}

// OFFSET: 0x0068CEF0
// FUNCTION: fn_05642
bool EquipmentProperties::CEquipment::IsPretend() {
  if (this->m_pretend == true) {
    this->Load(false);
  }
  return this->m_pretend;
}


// OFFSET: 0x0068BDB0
// FUNCTION: fn_05621
bool EquipmentProperties::CEquipmentWearable::UpdateActive() {
  SessionShop* shop = g_session.FindShop(g_session.FindShopId(""));
  if (shop == nullptr) {
    return this->SetActive(true);
  }

  if (shop->items.size() < 1) {
    return this->SetActive(true);
  }

  return this->SetActive(shop->items[0].end() != shop->items[0].find(this->m_id));
}

// OFFSET: 0x0068D250
// FUNCTION: fn_52146
bool EquipmentProperties::CEquipmentWearable::SetActive(bool active) {
  const bool changed = this->m_active != active;
  this->m_active = active;
  return changed;
}

// OFFSET: 0x0068BEA0
// FUNCTION: fn_05622
void EquipmentProperties::CEquipment::CallOnStartEquip(lua_State* state) {
  lua_getfield(state, -1, "OnStartEquip");
  if (lua_type(state, -1) == LUA_TFUNCTION) {
    if (lua_pcall(state, 0, 0, 0) != 0) {
      std::string message = lua_tolstring(state, -1, nullptr);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message.c_str()), 0xFF, 0, 0, 0);
      lua_settop(state, -2);
    }
  } else {
    lua_settop(state, -2);
  }
}

// OFFSET: 0x0068C170
// FUNCTION: fn_05634
void EquipmentProperties::CEquipmentAttachable::Load(bool force) {
  CLuaInstance* script = &CEquipmentPropertiesMgr::GetInstance()->GetScript();
  if (script == nullptr) {
    return;
  }
  lua_State* state = script->GetState();
  if (state == nullptr) {
    return;
  }

  this->CEquipment::Clear();
  CEquipmentPropertiesMgr::GetInstance()->SetCurrentEquipment(this);
  lua_getfield(state, LUA_GLOBALSINDEX, "Item");
  if (lua_type(state, -1) == LUA_TTABLE) {
    lua_pushinteger(state, this->m_id);
    lua_gettable(state, 1);
    if (lua_type(state, -1) == LUA_TTABLE) {
      this->CallOnStartEquip(state);
      lua_getfield(state, -1, "OnStartPretendEquip");
      this->m_owner->AddPretend(lua_type(state, -1) == LUA_TBOOLEAN);
      lua_settop(state, -2);
    }
    lua_settop(state, -2);
  }
  lua_settop(state, -2);
}

// OFFSET: 0x0068C2B0
// FUNCTION: fn_05635
void EquipmentProperties::CEquipmentCombiitem::Load(bool force) {
  CLuaInstance* script = &CEquipmentPropertiesMgr::GetInstance()->GetScript();
  if (script == nullptr) {
    return;
  }
  lua_State* state = script->GetState();
  if (state == nullptr) {
    return;
  }

  this->CEquipment::Clear();
  CEquipmentPropertiesMgr::GetInstance()->SetCurrentEquipment(this);
  lua_getfield(state, LUA_GLOBALSINDEX, "Combiitem");
  if (lua_type(state, -1) == LUA_TTABLE) {
    lua_pushinteger(state, this->m_id);
    lua_gettable(state, 1);
    if (lua_type(state, -1) == LUA_TTABLE) {
      this->CallOnStartEquip(state);
      lua_getfield(state, -1, "OnStartPretendEquip");
      this->m_pretend = lua_type(state, -1) == LUA_TBOOLEAN;
      lua_settop(state, -2);
    }
    lua_settop(state, -2);
  }
  lua_settop(state, -2);

  this->m_properties.RemoveDuplicateNames();
  if (force == true) {
    this->NotifyProperties(g_equipmentApplyColor, false, "(C)");
  }
}

// OFFSET: 0x0068C420
// FUNCTION: fn_05636
void EquipmentProperties::CEquipmentExpansion::Load(bool force) {
  CLuaInstance* script = &CEquipmentPropertiesMgr::GetInstance()->GetScript();
  if (script == nullptr) {
    return;
  }
  lua_State* state = script->GetState();
  if (state == nullptr) {
    return;
  }

  this->CEquipment::Clear();
  CEquipmentPropertiesMgr::GetInstance()->SetCurrentEquipment(this);
  lua_getfield(state, LUA_GLOBALSINDEX, "Item");
  if (lua_type(state, -1) == LUA_TTABLE) {
    lua_pushinteger(state, this->m_id);
    lua_gettable(state, 1);
    if (lua_type(state, -1) == LUA_TTABLE) {
      this->CallOnStartEquip(state);
    }
    lua_settop(state, -2);
  }
  lua_settop(state, -2);

  this->m_properties.RemoveDuplicateNames();
  if (force == true) {
    this->NotifyProperties(g_equipmentApplyColor, false, this->GetSuffix());
  }
}


// OFFSET: 0x0068CE20
// FUNCTION: fn_05639
void EquipmentProperties::CEquipmentCombiitem::Clear() {
  this->NotifyProperties(g_equipmentClearColor, true, "(C)");
  this->CEquipment::Clear();
}

// OFFSET: 0x0068CE50
// FUNCTION: fn_05640
void EquipmentProperties::CEquipmentExpansion::Clear() {
  this->NotifyProperties(g_equipmentClearColor, true, this->GetSuffix());
  this->CEquipment::Clear();
}

// OFFSET: 0x0068CEA0
// FUNCTION: fn_05641
void EquipmentProperties::CEquipmentWearable::Clear() {
  if (this->m_active == true) {
    this->NotifyProperties(g_equipmentClearColor, true, "");
  }
  for (CEquipmentAttachable& attachable : this->m_attachables) {
    attachable.Clear();
  }
  this->CEquipment::Clear();
}

// OFFSET: 0x0068CF10
// FUNCTION: fn_05643
void EquipmentProperties::CEquipment::NotifyProperties(const COLORREF& color, bool negative, std::string_view suffix) {
  for (const auto& group : std::as_const(this->m_properties.GetProperties())) {
    for (const auto& entry : group.second) {
      std::vector<std::string> lines = Split(entry.second->Describe(true, negative), "\n");
      for (std::string& line : lines) {
        ReplaceAll(line, "#", " ");
        RemoveAll(line, "{~}");
        if (line.size() > 0) {
          g_windowMgr.SendNotice(
            UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(fmt::format("{0}{1}", suffix, line).c_str()), color,
            CHAT_MESSAGE_EQUIPMENT_PROPERTIES, 0, 0
          );
        }
      }
    }
  }
}

// OFFSET: 0x0068D240
// FUNCTION: fn_52207
void EquipmentProperties::CEquipment::AddPretend(bool pretend) {
  this->m_pretend |= pretend;
}

// OFFSET: 0x0068D270
// FUNCTION: fn_52210
void EquipmentProperties::CEquipment::SetInfo(CEquipmentInfo* info) {
  this->m_info = info;
}

// OFFSET: 0x0068A420
// FUNCTION: fn_05604
EquipmentProperties::CEquipmentWearable::CEquipmentWearable(const ITEM_INFO* item) : CEquipment(), m_active(true) {
  this->m_id = std::atoi(item->itemId.c_str());
  this->m_type = item->wearLocation;
  this->SetInfo(CEquipmentPropertiesMgr::GetInstance()->FindEquipmentInfo(this->m_id));
  const EquipSlots slots = g_session.GetEquipSlots(this->m_type);
  this->inventoryIndex = std::get<0>(slots);

  for (int index = 0; index < 4; ++index) {
    const int card = item->cards[index];
    if (card != 0) {
      const CEquipmentAttachable attachable(card, index, this);
      this->m_attachables.push_back(attachable);
    }
  }

  enum RandomOptionId : int {
    ATTR_TOLERACE_NOTHING = 25,
    ATTR_TOLERACE_ALLBUTNOTHING = 35,
  };

  for (int index = 0; index < 5; ++index) {
    const ItemOptionRecord& option = item->options[index];
    const RandomOptionId optionId = static_cast<RandomOptionId>(option.id);
    EquipmentPropertyDefinition* definition = CEquipmentPropertiesMgr::GetInstance()->FindRandomOptionDefinition(optionId);
    if (definition == nullptr || definition->functions.front().compare("SetWeaponAttr") == 0) {
      continue;
    }

    int multiplier = 1;
    const auto found = definition->formatOptions.find(2);
    if (definition->formatOptions.end() != found) {
      multiplier = found->second;
    }
    if (definition->IsTwoDimensional() == true) {
      CEquipmentProperties2Dim* property = new CEquipmentProperties2Dim(definition);
      property->SetValue(option.parameter, option.value * multiplier, -1);
      this->m_children.push_back(property);
    } else if (definition->mode == EQUIP_PROPERTY_ONE) {
      this->m_children.push_back(new CEquipmentProperties(definition));
    } else {
      CEquipmentProperties1Dim* property = new CEquipmentProperties1Dim(definition);
      property->SetValue(option.value * multiplier, -1);
      this->m_children.push_back(property);
      if (optionId == ATTR_TOLERACE_ALLBUTNOTHING) {
        definition = CEquipmentPropertiesMgr::GetInstance()->FindRandomOptionDefinition(ATTR_TOLERACE_NOTHING);
        if (definition != nullptr) {
          CEquipmentProperties1Dim* additional = new CEquipmentProperties1Dim(definition);
          additional->SetValue(-option.value, -1);
          this->m_children.push_back(additional);
        }
      }
    }
  }
}

// OFFSET: 0x00DD85B0
// FUNCTION: fn_23309
void CSession::ResetEquipment() {
  for (int index = 0; index < 10; ++index) {
    this->equippedItems[index].Reset();
  }
  this->RequestBasicInfoRefresh();
  EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->Clear();
  g_windowMgr.InvalidateFrames();
}

#include "UI/Gauges/UIBarGraph.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Utility/Text/FormatString.h"
#include <algorithm>
#include "Security/SecondPwdRandom.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Text/UITextViewer.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Skill/UIGraffiStrboxWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindow.h"

#include <cstdio>
#include <string>

// OFFSET: 0x0086D530
// FUNCTION: fn_11047
UIItemStoreComboBox::UIItemStoreComboBox()
    : UIComboBoxEx(), pink(false) {
}

// OFFSET: 0x00886200
// FUNCTION: fn_11325
void UIItemStoreComboBoxWnd::OnCreate(int, int) {
  std::string path = "유저인터페이스\\basic_interface\\";
  const char* pressed = this->pink != 1 ? "combo_btn_b" : "combo_btn_pink_b";
  const char* disabled = this->pink != 1 ? "combo_btn_c" : "combo_btn_pink_c";

  this->button = new UIBitmapButton();
  this->button->SetBitmap((path + "combo_btn_a" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->button->SetBitmap((path + pressed + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->button->SetBitmap((path + disabled + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  this->button->SetSize(this->button->BitmapWidth(), this->button->BitmapHeight());
  this->button->Move(this->geometry.width - this->button->BitmapWidth(), this->geometry.height - this->button->BitmapHeight());
  this->button->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->button);

  UIItemStoreComboBox* items = new UIItemStoreComboBox();
  this->list = items;
  items->pink = this->pink != 0;
  this->list->SetSize(62, 45);
  this->list->Move(0, 0);
  this->list->Show(WINDOW_HIDDEN);
  this->AddChild(this->list);

  {
    char text[12] = {};
    std::sprintf(text, "(NO SELECT)");
    this->label = new UIStaticText();
    this->label->SetSize(this->geometry.width - this->button->BitmapWidth(), this->button->BitmapHeight());
    this->label->SetText(text, 0);
    this->label->Move(2, 3);
    this->label->shadow = 1;
    this->AddChild(this->label);
  }
}

// OFFSET: 0x0086D590
// FUNCTION: fn_11048
UIItemStoreComboBoxWnd::UIItemStoreComboBoxWnd() : UIComboBoxDefWnd(), pink(0) {
}

// OFFSET: 0x00870C40
// FUNCTION: fn_51267
UIItemStoreComboBox::~UIItemStoreComboBox() = default;

// OFFSET: 0x008E1210
// FUNCTION: fn_12174
void UIGraffiStrboxWnd::OnCreate(int, int) {
  this->edit = new UIEditCtrl();
  this->edit->SetSize(240, 16);
  this->edit->Move(22, 50);
  this->edit->maximum = 20;
  this->edit->Background(242, 242, 242);
  this->AddChild(this->edit);
  g_windowMgr.SetFocus(this->edit);

  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_OK, ID_CANCEL};
  int positions[2][2] = {{189, 96}, {234, 96}};

  for (int index = 0; index < 2; ++index) {
    UIBitmapButton* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[index][0], positions[index][1]);
    button->SetId(ids[index]);
    this->AddChild(button);
  }

  this->m_message0 = ID_OK;
}

// OFFSET: 0x008E0380
// FUNCTION: fn_12172
void UIExchangeAcceptWnd::OnCreate(int width, int height) {
  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_OK, ID_CANCEL};
  int positions[2][2] = {{189, 96}, {234, 96}};

  for (int i = 0; i < 2; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }

  this->m_message0 = ID_OK;
  this->viewer = new UITextViewer();
  this->viewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  this->viewer->SetBackgroundColor(rgb | 0xFF000000u);
  this->AddChild(this->viewer);
  this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>("deal"), 38, 0, 0);
}

// OFFSET: 0x0090C9C0
// FUNCTION: fn_12453
void UISecondPasswordInputWnd::CreateKeypad(unsigned int seed) {
  this->activeInputY = 91;
  this->currentPasswordY = 91;
  this->newPasswordY = 130;
  this->confirmPasswordY = 168;
  for (int i = 0; i < 10; ++i) {
    this->m_digits[i] = static_cast<unsigned char>(i);
  }

  std::shuffle(this->m_digits, this->m_digits + 10, CSecondPwdRandom(seed));

  const char* const commandNames[5][5] = {
    {"btn_big_ok", "btn_big_ok_a", "btn_big_ok_b", "btn_big_ok_b", nullptr},
    {"btn_big_change", "btn_big_change_a", "btn_big_change_b", "btn_big_change_c", nullptr},
    {"btn_big_unused", "btn_big_unused_a", "btn_big_unused_b", "btn_big_unused_c", nullptr},
    {"btn_big_next", "btn_big_next_a", "btn_big_next_b", "btn_big_next_b", nullptr},
    {"btn_big_cancel", "btn_big_cancel_a", "btn_big_cancel_b", "btn_big_cancel_b", nullptr},
  };
  std::string prefix = "유저인터페이스\\";
  {
    const int commandIds[5] = {ID_OK, ID_CHANGE_STORE_PASSWORD, ID_SECOND_PASSWORD_NOT_USED, ID_NEXT, ID_CANCEL};
    const int commandPositions[5][2] = {{414, 192}, {414, 220}, {414, 248}, {414, 192}, {414, 276}};

    for (int i = 0; i < 5; ++i) {
      this->actionButtons[i] = new UIBitmapButton();
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      this->actionButtons[i]->SetBitmap((prefix + commandNames[i][3] + ".bmp").c_str(), BUTTON_STATE_DISABLED, 0);
      this->actionButtons[i]->SetSize(this->actionButtons[i]->BitmapWidth(), this->actionButtons[i]->BitmapHeight());
      this->actionButtons[i]->Move(commandPositions[i][0], commandPositions[i][1]);
      this->actionButtons[i]->SetId(commandIds[i]);
      this->AddChild(this->actionButtons[i]);
    }
  }

  prefix = "유저인터페이스\\basic_interface\\";
  {
    const int keyIds[11] = {ID_STORE_PASSWORD_NUM0, ID_STORE_PASSWORD_NUM1, ID_STORE_PASSWORD_NUM2,     ID_STORE_PASSWORD_NUM3,
                            ID_STORE_PASSWORD_NUM4, ID_STORE_PASSWORD_NUM5, ID_STORE_PASSWORD_NUM6,     ID_STORE_PASSWORD_NUM7,
                            ID_STORE_PASSWORD_NUM8, ID_STORE_PASSWORD_NUM9, ID_STORE_PASSWORD_NUM_RESET};
    const char* const keyNames[11][3] = {
      {"0-a", "0-b", "0-c"}, {"1-a", "1-b", "1-c"}, {"2-a", "2-b", "2-c"}, {"3-a", "3-b", "3-c"},
      {"4-a", "4-b", "4-c"}, {"5-a", "5-b", "5-c"}, {"6-a", "6-b", "6-c"}, {"7-a", "7-b", "7-c"},
      {"8-a", "8-b", "8-c"}, {"9-a", "9-b", "9-c"}, {"reset-a", "reset-b", "reset-c"},
    };
    const int keyPositions[11][2] = {
      {219, 78}, {279, 78}, {339, 78}, {219, 138}, {279, 138}, {339, 138}, {219, 198}, {279, 198}, {339, 198}, {219, 258}, {279, 258},
    };

    for (int i = 0; i < 10; ++i) {
      const int digit = this->m_digits[i];
      this->keypadButtons[i] = new UIBitmapButton();
      this->keypadButtons[i]->SetBitmap((prefix + keyNames[digit][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      this->keypadButtons[i]->SetBitmap((prefix + keyNames[digit][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      this->keypadButtons[i]->SetBitmap((prefix + keyNames[digit][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      this->keypadButtons[i]->SetSize(this->keypadButtons[i]->BitmapWidth(), this->keypadButtons[i]->BitmapHeight());
      this->keypadButtons[i]->Move(keyPositions[i][0], keyPositions[i][1]);
      this->keypadButtons[i]->SetId(keyIds[digit]);
      this->AddChild(this->keypadButtons[i]);
    }

    this->keypadButtons[10] = new UIBitmapButton();
    this->keypadButtons[10]->SetBitmap((prefix + keyNames[10][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->keypadButtons[10]->SetBitmap((prefix + keyNames[10][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->keypadButtons[10]->SetBitmap((prefix + keyNames[10][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->keypadButtons[10]->SetSize(this->keypadButtons[10]->BitmapWidth(), this->keypadButtons[10]->BitmapHeight());
    this->keypadButtons[10]->Move(keyPositions[10][0], keyPositions[10][1]);
    this->keypadButtons[10]->SetId(keyIds[10]);
    this->AddChild(this->keypadButtons[10]);
  }

  this->actionButtons[0]->Enable(0);

  switch (g_session.m_passwordWndMode) {
  case PASSWORDWND_MODE_ASK:
    this->actionButtons[0]->Enable(1);
    this->actionButtons[3]->Enable(0);
    break;
  case PASSWORDWND_MODE_NOTSET:
  case PASSWORDWND_MODE_NEW: {
    UIButton* button = this->actionButtons[1];
    button->SetDisabled(1);
    button->Invalidate();
    button = this->actionButtons[2];
    button->SetDisabled(1);
    button->Invalidate();
    break;
  }
  }
  this->actionButtons[2]->Enable(0);

  this->instructionText = new UIStaticText();
  this->instructionText->SetSize(300, 15);
  this->instructionText->SetText(LookupMessage(MSI_SECOND_PASSWORD_INFO_1), 0);
  this->instructionText->Move(200, 30);
  this->AddChild(this->instructionText);

  UIStaticText* notice = new UIStaticText();
  notice->SetSize(320, 15);
  notice->SetText(LookupMessage(MSI_SECOND_PASSWORD_INFO_2), 0);
  notice->Move(200, 50);
  this->AddChild(notice);
}

// OFFSET: 0x00868880
// FUNCTION: fn_10965
void UIStaticText::SetTextFitted(const char* value) {
  this->tooltip = value;
  this->tooltipEnabled = 0;

  if (this->geometry.surface != nullptr) {
    int width = this->TextWidth(value, 0, this->fontFamily, this->fontHeight, this->bold, 0);
    this->TextWidth("...", 0, this->fontFamily, this->fontHeight, this->bold, 0);

    if (this->geometry.width >= width) {
      this->text = value;
    } else {
      this->tooltipEnabled = 1;
      this->text = value;
      std::string truncated = value;
      while (this->geometry.width < width) {
        if (truncated.size() <= 1) {
          this->text = truncated + "...";
          break;
        }

        if (truncated.size() >= 2) {
          const std::size_t size = truncated.size();
          if (truncated[size - 2] < 0 && truncated[size - 1] < 0) {
            truncated.resize(size - 2);
          } else {
            truncated.resize(size - 1);
          }
        }

        this->text = truncated + "...";
        width = this->TextWidth(this->text.c_str(), 0, this->fontFamily, this->fontHeight, this->bold, 0);
      }
    }
  } else {
    this->text = value;
  }

  this->Invalidate();
}

// OFFSET: 0x00887440
// FUNCTION: fn_11337
void UIBarGraph2::Paint() {
  constexpr float fullPercentage = 100.0f;
  if (this->m_vertical != 0) {
    this->ClearSurface(RGB(this->m_backgroundRed, this->m_backgroundGreen, this->m_backgroundBlue));
    if (this->m_value != 0.0f) {
      const int fillHeight = static_cast<int>(this->geometry.height * this->m_value / fullPercentage);
      this->FillRegion(0, this->geometry.height - fillHeight, this->geometry.width, fillHeight,
        RGB(this->m_fillRed, this->m_fillGreen, this->m_fillBlue));
    }
    return;
  }

  this->FillRegion(0, 0, this->geometry.width, this->geometry.height, 0x00FFFF00);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, RGB(this->m_backgroundRed, this->m_backgroundGreen, this->m_backgroundBlue));
  if (0.0f != this->m_value) {
    this->FillRegion(1, 1, static_cast<int>((this->geometry.width - 2) * this->m_value / fullPercentage), this->geometry.height - 2,
      RGB(this->m_fillRed, this->m_fillGreen, this->m_fillBlue));
  }

  char text[12];
  sprintf(text, "%3ld%%", static_cast<long>(this->m_value));
  this->DrawTextAt((this->geometry.width >> 1) - 20, (this->geometry.height >> 1) - 7,
    text, 0, 1, 16, 0xFFFF, 0, 0
  );
}

// OFFSET: 0x00887600
// FUNCTION: fn_11338
void UIBarGraph4::Paint() {
  if (!this->m_current || !this->m_maximum || *this->m_maximum < *this->m_current) {
    return;
  }

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(26, 2, red, green, blue);
  this->ClearSurface(RGB(red, green, green));
  g_skinInfo.PaletteChannels(30, 2, red, green, blue);
  this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, RGB(red, green, blue));

  if (*this->m_maximum == 0) {
    return;
  }

  const float ratio = static_cast<float>(*this->m_current) / static_cast<float>(*this->m_maximum);
  if (0.0f == ratio) {
    return;
  }

  g_skinInfo.PaletteChannels(2, 6, red, green, blue);
  if (!this->m_plainColor && ratio * 100.0f < 25.0f) {
    red = 255;
    green = 0;
    blue = 0;
  }
  this->FillRegion(1, 1, static_cast<int>(static_cast<float>(this->geometry.width - 2) * ratio), this->geometry.height - 2, RGB(red, green, blue));
}

// OFFSET: 0x00887790
// FUNCTION: fn_11339
void UIBarGraph::Paint() {
  auto* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\gze_bg.bmp")));
  this->DrawBitmap(0, 0, background, false);
  if (0.0f == this->m_value) {
    return;
  }

  std::string color;
  if (this->m_value < 25.0f) {
    color = "red";
  } else {
    color = "blue";
  }
  const int fill = (this->geometry.width - 8) * static_cast<int>(this->m_value) / 100;

  auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_left.bmp").c_str())));
  this->DrawBitmap(0, 0, left, true);

  auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_mid.bmp").c_str())));
  for (int x = 0; x < fill; ++x) {
    this->DrawBitmap(x + 4, 0, middle, true);
  }

  auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_right.bmp").c_str())));
  this->DrawBitmap(fill + 4, 0, right, true);
}

// OFFSET: 0x00887CB0
// FUNCTION: fn_11340
void UIBarGraphHomun::Paint() {
  if (!this->m_current || !this->m_maximum) {
    return;
  }

  const std::int64_t current = this->m_current();
  const std::int64_t maximum = this->m_maximum();
  if (maximum < current) {
    return;
  }

  this->ClearSurface(0xFFFF00FF);
  auto* backLeft = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\gze_bg_left.bmp")));
  auto* backMiddle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\gze_bg_mid.bmp")));
  auto* backRight = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\gze_bg_right.bmp")));
  if (backLeft && backMiddle && backRight) {
    this->DrawBitmap(0, 0, backLeft, false);
    for (std::int64_t x = 0; x < this->geometry.width - backLeft->image.width - backRight->image.width; ++x) {
      this->DrawBitmap(static_cast<int>(x) + backLeft->image.width, 0, backMiddle, false);
    }
    this->DrawBitmap(this->geometry.width - backRight->image.width, 0, backRight, false);
  }

  if (0 == maximum) {
    return;
  }

  const double ratio = static_cast<double>(current) / static_cast<double>(maximum);
  if (0.0 == ratio) {
    return;
  }

  std::string color = "blue";
  if (ratio < 0.25) {
    color = "red";
  }
  const int fill = static_cast<int>(static_cast<double>(this->geometry.width - 8) * ratio);

  auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_left.bmp").c_str())));
  this->DrawBitmap(0, 0, left, true);

  auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_mid.bmp").c_str())));
  for (int x = 0; x < fill; ++x) {
    this->DrawBitmap(x + 4, 0, middle, true);
  }

  auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_right.bmp").c_str())));
  this->DrawBitmap(fill + 4, 0, right, true);

  this->DrawCenteredText(0, -2, FormatOwnedString("%3I64d  /  %3I64d", current, maximum).c_str(), this->geometry.width, 1, 13, 0, 0);
}

// OFFSET: 0x008882C0
// FUNCTION: fn_11341
void UIBarGraphPlayer::Paint() {
  if (!this->m_current || !this->m_maximum) {
    return;
  }

  const std::int64_t current = this->m_current();
  const std::int64_t maximum = this->m_maximum();
  if (maximum < current) {
    return;
  }

  CBitmapRes* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\gze_bg1.bmp")));
  this->DrawBitmap(0, 0, background, false);
  if (0 == maximum) {
    return;
  }

  const double ratio = static_cast<double>(current) / static_cast<double>(maximum);
  std::string color = "blue";
  if (ratio < 0.25) {
    color = "red";
  }
  const int fill = static_cast<int>(static_cast<double>(this->geometry.width - 8) * ratio);

  auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_left.bmp").c_str())));
  this->DrawBitmap(0, 0, left, true);

  auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_mid.bmp").c_str())));
  for (int x = 0; x < fill; ++x) {
    this->DrawBitmap(x + 4, 0, middle, true);
  }

  auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_right.bmp").c_str())));
  this->DrawBitmap(fill + 4, 0, right, true);

  this->DrawCenteredText(0, -2, FormatOwnedString("%3I64d  /  %3I64d", current, maximum).c_str(), this->geometry.width, 1, 13, 0, 0);
}

// OFFSET: 0x008887A0
// FUNCTION: fn_11342
void UIBarGraphPlayerAP::Paint() {
  if (!this->m_current || !this->m_maximum) {
    return;
  }

  const std::int64_t current = this->m_current();
  const std::int64_t maximum = this->m_maximum();
  if (maximum < current) {
    return;
  }

  CBitmapRes* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\gze_bg1.bmp")));
  this->DrawBitmap(0, 0, background, false);
  if (maximum > 0) {
    const double ratio = static_cast<double>(current) / static_cast<double>(maximum);
    if (ratio > 0.0) {
      std::string color = "blue";
      if (1.0 == ratio) {
        color = "red";
      }

      const int fill = static_cast<int>(static_cast<double>(this->geometry.width - 8) * ratio);

      auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_left.bmp").c_str())));
      this->DrawBitmap(0, 0, left, true);

      auto* middle = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_mid.bmp").c_str())));
      for (int x = 0; x < fill; ++x) {
        this->DrawBitmap(x + 4, 0, middle, true);
      }

      auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(("유저인터페이스\\basic_interface\\gze" + color + "_right.bmp").c_str())));
      this->DrawBitmap(fill + 4, 0, right, true);
    }
  }

  this->DrawCenteredText(0, -2, FormatOwnedString("%3I64d  /  %3I64d", current, maximum).c_str(), this->geometry.width, 1, 13, 0, 0);
}
#include "UI/Window/WindowId.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "UI/Window/UIEnums.h"
#include "Client/Replay/Replay.h"
#include "UI/Window/WindowPolicy.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Lists/UIListBox.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include <cstdio>
#include "UI/Text/UITextViewer.h"
#include "UI/Text/UIString.h"
#include "UI/Login/UIDescriptRace.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Resource/MSGSTRINGID.h"
#include <timeapi.h>

// OFFSET: 0x0086CC20
// FUNCTION: fn_11035
UIComboBoxDefWnd::UIComboBoxDefWnd()
    : UIWindow(0), button(nullptr), list(nullptr), label(nullptr), borderless(0), expanded(0), red(255), green(255), blue(255), borderRed(0),
      borderGreen(0), borderBlue(0), dropdownHeight(40) {
}

// OFFSET: 0x00870680
// FUNCTION: fn_45656
UIComboBoxDefWnd::~UIComboBoxDefWnd() = default;

// OFFSET: 0x00870CE0
// FUNCTION: fn_51355
UIItemStoreComboBoxWnd::~UIItemStoreComboBoxWnd() = default;



// OFFSET: 0x00889D60
// FUNCTION: fn_11352
void UIComboBoxDefWnd::Paint() {
  if (this->borderless == 0) {
    RECT rectangle = {0, 0, this->geometry.width, this->geometry.height};
    this->FillSurface(RGB(this->borderRed, this->borderGreen, this->borderBlue), &rectangle);

    const int borderInset = 1;
    SetRect(&rectangle, borderInset, borderInset, this->geometry.width - borderInset, this->geometry.height - borderInset);
    this->FillSurface(RGB(this->red, this->green, this->blue), &rectangle);
  } else {
    this->ClearSurface(RGB(this->red, this->green, this->blue));
  }
}

// OFFSET: 0x00890B50
// FUNCTION: fn_11434
void UIComboBoxDefWnd::OnLBtnUp(int, int) {
  this->SendMsg(nullptr, UM_COMMAND, ID_OPEN_MEMBER_POS_COMBO, 0, 0, 0);
}

// OFFSET: 0x0089F5C0
// FUNCTION: fn_11623
void UIComboBoxDefWnd::Clear() {
  this->list->Clear();
}

// OFFSET: 0x008A15A0
// FUNCTION: fn_11635
std::string UIComboBoxDefWnd::GetSelectedText() {
  return this->label->tooltip.c_str();
}

// OFFSET: 0x008A25F0
// FUNCTION: fn_11641
void UIComboBoxDefWnd::AddOption(std::string text, std::uint32_t color) {
  this->list->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(text.c_str()), color, 0, 0);
}

// OFFSET: 0x008A2700
// FUNCTION: fn_52391
void UIString::SetColor(int red, int green, int blue) {
  this->red = red;
  this->green = green;
  this->blue = blue;
}

// OFFSET: 0x008A2730
// FUNCTION: fn_11642
void UIComboBoxDefWnd::Select(int index) {
  const auto lineText = [](UIListBoxEx* list, int index) { return list->lines[index].text.c_str(); };
  this->list->SendMsg(nullptr, UM_SETCURITEM, index, 0, 0, 0);
  this->label->SetText(lineText(this->list, index), 0);
}

// OFFSET: 0x008A28B0
// FUNCTION: fn_11643
void TrimTrailing(std::string& text, const char* characters) {
  if (!text.empty()) {
    const std::size_t end = text.find_last_not_of(characters) + 1;
    if (end < text.size()) {
      text.erase(end, text.size() - end);
    }
  }
}

// OFFSET: 0x00897E90
// FUNCTION: fn_11544
int UIComboBoxDefWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  const auto lineText = [](UIListBoxEx* list, int index) { return list->lines[index].text.c_str(); };
  switch (message) {
  case UM_COMMAND:
    if (a == ID_OPEN_MEMBER_POS_COMBO) {
      const bool expanded = this->expanded == 0;
      this->expanded = expanded;
      if (expanded) {
        this->Resize(this->geometry.width, this->list->geometry.height + this->geometry.height);
      } else {
        this->Resize(this->geometry.width, this->geometry.height - this->list->geometry.height);
      }
      this->parent->Invalidate();
      this->Invalidate();
      this->list->Invalidate();
      if (this->Root()) {
        this->Root()->Invalidate();
      }

      if (this->parent) {
        this->parent->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
    }

    return 0;
  case UM_COMBOBOX_SELECTED: {
    const int value = a;
    if (g_windowMgr.WindowPolicy(3, this->parent->geometry.id) == 0 ||
        value < 0) {
      return 0;
    }

    this->label->SetText(lineText(this->list, value), 0);
    this->SendMsg(nullptr, UM_COMMAND, ID_OPEN_MEMBER_POS_COMBO, 0, 0, 0);
    this->parent->SendMsg(this, UM_COMBOBOX_SELECTED, value, 0, 0, 0);
    return 0;
  }
  case UM_CHANGEMSG: {
    const int value = a;
    if (value >= 0) {
      this->label->SetText(lineText(this->list, value), 0);
      this->Invalidate();
    }

    return 0;
  }
  default:
    return this->UIWindow::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x00898940
// FUNCTION: fn_11551
int UIItemStoreComboBoxWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  const auto lineText = [](UIListBoxEx* list, int index) { return list->lines[index].text.c_str(); };
  switch (message) {
  case UM_COMMAND:
    if (a == ID_OPEN_MEMBER_POS_COMBO) {
      this->expanded = this->expanded == 0;

      if (this->expanded) {
        this->list->Show(WINDOW_VISIBLE);
        this->Resize(this->geometry.width, this->list->geometry.height + this->geometry.height);
        this->Move(214, this->geometry.y - this->list->geometry.height);
        this->button->Move(this->geometry.width - this->button->BitmapWidth(), this->geometry.height - this->button->BitmapHeight());
        this->label->Move(2, this->list->geometry.height + 3);
      } else {
        this->list->Show(WINDOW_HIDDEN);
        this->Resize(this->geometry.width, this->geometry.height - this->list->geometry.height);
        this->Move(214, this->list->geometry.height + this->geometry.y);
        this->button->Move(this->geometry.width - this->button->BitmapWidth(), 0);
        this->label->Move(2, 3);
      }

      this->parent->Invalidate();
      this->list->Invalidate();
      this->Invalidate();
    }

    return 0;
  case UM_COMBOBOX_SELECTED: {
    const int value = a;
    if (value < 0) {
      return 0;
    }

    this->label->SetText(lineText(this->list, value), 0);
    this->SendMsg(nullptr, UM_COMMAND, ID_OPEN_MEMBER_POS_COMBO, 0, 0, 0);
    this->parent->SendMsg(this, UM_COMBOBOX_SELECTED, value, 0, 0, 0);
    return 0;
  }
  default:
    return this->UIWindow::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x0086CBA0
// FUNCTION: fn_11034
UIComboBoxDef2Wnd::UIComboBoxDef2Wnd()
    : UIComboBoxDefWnd(), skin(0), alignment(0), textOffset(0), previousTextX(0) {
}

// OFFSET: 0x00870620
// FUNCTION: fn_45655
UIComboBoxDef2Wnd::~UIComboBoxDef2Wnd() = default;


// OFFSET: 0x00889BB0
// FUNCTION: fn_11351
void UIComboBoxDef2Wnd::Paint() {
  this->ClearSurface(0xFFFF00FF);

  if (this->alignment != 1) {
    return;
  }

  const int x = static_cast<int>(
    static_cast<float>(this->geometry.width) * 0.5f - static_cast<float>(this->TextWidth(this->label->GetText().c_str(), 0, 0, 12, 0, 0)) * 0.5f
  );

  if (x != this->previousTextX) {
    this->previousTextX = x;
    this->label->Move(
      static_cast<int>(
        static_cast<float>(this->geometry.width) * 0.5f - static_cast<float>(this->TextWidth(this->label->GetText().c_str(), 0, 0, 12, 0, 0)) * 0.5f
      ),
      (this->textOffset + 3)
    );
    this->label->Invalidate();
  }
}

// OFFSET: 0x00897B30
// FUNCTION: fn_45660
void UINewComboBoxCtrl::Select(int index) {
  this->dropped = false;
  if (index < 0) {
    return;
  }

  if (static_cast<unsigned int>(index) <= this->items.size()) {
    this->label->SetText(this->items[index].c_str(), 0);
  }

  this->selected = index;
  this->parent->SendMsg(this, UM_COMBOBOX_SELECTED, index, 0, 0, 0);
  this->Invalidate();
  this->parent->Invalidate();
  if (this->Root()) {
    this->Root()->Invalidate();
  }
}


// OFFSET: 0x008994B0
// FUNCTION: fn_11555
int UINewComboBoxCtrl::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    if (message != UM_COMBOBOX_SELECTED) {
      return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
    }

    this->dropped = false;
    const int index = argument1;
    if (index < 0) {
      return 0;
    }

    if (static_cast<unsigned int>(index) <= this->items.size()) {
      this->label->SetText(this->items[index].c_str(), 0);
    }

    this->selected = index;
    this->parent->SendMsg(this, UM_COMBOBOX_SELECTED, index, 0, 0, 0);
    this->Invalidate();
    this->parent->Invalidate();
    if (this->Root()) {
      this->Root()->Invalidate();
    }
    return 0;
  }

  if (argument1 == ID_OPEN_MEMBER_POS_COMBO) {
    this->dropped = !this->dropped;
    if (g_windowMgr.comboBoxWnd) {
      g_windowMgr.CloseWindow(WID_COMBOBOXWND);
    }

    if (this->dropped) {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
      const int count = static_cast<int>(this->items.size());
      for (int index = 0; index < count; ++index) {
        window->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->items[index].c_str()), 0, 0, 0);
      }
      window->SendMsg(nullptr, UM_SETCURITEM, this->selected, 0, 0, 0);
      window->Resize(this->geometry.width, count * 16);
      static_cast<UIComboBoxWnd*>(window)->SetOwner(this);
      int x = 0;
      int y = this->geometry.height;
      this->ToScreen(x, y);
      window->Move(x, y);
    }
  }
  return 0;
}

// OFFSET: 0x008A1640
// FUNCTION: fn_11636
void UITextViewEX::AddLineLinks(std::vector<UIString*>::iterator first, std::vector<UIString*>::iterator last) {
  std::vector<UIString*> links;
  for (; first != last; ++first) {
    links.push_back(*first);
  }

  this->lineLinks.push_back(std::vector<UIString*>(links));
}

// OFFSET: 0x008A2480
// FUNCTION: fn_45677
void UITextViewEX::ArrangeLinks() {
  auto link = this->extraLinks.begin();
  const auto last = this->extraLinks.end();
  auto first = link;
  int x = 0;
  for (; link != last; ++link) {
    UIString* label = *link;
    const std::string caption = label->GetText();
    x += label->geometry.width + 5;
    if (x + 15 > this->geometry.width || caption == "\n") {
      this->AddLineLinks(first, link);
      first = link;
      if (label->GetText() == "\n") {
        x = 0;
      } else {
        x = label->geometry.width + 5;
      }
    }
  }

  this->AddLineLinks(first, link);
  this->Refresh();
}

// INLINED
static void TrimLeading(std::string& text, const char* characters) {
  if (!text.empty()) {
    const std::size_t first = text.find_first_not_of(characters);
    if (first != 0) {
      text.erase(0, first);
    }
  }
}

// OFFSET: 0x008A1880
// FUNCTION: fn_11638
void UIString::ParseTags(std::string text) {
  TrimLeading(text, " \t");

  if (text[0] != '<') {
    this->text = text;
    return;
  }

  const std::size_t begin = text.find_first_not_of("<");
  const std::size_t end = text.find_first_of(">", begin);
  std::string tags = text.substr(begin, end - begin);
  std::size_t position = 0;

  for (;;) {
    std::size_t index = tags.find_first_of("=", position);
    if (index == std::string::npos) {
      break;
    }

    std::string key = tags.substr(position, index - position);
    if (key.empty()) {
      break;
    }

    TrimLeading(key, " \t");
    TrimTrailing(key, " \t");

    if (key == "image") {
      const std::size_t start = tags.find_first_of("\"", index) + 1;
      index = tags.find_first_of("\"", start);
      this->image = tags.substr(start, index - start);
      TrimLeading(this->image, " \t");
      TrimTrailing(this->image, " \t");
      TrimLeading(this->image, "\"");
      TrimTrailing(this->image, "\"");
    } else if (key == "color") {
      const std::size_t start = tags.find_first_of(" \t", index) + 1;
      index = tags.find_first_of(" \t", start);
      const std::string value = tags.substr(start, index - start);
      const std::string red = value.substr(0, 2);
      const std::string green = value.substr(2, 2);
      const std::string blue = value.substr(4, 2);
      char* stop;
      this->red = std::strtol(red.c_str(), &stop, 16);
      this->green = std::strtol(green.c_str(), &stop, 16);
      this->blue = std::strtol(blue.c_str(), &stop, 16);
    } else if (key == "link") {
      const std::size_t start = tags.find_first_of("\"", index) + 1;
      index = tags.find_first_of("\"", start);
      this->link = tags.substr(start, index - start);
      TrimLeading(this->link, " \t");
      TrimTrailing(this->link, " \t");
      TrimLeading(this->link, "\"");
      TrimTrailing(this->link, "\"");
      this->red = 10;
      this->green = 10;
      this->blue = 255;
    } else if (key == "font") {
      const std::size_t start = tags.find_first_of("\"", index) + 1;
      index = tags.find_first_of("\"", start);
      this->fontName = tags.substr(start, index - start);
      TrimLeading(this->fontName, " \t");
      TrimTrailing(this->fontName, " \t");
      TrimLeading(this->fontName, "\"");
      TrimTrailing(this->fontName, "\"");
    } else if (key == "bold") {
    } else if (key == "size") {
      const std::size_t start = tags.find_first_of(" \t", index) + 1;
      index = tags.find_first_of(" \t", start);
      const std::string value = tags.substr(start, index - start);
      this->fontSize = std::atoi(value.c_str());
    }

    position = index + 1;
  }

  const std::size_t start = end + 1;
  this->text = text.substr(start, text.find_first_of("<", start) - start);
}

// OFFSET: 0x008A0B10
// FUNCTION: fn_11630
void UIDescriptRace::DrawRaceDescription() {
  if (this->m_race == CREATION_RACE_DORAM && !g_session.m_makeableDoram) {
    return;
  }

  if (this->m_race == CREATION_RACE_HUMAN) {
    this->DrawTextAt(50, 23, LookupMessage(MSI_NEWMAKECHAR_HUMAN), 0, 0, 12, 0x99634C, 1, 0);
    this->DrawTextAt(49, 22, LookupMessage(MSI_NEWMAKECHAR_HUMAN), 0, 0, 12, 0xFFFFFF, 1, 0);
    std::vector<std::string> lines;
    WrapPlainText(LookupMessage(MSI_NEWMAKECHAR_HUMANINFO), lines, 40);
    for (unsigned index = 0; index < lines.size(); ++index) {
      this->DrawTextAt(112, index * 20 + 22, lines[index].c_str(), 0, 0, 12, 0, 0, 0);
    }
  } else if (this->m_race == CREATION_RACE_DORAM) {
    this->DrawTextAt(50, 23, LookupMessage(MSI_NEWMAKECHAR_DORAM), 0, 0, 12, 0x99634C, 1, 0);
    this->DrawTextAt(49, 22, LookupMessage(MSI_NEWMAKECHAR_DORAM), 0, 0, 12, 0xFFFFFF, 1, 0);
    std::vector<std::string> lines;
    WrapPlainText(LookupMessage(MSI_NEWMAKECHAR_DORAMINFO), lines, 40);
    for (unsigned index = 0; index < lines.size(); ++index) {
      this->DrawTextAt(112, index * 20 + 22, lines[index].c_str(), 0, 0, 12, 0, 0, 0);
    }
  }

  const int job = this->m_race != CREATION_RACE_DORAM ? JT_NOVICE : JT_DO_SUMMONER;
  const int action = this->m_noRace != 0 ? 9 : 1;
  int frame = 0;
  for (int layer = 0; layer < 2; ++layer) {
    CActRes* act = nullptr;
    CSprRes* sprite = nullptr;
    CImfRes* imf = nullptr;
    switch (layer) {
      case SPRITE_LAYER_BODY:
        act = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetBodyActionResourceName(job, g_session.m_sex, job, 0)));
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetBodySprName(job, g_session.m_sex, job, 0)));
        imf = static_cast<CImfRes*>(ResourceMgr::Instance().Load(g_session.GetBodyImfName(job, g_session.m_sex, 1, job).c_str()));
        break;
      case SPRITE_LAYER_HEAD: {
        int head = 1;
        act = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetHeadActName(job, g_session.m_sex, &head).c_str()));
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetHeadSprName(job, g_session.m_sex, &head).c_str()));
        imf = static_cast<CImfRes*>(ResourceMgr::Instance().Load(g_session.GetBodyImfName(job, g_session.m_sex, head, job).c_str()));
        break;
      }
    }

    if (this->m_noRace) {
      if (this->m_frameTick + 60 <= timeGetTime()) {
        int next = this->m_frameIndex + 1;
        if (next >= act->FrameCount(action)) {
          next = 0;
        }
        this->m_frameIndex = next;
        this->m_frameTick = timeGetTime();
      }
      frame = this->m_frameIndex;
    }

    const ActionFrame* actionFrame = &act->Frame(action, frame);
    const std::uint32_t* palette = sprite->palette;
    POINT point = imf->GetLongPoint(layer, action, frame);
    if (layer == SPRITE_LAYER_HEAD) {
      const ActionFrame* body =
        &static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetBodyActionResourceName(job, g_session.m_sex, job, 0)))->Frame(action, frame);
      [&]() {
        if (actionFrame->anchorCount != 0 && body->anchorCount != 0 && actionFrame->anchors[0].attachmentId == body->anchors[0].attachmentId) {
          point.x += body->anchors[0].x - actionFrame->anchors[0].x;
          point.y += body->anchors[0].y - actionFrame->anchors[0].y;
        }
      }();
    }

    const SpriteFrameCell& cell = actionFrame->Cell(layer);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    SpriteAtlasRecord record{};
    CTexture* texture;
    if (cell.imageType == 0) {
      texture = g_renderer->atlas.Find(image, palette, record);
      if (!texture) {
        texture = g_renderer->atlas.Insert(image, palette, record);
      }
    } else {
      texture = image->surface;
    }

    this->geometry.surface->DrawSurface(
      cell.x + point.x + 60, cell.y + point.y + 140, texture, static_cast<int>(record.u0 * 256.0f), static_cast<int>(record.v0 * 256.0f), image->width,
      image->height, cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
    );
  }
}

// OFFSET: 0x0089F610
// FUNCTION: fn_11624
void UITextViewEX::SetText(std::string text) {
  std::size_t position = 0;
  for (;;) {
    const std::size_t tag = text.find_first_of("<", position);
    std::string segment = text.substr(position, tag - position);
    int attached = 0;
    if (segment.find_first_not_of(" \t") <= 0) {
      attached = 1;
    }

    TrimLeading(segment, " \t");
    TrimTrailing(segment, " \t");

    std::size_t offset = 0;
    for (;;) {
      const std::size_t caret = segment.find_first_of("^", offset);
      if (offset == caret) {
        const std::size_t next = segment.find_first_of("^", caret + 1);
        std::string colored = segment.substr(caret, next - caret + 7);
        if (colored[0] == '^') {
          std::string color = colored.substr(1, 6);
          std::string words = colored.substr(7, colored.size() - 14);
          std::string red = color.substr(0, 2);
          std::string green = color.substr(2, 2);
          std::string blue = color.substr(4, 2);
          char* stop;
          const int redValue = std::strtol(red.c_str(), &stop, 16);
          const int greenValue = std::strtol(green.c_str(), &stop, 16);
          const int blueValue = std::strtol(blue.c_str(), &stop, 16);
          attached = this->AddWords(words, attached, redValue, greenValue, blueValue);
        }

        offset = next + 7;
      } else if (caret == std::string::npos) {
        this->AddWords(segment.substr(offset, caret - offset), attached, 0, 0, 0);
        break;
      } else {
        attached = this->AddWords(segment.substr(offset, caret - offset), attached, 0, 0, 0);
        const std::size_t next = segment.find_first_of("^", caret + 1);
        std::string colored = segment.substr(caret, next - caret + 7);
        if (colored[0] == '^') {
          std::string color = colored.substr(1, 6);
          std::string words = colored.substr(7, colored.size() - 14);
          std::string red = color.substr(0, 2);
          std::string green = color.substr(2, 2);
          std::string blue = color.substr(4, 2);
          char* stop;
          const int redValue = std::strtol(red.c_str(), &stop, 16);
          const int greenValue = std::strtol(green.c_str(), &stop, 16);
          const int blueValue = std::strtol(blue.c_str(), &stop, 16);
          attached = this->AddWords(words, attached, redValue, greenValue, blueValue);
        }

        offset = next + 7;
        if (offset >= segment.size()) {
          break;
        }
      }
    }

    if (tag == std::string::npos) {
      break;
    }

    const std::size_t close = text.find("<\\end>", tag);
    segment = text.substr(tag, close - tag);
    UIString* link = new UIString();
    link->SetText(100, 100, segment);
    link->Show(WINDOW_HIDDEN);
    this->AddChild(link);
    this->extraLinks.push_back(link);
    position = close + 6;
  }

  this->ArrangeLinks();
}

// OFFSET: 0x008A0480
// FUNCTION: fn_11625
int UITextViewEX::AddWords(std::string text, int attached, int red, int green, int blue) {
  TrimLeading(text, " \t");
  TrimTrailing(text, " \t");

  std::size_t position = 0;
  for (;;) {
    const std::size_t space = text.find_first_of(" \t\n", position);
    std::string word = text.substr(position, space - position);
    if (position == space) {
      if (text[position] != '\n') {
        position = space + 1;
        continue;
      }
      word = "\n";
    } else if (word == "\r") {
      position = space + 1;
      continue;
    }

    if (position >= text.size()) {
      break;
    }

    UIString* label = new UIString();
    label->SetText(100, 100, word);
    label->Show(WINDOW_HIDDEN);
    label->enabled = attached;
    label->red = red;
    label->green = green;
    label->blue = blue;
    attached = 0;
    this->AddChild(label);
    this->extraLinks.push_back(label);
    if (space == std::string::npos) {
      break;
    }

    position = space + 1;
  }

  return attached;
}

// OFFSET: 0x0086CFE0
// FUNCTION: fn_11040
UIComboBox_BmpWnd::UIComboBox_BmpWnd() : UIComboBoxDefWnd() {
}

// OFFSET: 0x00870910
// FUNCTION: fn_51272
UIComboBox_BmpWnd::~UIComboBox_BmpWnd() = default;
