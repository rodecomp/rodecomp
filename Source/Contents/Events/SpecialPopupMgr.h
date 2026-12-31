#ifndef RAGNAROK_SOURCE_CONTENTS_EVENTS_SPECIALPOPUPMGR_H
#define RAGNAROK_SOURCE_CONTENTS_EVENTS_SPECIALPOPUPMGR_H

#include <map>
#include <string>
#include <vector>

struct lua_State;

enum SPUI_IDS : int {
  SPU_CHAT = 0,
  SPU_FLOATING = 1,
  SPU_FLOATING_CHAT = 2,
};

// VTABLE: vt_00752
class PopupData {
public:
  // INLINED
  PopupData() : m_displayStyle(SPU_CHAT), m_color(0xFFFFFFFF) {
  }
  virtual ~PopupData();

  /* 0004 */ int m_displayStyle;
  /* 0008 */ unsigned int m_color;
  /* 000C */ std::vector<std::string> m_descriptions;
};

// VTABLE: vt_00753
class CSpecialPopupMgr {
public:
  CSpecialPopupMgr();
  virtual ~CSpecialPopupMgr();

  static bool Create();
  static void Destroy();
  PopupData* GetPopup(int id);
  bool Init();
  static int LuaAddDesc(lua_State* state);
  static int LuaAddMsg(lua_State* state);

  void AddDescription(int id, std::string description);
  void SetDisplayStyle(int id, int displayStyle, unsigned int color);

  /* 0004 */ bool m_initialized;
  /* 0008 */ std::map<int, PopupData> m_popups;
};

extern CSpecialPopupMgr* g_specialPopupMgr;

std::string FormatPopupString(const char* format, ...);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(PopupData) == 0x18);
static_assert(sizeof(CSpecialPopupMgr) == 0x10);
#endif

#endif
