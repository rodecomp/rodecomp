#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <json/reader.h>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
extern template std::vector<std::string>::~vector();

template <>
// OFFSET: 0x005BB7C0
// FUNCTION: fn_48399
inline std::deque<Json::Value*>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}
template <>
// OFFSET: 0x005BB890
// FUNCTION: fn_48401
inline std::deque<Json::Reader::ErrorInfo>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}
// OFFSET: 0x005BBA20
// FUNCTION: fn_48400
template std::stack<Json::Value*>::~stack();
