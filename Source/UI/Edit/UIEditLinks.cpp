#include "Resource/Json/JsonCppLoader.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Client/Input/InputCharset.h"
#include "Client/Input/Language.h"
#include "UI/Window/InputFocus.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Buttons/UINaviLinkButton.h"
#include "UI/Window/UIEnums.h"

#include <algorithm>
#include <cstring>
#include <mbstring.h>
#include <new>

// OFFSET: 0x00854470
// FUNCTION: fn_10748
bool UIEditCtrl::RemoveInvalidLink(int type, std::list<UIWindow*>::iterator& entry) {
  std::string name;

  if (type == ID_NAVI_LINK) {
    NavigationLinkParser* const parser = g_navigationLinkParser;
    name = parser->FormatNavigationLink(static_cast<UINaviLinkButton*>(*entry)->Link(), false);
  }

  const std::string current = this->text;

  if (name.empty()) {
    return true;
  }

  const std::string fitted = this->FitTextToWidth(name, this->geometry.width / 2);
  std::string remaining = current;
  const int bytes = static_cast<int>(std::strlen(fitted.c_str()));
  int found = static_cast<int>(current.find(fitted));

  if (found == -1) {
    this->RemoveChild(*entry, 1);
    entry = this->links.erase(entry);
    return true;
  }

  int position = found;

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
      atCursor = (!g_windowMgr.rodexComposeWnd ||
                  g_windowMgr.rodexComposeWnd->m_contents == g_windowMgr.GetHoverWindow()) &&
                 position + bytes == g_serverLanguage->cursor;
    } else if (before.find("<") == std::string::npos && after.find(">") != std::string::npos) {
      atCursor = (!g_windowMgr.rodexComposeWnd ||
                  g_windowMgr.rodexComposeWnd->m_contents == g_windowMgr.GetHoverWindow()) &&
                 position == g_serverLanguage->cursor;
    } else if (before.find("<") != std::string::npos && after.find(">") != std::string::npos) {
      return false;
    } else {
      remaining = remaining.substr(found + bytes);
      if (position != found) {
        position += found;
      }
      position += bytes;
      found = static_cast<int>(remaining.find(fitted));
      continue;
    }

    if (atCursor) {
      if (before.find("<") != std::string::npos) {
        remaining = current.substr(0, position - 1);
      } else {
        remaining = current.substr(0, position);
      }

      if (after.find(">") != std::string::npos) {
        position += bytes + 1;
      } else {
        position += bytes;
      }

      remaining.append(current.substr(position));
      g_serverLanguage->ReplaceInput(remaining.c_str());
      this->RemoveChild(*entry, 1);
      entry = this->links.erase(entry);
      return true;
    }
  } while (found != -1);

  return true;
}

// OFFSET: 0x008550B0
// FUNCTION: fn_10749
void UIEditCtrl::SetCursor(std::size_t position) {
  position = position > this->text.size() ? this->text.size() : position;
  this->anchor = this->cursor = static_cast<int>(position);
  g_serverLanguage->Select(this->cursor, this->cursor);
}

// OFFSET: 0x00855150
// FUNCTION: fn_10751
void UIEditCtrl::MoveCursorToEnd() {
  if (g_windowMgr.GetHoverWindow() == this) {
    g_serverLanguage->Select(static_cast<int>(g_serverLanguage->text.size()), static_cast<int>(g_serverLanguage->text.size()));
    return;
  }
  this->anchor = static_cast<int>(this->text.size());
  this->cursor = static_cast<int>(this->text.size());
}

