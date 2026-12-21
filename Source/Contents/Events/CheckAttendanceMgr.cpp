#include "Contents/Events/CheckAttendanceMgr.h"
#include "Script/NLuaState.h"
#include "Utility/Text/FormatString.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

#include <new>
#include <string>
#include <utility>
#include <windows.h>

template <>
// OFFSET: 0x00670CE0
// FUNCTION: fn_49449
constexpr std::_Alloc_construct_ptr<std::allocator<std::_Tree_node<std::pair<const int, CCheckAttendanceMgr::lcReward>, void*>>>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}

// OFFSET: 0x00670D90
// FUNCTION: fn_49450
template <>
inline std::_Tree_temp_node<std::allocator<std::_Tree_node<std::pair<const int, CCheckAttendanceMgr::lcReward>, void*>>>::~_Tree_temp_node() {
  if (this->_Ptr) {
    std::_Destroy_in_place(this->_Ptr->_Left);
    std::_Destroy_in_place(this->_Ptr->_Parent);
    std::_Destroy_in_place(this->_Ptr->_Right);
    _Alnode_traits::destroy(this->_Al, std::addressof(this->_Ptr->_Myval));
  }
}

// GLOBAL: gl_24876
CCheckAttendanceMgr* g_checkAttendanceMgr;

// OFFSET: 0x00670C40
// FUNCTION: fn_46421
CCheckAttendanceMgr::CCheckAttendanceMgr() : m_config0(0), m_config1(0) {
  this->m_isValid = true;
}

// OFFSET: 0x00670F00
// FUNCTION: fn_46422
__declspec(noinline) CCheckAttendanceMgr::~CCheckAttendanceMgr() = default;

