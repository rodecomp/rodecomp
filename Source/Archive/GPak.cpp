#include "Archive/GPak.h"
#include "Archive/GPakEx.h"
#include "Archive/PakCrypter.h"
#include "Archive/PakDecryptBodies.h"
#include "Archive/GPakUpdate.h"
#include "Archive/PakAuxiliary.h"
#include "Archive/PakCipher.h"
#include "Security/ThemidaMgr.h"
#include "Utility/AES.h"
#include "Utility/Cipher/AES.h"
#include "Utility/Hash/SHA3.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Compression.h"
#include "Utility/Hash/XxHash32.h"
#include "Utility/Random/RandomBytes.h"
#include "Utility/Hash/XxHash3.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <emmintrin.h>
#include <functional>
#include <intrin.h>
#include <random>
#include <span>
#include <unordered_map>
#include <vector>
#include <xhash>
#include <zlib.h>

namespace {

#pragma pack(push, 1)

  struct PakHeaderFile {
    /* 0000 */ char signature[16];
    /* 0010 */ std::uint8_t padding_0010[14];
    /* 001E */ std::uint32_t tableOffset;
    /* 0022 */ std::uint32_t seed;
    /* 0026 */ std::uint32_t entryCount;
    /* 002A */ std::uint32_t version;
  };

  struct PakFileHeader {
    /* 0000 */ char signature[16];
    /* 0010 */ std::uint8_t padding_0010[14];
    /* 001E */ std::uint64_t tableOffset;
    /* 0026 */ std::uint32_t entryCount;
    /* 002A */ std::uint32_t version;
  };

  struct PakTableFile {
    /* 0000 */ std::uint32_t compressedSize;
    /* 0004 */ std::uint32_t originalSize;
  };

  struct PakTableFileV3 {
    /* 0000 */ std::uint32_t auxiliarySize;
    /* 0004 */ std::uint32_t compressedSize;
    /* 0008 */ std::uint32_t originalSize;
  };

  struct PakEntryFile {
    /* 0000 */ std::uint32_t compressedSize;
    /* 0004 */ std::uint32_t alignedSize;
    /* 0008 */ std::uint32_t originalSize;
    /* 000C */ std::uint8_t flags;
    /* 000D */ std::uint32_t dataOffset;
  };

  struct PakEntryFileV3 {
    /* 0000 */ std::uint32_t compressedSize;
    /* 0004 */ std::uint32_t alignedSize;
    /* 0008 */ std::uint32_t originalSize;
    /* 000C */ std::uint8_t flags;
    /* 000D */ std::uint64_t dataOffset;
  };

#pragma pack(pop)

  static_assert(sizeof(PakHeaderFile) == 46);
  static_assert(offsetof(PakHeaderFile, tableOffset) == 30);
  static_assert(offsetof(PakHeaderFile, seed) == 34);
  static_assert(offsetof(PakHeaderFile, entryCount) == 38);
  static_assert(offsetof(PakHeaderFile, version) == 42);
  static_assert(sizeof(PakFileHeader) == 46);
  static_assert(offsetof(PakFileHeader, tableOffset) == 30);
  static_assert(offsetof(PakFileHeader, entryCount) == 38);
  static_assert(offsetof(PakFileHeader, version) == 42);
  static_assert(sizeof(PakTableFile) == 8);
  static_assert(offsetof(PakTableFile, originalSize) == 4);
  static_assert(sizeof(PakTableFileV3) == 12);
  static_assert(offsetof(PakTableFileV3, compressedSize) == 4);
  static_assert(offsetof(PakTableFileV3, originalSize) == 8);
  static_assert(sizeof(PakEntryFile) == 17);
  static_assert(offsetof(PakEntryFile, flags) == 12);
  static_assert(offsetof(PakEntryFile, dataOffset) == 13);
  static_assert(sizeof(PakEntryFileV3) == 21);
  static_assert(offsetof(PakEntryFileV3, flags) == 12);
  static_assert(offsetof(PakEntryFileV3, dataOffset) == 13);
}

template <>
// INLINED
inline void PakHashOf<PakDecryptFunctionMap>::clear() noexcept {
  const auto _Oldsize = _List._Mypair._Myval2._Mysize;
  if (_Oldsize == 0) {
    return;
  }

  if constexpr (std::_Nothrow_hash<PakTraitsOf<PakDecryptFunctionMap>, key_type>) {
    if (bucket_count() / 8 > _Oldsize) {
      const auto _Head = _List._Mypair._Myval2._Myhead;
      _Unchecked_erase(_Head->_Next, _Head);
      return;
    }
  }

  _List.clear();
  std::fill(_Vec._Mypair._Myval2._Myfirst, _Vec._Mypair._Myval2._Mylast, _Unchecked_end());
}

// OFFSET: 0x0064AD90
// FUNCTION: fn_52934
template PakHashOf<PakCrypterMap>::_Clear_guard::~_Clear_guard();

// OFFSET: 0x0064ADA0
// FUNCTION: fn_52736
template PakHashOf<PakDecryptFunctionMap>::_Clear_guard::~_Clear_guard();

// OFFSET: 0x00657810
// FUNCTION: fn_52931
template PakHashOf<PakArchiveKeyMap>::_Clear_guard::~_Clear_guard();

// OFFSET: 0x00AEB6F0
// FUNCTION: fn_52437
char CGPak::SwapNibbles(char c) {
  char result = (c >> 4) & 0x0F;
  result |= c << 4;
  return result;
}

// OFFSET: 0x00AEBC00
// FUNCTION: fn_18130
void CGPak::Reset() {
  this->Clear();
}

// INLINED
inline void CGPak::Clear() {
  this->m_entries.clear();
  this->m_file = nullptr;
  this->m_version = 0;
  this->m_entryCount = 0;
  this->m_tableOffset = 0;
  this->m_tableSize = 0;
  this->m_scratch.clear();
}

// OFFSET: 0x00AEBD20
// FUNCTION: fn_51914
void CGPak::ModifyString(char* dest, const char* src) {
  this->ModifyString(dest, src, static_cast<std::int32_t>(std::strlen(src) + 1));
}

// OFFSET: 0x00AEBD70
// FUNCTION: fn_51919
void CGPak::ModifyString(char* dest, const char* src, std::int32_t size) {
  for (std::int32_t i = 0; i < size; ++i) {
    dest[i] = this->SwapNibbles(src[i]);
  }
}

// OFFSET: 0x00AEBDB0
// FUNCTION: fn_18132
bool CGPak::Open(CPakFile* file) {
  if (!file) {
    return false;
  }

  this->m_file = file;
  const std::uint8_t* bytes = file->Read(0, sizeof(PakHeaderFile));
  // GLOBAL: gl_25504
  EncryptedName<14, 0x050505679903579BULL>& eventHorizon = OBFUSCATE_STRING("Event Horizon", 0x050505679903579BULL);
  if (std::memcmp(bytes, eventHorizon.Text(), 14) == 0) {
    const PakFileHeader* header = reinterpret_cast<const PakFileHeader*>(bytes);
    this->m_version = header->version;
    this->m_entryCount = header->entryCount;
    this->m_tableOffset = header->tableOffset + sizeof(PakFileHeader);
  } else {
    // GLOBAL: gl_25505
    EncryptedName<16, 0x83EFBFBB37EDBDBDULL>& masterOfMagic = OBFUSCATE_STRING("Master of Magic", 0x83EFBFBB37EDBDBDULL);
    if (std::memcmp(bytes, masterOfMagic.Text(), 16) != 0) {
      return false;
    }

    const PakHeaderFile* header = reinterpret_cast<const PakHeaderFile*>(bytes);
    this->m_version = header->version;
    this->m_entryCount = header->entryCount - header->seed - 7;
    this->m_tableOffset = static_cast<std::uint64_t>(header->tableOffset) + sizeof(PakHeaderFile);
  }

  bool loaded = false;
  const std::uint32_t version = this->m_version & 0xFF00;
  if (version == 0x100) {
    loaded = this->ReadTableV1();
  } else if (version == 0x200) {
    loaded = this->ReadTableV2();
  } else if (version == 0x300) {
    loaded = this->ReadTableV3();
  }

  if (loaded == true) {
    return true;
  }

  this->Clear();
  return false;
}

// STRING: st_14036
char g_specialPakExtensions[4][5] = {".gnd", ".gat", ".act", ".str"};

// OFFSET: 0x00AEBC40
// FUNCTION: fn_49237
bool CGPak::IsNeverEncrypt(const char* fileName) {
  fileName = std::strrchr(fileName, '.');
  if (fileName) {
    for (const char* extension : g_specialPakExtensions) {
      if (_stricmp(fileName, extension) == 0) {
        return true;
      }
    }
  }

  return false;
}

// OFFSET: 0x00AEC050
// FUNCTION: fn_18133
bool CGPak::ReadTableV1() {
  this->m_tableSize = static_cast<std::uint32_t>(this->m_file->GetSize()) - static_cast<std::uint32_t>(this->m_tableOffset);
  const std::uint8_t* cursor = this->m_file->Read(this->m_tableOffset, this->m_tableSize);
  this->m_entries.resize(this->m_entryCount);
  std::uint32_t maximum = 0;

  for (std::uint32_t i = 0; i < this->m_entryCount; ++i) {
    std::int32_t length = *reinterpret_cast<const std::uint32_t*>(cursor);
    cursor += sizeof(std::uint32_t);
    char name[256];
    if (this->m_version < 0x101) {
      this->ModifyString(name, reinterpret_cast<const char*>(cursor));
    } else if (this->m_version <= 0x103) {
      std::int32_t number;
      int decodedLength;
      char decoded[256];
      std::uint8_t key[8];
      char digits[20];
      cursor += 2;
      this->ModifyString(name, reinterpret_cast<const char*>(cursor), length - 6);
      if (this->m_version == 0x101) {
        number = 95000 - i * 2 + 1;
      } else {
        number = 95000 - ((i * 5 + 1) / 2) * 3 + 7;
      }

      if (number < 10000) {
        number += 85000;
      }

      _itoa(number, digits, 10);
      std::memcpy(key + 2, digits, 5);
      key[0] = 'P';
      key[1] = 'r';
      key[7] = 'e';

      myGPack::PakCipher cipher(key);
      cipher.Decode(reinterpret_cast<const std::uint8_t*>(name), length - 6, reinterpret_cast<std::uint8_t*>(decoded), &decodedLength, 1);
      std::strcpy(name, decoded);
      length -= 2;
    } else {
      return false;
    }

    cursor += length;

    const PakEntryFile* fileEntry = reinterpret_cast<const PakEntryFile*>(cursor);
    cursor += sizeof(PakEntryFile);
    myGPack::PakEntry& entry = this->m_entries[i];
    entry.compressedSize = fileEntry->compressedSize - (fileEntry->originalSize + 715);
    entry.alignedSize = fileEntry->alignedSize - 37579;
    entry.originalSize = fileEntry->originalSize;
    entry.flags = fileEntry->flags;
    entry.dataOffset = fileEntry->dataOffset;
    entry.name.Assign(name);
    if (this->IsNeverEncrypt(name)) {
      entry.flags |= 4;
    } else {
      entry.flags |= 2;
    }

    maximum = std::max(maximum, entry.alignedSize);
  }

  std::sort(this->m_entries.begin(), this->m_entries.end(), myGPack::PakEntryNameLess());
  this->m_scratch.resize(maximum);
  return true;
}

// OFFSET: 0x00AEC420
// FUNCTION: fn_18134
bool CGPak::ReadTableV2() {
  PakTableFile table;
  std::memcpy(&table, this->m_file->Read(this->m_tableOffset, sizeof(table)), sizeof(table));
  this->m_tableSize = table.compressedSize + sizeof(table);
  const std::uint8_t* source = this->m_file->Read(this->m_tableOffset + sizeof(table), table.compressedSize);
  uLongf length = table.originalSize + 8;
  std::vector<std::uint8_t> decoded(length);
  if (uncompress(decoded.empty() ? nullptr : &decoded[0], &length, source, table.compressedSize) != Z_OK) {
    return false;
  }

  const std::uint8_t* cursor = decoded.empty() ? nullptr : &decoded[0];
  this->m_entries.resize(this->m_entryCount);
  std::uint32_t maximum = 0;

  for (std::uint32_t i = 0; i < this->m_entryCount; ++i) {
    const char* name = reinterpret_cast<const char*>(cursor);
    cursor += std::strlen(name);
    const PakEntryFile* fileEntry = reinterpret_cast<const PakEntryFile*>(cursor + 1);
    cursor += sizeof(PakEntryFile) + 1;
    myGPack::PakEntry& entry = this->m_entries[i];
    entry.compressedSize = fileEntry->compressedSize;
    entry.alignedSize = fileEntry->alignedSize;
    entry.originalSize = fileEntry->originalSize;
    entry.flags = fileEntry->flags;
    entry.dataOffset = fileEntry->dataOffset;
    entry.name.Assign(name);
    maximum = std::max(maximum, entry.alignedSize);
  }

  std::sort(this->m_entries.begin(), this->m_entries.end(), myGPack::PakEntryNameLess());
  this->m_scratch.resize(maximum);
  return true;
}

