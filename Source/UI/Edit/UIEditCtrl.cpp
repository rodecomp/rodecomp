#include "UI/Window/UIControl.h"
#include "Contents/Items/ItemInfo.h"
#include "UI/RuneSystem/UIRuneSystemWnd.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "UI/Items/UIEquipmentPropertiesWnd.h"
#include "UI/Replay/UISelectReplayDataWnd.h"
#include "UI/Replay/UIReplayListBox.h"
#include "Resource/Bitmap/EmblemResource.h"
#include "Contents/Actors/ActorNameCard.h"
#include "UI/Text/UINameBalloonText.h"
#include "UI/Text/UIBalloonText.h"
#include "Contents/Items/ItemDescription.h"
#include "UI/Items/ThreadFormatBuffer.h"
#include "Network/Packets/InventoryTabPacket.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/ItemFilterEnums.h"
#include "UI/Edit/ItemDropCountMode.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Contents/Items/ItemId.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Render/Text/FontCache.h"
#include "Contents/Items/ItemType.h"
#include "Client/Input/InputCharset.h"
#include "Client/Input/Language.h"
#include "Client/Input/Mouse.h"
#include "Client/Replay/Replay.h"
#include "File/File.h"
#include "Network/TextEncoding.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Text/TextContext.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "UI/Layout/SnapMgr.h"
#include "Contents/Skin/SkinMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Bitmap/BitmapImage.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Contents/Items/ItemDescriptionCopy.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Shop/ItemDrawing.h"
#include "Utility/Text/FormatString.h"
#include "UI/Window/InputFocus.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Render/Renderer.h"
#include "Render/Projection/ScreenRectangle.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Render/Textures/SpritePixels.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UIBmpTextButton2.h"
#include "UI/Buttons/UINaviLinkButton.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Buttons/UITextureButton.h"
#include "UI/Items/UIItemPurchaseWnd.h"
#include "UI/Items/UIParaItemShopWnd.h"
#include "UI/Items/UIItemSellWnd.h"
#include "UI/Items/UIItemSellWnd2.h"
#include "UI/Items/UIItemShopWnd.h"
#include "UI/Items/UIItemShopWnd2.h"
#include "UI/Items/UIItemStoreFindWnd.h"
#include "UI/Items/UIItemStoreSubWnd.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Items/UIItemWnd.h"
#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantItemPurchaseWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"
#include "UI/Shop/UIMerchantItemWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Shop/UINoticeMessageBox_LockSellItem.h"
#include "UI/Skill/UISkillListWnd.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UITab.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Login/UIPasswordWnd.h"
#include "Client/Session/Session.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "UI/Shop/UIMerchantItemPurchaseMSGWnd.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Shop/PriceCommission.h"
#include "UI/Shop/PriceColor.h"
#include "Utility/Text/GroupedInteger.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "UI/Edit/ItemTagRetirement.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Contents/Tables/TipBoxTitles.h"
#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <list>
#include <mbstring.h>
#include <map>
#include <string>
#include <string_view>
#include <windows.h>
#include <timeapi.h>
#include "Contents/Items/ItemLink.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Shop/UIBartermarketWnd.h"
#include "UI/Edit/UIEditPaint.inl"

#include "Resource/MSGSTRINGID.h"
#include "UI/Edit/UIEditCtrlHelpers.h"
#include "UI/Edit/UICandidateWnd.h"
#include "UI/Items/UIMakeTargetProcessWnd.h"

// OFFSET: 0x0047D6B0
// FUNCTION: fn_48945
// GLOBAL: gl_24651
const std::string g_itemLinkOpen = "<ITEML>";
// OFFSET: 0x0047D650
// FUNCTION: fn_48944
// GLOBAL: gl_24652
const std::string g_itemLinkClose = "</ITEML>";
// OFFSET: 0x0047D860
// FUNCTION: fn_48947
// GLOBAL: gl_24647
static const std::string g_editNaviTagBegin = "<NAVIL>";
// OFFSET: 0x0047D800
// FUNCTION: fn_48946
// GLOBAL: gl_24648
static const std::string g_editNaviTagEnd = "</NAVIL>";

// INLINED
static void SetEditTooltip(UIEditCtrl& edit, const char* value) {
  if (value) {
    edit.tooltip = value;
  }
}

// INLINED
static void SetEditBackground(UIEditCtrl& edit, int red, int green, int blue) {
  edit.red = red;
  edit.green = green;
  edit.blue = blue;
  edit.Invalidate();
}


// OFFSET: 0x0084F860
// FUNCTION: fn_10662
UIEditCtrl::UIEditCtrl(const UIEditCtrl& other) : UIWindow(0) {
  this->Border(other.borderRed, other.borderGreen, other.borderBlue);
  SetEditTooltip(*this, other.tooltip.c_str());
  SetEditDisabled(*this, other.disabled);
  this->preserveInput = other.preserveInput;
  [](UIEditCtrl& edit, int value) {
  edit.maximum = value;
  if (edit.maximum > 361) {
    edit.maximum = 361;
  }

  edit.text.reserve(edit.maximum);
  }(*this, other.maximum);
  this->text = other.text;
  this->anchor = other.anchor;
  this->cursor = other.cursor;
  this->mask = static_cast<signed char>(other.mask);
  this->flat = other.flat != 0;
  SetEditBackground(*this, other.red, other.green, other.blue);
  this->textColor = other.textColor;
  this->secondColor = other.secondColor;
  this->firstVisible = other.firstVisible;
  this->textY = other.textY;
  this->invalidatesParent = other.invalidatesParent;
  this->topPadding = other.topPadding;
  this->tagTextLength = other.tagTextLength;
}

// OFFSET: 0x0084FAE0
// FUNCTION: fn_10663
UIEditCtrl::UIEditCtrl() : UIWindow(0), borderRed(0), borderGreen(0), borderBlue(0), tooltip(""), disabled(0), preserveInput(0) {
  [](UIEditCtrl& edit, int value) {
  edit.maximum = value;
  if (edit.maximum > 361) {
    edit.maximum = 361;
  }

  edit.text.reserve(edit.maximum);
  }(*this, 255);
  this->cursor = 0;
  this->anchor = 0;
  this->mask = 0;
  this->flat = 1;
  this->red = 255;
  this->green = 255;
  this->blue = 255;
  this->textColor = 0;
  this->secondColor = 0xFFFFFFFF;
  this->firstVisible = 0;
  this->textY = 0;
  this->invalidatesParent = 0;
  this->topPadding = 0;
  this->tagTextLength = 0;
}

// OFFSET: 0x008517E0
// FUNCTION: fn_10694
UIEditCtrl::~UIEditCtrl() = default;

// OFFSET: 0x005C3210
// FUNCTION: fn_03552
bool UIEditCtrl::IsEditable() {
  return this->disabled == 0;
}

// OFFSET: 0x0085CCA0
// FUNCTION: fn_10807
void UIEditCtrl::Paint() {
  int backRed = this->red;
  int backGreen = this->green;
  int backBlue = this->blue;
  if (this->disabled) {
    backRed = backRed > 30 ? backRed - 30 : backRed;
    backGreen = backGreen > 30 ? backGreen - 30 : backGreen;
    if (backBlue > 30) {
      backBlue -= 30;
    }
  }

  this->textY = 0;

  if (this->flat == 0) {
    RECT rectangle{0, 0, this->geometry.width, this->geometry.height};
    this->FillSurface(RGB(this->borderRed, this->borderGreen, this->borderBlue), &rectangle);
    SetRect(&rectangle, 1, 1, this->geometry.width - 1, this->geometry.height - 1);
    this->FillSurface(RGB(backRed, backGreen, backBlue), &rectangle);
  } else {
    this->ClearSurface(RGB(backRed, backGreen, backBlue));
  }

  this->textY = this->topPadding + 2;
  this->PaintText();
}

// OFFSET: 0x0085AAB0
// FUNCTION: fn_10783
void UIEditCtrl::OnBeginEdit() {
  g_serverLanguage->ResetInput();
  g_serverLanguage->ReplaceInput(this->text.c_str());
  g_serverLanguage->SetPassword(this->mask != 0);
  this->SelectAll();
}

// OFFSET: 0x0085E3B0
// FUNCTION: fn_10826
void UIEditCtrl::OnFinishEdit(bool) {
  this->Synchronize();
  this->Invalidate();
}

// OFFSET: 0x0085E400
// FUNCTION: fn_10828
void UIWhisperEditCtrl::OnFinishEdit(bool retained) {
  this->AddHistory();
  this->Synchronize();
  this->Invalidate();
}

// OFFSET: 0x0085EC20
// FUNCTION: fn_10842
void UIEditCtrl::OnLBtnDown(int, int) {
  if (this->disabled == 0) {
    g_windowMgr.SetFocus(this);
  }
}

// OFFSET: 0x0085F390
// FUNCTION: fn_10860
void UIEditCtrl::OnMouseHover(int x, int y) {
  if (this->disabled != 0) {
    return;
  }

  this->OnMouseMove(x, y);

  if (!this->tooltip.empty()) {
    x = 10;
    y = -20;
    this->ToScreen(x, y);
    g_modeMgr.currentMode->ShowTooltip(this->tooltip.c_str(), x, y, -1, false, true);
  }
}

