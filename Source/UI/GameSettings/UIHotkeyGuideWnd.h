#ifndef RAGNAROK_SOURCE_UI_GAMESETTINGS_UIHOTKEYGUIDEWND_H
#define RAGNAROK_SOURCE_UI_GAMESETTINGS_UIHOTKEYGUIDEWND_H

#include "UI/Window/UIFrameWnd.h"

#include <map>
#include <string>
#include <vector>

struct HotkeyGuideKeyPair {
  /* 0000 */ int first;
  /* 0004 */ int second;

  HotkeyGuideKeyPair() {
  }
  HotkeyGuideKeyPair(int first, int second) : first(first), second(second) {
  }
};

struct HotkeyGuideEntry {
  /* 0000 */ int id;
  /* 0004 */ HotkeyGuideKeyPair keys;

  // OFFSET: 0x009664D0
  // FUNCTION: fn_13155
  HotkeyGuideEntry(int id, int firstKey, int secondKey) : id(id), keys(firstKey, secondKey) {
  }
};

struct HotkeyGuidePoint {
  /* 0000 */ int x;
  /* 0004 */ int y;

  HotkeyGuidePoint() {
  }
  HotkeyGuidePoint(int x, int y) : x(x), y(y) {
  }
  HotkeyGuidePoint& operator=(const HotkeyGuidePoint& o) {
    x = o.x;
    y = o.y;
    return *this;
  }
  ~HotkeyGuidePoint() {
  }
};

struct HotkeyGuideKey {
  /* 0000 */ bool valid;
  /* 0004 */ HotkeyGuidePoint pos;
  /* 000C */ unsigned char align;
  /* 000D */ unsigned char width;
  /* 000E */ unsigned char padding;
  /* 000F */ unsigned char height;

  HotkeyGuideKey();
  // INLINED
  HotkeyGuideKey& operator=(const HotkeyGuideKey& other) {
    this->valid = other.valid;
    this->pos.x = other.pos.x;
    this->pos.y = other.pos.y;
    this->align = other.align;
    this->width = other.width;
    this->padding = other.padding;
    this->height = other.height;
    return *this;
  }
  HotkeyGuideKey(int x, int y, unsigned char align, unsigned char width, unsigned char padding, unsigned char height);
};

struct HotkeyGuideLabel {
  /* 0000 */ std::string text;
  /* 0018 */ HotkeyGuideKey key;
  /* 0028 */ HotkeyGuideKey altKey;

  // INLINED
  HotkeyGuideLabel() {
  }
  HotkeyGuideLabel(std::string text, HotkeyGuideKey key, HotkeyGuideKey altKey);
  HotkeyGuideLabel(const HotkeyGuideLabel&) = default;
  ~HotkeyGuideLabel();
  HotkeyGuideLabel& operator=(const HotkeyGuideLabel& other);
};

class UIBasicButton;

class UIHotkeyGuideWnd : public UIFrameWnd {
public:
  UIHotkeyGuideWnd();
  ~UIHotkeyGuideWnd() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  void DrawKey(const HotkeyGuideKey* key);
  void DrawKeyLabel(std::string text, const HotkeyGuideKey* key);

protected:
  /* 00B4 */ std::map<int, HotkeyGuideLabel> m_labels;
  /* 00BC */ std::vector<HotkeyGuideEntry> m_entries;
  /* 00C8 */ std::vector<UIBasicButton*> m_tabs;
  /* 00D4 */ int m_current;
  /* 00D8 */ std::vector<int> m_keys;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(HotkeyGuideKey) == 0x10);
static_assert(sizeof(HotkeyGuideLabel) == 0x38);
#endif

#endif
