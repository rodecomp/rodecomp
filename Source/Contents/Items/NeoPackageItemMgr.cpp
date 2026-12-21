#include "Contents/Items/NeoPackageItemMgr.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Script/LuaInstance.h"
extern "C" {
#include <lua.h>
}
#include <cstdlib>
#include <windows.h>

// GLOBAL: gl_24959
template <>
NEO_PACKAGEITEM::CNeoPackageItemMgr* Singleton<NEO_PACKAGEITEM::CNeoPackageItemMgr>::s_instance = nullptr;

namespace NEO_PACKAGEITEM {

// OFFSET: 0x006D1600
// FUNCTION: fn_06518
CNeoPackageItemMgr::CNeoPackageItemMgr() {
}

// OFFSET: 0x006D1CA0
// FUNCTION: fn_49344
// OFFSET: 0x006D1D80
// FUNCTION: fn_06522
CNeoPackageItemMgr::~CNeoPackageItemMgr() = default;

// OFFSET: 0x006D1680
// FUNCTION: fn_06519
void CNeoPackageItemMgr::Init() {
}

// OFFSET: 0x006D1E10
// FUNCTION: fn_06523
void CNeoPackageItemMgr::InsertPackage(int packageId, int groupId, int itemId, const std::string& name, int probability) {
  auto group = this->m_packages[packageId].try_emplace(groupId, PackageGroup());
  group.first->second.totalProbability += probability;
  group.first->second.items.emplace_back(itemId, name, probability);
}

// INLINED
static std::optional<std::map<int, PackageGroup>*> FindGroups(std::map<int, std::map<int, PackageGroup>>& packages, int packageId) {
  std::map<int, std::map<int, PackageGroup>>::iterator package = packages.find(packageId);
  if (package != packages.end()) {
    return &package->second;
  }

  return std::nullopt;
}

// OFFSET: 0x006D2120
// FUNCTION: fn_46618
inline int CNeoPackageItemMgr::ResolvePackageId(int itemId) {
  int packageId = g_itemInfoMgr->GetPackageId(itemId);
  return packageId == 0 ? itemId : packageId;
}

// OFFSET: 0x006D2140
// FUNCTION: fn_06524
__declspec(noinline) std::optional<std::map<int, PackageGroup>*> CNeoPackageItemMgr::FindPackage(int itemId) {
  int packageId = this->ResolvePackageId(itemId);

  return FindGroups(this->m_packages, packageId);
}

// OFFSET: 0x006D21B0
// FUNCTION: fn_06525
bool CNeoPackageItemMgr::LoadScript() {
  CLuaInstance script;
  script.SetGlobal("InsertPackage", CNeoPackageItemMgr::LuaInsertPackage);
  if (!script.LoadFile("LuaFiles514\\Lua Files\\ProbabilityInfo\\PackageItem.lub")) {
    return false;
  }

  lua_State* state = script.GetState();
  if (!state) {
    return false;
  }

  lua_getglobal(state, "main");
  if (lua_pcall(state, 0, 2, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(state, -1), "CNeoPackageItemMgr", MB_OK);
    return false;
  }

  if (lua_type(state, -2) != LUA_TBOOLEAN) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "1th argument must be boolean");
    return false;
  }

  if (!lua_isstring(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "2nd argument must be string");
    return false;
  }

  const bool success = lua_toboolean(state, -2) != 0;
  const std::string message = lua_tostring(state, -1);
  if (!success) {
    MessageBoxA(nullptr, lua_tostring(state, -1), "CNeoPackageItemMgr", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x006D24B0
// FUNCTION: fn_06526
__declspec(noinline) bool CNeoPackageItemMgr::HasPackage(int itemId) {
  const auto end = this->m_packages.end();
  int packageId = this->ResolvePackageId(itemId);

  return end != this->m_packages.find(packageId);
}

// OFFSET: 0x006D2990
// FUNCTION: fn_06530
int CNeoPackageItemMgr::LuaInsertPackage(lua_State* state) {
  if (!lua_isnumber(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 1st is must number");
    return 2;
  }

  if (!lua_isnumber(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 2nd is must number");
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 3rd is must number");
    return 2;
  }

  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 4th is must string");
    return 2;
  }

  if (!lua_isnumber(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argment 5th is must number");
    return 2;
  }

  const int packageId = static_cast<int>(lua_tonumber(state, 1));
  const double groupId = lua_tonumber(state, 2);
  const double itemId = lua_tonumber(state, 3);
  const std::string name = lua_tostring(state, 4);
  const int probability = static_cast<int>(lua_tonumber(state, 5));
  if (!CNeoPackageItemMgr::s_instance) {
    CNeoPackageItemMgr::s_instance = new (std::nothrow) CNeoPackageItemMgr;
  }

  CNeoPackageItemMgr* packageItemMgr = CNeoPackageItemMgr::s_instance;
  packageItemMgr->InsertPackage(packageId, static_cast<int>(groupId), static_cast<int>(itemId), name, probability);
  lua_pushboolean(state, 1);
  lua_pushstring(state, "good");
  return 2;
}

}
