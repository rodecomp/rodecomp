#ifndef RAGNAROK_SOURCE_ARCHIVE_PAKREGISTRY_H
#define RAGNAROK_SOURCE_ARCHIVE_PAKREGISTRY_H

#include "Archive/GPak.h"
#include "Archive/MemMapPakFile.h"

#include <cstdint>
#include <list>
#include <span>
#include <utility>

class PakRegistry {
public:
  ~PakRegistry();
  bool Add(const char* filename);
  bool Exists(const char* filename, bool looseOnly) const;
  bool ExistsLoose(const char* filename) const;
  void* Read(const char* filename, std::uint32_t* size, bool option = false);
  __declspec(noinline) void* ReadArchive(const char* filename, std::uint32_t* size);
  void* ReadLooseResource(const char* filename, std::uint32_t* size);
  BOOL Free(void* buffer);
  void ApplyAuxiliary(std::span<const std::uint8_t> data);

private:
  /* 0000 */ std::list<std::pair<CMemMapPakFile*, CGPak*>> m_archives;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(PakRegistry) == 8);
#endif

extern PakRegistry g_pakRegistry;

#endif