// OFFSET: 0x008550E0
// FUNCTION: fn_10750
__declspec(noinline) void UIEditCtrl::SnapLinkSelection(const std::string& prefix, const int& bytes) {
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

// OFFSET: 0x00861B50
// FUNCTION: fn_10903
void UIEditCtrl3::PlaceLinks(const std::string& value, int y, int line, int firstLine, int endLine) {
  if (this->links.size() == 0) {
    return;
  }

  bool tagged = false;

  for (auto entry = this->links.begin(); entry != this->links.end(); ++entry) {
    UIWindow* window = *entry;

    if (window->geometry.id != ID_NAVI_LINK) {
      continue;
    }

    tagged = true;

    if (static_cast<UINaviLinkButton*>(window)->line < firstLine || static_cast<UINaviLinkButton*>(window)->line > endLine - 1) {
      window->Move(-1000, -1000);
    }
  }

  if (!tagged) {
    return;
  }

  const std::string remaining = value;

  {
    std::string prefix, rest;

    if (value.find("<") == std::string::npos && value.find(">") == std::string::npos) {
      return;
    }

    std::list<UIWindow*>::iterator it;
    for (auto entry = this->links.begin(); entry != this->links.end(); entry = ++it) {
      if (this->RemoveInvalidLink(ID_NAVI_LINK, entry)) {
        break;
      }

      it = entry;
      auto* button = static_cast<UINaviLinkButton*>(*it);
      NavigationLinkParser* parser = g_navigationLinkParser;
      const std::string name = parser->FormatNavigationLink(button->Link(), false);
      const std::string fitted = this->FitTextToWidth(name, this->geometry.width / 2);
      std::string display = "<";
      display += fitted;
      display += ">";
      const std::size_t found = remaining.find(display);

      if (found != std::string::npos) {
        this->pendingText[line].clear();
        prefix = remaining.substr(0, found);
        rest = remaining.substr(found + std::strlen(display.c_str()));

        int x = 3;
        if (this->invalidatesParent == 0 && this->firstVisible != 0) {
          x = 3 - this->TextWidth(this->text.c_str(), this->firstVisible, 0, 12, 0, 0);
        }

        button->line = line;
        (*it)->Move(x - 1 + this->TextWidth(prefix.c_str(), 0, 0, 12, 0, 0), y);
      }

      const std::string visible = this->FitTextToWidth(name, this->geometry.width / 2);
      this->SnapLinkSelection(prefix, static_cast<int>(std::strlen(visible.c_str())));
      this->pendingText[line] += prefix;
      this->pendingText[line] += button->Link();
      this->pendingText[line] += rest;
    }
  }
}

// OFFSET: 0x008624B0
// FUNCTION: fn_10904
void UIEditCtrl::UpdateLinks() {
  if (this->links.size() == 0) {
    return;
  }

  bool hasLink = false;
  for (auto it = this->links.begin(); it != this->links.end();) {
    UIWindow* window = *it;
    ++it;
    if (window->geometry.id == ID_NAVI_LINK) {
      hasLink = true;
    }
  }

  if (!hasLink) {
    return;
  }

  this->linkedText.clear();
  std::string prefix = "";
  std::string remaining = this->text;

  for (auto entry = this->links.begin(); entry != this->links.end(); ++entry) {
    if (this->RemoveInvalidLink(ID_NAVI_LINK, entry)) {
      remaining = g_serverLanguage->text.c_str();
      break;
    }

    NavigationLinkParser* const parser = g_navigationLinkParser;
    auto* button = static_cast<UINaviLinkButton*>(*entry);
    const std::string name = parser->FormatNavigationLink(button->Link(), false);
    const std::string fitted = this->FitTextToWidth(name, this->geometry.width / 2);
    std::string display = "<";
    display.append(fitted.c_str(), fitted.size());
    display += ">";
    const int found = static_cast<int>(remaining.find(display));

    if (found != -1) {
      const std::string head = remaining.substr(0, found);
      prefix += head;
      std::string visible = head;

      const int visibleOffset = this->firstVisible;
      if (prefix.size() - 1 < static_cast<unsigned>(visibleOffset)) {
        visible = prefix.substr(prefix.size() - 1);
      } else {
        visible = prefix.substr(visibleOffset);
      }

      const int firstVisible = this->firstVisible;
      if (firstVisible != 0 && prefix.size() <= static_cast<unsigned>(firstVisible)) {
        (*entry)->Move(1000, this->textY - 1);
      } else {
        (*entry)->Move(this->TextWidth(visible.c_str(), 0, 0, 12, 0, 0) + 2, this->textY - 1);
      }

      this->SnapLinkSelection(prefix, static_cast<int>(std::strlen(fitted.c_str())));
      this->linkedText += head;
      this->linkedText += button->Link();
      remaining = remaining.substr(found + display.size());
      prefix += display;
      if (++entry == this->links.end()) {
        break;
      }
    } else {
      ++entry;
    }
  }

  this->linkedText += remaining;
}

// OFFSET: 0x0085A5D0
// FUNCTION: fn_10779
std::string UIEditCtrl::BracketFittedText(const std::string& name) {
  std::string result = "";
  result += '<';
  result += this->FitTextToWidth(name, this->geometry.width / 2);
  result += '>';
  return result;
}

// OFFSET: 0x0085A870
// FUNCTION: fn_10780
void UIChatEditCtrl::InsertItemTag(int tagId) {
  if (!this->itemTags) {
    this->itemTags = new (std::nothrow) UIItemTagOnChat();
    if (!this->itemTags) {
      return;
    }
  }

  if (static_cast<int>(this->itemTags->tags.size()) >= 3 || this->tagTextLength + this->text.size() > static_cast<unsigned>(this->maximum)) {
    return;
  }

  const std::string tag = this->itemTags->AddSkillTag(tagId, 0x7F00E4);
  g_serverLanguage->ReplaceInput((this->text + tag).c_str());
  UIItemTagOnChat* const tags = this->itemTags;
  tags->taggedText = this->text;
}

