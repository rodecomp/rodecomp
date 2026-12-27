#include "Utility/Text/StringUtil.h"
#include "Utility/Text/Base64.h"
#include "Archive/GPak.h"
#include "Archive/PakCipher.h"
#include "Utility/Threading/NSyncObject.h"
#include "Utility/Zlib.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <ranges>
#include <sstream>

// OFFSET: 0x00AEB710
// FUNCTION: fn_18127
bool CGPak::Extract(const myGPack::PakEntry* entry, void* buffer) {
  NSyncObject lock(&this->m_criticalSection);
  const std::uint8_t* mapped = this->m_file->Read(entry->dataOffset + 46, entry->alignedSize);
  if (!mapped) {
    return false;
  }
  if (static_cast<signed char>(entry->flags) < 0) {
    return this->m_auxiliary.Extract(
      entry->name.m_name, std::span<const std::uint8_t>(mapped, entry->alignedSize), this->m_scratch,
      std::span<std::uint8_t>(static_cast<std::uint8_t*>(buffer), entry->originalSize), false
    );
  }

  int decodedLength = 0;
  const char* name = entry->name.m_name;
  const char* end = name + std::strlen(name);
  const char* basename = name;
  for (const char* current = name; current < end; ++current) {
    if (*current == '\\' || *current == '/') {
      basename = current + 1;
    }
  }
  const int nameLength = static_cast<int>(end - basename);
  std::uint8_t key[8];
  key[0] = 'n';
  key[7] = 'k';
  if (nameLength < 6) {
    std::memcpy(key + 1, basename, nameLength);
    std::memcpy(key + 1 + nameLength, basename, 6 - nameLength);
  } else {
    std::memcpy(key + 1, basename, 6);
  }
  myGPack::PakCipher cipher(key);
  const std::uint8_t* source;
  if (entry->flags & myGPack::PAK_ENTRY_ENCRYPT_MIXED) {
    const std::uint32_t size = entry->compressedSize;
    int magnitude;
    if (size >= 1000000000u) {
      magnitude = 9;
    } else if (size >= 100000000u) {
      magnitude = 8;
    } else if (size >= 10000000u) {
      magnitude = 7;
    } else if (size >= 1000000u) {
      magnitude = 6;
    } else if (size >= 100000u) {
      magnitude = 5;
    } else if (size >= 10000u) {
      magnitude = 4;
    } else if (size >= 1000u) {
      magnitude = 3;
    } else if (size >= 100u) {
      magnitude = 2;
    } else {
      magnitude = size >= 10u ? 1 : 0;
    }
    cipher.Decode(mapped, static_cast<int>(entry->alignedSize), this->m_scratch.empty() ? nullptr : this->m_scratch.data(), &decodedLength, magnitude + 1);
    source = this->m_scratch.empty() ? nullptr : this->m_scratch.data();
  } else if (entry->flags & myGPack::PAK_ENTRY_ENCRYPT_HEADER) {
    cipher.DecodePrefix(mapped, static_cast<int>(entry->alignedSize), this->m_scratch.empty() ? nullptr : this->m_scratch.data(), &decodedLength);
    source = this->m_scratch.empty() ? nullptr : this->m_scratch.data();
  } else {
    decodedLength = entry->compressedSize;
    source = mapped;
  }
  if (entry->flags & 1) {
    unsigned long outputSize = entry->originalSize;
    uncompress(static_cast<std::uint8_t*>(buffer), &outputSize, source, decodedLength);
  } else {
    std::memcpy(buffer, source, entry->originalSize);
  }
  return true;
}

// OFFSET: 0x0058A4D0
// FUNCTION: fn_02757
unsigned int CountCharacters(WORD codePage, const char* text, const char* end) {
  constexpr DWORD reservedFlags = 0;
  if (text == nullptr) {
    return 0;
  }

  unsigned int count = 0;
  while (*text != '\0' && (end == nullptr || text < end)) {
    text = CharNextExA(codePage, text, reservedFlags);
    if (end != nullptr && end < text) {
      break;
    }
    ++count;
  }
  return count;
}

namespace {
constexpr int utf8ContinuationMask = 0xC0;
constexpr int utf8ContinuationPrefix = 0x80;
}

// OFFSET: 0x0058A520
// FUNCTION: fn_51533
unsigned int CountUtf8Characters(const char* text, const char* end) {
  if (text == nullptr) {
    return 0;
  }

  unsigned int count = 0;
  while (*text != '\0' && (end == nullptr || text < end)) {
    if ((*text & utf8ContinuationMask) != utf8ContinuationPrefix) {
      ++count;
    }
    ++text;
  }
  return count;
}