// OFFSET: 0x00AEC620
// FUNCTION: fn_18135
bool CGPak::ReadTableV3() {
  PakTableFileV3 table;
  std::memcpy(&table, this->m_file->Read(this->m_tableOffset, sizeof(table)), sizeof(table));
  this->m_tableSize = table.auxiliarySize + table.compressedSize + sizeof(table);
  const std::uint8_t* source = this->m_file->Read(this->m_tableOffset + sizeof(table), table.compressedSize);
  uLongf length = table.originalSize + 8;
  std::vector<std::uint8_t> decoded(length);
  if (uncompress(decoded.data(), &length, source, table.compressedSize) != Z_OK) {
    return false;
  }

  const std::uint8_t* cursor = decoded.data();
  this->m_entries.resize(this->m_entryCount);
  std::uint32_t maximum = 0;

  for (std::uint32_t i = 0; i < this->m_entryCount; ++i) {
    const char* name = reinterpret_cast<const char*>(cursor);
    cursor += std::strlen(name) + 1;
    const PakEntryFileV3* fileEntry = reinterpret_cast<const PakEntryFileV3*>(cursor);
    cursor += sizeof(PakEntryFileV3);
    myGPack::PakEntry& entry = this->m_entries[i];
    entry.compressedSize = fileEntry->compressedSize;
    entry.alignedSize = fileEntry->alignedSize;
    entry.originalSize = fileEntry->originalSize;
    entry.flags = fileEntry->flags;
    entry.dataOffset = fileEntry->dataOffset;
    entry.name.Assign(name);
    maximum = std::max(maximum, entry.alignedSize);
  }

  std::sort(this->m_entries.begin(), this->m_entries.end(), myGPack::PakEntryNameLess());
  this->m_scratch.resize(maximum);
  return true;
}

// OFFSET: 0x00AEBA30
// FUNCTION: fn_18128
bool CGPak::Find(const myGPack::PakName& name, myGPack::PakEntry* entry) const {
  auto found = std::lower_bound(this->m_entries.begin(), this->m_entries.end(), name, [](const myGPack::PakEntry& candidate, const myGPack::PakName& key) {
    return candidate.name < key;
  });
  if (found == this->m_entries.end() || found->name != name) {
    return false;
  }

  if (entry) {
    std::memcpy(entry, &*found, sizeof(*entry));
  }

  return true;
}

// OFFSET: 0x00AEBAE0
// FUNCTION: fn_18129
void CGPak::ReadAuxiliary(std::vector<std::uint8_t>& output, std::int64_t* identifier) {
  if (identifier) {
    *identifier = -1;
  }

  output.resize(0);
  std::uint32_t size;
  std::uint64_t offset;
  const std::uint32_t format = this->m_version & 0xFF00;

  if (format == 0x100) {
    return;
  } else if (format == 0x200) {
    if (this->m_version < 0x201) {
      return;
    }

    std::memcpy(&size, this->m_file->Read(this->m_tableOffset - sizeof(size), sizeof(size)), sizeof(size));
    offset = this->m_tableOffset - size - sizeof(size);
  } else if (format == 0x300) {
    const PakTableFileV3* table = reinterpret_cast<const PakTableFileV3*>(this->m_file->Read(this->m_tableOffset, sizeof(PakTableFileV3)));
    size = table->auxiliarySize;
    offset = this->m_tableOffset + table->compressedSize + sizeof(PakTableFileV3);
  } else {
    return;
  }

  if (!size) {
    return;
  }

  const std::uint8_t* data = this->m_file->Read(offset, size);
  output.resize(size);
  std::memcpy(output.data(), data, size);
  if (identifier) {
    *identifier = ReadAuxiliaryIdentifier(output);
  }
}

namespace {

  // INLINED
  inline std::uint32_t GetWordBigEndian(const std::uint8_t* bytes) {
    return (static_cast<std::uint32_t>(bytes[0]) << 24) | (static_cast<std::uint32_t>(bytes[1]) << 16) | (static_cast<std::uint32_t>(bytes[2]) << 8) | bytes[3];
  }

  // INLINED
  inline std::uint32_t ByteSwapWord(std::uint32_t value) {
    return _byteswap_ulong(value);
  }

  // INLINED
  inline std::uint16_t ByteSwapWord(std::uint16_t value) {
    return _byteswap_ushort(value);
  }

  template <class T, bool BigEndian> class BlockGetter {
  public:
    // INLINED
    explicit BlockGetter(const std::uint8_t* block) : m_block(block) {
    }

    // INLINED
    template <class U> BlockGetter& operator()(U& value) {
      T word = 0;
      if (this->m_block) {
        word = *reinterpret_cast<const T*>(this->m_block);
      }
      if (BigEndian) {
        word = ByteSwapWord(word);
      }
      value = word;
      this->m_block += sizeof(T);
      return *this;
    }

    const std::uint8_t* m_block;
  };

  template <class T, bool BigEndian> class BlockPutter {
  public:
    // INLINED
    BlockPutter(const std::uint8_t* xorBlock, std::uint8_t* outBlock) : m_xorBlock(xorBlock), m_outBlock(outBlock) {
    }

    // INLINED
    template <class U> BlockPutter& operator()(U value) {
      T word = static_cast<T>(value);
      if (BigEndian) {
        word = ByteSwapWord(word);
      }
      if (this->m_xorBlock) {
        word ^= *reinterpret_cast<const T*>(this->m_xorBlock);
      }
      if (this->m_outBlock) {
        *reinterpret_cast<T*>(this->m_outBlock) = word;
      }
      this->m_xorBlock = GPakEx::PtrAdd(this->m_xorBlock, sizeof(T));
      this->m_outBlock += sizeof(T);
      return *this;
    }

    const std::uint8_t* m_xorBlock;
    std::uint8_t* m_outBlock;
  };

  // INLINED
  inline std::uint32_t GostF(std::uint32_t value) {
    using GPakEx::GOST;
    return GOST::Base::s_sTable[3][value >> 24] ^ GOST::Base::s_sTable[2][(value >> 16) & 0xFF] ^ GOST::Base::s_sTable[1][(value >> 8) & 0xFF] ^
           GOST::Base::s_sTable[0][value & 0xFF];
  }

  // INLINED
  inline void IdeaMul(std::uint32_t& a, std::uint32_t b) {
    std::uint32_t product = (a & 0xFFFF) * b;
    if (product) {
      product = (product & 0xFFFF) - (product >> 16);
      a = product - (product >> 16);
    } else {
      a = 1 - a - b;
    }
  }

  // INLINED
  inline std::uint16_t IdeaAddInv(std::uint16_t x) {
    return static_cast<std::uint16_t>(0 - x);
  }

  // INLINED
  __forceinline void ThreeWayTheta(std::uint32_t& a0, std::uint32_t& a1, std::uint32_t& a2) {
    std::uint32_t c = a0 ^ a1 ^ a2;
    c = _rotl(c, 16) ^ _rotl(c, 8);
    const std::uint32_t b0 = (a0 << 24) ^ (a2 >> 8) ^ (a1 << 8) ^ (a0 >> 24);
    const std::uint32_t b1 = (a1 << 24) ^ (a0 >> 8) ^ (a2 << 8) ^ (a1 >> 24);
    a0 ^= c ^ b0;
    a1 ^= c ^ b1;
    a2 ^= c ^ (b0 >> 16) ^ (b1 << 16);
  }

  // INLINED
  __forceinline void ThreeWayPiGammaPi(std::uint32_t& a0, std::uint32_t& a1, std::uint32_t& a2) {
    const std::uint32_t b2 = _rotl(a2, 1);
    const std::uint32_t b0 = _rotl(a0, 22);
    a0 = _rotl(b0 ^ (a1 | ~b2), 1);
    a2 = _rotl(b2 ^ (b0 | ~a1), 22);
    a1 ^= b2 | ~b0;
  }

  // INLINED
  __forceinline std::uint32_t ThreeWayReverseBits(std::uint32_t a) {
    a = ((a & 0xAAAAAAAA) >> 1) | ((a & 0x55555555) << 1);
    a = ((a & 0xCCCCCCCC) >> 2) | ((a & 0x33333333) << 2);
    return ((a & 0xF0F0F0F0) >> 4) | ((a & 0x0F0F0F0F) << 4);
  }

  // INLINED
  __forceinline void ThreeWayMu(std::uint32_t& a0, std::uint32_t& a1, std::uint32_t& a2) {
    a1 = ThreeWayReverseBits(a1);
    const std::uint32_t t = ThreeWayReverseBits(a0);
    a0 = ThreeWayReverseBits(a2);
    a2 = t;
  }

}

unsigned int IdeaMulInv(unsigned int x);
// GLOBAL: gl_25481
const std::uint8_t GPakEx::GOST::Base::s_sbox[8][16] = {
  {11, 4, 12, 7, 12, 0, 9, 13, 3, 14, 11, 11, 9, 8, 0, 4}, {12, 1, 4, 5, 14, 3, 4, 12, 7, 4, 10, 14, 7, 15, 14, 0},
  {14, 11, 2, 10, 2, 11, 11, 7, 5, 10, 0, 15, 7, 0, 9, 0}, {4, 8, 12, 7, 9, 3, 6, 4, 12, 14, 10, 15, 13, 0, 8, 1},
  {6, 15, 0, 4, 0, 11, 0, 3, 10, 14, 6, 12, 7, 3, 5, 3},   {3, 4, 15, 13, 3, 3, 13, 4, 1, 6, 15, 10, 13, 6, 12, 15},
  {2, 10, 4, 12, 1, 0, 14, 0, 9, 12, 11, 11, 9, 5, 3, 9},  {14, 9, 8, 7, 0, 15, 3, 7, 4, 7, 15, 13, 11, 10, 6, 2},
};

// GLOBAL: gl_25483
bool GPakEx::GOST::Base::s_sTableCalculated;

// GLOBAL: gl_25484
unsigned int GPakEx::GOST::Base::s_sTable[4][256];

// OFFSET: 0x00642B80
// FUNCTION: fn_04827
unsigned int GPakEx::BlockCipher::AdvancedProcessBlocks(
  const std::uint8_t* inBlocks, const std::uint8_t* xorBlocks, std::uint8_t* outBlocks, unsigned int length, unsigned int flags
) const {
  const unsigned int blockSize = this->BlockSize();
  std::ptrdiff_t increment = blockSize;
  if (flags & ReverseDirection) {
    if (!(flags & InBlockIsCounter)) {
      inBlocks = PtrAdd(inBlocks, length - blockSize);
    }
    xorBlocks = PtrAdd(xorBlocks, length - blockSize);
    outBlocks = PtrAdd(outBlocks, length - blockSize);
    increment = -increment;
  }
  const bool xorInput = xorBlocks && (flags & XorInput);
  while (length >= blockSize) {
    if (xorInput) {
      XorBuffers(outBlocks, xorBlocks, inBlocks, blockSize);
      this->ProcessAndXorBlock(outBlocks, nullptr, outBlocks);
    } else {
      this->ProcessAndXorBlock(inBlocks, xorBlocks, outBlocks);
    }
    if (flags & InBlockIsCounter) {
      const_cast<std::uint8_t*>(inBlocks)[blockSize - 1]++;
    } else {
      inBlocks = PtrAdd(inBlocks, increment);
    }
    length -= blockSize;
    xorBlocks = PtrAdd(xorBlocks, increment);
    outBlocks = PtrAdd(outBlocks, increment);
  }
  return length;
}

// OFFSET: 0x00642CD0
// FUNCTION: fn_51641
unsigned int GPakEx::CiphertextLength(unsigned int blockSize, unsigned int length, bool pad) {
  if (length == 0) {
    return pad ? blockSize : 0;
  }
  if (pad) {
    return length + (blockSize - length % blockSize);
  }
  const unsigned int rounded = length + blockSize - 1;
  return rounded - rounded % blockSize;
}

// OFFSET: 0x00642D10
// FUNCTION: fn_52190
unsigned int GPakEx::CipherModeBase::BlockSize() const {
  return this->m_cipher->BlockSize();
}

// OFFSET: 0x00642D20
// FUNCTION: fn_52192
unsigned int GPakEx::CipherModeBase::KeyLength() const {
  return this->m_cipher->KeyLength();
}

// OFFSET: 0x00642D30
// FUNCTION: fn_51642
void GPakEx::IncrementCounterByOne(std::uint8_t* counter, unsigned int size) {
  unsigned int carry = 1;
  while (carry && size != 0) {
    carry = !++counter[size - 1];
    --size;
  }
}


// OFFSET: 0x00642D60
// FUNCTION: fn_04829
void GPakEx::CBC_Decryption::ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  if (length == 0) {
    return;
  }
  memcpy(this->m_temp.data(), PtrAdd(input, length - blockSize), blockSize);
  if (length > blockSize) {
    this->m_cipher->AdvancedProcessBlocks(PtrAdd(input, blockSize), input, PtrAdd(output, blockSize), length - blockSize, BlockCipher::ReverseDirection);
  }
  this->m_cipher->ProcessAndXorBlock(input, this->m_register.data(), output);
  this->m_register.swap(this->m_temp);
}

// OFFSET: 0x00642E20
// FUNCTION: fn_04830
void GPakEx::CBC_Encryption::ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  if (length == 0) {
    return;
  }
  this->m_cipher->AdvancedProcessBlocks(input, this->m_register.data(), output, blockSize, BlockCipher::XorInput);
  if (length > blockSize) {
    this->m_cipher->AdvancedProcessBlocks(PtrAdd(input, blockSize), output, PtrAdd(output, blockSize), length - blockSize, BlockCipher::XorInput);
  }
  memcpy(this->m_register.data(), PtrAdd(output, length - blockSize), blockSize);
}

// OFFSET: 0x00642EB0
// FUNCTION: fn_04831
void GPakEx::CFB_Decryption::ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  if (length == 0) {
    return;
  }
  memcpy(this->m_temp.data(), PtrAdd(input, length - blockSize), blockSize);
  if (blockSize < length) {
    this->m_cipher->AdvancedProcessBlocks(input, PtrAdd(input, blockSize), PtrAdd(output, blockSize), length - blockSize, BlockCipher::ReverseDirection);
  }
  this->m_cipher->ProcessAndXorBlock(this->m_register.data(), input, output);
  this->m_register.swap(this->m_temp);
}

