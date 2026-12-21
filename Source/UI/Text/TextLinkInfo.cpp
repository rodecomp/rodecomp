#include "UI/Text/ColoredText.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Text/UITextViewer.h"

#include <string>
#include <vector>

// OFFSET: 0x0049DA50
// FUNCTION: fn_48951
// GLOBAL: gl_25478
static const std::string g_infoTagBegin = "<INFO>";

// OFFSET: 0x0049DA20
// FUNCTION: fn_48952
// GLOBAL: gl_25479
static const std::string g_infoTagEnd = "</INFO>";

// OFFSET: 0x00A7CAB0
// FUNCTION: fn_16950
void UIWindow::ExtractTextLinks(const std::string& source, const std::string& begin, const std::string& end, std::vector<TextLink>& links) {
  std::string text = source;
  int position = static_cast<int>(text.find(begin));

  if (position == -1) {
    return;
  }

  std::uint32_t offset;

  {
    std::string prefix = text.substr(0, position);
    prefix = RemoveTextLinkInfo(prefix);
    offset = static_cast<std::uint32_t>(prefix.size());
  }

  do {
    position += static_cast<int>(begin.size());
    std::string tail = text.substr(position);
    const int close = static_cast<int>(tail.find(end.data(), 0, end.size()));

    if (close != -1) {
      std::string display = tail.substr(0, close);
      const int info = static_cast<int>(display.find(std::string_view(g_infoTagBegin)));
      std::string metadata = "";

      if (info != -1) {
        display = tail.substr(0, info);
        metadata = tail.substr(info + g_infoTagBegin.size());
        const int infoEnd = static_cast<int>(metadata.find(g_infoTagEnd));

        do {
          if (infoEnd == -1) {
            break;
          }
          metadata = metadata.substr(0, infoEnd);
        } while (false);
      }

      TextLink link;
      link.position = offset;
      link.display = display;
      link.metadata = metadata;
      links.push_back(link);
      offset += static_cast<std::uint32_t>(display.size());

      text = tail.substr(end.size() + close);
      position = static_cast<int>(text.find(begin));

      if (position != -1) {
        std::string prefix = text.substr(0, position);
        prefix = RemoveTextLinkInfo(prefix);
        offset += static_cast<std::uint32_t>(prefix.size());
      }
    }
  } while (position != -1);
}

// OFFSET: 0x00A7EF40
// FUNCTION: fn_16962
const std::string UIWindow::RemoveTextLinkInfo(const std::string& source) {
  std::string text = source;
  int position = static_cast<int>(text.find(g_infoTagBegin));

  if (position == -1) {
    return source;
  }

  std::string result = "";

  do {
    if (position > 0) {
      result += text.substr(0, position);
    }

    const int close = static_cast<int>(text.find(g_infoTagEnd.data(), 0, g_infoTagEnd.size()));

    if (close == -1) {
      continue;
    }

    text = text.substr(g_infoTagEnd.size() + close);
    position = static_cast<int>(text.find(g_infoTagBegin.data(), 0, g_infoTagBegin.size()));
  } while (position != -1);

  return result + text;
}
