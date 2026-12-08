#pragma once

#include <format>
template <>
inline std::string std::format<const int&>(const std::_Fmt_string<const int&> _Fmt, const int& _Arg0);

template <>
// OFFSET: 0x006301D0
// FUNCTION: fn_04650
inline std::string std::format<const int&>(const std::_Fmt_string<const int&> _Fmt, const int& _Arg0) {
  return std::vformat(_Fmt._Str, std::make_format_args(_Arg0));
}
