#include "File/NFileLog.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Threading/NSyncObject.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <io.h>

// OFFSET: 0x00732D60
// FUNCTION: fn_51757
NFileLog::NFileLog(const char* directoryName, const char* filePrefix, bool enabled)
    : enabled(enabled), fileIndex(0), fileSize(0) {
  this->initialized = false;
  InitializeCriticalSection(&this->criticalSection);
  if (this->Initialize(directoryName, filePrefix)) {
    this->initialized = true;
  }
}

// OFFSET: 0x00732E70
// FUNCTION: fn_07589
bool NFileLog::Initialize(const char* directoryName, const char* filePrefix) {
  char currentDirectory[1024]{};
  GetCurrentDirectoryA(sizeof(currentDirectory), currentDirectory);
  StringFormat(this->directory, sizeof(this->directory), static_cast<std::size_t>(-1), "%s\\%s", currentDirectory, directoryName);
  CreateDirectoryA(this->directory, nullptr);
  SYSTEMTIME currentTime;
  GetLocalTime(&currentTime);
  StringFormat(this->prefix, sizeof(this->prefix), static_cast<std::size_t>(-1), "%s", filePrefix);
  this->year = currentTime.wYear;
  this->month = currentTime.wMonth;
  this->day = currentTime.wDay;

  this->DeleteExpiredLogs(this->directory, this->prefix, 180);

  int lastExisting = -1;
  int nextIndex = 0;
  bool reuse = false;
  for (;; ++nextIndex) {
    char candidate[1024]{};
    char base[1024]{};
    StringFormat(base, sizeof(base), static_cast<std::size_t>(-1), "%s\\%s(%04d%02d%02d)", this->directory, this->prefix, this->year, this->month, this->day);
    if (nextIndex == 0) {
      StringFormat(candidate, sizeof(candidate), static_cast<std::size_t>(-1), "%s.txt", base);
    } else {
      StringFormat(candidate, sizeof(candidate), static_cast<std::size_t>(-1), "%s-%04d.txt", base, nextIndex);
    }
    if (_access(candidate, 0) != 0) {
      if (lastExisting >= 0) {
        char filename[1024]{};
        char lastBase[1024]{};
        StringFormat(
          lastBase, sizeof(lastBase), static_cast<std::size_t>(-1), "%s\\%s(%04d%02d%02d)", this->directory, this->prefix, this->year, this->month, this->day
        );
        if (lastExisting == 0) {
          StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s.txt", lastBase);
        } else {
          StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s-%04d.txt", lastBase, lastExisting);
        }
        FILE* file = nullptr;
        if (fopen_s(&file, filename, "r") == 0 && file != nullptr) {
          std::fseek(file, 0, SEEK_END);
          this->fileSize = std::ftell(file);
          std::fclose(file);
          reuse = this->fileSize < 3145728;
        }
      }
      break;
    }
    lastExisting = nextIndex;
  }

  if (!reuse) {
    this->fileSize = 0;
    lastExisting = nextIndex;
  }
  this->fileIndex = lastExisting;
  return static_cast<unsigned>(lastExisting) <= 9999;
}

// OFFSET: 0x007332E0
// FUNCTION: fn_48905
void NFileLog::DeleteExpiredLogs(const char* directoryName, const char* prefix, unsigned days) {
  if (days > 365) {
    return;
  }

  __time32_t cutoffTime = _time32(nullptr) - days * 86400;
  const std::tm cutoff = *_localtime32(&cutoffTime);
  char cutoffPrefix[260]{};
  StringFormat(
    cutoffPrefix, sizeof(cutoffPrefix), static_cast<std::size_t>(-1), "%s(%04d%02d%2d)", prefix, cutoff.tm_year + 1900, cutoff.tm_mon, cutoff.tm_mday
  );
  char filename[1024]{};
  StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s\\%s*.*", directoryName, prefix);
  WIN32_FIND_DATAA found{};
  HANDLE search = FindFirstFileA(filename, &found);
  if (search != INVALID_HANDLE_VALUE) {
    do {
      if (std::strncmp(found.cFileName, cutoffPrefix, std::strlen(cutoffPrefix)) < 0) {
        char expired[260]{};
        StringFormat(expired, sizeof(expired), static_cast<std::size_t>(-1), "%s\\%s", directoryName, found.cFileName);
        _unlink(expired);
      }
    } while (FindNextFileA(search, &found));
    FindClose(search);
  }
}

// OFFSET: 0x007337E0
// FUNCTION: fn_51759
bool NFileLog::IsEnabled() const {
  if (!this) {
    return false;
  }

  return this->enabled;
}