// OFFSET: 0x008641C0
// FUNCTION: fn_10914
int UIEditCtrl::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_DEFPUSH:
    UIWindow::SendMsg(sender, message, a, b, c, d);
    if (this->preserveInput == 0) {
      g_serverLanguage->ResetInput();
    }
    return 0;
  case UM_TEXT_LBTN_UP:
    if (c > 0) {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);

      if (window) {
        window->SendMsg(nullptr, UM_ITEMEXPLANATION, c, 0, 0, 0);
      }
    }
    break;
  case UM_INSERT_ITEM_LINK: {
    const char* value = reinterpret_cast<const char*>(a);
    const std::string name = GetNavigationLinkParser()->FormatNavigationLink(value, false);
    this->FitTextToWidth(name, this->geometry.width / 2);
    std::string display = "<";
    display += name;
    display += ">";
    bool removed = false;
    std::string before;
    std::size_t position = 0;
    std::size_t oldBytes = 0;

    for (auto entry = this->links.begin(); entry != this->links.end();) {
      if ((*entry)->geometry.id == ID_NAVI_LINK) {
        removed = true;
        const std::string linkName = GetNavigationLinkParser()->FormatNavigationLink(static_cast<UINaviLinkButton*>(*entry)->Link(), false);
        this->FitTextToWidth(linkName, this->geometry.width / 2);
        std::string old = "<";
        old += linkName;
        old += ">";

        oldBytes = std::strlen(old.c_str());
        position = this->text.find(old);

        if (position != std::string::npos) {
          before = this->text.substr(0, position);
        }

        this->RemoveChild(*entry, 1);
        entry = this->links.erase(entry);
      } else {
        ++entry;
      }
    }

    if (!_mbsstr(reinterpret_cast<const unsigned char*>(value), reinterpret_cast<const unsigned char*>(g_editNaviTagBegin.c_str())) &&
        !_mbsstr(reinterpret_cast<const unsigned char*>(value), reinterpret_cast<const unsigned char*>(g_editNaviTagEnd.c_str()))) {
      this->SetText(value);
      break;
    }

    const std::string prospective = this->text + GetNavigationLinkParser()->DisplayNavigationLink(value);

    if (static_cast<unsigned>(this->maximum) < prospective.size()) {
      break;
    }

    if (!removed) {
      this->text += GetNavigationLinkParser()->DisplayNavigationLink(value);
    } else if (position != std::string::npos) {
      before += display;
      before += this->text.substr(position + oldBytes);
      this->text = before;
    }

    this->SetText(this->text.c_str());
    this->anchor = this->cursor = static_cast<int>(this->text.size());
    g_serverLanguage->Select(this->cursor, this->cursor);

    auto* button = new UINaviLinkButton();

    button->Configure(display.c_str(), 0x009E68F0, 0, 12, 0, 0);
    button->SetId(ID_NAVI_LINK);
    button->link = GetNavigationLinkParser()->ExtractNavigationLink(value);
    this->AddChild(button);
    this->links.push_back(button);
    break;
  }
  }

  UIWindow::SendMsg(sender, message, a, b, c, d);
  return 0;
}

// OFFSET: 0x005C44E0
// FUNCTION: fn_03561
int UIEditCtrl::GetWindowType() {
  return WINDOW_TYPE_EDIT;
}

// OFFSET: 0x008680D0
// FUNCTION: fn_10952
void UIEditCtrl::SetText(const char* value) {
  this->text.assign(value, std::strlen(value));
  this->Trim();

  if (g_windowMgr.GetHoverWindow() == this) {
    g_serverLanguage->ResetInput();
    g_serverLanguage->ReplaceInput(this->text.c_str());
  }

  this->SelectAll();

  if (this->parent) {
    this->parent->Invalidate();
  }
}

// OFFSET: 0x00856980
// FUNCTION: fn_10755
void UIEditCtrl::PaintText() {
  this->PaintTextWithPolicy(nullptr, 0, false);
}

// OFFSET: 0x00858D50
// FUNCTION: fn_10768
int UIEditCtrl::Length() const {
  return static_cast<int>(g_windowMgr.GetHoverWindow() == this ? g_serverLanguage->text.size() : this->text.size());
}

// OFFSET: 0x00858D20
// FUNCTION: fn_10767
const char* UIEditCtrl::Text() {
  if (g_windowMgr.GetHoverWindow() == this) {
    this->Synchronize();
  }

  return this->text.c_str();
}

// OFFSET: 0x00858D80
// FUNCTION: fn_10769
std::string UIEditCtrl::LinkedText() {
  return this->linkedText;
}

// OFFSET: 0x00858F30
// FUNCTION: fn_10771
std::string UIEditCtrl3::TakePendingText() {
  std::string result;
  for (std::size_t i = 0; i < this->pendingText.size(); ++i) {
    result.append(this->pendingText[i]);
  }
  this->pendingText.clear();
  return result;
}

// OFFSET: 0x008590E0
// FUNCTION: fn_10772
int UIEditCtrl::HasItemLinkTag(const std::string& text) {
  return text.find(g_itemLinkOpen) != std::string::npos || text.find(g_itemLinkClose) != std::string::npos;
}

// OFFSET: 0x00859170
// FUNCTION: fn_10773
int UIEditCtrl::HasNaviLinkTag(const std::string& text) {
  return text.find(g_editNaviTagBegin) != std::string::npos || text.find(g_editNaviTagEnd) != std::string::npos;
}

// OFFSET: 0x00865DD0
// FUNCTION: fn_10937
void UIEditCtrl::Background(int red, int green, int blue) {
  this->red = red;
  this->green = green;
  this->blue = blue;
  this->Invalidate();
}

// OFFSET: 0x00865E00
// FUNCTION: fn_10938
void UIEditCtrl::Border(int red, int green, int blue) {
  this->borderRed = red;
  this->borderGreen = green;
  this->borderBlue = blue;
}

// OFFSET: 0x00865E30
// FUNCTION: fn_10939
void UIEditCtrl3::SetTagColor(std::uint32_t color) {
  for (auto it = this->entries.begin(); it != this->entries.end(); ++it) {
    for (unsigned index = 0; index < it->size(); ++index) {
      (*it)[index]->m_normalColor = color;
      (*it)[index]->m_color = color;
      (*it)[index]->m_hoverColor = color;
    }
  }
}

// OFFSET: 0x008542B0
// FUNCTION: fn_45635
void UIEditCtrl3::ClearTags() {
  for (auto entry = this->entries.begin(); entry != this->entries.end();) {
    for (unsigned index = 0; index < entry->size(); ++index) {
      this->RemoveChild((*entry)[index], 1);
    }
    std::vector<UIItemTagButton*> buttons;
    buttons.swap(*entry);
    entry = this->entries.erase(entry);
  }
  this->entries.clear();
}

// INLINED
void UIEditCtrl::TextColor(std::uint32_t primary, std::uint32_t secondary) {
  this->secondColor = secondary;
  this->textColor = primary;
  this->Invalidate();
}

// OFFSET: 0x00868570
// FUNCTION: fn_10960
void UIEditCtrl::TextColor(int red, int green, int blue, std::uint32_t secondary) {
  this->textColor = RGB(red, green, blue);
  this->secondColor = secondary;
  this->Invalidate();
}

// OFFSET: 0x00856EB0
// FUNCTION: fn_10756
void UIEditCtrl3::DrawBlinkingCaret(const std::uint32_t& color) {
  if (1 == timeGetTime() / 500 % 2 || (g_windowMgr.IsHoverOnWindow01C8Button() && !g_windowMgr.inputSuggestionsEnabled)) {
    return;
  }

  this->DrawTextAt(1, 0, "|", 0, 0, 12, color, 0, 0);
}

// OFFSET: 0x00857040
// FUNCTION: fn_10759
void UIEditCtrl::DrawSelection(int x, int width) {
  if (x < 3) {
    width += x - 3;
  }
  const int extent = width;
  const int left = x >= 3 ? x : 3;
  const int right = this->geometry.width;

  if (left < right && extent > 0) {
    unsigned red, green, blue;
    g_skinInfo.PaletteChannels(6, 2, red, green, blue);
    this->FillRegion(left, 0, left + extent > right ? right - left : extent, this->geometry.height, RGB(red, green, blue));
  }
}

// OFFSET: 0x00869E30
// FUNCTION: fn_10975
void UIChatEditCtrl::PushHistory() {
  if (this->Length() == 0) {
    return;
  }

  if (this->historyIndex == static_cast<int>(this->history.size())) {
    if (this->history.size() >= static_cast<unsigned>(this->historyLimit)) {
      --this->historyIndex;
      this->history.erase(this->history.begin());
    }
    if (g_windowMgr.GetHoverWindow() == this) {
      this->Synchronize();
    }
    this->history.push_back(std::string(this->text.c_str()));
  } else {
    if (g_windowMgr.GetHoverWindow() == this) {
      this->Synchronize();
    }
    this->history[this->historyIndex] = this->text.c_str();
  }

  ++this->historyIndex;
  if (this->historyIndex == static_cast<int>(this->history.size())) {
    this->SetText("");
  } else {
    this->SetText(this->history[this->historyIndex].c_str());
  }
}

// OFFSET: 0x0086A060
// FUNCTION: fn_10976
void UIWhisperEditCtrl::AddHistory() {
  if (this->Length() == 0) {
    this->historyIndex = static_cast<int>(this->history.size());
    return;
  }

  for (std::size_t index = 0; index < this->history.size(); ++index) {
    if (g_windowMgr.GetHoverWindow() == this) {
      this->Synchronize();
    }
    if (this->history[index] == this->text.c_str()) {
      return;
    }
  }

  if (this->historyIndex == static_cast<int>(this->history.size())) {
    if (this->history.size() >= 30) {
      --this->historyIndex;
      this->history.erase(this->history.begin());
    }
    if (g_windowMgr.GetHoverWindow() == this) {
      this->Synchronize();
    }
    this->history.push_back(std::string(this->text.c_str()));
  } else {
    bool found = false;
    for (std::size_t index = 0; index < this->history.size(); ++index) {
      if (g_windowMgr.GetHoverWindow() == this) {
        this->Synchronize();
      }
      if (this->history[index] == this->text.c_str()) {
        this->historyIndex = static_cast<int>(index);
        found = true;
        break;
      }
    }

    if (!found) {
      if (g_windowMgr.GetHoverWindow() == this) {
        this->Synchronize();
      }
      this->history.push_back(std::string(this->text.c_str()));
      this->historyIndex = static_cast<int>(this->history.size()) - 1;
    }
  }

  if (this->historyIndex == static_cast<int>(this->history.size())) {
    this->SetText("");
  } else {
    this->SetText(this->history[this->historyIndex].c_str());
  }
}

// OFFSET: 0x0086A550
// FUNCTION: fn_10977
void UIEditCtrl::MoveCandidateWindow(int x) {
  UIWindow* window = g_windowMgr.candidateWnd;
  if (window == nullptr) {
    return;
  }

  int left = x;
  int top = this->geometry.height + 6;
  this->ToScreen(left, top);

  if (window->geometry.width + left > g_renderer->viewport.width) {
    left = g_renderer->viewport.width - window->geometry.width;
  }

  if (window->geometry.height + top > g_renderer->viewport.height) {
    top += -12 - this->geometry.height - window->geometry.height;
  }

  window->Move(left, top);
}

