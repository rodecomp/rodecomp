#include "Client/Session/Session.h"
#include "Contents/Hotkeys/UserHotkeyMgr.h"
#include "Contents/Hotkeys/UserHotkeyScript.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Network/TextEncoding.h"
#include "Script/LuaScript.h"

// OFFSET: 0x005F7D60
// FUNCTION: fn_04055
void CUserHotkeyMgr::ClearUserHotkeys() {
  std::string path = "SaveData\\UserKeys";
  path = path + ".lua";
  if (!path.empty()) {
    g_session.m_hotkeyScript->Call("ClearUserHotKeys", "s", path.c_str());
  }
}

// OFFSET: 0x005F8910
// FUNCTION: fn_04063
void CUserHotkeyMgr::SaveUserHotkeys() {
  std::string path = "SaveData\\UserKeys";
  path = path + ".lua";
  if (!path.empty()) {
    g_session.m_hotkeyScript->Call("SaveUserHotKeys2", "s", path.c_str());
  }
}

// OFFSET: 0x005F8B20
// FUNCTION: fn_04064
void CUserHotkeyMgr::ChangeUserHotkey(int tab, int index, int key1, int key2, const std::string& description) {
  g_session.m_hotkeyScript->Call("ChangeUserHotKey", "ddsdd", tab + 1, index, description.c_str(), key1, key2);
}
