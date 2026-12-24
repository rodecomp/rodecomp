#include "Utility/Math/Int64Math.h"

#include <algorithm>

// OFFSET: 0x0086BF00
// FUNCTION: fn_11017
std::int64_t MaxIntAndInt64(const int& value, const std::int64_t& other) {
  return std::max(static_cast<std::int64_t>(value), other);
}