// OFFSET: 0x0086A5E0
// FUNCTION: fn_10978
void UIEditCtrl::MoveReadingWindow(int x) {
  UIWindow* window = g_windowMgr.keyStrokeWnd;
  if (window == nullptr) {
    return;
  }

  int left = x;
  int top = this->geometry.height + 6;
  this->ToScreen(left, top);

  if (window->geometry.width + left > g_renderer->viewport.width) {
    left = g_renderer->viewport.width - window->geometry.width;
  }

  if (window->geometry.height + top > g_renderer->viewport.height) {
    top += -12 - this->geometry.height - window->geometry.height;
  }

  window->Move(left, top);
}

// OFFSET: 0x008570D0
// FUNCTION: fn_10760
void UIBmpTextButton2::DrawLabels() {
  for (unsigned index = 0; index < this->labels.size(); ++index) {
    if (this->labels[index].text.size() == 0) {
      continue;
    }

    int x = this->labels[index].x;
    int y = this->labels[index].y;
    int shadowX = 0;
    int shadowY = 0;

    if (x == -1000) {
      const int width =
        this->TextWidth(this->labels[index].text.c_str(), this->labels[index].text.size(), 0, this->labels[index].height, this->labels[index].bold, 0);
      x = static_cast<int>((this->geometry.width - width) * 0.5);
    }

    if (y == -1000) {
      const int height =
        this->TextHeight(this->labels[index].text.c_str(), this->labels[index].text.size(), 0, this->labels[index].height, this->labels[index].bold, 0);
      y = static_cast<int>((this->geometry.height - height) * 0.5);
    }

    std::uint32_t color = this->labels[index].color;
    std::uint32_t shadowColor = 0xE6E6E6;

    switch (this->geometry.state) {
    case BUTTON_STATE_NORMAL:
      shadowX = x + 1;
      shadowY = y + 1;
      shadowColor = 0xD7D7D7;
      break;
    case BUTTON_STATE_HOVER:
      shadowX = x + 1;
      shadowY = y + 1;
      shadowColor = 0xC7A796;
      break;
    case BUTTON_STATE_PRESSED:
      shadowX = x;
      shadowY = y;
      shadowColor = 0xFFFFFF;
      ++x;
      ++y;
      break;
    case BUTTON_STATE_DISABLED:
      color = 0xADADAD;
      shadowX = x + 1;
      shadowY = y + 1;
      shadowColor = 0xD7D7D7;
      break;
    }

    if (this->labels[index].shadow == 1) {
      this->DrawTextAt(shadowX, shadowY, this->labels[index].text.c_str(), 0, 0, this->labels[index].height, shadowColor, this->labels[index].bold, 0);
    }

    this->DrawTextAt(x, y, this->labels[index].text.c_str(), 0, 0, this->labels[index].height, color, this->labels[index].bold, 0);
  }
}

// OFFSET: 0x008572F0
// FUNCTION: fn_10761
void UITextureButton::VisitChildren() {
  CTexture* texture = nullptr;

  switch (this->geometry.state) {
  case BUTTON_STATE_NORMAL:
    if (this->toggleEnabled == 1 && this->toggled == 1) {
      texture = g_texMgr.Load(this->pressedTexture.c_str(), 0, false, true, false);
    } else {
      texture = g_texMgr.Load(this->normalTexture.c_str(), 0, false, true, false);
    }
    break;
  case BUTTON_STATE_HOVER:
    texture = g_texMgr.Load(this->hoverTexture.c_str(), 0, false, true, false);
    break;
  case BUTTON_STATE_PRESSED:
    texture = g_texMgr.Load(this->pressedTexture.c_str(), 0, false, true, false);
    break;
  }

  if (this->m_disabled == 1 && this->disabledTexture.size() > 0) {
    texture = g_texMgr.Load(this->disabledTexture.c_str(), 0, false, true, false);
  }

  DrawTextureRegion(
    static_cast<float>(this->geometry.x), static_cast<float>(this->geometry.y), static_cast<float>(texture->Width()),
    static_cast<float>(texture->Height()), 0xFFFFFFFF, texture
  );
}

// INLINED
static int PositionWithin(int size, int position, int limit) {
  const int result = limit < size + position ? limit - size : position;
  return position >= 0 ? result : 0;
}

// OFFSET: 0x00858830
// FUNCTION: fn_52446
void KeepWithin(int width, int height, UIWindow* window) {
  if (window) {
    const int x = PositionWithin(window->geometry.width, window->geometry.x, width);
    const int y = PositionWithin(window->geometry.height, window->geometry.y, height);
    window->Move(x, y);
  }
}

// OFFSET: 0x00858890
// FUNCTION: fn_51447
int UIEditCtrl3::WrappedTextHeight() {
  std::string display;
  const char* prefix = g_serverLanguage->Prefix(false);
  display = prefix + this->text;

  int width = this->geometry.width - 6;
  if (this->scrollEnabled != 0) {
    width += 3 - this->scrollBar->geometry.width;
  }

  std::vector<std::string> lines;
  std::vector<bool> breaks;
  this->WrapTextWithBreaks(display.c_str(), &lines, &breaks, width);
  this->WrapLines(lines);
  return static_cast<int>(lines.size()) * this->lineHeight;
}

// OFFSET: 0x00858BE0
// FUNCTION: fn_10765
int UISpriteButton::FrameHeight(int action, int frame) {
  auto* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(this->spriteName.c_str()));
  auto* actions = static_cast<CActRes*>(ResourceMgr::Instance().Load(this->actionName.c_str()));
  return sprite->images[0][actions->Frame(action, frame).cells[0].image]->height;
}

// OFFSET: 0x00858C50
// FUNCTION: fn_10766
int UISpriteButton::FrameWidth(int action, int frame) {
  auto* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(this->spriteName.c_str()));
  auto* actions = static_cast<CActRes*>(ResourceMgr::Instance().Load(this->actionName.c_str()));
  return sprite->images[0][actions->Frame(action, frame).cells[0].image]->width;
}

// OFFSET: 0x00896BC0
// FUNCTION: fn_11518
void UIEditCtrl_Custom::Synchronize() {
  const int previousCursor = this->cursor;
  g_serverLanguage->CopyDisplayText(this->text);
  g_serverLanguage->Selection(this->anchor, this->cursor);
  this->Trim();

  bool clamped = false;
  if (static_cast<unsigned>(this->cursor) > this->text.size() || static_cast<unsigned>(this->anchor) > this->text.size()) {
    this->anchor = std::min<unsigned>(this->anchor, this->text.size());
    this->cursor = std::min<unsigned>(this->cursor, this->text.size());
    g_serverLanguage->Select(this->anchor, this->cursor);
    clamped = true;
  }

  if (this->cursor == 0) {
    this->firstVisible = 0;
    return;
  }

  std::string visible;

  if (static_cast<unsigned>(std::abs(g_serverLanguage->cursor - g_serverLanguage->anchor)) >= this->text.size()) {
    this->firstVisible = 0;
  }

  if (this->cursor > previousCursor || clamped == true) {
    int before = 0;

    if (this->firstVisible != 0) {
      before = this->TextWidth(this->text.c_str(), this->firstVisible, 0, 12, this->labelBold, 0);
    }

    if (this->TextWidth(this->text.c_str(), this->cursor, 0, 12, this->labelBold, 0) + 3 - before > this->geometry.width - 12) {
      const char* end = this->text.c_str() + this->text.size();
      const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), this->text.c_str(), 0);

      while (this->TextWidth(next, 0, 0, 12, this->labelBold, 0) + 3 > this->geometry.width - 12 && next < end) {
        next = CharNextExA(static_cast<WORD>(g_textCodePage), next, 0);
      }

      this->firstVisible = std::min<unsigned>(this->firstVisible + (this->cursor - previousCursor), this->cursor - std::strlen(next));
    }
  } else if (this->cursor < previousCursor) {
    if (this->TextWidth(this->text.c_str(), this->cursor, 0, 12, this->labelBold, 0) + 3 < this->geometry.width - 12 && this->firstVisible > this->cursor) {
      this->firstVisible += this->cursor - previousCursor;
    }

    this->firstVisible = std::max(this->firstVisible, 0);
  }
}