// OFFSET: 0x00671040
// FUNCTION: fn_05349
bool CCheckAttendanceMgr::Create() {
  if (g_checkAttendanceMgr != nullptr) {
    return false;
  }

  g_checkAttendanceMgr = new (std::nothrow) CCheckAttendanceMgr();
  if (g_checkAttendanceMgr == nullptr) {
    return false;
  }

  if (!g_checkAttendanceMgr->m_isValid) {
    delete g_checkAttendanceMgr;
    g_checkAttendanceMgr = nullptr;
    return false;
  }

  if (!g_checkAttendanceMgr->Load()) {
    if (g_checkAttendanceMgr != nullptr) {
      delete g_checkAttendanceMgr;
    }
    g_checkAttendanceMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00671150
// FUNCTION: fn_05350
void CCheckAttendanceMgr::Destroy() {
  if (g_checkAttendanceMgr != nullptr) {
    delete g_checkAttendanceMgr;
    g_checkAttendanceMgr = nullptr;
  }
}

// OFFSET: 0x00671170
// FUNCTION: fn_05351
std::pair<int, int> CCheckAttendanceMgr::GetReward(int day) {
  const auto found = this->m_rewards.find(day);
  if (found != this->m_rewards.end()) {
    return std::pair<int, int>(found->second.m_item, found->second.m_count);
  }

  return std::pair<int, int>(0, 0);
}

// OFFSET: 0x006711D0
// FUNCTION: fn_47498
bool CCheckAttendanceMgr::Init() {
  return this->Load() != false;
}

// OFFSET: 0x006711E0
// FUNCTION: fn_46712
bool CCheckAttendanceMgr::IsInAttendancePeriod(int date) const {
  if (date >= this->m_config0 && date <= this->m_config1) {
    return true;
  }
  return false;
}

// OFFSET: 0x00671200
// FUNCTION: fn_05352
bool CCheckAttendanceMgr::Load() {
  NLuaState lua;
  if (!lua.IsValid()) {
    return false;
  }

  luaL_openlibs(lua.GetState());
  lua_register(lua.GetState(), "InsertCheckAttendanceConfig", CCheckAttendanceMgr::L_InsertCheckAttendanceConfig);
  lua_register(lua.GetState(), "InsertCheckAttendanceReward", CCheckAttendanceMgr::L_InsertCheckAttendanceReward);
  if (luaL_loadfile(lua.GetState(), "System\\CheckAttendance.lub") != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CCheckAttendanceMgr", 0);
    return false;
  }
  if (lua_pcall(lua.GetState(), 0, 0, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CCheckAttendanceMgr", 0);
    return false;
  }

  lua_getglobal(lua.GetState(), "main");
  if (lua_pcall(lua.GetState(), 0, 2, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CCheckAttendanceMgr", 0);
    return false;
  }
  if (!lua_isstring(lua.GetState(), -1)) {
    MessageBoxA(nullptr, "second return value is not string...", "CCheckAttendanceMgr", 0);
    return false;
  }
  if (!lua_toboolean(lua.GetState(), -2)) {
    MessageBoxA(nullptr, FormatOwnedString("error : %s", lua_tostring(lua.GetState(), -1)).c_str(), "CCheckAttendanceMgr", 0);
    return false;
  }

  return true;
}

// OFFSET: 0x006713B0
// FUNCTION: fn_05353
bool CCheckAttendanceMgr::LoadLocal(std::string suffix) {
  const std::string path = FormatOwnedString("System/CheckAttendance_%s.lub", suffix.c_str());
  NLuaState lua;
  if (!lua.IsValid()) {
    return false;
  }

  luaL_openlibs(lua.GetState());
  if (luaL_loadfile(lua.GetState(), path.c_str()) != 0) {
    return false;
  }

  this->m_rewards.clear();
  lua_register(lua.GetState(), "InsertCheckAttendanceConfig", CCheckAttendanceMgr::L_InsertCheckAttendanceConfig);
  lua_register(lua.GetState(), "InsertCheckAttendanceReward", CCheckAttendanceMgr::L_InsertCheckAttendanceReward);
  if (lua_pcall(lua.GetState(), 0, 0, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CCheckAttendanceMgr", 0);
    return false;
  }

  lua_getglobal(lua.GetState(), "main");
  if (lua_pcall(lua.GetState(), 0, 2, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CCheckAttendanceMgr", 0);
    return false;
  }
  if (!lua_isstring(lua.GetState(), -1)) {
    MessageBoxA(nullptr, "second return value is not string...", "CCheckAttendanceMgr", 0);
    return false;
  }
  if (!lua_toboolean(lua.GetState(), -2)) {
    MessageBoxA(nullptr, FormatOwnedString("error : %s", lua_tostring(lua.GetState(), -1)).c_str(), "CCheckAttendanceMgr", 0);
    return false;
  }

  return true;
}

// OFFSET: 0x006715D0
// FUNCTION: fn_46713
void CCheckAttendanceMgr::SetEndDate(int date) {
  this->m_config1 = date;
}

// OFFSET: 0x006715E0
// FUNCTION: fn_49003
bool CCheckAttendanceMgr::InsertReward(int day, int item, int count) {
  const auto result = this->m_rewards.insert(std::make_pair(day, lcReward(item, count)));
  if (!result.second) {
    return false;
  }

  return true;
}

// OFFSET: 0x00671740
// FUNCTION: fn_46714
void CCheckAttendanceMgr::SetStartDate(int date) {
  this->m_config0 = date;
}

// OFFSET: 0x00671960
// FUNCTION: fn_05355
int CCheckAttendanceMgr::L_InsertCheckAttendanceConfig(lua_State* state) {
  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "[InsertCheckAttendanceConfig] argument 1st is must number");
    return 2;
  }
  if (!lua_isnumber(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "[InsertCheckAttendanceConfig] argument 2nd is must number");
    return 2;
  }

  const int config0 = static_cast<int>(lua_tonumber(state, -2));
  const int config1 = static_cast<int>(lua_tonumber(state, -1));
  g_checkAttendanceMgr->SetStartDate(config0);
  g_checkAttendanceMgr->SetEndDate(config1);
  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

// OFFSET: 0x00671A20
// FUNCTION: fn_05356
int CCheckAttendanceMgr::L_InsertCheckAttendanceReward(lua_State* state) {
  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "[InsertCheckAttendanceReward] argument 1st is must number");
    return 2;
  }
  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "[InsertCheckAttendanceReward] argument 2nd is must string");
    return 2;
  }
  if (!lua_isnumber(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "[InsertCheckAttendanceReward] argument 3rd is must number");
    return 2;
  }

  const int day = static_cast<int>(lua_tonumber(state, -3));
  const int item = static_cast<int>(lua_tonumber(state, -2));
  if (item == 0) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatOwnedString("[InsertCheckAttendanceReward] Check ItemID : %d", 0).c_str());
    return 2;
  }

  const int count = static_cast<int>(lua_tonumber(state, -1));
  if (count <= 0) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatOwnedString("[InsertCheckAttendanceReward] Check ItemCnt : [%d] %d", item, count).c_str());
    return 2;
  }

  if (!g_checkAttendanceMgr->InsertReward(day, item, count)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatOwnedString("[InsertCheckAttendanceReward] Check RewardInfo : %d [%s] %d", day, item, count).c_str());
    return 2;
  }

  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}
