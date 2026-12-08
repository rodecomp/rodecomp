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
