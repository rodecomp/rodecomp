#include "Utility/Hash/CRC32.h"

#include <cstring>
#include <cwchar>

// OFFSET: 0x00403140
// FUNCTION: fn_00142
CRC32::CRC32() {
  for (int i = 0; i < 256; ++i) {
    DWORD value = i;
    for (int bit = 0; bit < 8; ++bit) {
      if (value & 1) {
        value = (value >> 1) ^ 0xEDB88320;
      } else {
        value >>= 1;
      }
    }
    m_table[i] = value;
  }
}

// OFFSET: 0x004031E0
// FUNCTION: fn_00143
CRC32::~CRC32() {
}

// OFFSET: 0x004031F0
// FUNCTION: fn_00144
__declspec(noinline) bool CRC32::Update(const BYTE* data, int length, DWORD* checksum) {
  if (data == NULL) {
    m_error = InvalidArgument;
    return false;
  }

  const BYTE* end = data + length;
  while (data < end) {
    *checksum = (*checksum >> 8) ^ m_table[*data ^ static_cast<BYTE>(*checksum)];
    data++;
  }
  return true;
}

// OFFSET: 0x00403240
// FUNCTION: fn_52433
bool CRC32::CalculateFileBuffered(const char* filename, DWORD* checksum) {
  BYTE buffer[65536];
  DWORD bytesRead;

  *checksum = 0xFFFFFFFF;
  if (filename == NULL || *filename == 0) {
    m_error = InvalidArgument;
    return false;
  }

  HANDLE file = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (file == INVALID_HANDLE_VALUE) {
    m_error = FileOpenFailed;
    return false;
  }

  BOOL readResult = ReadFile(file, buffer, 0xFFFF, &bytesRead, NULL);
  while (readResult && bytesRead != 0) {
    const BYTE* data = buffer;
    const BYTE* end = buffer + bytesRead;
    for (; data < end; ++data) {
      *checksum = (*checksum >> 8) ^ m_table[*data ^ static_cast<BYTE>(*checksum)];
    }
    readResult = ReadFile(file, buffer, 0xFFFF, &bytesRead, NULL);
  }

  if (!readResult) {
    m_error = FileReadFailed;
  }
  CloseHandle(file);
  *checksum = ~*checksum;
  return true;
}