// OFFSET: 0x00854130
// FUNCTION: fn_10746
int UIEditCtrl3::DecodeLinkNumber(std::string text) {
  char digits[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int value = 0;
  const int size = static_cast<int>(text.size()) + 1;
  char* characters = new char[size];
  strcpy_s(characters, size, text.c_str());

  const int length = size - 1;
  for (int position = 0; position < length; ++position) {
    for (int digit = 0; digit < 62; ++digit) {
      if (digits[digit] != characters[position]) {
        continue;
      }

      int weight = 1;
      for (int power = 1; power < length - position; ++power) {
        weight *= 62;
      }

      value += weight * digit;
      break;
    }
  }

  if (characters) {
    delete[] characters;
  }

  return value;
}

// OFFSET: 0x008603D0
// FUNCTION: fn_10899
void UIEditCtrl3::DecodeLinkOptions(
  std::vector<int>& options, const char* text, int& position, const int& length, const char& separator, const char& alternate
) {
  std::string value("");
  for (++position; position < length + 1; ++position) {
    const char byte = text[position];
    if (byte >= '0') {
      value += byte;
    } else if (separator == byte || alternate == byte) {
      options.push_back(this->DecodeLinkNumber(value));
      value.clear();
    } else {
      --position;
      options.push_back(this->DecodeLinkNumber(value));
      break;
    }
  }
}

// OFFSET: 0x00860790
// FUNCTION: fn_10900
int UIEditCtrl3::DecodeLinkCards(std::vector<int>& fields, const char* text, int& position, const char& separator, const int& length, int index) {
  std::string value("");
  int count = 1;
  std::vector<int> cards;
  bool done = false;
  while (++position < length + 1) {
    const char byte = text[position];
    if (byte >= '0') {
      value.push_back(byte);
      continue;
    } else if (separator == byte) {
      ++count;
      cards.push_back(this->DecodeLinkNumber(value));
      value = "";
      continue;
    } else {
      --position;
      cards.push_back(this->DecodeLinkNumber(value));
      fields[index] = count;
      for (unsigned int i = 0; i < cards.size(); ++i) {
        fields[index + 1 + i] = cards[i];
      }
      done = true;
    }
    if (done) {
      break;
    }
  }

  return count;
}

// OFFSET: 0x00853840
// FUNCTION: fn_10743
std::string UIEditCtrl3::ResolveItemLinks(const std::string& source) {
  if (!_mbsstr(reinterpret_cast<const unsigned char*>(source.c_str()), reinterpret_cast<const unsigned char*>(g_itemLinkOpen.c_str()))) {
    return source;
  }

  std::string remaining = source;
  std::string result("");
  int position = 0;
  int previous = 0;
  while (true) {
    std::string link("");
    if (!this->ExtractItemLink(remaining, link, position, source.c_str())) {
      break;
    }

    result += source.substr(previous, position - previous);

    std::string name("");
    if (this->LinkDisplayName(link, name)) {
      name = static_cast<const std::string&>(this->BracketFittedText(name));
      result += name;
      position += static_cast<int>(link.size() + g_itemLinkClose.size() + g_itemLinkOpen.size());
    }

    previous = position;
  }

  result += remaining;
  if (result.find(g_itemLinkOpen) != std::string::npos) {
    result = result.substr(result.find(g_itemLinkOpen));
  }

  return result;
}

// INLINED
static std::string ItemTagButtonLabel(const UIItemTagButton* button) {
  return button->label;
}

// OFFSET: 0x008595F0
// FUNCTION: fn_10777
std::string UIEditCtrl3::PlaceLineLinks(const char* line, std::string& text, const int* lineIndex) {
  if (text.find(g_itemLinkOpen) == std::string::npos) {
    return std::string(line);
  }

  std::string remaining(text);
  std::string result = "";
  int position = 0;
  int start;
  std::vector<UIItemTagButton*> buttons;

  while (true) {
    std::string link = "";
    const int previous = position;
    start = previous;
    if (!this->ExtractItemLink(remaining, link, position, text.c_str())) {
      break;
    }

    if (result.size() >= std::strlen(line)) {
      break;
    }

    std::string chunk = text.substr(previous, position - previous);
    if (result.size() + chunk.size() > std::strlen(line)) {
      const int room = static_cast<int>(std::strlen(line) - result.size());
      if (room > 0) {
        result += chunk.substr(0, room);
        start = previous + room;
        break;
      }
    }

    result += chunk;

    if (link.substr(0, 6) == "00000T") {
      const int id = g_navigationLinkParser->ItemLinkMessageId(link);
      if (g_itemTagOwner->maxTipId >= id) {
        std::string name;
        const std::string title = g_itemTagOwner->Title(id, &name, 17);
        if (name.size() + 2 + result.size() > std::strlen(line)) {
          start = previous + static_cast<int>(chunk.size());
          break;
        }

        if (title.size() != 0) {
          UIItemTagButton* button = this->CreateItemTagButton(title, name, id, this, 0x7F00E4);
          if (button) {
            buttons.push_back(button);
            button->line = *lineIndex;
            button->column = this->TextWidth(result.c_str(), 0, 0, 12, 0, 0) - this->textY;
            result += ItemTagButtonLabel(button);
          }
        }

        position += static_cast<int>(link.size() + g_itemLinkClose.size() + g_itemLinkOpen.size());
        continue;
      }
    }

    std::vector<int> fields;
    this->DecodeLinkFields(link, fields);
    ITEM_INFO item;
    if (this->DecodeItemLink(fields, item)) {
      const std::string name = this->BracketFittedText(item.DisplayName(0));
      if (name.size() + result.size() <= std::strlen(line)) {
        UIItemTagButton* button = new (std::nothrow) UIItemTagButton();
        button->item = item;
        button->Configure(name.c_str(), 0x82F2E1, 0, 12, 0, 0);
        button->SetTooltip(item.DisplayName(0).c_str());
        button->m_hoverColor = 0x82F2E1;
        button->SetId(ID_ITEM_TAG);
        button->ResizeToTextClipped(this->TextWidth(name.c_str(), 0, 0, 12, 0, 0) + 1, button->geometry.height);
        this->AddChild(button);
        buttons.push_back(button);
        button->line = *lineIndex;
        button->column = this->TextWidth(result.c_str(), 0, 0, 12, 0, 0) - this->textY;
        result += name;
        position += static_cast<int>(link.size() + g_itemLinkClose.size() + g_itemLinkOpen.size());
      } else {
        start = previous + static_cast<int>(chunk.size());
        break;
      }
    }
  }

  if (result.size() < std::strlen(line)) {
    const int room = static_cast<int>(std::strlen(line) - result.size());
    if (room > 0 && remaining.size() >= static_cast<unsigned>(room)) {
      result.append(remaining.substr(0, room));
      start += room;
    }
  }

  text = text.substr(start);
  this->entries.push_back(buttons);
  return result;
}

// OFFSET: 0x00860030
// FUNCTION: fn_45654
void UIEditCtrl3::WrapText(std::vector<std::string>& lines, const std::string& text) {
  int width = this->geometry.width - 6;
  if (this->scrollEnabled != 0) {
    width += 3 - this->scrollBar->geometry.width;
  }
  this->WrapTextWithBreaks(text.c_str(), &lines, &this->lineBreaks, width);
}

// OFFSET: 0x00869730
// FUNCTION: fn_10967
void UIButton::SetTooltip(const char* text) {
  if (text) {
    this->m_tooltip = text;
  }
}

// OFFSET: 0x00869810
// FUNCTION: fn_10973
void UIEditCtrl3::SetLinkedText(const char* value) {
  std::string resolved = this->ResolveItemLinks(std::string(value));

  std::vector<std::string> lines;
  this->WrapText(lines, resolved);
  this->WrapLines(lines);

  this->lineCount = static_cast<int>(lines.size());
  if (this->multiline != 0) {
    this->lineCount = static_cast<int>(lines.size()) + 1;
  }
  this->UpdateScrollBar();

  if (this->scrollEnabled != 0) {
    lines.clear();
    resolved = this->ResolveItemLinks(std::string(value));
    this->WrapText(lines, resolved);
    this->WrapLines(lines);
  }

  std::string text(value);
  for (std::size_t index = 0; index < lines.size(); ++index) {
    const int lineIndex = static_cast<int>(index);
    lines[index] = this->PlaceLineLinks(lines[index].c_str(), text, &lineIndex);
  }

  this->SetText(resolved.c_str());
}

// OFFSET: 0x00860C60
// FUNCTION: fn_10901
void UIEditCtrl3::WrapLines(std::vector<std::string>& lines) {
  const std::string open = "<";
  const std::string close = ">";
  std::string remaining("");

  for (std::size_t index = 0; index < lines.size(); ++index) {
    std::vector<std::string> pieces;
    std::vector<bool> breaks;
    this->WrapTextWithBreaks(lines[index].c_str(), &pieces, &breaks, this->geometry.width - 6);

    if (pieces.size() > 1) {
      for (std::size_t piece = 0; piece < pieces.size(); ++piece) {
        if (piece == 0) {
          lines[index] = pieces[0];
        }

        if (index + piece < lines.size() && piece == pieces.size() - 1) {
          lines[index + piece].swap(pieces[piece].append(lines[index + piece]));
        } else if (piece != 0) {
          std::vector<std::string> merged;
          for (std::size_t line = 0; line < lines.size(); ++line) {
            if (lines[line].size() != 0) {
              merged.push_back(lines[line]);
            }
          }

          if (pieces[piece].size() != 0) {
            merged.push_back(pieces[piece]);
          }

          for (std::size_t line = index + 1; line < lines.size(); ++line) {
            if (lines[line].size() != 0) {
              merged.push_back(lines[line]);
            }
          }

          if (merged.size() != 0) {
            lines.swap(merged);
          }
        }

        if (index > 40) {
          break;
        }
      }
    }

    if (index < lines.size()) {
      remaining = lines[index];
      std::size_t position = 0;
      std::size_t found = remaining.find(close);
      while (found != std::string::npos) {
        ++found;
        position += found;
        remaining = remaining.substr(found);
        found = remaining.find(close);
      }

      found = remaining.find(open);
      if (found != std::string::npos) {
        position += found;
        remaining = remaining.substr(found);
        std::string tail = remaining.substr(1);
        found = tail.find(open);
        while (found != std::string::npos) {
          position += found;
          remaining = tail;
          tail = remaining.substr(1);
          found = tail.find(open);
        }

        if (index + 1 < lines.size() && lines[index + 1].find(close) != std::string::npos) {
          remaining += lines[index + 1];
          (lines.begin() + index + 1)->swap(remaining);
          lines[index] = lines[index].substr(0, position);
        }
      }
    }
  }
}

// OFFSET: 0x0089CAE0
// FUNCTION: fn_11591
void UIEditCtrl_Custom::Trim() {
  const auto length = this->text.size();
  if (static_cast<int>(length) <= this->maximum) {
    return;
  }

  const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), this->text.c_str(), 0);
  while (length - std::strlen(next) <= static_cast<unsigned>(this->maximum)) {
    next = CharNextExA(static_cast<WORD>(g_textCodePage), next, 0);
  }

  const char* previous = CharPrevExA(static_cast<WORD>(g_textCodePage), this->text.c_str(), next, 0);
  this->text.resize(length - std::strlen(previous));

  g_serverLanguage->ResetInput();
  g_serverLanguage->ReplaceInput(this->text.c_str());

  while (this->text.size() < static_cast<unsigned>(this->maximum)) {
    this->text += " ";
  }
}

