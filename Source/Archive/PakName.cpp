#include "Archive/MemMapPakFile.h"
#include "Archive/PakFile.h"
#include "Archive/PakName.h"

#include <cstdlib>
#include <cstring>

namespace myGPack {
  // OFFSET: 0x00AECE00
  // FUNCTION: fn_18145
  PakName::PakName() {
    this->Assign("");
  }

  // OFFSET: 0x00AECDE0
  // FUNCTION: fn_18144
  PakName::PakName(const char* name) {
    this->Assign(name);
  }

  // OFFSET: 0x00AECF90
  // FUNCTION: fn_18149
  void PakName::Assign(const char* name) {
    std::strcpy(this->m_name, name);
    _strlwr(this->m_name);
    this->UpdateHash();
  }

  // OFFSET: 0x00AECF40
  // FUNCTION: fn_52043
  void PakName::UpdateHash() {
    const std::size_t length = std::strlen(this->m_name);
    std::uint32_t hash = 5381;

    for (std::size_t i = 0; i < length; ++i) {
      hash = 33 * hash + static_cast<std::int8_t>(this->m_name[i]);
    }

    this->m_hash = hash;
  }

  // OFFSET: 0x00AECE20
  // FUNCTION: fn_18146
  bool PakName::operator==(const PakName& other) const {
    if (this->m_hash != other.m_hash) {
      return false;
    }

    return std::strcmp(this->m_name, other.m_name) == 0;
  }

  // OFFSET: 0x00AECE80
  // FUNCTION: fn_18147
  bool PakName::operator!=(const PakName& other) const {
    if (this->m_hash != other.m_hash) {
      return true;
    }

    return std::strcmp(this->m_name, other.m_name) != 0;
  }

  // OFFSET: 0x00AECEE0
  // FUNCTION: fn_18148
  bool PakName::operator<(const PakName& other) const {
    if (this->m_hash != other.m_hash) {
      return this->m_hash < other.m_hash;
    }

    return std::strcmp(this->m_name, other.m_name) < 0;
  }
}

namespace myGPack {
  // OFFSET: 0x005F7790
  // FUNCTION: fn_04046
  CReadPakFile::CReadPakFile() : m_handle(INVALID_HANDLE_VALUE), m_size(0) {
  }
  // OFFSET: 0x005F7810
  // FUNCTION: fn_04047
  void CReadPakFile::Close() {
    if (this->m_handle) {
      CloseHandle(this->m_handle);
      this->m_handle = nullptr;
    }
  }
  // OFFSET: 0x005F7890
  // FUNCTION: fn_04048
  bool CWritePakFile::Open(const char* filename) {
    this->m_handle = CreateFileA(filename, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_ALWAYS, FILE_FLAG_WRITE_THROUGH | FILE_ATTRIBUTE_NORMAL, nullptr);
    if (this->m_handle != INVALID_HANDLE_VALUE) {
      LARGE_INTEGER size;

      GetFileSizeEx(this->m_handle, &size);
      this->m_size = static_cast<std::uint64_t>(size.QuadPart);
      return true;
    }

    return false;
  }
  // OFFSET: 0x005F79C0
  // FUNCTION: fn_04050
  bool CWritePakFile::Write(std::uint64_t offset, const void* bytes, std::uint32_t length) {
    LARGE_INTEGER position;
    position.QuadPart = static_cast<std::int64_t>(offset);
    SetFilePointerEx(this->m_handle, position, nullptr, FILE_BEGIN);

    DWORD written;
    if (!WriteFile(this->m_handle, bytes, length, &written, nullptr) || written != length) {
      return false;
    }

    if (this->m_size < offset + length) {
      this->m_size = offset + length;
    }

    return true;
  }
}

// OFFSET: 0x00AECA50
// FUNCTION: fn_18139
void CMemMapPakFile::Close() {
  if (this->m_windowSize && this->m_view) {
    UnmapViewOfFile(this->m_view);
    this->m_view = nullptr;
  }

  if (this->m_mapping) {
    CloseHandle(this->m_mapping);
    this->m_mapping = nullptr;
  }

  if (this->m_handle) {
    CloseHandle(this->m_handle);
    this->m_handle = nullptr;
  }
}

