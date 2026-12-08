#pragma once

#include <string>
#include <vector>

class CSprRes;
template <>
// OFFSET: 0x00DB4FE0
// FUNCTION: fn_22657
constexpr auto std::vector<CSprRes *,std::allocator<CSprRes *> >::_Ufill(pointer _Dest, const size_type _Count, const value_type& _Val) -> pointer {
  return std::_Uninitialized_fill_n(_Dest, _Count, _Val, _Getal());
}

template void std::vector<std::string>::_Construct_n_copies_of_ty(const std::size_t, const std::_Value_init_tag&);
template std::vector<std::string>::vector(const std::size_t, const std::allocator<std::string>&);
template void std::vector<std::string>::_Buy_nonzero(const std::size_t);
template __forceinline void std::vector<std::string>::_Buy_raw(const std::size_t);
