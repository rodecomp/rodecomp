#include "UI/Lists/UIChatHisBox.h"
#include "Client/Input/InputCharset.h"
#include "Client/Input/Language.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemLink.h"
#include "Contents/Items/ItemNaming.h"
#include "Resource/Json/JsonCppLoader.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Window/InputFocus.h"
#include "UI/Edit/ItemTagRetirement.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

// OFFSET: 0x00896EB0
// FUNCTION: fn_11519
void UIItemTagCtrl::RemoveTagChild(UIWindow* child) {
  UIWindow* hoverWindow = g_windowMgr.GetHoverWindow();
  if (hoverWindow) {
    hoverWindow->RemoveChild(child, 1);
  }
}

// OFFSET: 0x00896EE0
// FUNCTION: fn_11520
void UIItemTagOnChat::RemoveTagChild(UIWindow* child) {
  if (g_windowMgr.inputSuggestionsEnabled == 1) {
    UIEditCtrl* chatEdit = ChatWindow()->m_chatEdit;
    if (chatEdit != nullptr && std::find(chatEdit->m_children.begin(), chatEdit->m_children.end(), child) != chatEdit->m_children.end()) {
      chatEdit->RemoveChild(child, 1);
      return;
    }
  }

  UIWindow* hoverWindow = g_windowMgr.GetHoverWindow();
  if (hoverWindow != nullptr && std::find(hoverWindow->m_children.begin(), hoverWindow->m_children.end(), child) != hoverWindow->m_children.end()) {
    hoverWindow->RemoveChild(child, 1);
  }
}

// OFFSET: 0x0086D5F0
// FUNCTION: fn_11049
UIItemTagButton::UIItemTagButton() {
  this->textY = 1;
  this->tipId = 0;
}

// OFFSET: 0x0086D670
// FUNCTION: fn_11050
UIItemTagCtrl::UIItemTagCtrl() : previousTagCount(0), tagWidth(0) {
  this->taggedText.clear();
  this->linkedText.clear();
}

// OFFSET: 0x0086D780
// FUNCTION: fn_11051
UIItemTagOnChat::UIItemTagOnChat() {
}

// OFFSET: 0x0086D7E0
// FUNCTION: fn_11052
UIItemTagOnMail::UIItemTagOnMail() {
}

// OFFSET: 0x0086D860
// FUNCTION: fn_11053
UIItemTagOnMegaPhone::UIItemTagOnMegaPhone() {
}

// OFFSET: 0x00870DF0
// FUNCTION: fn_11104
UIItemTagCtrl::~UIItemTagCtrl() {
  this->ClearTags();
}

// OFFSET: 0x00870EB0
// FUNCTION: fn_48615
UIItemTagOnChat::~UIItemTagOnChat() = default;

// OFFSET: 0x00870F00
// FUNCTION: fn_49335
// OFFSET: 0x00873500
// FUNCTION: fn_11153
UIItemTagOnMail::~UIItemTagOnMail() {
  this->ClearTags();
}

// OFFSET: 0x00870F70
// FUNCTION: fn_49334
UIItemTagOnMegaPhone::~UIItemTagOnMegaPhone() {
  this->ClearTags();
}

// OFFSET: 0x00879830
// FUNCTION: fn_11218
bool UIItemTagOnChat::CanInsertTag(const std::string& name, int width) {
  if (g_windowMgr.GetHoverWindow()->geometry.id != ID_WHISPER_EDIT && g_windowMgr.GetHoverWindow()->geometry.id != ID_CHATROOM_EDIT &&
      !g_windowMgr.inputSuggestionsEnabled) {
    this->ClearTags();
    return false;
  }

  if (this->tags.size() >= 3) {
    return false;
  }

  std::string tag = "<";
  this->tagWidth = width;
  tag += this->FitTextToWidth(name, this->tagWidth / 2);
  tag += ">";

  UIEditCtrl* edit = static_cast<UIEditCtrl*>(g_windowMgr.GetHoverWindow());
  this->taggedText = edit->text;
  const std::string text = this->taggedText += tag;
  const unsigned int maximum = static_cast<unsigned int>(edit->maximum);
  return text.size() <= maximum;
}

