#pragma once

#include "Contents/Tables/TableMng.h"
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>
#include "BasicExcel.hpp"

// OFFSET: 0x00C88D20
// FUNCTION: fn_20549
template <>
constexpr std::vector<YExcel::Worksheet, std::allocator<YExcel::Worksheet>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00CA3550
// FUNCTION: fn_20926
inline std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EntryQueueInfo *> > > >& std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,EntryQueueInfo *> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}
