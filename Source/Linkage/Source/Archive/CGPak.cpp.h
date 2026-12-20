#pragma once
#include "Archive/GPakUpdate.h"

extern template void std::vector<std::uint8_t>::_Tidy() noexcept;
extern template std::vector<myGPack::PakEntry>::~vector() noexcept;

template <>
// OFFSET: 0x00E55780
// FUNCTION: fn_24307
std::set<myGPack::PakFreeBlock>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