// OFFSET: 0x007337F0
// FUNCTION: fn_51760
void NFileLog::SetEnabled(bool enabled) {
  if (this) {
    this->enabled = enabled;
  }
}

// INLINED
void NFileLog::BuildFileName(char* filename, std::size_t size, int index, int year, int month, int day) {
  char base[1024]{};
  StringFormat(base, sizeof(base), static_cast<std::size_t>(-1), "%s\\%s(%04d%02d%02d)", this->directory, this->prefix, year, month, day);
  if (index == 0) {
    StringFormat(filename, size, static_cast<std::size_t>(-1), "%s.txt", base);
  } else {
    StringFormat(filename, size, static_cast<std::size_t>(-1), "%s-%04d.txt", base, index);
  }
}

// INLINED
void NFileLog::Append(const char* file, int line, const char* message) {
  if (std::strrchr(file, '\\')) {
    file = std::strrchr(file, '\\') + 1;
  }

  NSyncObject lock(&this->criticalSection);
  SYSTEMTIME currentTime{};
  GetLocalTime(&currentTime);

  char filename[1024]{};
  int index = this->fileIndex;
  int& loggedYear = this->year;
  const int year = currentTime.wYear;
  const int day = currentTime.wDay;
  const int month = currentTime.wMonth;
  if (loggedYear != year || this->month != month || this->day != day) {
    loggedYear = year;
    this->month = month;
    this->day = day;
    this->fileIndex = 0;
    this->fileSize = 0;
    index = 0;
  }

  {

  char base[1024]{};
  StringFormat(base, sizeof(base), static_cast<std::size_t>(-1), "%s\\%s(%04d%02d%02d)", this->directory, this->prefix, year, month, day);
  if (index == 0) {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s.txt", base);
  } else {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s-%04d.txt", base, index);
  }

  }

  FILE* output = nullptr;
  if (fopen_s(&output, filename, "a") == 0 && output != nullptr) {
    char location[260]{};
    StringFormat(location, sizeof(location), static_cast<std::size_t>(-1), "%s(%d)", file, line);
    this->fileSize += std::fprintf(output, "%-30s [%02d-%02d-%02d %02d:%02d:%02d.%03d] %s\n", location, currentTime.wYear, currentTime.wMonth, currentTime.wDay,
                                   currentTime.wHour, currentTime.wMinute, currentTime.wSecond, currentTime.wMilliseconds, message);
    if (this->fileSize > 3145728) {
      ++this->fileIndex;
      this->fileSize = 0;
    }

    std::fclose(output);
    output = nullptr;
  } else {
    CreateDirectoryA(this->directory, nullptr);
  }
}

// OFFSET: 0x007334C0
// FUNCTION: fn_51758
void NFileLog::WriteAlways(const char* file, int line, const char* format, ...) {
  if (!this) {
    return;
  }

  char message[2048]{};
  va_list args;
  va_start(args, format);
  vsnprintf_s(message, sizeof(message), _TRUNCATE, format, args);
  va_end(args);

  {

  if (std::strrchr(file, '\\')) {
    file = std::strrchr(file, '\\') + 1;
  }

  NSyncObject lock(&this->criticalSection);
  SYSTEMTIME currentTime{};
  GetLocalTime(&currentTime);

  char filename[1024]{};
  int index = this->fileIndex;
  int& loggedYear = this->year;
  const int year = currentTime.wYear;
  const int day = currentTime.wDay;
  const int month = currentTime.wMonth;
  if (loggedYear != year || this->month != month || this->day != day) {
    loggedYear = year;
    this->month = month;
    this->day = day;
    this->fileIndex = 0;
    this->fileSize = 0;
    index = 0;
  }

  {

  char base[1024]{};
  StringFormat(base, sizeof(base), static_cast<std::size_t>(-1), "%s\\%s(%04d%02d%02d)", this->directory, this->prefix, year, month, day);
  if (index == 0) {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s.txt", base);
  } else {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s-%04d.txt", base, index);
  }

  }

  FILE* output = nullptr;
  if (fopen_s(&output, filename, "a") == 0 && output != nullptr) {
    char location[260]{};
    StringFormat(location, sizeof(location), static_cast<std::size_t>(-1), "%s(%d)", file, line);
    this->fileSize += std::fprintf(output, "%-30s [%02d-%02d-%02d %02d:%02d:%02d.%03d] %s\n", location, currentTime.wYear, currentTime.wMonth, currentTime.wDay,
                                   currentTime.wHour, currentTime.wMinute, currentTime.wSecond, currentTime.wMilliseconds, message);
    if (this->fileSize > 3145728) {
      ++this->fileIndex;
      this->fileSize = 0;
    }

    std::fclose(output);
    output = nullptr;
  } else {
    CreateDirectoryA(this->directory, nullptr);
  }

  }
}

