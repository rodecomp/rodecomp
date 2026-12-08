#pragma once

#include "Contents/Items/SelectPackageItemMgr.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Network/TextEncoding.h"
#include "Script/LuaInstance.h"
#include "UI/SelectPackageItemBox/SelectPackageItemBox.h"
#include "UI/Window/UIWindowMgr.h"
extern "C" {
#include <lua.h>
}
#include <cstdlib>
#include <new>
#include <windows.h>

#include <map>
#include <vector>

template <>
// OFFSET: 0x0061E8B0
// FUNCTION: fn_04441
inline SelectPackageTab & std::map<int,SelectPackageTab,std::less<int>,std::allocator<std::pair<int const ,SelectPackageTab> > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x0061F860
// FUNCTION: fn_04452
constexpr void std::vector<ITEM_INFO,std::allocator<ITEM_INFO> >::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();

  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));

    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
// OFFSET: 0x0061F910
// FUNCTION: fn_04453
constexpr auto std::vector<ITEM_INFO,std::allocator<ITEM_INFO> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template CSelectPackageItemMgr* Singleton<CSelectPackageItemMgr>::GetInstance();