// OFFSET: 0x0058A570
// FUNCTION: fn_51534
unsigned int GetWholeCharacterLength(WORD codePage, const char* text, const char* end) {
  constexpr DWORD reservedFlags = 0;
  if (text == nullptr) {
    return 0;
  }

  const char* current = text;
  while (*current != '\0' && (end == nullptr || current < end)) {
    const char* next = CharNextExA(codePage, current, reservedFlags);
    if (end != nullptr && end < next) {
      break;
    }
    current = next;
  }
  return current - text;
}

// OFFSET: 0x0058A5C0
// FUNCTION: fn_51535
const char* NextUtf8Character(const char* text) {
  if (text == nullptr) {
    return nullptr;
  }

  do {
    if (*text == '\0') {
      break;
    }
    ++text;
  } while ((*text & utf8ContinuationMask) == utf8ContinuationPrefix);
  return text;
}

// OFFSET: 0x0058A5F0
// FUNCTION: fn_51536
const char* PreviousUtf8Character(const char* begin, const char* text) {
  if (text == nullptr) {
    return nullptr;
  }

  do {
    if (begin == text) {
      break;
    }
    --text;
  } while ((*text & utf8ContinuationMask) == utf8ContinuationPrefix);
  return text;
}

// OFFSET: 0x0058A620
// FUNCTION: fn_02758
bool ContainsText(const std::string& text, std::string_view pattern) {
  return text.find(pattern) != std::string::npos;
}

// OFFSET: 0x0058A650
// FUNCTION: fn_51537
std::string GetFileNameWithoutExtension(const std::string& path) {
  std::string name = GetFileName(path);
  RemoveExtension(name);
  return name;
}

// OFFSET: 0x0058A740
// FUNCTION: fn_51539
std::string GetDirectoryName(const std::string& path) {
  std::size_t position = path.find_last_of("\\/");
  if (position != std::string::npos) {
    return path.substr(0, position);
  }
  return "";
}

// OFFSET: 0x0058A7F0
// FUNCTION: fn_51541
std::string GetExtension(const std::string& path) {
  std::size_t position = path.rfind('.');
  if (position == std::string::npos) {
    return std::string();
  }

  std::size_t separator = path.find_last_of("\\/");
  if (separator != std::string::npos && position < separator) {
    return std::string();
  }
  return path.substr(position);
}

// OFFSET: 0x0058A8F0
// FUNCTION: fn_02759
std::string GetFileName(const std::string& path) {
  std::size_t position = path.find_last_of("\\/");
  if (position != std::string::npos) {
    return path.substr(position + 1);
  }
  return path;
}

// OFFSET: 0x0058AAF0
// FUNCTION: fn_02761
bool IsNullOrEmpty(const char* text) {
  return text == nullptr || std::strlen(text) == 0;
}