// OFFSET: 0x00733810
// FUNCTION: fn_51761
void NFileLog::WriteLine(const char* file, int line, const char* message) {
  if (!this || !file || !message) {
    return;
  }

  {

  if (std::strrchr(file, '\\')) {
    file = std::strrchr(file, '\\') + 1;
  }

  NSyncObject lock(&this->criticalSection);
  SYSTEMTIME currentTime{};
  GetLocalTime(&currentTime);

  char filename[1024]{};
  int index = this->fileIndex;
  int& loggedYear = this->year;
  const int year = currentTime.wYear;
  const int day = currentTime.wDay;
  const int month = currentTime.wMonth;
  if (loggedYear != year || this->month != month || this->day != day) {
    loggedYear = year;
    this->month = month;
    this->day = day;
    this->fileIndex = 0;
    this->fileSize = 0;
    index = 0;
  }

  {

  char base[1024]{};
  StringFormat(base, sizeof(base), static_cast<std::size_t>(-1), "%s\\%s(%04d%02d%02d)", this->directory, this->prefix, year, month, day);
  if (index == 0) {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s.txt", base);
  } else {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s-%04d.txt", base, index);
  }

  }

  FILE* output = nullptr;
  if (fopen_s(&output, filename, "a") == 0 && output != nullptr) {
    char location[260]{};
    StringFormat(location, sizeof(location), static_cast<std::size_t>(-1), "%s(%d)", file, line);
    this->fileSize += std::fprintf(output, "%-30s [%02d-%02d-%02d %02d:%02d:%02d.%03d] %s\n", location, currentTime.wYear, currentTime.wMonth, currentTime.wDay,
                                   currentTime.wHour, currentTime.wMinute, currentTime.wSecond, currentTime.wMilliseconds, message);
    if (this->fileSize > 3145728) {
      ++this->fileIndex;
      this->fileSize = 0;
    }

    std::fclose(output);
    output = nullptr;
  } else {
    CreateDirectoryA(this->directory, nullptr);
  }

  }
}

// OFFSET: 0x00733B10
// FUNCTION: fn_51762
void NFileLog::Write(const char* file, int line, const char* format, ...) {
  if (!this || !this->enabled) {
    return;
  }

  char message[2048]{};
  va_list args;
  va_start(args, format);
  vsnprintf_s(message, sizeof(message), _TRUNCATE, format, args);
  va_end(args);

  {

  if (std::strrchr(file, '\\')) {
    file = std::strrchr(file, '\\') + 1;
  }

  NSyncObject lock(&this->criticalSection);
  SYSTEMTIME currentTime{};
  GetLocalTime(&currentTime);

  char filename[1024]{};
  int index = this->fileIndex;
  int& loggedYear = this->year;
  const int year = currentTime.wYear;
  const int day = currentTime.wDay;
  const int month = currentTime.wMonth;
  if (loggedYear != year || this->month != month || this->day != day) {
    loggedYear = year;
    this->month = month;
    this->day = day;
    this->fileIndex = 0;
    this->fileSize = 0;
    index = 0;
  }

  {

  char base[1024]{};
  StringFormat(base, sizeof(base), static_cast<std::size_t>(-1), "%s\\%s(%04d%02d%02d)", this->directory, this->prefix, year, month, day);
  if (index == 0) {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s.txt", base);
  } else {
    StringFormat(filename, sizeof(filename), static_cast<std::size_t>(-1), "%s-%04d.txt", base, index);
  }

  }

  FILE* output = nullptr;
  if (fopen_s(&output, filename, "a") == 0 && output != nullptr) {
    char location[260]{};
    StringFormat(location, sizeof(location), static_cast<std::size_t>(-1), "%s(%d)", file, line);
    this->fileSize += std::fprintf(output, "%-30s [%02d-%02d-%02d %02d:%02d:%02d.%03d] %s\n", location, currentTime.wYear, currentTime.wMonth, currentTime.wDay,
                                   currentTime.wHour, currentTime.wMinute, currentTime.wSecond, currentTime.wMilliseconds, message);
    if (this->fileSize > 3145728) {
      ++this->fileIndex;
      this->fileSize = 0;
    }

    std::fclose(output);
    output = nullptr;
  } else {
    CreateDirectoryA(this->directory, nullptr);
  }

  }
}
