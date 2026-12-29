#include "Script/LuaScript.h"
#include "Client/Session/Session.h"
#include "UI/GameSettings/GameSettingsUI.h"

// OFFSET: 0x00A91EA0
// FUNCTION: fn_51153
bool UIWindowMgr::IsWindowHotkey() {
  bool behavior = false;
  g_session.m_hotkeyScript->Call("IsBeHaviorOfWindow", "d>b", this->GetHotkeyBehavior(), &behavior);
  return behavior;
}
