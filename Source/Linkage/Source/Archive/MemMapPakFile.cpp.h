#pragma once

#include <vector>
#include "Archive/MemMapPakFile.h"

extern template void std::vector<unsigned char>::resize(size_type);
template std::vector<std::uint8_t>::~vector() noexcept;

// OFFSET: 0x0057C380
// FUNCTION: fn_02602
template void std::vector<unsigned char>::_Clear_and_reserve_geometric(const std::size_t);