// OFFSET: 0x00642F70
// FUNCTION: fn_51645
void GPakEx::CFB_Encryption::ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  if (length == 0) {
    return;
  }
  this->m_cipher->ProcessAndXorBlock(this->m_register.data(), input, output);
  if (blockSize < length) {
    this->m_cipher->AdvancedProcessBlocks(output, PtrAdd(input, blockSize), PtrAdd(output, blockSize), length - blockSize, 0);
  }
  memcpy(this->m_register.data(), PtrAdd(output, length - blockSize), blockSize);
}

// OFFSET: 0x00643000
// FUNCTION: fn_51647
void GPakEx::CTR_Base::ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  unsigned int remaining = length / blockSize;
  while (remaining > 0) {
    const std::uint8_t low = this->m_register[blockSize - 1];
    const unsigned int blocks = std::min(remaining, 256U - low);
    this->m_cipher->AdvancedProcessBlocks(this->m_register.data(), input, output, blocks * blockSize, BlockCipher::InBlockIsCounter);
    this->m_register[blockSize - 1] = static_cast<std::uint8_t>(low + blocks);
    if (this->m_register[blockSize - 1] == 0) {
      IncrementCounterByOne(this->m_register.data(), this->m_register.size() - 1);
    }
    remaining -= blocks;
    input = PtrAdd(input, blocks * blockSize);
    output = PtrAdd(output, blocks * blockSize);
  }
}

// OFFSET: 0x006430F0
// FUNCTION: fn_04832
void GPakEx::OFB_Base::ProcessData(const std::uint8_t* input, std::uint8_t* output, unsigned int length) {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  while (length > 0) {
    this->m_cipher->ProcessAndXorBlock(this->m_register.data(), nullptr, this->m_register.data());
    XorBuffers(output, input, this->m_register.data(), blockSize);
    length -= blockSize;
    input = PtrAdd(input, blockSize);
    output = PtrAdd(output, blockSize);
  }
}

// OFFSET: 0x00643160
// FUNCTION: fn_04833
unsigned int GPakEx::CipherModeBase::Process(std::span<const std::uint8_t> input, std::span<std::uint8_t> output, bool pad) {
  const bool forward = this->IsForwardTransformation();
  const unsigned int blockSize = this->m_cipher->BlockSize();
  const unsigned int reserved = (!forward && pad) ? blockSize : 0;
  unsigned int processed = 0;
  if (input.size() >= reserved + blockSize) {
    unsigned int length = input.size() - reserved;
    length -= length % blockSize;
    if (output.size() < length) {
      return static_cast<unsigned int>(-1);
    }
    this->ProcessData(input.data(), output.data(), length);
    input = input.subspan(length);
    output = output.subspan(length);
    processed = length;
  }
  if (pad) {
    if (forward) {
      memcpy(this->m_buffer.data(), input.data(), input.size());
      const std::uint8_t padding = static_cast<std::uint8_t>(blockSize - input.size());
      memset(PtrAdd(this->m_buffer.data(), input.size()), padding, padding);
      if (output.size() < blockSize) {
        return static_cast<unsigned int>(-1);
      }
      this->ProcessData(this->m_buffer.data(), output.data(), blockSize);
      processed += blockSize;
    } else {
      if (input.size() != blockSize) {
        return static_cast<unsigned int>(-1);
      }
      this->ProcessData(input.data(), this->m_buffer.data(), blockSize);
      const std::uint8_t padding = this->m_buffer[blockSize - 1];
      const unsigned int length = blockSize - padding;
      if (padding < 1 || blockSize < padding || output.size() < length) {
        return static_cast<unsigned int>(-1);
      }
      memcpy(output.data(), this->m_buffer.data(), length);
      processed += length;
    }
  } else if (!input.empty()) {
    return static_cast<unsigned int>(-1);
  }
  return processed;
}



// OFFSET: 0x00643330
// FUNCTION: fn_04835
void GPakEx::CFB_Decryption::ResizeBuffers() {
  CipherModeBase::ResizeBuffers();
  this->m_temp.resize(this->m_cipher->BlockSize());
}

// OFFSET: 0x006433A0
// FUNCTION: fn_04836
void GPakEx::CipherModeBase::ResizeBuffers() {
  const unsigned int blockSize = this->m_cipher->BlockSize();
  this->m_register.resize(blockSize);
  this->m_buffer.resize(blockSize);
}

// OFFSET: 0x00643460
// FUNCTION: fn_46735
void GPakEx::CipherModeBase::SetKey(std::span<const std::uint8_t> key) {
  this->m_cipher->SetKey(key);
}


// OFFSET: 0x00643600
// FUNCTION: fn_46736
void GPakEx::XorBuffers(std::uint8_t* buffer, const std::uint8_t* mask, unsigned int length) {
  while (length >= 16) {
    _mm_storeu_si128(
      reinterpret_cast<__m128i*>(buffer),
      _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(buffer)), _mm_loadu_si128(reinterpret_cast<const __m128i*>(mask)))
    );
    buffer += 16;
    mask += 16;
    length -= 16;
  }
  for (unsigned int i = 0; i < length; ++i) {
    buffer[i] ^= mask[i];
  }
}

// OFFSET: 0x00643710
// FUNCTION: fn_46737
void GPakEx::ByteReverse(std::uint32_t* output, const std::uint32_t* input, unsigned int byteCount) {
  const unsigned int count = byteCount / sizeof(std::uint32_t);
  for (unsigned int i = 0; i < count; ++i) {
    output[i] = _byteswap_ulong(input[i]);
  }
}

// OFFSET: 0x006437F0
// FUNCTION: fn_46738
void GPakEx::GOST::Base::PrecalculateSTable() {
  if (!s_sTableCalculated) {
    for (unsigned int i = 0; i < 4; ++i) {
      for (unsigned int j = 0; j < 256; ++j) {
        const unsigned int nibbles = s_sbox[2 * i][j % 16] | (s_sbox[2 * i + 1][j / 16] << 4);
        s_sTable[i][j] = _rotl(nibbles, 11 + 8 * i);
      }
    }
    s_sTableCalculated = true;
  }
}

// OFFSET: 0x00643860
// FUNCTION: fn_04839
// VIRTUALIZED: 2025-12-02 0x005F20C0
void GPakEx::GOST::Dec::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  std::uint32_t n1;
  std::uint32_t n2;
  BlockGetter<std::uint32_t, false>(inBlock)(n1)(n2);
  n2 ^= GostF(n1 + this->m_key[0]);
  n1 ^= GostF(n2 + this->m_key[1]);
  n2 ^= GostF(n1 + this->m_key[2]);
  n1 ^= GostF(n2 + this->m_key[3]);
  n2 ^= GostF(n1 + this->m_key[4]);
  n1 ^= GostF(n2 + this->m_key[5]);
  n2 ^= GostF(n1 + this->m_key[6]);
  n1 ^= GostF(n2 + this->m_key[7]);
  for (unsigned int i = 0; i < 3; ++i) {
    n2 ^= GostF(n1 + this->m_key[7]);
    n1 ^= GostF(n2 + this->m_key[6]);
    n2 ^= GostF(n1 + this->m_key[5]);
    n1 ^= GostF(n2 + this->m_key[4]);
    n2 ^= GostF(n1 + this->m_key[3]);
    n1 ^= GostF(n2 + this->m_key[2]);
    n2 ^= GostF(n1 + this->m_key[1]);
    n1 ^= GostF(n2 + this->m_key[0]);
  }
  BlockPutter<std::uint32_t, false>(xorBlock, outBlock)(n2)(n1);
}

// OFFSET: 0x00643CC0
// FUNCTION: fn_04840
// VIRTUALIZED: emulated 0x00643CCC
void GPakEx::GOST::Enc::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  std::uint32_t n1;
  std::uint32_t n2;
  BlockGetter<std::uint32_t, false>(inBlock)(n1)(n2);
  for (unsigned int i = 0; i < 3; ++i) {
    n2 ^= GostF(n1 + this->m_key[0]);
    n1 ^= GostF(n2 + this->m_key[1]);
    n2 ^= GostF(n1 + this->m_key[2]);
    n1 ^= GostF(n2 + this->m_key[3]);
    n2 ^= GostF(n1 + this->m_key[4]);
    n1 ^= GostF(n2 + this->m_key[5]);
    n2 ^= GostF(n1 + this->m_key[6]);
    n1 ^= GostF(n2 + this->m_key[7]);
  }
  n2 ^= GostF(n1 + this->m_key[7]);
  n1 ^= GostF(n2 + this->m_key[6]);
  n2 ^= GostF(n1 + this->m_key[5]);
  n1 ^= GostF(n2 + this->m_key[4]);
  n2 ^= GostF(n1 + this->m_key[3]);
  n1 ^= GostF(n2 + this->m_key[2]);
  n2 ^= GostF(n1 + this->m_key[1]);
  n1 ^= GostF(n2 + this->m_key[0]);
  BlockPutter<std::uint32_t, false>(xorBlock, outBlock)(n2)(n1);
}

// OFFSET: 0x00644130
// FUNCTION: fn_04841
// VIRTUALIZED: 2025-12-02 0x005F2950
void GPakEx::GOST::Base::SetKey(std::span<const std::uint8_t> key) {
  PrecalculateSTable();
  memcpy_s(this->m_key.m_data, sizeof(this->m_key.m_data), key.data(), key.size());
}

// OFFSET: 0x006471C0
// FUNCTION: fn_04896
GPakEx::CFB_Decryption::CFB_Decryption() {
}

// OFFSET: 0x00647270
// FUNCTION: fn_04897
GPakEx::OFB_Base::OFB_Base() {
}

// OFFSET: 0x00654400
// FUNCTION: fn_04983
unsigned int GPakEx::RC6::Base::BlockSize() const {
  return 16;
}

// OFFSET: 0x00654410
// FUNCTION: fn_04984
unsigned int GPakEx::TEA::Base::BlockSize() const {
  return 8;
}

// OFFSET: 0x00654420
// FUNCTION: fn_04985
unsigned int GPakEx::ThreeWay::Base::BlockSize() const {
  return 12;
}

// OFFSET: 0x00654430
// FUNCTION: fn_04986
unsigned int GPakEx::RC5::Base::BlockSize() const {
  return 8;
}

// OFFSET: 0x00654440
// FUNCTION: fn_04987
unsigned int GPakEx::XTEA::Base::BlockSize() const {
  return 8;
}

// OFFSET: 0x00654450
// FUNCTION: fn_04988
unsigned int GPakEx::IDEA::Base::BlockSize() const {
  return 8;
}

// OFFSET: 0x00654B50
// FUNCTION: fn_05026
unsigned int GPakEx::RC6::Base::KeyLength() const {
  return 16;
}

// OFFSET: 0x00654B60
// FUNCTION: fn_05027
unsigned int GPakEx::TEA::Base::KeyLength() const {
  return 16;
}

// OFFSET: 0x00654B70
// FUNCTION: fn_05028
unsigned int GPakEx::ThreeWay::Base::KeyLength() const {
  return 12;
}

// OFFSET: 0x00654B80
// FUNCTION: fn_05029
unsigned int GPakEx::RC5::Base::KeyLength() const {
  return 16;
}

// OFFSET: 0x00654B90
// FUNCTION: fn_05030
unsigned int GPakEx::XTEA::Base::KeyLength() const {
  return 16;
}

// OFFSET: 0x00654BA0
// FUNCTION: fn_05031
unsigned int GPakEx::IDEA::Base::KeyLength() const {
  return 16;
}

// OFFSET: 0x00656BC0
// FUNCTION: fn_05079
GPakEx::CBC_Decryption::CBC_Decryption() {
}

// OFFSET: 0x00658FA0
// FUNCTION: fn_05114
unsigned int GPakEx::GOST::Base::BlockSize() const {
  return 8;
}

// OFFSET: 0x00658FB0
// FUNCTION: fn_05115
unsigned int GPakEx::GOST::Base::KeyLength() const {
  return 32;
}

// OFFSET: 0x0065A760
// FUNCTION: fn_46752
void GPakEx::IDEA::Base::DeKey() {
  FixedSecureBlock<std::uint32_t, 6 * ROUNDS + 4> inverseKey;
  unsigned int i;
  for (i = 0; i < ROUNDS; ++i) {
    inverseKey[i * 6 + 0] = IdeaMulInv(this->m_key[(ROUNDS - i) * 6 + 0]);
    inverseKey[i * 6 + 1] = IdeaAddInv(this->m_key[(ROUNDS - i) * 6 + 1 + (i > 0)]);
    inverseKey[i * 6 + 2] = IdeaAddInv(this->m_key[(ROUNDS - i) * 6 + 2 - (i > 0)]);
    inverseKey[i * 6 + 3] = IdeaMulInv(this->m_key[(ROUNDS - i) * 6 + 3]);
    inverseKey[i * 6 + 4] = this->m_key[(ROUNDS - i) * 6 - 2];
    inverseKey[i * 6 + 5] = this->m_key[(ROUNDS - i) * 6 - 1];
  }
  inverseKey[i * 6 + 0] = IdeaMulInv(this->m_key[(ROUNDS - i) * 6 + 0]);
  inverseKey[i * 6 + 1] = IdeaAddInv(this->m_key[(ROUNDS - i) * 6 + 1]);
  inverseKey[i * 6 + 2] = IdeaAddInv(this->m_key[(ROUNDS - i) * 6 + 2]);
  inverseKey[i * 6 + 3] = IdeaMulInv(this->m_key[(ROUNDS - i) * 6 + 3]);
  this->m_key = inverseKey;
}