// OFFSET: 0x00898650
// FUNCTION: fn_11549
int UIEditCtrl_Currency::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message == WM_KEYDOWN) {
    if (a == VK_BACK) {
      int anchor;
      int cursor;
      g_serverLanguage->Selection(anchor, cursor);

      if (anchor == cursor) {
        if (cursor <= 2) {
          if (this->text[1] == ',') {
            g_serverLanguage->Select(0, 2);
          }
        } else if (this->text[cursor - 1] == ',') {
          g_serverLanguage->Select(cursor - 1, cursor - 1);
        }
      }
    } else if (a == VK_DELETE) {
      int anchor;
      int cursor;
      g_serverLanguage->Selection(anchor, cursor);

      if (anchor == cursor) {
        if (cursor == 0) {
          if (this->text[1] == ',') {
            g_serverLanguage->Select(0, 2);
          }
        } else if (this->text[cursor] == ',') {
          g_serverLanguage->Select(cursor + 1, cursor + 1);
        }
      }
    }
  }

  return UIEditCtrl2::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x00859200
// FUNCTION: fn_10774
bool IsInputSuggestionAllowed() {
  return !(g_windowMgr.IsHoverOnWindow01C8Button() && !g_windowMgr.inputSuggestionsEnabled);
}

// OFFSET: 0x00860080
// FUNCTION: fn_10898
bool UIEditCtrl::DecodeItemLink(const std::vector<int>& values, ITEM_INFO& item) {
  if (values.empty()) {
    return false;
  }

  ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(values[2]));
  item.SetName(description.identifiedName);
  std::string name(description.identifiedName);
  LowercaseText(name);
  if (name.find("unknown item") != std::string::npos) {
    return false;
  }

  item.location = values[0];
  item.SetItemId(values[2]);
  if (values[1] != 0) {
    item.itemType = TYPE_ARMOR;
  }

  if (values.size() > 3) {
    item.refiningLevel = values[3];
  }

  item.sprite = values[4];
  int cardCount = 0;
  item.grade = static_cast<std::int16_t>(values[5]);
  if (values.size() > 6) {
    cardCount = values[6];
    for (int i = 1; i < cardCount + 1; ++i) {
      int index = i - 1;
      item.SetCard(values[6 + i], index);
    }
  }

  if (static_cast<unsigned>(cardCount + 8) < values.size()) {
    item.optionCount = values[cardCount + 8];
    int optionCount = item.optionCount + 1;
    for (int i = 1; i < optionCount; ++i) {
      const int base = cardCount + 9 + (i - 1) * 3;
      ItemOptionRecord option;
      option.id = static_cast<std::int16_t>(values[base]);
      option.parameter = static_cast<unsigned char>(values[base + 1]);
      option.value = static_cast<std::int16_t>(values[base + 2]);
      int index = i - 1;
      item.SetOption(option, index);
    }
  }

  item.identified = 1;
  return true;
}

// OFFSET: 0x00859470
// FUNCTION: fn_10776
void UIChatEditCtrl::InsertItemLink(const ITEM_INFO& item) {
  if (!this->itemTags) {
    this->itemTags = new (std::nothrow) UIItemTagOnChat();
  }

  if (!this->itemTags) {
    return;
  }

  if (!this->itemTags->CanInsertTag(item.DisplayName(0), this->geometry.width)) {
    return;
  }

  this->itemTags->taggedText = this->text;
  g_serverLanguage->ReplaceInput(this->itemTags->AppendTag(item.DisplayName(0)).c_str());
  this->itemTags->AddItemTag(item, 0x12B8A4);
}

// OFFSET: 0x00857420
// FUNCTION: fn_10762
void UIEditCtrl3::DecodeLinkFields(const std::string& link, std::vector<int>& fields) {
  char delimiters[] = "!#$%&'()*+,-/";
  const int length = static_cast<int>(link.size()) + 1;
  if (length < 6) {
    return;
  }

  char* text = new char[length];
  strcpy_s(text, length, link.c_str());

  std::string value = "";
  int optionCount = 0;
  std::vector<int> options;
  int cardCount = 0;

  fields.reserve(23);
  for (int i = 23; i != 0; --i) {
    fields.push_back(0);
  }

  fields[6] = -1;
  value += text[0];
  value += text[1];
  value += text[2];
  value += text[3];
  value += text[4];
  fields[0] = this->DecodeLinkNumber(value);
  value.clear();
  value += text[5];
  fields[1] = this->DecodeLinkNumber(value);
  value.clear();

  int field = 2;
  for (int position = 6; static_cast<unsigned>(position) < link.size() + 1; ++position) {
    if (text[position] >= '0') {
      value += text[position];
    } else {
    for (unsigned int kind = 0; kind < 14; ++kind) {
      if (delimiters[kind] != text[position]) {
        continue;
      }

      switch (kind) {
      case ITEM_LINK_DELIMITER_CARD: {
        if (!value.empty()) {
          fields[field] = this->DecodeLinkNumber(value);
        }

        const int size = static_cast<int>(link.size());
        cardCount = this->DecodeLinkCards(fields, text, position, delimiters[ITEM_LINK_DELIMITER_CARD], size, 6);
        break;
      }
      case ITEM_LINK_DELIMITER_OPTION_ID: {
        ++optionCount;
        if (!value.empty()) {
          fields[field] = this->DecodeLinkNumber(value);
        }

        const int size = static_cast<int>(link.size());
        this->DecodeLinkOptions(options, text, position, size, delimiters[ITEM_LINK_DELIMITER_OPTION_PARAMETER], delimiters[ITEM_LINK_DELIMITER_OPTION_VALUE]);
        break;
      }
      default:
        if (!value.empty()) {
          fields[field] = this->DecodeLinkNumber(value);
        }
        break;
      }

      value.clear();
      field = kind;
      break;
    }
    }
  }

  if (optionCount) {
    fields[cardCount + 8] = optionCount;
    for (unsigned int i = 0; i < options.size(); ++i) {
      const int index = cardCount + 9 + i;
      fields[index] = options[i];
    }
  }

  delete[] text;
}

// OFFSET: 0x00859220
// FUNCTION: fn_10775
bool UIEditCtrl3::LinkDisplayName(const std::string& encoded, std::string& output) {
  const auto isTipTag = [](std::string_view prefix) {
    return prefix.size() == 6 && std::memcmp(prefix.data(), "00000T", 6) == 0;
  };
  if (isTipTag(encoded.substr(0, 6))) {
    const int id = g_navigationLinkParser->ItemLinkMessageId(encoded);
    if (g_itemTagOwner->maxTipId >= id) {
      g_itemTagOwner->Title(id, &output, 17);
      return true;
    }

    return false;
  }

  std::vector<int> fields;
  this->DecodeLinkFields(encoded, fields);
  ITEM_INFO item;
  bool decoded;
  if (this->DecodeItemLink(fields, item)) {
    output = item.DisplayName(0);
    decoded = true;
  } else {
    decoded = false;
  }

  return decoded;
}
// OFFSET: 0x00857B60
// FUNCTION: fn_10763
bool UIEditCtrl3::ExtractItemLink(std::string& text, std::string& link, int& position, const char* source) {
  std::size_t close = text.find(g_itemLinkClose.c_str(), 0, g_itemLinkClose.size());
  if (close == std::string::npos) {
    return false;
  }

  while (close != std::string::npos) {
    text = text.substr(0, close);
    std::size_t open = text.find(g_itemLinkOpen.c_str(), 0, g_itemLinkOpen.size());
    if (close != std::string::npos && open == std::string::npos) {
      position += g_itemLinkClose.size();
      text = source;
      text = text.substr(position);
      return true;
    }

    close = text.find(g_itemLinkClose.c_str(), 0, g_itemLinkClose.size());
    while (open != std::string::npos) {
      position += open;
      text = text.substr(open + g_itemLinkOpen.size());
      open = text.find(g_itemLinkOpen.c_str(), 0, g_itemLinkOpen.size());
      close = text.find(g_itemLinkClose.c_str(), 0, g_itemLinkClose.size());
      if (open != std::string::npos) {
        position += g_itemLinkOpen.size();
      } else {
        link = text;
        text = source;
        std::string name("");
        if (!this->LinkDisplayName(link, name)) {
          position += link.size() + g_itemLinkClose.size() + g_itemLinkOpen.size();
          text = text.substr(position);
          return true;
        }

        text = text.substr(position + link.size() + g_itemLinkClose.size() + g_itemLinkOpen.size());
      }
    }
  }

  return true;
}

// OFFSET: 0x00853760
// FUNCTION: fn_10741
void UIEditCtrl_OldList::RecallHistory(int step) {
  if (this->historyIndex == -1) {
    return;
  }

  this->historyIndex += step;
  if (this->historyIndex < 0) {
    this->historyIndex = static_cast<int>(this->history.size()) - 1;
  }

  if (this->history.size() <= static_cast<std::size_t>(this->historyIndex)) {
    this->historyIndex = 0;
  }

  this->SetText(this->history[this->historyIndex].c_str());
  this->OnBeginEdit();
  this->Invalidate();
}

