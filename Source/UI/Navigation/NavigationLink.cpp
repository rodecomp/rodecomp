#include <atlbase.h>
#include <statreg.h>
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Navigation/NavigationLink.h"
#include "Utility/Text/TextTokens.h"

unsigned char IsValidIdentChar(char value);
#include "Client/Mode/CMode.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mbstring.h>
#include <new>
#include <regex>
#include <vector>
#include <windows.h>
#include <shellapi.h>
#include <timeapi.h>

#include "Client/Application/ApplicationWindow.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemLink.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Network/TextEncoding.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/CreateLineInfo.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/StringUtil.h"
#include "Utility/Text/TextEscapes.h"

#include "Resource/MSGSTRINGID.h"
#include <string>

namespace LineCutter {
  class UIText : public UIWindow {
  public:
    // OFFSET: 0x00836F30
    // FUNCTION: fn_46552
    explicit UIText()
        : UIWindow(0), m_style{0, 12, false, false}, m_outlined(0), m_outlineColor(0xFFFFFF), m_shadowed(0), m_shadowColor(0xFFFFFF) {
    }

    // OFFSET: 0x00837550
    // FUNCTION: fn_49393
    // OFFSET: 0x008378E0
    // FUNCTION: fn_10447
    ~UIText() override {
    }

    // OFFSET: 0x0083DA50
    // FUNCTION: fn_46527
    void SetText(std::string text, LineTextStyle style, unsigned char outlined, std::uint32_t outlineColor, unsigned char shadowed, std::uint32_t shadowColor) {
      this->m_text = text;
      this->m_style = style;
      this->m_outlined = outlined;
      this->m_outlineColor = outlineColor;
      this->m_shadowed = shadowed;
      this->m_shadowColor = shadowColor;
      if (this->m_outlined == 1) {
        const int textWidth = this->TextWidth(text.c_str(), 0, 0, style.fontHeight, style.bold, style.italic);
        this->Resize(textWidth + 2, style.fontHeight + 2);
      }

      this->Invalidate();
    }

    void Paint() override;
    void OnLBtnDown(int x, int y) override;
    void OnLBtnDblClk(int x, int y) override;
    void OnMouseMove(int x, int y) override;
    void ResetCursor(int x, int y) override;
    void OnLBtnUp(int x, int y) override;
    void OnRBtnDown(int x, int y) override;
    void OnRBtnUp(int x, int y) override;
    void OnWheel(int value) override;

    /* 007C */ LineTextStyle m_style;
    /* 0088 */ unsigned char m_outlined;
    /* 008C */ std::uint32_t m_outlineColor;
    /* 0090 */ unsigned char m_shadowed;
    /* 0094 */ std::uint32_t m_shadowColor;
    /* 0098 */ std::string m_text;
  };
}

template <int Site>
struct UIEmotionTag {};

class UIEmotion : public UIWindow {
public:
  explicit UIEmotion(const char* sprite, const char* action);

  // INLINED
  template <int Site>
  UIEmotion(UIEmotionTag<Site>, const char* sprite, const char* action) : UIWindow(0), m_animation(0), m_frame(0), m_maxLoops(0) {
    this->m_sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(sprite));
    this->m_action = static_cast<CActRes*>(ResourceMgr::Instance().Load(action));
    this->m_startTime = timeGetTime();
  }
  explicit UIEmotion();
  ~UIEmotion() override;

  void OnProcess() override;
  void Paint() override;

  /* 007C */ unsigned m_animation;
  /* 0080 */ unsigned m_frame;
  /* 0084 */ unsigned m_maxLoops;
  /* 0088 */ CSprRes* m_sprite;
  /* 008C */ CActRes* m_action;
  /* 0090 */ std::uint32_t m_startTime;
  /* 0094 */ unsigned m_loops;
};

class UIItemImage : public UIWindow {
public:
  explicit UIItemImage();
  ~UIItemImage() override;

  // INLINED
  void SetItemId(std::string itemId) {
    this->m_itemId = itemId;
    this->Invalidate();
  }

  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;

protected:
  /* 007C */ std::string m_itemId;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(LineCutter::UIText) == 0xB0);
#endif

// GLOBAL: gl_24668
CTagMgr* g_navigationLinkParser;

// OFFSET: 0x00831FE0
// FUNCTION: fn_10404
CTagMgr::CTagMgr() : m_ready(true) {
}

// OFFSET: 0x00831FF0
// FUNCTION: fn_10405
CTagMgr::~CTagMgr() {
}

