#include "Client/Application/ApplicationWindow.h"
#include "Client/Application/ErrorDialog.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "File/DirectoryRemoval.h"
#include "File/FileCreation.h"
#include "File/FileEnumeration.h"
#include "Network/TextEncoding.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Layout/WindowCoordinates.h"
#include "Utility/Math/RadialGrid.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/GroupedInteger.h"
#include "Utility/Text/GuidParse.h"
#include "Utility/Text/TextEscapes.h"
#include "Utility/Text/Tokenizer.h"

#include <algorithm>
#include <atlconv.h>
#include <cctype>
#include <chrono>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <direct.h>
#include <fstream>
#include <io.h>
#include <list>
#include <malloc.h>
#include <share.h>
#include <string>
#include <string_view>
#include <sys/stat.h>
#include <thread>
#include <windows.h>

namespace {
  // OFFSET: 0x00AF8730
  // FUNCTION: fn_18263
  void GroupDigits(const char* digits, int length, char* output, int capacity) {
    int written = 0;

    if (digits[0] == '-') {
      written = 1;
      output[0] = '-';
      --length;
    }

    int phase = 3 * (length / 3) - length + 2;
    for (int index = written; digits[index] != '\0'; phase = (phase + 1) % 3) {
      if (capacity <= written) {
        break;
      }

      output[written++] = digits[index++];

      if (phase == 1) {
        if (capacity <= written) {
          break;
        }

        output[written++] = ',';
      }
    }

    output[written - 1] = '\0';
  }
}

namespace {
  // OFFSET: 0x00AFA440
  // FUNCTION: fn_18290
  int Scan(const char* text, std::size_t bytes, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const int count = __stdio_common_vsscanf(_CRT_INTERNAL_LOCAL_SCANF_OPTIONS | _CRT_INTERNAL_SCANF_SECURECRT, text, bytes, format, nullptr, arguments);
    va_end(arguments);

    return count;
  }
}

// OFFSET: 0x00AF4050
// FUNCTION: fn_18243
std::string ToUtf8(const std::string& text, UINT codePage) {
  std::wstring wide = DecodeText(codePage, text);
  if (wide.empty()) {
    return "";
  }

  std::string result = EncodeText(CP_UTF8, wide);
  if (result.empty()) {
    return "";
  }

  return result;
}

// OFFSET: 0x00AF41D0
// FUNCTION: fn_18244
void DecodeTextEscapes(std::string& text) {
  for (std::size_t position = text.find("\\r"); position != std::string::npos; position = text.find("\\r")) {
    text.replace(position, 2, "\r");
  }

  for (std::size_t position = text.find("\\n"); position != std::string::npos; position = text.find("\\n")) {
    text.replace(position, 2, "\n");
  }

  for (std::size_t position = text.find("\\\""); position != std::string::npos; position = text.find("\\\"")) {
    text.replace(position, 2, "\"");
  }
}

// OFFSET: 0x00AF4370
// FUNCTION: fn_51979
std::string FormatHexBytes(const char* bytes) {
  if (bytes == nullptr) {
    return "";
  }

  const int length = static_cast<int>(std::strlen(bytes));
  std::string result = "";
  result += FormatOwnedString("0x%02x", static_cast<unsigned char>(bytes[0]));
  for (int index = 1; index < length; ++index) {
    result += FormatOwnedString(", 0x%02x", static_cast<unsigned char>(bytes[index]));
  }

  return result;
}

