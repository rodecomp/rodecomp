#ifndef RAGNAROK_SOURCE_ARCHIVE_PAKUSEDBLOCK_H
#define RAGNAROK_SOURCE_ARCHIVE_PAKUSEDBLOCK_H

#include <cstdint>
#include <utility>

namespace {
  using PakUsedBlock = std::pair<std::uint64_t, std::uint32_t>;

  static_assert(sizeof(PakUsedBlock) == 16);
}

#endif