// OFFSET: 0x00879A10
// FUNCTION: fn_11219
bool UIItemTagOnMail::CanInsertTag(const std::string& name, int width) {
  if (this->tags.size() > 2) {
    return false;
  }

  std::string tag = "<";
  this->tagWidth = width;
  tag += this->FitTextToWidth(name, this->tagWidth / 2);
  tag += ">";

  UIRodexEditCtrl3* contents = g_windowMgr.rodexComposeWnd->m_contents;
  const unsigned int maximum = contents->maximum;
  this->taggedText = contents->text;
  const std::string text = this->taggedText += tag;
  return text.size() <= maximum;
}

// OFFSET: 0x0087ABB0
// FUNCTION: fn_11239
bool UIItemTagCtrl::SyncTagsWithText() {
  std::string text = this->taggedText;
  std::list<ItemTagRecord> kept;

  while (text.find("<") != std::string::npos) {
    std::string token = text.substr(text.find("<"));

    if (token.find(">") != std::string::npos) {
      text = text.substr(text.find(">") + 1);
      token = token.substr(0, token.find(">") + 1);

      for (auto entry = this->tags.begin(); entry != this->tags.end(); ++entry) {
        std::string fitted = this->FitTextToWidth(entry->name, this->tagWidth / 2);
        if (token.find(fitted) != std::string::npos) {
          entry->index = kept.size();
          kept.push_back(*entry);
          this->tags.erase(entry);
          break;
        }
      }
    } else {
      text = text.substr(text.find("<") + 1);
    }
  }

  this->ClearTags();
  this->tags.swap(kept);
  return true;
}

// OFFSET: 0x00896F60
// FUNCTION: fn_11521
void UIItemTagOnMail::RemoveTagChild(UIWindow* child) {
  if (g_windowMgr.rodexComposeWnd) {
    g_windowMgr.rodexComposeWnd->RemoveChild(child, 1);
  }
}

// OFFSET: 0x00896F80
// FUNCTION: fn_11522
void UIItemTagOnMegaPhone::RemoveTagChild(UIWindow* child) {
  if (g_windowMgr.npcTextEditDialogWnd) {
    g_windowMgr.npcTextEditDialogWnd->RemoveChild(child, 1);
  }
}

// OFFSET: 0x0087A2F0
// FUNCTION: fn_11231
void UIItemTagCtrl::ClearTags() {
  for (auto entry = this->tags.begin(); entry != this->tags.end();) {
    this->RemoveTagChild(entry->child);
    entry = this->tags.erase(entry);
  }

  this->tags.clear();
}

// OFFSET: 0x00879820
// FUNCTION: fn_11217
bool UIItemTagCtrl::CanInsertTag(const std::string&, int) {
  return true;
}

// OFFSET: 0x0087A5A0
// FUNCTION: fn_11235
std::string UIItemTagCtrl::AppendTag(const std::string& name) {
  std::string tag = "<";
  tag += this->FitTextToWidth(name, this->tagWidth / 2);
  tag += ">";
  this->taggedText += tag;
  return this->taggedText;
}

// OFFSET: 0x0089CF10
// FUNCTION: fn_11595
void UIItemTagOnMail::SetLines(const std::vector<std::string>& lines) {
  this->m_lines.clear();

  for (std::size_t index = 0; index < lines.size(); ++index) {
    this->m_lines.push_back(lines[index]);
  }
}