// OFFSET: 0x00AF4520
// FUNCTION: fn_51897
bool CopyTextToClipboard(std::string text) {
  if (!text.empty()) {
    HGLOBAL memory = GlobalAlloc(GHND, text.size() + 1);
    void* data = GlobalLock(memory);
    std::memcpy(data, text.c_str(), text.size());
    GlobalUnWire(memory);
    if (OpenClipboard(hWnd)) {
      EmptyClipboard();
      SetClipboardData(CF_TEXT, memory);
      CloseClipboard();
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00AF45E0
// FUNCTION: fn_18245
void RemoveDirectoryTree(const char* path) {
  std::list<std::string> files;
  std::list<std::string> directories;
  WIN32_FIND_DATAA found{};
  char filename[2048];
  std::strcpy(filename, path);
  std::strcat(filename, "\\*.*");
  HANDLE search = FindFirstFileA(filename, &found);
  if (search == INVALID_HANDLE_VALUE) {
    FindClose(search);
  } else {
    std::string dot(".");
    std::string dotdot("..");
    if (dot != found.cFileName && dotdot != found.cFileName) {
      if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        directories.push_back(found.cFileName);
      } else {
        files.push_back(found.cFileName);
      }
    }
    while (FindNextFileA(search, &found)) {
      if (dot != found.cFileName && dotdot != found.cFileName) {
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
          directories.push_back(found.cFileName);
        } else {
          files.push_back(found.cFileName);
        }
      }
    }
    FindClose(search);

    std::strcpy(filename, path);
    std::strcat(filename, "\\");
    for (auto it = files.begin(); it != files.end(); ++it) {
      const std::string& file = *it;
      _chmod((filename + file).c_str(), _S_IWRITE);
      _unlink((filename + file).c_str());
    }
    for (auto it = directories.begin(); it != directories.end(); ++it) {
      const std::string& directory = *it;
      RemoveDirectoryTree((filename + directory).c_str());
    }
  }
  _rmdir(path);
}

// OFFSET: 0x00AF4E00
// FUNCTION: fn_51888
std::string FormatByteSize(std::uint64_t bytes, unsigned int precision) {
  const std::string_view units[] = {"Bytes", "KB", "MB", "GB", "TB"};
  double value = static_cast<double>(bytes);
  unsigned int unit = 0;
  while (value >= 1024.0 && unit < 4) {
    value /= 1024.0;
    ++unit;
  }

  return std::format("{:.{}f} {}", value, unit == 0 ? 0 : precision, units[unit]);
}

// OFFSET: 0x00AF4F50
// FUNCTION: fn_51890
std::vector<RadialGridPoint> GenerateDiamondGrid(const RadialGridPoint& center, int radius) {
  std::vector<RadialGridPoint> points;
  points.reserve(2 * radius * (radius + 1) + 1);
  float pointX;
  float pointY;

  for (int x = -radius; x <= radius; ++x) {
    const int extent = radius - std::abs(x);
    for (int y = -extent; y <= extent; ++y) {
      pointX = static_cast<float>(x) + center.x;
      pointY = static_cast<float>(y) + center.y;
      points.emplace_back(pointX, pointY);
    }
  }

  return points;
}

// OFFSET: 0x00AF5080
// FUNCTION: fn_18246
void EnumerateFileNames(std::list<std::string>& names, const char* directory, const char* pattern) {
  std::string search(directory);
  search.append(pattern);
  WIN32_FIND_DATAA found{};
  HANDLE handle = FindFirstFileA(search.c_str(), &found);
  if (handle == INVALID_HANDLE_VALUE) {
    FindClose(handle);
    return;
  }

  const std::string current(".");
  const std::string parent("..");
  if (current != found.cFileName && parent != found.cFileName) {
    names.push_back(std::string(found.cFileName));
  }

  while (FindNextFileA(handle, &found)) {
    if (current != found.cFileName && parent != found.cFileName) {
      names.push_back(std::string(found.cFileName));
    }
  }
  FindClose(handle);
}

// OFFSET: 0x00AF5510
// FUNCTION: fn_18247
void EnumerateFileNames(std::vector<std::string>& names, const char* directory, const char* pattern) {
  std::string search(directory);
  search.append(pattern);
  WIN32_FIND_DATAA found{};
  HANDLE handle = FindFirstFileA(search.c_str(), &found);
  if (handle == INVALID_HANDLE_VALUE) {
    FindClose(handle);
    return;
  }

  const std::string current(".");
  const std::string parent("..");
  if (current != found.cFileName && parent != found.cFileName) {
    names.push_back(std::string(found.cFileName));
  }

  while (FindNextFileA(handle, &found)) {
    if (current != found.cFileName && parent != found.cFileName) {
      names.push_back(std::string(found.cFileName));
    }
  }
  FindClose(handle);
}

// OFFSET: 0x00AF5970
// FUNCTION: fn_18248
void CTokenizer::Parse(std::istream& input) {
  char text[1024];
  input.getline(text, sizeof(text));
  this->Parse(std::string(text));
}

// OFFSET: 0x00AF5AB0
// FUNCTION: fn_51967
int ParseGroupedInteger(const char* text) {
  int value;
  const int length = static_cast<int>(std::strlen(text));
  if (length > 3) {
    std::string filtered = "";
    std::string character = "";
    for (int index = 0; index < length; ++index) {
      character = text[index];
      if (std::strcmp(character.c_str(), ",") != 0 && std::strcmp(character.c_str(), "-") != 0) {
        filtered += text[index];
      }
    }

    const int count = static_cast<int>(std::strlen(filtered.c_str()));
    std::string digits = filtered;
    if (count > 9) {
      char* buffer = new char[count];
      std::strcpy(buffer, digits.c_str());
      digits = "";
      for (int index = 0; index < 9; ++index) {
        digits += buffer[index];
      }
    }

    value = std::atoi(digits.c_str());
  } else {
    value = std::atoi(text);
  }

  return value;
}

// OFFSET: 0x00AF60E0
// FUNCTION: fn_18249
char* FormatGroupedInteger(std::int64_t value, char* output, int capacity) {
  if (output && capacity > 0) {
    char digits[32];
    const int length = _snprintf_s(digits, _TRUNCATE, "%I64d", value);
    GroupDigits(digits, length, output, capacity);
  }

  return output;
}

// OFFSET: 0x00AF6140
// FUNCTION: fn_18250
char* FormatGroupedInteger(int value, char* output, int capacity) {
  if (output && capacity > 0) {
    char digits[32];
    const int length = _snprintf_s(digits, _TRUNCATE, "%d", value);
    GroupDigits(digits, length, output, capacity);
  }

  return output;
}

// OFFSET: 0x00AF61A0
// FUNCTION: fn_18251
std::vector<RadialGridPoint> GenerateRadialGrid(const RadialGridPoint& center, int radius) {
  std::vector<RadialGridPoint> points;
  const std::uint32_t diameter = static_cast<std::uint32_t>(radius) * 2u + 1u;
  points.reserve(diameter * diameter);
  float pointX;
  float pointY;

  for (int x = -radius; x <= radius; ++x) {
    for (int y = -radius; y <= radius; ++y) {
      pointX = static_cast<float>(x) + center.x;
      pointY = static_cast<float>(y) + center.y;
      points.emplace_back(pointX, pointY);
    }
  }

  return points;
}

// OFFSET: 0x00AF62D0
// FUNCTION: fn_18252
std::string FormatOwnedString(const char* format, ...) {
  char buffer[4096];
  va_list arguments;

  va_start(arguments, format);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, format, arguments);
  va_end(arguments);

  return std::string(buffer);
}

