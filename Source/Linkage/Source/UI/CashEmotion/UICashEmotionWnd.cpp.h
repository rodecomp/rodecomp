#pragma once

#include "Contents/CashEmotion/CashEmotionMgr.h"

#include <fmt/core.h>
#include <string>
#include <vector>

template __declspec(noinline) std::string fmt::format<int&, int&, int&, int&, int&>(
  fmt::format_string<int&, int&, int&, int&, int&>, int&, int&, int&, int&, int&
);
template __forceinline std::string fmt::format<int&>(fmt::format_string<int&>, int&);
template __forceinline std::vector<CashEmotionEntry>::~vector();
template __forceinline void std::vector<CashEmotionEntry>::_Tidy() noexcept;
