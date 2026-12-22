#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/SkillId.h"
#include "Script/LuaScript.h"
#include "UI/Window/UIBasicCtrl.h"

// OFFSET: 0x009109E0
// FUNCTION: fn_12506
HotkeyInfo::HotkeyInfo() : key1(0), key2(0) {
}

// OFFSET: 0x00E09790
// FUNCTION: fn_23783
HotkeyInfo CSession::GetHotkeyInfo(int tab, int index) const {
  HotkeyInfo value;
  const char* text = nullptr;
  const char* description = nullptr;

  if (g_session.m_hotkeyScript->Call("GetHotKey", "dd>ddss", tab + 1, index, &value.key1, &value.key2, &text, &description)) {
    value.text = text;
    value.description = description;
  }

  return value;
}

// OFFSET: 0x00E1DFD0
// FUNCTION: fn_23890
bool CSession::SkillUsesPercentSp(int id) const {
  return id == AB_ANCILLA || id == SO_EL_CURE || id == DR_HUNGER;
}

// OFFSET: 0x00E1E000
// FUNCTION: fn_52098
BOOL CSession::IsBlank(char character) const {
  return character == ' ' || character == '\t';
}

// OFFSET: 0x00822440
// FUNCTION: fn_51922
std::string SkillTooltip(bool percent, const char* hotkey, const char* name, int level, int sp) {
  if (percent) {
    return FormatOwnedString("%s %s Use Lv %d (Sp : %d%%)", hotkey, name, level, sp);
  }

  return FormatOwnedString("%s %s Use Lv %d (Sp : %d)", hotkey, name, level, sp);
}

// OFFSET: 0x008224C0
// FUNCTION: fn_10278
std::string SkillTooltipPercent(const char* hotkey, const char* name, int level, int sp, int ap) {
  if (ap != 0) {
    return FormatOwnedString("%s %s Use Lv %d (Sp : %d%%, Ap : %d)", hotkey, name, level, sp, ap);
  }

  return FormatOwnedString("%s %s Use Lv %d (Sp : %d%%)", hotkey, name, level, sp);
}

// OFFSET: 0x00822550
// FUNCTION: fn_10279
std::string SkillTooltipFlat(const char* hotkey, const char* name, int level, int sp, int ap) {
  if (ap != 0) {
    return FormatOwnedString("%s %s Use Lv %d (Sp : %d, Ap : %d)", hotkey, name, level, sp, ap);
  }

  return FormatOwnedString("%s %s Use Lv %d (Sp : %d)", hotkey, name, level, sp);
}

// OFFSET: 0x008225E0
// FUNCTION: fn_51983
std::string SkillUseText(bool percent, const char* name, int level, int sp) {
  if (percent) {
    return FormatOwnedString("%s Use Lv %d (Sp : %d%%)", name, level, sp);
  }

  return FormatOwnedString("%s Use Lv %d (Sp : %d)", name, level, sp);
}

// OFFSET: 0x00822660
// FUNCTION: fn_10280
std::string SkillUseTextPercent(const char* name, int level, int sp, int ap) {
  if (ap != 0) {
    return FormatOwnedString("%s Use Lv %d (Sp : %d%%, Ap : %d)", name, level, sp, ap);
  }

  return FormatOwnedString("%s Use Lv %d (Sp : %d%%)", name, level, sp);
}

// OFFSET: 0x008226F0
// FUNCTION: fn_10281
std::string SkillUseTextFlat(const char* name, int level, int sp, int ap) {
  if (ap != 0) {
    return FormatOwnedString("%s Use Lv %d (Sp : %d, Ap : %d)", name, level, sp, ap);
  }

  return FormatOwnedString("%s Use Lv %d (Sp : %d)", name, level, sp);
}

// INLINED
std::string SkillTooltip(const char* hotkey, const char* name, int level, int sp, int ap, bool percent) {
  if (percent) {
    return SkillTooltipPercent(hotkey, name, level, sp, ap);
  }
  return SkillTooltipFlat(hotkey, name, level, sp, ap);
}