// OFFSET: 0x00AF63B0
// FUNCTION: fn_51892
std::string FormatGuid(const GUID& value, bool braced) {
  char text[40];
  FormatGuid(text, sizeof(text), value, braced);
  return text;
}

// OFFSET: 0x00AF64A0
// FUNCTION: fn_18253
bool WindowBoundsOverlap(const int first[4], const int second[4]) {
  enum : int { left = 0, top = 1, right = 2, bottom = 3 };
  return first[right] > second[left] && first[left] < second[right] && first[bottom] > second[top] && first[top] < second[bottom];
}

// OFFSET: 0x00AF64D0
// FUNCTION: fn_51908
bool ContainsHangul(const std::string& text) {
  if (text.size() < 3) {
    return false;
  }

  for (std::size_t index = 0; index < text.size() - 2; ++index) {
    const unsigned char first = text[index];
    const unsigned char second = text[index + 1];
    const unsigned char third = text[index + 2];
    if ((first & 0xF0) == 0xE0 && (second & 0xC0) == 0x80 && (third & 0xC0) == 0x80) {
      const unsigned int character = ((first & 0x0F) << 12) | ((second & 0x3F) << 6) | (third & 0x3F);
      if (character >= 0xAC00 && character <= 0xD7A3) {
        return true;
      }
    }
  }

  return false;
}

