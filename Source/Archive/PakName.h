#ifndef RAGNAROK_SOURCE_ARCHIVE_PAKNAME_H
#define RAGNAROK_SOURCE_ARCHIVE_PAKNAME_H

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace myGPack {

  class PakName {
  public:
    PakName();
    explicit PakName(const char* name);
    __declspec(noinline) void Assign(const char* name);
    void UpdateHash();
    bool operator==(const PakName& other) const;
    bool operator!=(const PakName& other) const;
    bool operator<(const PakName& other) const;

    /* 0000 */ std::uint32_t m_hash;
    /* 0004 */ char m_name[252];
  };

  static_assert(sizeof(PakName) == 256);
  static_assert(offsetof(PakName, m_name) == 4);

}

#endif
