#pragma once

#include <cstddef>
#include <string>

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);

#include <vector>
#include "UI/Events/UICheckAttendanceWnd.h"

template <>
// OFFSET: 0x007DC8F0
// FUNCTION: fn_09633
constexpr std::vector<AttendanceBanner>::~vector() noexcept {
  this->_Tidy();
}
