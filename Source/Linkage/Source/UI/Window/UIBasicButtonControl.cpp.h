#pragma once
#include "UI/Window/UIControl.h"

#include <map>

template <>
// OFFSET: 0x009E1B90
// FUNCTION: fn_14400
inline CResPtr<CBitmapRes> & std::map<int,CResPtr<CBitmapRes>,std::less<int>,std::allocator<std::pair<int const ,CResPtr<CBitmapRes> > > >::operator[](int const & _Keyval) {
  return _Try_emplace(_Keyval).first->_Myval.second;
}
