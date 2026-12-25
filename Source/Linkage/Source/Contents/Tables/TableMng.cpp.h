#pragma once

#include "Contents/Tables/TableMng.h"
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>
#include "BasicExcel.hpp"

template <>
// OFFSET: 0x00CA0670
// FUNCTION: fn_20822
constexpr void std::vector<short,std::allocator<short> >::_Tidy() noexcept {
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
// OFFSET: 0x00CA0B30
// FUNCTION: fn_20829
constexpr void std::vector<YExcel::Worksheet::CellTable::RowBlock,std::allocator<YExcel::Worksheet::CellTable::RowBlock> >::_Tidy() noexcept {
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

template __declspec(noinline) void std::_Destroy_range<std::allocator<YExcel::BasicExcelCell>>(YExcel::BasicExcelCell*, YExcel::BasicExcelCell* const, std::allocator<YExcel::BasicExcelCell>&) noexcept;

template <>
// OFFSET: 0x00CA0EB0
// FUNCTION: fn_20834
constexpr void std::vector<YExcel::BasicExcelCell,std::allocator<YExcel::BasicExcelCell> >::_Tidy() noexcept {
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

template __declspec(noinline) void std::vector<YExcel::BasicExcelCell>::_Tidy() noexcept;
template __declspec(noinline) void std::vector<std::vector<YExcel::BasicExcelCell>>::_Tidy() noexcept;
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
#include <map>

// OFFSET: 0x00CA4AE0
// FUNCTION: fn_20939
template void std::map<unsigned int, EntryQueueInfo*>::_Mybase::clear() noexcept;

// OFFSET: 0x00BA1A20
// FUNCTION: fn_19656
template void std::map<unsigned int, EntryQueueInfo*>::_Mybase::_Scary_val::_Erase_tree<std::map<unsigned int, EntryQueueInfo*>::_Mybase::_Alnode>(std::map<unsigned int, EntryQueueInfo*>::_Mybase::_Alnode&, std::map<unsigned int, EntryQueueInfo*>::_Mybase::_Nodeptr) noexcept;