// OFFSET: 0x0058AB20
// FUNCTION: fn_51543
bool IsValidUtf8(std::string_view text) {
  std::size_t position = 0;
  while (position < text.size()) {
    unsigned char byte = text[position++];
    unsigned int character;
    unsigned int length;
    if ((byte & 0x80) == 0) {
      character = byte & 0x7F;
      length = 1;
    } else if ((byte & 0xE0) == 0xC0) {
      character = byte & 0x1F;
      length = 2;
    } else if ((byte & 0xF0) == 0xE0) {
      character = byte & 0x0F;
      length = 3;
    } else if ((byte & 0xF8) == 0xF0) {
      character = byte & 0x07;
      length = 4;
    } else {
      return false;
    }

    for (unsigned int index = 1; index < length; ++index) {
      if (text.size() <= position) {
        return false;
      }

      byte = text[position++];
      if ((byte & 0xC0) != 0x80) {
        return false;
      }
      character = (character << 6) | (byte & 0x3F);
    }

    if (character > 0x10FFFF) {
      return false;
    }
    if (character >= 0xD800 && character <= 0xDFFF) {
      return false;
    }
    if (character <= 0x7F && length != 1) {
      return false;
    }
    if (character >= 0x80 && character <= 0x7FF && length != 2) {
      return false;
    }
    if (character >= 0x800 && character <= 0xFFFF && length != 3) {
      return false;
    }
    if (character >= 0x10000 && character <= 0x1FFFFF && length != 4) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x0058AC30
// FUNCTION: fn_02762
int RemoveAll(std::string& text, std::string_view pattern) {
  return ReplaceAll(text, pattern, "");
}

// OFFSET: 0x0058AC60
// FUNCTION: fn_02763
int ReplaceAll(std::string& text, std::string_view pattern, std::string_view replacement) {
  int count = 0;
  std::size_t position = 0;
  while ((position = text.find(pattern.data(), position, pattern.size())) != std::string::npos) {
    text.replace(position, pattern.size(), replacement.data(), replacement.size());
    position += replacement.size();
    ++count;
  }
  return count;
}

// OFFSET: 0x0058AE30
// FUNCTION: fn_02764
std::string FormatDecimal(double value, int precision, bool trimZeros) {
  double scale = std::pow(10.0, precision);
  double inverseScale = std::pow(0.1, precision);
  double rounded = std::round(value * scale) * inverseScale;

  std::ostringstream stream;
  stream << std::fixed << std::setprecision(precision) << rounded;
  std::string result = stream.str();

  if (trimZeros) {
    result.erase(result.find_last_not_of('0') + 1);
    if (result.back() == '.') {
      result.pop_back();
    }
  }
  return result;
}

// OFFSET: 0x0058B170
// FUNCTION: fn_02765
std::vector<std::string> Split(std::string_view text, std::string_view delimiter) {
  auto parts = text | std::views::split(delimiter) | std::views::transform([](auto&& part) { return std::string_view(part.begin(), part.end()); });
  std::vector<std::string> result(parts.begin(), parts.end());
  return result;
}

// OFFSET: 0x0058B3A0
// FUNCTION: fn_51546
void RemoveExtension(std::string& path) {
  std::size_t position = path.rfind('.');
  if (position == std::string::npos) {
    return;
  }

  std::size_t separator = path.find_last_of("\\/");
  if (separator != std::string::npos && position < separator) {
    return;
  }
  path.resize(position);
}

// OFFSET: 0x0058B430
// FUNCTION: fn_51554
void RemoveFileName(std::string& path) {
  std::size_t position = path.find_last_of("\\/");
  if (position != std::string::npos) {
    path.resize(position);
  }
}

// OFFSET: 0x0058B480
// FUNCTION: fn_51562
void ToLower(std::string& text) {
  std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
}

// OFFSET: 0x0058B4C0
// FUNCTION: fn_51573
std::string ToLowerCopy(std::string text) {
  ToLower(text);
  return text;
}

// OFFSET: 0x0058B5F0
// FUNCTION: fn_51583
void ToUpper(std::string& text) {
  std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
}

// OFFSET: 0x0058B630
// FUNCTION: fn_51590
std::string ToUpperCopy(std::string text) {
  ToUpper(text);
  return text;
}

// OFFSET: 0x0058B760
// FUNCTION: fn_51624
void Trim(std::string& text, std::string_view characters) {
  TrimLeft(text, characters);
  TrimRight(text, characters);
}

// OFFSET: 0x0058B790
// FUNCTION: fn_51627
std::string TrimCopy(std::string_view text, std::string_view characters) {
  std::string result(text);
  Trim(result, characters);
  return result;
}

// OFFSET: 0x0058B830
// FUNCTION: fn_02766
void TrimRight(std::string& text, std::string_view characters) {
  if (characters.empty()) {
    text.erase(std::find_if(text.rbegin(), text.rend(), [](char c) { return !std::isspace(static_cast<unsigned char>(c)); }).base(), text.end());
    return;
  }
  text.erase(text.find_last_not_of(characters) + 1);
}

// OFFSET: 0x0058B9A0
// FUNCTION: fn_51631
std::string TrimRightCopy(std::string_view text, std::string_view characters) {
  std::string result(text);
  TrimRight(result, characters);
  return result;
}

// OFFSET: 0x0058BA30
// FUNCTION: fn_02767
void TrimLeft(std::string& text, std::string_view characters) {
  if (characters.empty()) {
    auto first = std::find_if(text.begin(), text.end(), [](unsigned char c) { return !std::isspace(c); });
    text.erase(text.begin(), first);
    return;
  }
  text.erase(0, text.find_first_not_of(characters));
}

// OFFSET: 0x0058BB70
// FUNCTION: fn_52726
std::string TrimLeftCopy(std::string_view text, std::string_view characters) {
  std::string result(text);
  TrimLeft(result, characters);
  return result;
}

// OFFSET: 0x0058BC00
// FUNCTION: fn_52738
std::string Truncate(std::string text, std::size_t length, std::string_view suffix) {
  if (text.length() > length) {
    if (length < suffix.length()) {
      return std::string(suffix.substr(0, length));
    }

    text.resize(length - suffix.length());
    return text + std::string(suffix);
  }

  return text;
}

// OFFSET: 0x00619CF0
// FUNCTION: fn_04412
std::string Base64Decode(const std::string& encoded, bool removeLinebreaks) {
  return DecodeBase64(encoded, removeLinebreaks);
}

