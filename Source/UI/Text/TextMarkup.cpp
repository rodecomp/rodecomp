#include "UI/Text/ColoredText.h"
#include "Resource/Json/JsonCppLoader.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Text/UITextViewer.h"

#include <windows.h>
#include <utility>
#include <string_view>

namespace {
  // INLINED
  bool Hex(unsigned char value) {
    return (value >= '0' && value <= '9') || (value >= 'a' && value <= 'f') || (value >= 'A' && value <= 'F');
  }
}

// OFFSET: 0x0049D980
// FUNCTION: fn_49116
// GLOBAL: gl_24593
const std::string g_naviTagBegin = "<NAVI>";

// OFFSET: 0x0049D950
// FUNCTION: fn_49117
// GLOBAL: gl_24594
const std::string g_naviTagEnd = "</NAVI>";

// OFFSET: 0x0049D740
// FUNCTION: fn_48953
// GLOBAL: gl_25480
static const std::string g_itemLinkTagOpen = "<ITEML>";

// OFFSET: 0x0049D7D0
// FUNCTION: fn_49118
// GLOBAL: gl_24595
const std::string g_itemTagBegin = "<ITEM>";

// OFFSET: 0x0049D7A0
// FUNCTION: fn_49119
// GLOBAL: gl_24596
const std::string g_itemTagEnd = "</ITEM>";

// OFFSET: 0x0049D9F0
// FUNCTION: fn_49122
// GLOBAL: gl_24599
const std::string g_questTagBegin = "<QUEST>";

// OFFSET: 0x0049D9C0
// FUNCTION: fn_49123
// GLOBAL: gl_24600
const std::string g_questTagEnd = "</QUEST>";

// OFFSET: 0x00A7CA90
// FUNCTION: fn_16949
void UIWindow::ExtractNavigationTextLinks(const std::string& text, std::vector<TextLink>& links) {
  ExtractTextLinks(text, g_naviTagBegin, g_naviTagEnd, links);
}

// OFFSET: 0x0049DAB0
// FUNCTION: fn_49120
// GLOBAL: gl_24597
const std::string g_tipBoxTagBegin = "<TIPBOX>";

// OFFSET: 0x0049DA80
// FUNCTION: fn_49121
// GLOBAL: gl_24598
const std::string g_tipBoxTagEnd = "</TIPBOX>";

// OFFSET: 0x00A7D690
// FUNCTION: fn_16951
void UIWindow::ExtractTipBoxTextLinks(const std::string& text, std::vector<TextLink>& links) {
  ExtractTextLinks(text, g_tipBoxTagBegin, g_tipBoxTagEnd, links);
}

// OFFSET: 0x0049DB10
// FUNCTION: fn_49114
// GLOBAL: gl_24591
const std::string g_urlTagBegin = "<URL>";

// OFFSET: 0x0049DAE0
// FUNCTION: fn_49115
// GLOBAL: gl_24592
const std::string g_urlTagEnd = "</URL>";

// OFFSET: 0x00A7D6B0
// FUNCTION: fn_16952
void UIWindow::ExtractUrlTextLinks(const std::string& text, std::vector<TextLink>& links) {
  ExtractTextLinks(text, g_urlTagBegin, g_urlTagEnd, links);
}

// OFFSET: 0x00A81A70
// FUNCTION: fn_16980
bool UIWindow::HasTextLinks(const std::string& text) {
  bool hasLink = false;
  if (text.find(g_urlTagBegin) != std::string::npos) {
    hasLink = true;
  }

  if (text.find(g_itemTagBegin) != std::string::npos || text.find(g_tipBoxTagBegin) != std::string::npos) {
    return true;
  }

  if (text.find(g_naviTagBegin) != std::string::npos) {
    hasLink = true;
  }

  if (text.find(g_itemLinkTagOpen) != std::string::npos || text.find(g_questTagBegin) != std::string::npos) {
    return true;
  }

  return hasLink;
}

// OFFSET: 0x008791E0
// FUNCTION: fn_11214
std::string UIWindow::ExpandTextEscapes(const std::string& text) {
  std::string result = text;
  auto position = result.find("\\n");

  while (position != std::string::npos) {
    result.replace(position, 2, "\n");
    position = result.find("\\n");
  }

  position = result.find("\\r");

  while (position != std::string::npos) {
    result.replace(position, 2, "\r");
    position = result.find("\\r");
  }

  return result;
}

// OFFSET: 0x00A7EDC0
// FUNCTION: fn_16961
std::string UIWindow::RemoveTextColors(const char* text) {
  const std::string_view view(text);
  const char* end = view.data() + view.size();
  const char* current = view.data();
  std::string result;

  while (current < end) {
    const char* next = SegmentEnd(current, end);
    result += std::string(current, next);

    if (next >= end) {
      break;
    }

    current = next == nullptr ? nullptr : (*next == '^' ? next + 7 : next);
  }

  return result;
}

// OFFSET: 0x00877650
// FUNCTION: fn_11210
void UITextViewer::SplitTextLinkArguments(std::string text, UITextButton* button) {
  if (text.empty()) {
    return;
  }

  std::string remaining = text;
  auto comma = remaining.find(",");

  while (comma != std::string::npos) {
    const std::string argument = remaining.substr(0, comma);
    button->AddLine(argument);
    remaining = remaining.substr(comma + 1);
    comma = remaining.find(",");
  }

  button->AddLine(remaining);
}