// OFFSET: 0x0089CFE0
// FUNCTION: fn_11597
void UIItemTagCtrl::AddItemTag(const ITEM_INFO& item, unsigned int color) {
  std::string tag = "<";
  tag += item.DisplayName(0);
  tag += ">";

  UIItemTagButton* button = new UIItemTagButton();

  std::string label = "<";
  label += this->FitTextToWidth(item.DisplayName(0), this->tagWidth / 2);
  label += ">";

  button->Configure(label.c_str(), color, 0, 12, 0, 0);
  button->SetTooltip(tag.c_str());
  button->SetId(ID_ITEM_TAG);
  button->Move(0, 0);
  button->item = item;
  this->AddTagButton(button);

  std::string link = "";
  char delimiters[] = "!#$%&'()*+,-/";
  if (this->ItemLinkNumberText(item.location).size() <= 5) {
    for (unsigned int index = 0; index < 5 - this->ItemLinkNumberText(item.location).size(); ++index) {
      link += "0";
    }
  }

  link += this->ItemLinkNumberText(item.location);

  link += item.IsEquipment() ? "1" : "0";
  link += this->ItemLinkNumberText(std::atoi(item.itemId.c_str()));

  if (item.refiningLevel != 0) {
    link.push_back(delimiters[ITEM_LINK_DELIMITER_REFINE]);
    link += this->ItemLinkNumberText(item.refiningLevel);
  }

  link += delimiters[ITEM_LINK_DELIMITER_SPRITE];
  link += this->ItemLinkNumberText(item.sprite);
  link.push_back(delimiters[ITEM_LINK_DELIMITER_GRADE]);
  link += this->ItemLinkNumberText(item.grade);

  int slots = item.SlotCount();
  if (slots == 0) {
    slots = 4;
  }

  const std::uint32_t* cards = item.cards;
  for (int index = 0; index < 4; ++index) {
    if (item.cards[index] != 0) {
      slots = 4;
    }
  }

  for (int index = 0; index < slots; ++index, ++cards) {
    link += delimiters[ITEM_LINK_DELIMITER_CARD];
    link += this->ItemLinkNumberText(index < 4 ? *cards : 0);
  }

  const ItemOptionRecord* options = item.options;
  const int optionCount = item.optionCount;
  for (int index = 0; index < optionCount; ++index) {
    link += delimiters[ITEM_LINK_DELIMITER_OPTION_ID];
    link += this->ItemLinkNumberText(options[index].id);
    link += delimiters[ITEM_LINK_DELIMITER_OPTION_PARAMETER];
    link += this->ItemLinkNumberText(options[index].parameter);
    link += delimiters[ITEM_LINK_DELIMITER_OPTION_VALUE];
    link += this->ItemLinkNumberText(options[index].value);
  }

  ItemTagRecord record;
  char number[64];
  std::memset(number, 0, sizeof(number));
  record.child = button;
  StringFormat(number, sizeof(number), _TRUNCATE, "%s", this->ItemLinkNumberText(std::atoi(item.itemId.c_str())).c_str());
  StringFormat(record.number, sizeof(record.number), _TRUNCATE, "%s", number);
  StringFormat(record.name, sizeof(record.name), _TRUNCATE, "%s", item.DisplayName(0).c_str());
  StringFormat(record.link, sizeof(record.link), _TRUNCATE, "%s", link.c_str());
  this->tags.push_back(record);
}

// OFFSET: 0x00881080
// FUNCTION: fn_11294
void UIItemTagCtrl::SetTaggedText(const std::string& text, int width) {
  this->taggedText = text;
  this->tagWidth = width;
}

// OFFSET: 0x008809A0
// FUNCTION: fn_45601
unsigned int UIItemTagCtrl::GetVisibleTagPrefix(std::string& visible, const std::string& text) {
  unsigned int firstVisible = 0;
  UIWindow* hover = g_windowMgr.GetHoverWindow();
  if (hover == nullptr) {
    return 0;
  }

  switch (hover->geometry.id) {
  case ID_WHISPER_EDIT:
  case ID_NPC_TEXT_EDIT:
  case ID_CHAT_EDIT:
  case ID_CHATROOM_EDIT:
    firstVisible = static_cast<UIEditCtrl*>(hover)->firstVisible;
    break;
  }

  if (text.size() >= firstVisible) {
    visible = text.substr(firstVisible);
    return firstVisible;
  }

  return firstVisible;
}