// OFFSET: 0x0065A920
// FUNCTION: fn_46753
void GPakEx::IDEA::Base::EnKey(const std::uint8_t* userKey) {
  unsigned int i;
  for (i = 0; i < 8; ++i) {
    this->m_key[i] = (static_cast<std::uint32_t>(userKey[2 * i]) << 8) | userKey[2 * i + 1];
  }
  for (; i < 6 * ROUNDS + 4; ++i) {
    const unsigned int j = (i & ~7u) - 8;
    this->m_key[i] = static_cast<std::uint16_t>(this->m_key[j + (i + 1) % 8] << 9) | (this->m_key[j + (i + 2) % 8] >> 7);
  }
}

// OFFSET: 0x0065AA00
// FUNCTION: fn_05133
unsigned int IdeaMulInv(unsigned int x) {
  std::uint32_t y = x;
  for (unsigned int i = 0; i < 15; ++i) {
    IdeaMul(y, y & 0xFFFF);
    IdeaMul(y, x);
  }
  return y & 0xFFFF;
}

// OFFSET: 0x0065AA70
// FUNCTION: fn_05134
// VIRTUALIZED: 2026-01-07 0x00659C00
void GPakEx::IDEA::Base::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const std::uint32_t* key = this->m_key.m_data;
  std::uint32_t x0;
  std::uint32_t x1;
  std::uint32_t x2;
  std::uint32_t x3;
  BlockGetter<std::uint16_t, true>(inBlock)(x0)(x1)(x2)(x3);
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    IdeaMul(x0, key[i * 6 + 0]);
    x1 += key[i * 6 + 1];
    x2 += key[i * 6 + 2];
    IdeaMul(x3, key[i * 6 + 3]);
    std::uint32_t t0 = x0 ^ x2;
    IdeaMul(t0, key[i * 6 + 4]);
    std::uint32_t t1 = t0 + (x1 ^ x3);
    IdeaMul(t1, key[i * 6 + 5]);
    t0 += t1;
    x0 ^= t1;
    x3 ^= t0;
    t0 ^= x1;
    x1 = x2 ^ t1;
    x2 = t0;
  }
  IdeaMul(x0, key[ROUNDS * 6 + 0]);
  x2 += key[ROUNDS * 6 + 1];
  x1 += key[ROUNDS * 6 + 2];
  IdeaMul(x3, key[ROUNDS * 6 + 3]);
  BlockPutter<std::uint16_t, true>(xorBlock, outBlock)(x0)(x2)(x1)(x3);
}

// OFFSET: 0x0065ACF0
// FUNCTION: fn_05135
// VIRTUALIZED: 2025-12-02 0x00604140
void GPakEx::IDEA::Base::SetKey(std::span<const std::uint8_t> key) {
  this->EnKey(key.data());
  if (!this->IsForwardTransformation()) {
    this->DeKey();
  }
}

// OFFSET: 0x0065B1B0
// FUNCTION: fn_05136
// VIRTUALIZED: 2025-12-02 0x006045F0
void GPakEx::RC6::Enc::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const std::uint32_t* in = reinterpret_cast<const std::uint32_t*>(inBlock);
  const unsigned long* sptr = this->m_sTable.data();
  std::uint32_t a = in[0];
  std::uint32_t b = in[1] + sptr[0];
  std::uint32_t c = in[2];
  std::uint32_t d = in[3] + sptr[1];
  for (unsigned int i = 1; i <= ROUNDS; ++i) {
    const std::uint32_t t = _rotl(b * (2 * b + 1), 5);
    const std::uint32_t u = _rotl(d * (2 * d + 1), 5);
    a = _rotl(a ^ t, u) + sptr[2 * i];
    c = _rotl(c ^ u, t) + sptr[2 * i + 1];
    const std::uint32_t tmp = a;
    a = b;
    b = c;
    c = d;
    d = tmp;
  }
  a += sptr[2 * ROUNDS + 2];
  c += sptr[2 * ROUNDS + 3];
  const std::uint32_t* mask = reinterpret_cast<const std::uint32_t*>(xorBlock);
  std::uint32_t* out = reinterpret_cast<std::uint32_t*>(outBlock);
  out[0] = a ^ (mask ? mask[0] : 0);
  out[1] = b ^ (mask ? mask[1] : 0);
  out[2] = c ^ (mask ? mask[2] : 0);
  out[3] = d ^ (mask ? mask[3] : 0);
}

// OFFSET: 0x0065B2E0
// FUNCTION: fn_05137
// VIRTUALIZED: 2025-12-02 0x00604570
void GPakEx::RC5::Enc::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const unsigned long* sptr = this->m_sTable.data();
  std::uint32_t a;
  std::uint32_t b;
  BlockGetter<std::uint32_t, false>(inBlock)(a)(b);
  a += sptr[0];
  b += sptr[1];
  sptr += 2;
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    a = _rotl(a ^ b, b & 31) + sptr[2 * i + 0];
    b = _rotl(a ^ b, a & 31) + sptr[2 * i + 1];
  }
  BlockPutter<std::uint32_t, false>(xorBlock, outBlock)(a)(b);
}

// OFFSET: 0x0065B380
// FUNCTION: fn_05138
// VIRTUALIZED: 2025-12-02 0x00604890
void GPakEx::RC6::Base::SetKey(std::span<const std::uint8_t> key) {
  const std::uint32_t MAGIC_P = 0xB7E15163;
  const std::uint32_t MAGIC_Q = 0x9E3779B9;
  const unsigned int c = 4;
  this->m_sTable.resize(2 * ROUNDS + 4);
  FixedSecureBlock<std::uint32_t, 4> l;
  memcpy_s(l.m_data, sizeof(l.m_data), key.data(), key.size());
  this->m_sTable[0] = MAGIC_P;
  for (unsigned int j = 1; j < this->m_sTable.size(); ++j) {
    this->m_sTable[j] = this->m_sTable[j - 1] + MAGIC_Q;
  }
  std::uint32_t a = 0;
  std::uint32_t b = 0;
  const unsigned int n = 3 * std::max(this->m_sTable.size(), c);
  for (unsigned int h = 0; h < n; ++h) {
    a = this->m_sTable[h % this->m_sTable.size()] = _rotl(this->m_sTable[h % this->m_sTable.size()] + a + b, 3);
    b = l[h % c] = _rotl(l[h % c] + a + b, (a + b) & 31);
  }
}

// OFFSET: 0x0065B540
// FUNCTION: fn_05139
// VIRTUALIZED: 2025-12-02 0x00604700
void GPakEx::RC5::Base::SetKey(std::span<const std::uint8_t> key) {
  const std::uint32_t MAGIC_P = 0xB7E15163;
  const std::uint32_t MAGIC_Q = 0x9E3779B9;
  const unsigned int c = 4;
  this->m_sTable.resize(2 * (ROUNDS + 1));
  FixedSecureBlock<std::uint32_t, 4> l;
  memcpy_s(l.m_data, sizeof(l.m_data), key.data(), key.size());
  this->m_sTable[0] = MAGIC_P;
  for (unsigned int j = 1; j < this->m_sTable.size(); ++j) {
    this->m_sTable[j] = this->m_sTable[j - 1] + MAGIC_Q;
  }
  std::uint32_t a = 0;
  std::uint32_t b = 0;
  const unsigned int n = 3 * std::max(this->m_sTable.size(), c);
  for (unsigned int h = 0; h < n; ++h) {
    a = this->m_sTable[h % this->m_sTable.size()] = _rotl(this->m_sTable[h % this->m_sTable.size()] + a + b, 3);
    b = l[h % c] = _rotl(l[h % c] + a + b, (a + b) & 31);
  }
}

// OFFSET: 0x0065B940
// FUNCTION: fn_05140
// VIRTUALIZED: 2025-12-02 0x00604C10
void GPakEx::TEA::Enc::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const std::uint32_t DELTA = 0x9E3779B9;
  std::uint32_t y;
  std::uint32_t z;
  BlockGetter<std::uint32_t, true>(inBlock)(y)(z);
  std::uint32_t sum = 0;
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    sum += DELTA;
    y += ((z << 4) + this->m_k[0]) ^ (z + sum) ^ ((z >> 5) + this->m_k[1]);
    z += ((y << 4) + this->m_k[2]) ^ (y + sum) ^ ((y >> 5) + this->m_k[3]);
  }
  BlockPutter<std::uint32_t, true>(xorBlock, outBlock)(y)(z);
}

// OFFSET: 0x0065BA30
// FUNCTION: fn_05141
// VIRTUALIZED: 2025-12-02 0x00604CD0
void GPakEx::XTEA::Enc::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const std::uint32_t DELTA = 0x9E3779B9;
  std::uint32_t y;
  std::uint32_t z;
  BlockGetter<std::uint32_t, true>(inBlock)(y)(z);
  std::uint32_t sum = 0;
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    y += (((z << 4) ^ (z >> 5)) + z) ^ (sum + this->m_k[sum & 3]);
    sum += DELTA;
    z += (((y << 4) ^ (y >> 5)) + y) ^ (sum + this->m_k[(sum >> 11) & 3]);
  }
  BlockPutter<std::uint32_t, true>(xorBlock, outBlock)(y)(z);
}

// OFFSET: 0x0065AFC0
// FUNCTION: fn_48686
// VIRTUALIZED: 2025-12-02 0x00604460
void GPakEx::RC6::Dec::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const unsigned long* sptr = this->m_sTable.data() + this->m_sTable.size();
  std::uint32_t a;
  std::uint32_t b;
  std::uint32_t c;
  std::uint32_t d;
  BlockGetter<std::uint32_t, false>(inBlock)(a)(b)(c)(d);
  sptr -= 2;
  c -= sptr[1];
  a -= sptr[0];
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    sptr -= 2;
    std::uint32_t t = a;
    a = d;
    d = c;
    c = b;
    b = t;
    const std::uint32_t u = _rotl(d * (2 * d + 1), 5);
    t = _rotl(b * (2 * b + 1), 5);
    c = _rotr(c - sptr[1], t) ^ u;
    a = _rotr(a - sptr[0], u) ^ t;
  }
  d -= this->m_sTable[1];
  b -= this->m_sTable[0];
  BlockPutter<std::uint32_t, false>(xorBlock, outBlock)(a)(b)(c)(d);
}

// OFFSET: 0x0065B100
// FUNCTION: fn_48687
// VIRTUALIZED: 2025-12-02 0x006043E0
void GPakEx::RC5::Dec::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const unsigned long* sptr = this->m_sTable.data() + this->m_sTable.size();
  std::uint32_t a;
  std::uint32_t b;
  BlockGetter<std::uint32_t, false>(inBlock)(a)(b);
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    sptr -= 2;
    b = _rotr(b - sptr[1], a) ^ a;
    a = _rotr(a - sptr[0], b) ^ b;
  }
  b -= this->m_sTable[1];
  a -= this->m_sTable[0];
  BlockPutter<std::uint32_t, false>(xorBlock, outBlock)(a)(b);
}

// OFFSET: 0x0065B770
// FUNCTION: fn_48688
// VIRTUALIZED: 2025-12-02 0x00604A90
void GPakEx::TEA::Dec::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const std::uint32_t DELTA = 0x9E3779B9;
  std::uint32_t y;
  std::uint32_t z;
  std::uint32_t sum = DELTA * ROUNDS;
  BlockGetter<std::uint32_t, true>(inBlock)(y)(z);
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    z -= ((y << 4) + this->m_k[2]) ^ (y + sum) ^ ((y >> 5) + this->m_k[3]);
    y -= ((z << 4) + this->m_k[0]) ^ (z + sum) ^ ((z >> 5) + this->m_k[1]);
    sum -= DELTA;
  }
  BlockPutter<std::uint32_t, true>(xorBlock, outBlock)(y)(z);
}

// OFFSET: 0x0065B860
// FUNCTION: fn_48689
// VIRTUALIZED: 2025-12-02 0x00604B50
void GPakEx::XTEA::Dec::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  const std::uint32_t DELTA = 0x9E3779B9;
  std::uint32_t y;
  std::uint32_t z;
  std::uint32_t sum = DELTA * ROUNDS;
  BlockGetter<std::uint32_t, true>(inBlock)(y)(z);
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    z -= (((y << 4) ^ (y >> 5)) + y) ^ (sum + this->m_k[(sum >> 11) & 3]);
    sum -= DELTA;
    y -= (((z << 4) ^ (z >> 5)) + z) ^ (sum + this->m_k[sum & 3]);
  }
  BlockPutter<std::uint32_t, true>(xorBlock, outBlock)(y)(z);
}

// OFFSET: 0x0065BB10
// FUNCTION: fn_05142
// VIRTUALIZED: 2025-12-02 0x00604D90
void GPakEx::TEA::Base::SetKey(std::span<const std::uint8_t> key) {
  memcpy_s(this->m_k.m_data, sizeof(this->m_k.m_data), key.data(), key.size());
  ByteReverse(this->m_k.m_data, this->m_k.m_data, sizeof(this->m_k.m_data));
}

// OFFSET: 0x0065BBD0
// FUNCTION: fn_05143
// VIRTUALIZED: 2025-12-02 0x00604E10
void GPakEx::XTEA::Base::SetKey(std::span<const std::uint8_t> key) {
  memcpy_s(this->m_k.m_data, sizeof(this->m_k.m_data), key.data(), key.size());
  ByteReverse(this->m_k.m_data, this->m_k.m_data, sizeof(this->m_k.m_data));
}

// OFFSET: 0x0065BC90
// FUNCTION: fn_05144
// VIRTUALIZED: 2025-12-02 0x00604E90
void GPakEx::ThreeWay::Dec::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  std::uint32_t a0;
  std::uint32_t a1;
  std::uint32_t a2;
  BlockGetter<std::uint32_t, false>(inBlock)(a0)(a1)(a2);
  std::uint32_t rc = 0xB1B1;
  ThreeWayMu(a0, a1, a2);
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    a0 ^= this->m_k[0] ^ (rc << 16);
    a1 ^= this->m_k[1];
    a2 ^= this->m_k[2] ^ rc;
    ThreeWayTheta(a0, a1, a2);
    ThreeWayPiGammaPi(a0, a1, a2);
    rc <<= 1;
    if (rc & 0x10000) {
      rc ^= 0x11011;
    }
  }
  a0 ^= this->m_k[0] ^ (rc << 16);
  a1 ^= this->m_k[1];
  a2 ^= this->m_k[2] ^ rc;
  ThreeWayTheta(a0, a1, a2);
  ThreeWayMu(a0, a1, a2);
  BlockPutter<std::uint32_t, false>(xorBlock, outBlock)(a0)(a1)(a2);
}

