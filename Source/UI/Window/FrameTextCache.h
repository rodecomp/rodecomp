#ifndef RAGNAROK_SOURCE_UI_WINDOW_FRAMETEXTCACHE_H
#define RAGNAROK_SOURCE_UI_WINDOW_FRAMETEXTCACHE_H

#include <cstddef>
#include <cstring>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <tuple>
#include <utility>
#include <vector>

using FrameTextKeyView = std::tuple<const char*, std::uint32_t, std::uint32_t>;
using FrameTextKey = std::tuple<std::string, std::uint32_t, std::uint32_t>;

struct FrameTextHash {
  std::size_t operator()(const FrameTextKey& key) const;
};
struct FrameTextSegment {
  int color = 0;
  std::string text;
};
using FrameTextLines = std::vector<std::vector<FrameTextSegment>>;
using FrameTextCache = std::unordered_map<FrameTextKey, FrameTextLines, FrameTextHash>;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(FrameTextKey) == 32);
static_assert(sizeof(FrameTextCache) == 32);
#endif

#endif
