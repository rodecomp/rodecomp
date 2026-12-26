#include "Client/Input/InputCharset.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Render/Text/TextContext.h"
#include "UI/Text/TextWrapping.h"
#include "Utility/Text/TextTokens.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include <mbstring.h>
#include <windows.h>

// OFFSET: 0x009B43C0
// FUNCTION: fn_13830
__declspec(noinline) static void AppendLine(std::vector<std::string>& lines, const char* first, const char* last) {
  const std::string line(first, last);
  lines.push_back(line);
}

// OFFSET: 0x009B44C0
// FUNCTION: fn_13831
void AppendLine(std::vector<std::string>& lines, const char* text) {
  const std::string line(text);
  lines.push_back(line);
}

// OFFSET: 0x009B4390
// FUNCTION: fn_52119
void AppendLine(std::vector<std::string>& lines, const std::string& line) {
  lines.push_back(line);
}

// OFFSET: 0x009B5100
// FUNCTION: fn_46536
inline int HexColorToken(const char* text, const char* end) {
  constexpr int hexColorDigitCount = 6;
  if (*text != '^' || end - text <= hexColorDigitCount) {
    return 0;
  }

  for (int index = 1; index <= hexColorDigitCount; ++index) {
    if (g_colorHexDigit[static_cast<signed char>(text[index])] == 0) {
      return 0;
    }
  }

  return 1;
}

// OFFSET: 0x009B4220
// FUNCTION: fn_13829
void WrapPlainText(const char* text, std::vector<std::string>& lines, int width) {
  const char* current = text;
  const char* end = text + std::strlen(text);
  const char* breakAt = text;
  const char* limit = text + width;
  const char* marker = text + TextContext::Marker(text, static_cast<unsigned>(end - text));

  while (current < end) {
    current = g_serverLanguage->NextChar(current, static_cast<int>(end - current));

    while (*current == ' ') {
      ++current;
      breakAt = current;
    }

    if (current >= limit || '\n' == *current) {
      if ('\n' == *current) {
        breakAt = current++;
      }

      if (breakAt > text) {
        AppendLine(lines, text, breakAt);
        text = breakAt;
      } else {
        AppendLine(lines, text, current);
        text = current;
      }
      limit = text + width;
    }
  }

  if (text < current) {
    AppendLine(lines, text, current);
  }

  if (g_inlineCharset && marker && *marker != '\0' && marker < end) {
    for (std::size_t index = 1; index < lines.size(); ++index) {
      lines[index].insert(lines[index].begin(), marker, marker + 3);
    }
  }
}

// OFFSET: 0x009B4730
// FUNCTION: fn_13833
void WrapRichText(
  const char* text, std::vector<std::string>& lines, int width, bool carriageReturns
) {
  const char* begin = text;
  const char* current = text;
  const char* end = text + std::strlen(text);
  const char* limit = text + width;
  const char* breakAt = text;
  const char* marker = text + TextContext::Marker(text, static_cast<unsigned>(end - text));

  while (current < end) {
    if (carriageReturns && *current == '\r') {
      AppendLine(lines, begin, current++);

      while (current < end && *current == '\n') {
        ++current;
      }

      begin = current;
      limit = current + width;
      continue;
    }

    int length;
    int id;

    if (HexColorToken(current, end)) {
      current += 7;
      limit += 7;
      breakAt = current;
    } else if (ParseItemIdTag(current, end, length, id)) {
      AppendLine(lines, begin, current);
      current += length;
      limit += length;
      begin = current;

      if (id != 0) {
        ITEM_INFO item;
        item.SetItemId(id);

        char name[260];
        int capacity = sizeof(name);
        item.GetIdDisplayName(name, capacity, 0);
        const std::string line(name);
        lines.push_back(line);
      }
    } else {
      current = g_serverLanguage->NextChar(current, static_cast<int>(end - current));
    }

    while (*current == ' ') {
      ++current;
      breakAt = current;
    }

    while (*current == ']') {
      ++current;
      breakAt = current;
    }

    while (*current == '[') {
      const char* bracket =
        reinterpret_cast<const char*>(_mbsstr(reinterpret_cast<const unsigned char*>(current), reinterpret_cast<const unsigned char*>("]")));
      const int extent = bracket - current + 1;

      if (current + extent >= limit) {
        if (extent >= width) {
          break;
        }

        limit -= extent;
        --current;
      } else {
        ++current;
      }
    }

    if (current >= limit || *current == '\n') {
      const bool newline = *current == '\n';
      const char* split = newline ? ++current : breakAt;
      breakAt = split;

      if (split > begin) {
        {
          const std::string line(begin, split);
          lines.push_back(line);
        }

        begin = split;
      } else {
        {
          const std::string line(begin, current);
          lines.push_back(line);
        }

        begin = current;
      }
      limit = begin + width;
    }
  }

  if (begin < current) {
    const std::string line(begin, current);
    lines.push_back(line);
  }

  if (g_inlineCharset && marker && *marker != '\0' && marker < end) {
    for (std::size_t index = 1; index < lines.size(); ++index) {
      const int skip = HexColorToken(lines[index].data(), lines[index].data() + lines[index].size()) ? 7 : 0;
      const std::string::iterator where = lines[index].begin() + skip;
      const std::size_t pos = static_cast<std::size_t>(where - lines[index].begin());
      lines[index].insert(pos, marker, 3);
    }
  }
}

// OFFSET: 0x009B5140
// FUNCTION: fn_13837
int ParseItemIdTag(const char* text, const char* end, int& length, int& itemId) {
  if (std::strncmp(text, "^nItemID^", 9) != 0) {
    return 0;
  }

  unsigned int digits = 0;
  while (text + digits < end && g_colorHexDigit[static_cast<signed char>(text[9 + digits])] != 0) {
    ++digits;
  }

  if (digits == 0) {
    return 0;
  }

  char number[10];
  std::strncpy(number, text + 9, digits);
  number[digits] = '\0';
  length = digits + 9;
  itemId = std::atoi(number);
  return 1;
}