// OFFSET: 0x0098B980
// FUNCTION: fn_13420
int UIItemPurchaseWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETTITLE: {
    this->cashShopMode = a;
    if (a) {
      this->quantityEdit->Move(110, this->geometry.height - 50);
    } else {
      this->quantityEdit->Move(-100, -100);
    }

    const char* format;
    if (this->cashShopMode) {
      if (g_serviceType == ServiceIndonesia) {
        format = "Total : %d Koin";
      } else if (g_serviceType == ServiceKorea) {
        format = g_session.m_channelCopId == CHANNEL_COP_HANGAME ? "Total : %d 한코인" : "Total : %d 캐시";
      } else {
        format = "Total : %d Point";
      }
    } else {
      format = "Total : %d Zeny";
    }

    char titleText[80];
    std::sprintf(titleText, format, 0);
    this->title->SetTextAutoWidth(titleText);
    break;
  }
  case UM_SETINFO:
    this->saved = reinterpret_cast<ItemPurchaseWndInfo*>(a);
    if (!this->saved->IsValid()) {
      this->saved->Reset();
    }

    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM, this->saved->width, this->saved->height, 0);
    this->Move(this->saved->x, this->saved->y);
    break;
  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    ModeDragState& drag = mode->drag;
    switch (drag.type) {
    case TYPE_ARMOR:
    case TYPE_WEAPON:
    case TYPE_BOW:
    case TYPE_BOTHHAND:
    case TYPE_ARMORTM:
    case TYPE_ARMORTB:
    case TYPE_ARMORMB:
    case TYPE_ARMORTMB:
    case TYPE_GUN:
      if (g_session.GetPurchaseItemNumByItemId(drag.name.c_str())) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(
          UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EQUIPITEM_OLNY_ONE)), 0xFF, CHAT_MESSAGE_STANDARD, 0, 0
        );
        return 0;
      }
      break;
    }

    ITEM_INFO item;
    item.Assign(drag);
    const int total = g_session.GetPurchaseItemTotalPrice();
    int budget = g_session.m_zeny;
    if (this->cashShopMode) {
      if (g_session.GetNumPurchaseItems() == 10) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("한 번에 10개 이상 구매 할 수 없습니다."), 0xFF, CHAT_MESSAGE_STANDARD, 0, 0);
        break;
      }
      budget = g_session.m_cashPoints + g_session.m_kafraPoints;
    }

    const int cost = total + drag.quantity * drag.price;
    int owned = 0;
    std::list<ITEM_INFO>::iterator it = this->items.begin();
    while (it != this->items.end()) {
      if (item.itemId == it->itemId) {
        owned = it->quantity;
        break;
      }
      ++it;
    }

    owned += item.quantity;
    if (owned > 30000) {
      item.quantity += 30000 - owned;
      char limitText[200];
      std::sprintf(limitText, LookupMessage(MSI_LIMIT_BUY_ITEM2), 30000);
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(limitText), 0xFF, CHAT_MESSAGE_STANDARD, 0, 0);
    }

    if (item.quantity > 0) {
      if (budget >= cost) {
        g_session.MergeItem1720ByName(item);
        this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      } else {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        if (this->cashShopMode) {
          g_windowMgr.SendNotice(
            UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUY_CASH_FAIL_MONEY)), 0xFF, CHAT_MESSAGE_STANDARD, 0, 0
          );
        } else {
          g_windowMgr.SendNotice(
            UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INSUFFICIENT_MONEY)), 0xFF, CHAT_MESSAGE_STANDARD, 0, 0
          );
        }
      }
    }

    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    return 0;
  }
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, c, d);
    CMode* mode = g_modeMgr.currentMode;
    switch (a) {
    case ID_OK: {
      if (this->cashShopMode) {
        if (!g_session.GetNumPurchaseItems()) {
          return 0;
        }

        int amount = std::atoi(this->quantityEdit->Text());
        if (amount < 0) {
          amount = 0;
        }
        if (amount > g_session.m_kafraPoints) {
          amount = g_session.m_kafraPoints;
        }
        if (amount > g_session.GetPurchaseItemTotalPrice()) {
          amount = g_session.GetPurchaseItemTotalPrice();
        }

        {
          char amountText[12];
          _itoa(amount, amountText, 10);
          g_windowMgr.SetFocus(this->quantityEdit);
          this->quantityEdit->SetText(amountText);
          g_windowMgr.SetFocus(nullptr);
        }

        const int total = g_session.GetPurchaseItemTotalPrice();
        if (g_session.m_kafraPoints + g_session.m_cashPoints >= total) {
          if (amount == 0 && g_session.m_cashPoints < total) {
            if (g_windowMgr.Confirm(LookupMessage(MSI_BUY_TO_FREE_POINT), 0, true, false, 0, "메시지", 280, 120, 0)) {
              return 0;
            }
          }
        } else {
          g_windowMgr.SendNotice(
            UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUY_CASH_FAIL_MONEY)), 0xFF, CHAT_MESSAGE_STANDARD, 0, 0
          );
          return 0;
        }

        std::string confirm;
        if (amount > 0) {
          confirm = static_cast<const std::string&>(
            FormatOwnedString(LookupMessage(MSI_BUY_RECONFIRM2_2019), g_session.GetPurchaseItemTotalPrice() - amount, amount)
          );
        } else {
          confirm = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_BUY_RECONFIRM1_2019), g_session.GetPurchaseItemTotalPrice()));
        }

        if (g_windowMgr.Confirm(confirm.c_str(), 2, true, true, 0, "메시지", 280, 120, 0) == ID_YES) {
          g_windowMgr.SetFocus(this->quantityEdit);
          this->quantityEdit->SetText("0");
          mode->SendMsg(MM_REQ_BUY_CASH_POINT, amount, 0, 0, 0);
          this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        }
        return 0;
      } else {
        mode->SendMsg(MM_REQ_PURCHASE, 0, 0, 0, 0);
      }
      break;
    }
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_ITEMSHOPWND);
      g_windowMgr.CloseWindow(WID_ITEMPURCHASEWND);
      break;
    case ID_APPLY: {
      char applyText[10];
      if (this->cashShopMode) {
        int amount = std::atoi(this->quantityEdit->Text());
        if (amount < 0) {
          amount = 0;
        }
        if (amount > g_session.m_kafraPoints) {
          amount = g_session.m_kafraPoints;
        }

        _itoa(amount, applyText, 10);
        this->quantityEdit->SetText(applyText);
        g_windowMgr.SetFocus(nullptr);
      }
      return 0;
    }
    default:
      return 0;
    }

    mode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
    g_session.ClearTradeItems();
    return 0;
  }
  case UM_RESIZE:
    if (a == 3) {
      int width = b <= 320 ? b : 320;
      int height = c <= 336 ? c : 336;
      if (width < 232) {
        width = 232;
      }
      if (height < 120) {
        height = 120;
      }

      const int newWidth = (width - 280) / 32 * 32 + 280;
      const int newHeight = (height - 120) / 32 * 32 + 120;
      if (newWidth != this->geometry.width || newHeight != this->geometry.height) {
        this->Resize(newWidth, newHeight);
        this->columns = 1;
        const int contentHeight = this->geometry.height - 58;
        this->visibleRows = contentHeight / 32;
        this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
        this->scrollBar->Move(this->geometry.width - 15, 14);
        this->scrollBar->Resize(this->scrollBar->geometry.width, contentHeight);
        this->UpdateScrollBar();
      }

      this->title->Move(12, this->geometry.height - 20);
      if (this->cashShopMode) {
        this->quantityEdit->Move(110, this->geometry.height - 50);
      } else {
        this->quantityEdit->Move(-100, -100);
      }

      int positions[2][2] = {{this->geometry.width - 106, this->geometry.height - 24}, {this->geometry.width - 61, this->geometry.height - 24}};
      for (int i = 0; i < 2; ++i) {
        this->buttons[i]->Move(positions[i][0], positions[i][1]);
      }

      g_windowMgr.StoreSnapRectangle(this);
      return 0;
    }
    break;
  case UM_REFRESHITEM: {
    int total = 0;
    this->items.erase(this->items.begin(), this->items.end());
    const int size = g_session.GetNumPurchaseItems();
    for (int i = 0; i < size; ++i) {
      ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(i);
      if (item.itemIndex > 0) {
        const auto price = item.realPrice;
        total += item.quantity * price;
        this->items.push_back(item);
      }
    }

    const char* format;
    if (this->cashShopMode) {
      if (g_serviceType == ServiceIndonesia) {
        format = "Total : %s Koin";
      } else if (g_serviceType == ServiceKorea) {
        format = g_session.m_channelCopId == CHANNEL_COP_HANGAME ? "Total : %s 한코인" : "Total : %s 캐시";
      } else {
        format = "Total : %s Point";
      }
    } else {
      format = "Total : %s Zeny";
    }

    char priceText[80];
    char priceGrouped[64];
    std::sprintf(priceText, format, FormatGroupedInteger(total, priceGrouped, 64));
    this->title->SetTextAutoWidth(priceText);
    this->Invalidate();
    this->UpdateScrollBar();
    return 0;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* bytes = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes);
    unsigned offset = 6;
    if (REPLAY_CHUNK_ITEM_PURCHASE_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes + offset);
      offset += 6;
      if (header.id == REPLAY_CHUNK_ITEM_PURCHASE_END) {
        UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMSHOPWND);
        if (window) {
          window->SendMsg(nullptr, UM_SETTITLE, 0, 0, 0, 0);
          window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        }

        this->SendMsg(nullptr, UM_SETTITLE, 0, 0, 0, 0);
        this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        scanning = false;
      } else {
        offset += header.bytes;
      }
    }
    break;
  }
  default:
    return UIItemBaseWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x009A9AB0
