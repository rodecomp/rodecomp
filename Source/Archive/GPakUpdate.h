#ifndef RAGNAROK_SOURCE_ARCHIVE_GPAKUPDATE_H
#define RAGNAROK_SOURCE_ARCHIVE_GPAKUPDATE_H

#include "Archive/GPak.h"
#include "Archive/PakFile.h"
#include "Archive/PakName.h"

#include <cstddef>
#include <cstdint>
#include <list>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace myGPack {

  class CNotifier {
  public:
    // OFFSET: 0x00E55AC0
    // FUNCTION: fn_24309
    virtual ~CNotifier() {
    }

    virtual void Notify(std::uint64_t current, std::uint64_t total) {
    }
  };

  class CGPakRead : public CGPak {
  public:
    // OFFSET: 0x00E558C0
    // FUNCTION: fn_49286
    ~CGPakRead() override = default;
    bool ReadEntry(PakEntry* entry, void* buffer);
    void CollectNames(std::set<std::string>& names) const;
    std::uint8_t* DerivePakKey(const char* name, std::uint8_t* key);
  };

  struct PakFreeBlock : std::pair<std::uint32_t, std::uint64_t> {
    using std::pair<std::uint32_t, std::uint64_t>::pair;
  };

  static_assert(sizeof(PakFreeBlock) == 16);
  static_assert(offsetof(PakFreeBlock, second) == 8);

  class CGPakUpdate : public CGPakRead {
  public:
    CGPakUpdate();
    ~CGPakUpdate() override;

    bool Open(const char* filename);
    bool Commit(CNotifier* notifier);
    bool Rebuild(const char* filename, CNotifier* notifier);
    std::uint64_t GetFreeSize() const;
    void Close();

  protected:
    bool RemoveObsoleteEntries();
    void BuildFreeBlocks();
    std::uint64_t Allocate(std::uint32_t size);
    void CollectAuxiliary(std::vector<std::uint8_t>& output);
    bool CopyEntry(const PakName& name);
    bool StoreEntry(PakEntry& entry, const std::uint8_t* data);
    void AddSource(CGPakRead* source);

    /* 0148 */ std::list<CGPakRead*> m_sources;
    /* 0150 */ std::set<std::string> m_names;
    /* 0158 */ std::vector<PakEntry> m_added;
    /* 0164 */ std::set<PakFreeBlock> m_freeBlocks;
    /* 0170 */ CWritePakFile m_output;
    /* 0190 */ CNotifier m_notifier;
    /* 0194 */ std::vector<std::uint8_t> m_auxiliary;
  };

}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(myGPack::CGPakUpdate) == 416);
#endif

#endif
