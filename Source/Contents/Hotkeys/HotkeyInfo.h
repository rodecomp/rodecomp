#ifndef RAGNAROK_SOURCE_CONTENTS_HOTKEYS_HOTKEYINFO_H
#define RAGNAROK_SOURCE_CONTENTS_HOTKEYS_HOTKEYINFO_H

#include "Utility/Text/FormatString.h"

#include <cstddef>
#include <string>

enum UserHotkeyTab : int {
  HOTKEY_TAB_SKILL_BAR_1 = 0,
  HOTKEY_TAB_INTERFACE = 1,
  HOTKEY_TAB_EMOTION = 2,
  HOTKEY_TAB_SKILL_BAR_2 = 3,
};

class LuaScript;

struct HotkeyInfo {
  /* 0000 */ int key1;
  /* 0004 */ int key2;
  /* 0008 */ std::string text;
  /* 0020 */ std::string description;
  HotkeyInfo();

  // INLINED
  HotkeyInfo(int key1, int key2) : key1(key1), key2(key2) {
  }

  // OFFSET: 0x00910960
  // FUNCTION: fn_12505
  HotkeyInfo(const HotkeyInfo& other) = default;

  HotkeyInfo(HotkeyInfo&& other) = default;
  // OFFSET: 0x00914A70
  // FUNCTION: fn_12544
  HotkeyInfo& operator=(const HotkeyInfo& other) = default;
  // OFFSET: 0x008A5920
  // FUNCTION: fn_11682
  __declspec(noinline) HotkeyInfo& operator=(HotkeyInfo&& other) = default;

  // OFFSET: 0x005F7C30
  // FUNCTION: fn_04053
  ~HotkeyInfo() = default;
};

int HotkeyCount(LuaScript& script, int tab);
std::string SkillTooltip(bool percent, const char* hotkey, const char* name, int level, int sp);
std::string SkillTooltipPercent(const char* hotkey, const char* name, int level, int sp, int ap);
std::string SkillTooltipFlat(const char* hotkey, const char* name, int level, int sp, int ap);
std::string SkillTooltip(const char* hotkey, const char* name, int level, int sp, int ap, bool percent);
std::string SkillUseText(bool percent, const char* name, int level, int sp);
bool SkillUsesPercentSp(int id);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(HotkeyInfo) == 56);
static_assert(offsetof(HotkeyInfo, text) == 8);
static_assert(offsetof(HotkeyInfo, description) == 0x0020);
#endif

#endif
