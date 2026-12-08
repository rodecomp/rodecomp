#pragma once
namespace YExcel { struct LargeString; class BasicExcelCell; }
#include <xmemory>
template <>
constexpr void std::_Destroy_range<std::allocator<YExcel::LargeString> >(YExcel::LargeString* _First, YExcel::LargeString* const _Last, std::allocator<YExcel::LargeString>& _Al) noexcept;
#include <xmemory>
template <>
constexpr void std::_Destroy_range<std::allocator<YExcel::BasicExcelCell> >(YExcel::BasicExcelCell* _First, YExcel::BasicExcelCell* const _Last, std::allocator<YExcel::BasicExcelCell>& _Al) noexcept;

#pragma once

#include <vector>
template <>
constexpr std::vector<char,std::allocator<char> >::vector(const size_type _Count, const std::allocator<char>& _Al);

#include "BasicExcel.hpp"

template <>
// OFFSET: 0x00C88C50
// FUNCTION: fn_20548
constexpr std::vector<YExcel::BasicExcelWorksheet,std::allocator<YExcel::BasicExcelWorksheet> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00CA0430
// FUNCTION: fn_20819
constexpr void std::vector<YExcel::Worksheet::CellTable::RowBlock::CellBlock,std::allocator<YExcel::Worksheet::CellTable::RowBlock::CellBlock> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);

  const pointer _Newvec = _Getal().allocate(_Newcapacity);

  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}

template <>
// OFFSET: 0x00CA04F0
// FUNCTION: fn_20820
constexpr void std::vector<YExcel::Worksheet::CellTable::RowBlock,std::allocator<YExcel::Worksheet::CellTable::RowBlock> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);

  const pointer _Newvec = _Getal().allocate(_Newcapacity);

  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}

template <>
// OFFSET: 0x00CA05B0
// FUNCTION: fn_20821
constexpr void std::vector<YExcel::BasicExcelWorksheet,std::allocator<YExcel::BasicExcelWorksheet> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);

  const pointer _Newvec = _Getal().allocate(_Newcapacity);

  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}

template <>
// OFFSET: 0x00CA0D60
// FUNCTION: fn_20832
constexpr void std::vector<YExcel::Worksheet::CellTable::RowBlock::CellBlock::MulRK::XFRK,std::allocator<YExcel::Worksheet::CellTable::RowBlock::CellBlock::MulRK::XFRK> >::_Tidy() noexcept {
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
// OFFSET: 0x00CA0DF0
// FUNCTION: fn_20833
constexpr void std::vector<std::vector<YExcel::BasicExcelCell,std::allocator<YExcel::BasicExcelCell> >,std::allocator<std::vector<YExcel::BasicExcelCell,std::allocator<YExcel::BasicExcelCell> > > >::_Tidy() noexcept {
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
// OFFSET: 0x00CA0F60
// FUNCTION: fn_20835
constexpr auto std::vector<YExcel::Workbook::BoundSheet,std::allocator<YExcel::Workbook::BoundSheet> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x00CA0FE0
// FUNCTION: fn_20836
constexpr auto std::vector<YExcel::Workbook::Font,std::allocator<YExcel::Workbook::Font> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x00CA1060
// FUNCTION: fn_20837
constexpr auto std::vector<YExcel::LargeString,std::allocator<YExcel::LargeString> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x00CA11A0
// FUNCTION: fn_20839
constexpr auto std::vector<YExcel::Workbook::Style,std::allocator<YExcel::Workbook::Style> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x00CA1220
// FUNCTION: fn_20840
constexpr auto std::vector<YExcel::Workbook::XF,std::allocator<YExcel::Workbook::XF> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x00CA1350
// FUNCTION: fn_20843
constexpr auto std::vector<YExcel::BasicExcelCell,std::allocator<YExcel::BasicExcelCell> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
// OFFSET: 0x00CA1480
// FUNCTION: fn_20845
constexpr auto std::vector<wchar_t,std::allocator<wchar_t> >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer {
  return std::_Uninitialized_fill_n(_Dest, _Count, _Val, _Getal());
}

template <>
// OFFSET: 0x00CA2980
// FUNCTION: fn_20912
constexpr auto std::vector<char,std::allocator<char> >::insert(const_iterator _Where, const char& _Val) -> iterator {
  return emplace(_Where, _Val);
}

template <>
// OFFSET: 0x00CA2C20
// FUNCTION: fn_20914
constexpr auto std::vector<YExcel::BasicExcelWorksheet,std::allocator<YExcel::BasicExcelWorksheet> >::insert(const_iterator _Where, YExcel::BasicExcelWorksheet&& _Val) -> iterator {
  return emplace(_Where, std::move(_Val));
}

template <>
// OFFSET: 0x00CA2F30
// FUNCTION: fn_20916
constexpr void std::vector<short,std::allocator<short> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

template <>
// OFFSET: 0x00CA3000
// FUNCTION: fn_20918
constexpr void std::vector<unsigned long,std::allocator<unsigned long> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

template <>
// OFFSET: 0x00CA3070
// FUNCTION: fn_20919
constexpr void std::vector<YExcel::Worksheet::CellTable::RowBlock::CellBlock::MulRK::XFRK,std::allocator<YExcel::Worksheet::CellTable::RowBlock::CellBlock::MulRK::XFRK> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

template <>
// OFFSET: 0x00CA30E0
// FUNCTION: fn_20920
constexpr void std::vector<std::vector<YExcel::BasicExcelCell,std::allocator<YExcel::BasicExcelCell> >,std::allocator<std::vector<YExcel::BasicExcelCell,std::allocator<YExcel::BasicExcelCell> > > >::resize(const size_type _Newsize, const std::vector<YExcel::BasicExcelCell,std::allocator<YExcel::BasicExcelCell> >& _Val) {
  _Resize(_Newsize, _Val);
}

template <>
// OFFSET: 0x00CA3190
// FUNCTION: fn_20921
constexpr void std::vector<YExcel::Worksheet,std::allocator<YExcel::Worksheet> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

template <>
// OFFSET: 0x00CA3240
// FUNCTION: fn_20922
constexpr void std::vector<wchar_t,std::allocator<wchar_t> >::resize(const size_type _Newsize) {
  _Resize(_Newsize, std::_Value_init_tag{});
}

template <>
// OFFSET: 0x00C834B0
// FUNCTION: fn_20488
constexpr std::vector<char,std::allocator<char> >::vector(const size_type _Count, const std::allocator<char>& _Al)
  : _Mypair(std::_One_then_variadic_args_t{}, _Al) {
  _Construct_n_copies_of_ty(_Count, std::_Value_init_tag{});
}

template <>
// OFFSET: 0x00C7F6D0
// FUNCTION: fn_20436
constexpr void std::_Destroy_range<std::allocator<YExcel::LargeString> >(YExcel::LargeString* _First, YExcel::LargeString* const _Last, std::allocator<YExcel::LargeString>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<YExcel::LargeString>>::destroy(_Al, std::_Unfancy(_First));
  }
}

template <>
// OFFSET: 0x00C7F740
// FUNCTION: fn_20437
constexpr void std::_Destroy_range<std::allocator<YExcel::BasicExcelCell> >(YExcel::BasicExcelCell* _First, YExcel::BasicExcelCell* const _Last, std::allocator<YExcel::BasicExcelCell>& _Al) noexcept {
  for (; _First != _Last; ++_First) {
    std::allocator_traits<std::allocator<YExcel::BasicExcelCell>>::destroy(_Al, std::_Unfancy(_First));
  }
}
