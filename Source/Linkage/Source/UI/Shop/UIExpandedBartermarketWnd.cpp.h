#pragma once

#include "UI/Shop/UIBartermarketWnd.h"
#include "Render/Text/FontCache.h"
#include <format>

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);
extern template std::vector<int>::vector(const std::vector<int>&);
extern template std::vector<const char*>::vector(const std::vector<const char*>&);
template std::map<int, int>::map(const std::map<int, int>&);
template std::vector<int>::~vector() noexcept;
template std::vector<const char*>::~vector() noexcept;
template std::pair<bool, BarterMarketItem> std::make_pair<bool, BarterMarketItem&>(bool&&, BarterMarketItem&);
template std::pair<bool, BarterMarketEntry> std::make_pair<bool, BarterMarketEntry&>(bool&&, BarterMarketEntry&);


template <>
// OFFSET: 0x00849F80
// FUNCTION: fn_10601
constexpr void std::vector<BarterMarketEntry,std::allocator<BarterMarketEntry> >::_Tidy() noexcept {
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
// OFFSET: 0x0084A040
// FUNCTION: fn_10602
inline auto std::list<BarterMarketEntry,std::allocator<BarterMarketEntry> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}