// OFFSET: 0x0065C030
// FUNCTION: fn_05145
// VIRTUALIZED: 2025-12-02 0x00605210
void GPakEx::ThreeWay::Enc::ProcessAndXorBlock(const std::uint8_t* inBlock, const std::uint8_t* xorBlock, std::uint8_t* outBlock) const {
  std::uint32_t a0;
  std::uint32_t a1;
  std::uint32_t a2;
  BlockGetter<std::uint32_t, true>(inBlock)(a0)(a1)(a2);
  std::uint32_t rc = 0x0B0B;
  for (unsigned int i = 0; i < ROUNDS; ++i) {
    a0 ^= this->m_k[0] ^ (rc << 16);
    a1 ^= this->m_k[1];
    a2 ^= this->m_k[2] ^ rc;
    ThreeWayTheta(a0, a1, a2);
    ThreeWayPiGammaPi(a0, a1, a2);
    rc <<= 1;
    if (rc & 0x10000) {
      rc ^= 0x11011;
    }
  }
  a0 ^= this->m_k[0] ^ (rc << 16);
  a1 ^= this->m_k[1];
  a2 ^= this->m_k[2] ^ rc;
  ThreeWayTheta(a0, a1, a2);
  BlockPutter<std::uint32_t, true>(xorBlock, outBlock)(a0)(a1)(a2);
}

// OFFSET: 0x0065C230
// FUNCTION: fn_05146
// VIRTUALIZED: 2025-12-02 0x006053E0
void GPakEx::ThreeWay::Base::SetKey(std::span<const std::uint8_t> key) {
  const std::uint8_t* userKey = key.data();
  for (unsigned int i = 0; i < 3; ++i) {
    this->m_k[i] = GetWordBigEndian(userKey + 4 * i);
  }
  if (!this->IsForwardTransformation()) {
    ThreeWayTheta(this->m_k[0], this->m_k[1], this->m_k[2]);
    ThreeWayMu(this->m_k[0], this->m_k[1], this->m_k[2]);
    this->m_k[0] = _byteswap_ulong(this->m_k[0]);
    this->m_k[1] = _byteswap_ulong(this->m_k[1]);
    this->m_k[2] = _byteswap_ulong(this->m_k[2]);
  }
}

struct PakAuxiliaryHeader {
  /* 0000 */ std::uint8_t version;
  /* 0001 */ std::uint8_t headerCipher;
  /* 0002 */ std::uint8_t padding_0002[2];
  /* 0004 */ std::uint32_t checksum;
  /* 0008 */ std::uint16_t cipher;
  /* 000A */ std::uint8_t compression;
  /* 000B */ std::uint8_t flags;
  /* 000C */ std::uint32_t paddedSize;
  /* 0010 */ std::uint32_t compressedSize;
  /* 0014 */ std::uint32_t outputSize;
  /* 0018 */ std::uint8_t outputHash[16];
  /* 0028 */ std::uint16_t keyId;
  /* 002A */ std::uint16_t padding_002A;
  /* 002C */ std::uint8_t material[60];
};

static_assert(sizeof(PakAuxiliaryHeader) == 104);
static_assert(offsetof(PakAuxiliaryHeader, keyId) == 40);
#pragma pack(push, 1)

struct PakArchiveKeyBlock {
  /* 0000 */ std::uint8_t version;
  /* 0001 */ std::uint8_t encrypted;
  /* 0002 */ std::uint8_t padding_0002[2];
  /* 0004 */ std::uint64_t identifier;
  /* 000C */ std::uint32_t size;
  /* 0010 */ std::uint32_t checksum;
};

#pragma pack(pop)

static_assert(sizeof(PakArchiveKeyBlock) == 20);
using PakGostDecryption =
  GPakEx::CipherModeFinal<GPakEx::GOST, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::DECRYPTION, GPakEx::GOST::Dec>, GPakEx::CBC_Decryption>;
using PakGostEncryption =
  GPakEx::CipherModeFinal<GPakEx::GOST, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::GOST::Enc>, GPakEx::CFB_Decryption>;
using PakThreeWayEncryption =
  GPakEx::CipherModeFinal<GPakEx::ThreeWay, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::ENCRYPTION, GPakEx::ThreeWay::Enc>, GPakEx::CFB_Decryption>;
using PakIdeaDecryption =
  GPakEx::CipherModeFinal<GPakEx::IDEA, GPakEx::DECRYPTION, GPakEx::BlockCipherFinal<GPakEx::DECRYPTION, GPakEx::IDEA::Base>, GPakEx::CBC_Decryption>;

// OFFSET: 0x00425E00
// FUNCTION: fn_49167
// GLOBAL: gl_26227
PakDecryptFunctionMap g_pakDecryptFunctions;
// OFFSET: 0x00425C20
// FUNCTION: fn_49169
// GLOBAL: gl_26226
PakCrypterMap g_pakCrypters;

// INLINED
template <std::uint32_t Value, std::uint32_t First, std::uint32_t Second> inline std::uint32_t RevealConstant() {
  volatile std::uint32_t value = Value ^ First ^ Second;
  value ^= First;
  value ^= Second;
  return value;
}

// OFFSET: 0x00654240
// FUNCTION: fn_46750
// VIRTUALIZED: emulated 0x00654257
__declspec(noinline) bool PakDecryptBody(
  std::uint16_t cipher, std::string_view name, std::span<const std::uint8_t, 60> key, std::span<const std::uint8_t, 16> hash,
  std::span<const std::uint8_t> input, std::span<std::uint8_t> output
) {
  bool result = false;

  const PakCrypterMap::const_iterator crypter = g_pakCrypters.find(cipher);
  if (crypter != g_pakCrypters.end()) {
    std::uint8_t mask[16];
    crypter->second->Decrypt(
      std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t*>(name.data()), name.size()), key, hash, std::span<const std::uint8_t>(), mask
    );
  }

  const PakDecryptFunctionMap::const_iterator found = g_pakDecryptFunctions.find(cipher);
  if (found != g_pakDecryptFunctions.end()) {
    result = found->second(name, key, hash, input, output);
  }

  return result;
}

// OFFSET: 0x006543B0
// FUNCTION: fn_46749
bool IsSupportedCipher(std::uint16_t cipher) {
  return g_pakDecryptFunctions.contains(cipher);
}

enum PakHeaderIvSource : int {
  PAK_HEADER_IV_KEY = 0,
  PAK_HEADER_IV_NAME_HASH = 1,
  PAK_HEADER_IV_CHECKSUM_HASH = 2,
};

enum PakHeaderCipher : std::uint8_t {
  PAK_HEADER_CIPHER_NONE = 0,
  PAK_HEADER_CIPHER_AES_CBC_KEY_IV = 1,
  PAK_HEADER_CIPHER_AES_CBC_NAME_IV = 2,
  PAK_HEADER_CIPHER_AES_CBC_CHECKSUM_IV = 15,
};

struct PakHeaderSource {
  // INLINED
  PakHeaderSource(const std::span<const std::uint8_t>& name, const PakAuxiliaryHeader* header) : name(name), header(header) {}

  /* 0000 */ const std::span<const std::uint8_t>& name;
  /* 0004 */ const PakAuxiliaryHeader* header;
};

struct PakHeaderDecryptor {
  /* 0000 */ const PakHeaderSource& source;
  /* 0004 */ std::span<const std::uint8_t>& input;
  /* 0008 */ std::span<std::uint8_t>& output;

  bool Decrypt(std::shared_ptr<AES>& cipher, const PakObfuscated<PakKeyMaterial>& key, int mode, int ivSource) const;
};

// OFFSET: 0x00655BA0
// FUNCTION: fn_46751
static std::shared_ptr<AES> __stdcall CreateHeaderCipher(const PakObfuscated<PakKeyMaterial>& key, std::shared_ptr<AES> cipher) {
  PakKeyMaterial material = key.Unmask();
  cipher->Initialize(material.key, AES::CBC);
  SecureZeroMemory(&material, sizeof(material));
  return cipher;
}

struct PakByteRandom {
  /* 0000 */ std::ranlux24 m_engine;
  /* 00CC */ std::uniform_int_distribution<int> m_distribution;

  // INLINED
  explicit PakByteRandom(unsigned int seed) : m_engine(seed), m_distribution(0, 255) {
  }

  // INLINED
  std::uint8_t Next() {
    return static_cast<std::uint8_t>(this->m_distribution(this->m_engine));
  }
};

// OFFSET: 0x00655C60
// FUNCTION: fn_52055
void FillAuxiliaryRandomBytes(std::span<std::uint8_t> bytes, unsigned int seed) {
  PakByteRandom random(seed);
  for (std::uint8_t& byte : bytes) {
    byte = random.Next();
  }
}

// OFFSET: 0x00655A30
// FUNCTION: fn_05068
bool PakHeaderDecryptor::Decrypt(std::shared_ptr<AES>& cipher, const PakObfuscated<PakKeyMaterial>& key, int mode, int ivSource) const {
  alignas(16) std::array<std::uint8_t, 16> iv = {};
  const PakHeaderSource& source = this->source;

  switch (ivSource) {
  case PAK_HEADER_IV_KEY: {
    PakKeyMaterial material = key.Unmask();
    std::memcpy(iv.data(), material.iv, sizeof(iv));
    SecureZeroMemory(&material, sizeof(material));
    break;
  }
  case PAK_HEADER_IV_NAME_HASH: {
    XXH128_hash_t hash = XXH3_128bits(source.name.data(), source.name.size());
    std::memcpy(iv.data(), &hash, sizeof(iv));
    SecureZeroMemory(&hash, sizeof(hash));
    break;
  }
  case PAK_HEADER_IV_CHECKSUM_HASH: {
    XXH128_hash_t hash = XXH3_128bits(&source.header->checksum, sizeof(source.header->checksum));
    std::memcpy(iv.data(), &hash, sizeof(iv));
    SecureZeroMemory(&hash, sizeof(hash));
    break;
  }
  }

  cipher->SetIV(iv);
  cipher->SetMode(mode);
  const ULONG decrypted = cipher->Decrypt(this->input, this->output, 0);
  volatile std::uint32_t encoded = 0x60 ^ 0xF63071D0 ^ 0x13F3B990;
  volatile std::uint32_t expected = encoded ^ 0xF63071D0;
  expected ^= 0x13F3B990;
  return expected == decrypted;
}

// INLINED
template <class Cipher> __forceinline std::shared_ptr<Cipher> CreateKeyedCipher(PakObfuscated<PakKeyMaterial>& material, std::size_t size) {
  std::shared_ptr<Cipher> cipher = std::make_shared<Cipher>();
  PakKeyMaterial key = material.Unmask();
  cipher->SetKey(std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t*>(&key), size));
  SecureZeroMemory(&key, sizeof(key));
  return cipher;
}

// INLINED
template <class Cipher> __forceinline std::shared_ptr<Cipher> CreateCipher(PakObfuscated<PakKeyMaterial>& material, std::size_t size) {
  std::shared_ptr<Cipher> result = CreateKeyedCipher<Cipher>(material, size);
  return std::shared_ptr<Cipher>(result);
}

// OFFSET: 0x00659000
// FUNCTION: fn_05117
// VIRTUALIZED: emulated 0x0065903E
void PakAuxiliary::Initialize() {
  PakKeyMaterial material;
  utility::FillRandomBytes(std::span<std::uint8_t>(reinterpret_cast<std::uint8_t*>(&material), sizeof(material)), 9999);
  this->m_headerKey = material;
  this->m_archiveKeyBlockKey = material;
  this->m_streamKey = material;

  this->m_headerCipher = CreateHeaderCipher(this->m_headerKey, std::make_shared<AES>());
  this->m_archiveKeyCipher = CreateHeaderCipher(this->m_archiveKeyBlockKey, std::make_shared<AES>());
  this->m_ideaDecryption = CreateCipher<PakIdeaDecryption>(this->m_headerKey, 16);
  this->m_gostDecryption = CreateCipher<PakGostDecryption>(this->m_headerKey, 32);
  this->m_gostStreamDecryption = CreateCipher<PakGostEncryption>(this->m_streamKey, 32);
  this->m_threeWayStreamDecryption = CreateCipher<PakThreeWayEncryption>(this->m_archiveKeyBlockKey, 12);
}

