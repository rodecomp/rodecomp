#pragma once

#include "Contents/Events/SpecialPopupMgr.h"
#include "Script/LuaFileOperations.h"
#include "Script/NLuaState.h"
extern "C" {
#include <lua.h>
#include <lualib.h>
}
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <new>
#include <windows.h>

#include <map>

template <>
// OFFSET: 0x007A7660
// FUNCTION: fn_09049
inline PopupData & std::map<int,PopupData,std::less<int>,std::allocator<std::pair<int const ,PopupData> > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template __declspec(noinline) std::string std::operator+(std::string&&, const char* const);