// OFFSET: 0x00833960
// FUNCTION: fn_10412
bool CreateNavigationLinkParser() {
  if (g_navigationLinkParser) {
    return false;
  }

  g_navigationLinkParser = new (std::nothrow) CTagMgr;

  if (!g_navigationLinkParser) {
    return false;
  }

  if (!g_navigationLinkParser->m_ready) {
    delete g_navigationLinkParser;
    g_navigationLinkParser = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00833A00
// FUNCTION: fn_10413
void DestroyNavigationLinkParser() {
  if (g_navigationLinkParser) {
    delete g_navigationLinkParser;
    g_navigationLinkParser = nullptr;
  }
}

// OFFSET: 0x0047A850
// FUNCTION: fn_49067
// GLOBAL: gl_25500
static const std::string g_parserItemLinkTag = "<ITEML>";
// OFFSET: 0x0047A7F0
// FUNCTION: fn_49068
// GLOBAL: gl_25501
static const std::string g_parserItemLinkCloseTag = "</ITEML>";
// OFFSET: 0x0047A950
// FUNCTION: fn_49069
// GLOBAL: gl_25506
static const std::string g_parserMessageTag = "<MSG>";
// OFFSET: 0x0047A920
// FUNCTION: fn_49070
// GLOBAL: gl_25507
static const std::string g_parserMessageCloseTag = "</MSG>";
// STRING: st_13792
static const std::string g_parserMessageIdPrefix = "MSI_";
// STRING: st_13793
static const std::string g_parserLineBreakTag = "<NR>";
// OFFSET: 0x0047A970
// FUNCTION: fn_49483
// GLOBAL: gl_25541
static const std::string g_parserNamelessTag = "<NAMELESS>";
// OFFSET: 0x0047AA00
// FUNCTION: fn_49071
// GLOBAL: gl_25498
static const std::string g_parserNaviLinkTag = "<NAVIL>";
// OFFSET: 0x0047A9A0
// FUNCTION: fn_49072
// GLOBAL: gl_25499
static const std::string g_parserNaviLinkCloseTag = "</NAVIL>";

// OFFSET: 0x0047B1D0
// FUNCTION: fn_49073
// GLOBAL: gl_24818
static const std::string g_urlTag = "<URL>";
// OFFSET: 0x0047B1A0
// FUNCTION: fn_49074
// GLOBAL: gl_24819
static const std::string g_urlCloseTag = "</URL>";
// OFFSET: 0x0047B040
// FUNCTION: fn_49075
// GLOBAL: gl_24820
static const std::string g_naviTag = "<NAVI>";
// OFFSET: 0x0047B010
// FUNCTION: fn_49076
// GLOBAL: gl_24821
static const std::string g_naviCloseTag = "</NAVI>";
// OFFSET: 0x0047B110
// FUNCTION: fn_49077
// GLOBAL: gl_24822
static const std::string g_infoTag = "<INFO>";
// OFFSET: 0x0047B0E0
// FUNCTION: fn_49078
// GLOBAL: gl_24823
static const std::string g_infoCloseTag = "</INFO>";
// OFFSET: 0x0047AE90
// FUNCTION: fn_49079
// GLOBAL: gl_24824
static const std::string g_itemTag = "<ITEM>";
// OFFSET: 0x0047AE60
// FUNCTION: fn_49080
// GLOBAL: gl_24825
static const std::string g_itemCloseTag = "</ITEM>";
// OFFSET: 0x0047AE00
// FUNCTION: fn_49081
// GLOBAL: gl_24826
static const std::string g_itemLinkTag = "<ITEML>";
// OFFSET: 0x0047ADA0
// FUNCTION: fn_49082
// GLOBAL: gl_24827
static const std::string g_itemLinkCloseTag = "</ITEML>";
// OFFSET: 0x0047AF00
// FUNCTION: fn_49083
// GLOBAL: gl_24828
static const std::string g_messageTag = "<MSG>";
// OFFSET: 0x0047AED0
// FUNCTION: fn_49084
// GLOBAL: gl_24829
static const std::string g_messageCloseTag = "</MSG>";
// OFFSET: 0x0047AFB0
// FUNCTION: fn_49085
// GLOBAL: gl_24830
static const std::string g_naviLinkTag = "<NAVIL>";
// OFFSET: 0x0047AF50
// FUNCTION: fn_49086
// GLOBAL: gl_24831
static const std::string g_naviLinkCloseTag = "</NAVIL>";
// OFFSET: 0x0047B170
// FUNCTION: fn_49087
// GLOBAL: gl_24832
static const std::string g_tipBoxTag = "<TIPBOX>";
// OFFSET: 0x0047B140
// FUNCTION: fn_49088
// GLOBAL: gl_24833
static const std::string g_tipBoxCloseTag = "</TIPBOX>";
// OFFSET: 0x0047B0B0
// FUNCTION: fn_49089
// GLOBAL: gl_24834
static const std::string g_questTag = "<QUEST>";
// OFFSET: 0x0047B080
// FUNCTION: fn_49174
// GLOBAL: gl_24835
static const std::string g_questCloseTag = "</QUEST>";

// GLOBAL: gl_24836
std::vector<LineFontState> CCreateLineInfo::s_fontStackCache;

// INLINED
static std::size_t FindParserTag(const std::string& text, const std::string& tag) {
  return text.find(tag.data(), 0, tag.size());
}

// OFFSET: 0x00832500
// FUNCTION: fn_10407
bool CTagMgr::HasLink(std::string text) {
  return FindParserTag(text, g_parserNaviLinkTag) != std::string::npos ||
         FindParserTag(text, g_parserNaviLinkCloseTag) != std::string::npos ||
         FindParserTag(text, g_parserItemLinkTag) != std::string::npos ||
         FindParserTag(text, g_parserItemLinkCloseTag) != std::string::npos;
}

// OFFSET: 0x00832640
// FUNCTION: fn_10408
std::string CTagMgr::ExpandMessages(const std::string text) {
  std::string expanded;

  for (;;) {
    std::string work;
    if (expanded.empty()) {
      work = text;
    } else {
      work = expanded;
    }

    const std::size_t begin = FindParserTag(work, g_parserMessageTag);
    const bool found = begin != std::string::npos;
    if (!found) {
      break;
    } else {
      work = work.substr(begin + std::strlen(g_parserMessageTag.c_str()));
      const std::size_t end = FindParserTag(work, g_parserMessageCloseTag);
      if (end != std::string::npos) {
        work = work.substr(0, end);
        int messageId;
        if (FindParserTag(work, g_parserMessageIdPrefix) != std::string::npos) {
          messageId = FindMessageId(work.c_str());
        } else {
          messageId = std::atoi(work.c_str());
        }

        const std::string message = this->FormatMessageArguments(work, messageId);
        work.clear();
        if (expanded.empty()) {
          work = text;
        } else {
          work = expanded;
        }
        const std::string head = work.substr(0, begin);
        const std::size_t close = FindParserTag(work, g_parserMessageCloseTag);
        const std::string tail = work.substr(close + std::strlen(g_parserMessageCloseTag.c_str()));
        expanded.clear();
        expanded += head;
        expanded += message;
        expanded += tail;

        if (FindParserTag(expanded, g_parserMessageTag) == std::string::npos) {
          return expanded;
        }
      } else {
        break;
      }
    }
  }

  return text;
}

// OFFSET: 0x00833160
// FUNCTION: fn_10409
int CTagMgr::DecodeNavigationNumber(std::string value) {
  const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  const int size = static_cast<int>(value.size()) + 1;
  int result = 0;
  char* buffer = new char[size];
  strcpy_s(buffer, size, value.c_str());
  const int length = size - 1;

  for (int index = 0; index < length; ++index) {
    for (int digit = 0; digit < 62; ++digit) {
      if (digits[digit] == buffer[index]) {
        int place = 1;
        for (int exponent = 1; exponent < length - index; ++exponent) {
          place *= 62;
        }
        result += digit * place;
        break;
      }
    }
  }

  if (buffer) {
    delete[] buffer;
  }

  return result;
}

// OFFSET: 0x00833270
// FUNCTION: fn_10410
std::string CTagMgr::EncodeNavigationNumber(int value) {
  const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int number = value;
  std::vector<char> characters;
  int radix = 62;

  do {
    characters.push_back(digits[number % radix]);
    number /= radix;
  } while (number >= radix);
  characters.push_back(digits[number]);

  std::string result("");
  for (std::size_t i = 0; i < characters.size(); ++i) {
    result += characters[characters.size() - 1 - i];
  }
  return result;
}

// OFFSET: 0x00835890
// FUNCTION: fn_10420
bool CTagMgr::ParseNavigationLink(std::string value, std::string& name, int& x, int& y) {
  const auto end = FindParserTag(value, g_parserNaviLinkCloseTag);

  if (end != std::string::npos) {
    const auto coordinates = end - 4;
    const std::string tail = value.substr(coordinates);
    x = GetNavigationLinkParser()->DecodeNavigationNumber(tail.substr(0, 2));
    y = GetNavigationLinkParser()->DecodeNavigationNumber(tail.substr(2, 2));
    const std::string head = value.substr(0, coordinates);
    const auto begin = FindParserTag(head, g_parserNaviLinkTag);

    if (begin != std::string::npos) {
      name = head.substr(begin + std::strlen(g_parserNaviLinkTag.c_str()));
    }

    if (name.empty()) {
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00835600
// FUNCTION: fn_10419
std::string CTagMgr::FormatNavigationLink(std::string value, bool brackets) {
  std::string name;
  int x = 0;
  int y = 0;
  this->ParseNavigationLink(value, name, x, y);
  char text[128] = {};

  if (brackets) {
    if (x > 999 && y > 999) {
      std::sprintf(text, "<%s>", name.c_str());
    } else {
      std::sprintf(text, "<%s %d,%d>", name.c_str(), x, y);
    }
  } else {
    if (x > 999 && y > 999) {
      std::sprintf(text, "%s", name.c_str());
    } else {
      std::sprintf(text, "%s %d,%d", name.c_str(), x, y);
    }
  }

  return text;
}

// OFFSET: 0x00835B00
// FUNCTION: fn_10422
std::pair<bool, std::string> CTagMgr::RemoveLineBreakTag(std::string value) {
  std::string text = value;
  const std::size_t position = FindParserTag(text, g_parserLineBreakTag);

  if (position != std::string::npos) {
    std::string head = text.substr(0, position);
    const std::string tail = text.substr(position + std::strlen(g_parserLineBreakTag.c_str()));
    head.append(tail.c_str(), tail.size());
    return std::make_pair(true, head);
  }

  return std::make_pair(false, value);
}

// OFFSET: 0x00833550
// FUNCTION: fn_10411
std::string CTagMgr::DisplayNavigationLink(std::string value) {
  std::string text = value;
  std::string output = text;
  const auto begin = FindParserTag(text, g_parserNaviLinkTag);

  if (begin != std::string::npos) {
    output.clear();
    const std::string head = text.substr(0, begin);
    text = text.substr(begin);
    const auto end = FindParserTag(text, g_parserNaviLinkCloseTag);

    if (end != std::string::npos) {
      const std::string rest = text.substr(end + std::strlen(g_parserNaviLinkCloseTag.c_str()));
      text = text.substr(0, end + std::strlen(g_parserNaviLinkCloseTag.c_str()));
      CTagMgr* parser = g_navigationLinkParser;
      const std::string link = parser->FormatNavigationLink(text, true);
      output += head;
      output += link;
      output += rest;
    }
  }

  return output;
}

// INLINED
void DisplayNavigationLink(std::string& output, std::string value) {
  output = g_navigationLinkParser->DisplayNavigationLink(value);
}

// OFFSET: 0x00833A20
// FUNCTION: fn_10414
bool CTagMgr::ExtractInnerItemLink(std::string& text, std::string& link, int& offset, const char* source) {
  int closePos = FindParserTag(text, g_parserItemLinkCloseTag);

  if (closePos == -1) {
    return false;
  }

  do {
    text = text.substr(0, closePos);
    std::size_t openPos = FindParserTag(text, g_parserItemLinkTag);

    if (closePos != std::string::npos && openPos == std::string::npos) {
      offset += g_parserItemLinkCloseTag.size();
      text = source;
      text = text.substr(offset);
      return true;
    }

    closePos = FindParserTag(text, g_parserItemLinkCloseTag);

    while (openPos != std::string::npos) {
      offset += openPos;
      text = text.substr(openPos + g_parserItemLinkTag.size());
      openPos = FindParserTag(text, g_parserItemLinkTag);
      closePos = FindParserTag(text, g_parserItemLinkCloseTag);

      if (openPos == std::string::npos) {
        link = text;
        text = source;
        text = text.substr(link.size() + offset + g_parserItemLinkTag.size() + g_parserItemLinkCloseTag.size());
      } else {
        offset += g_parserItemLinkTag.size();
      }
    }
  } while (closePos != -1);

  return true;
}

// OFFSET: 0x00834980
// FUNCTION: fn_10417
const std::string CTagMgr::ExtractNavigationLink(std::string value) {
  std::string output = value;
  const auto begin = FindParserTag(value, g_parserNaviLinkTag);

  if (begin != std::string::npos) {
    output.clear();
    output = value.substr(begin);
    const auto end = FindParserTag(output, g_parserNaviLinkCloseTag);

    if (end != std::string::npos) {
      output = output.substr(0, end + std::strlen(g_parserNaviLinkCloseTag.c_str()));
    }
  }

  return output;
}

// OFFSET: 0x00834160
// FUNCTION: fn_10415
void CTagMgr::SplitMessageArguments(const char* text, std::vector<std::string>& arguments) {
  std::string remaining = text;
  std::size_t separator = remaining.find(',');

  while (separator != std::string::npos) {
    std::string argument("");
    argument = remaining.substr(0, separator);
    arguments.push_back(argument);
    remaining = remaining.substr(separator + 1);
    separator = remaining.find(',');
  }

  if (!remaining.empty()) {
    arguments.push_back(remaining);
  }
}

// INLINED
static void StripMessageString(std::vector<std::string>& arguments, std::size_t index) {
  arguments[index] = arguments[index].substr(7);
  arguments[index] = arguments[index].substr(0, arguments[index].size() - 1);
}

// OFFSET: 0x00834C30
// FUNCTION: fn_10418
std::string CTagMgr::FormatMessageArguments(std::string value, int messageId) {
  const std::string text = value;
  std::string result = LookupMessage(messageId);
  const std::size_t separator = text.find(',');

  if (separator != std::string::npos) {
    const std::string tail = text.substr(separator + 1);
    std::vector<std::string> arguments;
    arguments.reserve(8);
    this->SplitMessageArguments(tail.c_str(), arguments);

    for (std::size_t index = 0; index < arguments.size(); ++index) {
      const std::size_t percent = result.find('%');
      if (percent != std::string::npos) {
        int length = 1;
        char conversion[8] = {};
        std::size_t position = percent + 1;

        for (;;) {
          strcpy_s(conversion, sizeof(conversion), result.substr(position, 1).c_str());
          if (conversion[0] >= 'A') {
            break;
          }
          ++length;
          ++position;
        }

        const std::size_t end = percent + length + 1;
        const std::string format = result.substr(0, end);
        const std::string remainder = result.substr(end);
        char buffer[164] = {};

        const unsigned char* conversionBytes = reinterpret_cast<const unsigned char*>(conversion);
        if (_mbsstr(conversionBytes, reinterpret_cast<const unsigned char*>("s"))) {
          if (arguments[index].find("MsgStr(") != std::string::npos) {
            StripMessageString(arguments, index);
            const std::string nested = LookupMessage(std::atoi(arguments[index].c_str()));
            std::sprintf(buffer, format.c_str(), nested.c_str());
          } else {
            std::sprintf(buffer, format.c_str(), arguments[index].c_str());
          }
        } else if (_mbsstr(conversionBytes, reinterpret_cast<const unsigned char*>("d"))) {
          std::sprintf(buffer, format.c_str(), std::atoi(arguments[index].c_str()));
        } else if (_mbsstr(conversionBytes, reinterpret_cast<const unsigned char*>("f"))) {
          std::sprintf(buffer, format.c_str(), std::atof(arguments[index].c_str()));
        }

        result = buffer + remainder;
      }
    }
  }

  return result;
}

// OFFSET: 0x0083B250
// FUNCTION: fn_10473
void LineCutter::UIText::OnLBtnDown(int x, int y) {
  if (this->parent) {
    this->parent->OnLBtnDown(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x0083B220
// FUNCTION: fn_10472
void LineCutter::UIText::OnLBtnDblClk(int x, int y) {
  if (this->parent) {
    this->parent->OnLBtnDblClk(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x0083B400
// FUNCTION: fn_10476
void LineCutter::UIText::OnMouseMove(int x, int y) {
  if (this->parent) {
    this->parent->OnMouseMove(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x0083B430
// FUNCTION: fn_10477
void LineCutter::UIText::ResetCursor(int x, int y) {
  if (this->parent) {
    this->parent->ResetCursor(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x0083B280
// FUNCTION: fn_10474
void LineCutter::UIText::OnLBtnUp(int x, int y) {
  if (this->parent) {
    this->parent->OnLBtnUp(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x0083B630
// FUNCTION: fn_10480
void LineCutter::UIText::OnRBtnDown(int x, int y) {
  if (this->parent) {
    this->parent->OnRBtnDown(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x0083B660
// FUNCTION: fn_10481
void LineCutter::UIText::OnRBtnUp(int x, int y) {
  if (this->parent) {
    this->parent->OnRBtnUp(x + this->geometry.x, y + this->geometry.y);
  }
}

// OFFSET: 0x0083B690
// FUNCTION: fn_10482
void LineCutter::UIText::OnWheel(int value) {
  if (this->parent) {
    this->parent->OnWheel(value);
  }
}

// OFFSET: 0x0083B150
// FUNCTION: fn_10471
void LineCutter::UIText::Paint() {
  this->ClearSurface(0xFFFF00FF);

  if (this->m_shadowed) {
    this->DrawTextAt(1, 1, this->m_text.c_str(), this->m_text.size(), 0, this->m_style.fontHeight, this->m_shadowColor, this->m_style.bold,
      this->m_style.italic
    );
  }

  if (this->m_outlined == 1) {
    this->DrawOutlinedText(
      1, 1, this->m_text.c_str(), this->m_text.size(), this->m_style.color, this->m_outlineColor, 0, this->m_style.fontHeight, this->m_style.bold,
      this->m_style.italic
    );
  } else {
    this->DrawTextAt(0, 0, this->m_text.c_str(), this->m_text.size(), 0, this->m_style.fontHeight, this->m_style.color, this->m_style.bold, this->m_style.italic
    );
  }
}

// OFFSET: 0x0083B460
// FUNCTION: fn_10478
void UIEmotion::OnProcess() {
  if (!this->m_action || 0.0f == this->m_action->Speed(this->m_animation)) {
    return;
  }

  const unsigned frames = static_cast<unsigned>(static_cast<float>(timeGetTime() - this->m_startTime) / (this->m_action->Speed(this->m_animation) * 24.0f));

  if (this->m_maxLoops != 0) {
    if (this->m_loops > this->m_maxLoops) {
      return;
    }

    if (frames >= this->m_action->FrameCount(this->m_animation) * this->m_loops) {
      this->m_loops = this->m_loops + 1;
    }
  }

  this->m_frame = frames % this->m_action->FrameCount(this->m_animation);
  this->Invalidate();
}

// OFFSET: 0x0083B0A0
// FUNCTION: fn_10470
void UIItemImage::Paint() {
  if (!this->geometry.surface || this->m_itemId.empty()) {
    return;
  }

  this->ClearSurface(0xFFFF00FF);
  char path[128] = {};
  g_session.IconPath(this->m_itemId.c_str(), path, 1);
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));

  if (bitmap) {
    this->DrawBitmap(0, 0, bitmap, true);
  }
}

// OFFSET: 0x00836970
// FUNCTION: fn_10433
CCreateLineInfo::CCreateLineInfo(
  UIWindow* parent, const char* text, int width, int lineSpacing, LineTextStyle style, bool outlineEnabled,
  int outlineColorValue, bool shadow, int shadowColorValue, unsigned char align
)
    : m_align(align), m_newSegment(true), m_height(0) {
  if (!parent) {
    return;
  }

  this->m_parent = parent;
  if (text) {
    this->m_text = text;
    this->m_width = width;
    this->m_lineSpacing = lineSpacing;
    this->m_defaultColor = style.color;
    this->m_color = style.color;
    this->m_defaultFontHeight = style.fontHeight;
    this->m_fontHeight = style.fontHeight;
    this->m_bold = style.bold != 0;
    this->m_italic = style.italic != 0;
    this->shadow = shadow;
    this->shadowColor = shadowColorValue;
    this->outline = outlineEnabled;
    this->outlineColor = outlineColorValue;

    if (!s_fontStackCache.empty()) {
      s_fontStackCache.swap(this->m_fontStack);
    }

    this->Rebuild(0);
  }
}

// OFFSET: 0x00837390
// FUNCTION: fn_10441
CCreateLineInfo::~CCreateLineInfo() {
  if (!this->m_fontStack.empty()) {
    this->m_fontStack.swap(s_fontStackCache);
  }
}

// OFFSET: 0x00837960
// FUNCTION: fn_51521
std::pair<bool, std::uint32_t> ParseHexColor(const char* text) {
  if (text) {
    char* end = nullptr;
    const unsigned long value = std::strtol(text, &end, 16);
    if (end > text && end - text == 6) {
      const unsigned char red = static_cast<unsigned char>(value >> 16);
      const unsigned char green = static_cast<unsigned char>(value >> 8);
      const unsigned char blue = static_cast<unsigned char>(value);
      const std::uint32_t color = RGB(red, green, blue);
      return std::make_pair(true, color);
    }
  }

  return std::make_pair(false, 0u);
}

// OFFSET: 0x008379D0
// FUNCTION: fn_10448
bool CCreateLineInfo::CompareTag(std::string text, std::string keyword, bool exactMatch, bool caseSensitive) {
  if (text.empty() || keyword.empty()) {
    return false;
  }

  if (!caseSensitive) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    std::transform(keyword.begin(), keyword.end(), keyword.begin(), [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
  }

  if (exactMatch == true) {
    return text.compare(keyword) == 0;
  }

  return text.compare(0, keyword.size(), keyword) == 0;
}

// OFFSET: 0x00837B40
// FUNCTION: fn_10449
void CCreateLineInfo::AppendText(const std::string& text) {
  if (this->m_segments.empty()) {
    this->AddSegment(LINE_SEGMENT_TEXT);
  }
  this->m_segments.rbegin()->text += text;
}

// OFFSET: 0x00837B80
// FUNCTION: fn_10450
void CCreateLineInfo::AddWindow(UIWindow* window) {
  if (this->m_lines.empty()) {
    this->NewLine();
  }
  this->m_lines.rbegin()->windows.push_back(window);
}

// OFFSET: 0x00837BC0
// FUNCTION: fn_10451
int CCreateLineInfo::LayoutEmotion(int x, const std::string& text) {
  std::smatch match;
  int group = 0;
  int id = -1;

  if (std::regex_search(text, match, std::regex("^\\^e\\[(\\d{1,3})\\](\\[\\d\\])*"))) {
    const std::string number = match[1];
    id = std::stoi(number);
  } else if (std::regex_search(text, match, std::regex("^\\^e\\[(\\d{1,3}\\s*,\\s*\\d{1,3})\\](\\[\\d\\])*"))) {
    const std::string numbers = match[1];
    const std::vector<std::string> parts = Split(numbers, ",");
    if (parts.size() == 2) {
      group = std::stoi(parts[0]);
      id = std::stoi(parts[1]);
    }
  } else {
    return x;
  }

  if (id >= 0) {
    int loops = 0;
    if (match[2].matched == true) {
      const std::string tail = match[2];
      std::smatch loopMatch;
      if (std::regex_search(tail, loopMatch, std::regex("^\\[(\\d)\\]")) == true) {
        loops = std::atoi(static_cast<std::string>(loopMatch[1]).c_str());
      }
    }

    CashEmotionData* data = g_cashEmotionMgr->GetEmotionData(group, id);
    if (data) {
      const char* sprite = g_cashEmotionMgr->GetSprFileName(data->actId);
      if (sprite) {
        const char* action = g_cashEmotionMgr->GetPackName(data->sprId);
        if (action) {
          UIEmotion* emotion = new UIEmotion(UIEmotionTag<0>{}, sprite, action);
          emotion->SetSize(50, 50);
          emotion->m_animation = data->actionIndex;
          emotion->Invalidate();
          emotion->m_maxLoops = loops;
          unsigned& currentLoops = emotion->m_loops;
          currentLoops = 1;
          int position = x;
          if (emotion->geometry.width + position > this->m_width) {
            this->NewLine();
            this->AddWindow(emotion);
            position = emotion->geometry.width;
          } else {
            this->AddWindow(emotion);
            position += emotion->geometry.width;
          }
          x = position;
        }
      }
    }
  }

  return x;
}

// OFFSET: 0x00838130
// FUNCTION: fn_10452
int CCreateLineInfo::LayoutLink(int x, std::string text, int type, LineTextStyle style) {
  int position = x;
  const std::tuple<bool, std::string, std::string> info = SplitLinkInfo(text, type);
  if (!std::get<0>(info)) {
    return position;
  }

  std::string display = std::get<1>(info);
  if (this->m_parent) {
    display = this->m_parent->RemoveTextColors(display.c_str());
  }

  const std::string linkData = std::get<2>(info);
  const std::vector<std::string> parts = SplitString(linkData.c_str(), ",");
  const int width = MeasureText(this->m_parent, display, style).cx;
  if (width > this->m_width) {
    const std::vector<std::string> lines = SplitLines(this->m_parent, display, style, this->m_width);
    for (auto line = lines.begin(); line != lines.end(); ++line) {
      this->NewLine();
      position = 0;
      UITextButton* button = this->CreateLinkWindow(*line, parts, type, style);
      if (button) {
        this->AddWindow(button);
        position = button->geometry.width;
      }
    }
  } else {
    if (position + width > this->m_width) {
      this->NewLine();
      position = 0;
    }

    UITextButton* button = this->CreateLinkWindow(display, parts, type, style);
    if (button) {
      this->AddWindow(button);
      position += button->geometry.width;
    }
  }

  return position;
}

// OFFSET: 0x0083A920
// FUNCTION: fn_46580
UIWindow* CCreateLineInfo::CreateItemImageWindow(std::string itemId) {
  UIItemImage* image = new (std::nothrow) UIItemImage();
  if (!image) {
    return nullptr;
  }

  image->SetSize(25, 25);
  image->SetItemId(itemId);
  return image;
}

// OFFSET: 0x00838780
// FUNCTION: fn_10453
int CCreateLineInfo::LayoutItemImage(int x, const std::string& text) {
  std::smatch match;

  if (!std::regex_search(text, match, std::regex("^\\^i\\[(\\d{1,7})\\]*"))) {
    return x;
  }

  UIWindow* image = this->CreateItemImageWindow(match[1]);
  if (!image) {
    return x;
  }

  if (image->geometry.width + x > this->m_width) {
    this->NewLine();
    this->AddWindow(image);
    return image->geometry.width;
  }

  this->AddWindow(image);
  return image->geometry.width + x;
}

// OFFSET: 0x008389A0
// FUNCTION: fn_10454
int CCreateLineInfo::LayoutText(int x, std::string text, LineTextStyle style) {
  int position = x;
  const LineTextStyle measureStyle = style;
  const int width = MeasureText(this->m_parent, text, measureStyle).cx;
  if (width > this->m_width) {
    const std::string first = FitText(this->m_parent, text, measureStyle, this->m_width - position);
    UIWindow* last = this->CreateTextWindow(first, measureStyle);
    if (last) {
      this->AddWindow(last);
    }

    const std::string rest = text.substr(first.size(), text.size() - first.size());
    const std::vector<std::string> lines = SplitLines(this->m_parent, rest, measureStyle, this->m_width);
    for (auto line = lines.begin(); line != lines.end(); ++line) {
      this->NewLine();
      position = 0;
      last = this->CreateTextWindow(*line, measureStyle);
      if (last) {
        this->AddWindow(last);
      }
    }

    if (last) {
      position += last->geometry.width;
    }
  } else {
    if (position + width > this->m_width) {
      this->NewLine();
      position = 0;
    }

    UIWindow* window = this->CreateTextWindow(text, style);
    if (window) {
      this->AddWindow(window);
      position += window->geometry.width;
    }
  }

  return position;
}

// OFFSET: 0x00838D40
// FUNCTION: fn_10455
void CCreateLineInfo::BuildWindows() {
  int x = 0;

  for (auto segment = this->m_segments.begin(); segment != this->m_segments.end(); ++segment) {
    const std::string text = segment->text;
    if (segment->type != LINE_SEGMENT_TEXT) {
      switch (segment->type) {
      case LINE_SEGMENT_URL:
      case LINE_SEGMENT_NAVI:
      case LINE_SEGMENT_ITEM:
      case LINE_SEGMENT_TIPBOX:
      case LINE_SEGMENT_QUEST:
        x = this->LayoutLink(x, text, segment->type, segment->style);
        break;
      case LINE_SEGMENT_MESSAGE: {
        const std::string expanded = GetNavigationLinkParser()->ExpandMessages(text);
        x = this->LayoutText(x, expanded, segment->style);
        break;
      }
      case LINE_SEGMENT_EMOTION:
        x = this->LayoutEmotion(x, text);
        break;
      case LINE_SEGMENT_ITEM_IMAGE:
        x = this->LayoutItemImage(x, text);
        break;
      }
    } else {
      if (text.compare("\n") == 0) {
        this->NewLine();
        x = 0;
      } else {
        x = this->LayoutText(x, text, segment->style);
      }
    }
  }
}

// OFFSET: 0x008392C0
// FUNCTION: fn_10456
void CCreateLineInfo::Rebuild(int) {
  DecodeTextEscapes(this->m_text);
  this->ParseText();
  this->BuildWindows();
  this->ArrangeLines();
}

// OFFSET: 0x00839310
// FUNCTION: fn_10457
std::size_t CCreateLineInfo::FindTag(std::string text, std::string keyword, bool caseSensitive) {
  if (text.empty() || keyword.empty()) {
    return std::string::npos;
  }

  if (!caseSensitive) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    std::transform(keyword.begin(), keyword.end(), keyword.begin(), [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
  }

  return text.find(keyword, 0);
}

// OFFSET: 0x00839420
// FUNCTION: fn_10458
std::vector<std::string> CCreateLineInfo::SplitLines(UIWindow* window, std::string text, const LineTextStyle& style, int width) {
  std::vector<std::string> lines;
  int position = 0;
  const int length = static_cast<int>(text.size());

  while (position < length) {
    const std::string rest = text.substr(position, length - position);
    if (MeasureText(window, rest, style).cx + 1 > width) {
      const std::string line = FitText(window, rest, style, width);
      lines.push_back(line);
      position += static_cast<int>(line.size());
    } else {
      lines.push_back(text.substr(position, length - position));
      break;
    }
  }

  return lines;
}

// OFFSET: 0x00839860
// FUNCTION: fn_10459
std::string CCreateLineInfo::FitText(UIWindow* window, const std::string text, const LineTextStyle& style, int width) {
  int total = 0;
  int position = 0;
  const int length = static_cast<int>(text.size());

  while (position < length) {
    const std::string rest = text.substr(position, text.size() - position);
    const std::string character = NextCharacter(rest);
    if (character.empty()) {
      continue;
    }

    total += MeasureText(window, character, style).cx;
    if (total > width) {
      return text.substr(0, position);
    }
    position += static_cast<int>(character.size());
  }

  return text;
}

// OFFSET: 0x00839D60
// FUNCTION: fn_10460
std::pair<std::string, std::string> CCreateLineInfo::GetLinkTags(int type) {
  switch (type) {
  case LINE_SEGMENT_URL:
    return std::make_pair(g_urlTag, g_urlCloseTag);
  case LINE_SEGMENT_ITEM:
    return std::make_pair(g_itemTag, g_itemCloseTag);
  case LINE_SEGMENT_ITEM_LINK:
    return std::make_pair(g_itemLinkTag, g_itemLinkCloseTag);
  case LINE_SEGMENT_NAVI:
    return std::make_pair(g_naviTag, g_naviCloseTag);
  case LINE_SEGMENT_NAVI_LINK:
    return std::make_pair(g_naviLinkTag, g_naviLinkCloseTag);
  case LINE_SEGMENT_MESSAGE:
    return std::make_pair(g_messageTag, g_messageCloseTag);
  case LINE_SEGMENT_QUEST:
    return std::make_pair(g_questTag, g_questCloseTag);
  case LINE_SEGMENT_TIPBOX:
    return std::make_pair(g_tipBoxTag, g_tipBoxCloseTag);
  default:
    return std::make_pair("", "");
  }
}

// OFFSET: 0x00839FA0
// FUNCTION: fn_10461
tagSIZE CCreateLineInfo::MeasureText(UIWindow* window, std::string text, const LineTextStyle& style) {
  tagSIZE size = {};
  if (!window) {
    return size;
  }

  return window->TextSize(text.c_str(), text.size(), 0, style.fontHeight, style.bold, style.italic);
}

// OFFSET: 0x0083A180
// FUNCTION: fn_10462
void CCreateLineInfo::ApplyFont(std::string tag) {
  bool changed = false;

  std::size_t position = FindTag(tag, "SIZE", false);
  if (position != std::string::npos) {
    const std::string value = tag.substr(position, tag.size() - position);
    int size = 0;
    std::sscanf(value.c_str(), "%*[^=]=%d", &size);
    this->m_fontHeight = size != 0 ? size : this->m_fontHeight;
    changed = true;
  }

  position = FindTag(tag, "COLOR", false);
  if (position != std::string::npos) {
    const std::string value = tag.substr(position, tag.size() - position);
    char digits[7] = {};
    std::sscanf(value.c_str(), "%*[^=]=%6s", digits);
    const std::pair<bool, std::uint32_t> color = ParseHexColor(digits);
    if (color.first) {
      changed = true;
      this->m_color = color.second;
    }
  }

  if (changed == true) {
    this->m_fontStack.push_back(LineFontState{this->m_fontHeight, this->m_color});
    this->m_newSegment = true;
  }
}

// OFFSET: 0x0083A820
// FUNCTION: fn_10464
int CCreateLineInfo::AddLink(int index, int type) {
  const std::pair<std::string, std::string> tags = GetLinkTags(type);
  const std::size_t end = this->m_text.find(tags.second, index);

  if (end != std::string::npos) {
    const std::string link = this->m_text.substr(index, end + tags.second.size() - index);
    this->AddSegment(type);
    this->AppendText(link);
    this->m_newSegment = true;
    index = static_cast<int>(end + tags.second.size());
  }

  return index;
}

// OFFSET: 0x00839D30
// FUNCTION: fn_48993
std::pair<std::uint32_t, std::uint32_t> LinkColors(int type) {
  switch (type) {
  case LINE_SEGMENT_URL:
    return std::make_pair(0xE6A300u, 0xEFB700u);
  default:
    return std::make_pair(0xF4934Au, 0xFF7864u);
  }
}

// OFFSET: 0x0083A490
// FUNCTION: fn_51522
UIWindow* CCreateLineInfo::CreateEmotionWindow(int group, int id, int loops) {
  CashEmotionData* data = g_cashEmotionMgr->GetEmotionData(group, id);
  if (!data) {
    return nullptr;
  }

  const char* sprite = g_cashEmotionMgr->GetSprFileName(data->actId);
  if (!sprite) {
    return nullptr;
  }

  const char* action = g_cashEmotionMgr->GetPackName(data->sprId);
  if (!action) {
    return nullptr;
  }

  UIEmotion* emotion = new UIEmotion(UIEmotionTag<1>{}, sprite, action);
  emotion->SetSize(50, 50);
  emotion->m_animation = data->actionIndex;
  emotion->Invalidate();
  emotion->m_maxLoops = loops;
  emotion->m_loops = 1;
  return emotion;
}

// OFFSET: 0x0083A5F0
// FUNCTION: fn_10463
UITextButton* CCreateLineInfo::CreateLinkWindow(const std::string& text, const std::vector<std::string>& parts, int type, LineTextStyle style) {
  if (text.empty() || parts.empty()) {
    return nullptr;
  }

  const int width = MeasureText(this->m_parent, text, style).cx;
  const std::pair<std::uint32_t, std::uint32_t> colors = LinkColors(type);

  UITextButton* button = new UITextButton();
  button->Configure(text.c_str(), colors.first, 0, 12, 0, 1);
  button->m_hoverColor = colors.second;
  button->SetId(type);
  button->ResizeToTextClipped(width + 1, button->geometry.height);

  for (auto it = parts.begin(); it != parts.end(); ++it) {
    button->AddLine(*it);
  }

  return button;
}

// OFFSET: 0x0083ACF0
// FUNCTION: fn_10467
UIWindow* CCreateLineInfo::CreateTextWindow(std::string text, const LineTextStyle& style) {
  if (text.empty()) {
    return nullptr;
  }

  const tagSIZE size = MeasureText(this->m_parent, text, style);
  LineCutter::UIText* window = new LineCutter::UIText();
  window->SetSize(size.cx, size.cy);
  window->SetText(text, style, this->outline, this->outlineColor, this->shadow, this->shadowColor);
  return window;
}

// OFFSET: 0x0083AA40
// FUNCTION: fn_10465
void CCreateLineInfo::NewLine() {
  LineWindows line;
  this->m_lines.push_back(line);
}

// OFFSET: 0x0083AB90
// FUNCTION: fn_10466
void CCreateLineInfo::AddSegment(int type) {
  LineTextSegment segment("", LineTextStyle{this->m_color, this->m_fontHeight, this->m_bold > 0, this->m_italic > 0});
  segment.type = type;
  this->m_segments.push_back(segment);
  this->m_newSegment = false;
}

// OFFSET: 0x0083AF20
// FUNCTION: fn_10468
void CCreateLineInfo::ParseText() {
  const int length = static_cast<int>(this->m_text.size());
  int index = 0;

  while (index < length) {
    const int next = this->ParseTag(index);
    index = index == next ? this->ParseChar(index) : next;
  }
}

// OFFSET: 0x0083B6B0
// FUNCTION: fn_10483
void ShowTextButtonItem(UITextButton* button) {
  if (!button || button->m_lines.size() == 0) {
    return;
  }

  const std::string itemId = button->GetLine(0);
  const int index = std::atoi(button->GetLine(1).c_str());
  ITEM_INFO item;
  item.identified = 1;
  item.itemType = static_cast<std::uint32_t>(index);
  item.itemId = itemId;
  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
  if (window) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x0083BB50
// FUNCTION: fn_10486
void ShowTextButtonTip(UITextButton* button) {
  if (!button || button->m_lines.size() == 0) {
    return;
  }

  const int tip = std::atoi(button->GetLine(0).c_str());
  UITipboxWnd* window = static_cast<UITipboxWnd*>(g_windowMgr.EnsureWindow(WID_TIPBOXWND));
  if (window) {
    window->ShowTip(tip);
  }
}

// OFFSET: 0x0083BBC0
// FUNCTION: fn_10487
void OpenTextButtonLink(UITextButton* button) {
  if (!button || button->m_lines.size() == 0) {
    return;
  }

  const std::string line = button->GetLine(0);
  if (!line.empty()) {
    ShellExecuteA(hWnd, "open", line.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
  }
}

// OFFSET: 0x0083BD80
// FUNCTION: fn_10488
int CCreateLineInfo::ParseEmotion(int index) {
  const std::string text = this->m_text.substr(index, this->m_text.size() - index);
  std::smatch match;

  if (!std::regex_search(text, match, std::regex("^\\^e\\[\\d{1,3}\\](\\[\\d\\])*"))) {
    if (!std::regex_search(text, match, std::regex("^\\^e\\[\\d{1,3}\\s*,\\s*\\d{1,3}\\](\\[\\d\\])*"))) {
      return index;
    }
  }

  if (match.size() < 2) {
    return index;
  }

  this->AddSegment(LINE_SEGMENT_EMOTION);
  {
    const std::string matched = match[0];
    this->AppendText(matched);
  }
  this->m_newSegment = true;
  return index + match[0].length();
}

// OFFSET: 0x0083A100
// FUNCTION: fn_46488
inline void CCreateLineInfo::CloseFont(std::string tag) {
  if (!this->m_fontStack.empty()) {
    this->m_fontStack.pop_back();
    if (this->m_fontStack.empty()) {
      this->m_fontHeight = this->m_defaultFontHeight;
      this->m_color = this->m_defaultColor;
    } else {
      this->m_fontHeight = this->m_fontStack.back().fontHeight;
      this->m_color = this->m_fontStack.back().color;
    }
    this->m_newSegment = true;
  }
}

// OFFSET: 0x0083A0A0
// FUNCTION: fn_46487
inline void CCreateLineInfo::OpenBold(std::string tag) {
  if (this->m_bold == 0) {
    this->m_newSegment = true;
  }
  ++this->m_bold;
}

// OFFSET: 0x0083A040
// FUNCTION: fn_46486
inline void CCreateLineInfo::CloseBold(std::string tag) {
  if (--this->m_bold == 0) {
    this->m_newSegment = true;
  }
}

// OFFSET: 0x0083A430
// FUNCTION: fn_46490
inline void CCreateLineInfo::OpenItalic(std::string tag) {
  if (this->m_italic == 0) {
    this->m_newSegment = true;
  }
  ++this->m_italic;
}

// OFFSET: 0x0083A3D0
// FUNCTION: fn_46489
inline void CCreateLineInfo::CloseItalic(std::string tag) {
  if (--this->m_italic == 0) {
    this->m_newSegment = true;
  }
}

// OFFSET: 0x0083BFF0
// FUNCTION: fn_10489
int CCreateLineInfo::ParseMarkup(int index) {
  if (this->m_text.at(index) != '<') {
    return index;
  }

  const std::size_t end = this->m_text.find('>', index);
  if (end == std::string::npos) {
    return index;
  }

  const std::string tag = this->m_text.substr(index + 1, end - index - 1);
  if (CompareTag(tag, "FONT", false, false) == true) {
    this->ApplyFont(tag);
  } else if (CompareTag(tag, "/FONT", true, false) == true) {
    this->CloseFont(tag);
  } else if (CompareTag(tag, "B", true, false) == true) {
    this->OpenBold(tag);
  } else if (CompareTag(tag, "/B", true, false) == true) {
    this->CloseBold(tag);
  } else if (CompareTag(tag, "I", true, false) == true) {
    this->OpenItalic(tag);
  } else if (CompareTag(tag, "/I", true, false) == true) {
    this->CloseItalic(tag);
  } else {
    return index;
  }

  return static_cast<int>(end + 1);
}

// OFFSET: 0x0083C3D0
// FUNCTION: fn_10490
int CCreateLineInfo::ParseLink(int index) {
  const std::string text = this->m_text.substr(index, this->m_text.size() - index);
  int type;

  if (CompareTag(text, g_urlTag, false, true) == true) {
    type = LINE_SEGMENT_URL;
  } else if (CompareTag(text, g_itemTag, false, true) == true) {
    type = LINE_SEGMENT_ITEM;
  } else if (CompareTag(text, g_itemLinkTag, false, true) == true) {
    type = LINE_SEGMENT_ITEM_LINK;
  } else if (CompareTag(text, g_naviTag, false, true) == true) {
    type = LINE_SEGMENT_NAVI;
  } else if (CompareTag(text, g_naviLinkTag, false, true) == true) {
    type = LINE_SEGMENT_NAVI_LINK;
  } else if (CompareTag(text, g_messageTag, false, true) == true) {
    type = LINE_SEGMENT_MESSAGE;
  } else if (CompareTag(text, g_questTag, false, true) == true) {
    type = LINE_SEGMENT_QUEST;
  } else if (CompareTag(text, g_tipBoxTag, false, true) == true) {
    type = LINE_SEGMENT_TIPBOX;
  } else {
    return index;
  }

  return this->AddLink(index, type);
}

// OFFSET: 0x0083C6A0
// FUNCTION: fn_10491
int CCreateLineInfo::ParseItemImage(int index) {
  const std::string text = this->m_text.substr(index, this->m_text.size() - index);
  std::smatch match;

  if (!std::regex_search(text, match, std::regex("^\\^i(\\[\\d{1,7}\\])*"))) {
    return index;
  }
  if (match.size() < 2) {
    return index;
  }

  this->AddSegment(LINE_SEGMENT_ITEM_IMAGE);
  {
    const std::string matched = match[0];
    this->AppendText(matched);
  }

  this->m_newSegment = true;
  return index + match[0].length();
}

// OFFSET: 0x0083C890
// FUNCTION: fn_10492
int CCreateLineInfo::ParseItemName(int index) {
  const std::string keyword = "^nItemID^";

  if (index != static_cast<int>(this->m_text.find(keyword, index))) {
    return index;
  }

  std::string digits;
  for (long long position = index + keyword.size(); position < this->m_text.size(); ++position) {
    const char ch = this->m_text.at(static_cast<std::size_t>(position));
    if (!IsValidIdentChar(ch)) {
      break;
    }
    digits.push_back(ch);
  }

  if (digits.empty()) {
    return index;
  }

  ITEM_INFO item;
  item.SetItemId(std::atoi(digits.c_str()));
  char name[260];
  std::memset(name, 0, sizeof(name));
  int capacity = sizeof(name);
  item.GetIdDisplayName(name, capacity, 0);
  this->AddSegment(LINE_SEGMENT_TEXT);
  this->AppendText(std::string(name));
  index += static_cast<int>(digits.size() + keyword.size());
  this->m_newSegment = true;
  return index;
}

// OFFSET: 0x0083CDA0
// FUNCTION: fn_10493
int CCreateLineInfo::ParseChar(int index) {
  const std::string text = this->m_text.substr(index, this->m_text.size() - index);
  const std::string character = NextCharacter(text);

  if (character.empty()) {
    return index + 1;
  }

  if (character.compare("\n") == 0) {
    this->AddSegment(LINE_SEGMENT_TEXT);
    this->AppendText(character);
    this->m_newSegment = true;
  } else if (character.compare("\r") != 0) {
    if (character.compare(" ") == 0) {
      if (index > 0) {
        const int previousIndex = index - 1;
        const std::string previousText = this->m_text.substr(previousIndex, this->m_text.size() - previousIndex);
        const std::string previous = NextCharacter(previousText);
        if (previous.compare("\n") == 0) {
          this->AddSegment(LINE_SEGMENT_TEXT);
          this->AppendText(character);
        } else {
          this->AppendText(character);
        }
      } else {
        this->AppendText(character);
      }
      this->m_newSegment = true;
    } else {
      if (this->m_newSegment == true) {
        this->AddSegment(LINE_SEGMENT_TEXT);
      }
      this->AppendText(character);
    }
  }

  return index + static_cast<int>(character.size());
}

// OFFSET: 0x0083CFE0
// FUNCTION: fn_10494
std::string CCreateLineInfo::NextCharacter(std::string text) {
  const char* begin = text.c_str();
  const char* end = CharNextExA(static_cast<WORD>(g_textCodePage), begin, 0);
  if (!end) {
    return "";
  }
  return std::string(begin, end);
}

// OFFSET: 0x0083BC80
// FUNCTION: fn_51523
int CCreateLineInfo::ParseColorCode(int index) {
  if (this->m_text.at(index) != '^') {
    return index;
  }

  const std::string code = this->m_text.substr(index + 1, 6);
  const std::pair<bool, std::uint32_t> color = ParseHexColor(code.c_str());
  if (!color.first) {
    return index;
  }

  this->m_newSegment = true;
  this->m_defaultColor = color.second;
  this->m_color = color.second;
  return index + 7;
}

// OFFSET: 0x0083D090
// FUNCTION: fn_10495
int CCreateLineInfo::ParseTag(int index) {
  int next = index;
  next = this->ParseColorCode(next);
  if (index != next) {
    return next;
  }
  next = this->ParseItemName(next);
  if (index != next) {
    return next;
  }
  next = this->ParseEmotion(next);
  if (index != next) {
    return next;
  }
  next = this->ParseItemImage(next);
  if (index != next) {
    return next;
  }
  next = this->ParseLink(next);
  if (index != next) {
    return next;
  }
  next = this->ParseMarkup(next);
  return index != next ? next : index;
}

// OFFSET: 0x0083D1F0
// FUNCTION: fn_10496
void CCreateLineInfo::ArrangeLines() {
  int y = 0;

  for (auto lineIt = this->m_lines.begin(); lineIt != this->m_lines.end(); ++lineIt) {
    std::vector<UIWindow*>& line = lineIt->windows;
    unsigned lineHeight = 0;
    std::for_each(line.begin(), line.end(), [&lineHeight](UIWindow* window) {
      lineHeight = static_cast<unsigned>(window->geometry.height) > lineHeight ? window->geometry.height : lineHeight;
    });

    switch (this->m_align) {
    case TEXT_ALIGN_LEFT: {
      int x = 0;
      for (auto it = line.begin(); it != line.end(); ++it) {
        UIWindow* window = *it;
        if (window) {
          window->Move(x, lineHeight - window->geometry.height + y);
          x += window->geometry.width;
        }
      }
      break;
    }
    case TEXT_ALIGN_RIGHT: {
      int x = this->m_width;
      for (auto it = line.rbegin(); it != line.rend(); ++it) {
        UIWindow* window = *it;
        if (window) {
          x -= window->geometry.width;
          window->Move(x, lineHeight - window->geometry.height + y);
        }
      }
      break;
    }
    case TEXT_ALIGN_CENTER: {
      int x = 0;
      for (UIWindow* window : line) {
        x += window->geometry.width;
      }
      x = static_cast<unsigned>(this->m_width - x) / 2;
      for (auto it = line.begin(); it != line.end(); ++it) {
        UIWindow* window = *it;
        if (window) {
          window->Move(x, lineHeight - window->geometry.height + y);
          x += window->geometry.width;
        }
      }
      break;
    }
    }

    y += this->m_lineSpacing + lineHeight;
  }

  this->m_height = y - this->m_lineSpacing;
}

// OFFSET: 0x0083DB40
// FUNCTION: fn_52141
void CCreateLineInfo::AlignCenter(std::vector<UIWindow*>& line, int lineHeight, int y) {
  int totalWidth = 0;
  std::for_each(line.begin(), line.end(), [&totalWidth](const UIWindow* window) { totalWidth += window->geometry.width; });
  int x = static_cast<unsigned>(this->m_width - totalWidth) / 2;
  for (auto it = line.begin(); it != line.end(); ++it) {
    UIWindow* window = *it;
    if (window) {
      window->Move(x, lineHeight - window->geometry.height + y);
      x += window->geometry.width;
    }
  }
}

// OFFSET: 0x0083DBA0
// FUNCTION: fn_52142
void CCreateLineInfo::AlignLeft(std::vector<UIWindow*>& line, int lineHeight, int y) {
  int x = 0;
  for (auto it = line.begin(); it != line.end(); ++it) {
    UIWindow* window = *it;
    if (window) {
      window->Move(x, lineHeight - window->geometry.height + y);
      x += window->geometry.width;
    }
  }
}

// OFFSET: 0x0083DBF0
// FUNCTION: fn_52143
void CCreateLineInfo::AlignRight(std::vector<UIWindow*>& line, int lineHeight, int y) {
  int x = this->m_width;
  for (auto it = line.rbegin(); it != line.rend(); ++it) {
    UIWindow* window = *it;
    if (window) {
      x -= window->geometry.width;
      window->Move(x, lineHeight - window->geometry.height + y);
    }
  }
}

// OFFSET: 0x0083D360
// FUNCTION: fn_10497
std::tuple<bool, std::string, std::string> CCreateLineInfo::SplitLinkInfo(std::string text, int type) {
  const std::pair<std::string, std::string> tags = GetLinkTags(type);
  const std::string open = tags.first;
  const std::string close = tags.second;

  if (text.empty() || open.empty() || close.empty()) {
    return std::tuple<bool, std::string, std::string>(false, "", "");
  }

  const std::size_t begin = text.find(open, 0);
  if (begin == std::string::npos) {
    return std::tuple<bool, std::string, std::string>(false, "", "");
  }

  if (text.find(close, begin) == std::string::npos) {
    return std::tuple<bool, std::string, std::string>(false, "", "");
  }

  const std::size_t infoBegin = text.find(g_infoTag, begin);
  if (infoBegin == std::string::npos) {
    return std::tuple<bool, std::string, std::string>(false, "", "");
  }

  const std::size_t infoEnd = text.find(g_infoCloseTag, infoBegin);
  if (infoEnd == std::string::npos) {
    return std::tuple<bool, std::string, std::string>(false, "", "");
  }

  const std::string name = text.substr(begin + open.size(), infoBegin - open.size() - begin);
  const std::string info = text.substr(infoBegin + g_infoTag.size(), infoEnd - g_infoTag.size() - infoBegin);
  return std::tuple<bool, std::string, std::string>(true, name, info);
}

// OFFSET: 0x0083D660
// FUNCTION: fn_10498
std::vector<std::string> CCreateLineInfo::SplitString(std::string text, const std::string& delimiter) {
  std::vector<std::string> parts;
  if (text.empty()) {
    return parts;
  }

  std::size_t position = text.find(delimiter, 0);
  while (position != std::string::npos) {
    parts.push_back(text.substr(0, position));
    text = text.substr(position + delimiter.size());
    position = text.find(delimiter, 0);
  }

  parts.push_back(text);
  return parts;
}

// OFFSET: 0x0083AF50
// FUNCTION: fn_10469
void UIEmotion::Paint() {
  if (!this->geometry.surface) {
    return;
  }

  this->ClearSurface(0xFFFF00FF);

  if (!this->m_sprite || !this->m_action) {
    return;
  }

  const ActionFrame* frame = &this->m_action->Frame(this->m_animation, this->m_frame);
  if (!frame) {
    return;
  }

  const std::uint32_t* palette = this->m_sprite->palette;
  if (!palette) {
    return;
  }

  for (unsigned index = 0; index < frame->cells.size(); ++index) {
    const SpriteFrameCell& cell = frame->Cell(index);
    if (cell.image == -1 || cell.imageType >= 2) {
      continue;
    }

    const std::vector<SpriteRleImage*>& images = this->m_sprite->images[cell.imageType];
    if (images.size() > static_cast<unsigned>(cell.image)) {
      SpriteRleImage* image = images[cell.image];
      if (image) {
        this->AddRotatedSpriteCellOverlay(
          static_cast<int>(this->geometry.width * 0.5), static_cast<int>(this->geometry.height * 0.5), reinterpret_cast<int>(this->m_action),
          reinterpret_cast<int>(this->m_sprite), image, &cell, palette
        );
      }
    }
  }
}

// OFFSET: 0x0083B2B0
// FUNCTION: fn_10475
void UIItemImage::OnMouseHover(int, int) {
  ITEM_INFO item;
  item.itemId = this->m_itemId;
  item.identified = 1;
  int x = 0;
  int y = -17;
  this->ToScreen(x, y);

  if (CMode* tooltip = g_modeMgr.currentMode) {
    const std::uint32_t color = g_session.GetItemNameColor(item);
    tooltip->ShowTooltip(item.DisplayName(0).c_str(), x, y, color, 0, 1);
  }
}

// OFFSET: 0x0083B550
// FUNCTION: fn_10479
void UIItemImage::OnRBtnDown(int, int) {
  ITEM_INFO item;
  item.itemId = this->m_itemId;
  item.identified = 1;
  UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
  if (window) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x00832000
// FUNCTION: fn_10406
bool CTagMgr::HasUnownedItemLink(std::string text) {
  if (!_mbsstr(reinterpret_cast<const unsigned char*>(text.c_str()), reinterpret_cast<const unsigned char*>(g_parserItemLinkTag.c_str()))) {
    return false;
  }

  std::string work = text;
  int offset = 0;
  while (true) {
    std::string link("");
    if (!this->ExtractInnerItemLink(work, link, offset, text.c_str())) {
      return false;
    }
    const int itemId = ItemLinkMessageId(link);
    if (link.substr(0, 6) == "00000T") {
      if (g_itemTagOwner->maxTipId >= itemId) {
        offset += static_cast<int>(link.size() + g_parserItemLinkTag.size() + g_parserItemLinkCloseTag.size());
        continue;
      }
    }
    if (!(g_session.LookupClientItem(itemId, 0).itemIndex > 0 || g_session.HasItemId(itemId) || g_session.HasItem1740Number(itemId))) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_TAG_MSG)), 0xFF, 0, 0, 0);
      break;
    }
    offset += static_cast<int>(link.size() + g_parserItemLinkTag.size() + g_parserItemLinkCloseTag.size());
  }
  return true;
}

// OFFSET: 0x008374A0
// FUNCTION: fn_51287
UIEmotion::~UIEmotion() = default;

// OFFSET: 0x008374F0
// FUNCTION: fn_51288
UIItemImage::~UIItemImage() = default;

// OFFSET: 0x00836D40
// FUNCTION: fn_10435
UIEmotion::UIEmotion(const char* sprite, const char* action) : UIWindow(0), m_animation(0), m_frame(0), m_maxLoops(0) {
  this->m_sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(sprite));
  this->m_action = static_cast<CActRes*>(ResourceMgr::Instance().Load(action));
  this->m_startTime = timeGetTime();
}

// OFFSET: 0x00836DF0
// FUNCTION: fn_10436
UIEmotion::UIEmotion() : UIWindow(0), m_animation(0), m_frame(0), m_maxLoops(0) {
  this->m_sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("이팩트\\emotion.spr"));
  this->m_action = static_cast<CActRes*>(ResourceMgr::Instance().Load("이팩트\\emotion.act"));
  this->m_startTime = timeGetTime();
}

// OFFSET: 0x00836EA0
// FUNCTION: fn_10437
inline UIItemImage::UIItemImage() : UIWindow(0), m_itemId("") {
  this->m_clip = 1;
}

// OFFSET: 0x0083B7F0
// FUNCTION: fn_10484
void OpenTextButtonNavigation(UITextButton* button) {
  if (!button || button->m_lines.size() == 0) {
    return;
  }

  const std::string name = button->GetLine(0);
  const int x = std::atoi(button->GetLine(1).c_str());
  const int y = std::atoi(button->GetLine(2).c_str());
  if (3 < static_cast<int>(button->m_lines.size())) {
    const int mode = std::atoi(button->GetLine(3).c_str());
    int code = std::atoi(button->GetLine(4).c_str());
    if (code == -222) {
      std::string tag = "$$DB ";
      if (mode != NAVIGATION_SEARCH_MOB) {
        tag.clear();
      }

      tag += name;
      g_navigationManager.SearchNavigation(tag, mode, false);
      return;
    }

    const int flag = std::atoi(button->GetLine(5).c_str());
    const int id = std::atoi(button->GetLine(6).c_str());
    unsigned char hundreds = 0;
    if (code >= 100) {
      hundreds = 1;
      code -= 100;
    }

    unsigned char group = code >= 10 ? static_cast<unsigned char>(hundreds + 2) : hundreds;
    const int remainder = code >= 10 ? code - 10 : code;
    if (remainder >= 1) {
      group = static_cast<unsigned char>(group + 4);
    }
    g_navigationManager.StartNavigation(name, mode, group, flag == 0, x, y, id);
  } else {
    g_navigationManager.StartNavigation(name, NAVIGATION_TARGET_NPC, 5, false, x, y, 1002);
  }
}

// OFFSET: 0x0083BAF0
// FUNCTION: fn_10485
void RequestTextButtonService(UITextButton* button) {
  if (!button || button->m_lines.size() == 0) {
    return;
  }

  const int value = std::atoi(button->GetLine(0).c_str());
  g_modeMgr.GetGameMode()->ReceiveServiceRequest(6, value);
}

// OFFSET: 0x00909D20
// FUNCTION: fn_12401
void UITipboxWnd::TrimAt(std::string& text, const char* marker) {
  const std::size_t position = text.find(marker);
  if (position != std::string::npos) {
    text = text.substr(0, position);
  }
}