// OFFSET: 0x006583D0
// FUNCTION: fn_05111
// VIRTUALIZED: emulated 0x02781AA4
bool PakAuxiliary::Extract(
  std::string_view name, std::span<const std::uint8_t> data, std::span<const std::uint8_t> scratch, std::span<std::uint8_t> output, bool verify
) {
  PakAuxiliaryHeader header;
  if (!this->DecodeHeader(
        std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t*>(name.data()), name.size()), data, &header
      )) {
    return false;
  }

  if (output.size() < header.outputSize || scratch.size() < header.compressedSize) {
    return false;
  }

  std::uint8_t key[60];
  if (0 == header.keyId) {
    std::memcpy(key, header.material, sizeof(key));
  } else {
    const PakArchiveKeyMap::const_iterator found = this->m_archiveKeys.find(header.keyId);
    if (found == this->m_archiveKeys.end()) {
      return false;
    }

    PakArchiveKeyRecord record = found->second.Unmask();
    std::memcpy(key, record.material, sizeof(key));
    SecureZeroMemory(&record, sizeof(record));
  }

  if (!CThemidaMgr::IsProtected()) {
    return false;
  }

  if (!CThemidaMgr::IsProtectedThread()) {
    return false;
  }

  const std::span<const std::uint8_t> body = data.subspan(sizeof(PakAuxiliaryHeader), header.paddedSize);
  const std::span<std::uint8_t> work = std::span<std::uint8_t>(const_cast<std::uint8_t*>(scratch.data()), scratch.size()).subspan(0, header.compressedSize);
  if (body.size() <= RevealConstant<0x80, 0x212EAE39, 0xB1716DE6>()) {
    memcpy_s(work.data(), work.size(), body.data(), body.size());
  } else {
    memcpy_s(work.data(), work.size(), body.data(), RevealConstant<0x80, 0xA98CB49C, 0x08B4532B>());
    if (!PakDecryptBody(
          header.cipher, name, std::span<const std::uint8_t, 60>(key), std::span<const std::uint8_t, 16>(header.outputHash),
          body.subspan(RevealConstant<0x80, 0x582A846C, 0x332515EF>()), work.subspan(RevealConstant<0x80, 0x5413D7C2, 0xB6BC8006>())
        )) {
      return false;
    }
  }

  if (static_cast<std::uint8_t>(RevealConstant<1, 0x66C2E43B, 0x047DADB4>()) == header.compression) {
    if (utility::DecompressZlib(work, output) < 0) {
      return false;
    }
  } else if (static_cast<std::uint8_t>(RevealConstant<2, 0x4CE160C7, 0x646D4A39>()) == header.compression) {
    if (utility::DecompressLz4(work, output.data(), output.size()) < 0) {
      return false;
    }
  } else {
    if (work.size() > output.size()) {
      return false;
    }

    std::memcpy(output.data(), work.data(), work.size());
  }

  if (verify) {
    const XXH128_hash_t hash = XXH3_128bits(output.data(), header.outputSize);
    if (std::memcmp(header.outputHash, &hash, sizeof(hash)) != 0) {
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00658B90
// FUNCTION: fn_05112
bool PakAuxiliary::DecodeHeader(std::span<const std::uint8_t> name, std::span<const std::uint8_t> data, PakAuxiliaryHeader* header) {
  if (data.size() < sizeof(PakAuxiliaryHeader)) {
    return false;
  }

  std::span<std::uint8_t> bytes(reinterpret_cast<std::uint8_t*>(header), sizeof(PakAuxiliaryHeader));
  std::memcpy(bytes.data(), data.data(), bytes.size());
  if (header->version > 1) {
    return false;
  }

  const std::uint32_t inputCount = RevealConstant<0x60, 0xEB082218, 0x9C2B76A5>();
  const std::uint32_t& inputOffset = RevealConstant<8, 0xEB082218, 0x9C2B76A5>();
  std::span<const std::uint8_t> input = data.subspan(inputOffset, inputCount);
  std::span<std::uint8_t> output =
    bytes.subspan(RevealConstant<8, 0xB575CB53, 0x7FD9BE32>(), RevealConstant<0x60, 0xB575CB53, 0x7FD9BE32>());
  const PakHeaderSource source = {name, header};
  const PakHeaderDecryptor decryptor = {source, input, output};

  switch (header->headerCipher) {
  case PAK_HEADER_CIPHER_NONE:
    break;
  case PAK_HEADER_CIPHER_AES_CBC_KEY_IV:
    if (!decryptor.Decrypt(this->m_headerCipher, this->m_headerKey, AES::CBC, PAK_HEADER_IV_KEY)) {
      return false;
    }
    break;
  case PAK_HEADER_CIPHER_AES_CBC_NAME_IV:
    if (!decryptor.Decrypt(this->m_headerCipher, this->m_headerKey, AES::CBC, PAK_HEADER_IV_NAME_HASH)) {
      return false;
    }
    break;
  case PAK_HEADER_CIPHER_AES_CBC_CHECKSUM_IV:
    if (!decryptor.Decrypt(this->m_headerCipher, this->m_headerKey, AES::CBC, PAK_HEADER_IV_CHECKSUM_HASH)) {
      return false;
    }
    break;
  default:
    return false;
  }

  if (XxHash32(output.data(), output.size(), 0) != header->checksum) {
    return false;
  }

  return true;
}

// OFFSET: 0x00659B60
// FUNCTION: fn_05118
// VIRTUALIZED: emulated 0x00659B94
__declspec(noinline) bool PakAuxiliary::Apply(std::span<const std::uint8_t> data, std::span<const std::uint8_t> auxiliary) {
  this->m_archiveKeys.clear();
  if (auxiliary.size() < sizeof(PakArchiveKeyBlock)) {
    return false;
  }

  PakArchiveKeyBlock block;
  std::memcpy(&block, auxiliary.data(), sizeof(block));
  if (block.version > 1) {
    return false;
  }

  if (block.size == 0) {
    return true;
  }

  if (auxiliary.size() != sizeof(block) + block.size) {
    return false;
  }

  std::vector<std::uint8_t> records(block.size);
  if (block.encrypted == 0) {
    constexpr PakArchiveKeyRecord defaultKeys[] = {
      {1, {0x2c, 0x94, 0x21, 0x96, 0x40, 0x67, 0x35, 0xfe, 0xd0, 0xc6, 0xfc, 0x9e, 0x15, 0xb9, 0x48, 0x06, 0x17, 0x19, 0x6b, 0x53,
           0x4e, 0xaf, 0x25, 0xac, 0x03, 0x50, 0x81, 0xf2, 0xb6, 0xd4, 0xa3, 0x71, 0x51, 0xcd, 0xaf, 0x68, 0x47, 0x78, 0x6d, 0xd3,
           0xe4, 0x04, 0x03, 0x2f, 0x86, 0x03, 0x38, 0x3e, 0xc7, 0x49, 0x20, 0x03, 0x8a, 0x9e, 0x63, 0x04, 0x07, 0x57, 0x7e, 0x0b}},
      {2, {0x2a, 0x08, 0xda, 0x55, 0x41, 0x0a, 0x5d, 0xd3, 0x4a, 0xb5, 0xc1, 0xa4, 0x04, 0xb1, 0x67, 0xd9, 0xcd, 0x6b, 0x60, 0xe3,
           0x49, 0xfa, 0x8a, 0x60, 0x25, 0xbd, 0x0d, 0x28, 0x2c, 0x05, 0x50, 0xbd, 0x4c, 0x60, 0x67, 0x59, 0xc3, 0xdc, 0x9e, 0xb2,
           0x56, 0xb1, 0x45, 0x5b, 0x74, 0x3e, 0x81, 0xf9, 0xbc, 0x8a, 0x06, 0x6e, 0x76, 0xb6, 0x05, 0x4f, 0x11, 0xc1, 0xa3, 0x01}},
      {3, {0x1e, 0x5a, 0xb5, 0x22, 0xd9, 0x73, 0x34, 0xc9, 0x9b, 0xe5, 0x41, 0x33, 0x36, 0x17, 0x7a, 0xbe, 0x59, 0xe6, 0x77, 0x8c,
           0xe6, 0xd5, 0x4a, 0xa3, 0xdf, 0x2b, 0x26, 0x56, 0xb1, 0x80, 0xde, 0xfa, 0xe6, 0x7c, 0x0a, 0x11, 0xf5, 0x54, 0xce, 0x76,
           0x15, 0xbf, 0xe6, 0xc4, 0x13, 0x02, 0xfe, 0x05, 0x9c, 0xe0, 0xec, 0x6f, 0x59, 0xec, 0x7e, 0xd3, 0x49, 0x3b, 0x3d, 0x93}},
      {4, {0x58, 0x15, 0x32, 0x06, 0x74, 0x9f, 0x6d, 0x2a, 0x33, 0xa2, 0x0d, 0x4e, 0x51, 0xc7, 0xf5, 0x65, 0xb3, 0xc8, 0x04, 0xc8,
           0xd7, 0x61, 0x71, 0x76, 0x64, 0xdb, 0x6b, 0x81, 0xdd, 0xbf, 0x54, 0xe1, 0x4b, 0x07, 0x7c, 0x72, 0x8b, 0xad, 0x59, 0x0a,
           0x69, 0xe7, 0x6e, 0xa0, 0xd3, 0x80, 0x5c, 0xcb, 0x17, 0x28, 0x35, 0xd2, 0x1a, 0xa6, 0xec, 0x46, 0xfd, 0x95, 0x29, 0x8c}},
    };

    const std::size_t count = (std::min)(std::size(defaultKeys), records.size() / sizeof(PakArchiveKeyRecord));
    std::memcpy(records.data(), defaultKeys, count * sizeof(PakArchiveKeyRecord));
  } else {
    std::uint8_t key[8];
    DeriveAuxiliaryKey(data.first<16>(), key);
    std::uint8_t hash[32];
    SHA3 sha(256);
    sha.Add(key, sizeof(key));
    sha.GetHash(hash, sizeof(hash));
    CAES aes(16, 16);
    aes.MakeKey(reinterpret_cast<const char*>(hash), reinterpret_cast<const char*>(hash + 16), 16, 16);
    aes.Decrypt(reinterpret_cast<const char*>(auxiliary.data() + sizeof(block)), reinterpret_cast<char*>(records.data()), records.size(), CAES::CBC);
    sha.Reset();
  }

  const bool valid = XxHash32(records.data(), static_cast<std::uint32_t>(records.size()), 0) == block.checksum;
  if (valid) {
    for (std::size_t offset = 0; offset + sizeof(PakArchiveKeyRecord) <= records.size(); offset += sizeof(PakArchiveKeyRecord)) {
      PakArchiveKeyRecord record;
      std::memcpy(&record, records.data() + offset, sizeof(record));
      this->m_archiveKeys.try_emplace(static_cast<std::uint16_t>(record.id), record);
    }
  }

  return valid;
}

// OFFSET: 0x00AEC820
// FUNCTION: fn_18136
bool CGPak::ApplyAuxiliary(std::span<const std::uint8_t> data) {
  std::vector<std::uint8_t> auxiliary;
  std::int64_t identifier;
  this->ReadAuxiliary(auxiliary, &identifier);
  if (auxiliary.empty() || identifier <= 0) {
    return false;
  }

  return this->m_auxiliary.Apply(data, auxiliary);
}

// OFFSET: 0x00AEC9F0
// FUNCTION: fn_18137
void CGPak::ApplyAuxiliary(std::span<const std::uint8_t> data, std::span<const std::uint8_t> auxiliary) {
  this->m_auxiliary.Apply(data, auxiliary);
}

// OFFSET: 0x00654BB0
// FUNCTION: fn_05032
std::uint32_t Triple32Hash(std::uint32_t value) {
  value += 1;
  value ^= value >> 17;
  value *= 0xED5AD4BB;
  value ^= value >> 11;
  value *= 0xAC4C1B51;
  value ^= value >> 15;
  value *= 0x31848BAB;
  value ^= value >> 14;
  return value;
}

// OFFSET: 0x00644230
// FUNCTION: fn_51651
bool DecryptPlainBody(
  std::string_view, std::span<const std::uint8_t, 60>, std::span<const std::uint8_t, 16>, std::span<const std::uint8_t> input, std::span<std::uint8_t> output
) {
  if (input.size() != output.size()) {
    return false;
  }

  std::memcpy(output.data(), input.data(), output.size());
  return true;
}

// OFFSET: 0x00644260
// FUNCTION: fn_04842
void XorWithKey16(std::span<const std::uint8_t, 16> key, std::span<const std::uint8_t> input, std::span<std::uint8_t> output) {
  std::uint8_t* destination = output.data();
  const std::uint8_t* source = input.data();
  std::size_t blockCount = input.size();
  const __m128i mask = _mm_loadu_si128(reinterpret_cast<const __m128i*>(key.data()));
  if (blockCount >= 16) {
    blockCount >>= 4;
    do {
      _mm_storeu_si128(reinterpret_cast<__m128i*>(destination), _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(source)), mask));
      source += 16;
      destination += 16;
    } while (--blockCount != 0);
  }
  const std::size_t remaining = input.size() % 16;
  for (std::size_t i = 0; i < remaining; ++i) {
    destination[i] = source[i] ^ key[i];
  }
}

// OFFSET: 0x0064BCE0
// FUNCTION: fn_04946
// OFFSET: 0x0064BF20
// FUNCTION: fn_04947
// OFFSET: 0x0064C160
// FUNCTION: fn_04948
// OFFSET: 0x0064C3A0
// FUNCTION: fn_04949
// OFFSET: 0x0064C620
// FUNCTION: fn_04950
// OFFSET: 0x0064C8A0
// FUNCTION: fn_04951
// OFFSET: 0x0064CB20
// FUNCTION: fn_04952
// OFFSET: 0x0064CD60
// FUNCTION: fn_04953
// OFFSET: 0x0064CFE0
// FUNCTION: fn_04954
// OFFSET: 0x0064D260
// FUNCTION: fn_04955
// OFFSET: 0x0064D4E0
// FUNCTION: fn_04956
// OFFSET: 0x0064D760
// FUNCTION: fn_04957
// OFFSET: 0x0064D9E0
// FUNCTION: fn_04958
template <
  int ID, int AES_MODE, std::size_t KEY_OFFSET, std::size_t IV_OFFSET, class MASK_CIPHER, bool MASK_BY_NAME, std::size_t MASK_IV_OFFSET, std::size_t PLAIN_SIZE,
  std::size_t BLOCK_SIZE>
