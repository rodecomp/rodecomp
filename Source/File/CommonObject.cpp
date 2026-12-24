#include "File/CommonObject.h"
#include "Client/Input/InputCharset.h"
#include "File/File.h"
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>

// OFFSET: 0x005B7C30
// FUNCTION: fn_51917
int CCommonObject::DetectEncoding(const unsigned char* data, unsigned int size) const {
  enum : int { noBom = 0, utf8Bom = 3, utf16LittleEndianBom = 5, utf16BigEndianBom = 7 };
  if (size >= 2) {
    if (data[0] == 0xFF && data[1] == 0xFE) {
      return utf16LittleEndianBom;
    }

    if (data[0] == 0xFE && data[1] == 0xFF) {
      return utf16BigEndianBom;
    }
  }

  if (size >= 3 && data[0] == 0xEF && data[1] == 0xBB && data[2] == 0xBF) {
    return utf8Bom;
  }

  return noBom;
}

// OFFSET: 0x005B7C90
// FUNCTION: fn_03417
void CCommonObject::Clear() {
  for (auto it = this->m_buffers.begin(); it != this->m_buffers.end(); ++it) {
    if (*it) {
      delete[] *it;
    }
  }
  this->m_buffers.clear();
}

// OFFSET: 0x005B8810
// FUNCTION: fn_03422
bool CCommonObject::LoadTokens(std::vector<char*>& tokens, const char* name, int mode) {
  tokens.clear();

  if (tokens.capacity() < 4096) {
    tokens.reserve(4096);
  }

  CFile file;

  if (g_serverLanguage) {
    name = g_serverLanguage->ServiceName(name);
  }

  if (!file.Open(name, 0, true, false)) {
    return false;
  }

  const int size = static_cast<int>(file.GetSize());
  char* buffer = new char[size + 1];
  file.Read(buffer, size);
  buffer[size] = '\0';
  file.Close();
  char* start = buffer;

  for (int index = 0; index < size; ++index) {
    switch (buffer[index]) {
    case '\n':
      start = buffer + index + 1;
      break;
    case '\r':
      buffer[index] = '\0';

      if (start && *start != '\0' && mode != COMMON_OBJECT_TOKENS_HASH && std::strncmp(start, "//", 2) != 0) {
        tokens.emplace_back(start);
      }

      start = buffer + index + 1;
      break;
    case '#':
      if (std::strncmp(start, "//", 2) != 0) {
        buffer[index] = '\0';
        tokens.emplace_back(start);

        if (mode == COMMON_OBJECT_TOKENS_HASH_OR_LINE_WITH_SENTINEL) {
          tokens.push_back(nullptr);
        }

        start = buffer + index + 1;
      }

      break;
    default:
      break;
    }
  }

  this->m_buffers.push_back(buffer);
  return true;
}