// OFFSET: 0x00879BC0
// FUNCTION: fn_11220
bool UIItemTagOnMegaPhone::CanInsertTag(const std::string& name, int width) {
  if (this->tags.size() > 2) {
    return false;
  }

  std::string tag = "<";
  this->tagWidth = width;
  tag += this->FitTextToWidth(name, this->tagWidth / 2);
  tag += ">";

  unsigned bytes = 0;
  this->textWidth = g_windowMgr.npcTextEditDialogWnd->MeasureText(tag, bytes);

  {
    UIEditCtrl* edit = g_windowMgr.npcTextEditDialogWnd->edit;
    const unsigned int maximum = edit->maximum;
    this->taggedText = edit->text;
    const std::string text = this->taggedText += tag;
    return text.size() <= maximum;
  }
}

// OFFSET: 0x0087D240
// FUNCTION: fn_11260
bool UIItemTagCtrl::RemoveInvalidTag(std::list<ItemTagRecord>::iterator& entry) {
  const std::string fitted = this->FitTextToWidth(entry->name, this->tagWidth / 2);
  std::string remaining = this->taggedText;
  const int bytes = static_cast<int>(std::strlen(fitted.c_str()));
  int found = static_cast<int>(this->taggedText.find(fitted));

  if (found == -1) {
    this->RemoveTagChild(entry->child);
    entry = this->tags.erase(entry);
    return true;
  }

  int absolute = found;
  int count = 0;

  do {
    std::string before = "";
    if (found > 0) {
      before = remaining.substr(found - 1, 1);
    }

    std::string after = "";
    if (found + bytes >= 0) {
      after = remaining.substr(found + bytes, 1);
    }

    bool atCursor;
    if (before.find("<") != std::string::npos && after.find(">") == std::string::npos) {
      atCursor = (!g_windowMgr.rodexComposeWnd || g_windowMgr.rodexComposeWnd->m_contents == g_windowMgr.GetHoverWindow()) &&
                 absolute + bytes == g_serverLanguage->cursor;
    } else if (before.find("<") == std::string::npos && after.find(">") != std::string::npos) {
      atCursor = (!g_windowMgr.rodexComposeWnd || g_windowMgr.rodexComposeWnd->m_contents == g_windowMgr.GetHoverWindow()) &&
                 absolute == g_serverLanguage->cursor;
    } else if (before.find("<") != std::string::npos && after.find(">") != std::string::npos) {
      ++count;
      if (count > entry->index) {
        return false;
      }
      atCursor = false;
    } else {
      remaining = remaining.substr(found + bytes);
      if (absolute != found) {
        absolute += found + bytes;
      } else {
        absolute += bytes;
      }
      found = static_cast<int>(remaining.find(fitted));
      continue;
    }

    if (atCursor) {
      if (before.find("<") != std::string::npos) {
        remaining = this->taggedText.substr(0, absolute - 1);
      } else {
        remaining = this->taggedText.substr(0, absolute);
      }
      if (after.find(">") != std::string::npos) {
        absolute += bytes + 1;
      } else {
        absolute += bytes;
      }
      remaining += this->taggedText.substr(absolute);
      g_serverLanguage->ReplaceInput(remaining.c_str());
      this->RemoveTagChild(entry->child);
      entry = this->tags.erase(entry);
      return true;
    }

    if (entry->index == 0) {
      break;
    }

    remaining = remaining.substr(found + bytes);
    found = static_cast<int>(remaining.find(fitted));
    if (found == -1) {
      return false;
    }
    absolute += found + bytes;
  } while (found != -1);

  return false;
}

// OFFSET: 0x0087DE90
// FUNCTION: fn_51889
void UIItemTagCtrl::SnapTagSelection(const std::string& prefix, const int& bytes, int) {
  if (g_windowMgr.rodexComposeWnd && g_windowMgr.rodexComposeWnd->m_contents != g_windowMgr.GetHoverWindow()) {
    return;
  }

  const int start = static_cast<int>(prefix.size());
  const int end = start + 2 + bytes;
  const int cursor = g_serverLanguage->cursor;

  if (cursor > start && cursor < end) {
    if (start + bytes / 2 + 1 > cursor) {
      g_serverLanguage->Select(end, end);
    } else {
      g_serverLanguage->Select(start, start);
    }
  }
}

