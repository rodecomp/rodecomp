#pragma once

#include <vector>

class UITextButton;

extern template void std::vector<UITextButton*>::_Tidy() noexcept;
template UITextButton** std::allocator<UITextButton*>::allocate(const std::size_t);
template void std::vector<UITextButton*>::_Change_array(UITextButton** const, const std::size_t, const std::size_t);
template std::pair<int, int>* std::allocator<std::pair<int, int>>::allocate(const std::size_t);

template <>
// INLINED
constexpr void std::vector<std::pair<int, int>>::_Buy_raw(const std::size_t _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  std::pair<int, int>*& _Myfirst = _My_data._Myfirst;
  std::pair<int, int>*& _Mylast = _My_data._Mylast;
  std::pair<int, int>*& _Myend = _My_data._Myend;

  const auto _Newvec = static_cast<std::pair<int, int>*>(std::_Allocate<std::_New_alignof<std::pair<int, int>>>(
    std::_Get_size_of_n<sizeof(std::pair<int, int>)>(_Newcapacity)));
  _Myfirst = _Newvec;
  _Mylast = _Newvec;
  _Myend = _Newvec + _Newcapacity;
}

template <>
// OFFSET: 0x0086FC90
// FUNCTION: fn_11093
constexpr std::vector<UITextButton*>::~vector() noexcept {
  this->_Tidy();
}
