#ifndef RAGNAROK_SOURCE_UI_TEXT_CREATELINEINFO_H
#define RAGNAROK_SOURCE_UI_TEXT_CREATELINEINFO_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

class FontCache;
class UIWindow;
class UITextButton;
struct TextLocale;
struct tagSIZE;

enum TextAlign : unsigned char {
  TEXT_ALIGN_LEFT = 0,
  TEXT_ALIGN_RIGHT = 1,
  TEXT_ALIGN_CENTER = 2,
  TEXT_ALIGN_TOP = 3,
  TEXT_ALIGN_MIDDLE = 4,
  TEXT_ALIGN_BOTTOM = 5,
};

enum LineSegmentType {
  LINE_SEGMENT_URL = 437,
  LINE_SEGMENT_NAVI = 438,
  LINE_SEGMENT_ITEM = 464,
  LINE_SEGMENT_ITEM_LINK = 501,
  LINE_SEGMENT_TIPBOX = 517,
  LINE_SEGMENT_QUEST = 539,
  LINE_SEGMENT_NAVI_LINK = 562,
  LINE_SEGMENT_MESSAGE = 563,
  LINE_SEGMENT_EMOTION = 566,
  LINE_SEGMENT_ITEM_IMAGE = 577,
  LINE_SEGMENT_TEXT = 600,
};

struct LineTextStyle {
  // INLINED
  LineTextStyle(std::uint32_t color, int fontHeight, unsigned char bold, unsigned char italic)
      : color(color), fontHeight(fontHeight), bold(bold), italic(italic) {
  }

  /* 0000 */ std::uint32_t color;
  /* 0004 */ int fontHeight;
  /* 0008 */ unsigned char bold;
  /* 0009 */ unsigned char italic;
};

struct LineTextSegment {
  // INLINED
  LineTextSegment(std::string text, LineTextStyle style)
      : text(text), style(style), type(LINE_SEGMENT_TEXT), auxiliaryState(0), auxiliaryValue(0) {
  }

  /* 0000 */ std::string text;
  /* 0018 */ LineTextStyle style;
  /* 0024 */ int type;
  /* 0028 */ int auxiliaryState;
  /* 002C */ int auxiliaryValue;
};

struct LineFontState {
  /* 0000 */ int fontHeight = 0;
  /* 0004 */ std::uint32_t color = 0;
};

struct LineWindows {
  // INLINED
  LineWindows() {
  }

  /* 0000 */ std::vector<UIWindow*> windows;
};

// VTABLE: vt_00879
class CCreateLineInfo {
public:
  static std::vector<LineFontState> s_fontStackCache;

  static bool CompareTag(std::string text, std::string keyword, bool exactMatch, bool caseSensitive);
  static std::size_t FindTag(std::string text, std::string keyword, bool caseSensitive);
  static std::pair<std::string, std::string> GetLinkTags(int type);
  static std::string NextCharacter(std::string text);
  static std::tuple<bool, std::string, std::string> SplitLinkInfo(std::string text, int type);
  static std::vector<std::string> SplitString(std::string text, const std::string& delimiter);
  static tagSIZE MeasureText(UIWindow* window, std::string text, const LineTextStyle& style);
  static std::string FitText(UIWindow* window, std::string text, const LineTextStyle& style, int width);
  static std::vector<std::string> SplitLines(UIWindow* window, std::string text, const LineTextStyle& style, int width);

  /* 0004 */ UIWindow* m_parent;
  /* 0008 */ int m_width;
  /* 000C */ int m_lineSpacing;
  /* 0010 */ int m_bold;
  /* 0014 */ int m_italic;
  /* 0018 */ int m_defaultFontHeight;
  /* 001C */ int m_fontHeight;
  /* 0020 */ std::uint32_t m_defaultColor;
  /* 0024 */ std::uint32_t m_color;
  /* 0028 */ bool outline;
  /* 002C */ int outlineColor;
  /* 0030 */ bool shadow;
  /* 0034 */ int shadowColor;
  /* 0038 */ unsigned char m_align;
  /* 003C */ std::vector<LineFontState> m_fontStack;
  /* 0048 */ bool m_newSegment;
  /* 004C */ std::string m_text;
  /* 0064 */ std::vector<LineTextSegment> m_segments;
  /* 0070 */ std::vector<LineWindows> m_lines;
  /* 007C */ unsigned m_height;

  CCreateLineInfo(
    UIWindow* parent, const char* text, int width, int lineSpacing, LineTextStyle style, bool outlineEnabled,
    int outlineColorValue, bool shadow, int shadowColorValue, unsigned char align
  );
  virtual ~CCreateLineInfo();

  void AppendText(const std::string& text);
  void AddWindow(UIWindow* window);
  void ApplyFont(std::string tag);
  __declspec(noinline) int AddLink(int index, int type);
  __declspec(noinline) void NewLine();
  __declspec(noinline) void AddSegment(int type);
  void ParseText();
  int ParseEmotion(int index);
  int ParseMarkup(int index);
  int ParseLink(int index);
  int ParseItemImage(int index);
  int ParseItemName(int index);
  int ParseChar(int index);
  int ParseColorCode(int index);
  int ParseTag(int index);
  void ArrangeLines();
  void AlignCenter(std::vector<UIWindow*>& line, int lineHeight, int y);
  void AlignLeft(std::vector<UIWindow*>& line, int lineHeight, int y);
  void AlignRight(std::vector<UIWindow*>& line, int lineHeight, int y);
  void BuildWindows();
  void Rebuild(int unused);
  __declspec(noinline) int LayoutEmotion(int x, const std::string& text);
  __declspec(noinline) int LayoutLink(int x, std::string text, int type, LineTextStyle style);
  __declspec(noinline) int LayoutItemImage(int x, const std::string& text);
  __declspec(noinline) int LayoutText(int x, std::string text, LineTextStyle style);
  UITextButton* CreateLinkWindow(const std::string& text, const std::vector<std::string>& parts, int type, LineTextStyle style);
  UIWindow* CreateEmotionWindow(int group, int id, int loops);
  UIWindow* CreateItemImageWindow(std::string itemId);
  __declspec(noinline) UIWindow* CreateTextWindow(std::string text, const LineTextStyle& style);

private:
  void CloseFont(std::string tag);
  void OpenBold(std::string tag);
  void CloseBold(std::string tag);
  void OpenItalic(std::string tag);
  void CloseItalic(std::string tag);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(LineTextStyle) == 0xC);
static_assert(sizeof(LineTextSegment) == 0x30);
static_assert(sizeof(LineFontState) == 0x8);
static_assert(sizeof(CCreateLineInfo) == 0x80);
static_assert(offsetof(CCreateLineInfo, m_fontStack) == 0x3C);
static_assert(offsetof(CCreateLineInfo, m_text) == 0x4C);
static_assert(offsetof(CCreateLineInfo, m_height) == 0x7C);
#endif

#endif