// OFFSET: 0x008962C0
// FUNCTION: fn_11517
void UIItemTagCtrl::UpdateItemTags() {
  this->linkedText.clear();
  if (this->previousTagCount != static_cast<int>(this->tags.size()) && this->SyncTagsWithText()) {
    this->previousTagCount = static_cast<int>(this->tags.size());
  }

  std::string prefix = "";
  std::string remaining = this->taggedText;
  if (this->tags.empty()) {
    this->linkedText += remaining;
  } else {
    for (auto entry = this->tags.begin(); entry != this->tags.end();) {
      if (this->RemoveInvalidTag(entry)) {
        break;
      }

      const std::string fitted = this->FitTextToWidth(entry->name, this->tagWidth / 2);
      std::string display = "<";
      display += fitted;
      display += ">";

      const std::size_t found = remaining.find(display);
      if (found != std::string::npos) {
        const std::string head = remaining.substr(0, found);
        prefix += head;

        std::string visible = head;
        const unsigned int firstVisible = this->GetVisibleTagPrefix(visible, prefix);
        if (firstVisible != 0 && prefix.size() <= firstVisible) {
          this->PlaceTagButton(entry->child, visible, 1000, 0);
        } else {
          this->PlaceTagButton(entry->child, visible, 0, 0);
        }

        const int bytes = static_cast<int>(std::strlen(fitted.c_str()));
        if (!g_windowMgr.rodexComposeWnd || g_windowMgr.rodexComposeWnd->m_contents == g_windowMgr.GetHoverWindow()) {
          const int cursor = g_serverLanguage->cursor;
          int position = static_cast<int>(prefix.size()) + bytes + 2;
          if (cursor > static_cast<int>(prefix.size()) && cursor < position) {
            if (static_cast<int>(prefix.size()) + bytes / 2 + 1 > cursor) {
              g_serverLanguage->Select(position, position);
            } else {
              g_serverLanguage->Select(static_cast<int>(prefix.size()), static_cast<int>(prefix.size()));
            }
          }
        }

        this->linkedText += head;
        this->linkedText += g_itemLinkTagBegin;
        this->linkedText += entry->link;
        this->linkedText += g_itemLinkTagEnd;
        remaining = remaining.substr(found + display.size());
        prefix += display;
        ++entry;
        if (entry == this->tags.end()) {
          break;
        }
      } else {
        ++entry;
      }
    }

    this->linkedText += remaining;
  }
}

// OFFSET: 0x00894DC0
// FUNCTION: fn_52127
void UIChatHisBox::JoinSplitLinkLines(std::vector<std::string>& lines) {
  std::string remaining = "";
  for (unsigned int line = 0; line < lines.size(); ++line) {
    remaining = lines[line];
    int offset = 0;
    std::size_t position = remaining.find(g_itemLinkTagEnd);
    while (position != std::string::npos) {
      offset += position + g_itemLinkTagEnd.size();
      remaining = remaining.substr(position + g_itemLinkTagEnd.size());
      position = remaining.find(g_itemLinkTagEnd);
    }

    const std::size_t begin = remaining.find(g_itemLinkTagBegin.substr(0, 2));
    if (begin != std::string::npos) {
      offset += begin;
      remaining = remaining.substr(begin);
      if (line + 1 < lines.size()) {
        remaining.append(lines[line + 1]);
        lines[line + 1].swap(remaining);
        lines[line] = lines[line].substr(0, offset);
      }
    }
  }

  remaining.clear();
  const std::string open = "<";
  const std::string close = ">";
  for (unsigned int line = 0; line < lines.size(); ++line) {
    remaining = lines[line];
    int offset = 0;
    std::size_t position = remaining.find(close);
    while (position != std::string::npos) {
      offset += position + close.size();
      remaining = remaining.substr(position + close.size());
      position = remaining.find(close);
    }

    const std::size_t begin = remaining.find(open);
    if (begin != std::string::npos) {
      offset += begin;
      remaining = remaining.substr(begin);
      if (line + 1 < lines.size()) {
        remaining.append(lines[line + 1]);
        lines[line + 1].swap(remaining);
        lines[line] = lines[line].substr(0, offset);
      }
    }
  }
}