// OFFSET: 0x00AF6960
// FUNCTION: fn_18255
bool CreateDirectoryPath(std::string path) {
  if (path.empty()) {
    return false;
  }

  std::string::size_type end = path.find("\\");
  std::string::size_type separator = end;
  std::string prefix;
  std::string remaining(path);
  while (path.size() != prefix.size()) {
    prefix = path.substr(0, end);
    remaining = remaining.substr(separator + 1);
    separator = remaining.find("\\");
    end = separator == std::string::npos ? path.size() : end + separator + 1;
    if (_access(prefix.c_str(), 0) != 0 && _mkdir(prefix.c_str()) != 0) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00AF6DD0
// FUNCTION: fn_52071
void CTokenizer::LowercaseTokens() {
  for (unsigned int index = 0; index < this->tokens.size(); ++index) {
    std::string& token = this->tokens[index];
    for (unsigned int position = 0; position < token.size(); ++position) {
      if (token[position] > 0) {
        if (std::isupper(token[position]) != 0) {
          token[position] += 32;
        }
      } else {
        ++position;
      }
    }
  }
}

// OFFSET: 0x00AF6EA0
// FUNCTION: fn_18256
std::string CreateUniqueFileName(const std::string& filename) {
  char drive[MAX_PATH]{};
  char directory[MAX_PATH]{};
  char name[MAX_PATH]{};
  char extension[MAX_PATH]{};
  _splitpath_s(filename.c_str(), drive, sizeof(drive), directory, sizeof(directory), name, sizeof(name), extension, sizeof(extension));
  std::string parent = FormatOwnedString("%s%s", drive, directory);
  CreateDirectoryPath(parent);

  int index = 0;
  std::string result(filename);
  while (_access(result.c_str(), 0) == 0) {
    result = static_cast<const std::string&>(FormatOwnedString("%s%s%s(%d)%s", drive, directory, name, ++index, extension));
  }
  std::ofstream output(result);
  output.close();
  return result;
}

// OFFSET: 0x00AF7110
// FUNCTION: fn_18257
void LowercaseText(std::string& text) {
  for (unsigned index = 0; index < text.size(); ++index) {
    if (static_cast<signed char>(text[index]) > 0) {
      if (std::isupper(text[index]) != 0) {
        text[index] += 32;
      }
    } else {
      ++index;
    }
  }
}

// OFFSET: 0x00AF7170
// FUNCTION: fn_51563
void CTokenizer::UppercaseTokens() {
  for (unsigned int index = 0; index < this->tokens.size(); ++index) {
    std::string& token = this->tokens[index];
    for (unsigned int position = 0; position < token.size(); ++position) {
      if (token[position] > 0) {
        if (std::islower(token[position]) != 0) {
          token[position] -= 32;
        }
      } else {
        ++position;
      }
    }
  }
}

// OFFSET: 0x00AF7240
// FUNCTION: fn_51567
void ShowExitMessageBox(const char* text, const char* caption, const std::chrono::seconds& timeout) {
  std::thread closer([&] {
    std::this_thread::sleep_for(timeout);
    ExitProcess(1);
  });
  MessageBoxA(nullptr, text, caption, MB_OK);
  closer.detach();
}

// OFFSET: 0x00AF7340
// FUNCTION: fn_51572
void ShowTimedMessageBox(const char* text, const char* caption, const std::chrono::seconds& timeout) {
  std::thread closer([&] {
    std::this_thread::sleep_for(timeout);
    SendMessageA(FindWindowA(nullptr, caption), WM_CLOSE, 0, 0);
  });
  MessageBoxA(nullptr, text, caption, MB_OK);
  closer.detach();
}

// OFFSET: 0x00AF7450
// FUNCTION: fn_18258
std::wstring DecodeText(UINT codePage, const std::string& text) {
  const int length = MultiByteToWideChar(codePage, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
  if (length == 0) {
    return L"";
  }
  BSTR converted = SysAllocStringLen(nullptr, length);
  if (converted == nullptr) {
    return L"";
  }
  if (MultiByteToWideChar(codePage, 0, text.data(), static_cast<int>(text.size()), converted, length) == 0) {
    SysFreeString(converted);
    return L"";
  }
  std::wstring result(converted);
  SysFreeString(converted);
  return result;
}

// OFFSET: 0x00AF75B0
// FUNCTION: fn_18259
int FormatGuid(char* text, std::size_t bytes, const GUID& value, bool braced) {
  const char* format =
    braced ? "{%08X-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX}" : "%08X-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX";
  return StringFormat(
    text, bytes, static_cast<std::size_t>(-1), format, value.Data1, value.Data2, value.Data3, value.Data4[0], value.Data4[1], value.Data4[2], value.Data4[3],
    value.Data4[4], value.Data4[5], value.Data4[6], value.Data4[7]
  );
}

// OFFSET: 0x00AF7610
// FUNCTION: fn_18260
int ParseGuid(const char* text, std::size_t bytes, GUID& output, bool braced) {
  const char* format = braced ? "{%8X-%4hX-%4hX-%2hhX%2hhX-%2hhX%2hhX%2hhX%2hhX%2hhX%2hhX}" : "%8X-%4hX-%4hX-%2hhX%2hhX-%2hhX%2hhX%2hhX%2hhX%2hhX%2hhX";
  const int count = Scan(
    text, bytes, format, &output.Data1, &output.Data2, &output.Data3, &output.Data4[0], &output.Data4[1], &output.Data4[2], &output.Data4[3], &output.Data4[4],
    &output.Data4[5], &output.Data4[6], &output.Data4[7]
  );
  return count == 11 ? 1 : count == EOF ? -1 : 0;
}

// OFFSET: 0x00AF7680
// FUNCTION: fn_18261
void CTokenizer::Parse(const std::string& text) {
  enum class State { Token = 1, Whitespace = 2 };
  char token[1024];
  unsigned int length = 0;
  State state = State::Token;
  const int size = static_cast<int>(text.size());
  this->tokens.erase(this->tokens.begin(), this->tokens.end());

  int index = 0;
  for (; index < size; ++index) {
    switch (state) {
    case State::Token:
      if (text[index] == '/' && text[index + 1] == '/') {
        return;
      }

      if (std::iswspace(static_cast<wchar_t>(text[index])) && text[index] >= 0) {
        if (index != 0) {
          token[length] = '\0';
          this->tokens.push_back(std::string(token));
          length = 0;
        }
        state = State::Whitespace;
      } else {
        token[length++] = text[index];
      }
      break;
    case State::Whitespace:
      if (!std::iswspace(static_cast<wchar_t>(text[index])) || text[index] < 0) {
        --index;
        state = State::Token;
      }
      break;
    }
  }

  if (state != State::Whitespace && index != 0) {
    token[length] = '\0';
    this->tokens.push_back(std::string(token));
  }
}

// OFFSET: 0x00AF82D0
// FUNCTION: fn_18262
const char* ReverseFindChar(const char* text, char target) {
  for (const char* current = text + std::strlen(text) - 1; current >= text; --current) {
    if (*current == target) {
      return current;
    }
  }

  return nullptr;
}

// OFFSET: 0x00AF8310
// FUNCTION: fn_51574
GUID ParseGuid(const std::string& text, bool braced) {
  GUID parsed;

  if (ParseGuid(text.data(), text.size(), parsed, braced) == 1) {
    return parsed;
  }

  return g_defaultDrawGuidDX7;
}

// OFFSET: 0x00AF87B0
// FUNCTION: fn_18264
std::string FromUtf8(const std::string& text, UINT codePage) {
  std::wstring wide = DecodeText(CP_UTF8, text);
  if (wide.empty()) {
    return "";
  }

  std::string result = EncodeText(codePage, wide);
  if (result.empty()) {
    return "";
  }

  return result;
}

// OFFSET: 0x00AF8930
// FUNCTION: fn_18265
std::string EncodeText(UINT codePage, const std::wstring& text) {
  const int length = WideCharToMultiByte(codePage, 0, text.c_str(), -1, nullptr, 0, nullptr, nullptr);
  if (length == 0) {
    return "";
  }
  char* converted = new char[length];
  if (converted == nullptr) {
    return "";
  }
  if (WideCharToMultiByte(codePage, 0, text.c_str(), -1, converted, length, nullptr, nullptr) == 0) {
    delete[] converted;
    return "";
  }
  std::string result(converted);
  delete[] converted;
  return result;
}