bool GPakEx::Crypter_SUB_XOR_AES_A<ID, AES_MODE, KEY_OFFSET, IV_OFFSET, MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET, PLAIN_SIZE, BLOCK_SIZE>::Decrypt(
  std::span<const std::uint8_t> name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<const std::uint8_t> input,
  std::span<std::uint8_t> output
) const {
  if (input.empty()) {
    return true;
  }

  std::array<std::uint8_t, 16> mask = {};
  DataHashTransform<MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET>(name, parameters, hash, mask);
  const std::span<const std::uint8_t> key =
    parameters.subspan(Obfuscated<0x508EF2F3, 0xF0E29F8F, std::size_t>(KEY_OFFSET), Obfuscated<0x508EF2F3, 0xF0E29F8F, std::size_t>(16));
  const std::span<const std::uint8_t> iv =
    parameters.subspan(Obfuscated<0xA101B199, 0x9F068E6D, std::size_t>(IV_OFFSET), Obfuscated<0xA101B199, 0x9F068E6D, std::size_t>(16));
  AES aes;
  if (!aes.Initialize(MutableBytes(key), iv, AES_MODE)) {
    return false;
  }

  constexpr std::size_t encryptedSize = (BLOCK_SIZE / 16 + 1) * 16;
  if (input.size() <= PLAIN_SIZE) {
    XorWithKey16(mask, input, output);
  } else if (input.size() <= PLAIN_SIZE + encryptedSize) {
    XorWithKey16(mask, input.first(PLAIN_SIZE), output.first(PLAIN_SIZE));
    const std::span<const std::uint8_t> encryptedInput = input.subspan(PLAIN_SIZE);
    const std::span<std::uint8_t> decryptedOutput = output.subspan(PLAIN_SIZE);
    const std::size_t expectedSize = decryptedOutput.size();
    if (expectedSize != aes.Decrypt(encryptedInput, decryptedOutput, BCRYPT_BLOCK_PADDING)) {
      return false;
    }
  } else {
    XorWithKey16(mask, input.first(PLAIN_SIZE), output.first(PLAIN_SIZE));
    const std::span<const std::uint8_t> encryptedInput = input.subspan(PLAIN_SIZE, encryptedSize);
    const std::span<std::uint8_t> decryptedOutput = output.subspan(PLAIN_SIZE, BLOCK_SIZE);
    if (aes.Decrypt(encryptedInput, decryptedOutput, BCRYPT_BLOCK_PADDING) != BLOCK_SIZE) {
      return false;
    }
    const std::span<const std::uint8_t> remainingInput = input.subspan(PLAIN_SIZE + encryptedSize);
    const std::span<std::uint8_t> remainingOutput = output.subspan(PLAIN_SIZE + BLOCK_SIZE);
    XorWithKey16(mask, remainingInput, remainingOutput);
  }
  return true;
}

// OFFSET: 0x0064F000
// FUNCTION: fn_04959
// OFFSET: 0x0064F2F0
// FUNCTION: fn_04960
// OFFSET: 0x0064F560
// FUNCTION: fn_04961
// OFFSET: 0x0064F7F0
// FUNCTION: fn_04962
// OFFSET: 0x0064FAE0
// FUNCTION: fn_04963
// OFFSET: 0x0064FDC0
// FUNCTION: fn_04964
// OFFSET: 0x006500A0
// FUNCTION: fn_04965
// OFFSET: 0x00650350
// FUNCTION: fn_04966
// OFFSET: 0x006505E0
// FUNCTION: fn_04967
// OFFSET: 0x00650840
// FUNCTION: fn_04968
// OFFSET: 0x00650AB0
// FUNCTION: fn_04969
// OFFSET: 0x00650DD0
// FUNCTION: fn_04970
// OFFSET: 0x00651080
// FUNCTION: fn_04971
// OFFSET: 0x00651310
// FUNCTION: fn_04972
// OFFSET: 0x006515C0
// FUNCTION: fn_04973
// OFFSET: 0x006518E0
// FUNCTION: fn_04974
// OFFSET: 0x00651BD0
// FUNCTION: fn_04975
// OFFSET: 0x00651E30
// FUNCTION: fn_04976
// OFFSET: 0x006520E0
// FUNCTION: fn_04977
// OFFSET: 0x00652350
// FUNCTION: fn_04978
// OFFSET: 0x006525C0
// FUNCTION: fn_04979
// OFFSET: 0x006528B0
// FUNCTION: fn_04980
// OFFSET: 0x00652BD0
// FUNCTION: fn_04981
// OFFSET: 0x00652EB0
// FUNCTION: fn_04982
template <
  int ID, class CIPHER, class MODE, std::size_t KEY_OFFSET, std::size_t IV_OFFSET, class MASK_CIPHER, bool MASK_BY_NAME, std::size_t MASK_IV_OFFSET,
  std::size_t PLAIN_SIZE, std::size_t BLOCK_SIZE>
bool GPakEx::Crypter_SUB_XOR_BlockCipher_A<ID, CIPHER, MODE, KEY_OFFSET, IV_OFFSET, MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET, PLAIN_SIZE, BLOCK_SIZE>::Decrypt(
  std::span<const std::uint8_t> name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<const std::uint8_t> input,
  std::span<std::uint8_t> output
) const {
  if (input.empty()) {
    return true;
  }

  std::array<std::uint8_t, 60> material;
  utility::FillRandomBytes(material, static_cast<unsigned int>(XXH3_64bits(parameters.data(), parameters.size())));
  std::array<std::uint8_t, 16> mask = {};
  DataHashTransform<MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET>(name, material, hash, mask);
  const std::span<const std::uint8_t> key = std::span<const std::uint8_t, 60>(material).subspan(
    Obfuscated<0xC0C9A189, 0xB6643F1D, std::size_t>(KEY_OFFSET), Obfuscated<0xC0C9A189, 0xB6643F1D, std::size_t>(CipherSizes<CIPHER>::DEFAULT_KEYLENGTH)
  );
  const std::span<const std::uint8_t> iv = std::span<const std::uint8_t, 60>(material).subspan(
    Obfuscated<0x3D1F34CF, 0x73F70B1B, std::size_t>(IV_OFFSET), Obfuscated<0x3D1F34CF, 0x73F70B1B, std::size_t>(CipherSizes<CIPHER>::BLOCKSIZE)
  );
  typename MODE::template Decryption<CIPHER> cipher;
  cipher.SetKeyWithIV(key, iv);
  const std::size_t encryptedSize = cipher.CiphertextLength(BLOCK_SIZE, true);
  if (input.size() <= PLAIN_SIZE) {
    XorWithKey16(mask, input, output);
  } else if (input.size() <= PLAIN_SIZE + encryptedSize) {
    XorWithKey16(mask, input.first(PLAIN_SIZE), output.first(PLAIN_SIZE));
    const std::span<const std::uint8_t> encryptedInput = input.subspan(PLAIN_SIZE);
    const std::span<std::uint8_t> decryptedOutput = output.subspan(PLAIN_SIZE);
    const std::size_t expectedSize = decryptedOutput.size();
    if (expectedSize != cipher.Process(encryptedInput, decryptedOutput, true)) {
      return false;
    }
  } else {
    XorWithKey16(mask, input.first(PLAIN_SIZE), output.first(PLAIN_SIZE));
    const std::span<const std::uint8_t> encryptedInput = input.subspan(PLAIN_SIZE, encryptedSize);
    const std::span<std::uint8_t> decryptedOutput = output.subspan(PLAIN_SIZE, BLOCK_SIZE);
    if (cipher.Process(encryptedInput, decryptedOutput, true) != BLOCK_SIZE) {
      return false;
    }
    const std::span<const std::uint8_t> remainingInput = input.subspan(PLAIN_SIZE + encryptedSize);
    const std::span<std::uint8_t> remainingOutput = output.subspan(PLAIN_SIZE + BLOCK_SIZE);
    XorWithKey16(mask, remainingInput, remainingOutput);
  }
  return true;
}

// OFFSET: 0x00654460
// FUNCTION: fn_04989
// OFFSET: 0x00654490
// FUNCTION: fn_04990
// OFFSET: 0x006544C0
// FUNCTION: fn_04991
// OFFSET: 0x006544F0
// FUNCTION: fn_04992
// OFFSET: 0x00654520
// FUNCTION: fn_04993
// OFFSET: 0x00654550
// FUNCTION: fn_04994
// OFFSET: 0x00654580
// FUNCTION: fn_04995
// OFFSET: 0x006545B0
// FUNCTION: fn_04996
// OFFSET: 0x006545E0
// FUNCTION: fn_04997
// OFFSET: 0x00654610
// FUNCTION: fn_04998
// OFFSET: 0x00654640
// FUNCTION: fn_04999
// OFFSET: 0x00654670
// FUNCTION: fn_05000
// OFFSET: 0x006546A0
// FUNCTION: fn_05001
template <
  int ID, int AES_MODE, std::size_t KEY_OFFSET, std::size_t IV_OFFSET, class MASK_CIPHER, bool MASK_BY_NAME, std::size_t MASK_IV_OFFSET, std::size_t PLAIN_SIZE,
  std::size_t BLOCK_SIZE>
std::uint16_t GPakEx::Crypter_SUB_XOR_AES_A<ID, AES_MODE, KEY_OFFSET, IV_OFFSET, MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET, PLAIN_SIZE, BLOCK_SIZE>::Id() const {
  return ObfuscatedConstant<0x83491382, int, ID>();
}

// OFFSET: 0x006546D0
// FUNCTION: fn_05002
// OFFSET: 0x00654700
// FUNCTION: fn_05003
// OFFSET: 0x00654730
// FUNCTION: fn_05004
// OFFSET: 0x00654760
// FUNCTION: fn_05005
// OFFSET: 0x00654790
// FUNCTION: fn_05006
// OFFSET: 0x006547C0
// FUNCTION: fn_05007
// OFFSET: 0x006547F0
// FUNCTION: fn_05008
// OFFSET: 0x00654820
// FUNCTION: fn_05009
// OFFSET: 0x00654850
// FUNCTION: fn_05010
// OFFSET: 0x00654880
// FUNCTION: fn_05011
// OFFSET: 0x006548B0
// FUNCTION: fn_05012
// OFFSET: 0x006548E0
// FUNCTION: fn_05013
// OFFSET: 0x00654910
// FUNCTION: fn_05014
// OFFSET: 0x00654940
// FUNCTION: fn_05015
// OFFSET: 0x00654970
// FUNCTION: fn_05016
// OFFSET: 0x006549A0
// FUNCTION: fn_05017
// OFFSET: 0x006549D0
// FUNCTION: fn_05018
// OFFSET: 0x00654A00
// FUNCTION: fn_05019
// OFFSET: 0x00654A30
// FUNCTION: fn_05020
// OFFSET: 0x00654A60
// FUNCTION: fn_05021
// OFFSET: 0x00654A90
// FUNCTION: fn_05022
// OFFSET: 0x00654AC0
// FUNCTION: fn_05023
// OFFSET: 0x00654AF0
// FUNCTION: fn_05024
// OFFSET: 0x00654B20
// FUNCTION: fn_05025
template <
  int ID, class CIPHER, class MODE, std::size_t KEY_OFFSET, std::size_t IV_OFFSET, class MASK_CIPHER, bool MASK_BY_NAME, std::size_t MASK_IV_OFFSET,
  std::size_t PLAIN_SIZE, std::size_t BLOCK_SIZE>
std::uint16_t GPakEx::Crypter_SUB_XOR_BlockCipher_A<ID, CIPHER, MODE, KEY_OFFSET, IV_OFFSET, MASK_CIPHER, MASK_BY_NAME, MASK_IV_OFFSET, PLAIN_SIZE, BLOCK_SIZE>::Id() const {
  return ObfuscatedConstant<0x43E932EB, int, ID>();
}

// OFFSET: 0x0064ED60
// FUNCTION: fn_46744
bool DecryptXorAesBody080(
  std::string_view name, std::span<const std::uint8_t, 60> parameters, std::span<const std::uint8_t, 16> hash, std::span<const std::uint8_t> input,
  std::span<std::uint8_t> output
) {
  std::memcpy(output.data(), input.data(), input.size());
  std::array<std::uint8_t, 16> mask = {};
  DataHashKeyTransform<GPakEx::IDEA, 0x31>(name, parameters, hash, mask);
  const std::span<const std::uint8_t> key =
    parameters.subspan(GPakEx::Obfuscated<0xBA26A7FC, 0x13D4082C, std::size_t>(44), GPakEx::Obfuscated<0xBA26A7FC, 0x13D4082C, std::size_t>(16));
  const std::span<const std::uint8_t> iv =
    parameters.subspan(GPakEx::Obfuscated<0x646AC844, 0x99182514, std::size_t>(28), GPakEx::Obfuscated<0x646AC844, 0x99182514, std::size_t>(16));
  AES aes;
  if (!aes.Initialize(MutableBytes(key), iv, AES::CBC)) {
    return false;
  }

  if (input.size() < GPakEx::Obfuscated<0x0BE08B9C, 0x5D55404C, std::size_t>(0xC00)) {
    const std::size_t length = input.size() - input.size() % 16;
    const std::span<std::uint8_t> block = output.subspan(0, length);
    if (length != aes.Decrypt(block, block, 0)) {
      return false;
    }
  } else {
    const std::span<std::uint8_t> block =
      output.subspan(GPakEx::Obfuscated<0xA3C9E6EC, 0x451553DC, std::size_t>(0x800), GPakEx::Obfuscated<0xA3C9E6EC, 0x451553DC, std::size_t>(0x400));
    if (GPakEx::Obfuscated<0x0DF26A1E, 0x4F8A10B6, std::size_t>(0x400) != aes.Decrypt(block, block, 0)) {
      return false;
    }
  }

  XorWithKey16(mask, output, output);
  return true;
}

namespace {