// FUNCTION: fn_13757
int UIParaItemPurchaseWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETTITLE:
    this->title->SetTextAutoWidth("Total : 0 Zeny");
    return 0;
  case UM_SETINFO:
    this->saved = reinterpret_cast<ItemPurchaseWndInfo*>(a);
    if (!this->saved->IsValid()) {
      this->saved->Reset();
    }

    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM, this->saved->width, this->saved->height, 0);
    this->Move(this->saved->x, this->saved->y);
    return 0;
  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    ModeDragState& drag = mode->drag;
    switch (drag.type) {
    case TYPE_ARMOR:
    case TYPE_WEAPON:
    case TYPE_BOW:
    case TYPE_BOTHHAND:
    case TYPE_ARMORTM:
    case TYPE_ARMORTB:
    case TYPE_ARMORMB:
    case TYPE_ARMORTMB:
    case TYPE_GUN: {
      const int count = drag.uniqueItem == 1 ? g_session.GetPurchaseItemNum(drag.id) : g_session.GetPurchaseItemNumByItemId(drag.name.c_str());
      if (count > 0) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_EQUIPITEM_OLNY_ONE)), 255, 0, 0, 0);
        return 0;
      }
      break;
    }
    }

    ITEM_INFO item;
    item.Assign(drag);
    const int total = g_session.GetPurchaseItemTotalPrice();
    const long long zeny = g_session.m_zeny;
    const int price = mode->drag.price;
    const bool affordable = zeny >= static_cast<long long>(price) * mode->drag.quantity + total;

    int existing = 0;
    for (const ITEM_INFO& value : this->items) {
      if (item.itemId == value.itemId) {
        existing = value.quantity;
        break;
      }
    }

    existing += item.quantity;
    if (existing > 30000) {
      item.quantity += 30000 - existing;
      char text[200];
      std::memset(text, 0, sizeof(text));
      sprintf_s(text, sizeof(text), LookupMessage(MSI_LIMIT_BUY_ITEM2), 30000);
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 255, 0, 0, 0);
    }

    const int available = item.uniqueItem == 1 ? g_session.GetShopItemNumOf(item) : g_session.GetShopItemNumByItemId(item);
    if (available != -1 && available < a) {
      item.quantity = available;
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PARA_WRONG_PURCHASE_COUNT_MSG)), 255, 0, 0, 0);
    }

    if (item.quantity > 0) {
      std::uint16_t weight;
      if (item.uniqueItem == 1) {
        weight = g_session.GetShopItemPriceFactor(item) * static_cast<std::uint16_t>(item.quantity);
        weight += g_session.SumPurchasePriceFactor();
      } else {
        weight = g_session.GetShopItemPriceFactorByItemId(item) * static_cast<std::uint16_t>(item.quantity);
        weight += g_session.SumPurchasePriceFactorByItemId();
      }

      if (!affordable) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INSUFFICIENT_MONEY)), 255, 0, 0, 0);
      } else if (weight + g_session.m_weight > g_session.m_maxWeight) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PARA_PURCHASE_ITEM_WEIGHT)), 255, 0, 0, 0);
      } else {
        if (item.uniqueItem == 1) {
          g_session.RemoveShopItem(item);
          g_session.MergePurchaseItem(item);
        } else {
          g_session.RemoveItem1718ByItemId(item);
          g_session.MergeItem1720ByName(item);
        }

        this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        dynamic_cast<UIParaItemShopWnd*>(g_windowMgr.LookupWindow(WID_PARAITEMSHOPWND))->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
    }

    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    return 0;
  }
  case UM_COMMAND: {
    this->RecordResponse(a, b, c, d);
    CMode* mode = g_modeMgr.currentMode;
    switch (a) {
    case ID_OK: {
      ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(0);
      if (item.uniqueItem == 1) {
        mode->SendMsg(MM_NPC_MARKET_PURCHASE_V2, 0, 0, 0, 0);
      } else {
        mode->SendMsg(MM_NPC_MARKET_PURCHASE, 0, 0, 0, 0);
      }
      g_session.ClearTradeItems();
      return 0;
    }
    case ID_CANCEL:
      mode->SendMsg(MM_NPC_MARKET_CLOSE, 0, 0, 0, 0);
      mode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
      g_session.ClearTradeItems();
      return 0;
    }
    break;
  }
  case UM_RESIZE:
    if (a == 3) {
      int width = b <= 320 ? b : 320;
      int height = c <= 336 ? c : 336;
      if (width < 232) {
        width = 232;
      }
      if (height < 120) {
        height = 120;
      }

      const int newWidth = (width - 280) / 32 * 32 + 280;
      const int newHeight = (height - 120) / 32 * 32 + 120;
      if (newWidth != this->geometry.width || newHeight != this->geometry.height) {
        this->Resize(newWidth, newHeight);
        this->columns = 1;
        const int listHeight = this->geometry.height - 38;
        this->visibleRows = listHeight / 32;
        this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
        this->scrollBar->Move(this->geometry.width - 15, 14);
        this->scrollBar->Resize(this->scrollBar->geometry.width, listHeight);
        this->UpdateScrollBar();
      }

      this->title->Move(12, this->geometry.height - 20);
      const int positions[2][2] = {{this->geometry.width - 106, this->geometry.height - 24}, {this->geometry.width - 61, this->geometry.height - 24}};
      for (int i = 0; i < 2; ++i) {
        this->buttons[i]->Move(positions[i][0], positions[i][1]);
      }

      g_windowMgr.StoreSnapRectangle(this);
      return 0;
    }
    break;
  case UM_REFRESHITEM: {
    int sum = 0;
    this->items.erase(this->items.begin(), this->items.end());
    const int size = g_session.GetNumPurchaseItems();
    for (int i = 0; i < size; ++i) {
      ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(i);
      if (item.itemIndex > 0) {
        sum += item.realPrice * item.quantity;
        this->items.push_back(item);
      }
    }

    char text[80];
    char amount[64];
    std::memset(text, 0, sizeof(text));
    std::memset(amount, 0, sizeof(amount));
    sprintf_s(text, sizeof(text), "Total : %s Zeny", FormatGroupedInteger(sum, amount, sizeof(amount)));
    this->title->SetTextAutoWidth(text);
    this->Invalidate();
    this->UpdateScrollBar();
    return 0;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* bytes = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes);
    unsigned offset = 6;
    if (REPLAY_CHUNK_ITEM_PURCHASE_BEGIN != header.id) {
      break;
    }

    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes + offset);
      offset += 6;
      if (header.id != REPLAY_CHUNK_ITEM_PURCHASE_END) {
        offset += header.bytes;
        continue;
      }

      UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMSHOPWND);
      if (window) {
        window->SendMsg(nullptr, UM_SETTITLE, 0, 0, 0, 0);
        window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }

      this->SendMsg(nullptr, UM_SETTITLE, 0, 0, 0, 0);
      this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      scanning = false;
    }
    break;
  }
  default:
    return UIItemBaseWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x009AA4F0
// FUNCTION: fn_13758
int UIParaItemShopWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO:
    this->saved = reinterpret_cast<ItemShopWndInfo*>(a);
    if (!this->saved->IsValid()) {
      this->saved->Reset();
    }

    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM_RIGHT, this->saved->width, this->saved->height, 0);
    this->Move(this->saved->x, this->saved->y);
    return 0;
  case UM_COMMAND:
    this->RecordResponse(a, b, c, d);
    if (a == ID_CHECK) {
      if (g_replayAnimationScaling != 0) {
        UICheckBox* checkBox = this->checkBox;
        checkBox->geometry.state = b;
        checkBox->Invalidate();
      }

      g_windowMgr.dragAllItems = b;
      return 0;
    }
    break;
  case UM_DROP:
    if (a == 0) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      const ModeDragState& drag = mode->drag;
      ITEM_INFO item;
      item.Assign(drag);
      if (item.uniqueItem == 1) {
        g_session.RemovePurchaseItem(item);
        g_session.MergeShopItem(item);
      } else {
        g_session.RemoveItem1720ByName(item);
        g_session.MergeItem1718ByName(item);
      }

      dynamic_cast<UIParaItemPurchaseWnd*>(g_windowMgr.LookupWindow(WID_PARAITEMPURCHASEWND))->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return 0;
    }
    break;
  case UM_SETTITLE:
    if (a == 1) {
      this->sellMode = 1;
      this->showQuantity = 1;
      this->title->SetTextAutoWidth(LookupMessage(MSI_ITEMSYOUCANSELL));
      this->checkBox->m_disabled = 0;
    } else {
      this->sellMode = 0;
      this->showQuantity = 0;
      this->title->SetTextAutoWidth(LookupMessage(MSI_SHOPITEMS));
      this->checkBox->m_disabled = 1;
    }
    break;
  case UM_RESIZE:
    if (a == 7) {
      int width = b <= 320 ? b : 320;
      int height = c <= 336 ? c : 336;
      if (width < 232) {
        width = 232;
      }
      if (height < 120) {
        height = 120;
      }

      const int newWidth = (width - 280) / 32 * 32 + 280;
      const int newHeight = (height - 120) / 32 * 32 + 120;
      if (newWidth != this->geometry.width || newHeight != this->geometry.height) {
        this->Resize(newWidth, newHeight);
        this->columns = 1;
        this->visibleRows = (newHeight - this->footerHeight - this->bottomPadding - 17) / 32;
        this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
        this->scrollBar->Move(this->geometry.width - 15, 14);
        this->scrollBar->Resize(this->scrollBar->geometry.width, this->geometry.height - this->footerHeight - this->bottomPadding - 17);
        this->checkBox->Move(12, this->geometry.height - 20);
        this->UpdateScrollBar();
      }

      g_windowMgr.StoreSnapRectangle(this);
      return 0;
    }
    break;
  case UM_REFRESHITEM: {
    this->items.erase(this->items.begin(), this->items.end());
    const int size = g_session.GetNumShopItems();
    for (int i = 0; i < size; ++i) {
      ITEM_INFO item = g_session.GetShopItemInfoBySequence(i);
      if (item.itemIndex > 0) {
        this->items.push_back(item);
      }
    }

    this->Invalidate();
    this->UpdateScrollBar();
    break;
  }
  default:
    return UIItemBaseWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// INLINED
static int LargerHeight(std::size_t imageHeight, std::size_t textHeight) {
  return static_cast<int>(textHeight < imageHeight ? imageHeight : textHeight);
}

