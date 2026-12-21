#include "Contents/Items/NeoPackageItemMgr.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Script/LuaInstance.h"
extern "C" {
#include <lua.h>
}
#include <cstdlib>
#include <windows.h>

// GLOBAL: gl_24960
template <>
NEO_PACKAGEITEM::CPaidPackageItemMgr* Singleton<NEO_PACKAGEITEM::CPaidPackageItemMgr>::s_instance = nullptr;

namespace NEO_PACKAGEITEM {

// OFFSET: 0x006D2CB0
// FUNCTION: fn_06532
CPaidPackageItemMgr::CPaidPackageItemMgr() {
}

// OFFSET: 0x006D2D40
// FUNCTION: fn_49345
// OFFSET: 0x006D2DC0
// FUNCTION: fn_06535
CPaidPackageItemMgr::~CPaidPackageItemMgr() = default;

// OFFSET: 0x006D2D30
// FUNCTION: fn_06533
void CPaidPackageItemMgr::Init() {
}

// INLINED
inline CSelectPackageItemMgr* SelectPackageItemMgr() {
  if (!CSelectPackageItemMgr::s_instance) {
    CSelectPackageItemMgr::s_instance = new (std::nothrow) CSelectPackageItemMgr;
  }

  return CSelectPackageItemMgr::s_instance;
}

// OFFSET: 0x006D2E30
// FUNCTION: fn_06536
void CPaidPackageItemMgr::AddItem(int itemId) {
  if (this->m_items.end() != this->m_items.find(itemId)) {
    return;
  }

  if (std::optional<std::map<int, PackageGroup>*> package = CNeoPackageItemMgr::GetInstance()->FindPackage(itemId)) {
    this->m_items.insert(itemId);
    for (std::pair<const int, PackageGroup>& group : **package) {
      for (PackageEntry& entry : group.second.items) {
        this->AddItem(entry.itemId);
      }
    }
  }

  CSelectPackageItemMgr* selectPackages = SelectPackageItemMgr();
  std::map<int, std::map<int, SelectPackageTab>>::iterator selectPackage = selectPackages->m_packages.find(itemId);
  if (selectPackage == selectPackages->m_packages.end()) {
    return;
  }

  this->m_items.insert(itemId);
  for (std::pair<const int, SelectPackageTab>& tab : selectPackage->second) {
    std::optional<std::vector<ITEM_INFO>*> items = SelectPackageItemMgr()->FindItems(itemId, tab.first);
    if (items) {
      for (ITEM_INFO& item : **items) {
        this->AddItem(std::atoi(item.itemId.c_str()));
      }
    }
  }
}

// OFFSET: 0x006D3110
// FUNCTION: fn_06537
bool CPaidPackageItemMgr::LoadScript() {
  CLuaInstance script;
  script.SetGlobal("C_AddItemSold", CPaidPackageItemMgr::LuaAddItemSold);
  if (script.LoadFile("LuaFiles514\\Lua Files\\ProbabilityInfo\\SimpleCashShopScript.lub") == false) {
    return false;
  }

  lua_State* state = script.GetState();
  if (state) {
    lua_getfield(state, LUA_GLOBALSINDEX, "LoadItemSoldTbl");
    if (lua_pcall(state, 0, 0, 0) != 0) {
      MessageBoxA(nullptr, lua_tolstring(state, -1, nullptr), "CPaidItemMgr", 0);
    } else {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x006D3370
// FUNCTION: fn_06538
bool CPaidPackageItemMgr::IsPaidItem(int itemId) {
  if (this->m_items.end() != this->m_items.find(itemId) && CNeoPackageItemMgr::GetInstance()->HasPackage(itemId)) {
    return true;
  }

  return false;
}

// OFFSET: 0x006D3440
// FUNCTION: fn_06539
int CPaidPackageItemMgr::LuaAddItemSold(lua_State* L) {
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, "argment 1st is must number");
    return 2;
  }

  const int itemId = static_cast<int>(lua_tonumber(L, -1));
  if (!CPaidPackageItemMgr::s_instance) {
    CPaidPackageItemMgr::s_instance = new (std::nothrow) CPaidPackageItemMgr;
  }

  CPaidPackageItemMgr::s_instance->AddItem(itemId);
  return 2;
}

}