// OFFSET: 0x00403370
// FUNCTION: fn_52434
bool CRC32::CalculateFileBuffered(const WCHAR* filename, DWORD* checksum) {
  BYTE buffer[65536];
  DWORD bytesRead;

  *checksum = 0xFFFFFFFF;
  if (filename == NULL || *filename == 0) {
    m_error = InvalidArgument;
    return false;
  }

  HANDLE file = CreateFileW(filename, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (file == INVALID_HANDLE_VALUE) {
    m_error = FileOpenFailed;
    return false;
  }

  BOOL readResult = ReadFile(file, buffer, 0xFFFF, &bytesRead, NULL);
  while (readResult && bytesRead != 0) {
    const BYTE* data = buffer;
    const BYTE* end = buffer + bytesRead;
    for (; data < end; ++data) {
      *checksum = (*checksum >> 8) ^ m_table[*data ^ static_cast<BYTE>(*checksum)];
    }
    readResult = ReadFile(file, buffer, 0xFFFF, &bytesRead, NULL);
  }

  if (!readResult) {
    m_error = FileReadFailed;
  }
  CloseHandle(file);
  *checksum = ~*checksum;
  return true;
}

// OFFSET: 0x004034A0
// FUNCTION: fn_00145
bool CRC32::UpdateFile(const WCHAR* filename, LONG offset, DWORD length, DWORD* checksum) {
  BYTE buffer[65536];
  DWORD bytesRead;

  if (filename == NULL || *filename == 0) {
    m_error = InvalidArgument;
    return false;
  }

  HANDLE file = CreateFileW(filename, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (file == INVALID_HANDLE_VALUE) {
    m_error = FileOpenFailed;
    return false;
  }

  if (SetFilePointer(file, offset, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER) {
    m_error = FileSeekFailed;
    CloseHandle(file);
    return false;
  }

  BOOL readResult = ReadFile(file, buffer, 0xFFFF, &bytesRead, NULL);
  while (readResult && bytesRead != 0) {
    const BYTE* data = buffer;
    const BYTE* end;
    if (length > bytesRead) {
      end = buffer + bytesRead;
      length -= bytesRead;
    } else {
      end = buffer + length;
      length = 0;
    }
    for (; data < end; ++data) {
      *checksum = (*checksum >> 8) ^ m_table[*data ^ static_cast<BYTE>(*checksum)];
    }
    if (length == 0) {
      break;
    }
    readResult = ReadFile(file, buffer, 0xFFFF, &bytesRead, NULL);
  }

  if (!readResult) {
    m_error = FileReadFailed;
  }
  CloseHandle(file);
  return true;
}

// OFFSET: 0x00403630
// FUNCTION: fn_00146
DWORD CRC32::Calculate(const char* text) {
  DWORD checksum = 0xFFFFFFFF;
  Update(reinterpret_cast<const BYTE*>(text), strlen(text), &checksum);
  return ~checksum;
}

// OFFSET: 0x00403670
// FUNCTION: fn_00147
__declspec(noinline) DWORD CRC32::Calculate(const WCHAR* text) {
  char converted[MAX_PATH];
  WideCharToMultiByte(CP_ACP, 0, text, -1, converted, MAX_PATH, NULL, NULL);
  DWORD checksum = 0xFFFFFFFF;
  Update(reinterpret_cast<const BYTE*>(converted), std::strlen(converted), &checksum);
  return ~checksum;
}

// OFFSET: 0x00403700
// FUNCTION: fn_00148
DWORD CRC32::CalculateLowercase(const char* text) {
  char lowercase[MAX_PATH];
  strcpy_s(lowercase, MAX_PATH, text);
  _strlwr_s(lowercase, MAX_PATH);
  DWORD checksum = 0xFFFFFFFF;
  Update(reinterpret_cast<const BYTE*>(lowercase), strlen(lowercase), &checksum);
  return ~checksum;
}

// OFFSET: 0x00403790
// FUNCTION: fn_00149
DWORD CRC32::CalculateLowercase(const WCHAR* text) {
  WCHAR lowercase[MAX_PATH];
  wcscpy_s(lowercase, MAX_PATH, text);
  _wcslwr_s(lowercase, MAX_PATH);
  return Calculate(lowercase);
}

// OFFSET: 0x00403800
// FUNCTION: fn_00150
__declspec(noinline) bool CRC32::Calculate(const BYTE* data, int length, DWORD* checksum) {
  *checksum = 0xFFFFFFFF;
  Update(data, length, checksum);
  *checksum = ~*checksum;
  return true;
}

// OFFSET: 0x00403830
// FUNCTION: fn_00151
bool CRC32::CalculateFile(const WCHAR* filename, DWORD* checksum) {
  if (filename == NULL || *filename == 0) {
    m_error = InvalidArgument;
    return false;
  }

  HANDLE file = CreateFileW(filename, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (file == INVALID_HANDLE_VALUE) {
    m_error = FileOpenFailed;
    return false;
  }

  LARGE_INTEGER fileSize;
  if (GetFileSizeEx(file, &fileSize)) {
    if (fileSize.HighPart >= 0 && (fileSize.HighPart > 0 || fileSize.LowPart > 500000000)) {
      fileSize.LowPart = 500000000;
      fileSize.HighPart = 0;
    }

    HANDLE mapping = CreateFileMappingW(file, NULL, PAGE_READONLY, fileSize.HighPart, fileSize.LowPart, NULL);
    if (mapping != NULL) {
      const BYTE* data = static_cast<const BYTE*>(MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, fileSize.LowPart));
      if (data != NULL) {
        Calculate(data, fileSize.LowPart, checksum);
        UnmapViewOfFile(data);
      }
      CloseHandle(mapping);
    }
    CloseHandle(file);
  }
  return true;
}

// OFFSET: 0x00403930
// FUNCTION: fn_52435
bool CRC32::CalculateFile(const WCHAR* filename, LONG offset, DWORD length, DWORD* checksum) {
  *checksum = 0xFFFFFFFF;
  this->UpdateFile(filename, offset, length, checksum);
  *checksum = ~*checksum;
  return true;
}