// OFFSET: 0x00865EB0
// FUNCTION: fn_10940
void UINameBalloonText::SetName(const CActorNameCard& info, bool stripHash, unsigned char monsterType) {
  this->m_lines.clear();

  std::string name = info.name;
  if (stripHash) {
    const std::size_t hash = name.find('#');
    if (hash != std::string::npos) {
      name.resize(hash);
    }
  }

  if (g_serviceFlag05) {
    if (*(info.displayName.begin()+0) != '\0') {
      this->m_lines.push_back(&*(info.displayName.begin()+0));
    }

    if (*(info.clanName.begin()+0) == '\0') {
      this->nameWidth = 0;
    } else {
      char position[260];
      std::memset(position, 0, sizeof(position));
      strncpy_s(position, sizeof(position), &*(info.clanName.begin()+0), info.clanName.size());
      if (g_forbiddenWords.Contains(position) == true) {
        std::string masked = "";
        g_forbiddenWords.Mask(position, &masked);
      }
      this->m_lines.push_back(position);
    }

    this->m_lines.push_back(&*(name.begin()+0));
  } else {
    if (*(info.displayName.begin()+0) != '\0') {
      this->m_lines.push_back(&*(info.displayName.begin()+0));
    }

    if (*(info.title.begin()+0) != '\0') {
      name = static_cast<const std::string&>(FormatOwnedString("[%s] %s", &*(info.title.begin()+0), &*(name.begin()+0)));
    }

    if (*(info.partyName.begin()+0) == '\0') {
      this->m_lines.push_back(&*(name.begin()+0));
    } else {
      char party[260];
      std::memset(party, 0, sizeof(party));
      strncpy_s(party, sizeof(party), &*(info.partyName.begin()+0), info.partyName.size());
      if (g_forbiddenWords.Contains(party) == true) {
        std::string masked = "";
        g_forbiddenWords.Mask(party, &masked);
      }

      char line[260];
      std::memset(line, 0, sizeof(line));
      if (g_serviceType == ServiceKorea) {
        sprintf_s(line, sizeof(line), "%s『%s』", &*(name.begin()+0), party);
      } else {
        sprintf_s(line, sizeof(line), "%s (%s)", &*(name.begin()+0), party);
      }
      this->m_lines.push_back(line);
    }

    if (info.guildName[0] != '\0') {
      char guild[260];
      std::memset(guild, 0, sizeof(guild));
      strncpy_s(guild, sizeof(guild), info.guildName.c_str(), info.guildName.size());
      if (g_forbiddenWords.Contains(guild) == true) {
        std::string masked = "";
        g_forbiddenWords.Mask(guild, &masked);
      }

      char position[260];
      std::memset(position, 0, sizeof(position));
      strncpy_s(position, sizeof(position), info.clanName.c_str(), info.clanName.size());
      if (g_forbiddenWords.Contains(position) == true) {
        std::string masked = "";
        g_forbiddenWords.Mask(position, &masked);
      }

      char line[260];
      std::memset(line, 0, sizeof(line));
      if (g_serviceType == ServiceKorea) {
        sprintf_s(line, sizeof(line), "%s『%s』", guild, position);
      } else {
        sprintf_s(line, sizeof(line), "%s [%s]", guild, position);
      }
      this->m_lines.push_back(line);
    }
  }

  int width = 32;
  for (auto line = this->m_lines.begin(); line != this->m_lines.end(); ++line) {
    const std::string text = *line;
    const int lineWidth = this->TextWidth(text.c_str(), 0, 0, g_nameBalloonFontHeight, g_serviceFlag06, 0) + 8;
    width = std::max(lineWidth, width);
  }

  this->nameWidth = width;
  this->monsterType = monsterType;
  if (monsterType == MONSTER_BALLOON_NO_ICON || info.groupIconId != 0) {
    this->Resize(width, static_cast<int>(this->m_lines.size()) * (g_nameBalloonFontHeight + 2) + 6);
  } else {
    const char* path = nullptr;
    if (monsterType == MONSTER_BALLOON_BOSS) {
      path = "유저인터페이스\\montype_boss.bmp";
    } else if (monsterType == MONSTER_BALLOON_MVP) {
      path = "유저인터페이스\\montype_mvp.bmp";
    }

    if (path) {
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
      if (bitmap) {
        this->Resize(
          bitmap->image.width + this->nameWidth, LargerHeight(bitmap->image.height, this->m_lines.size() * (g_nameBalloonFontHeight + 2) + 6)
        );
      }
    }
  }

  this->Invalidate();
}

// OFFSET: 0x00866DE0
// FUNCTION: fn_10941
void UINameBalloonText::AddNameLine(const char* text) {
  if (this->m_lines.size() != 0 && this->m_lines.front() == text) {
    return;
  }

  this->m_lines.clear();
  this->m_lines.push_back(text);
  this->nameWidth = std::max(
    this->TextWidth(this->m_lines.back().c_str(), this->m_lines.back().size(), 0, g_nameBalloonFontHeight, g_serviceFlag06, 0) + 8, 32
  );
  this->Resize(this->nameWidth, g_nameBalloonFontHeight + 8);
  this->Invalidate();
}

// OFFSET: 0x00867740
// FUNCTION: fn_10942
void UIVerticalNameBalloonText::AddNameLine(const char* text) {
  if (this->m_lines.size() != 0 && this->m_lines.front() == text) {
    return;
  }

  this->m_lines.clear();
  this->m_lines.push_back(text);
  const int textHeight = this->VerticalTextHeight(this->m_lines.back().c_str(), 0, 0, g_nameBalloonFontHeight, g_serviceFlag06);
  this->textHeight = std::max(textHeight + 8, 32);
  this->Resize(g_nameBalloonFontHeight + 8, this->textHeight);
  this->Invalidate();
}

// OFFSET: 0x00867000
// FUNCTION: fn_45651
void UIVerticalNameBalloonText::SetNameLines(const CActorNameCard& info, bool stripHash) {
  this->m_lines.clear();

  std::string name = info.name;
  if (stripHash) {
    const std::size_t hash = name.find('#');
    if (hash != std::string::npos) {
      name.resize(hash);
    }
  }

  if (g_serviceFlag05) {
    if (info.clanName[0] == '\0') {
      this->textHeight = 0;
    } else {
      this->m_lines.push_back(info.clanName.c_str());
      this->textHeight = std::max(
        this->VerticalTextHeight(this->m_lines.back().c_str(), this->m_lines.back().size(), 0, g_nameBalloonFontHeight, g_serviceFlag06) + 8, 32
      );
    }
    this->m_lines.push_back(name.c_str());
    this->textHeight = std::max(
      this->VerticalTextHeight(this->m_lines.rbegin()->c_str(), 0, 0, g_nameBalloonFontHeight, g_serviceFlag06) + 8, this->textHeight
    );
  } else {
    if (info.partyName[0] == '\0') {
      this->m_lines.push_back(name.c_str());
    } else {
      char line[256];
      std::sprintf(line, "%s (%s)", name.c_str(), info.partyName.c_str());
      this->m_lines.push_back(line);
    }
    this->textHeight = std::max(
      this->VerticalTextHeight(this->m_lines.back().c_str(), this->m_lines.back().size(), 0, g_nameBalloonFontHeight, g_serviceFlag06) + 8, 32
    );

    if (info.guildName[0] != '\0') {
      char line[256];
      std::sprintf(line, "%s [%s]", info.guildName.c_str(), info.clanName.c_str());
      this->m_lines.push_back(line);
      this->textHeight = std::max(
        this->VerticalTextHeight(this->m_lines.rbegin()->c_str(), 0, 0, g_nameBalloonFontHeight, g_serviceFlag06) + 8, this->textHeight
      );
    }
  }

  this->Resize(this->textHeight, static_cast<int>(this->m_lines.size()) * (g_nameBalloonFontHeight + 2) + 6);
  this->Invalidate();
}

// OFFSET: 0x00A0F370
// FUNCTION: fn_15171
void CUIEquipmentPropertiesWnd::SetTab(const int& tab) {
  this->currentTab = tab;
  std::list<std::string> lines;
  EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->GetDescriptions(static_cast<int>(this->currentTab), lines);

  if (this->list->data != lines) {
    auto* listBox = this->list;
    std::swap(listBox->data, lines);
    listBox->UpdateScrollBar();
  }
}

// OFFSET: 0x0081C510
// FUNCTION: fn_10207
void UIRuneSetReWard::OnMouseHover(int, int) {
  if (!this->m_itemId) {
    return;
  }

  ITEM_INFO item;
  item.SetItemId(this->m_itemId);
  if (std::string("Unknown Item") == item.DisplayName(0)) {
    return;
  }

  item.identified = 1;
  int x = 0;
  int y = 0;
  this->ToScreen(x, y);
  CMode* tooltip = g_modeMgr.currentMode;
  if (tooltip) {
    tooltip->ShowTooltip(item.DisplayName(0).c_str(), x, y - 10, 0xFFFFFF, 0, 1);
  }
}

// OFFSET: 0x009F0AE0
// FUNCTION: fn_14671
void CUIStaticText::UpdateText() {
  this->tooltip.clear();
  if (this->fitText) {
    this->displayText = this->FitDisplayText(this->geometry.width, this->text.c_str(), this->fontIndex, this->fontHeight, this->bold);
    if (this->displayText != this->text) {
      this->tooltip = this->text;
    }
  } else {
    this->displayText = this->text;
  }

  const SIZE size =
    this->TextSize(this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->bold, 0);

  if (this->horizontalAlign == TA_LEFT) {
    this->textX = 0;
  } else if (this->horizontalAlign == TA_CENTER) {
    this->textX = static_cast<int>(std::round(static_cast<float>(this->geometry.width - size.cx) * 0.5f));
  } else if (this->horizontalAlign == TA_RIGHT) {
    this->textX = this->geometry.width - size.cx;
  }

  if (this->verticalAlign == TA_TOP) {
    this->textY = 0;
  } else if (this->verticalAlign == TA_CENTER) {
    this->textY = static_cast<int>(std::round(static_cast<float>(this->geometry.height - size.cy) * 0.5f));
  } else if (this->verticalAlign == TA_BOTTOM) {
    this->textY = this->geometry.height - size.cy;
  }

  this->Invalidate();
}

// OFFSET: 0x009ED010
// FUNCTION: fn_14566
void CUITextButton::UpdateText() {
  if (this->fitText) {
    if (this->orientation == 1) {
      this->displayText = this->FitVerticalDisplayText(this->geometry.height, this->text.c_str(), this->fontIndex, this->fontHeight, this->bold);
    } else {
      this->displayText = this->FitDisplayText(this->geometry.width, this->text.c_str(), this->fontIndex, this->fontHeight, this->bold);
    }
    if (this->displayText != this->text) {
      this->fullText = this->text;
    }
  } else {
    this->displayText = this->text;
    this->fullText.clear();
  }

  SIZE size;
  if (this->orientation == 1) {
    size = this->VerticalTextSize(this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->bold, 0);
  } else {
    size = this->TextSize(this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->bold, 0);
  }

  if (this->horizontalAlign == TA_LEFT) {
    this->textX = 0;
  } else if (this->horizontalAlign == TA_CENTER) {
    this->textX = (this->geometry.width - size.cx) / 2;
  } else if (this->horizontalAlign == TA_RIGHT) {
    this->textX = this->geometry.width - size.cx;
  }

  if (this->verticalAlign == TA_TOP) {
    this->textY = 0;
  } else if (this->verticalAlign == TA_CENTER) {
    this->textY = (this->geometry.height - size.cy) / 2;
  } else if (this->verticalAlign == TA_BOTTOM) {
    this->textY = this->geometry.height - size.cy;
  }

  this->Invalidate();
}

