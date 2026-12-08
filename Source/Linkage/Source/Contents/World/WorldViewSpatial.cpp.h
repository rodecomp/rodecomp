#pragma once

#include <list>
#include "Contents/World/WorldSpatialTree.h"

template <>
// OFFSET: 0x00ADCB60
// FUNCTION: fn_17934
inline void std::list<WorldSpatialTree *,std::allocator<WorldSpatialTree *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}
