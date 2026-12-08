#pragma once

#include <format>
template <>
inline std::string std::format<const short&>(const std::_Fmt_string<const short&> _Fmt, const short& _Arg0);

template <>
// OFFSET: 0x009E71F0
// FUNCTION: fn_14475
inline std::string std::format<const short&>(const std::_Fmt_string<const short&> _Fmt, const short& _Arg0) {
  return std::vformat(_Fmt._Str, std::make_format_args(_Arg0));
}
