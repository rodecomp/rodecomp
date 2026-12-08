#pragma once

#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/CashEmotion/UICashEmotionPiece.h"

#include <fmt/core.h>
#include <string>
#include <vector>

template std::string fmt::format<int&, int&, int&, int&, int&>(
  fmt::format_string<int&, int&, int&, int&, int&>, int&, int&, int&, int&, int&
);
template std::string fmt::format<int&>(fmt::format_string<int&>, int&);
template std::vector<CashEmotionEntry>::~vector();
template void std::vector<CashEmotionEntry>::_Tidy() noexcept;

// OFFSET: 0x007C3E80
// FUNCTION: fn_09348
template <>
constexpr std::vector<UICashEmotionPiece *, std::allocator<UICashEmotionPiece *>>::~vector() noexcept {
  this->_Tidy();
}