  // GLOBAL: gl_26189
  GPakEx::Crypter_SUB_XOR_AES_A<0x005, 1, 0, 16, GPakEx::IDEA, true, 0x30, 0, 1024> s_crypter005;
  // GLOBAL: gl_26190
  GPakEx::Crypter_SUB_XOR_AES_A<0x006, 2, 16, 32, GPakEx::IDEA, true, 0x31, 0, 1024> s_crypter006;
  // GLOBAL: gl_26192
  GPakEx::Crypter_SUB_XOR_AES_A<0x007, 1, 44, 28, GPakEx::IDEA, true, 0x34, 0, 1024> s_crypter007;
  // GLOBAL: gl_26191
  GPakEx::Crypter_SUB_XOR_AES_A<0x008, 1, 0, 16, GPakEx::IDEA, true, 0x32, 1024, 1024> s_crypter008;
  // GLOBAL: gl_26193
  GPakEx::Crypter_SUB_XOR_AES_A<0x009, 1, 16, 32, GPakEx::IDEA, false, 0x30, 1024, 1024> s_crypter009;
  // GLOBAL: gl_26195
  GPakEx::Crypter_SUB_XOR_AES_A<0x00A, 2, 44, 28, GPakEx::IDEA, true, 0x34, 1024, 1024> s_crypter00A;
  // GLOBAL: gl_26194
  GPakEx::Crypter_SUB_XOR_AES_A<0x00B, 2, 44, 24, GPakEx::IDEA, true, 0x30, 1024, 1024> s_crypter00B;
  // GLOBAL: gl_26196
  GPakEx::Crypter_SUB_XOR_AES_A<0x00C, 1, 44, 16, GPakEx::IDEA, false, 0x31, 2048, 1024> s_crypter00C;
  // GLOBAL: gl_26197
  GPakEx::Crypter_SUB_XOR_AES_A<0x00D, 2, 16, 32, GPakEx::IDEA, false, 0x30, 2048, 1024> s_crypter00D;
  // GLOBAL: gl_26198
  GPakEx::Crypter_SUB_XOR_AES_A<0x00E, 2, 44, 0, GPakEx::IDEA, false, 0x34, 1024, 1024> s_crypter00E;
  // GLOBAL: gl_26199
  GPakEx::Crypter_SUB_XOR_AES_A<0x00F, 2, 16, 0, GPakEx::IDEA, true, 0x31, 1024, 1024> s_crypter00F;
  // GLOBAL: gl_26200
  GPakEx::Crypter_SUB_XOR_AES_A<0x080, 2, 20, 36, GPakEx::IDEA, false, 0x32, 1024, 2048> s_crypter080;
  // GLOBAL: gl_26201
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x081, GPakEx::ThreeWay, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, true, 0x32, 0, 1024> s_crypter081;
  // GLOBAL: gl_26202
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x082, GPakEx::ThreeWay, GPakEx::CBC_Mode, 0, 44, GPakEx::IDEA, false, 0x32, 0, 1024> s_crypter082;
  // GLOBAL: gl_26203
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x100, GPakEx::TEA, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, false, 0x31, 1024, 1024> s_crypter100;
  // GLOBAL: gl_26204
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x101, GPakEx::RC5, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, false, 0x31, 0, 1024> s_crypter101;
  // GLOBAL: gl_26206
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x102, GPakEx::RC5, GPakEx::CFB_Mode, 44, 28, GPakEx::IDEA, false, 0x32, 1024, 1024> s_crypter102;
  // GLOBAL: gl_26205
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x103, GPakEx::TEA, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, false, 0x30, 2048, 1024> s_crypter103;
  // GLOBAL: gl_26207
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x104, GPakEx::XTEA, GPakEx::OFB_Mode, 16, 32, GPakEx::IDEA, true, 0x32, 0, 1024> s_crypter104;
  // GLOBAL: gl_26208
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x105, GPakEx::TEA, GPakEx::OFB_Mode, 16, 32, GPakEx::IDEA, true, 0x33, 0, 1024> s_crypter105;
  // GLOBAL: gl_26210
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x106, GPakEx::TEA, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, true, 0x32, 0, 1024> s_crypter106;
  // GLOBAL: gl_26209
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x107, GPakEx::RC5, GPakEx::CFB_Mode, 44, 16, GPakEx::IDEA, true, 0x30, 1024, 1024> s_crypter107;
  // GLOBAL: gl_26211
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x108, GPakEx::RC5, GPakEx::CFB_Mode, 44, 0, GPakEx::IDEA, false, 0x32, 0, 1024> s_crypter108;
  // GLOBAL: gl_26212
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x109, GPakEx::RC5, GPakEx::OFB_Mode, 24, 44, GPakEx::IDEA, true, 0x32, 0, 1024> s_crypter109;
  // GLOBAL: gl_26213
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10A, GPakEx::TEA, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, true, 0x31, 1024, 1024> s_crypter10A;
  // GLOBAL: gl_26214
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10B, GPakEx::TEA, GPakEx::CFB_Mode, 16, 32, GPakEx::IDEA, false, 0x34, 0, 1024> s_crypter10B;
  // GLOBAL: gl_26215
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10C, GPakEx::RC6, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, false, 0x32, 1024, 1024> s_crypter10C;
  // GLOBAL: gl_26216
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10D, GPakEx::RC5, GPakEx::OFB_Mode, 0, 16, GPakEx::IDEA, true, 0x32, 2048, 1024> s_crypter10D;
  // GLOBAL: gl_26217
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10E, GPakEx::XTEA, GPakEx::OFB_Mode, 44, 24, GPakEx::IDEA, true, 0x31, 1024, 1024> s_crypter10E;
  // GLOBAL: gl_26219
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x10F, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 16, GPakEx::IDEA, false, 0x30, 1024, 1024> s_crypter10F;
  // GLOBAL: gl_26218
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x110, GPakEx::RC6, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, true, 0x30, 0, 1024> s_crypter110;
  // GLOBAL: gl_26220
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x111, GPakEx::XTEA, GPakEx::CFB_Mode, 44, 0, GPakEx::IDEA, false, 0x32, 0, 1024> s_crypter111;
  // GLOBAL: gl_26221
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x112, GPakEx::RC6, GPakEx::OFB_Mode, 32, 16, GPakEx::IDEA, true, 0x32, 0, 1024> s_crypter112;
  // GLOBAL: gl_26223
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x113, GPakEx::RC6, GPakEx::OFB_Mode, 24, 32, GPakEx::IDEA, false, 0x32, 0, 1024> s_crypter113;
  // GLOBAL: gl_26222
  GPakEx::Crypter_SUB_XOR_AES_A<0x201, 2, 16, 32, GPakEx::IDEA, true, 0x33, 0, 2048> s_crypter201;
  // GLOBAL: gl_26224
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x202, GPakEx::ThreeWay, GPakEx::CBC_Mode, 16, 44, GPakEx::IDEA, false, 0x30, 1024, 1024> s_crypter202;
  // GLOBAL: gl_26225
  GPakEx::Crypter_SUB_XOR_BlockCipher_A<0x203, GPakEx::ThreeWay, GPakEx::OFB_Mode, 24, 44, GPakEx::IDEA, true, 0x31, 1024, 1024> s_crypter203;

  // INLINED
  __forceinline void RegisterDecryptFunctions() {
    g_pakDecryptFunctions.emplace(0x005, DecryptSubXorAesBody<1, 0, 16, GPakEx::IDEA, true, 0x30, 0, 1024>);
    g_pakDecryptFunctions.emplace(0x006, DecryptSubXorAesBody<2, 16, 32, GPakEx::IDEA, true, 0x31, 0, 1024>);
    g_pakDecryptFunctions.emplace(0x007, DecryptSubXorAesBody<1, 28, 44, GPakEx::IDEA, false, 0x34, 0, 1024>);
    g_pakDecryptFunctions.emplace(0x008, DecryptSubXorAesBody<1, 0, 16, GPakEx::IDEA, true, 0x32, 1024, 1024>);
    g_pakDecryptFunctions.emplace(0x080, DecryptXorAesBody080);
    g_pakDecryptFunctions.emplace(0x100, DecryptSubXorBlockCipherBody<GPakEx::TEA, GPakEx::CFB_Mode, 28, 44, GPakEx::IDEA, true, 0x31, 1024, 1024>);
    g_pakDecryptFunctions.emplace(0x101, DecryptSubXorBlockCipherBody<GPakEx::RC5, GPakEx::OFB_Mode, 16, 32, GPakEx::IDEA, true, 0x31, 0, 1024>);
    g_pakDecryptFunctions.emplace(0x106, DecryptSubXorBlockCipherBody<GPakEx::TEA, GPakEx::CFB_Mode, 0, 32, GPakEx::IDEA, false, 0x32, 0, 1024>);
    g_pakDecryptFunctions.emplace(0x10D, DecryptSubXorBlockCipherBody<GPakEx::RC5, GPakEx::OFB_Mode, 16, 0, GPakEx::IDEA, true, 0x32, 2048, 1024>);
  }

  class PakCrypterRegistrar {
  public:
    PakCrypterRegistrar();
  };

  // OFFSET: 0x00647310
  // FUNCTION: fn_46739
  // VIRTUALIZED: emulated 0x027805D6
  PakCrypterRegistrar::PakCrypterRegistrar() {
    {
      auto* crypter = &s_crypter005;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter006;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter007;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter008;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter009;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter00A;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter00B;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter00C;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter00D;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter00E;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter00F;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter080;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter081;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter082;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter100;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter101;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter102;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter103;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter104;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter105;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter106;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter107;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter108;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter109;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter10A;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter10B;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter10C;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter10D;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter10E;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter10F;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter110;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter111;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter112;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter113;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter201;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter202;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }
    {
      auto* crypter = &s_crypter203;
      auto id = crypter->Id();
      g_pakCrypters.emplace(id, crypter);
    }

    RegisterDecryptFunctions();
  }

  // OFFSET: 0x00425CF0
  // FUNCTION: fn_49062
  // GLOBAL: gl_26228
  PakCrypterRegistrar s_pakCrypterRegistrar;

}

namespace {

#pragma pack(push, 1)
struct ReplaySettingValue {
  /* 0000 */ ReplayTaggedRecordHeader header;
  /* 0006 */ int value;
};
#pragma pack(pop)

static_assert(sizeof(ReplaySettingValue) == 10);

}

// INLINED
static std::vector<unsigned char> MakeReplayValue(std::int16_t tag, const int& value) {
  std::vector<unsigned char> chunk(10, 0);
  ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
  header->id = tag;
  header->bytes = sizeof(value);
  std::memcpy(&reinterpret_cast<ReplaySettingValue*>(chunk.data())->value, &value, sizeof(value));
  return chunk;
}

// INLINED
static std::vector<unsigned char> MakeReplayChunk(int tag, const std::vector<unsigned char>& state) {
  std::vector<unsigned char> chunk(state.size() + 6, 0);
  ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
  header->id = static_cast<std::int16_t>(tag);
  header->bytes = static_cast<int>(state.size());
  if (state.size()) {
    std::memcpy(chunk.data() + 6, state.data(), state.size());
  }
  return chunk;
}

// INLINED
static void AppendReplayChunk(std::vector<unsigned char>& data, const std::vector<unsigned char>& chunk) {
  data.insert(data.end(), chunk.begin(), chunk.end());
}

// OFFSET: 0x00AA8130
// FUNCTION: fn_17242
std::vector<unsigned char> UIWindowMgr::SaveReplaySettings() {
  std::vector<unsigned char> data;
  AppendReplayChunk(data, []() {
    std::vector<unsigned char> chunk(6, 0);
    ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
    header->id = REPLAY_CHUNK_SETTINGS_BEGIN;
    header->bytes = 0;
    return chunk;
  }());
  AppendReplayChunk(data, MakeReplayValue(REPLAY_CHUNK_SETTINGS_DRAG_ALL_ITEMS, this->dragAllItems));
  AppendReplayChunk(data, []() {
    std::vector<unsigned char> chunk(6, 0);
    ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
    header->id = REPLAY_CHUNK_SETTINGS_END;
    header->bytes = 0;
    return chunk;
  }());
  return data;
}

// OFFSET: 0x00AA8440
// FUNCTION: fn_17243
std::vector<unsigned char> UIWindowMgr::SaveReplayReserved() {
  std::vector<unsigned char> data;
  AppendReplayChunk(data, []() {
    std::vector<unsigned char> chunk(6, 0);
    ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
    header->id = REPLAY_CHUNK_RESERVED_BEGIN;
    header->bytes = 0;
    return chunk;
  }());
  AppendReplayChunk(data, []() {
    std::vector<unsigned char> chunk(6, 0);
    ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
    header->id = REPLAY_CHUNK_RESERVED_END;
    header->bytes = 0;
    return chunk;
  }());
  return data;
}

// OFFSET: 0x00AA8660
// FUNCTION: fn_17244
std::vector<unsigned char> UIWindowMgr::SaveReplayWindows() {
  std::vector<unsigned char> data;
  AppendReplayChunk(data, []() {
    std::vector<unsigned char> chunk(6, 0);
    ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
    header->id = REPLAY_CHUNK_WINDOWS_BEGIN;
    header->bytes = 0;
    return chunk;
  }());
  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    const unsigned id = static_cast<unsigned>((*it)->geometry.id);
    if (id <= 10040 && this->policy[id].actions[7]) {
      AppendReplayChunk(data, MakeReplayChunk((*it)->geometry.id + REPLAY_CHUNK_WINDOW_BASE, (*it)->GetReplayData()));
    }
  }
  AppendReplayChunk(data, []() {
    std::vector<unsigned char> chunk(6, 0);
    ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(chunk.data());
    header->id = REPLAY_CHUNK_WINDOWS_END;
    header->bytes = 0;
    return chunk;
  }());
  return data;
}
