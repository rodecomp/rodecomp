#include "Network/Http/CURLMgr.h"
#include "Network/TextEncoding.h"

#include <algorithm>
#include <atlconv.h>
#include <cctype>
#include <chrono>

#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <malloc.h>
#include <oleauto.h>
#include <thread>

// STATIC: 0x016D3A78
// GLOBAL: gl_24375
UINT g_textCodePage;

// OFFSET: 0x005E8FE0
// FUNCTION: fn_03951
std::string CCURLMgr::ToUtf8(std::string text) {
  std::string result;
  int wideLength = MultiByteToWideChar(g_textCodePage, 0, text.c_str(), lstrlenA(text.c_str()), nullptr, 0);
  BSTR wide = SysAllocStringLen(nullptr, wideLength);
  if (wide) {
    MultiByteToWideChar(g_textCodePage, 0, text.c_str(), lstrlenA(text.c_str()), wide, wideLength);
    int length = WideCharToMultiByte(CP_UTF8, 0, wide, -1, nullptr, 0, nullptr, nullptr);
    char* converted = static_cast<char*>(_malloca(length + 1));
    if (converted) {
      WideCharToMultiByte(CP_UTF8, 0, wide, -1, converted, length, nullptr, nullptr);
    }

    result = converted;
    _freea(converted);
    SysFreeString(wide);
  }

  return result;
}

// OFFSET: 0x005E9440
// FUNCTION: fn_03954
std::string CCURLMgr::FromUtf8(std::string text) {
  std::string result;
  int wideLength = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), lstrlenA(text.c_str()) + 1, nullptr, 0);
  BSTR wide = SysAllocStringLen(nullptr, wideLength);
  MultiByteToWideChar(CP_UTF8, 0, text.c_str(), lstrlenA(text.c_str()) + 1, wide, wideLength);
  int length = WideCharToMultiByte(g_textCodePage, 0, wide, -1, nullptr, 0, nullptr, nullptr);
    char* converted = static_cast<char*>(_malloca(length + 1));
  if (converted) {
    WideCharToMultiByte(g_textCodePage, 0, wide, -1, converted, length, nullptr, nullptr);
    result.assign(converted, std::strlen(converted));
    _freea(converted);
  }

  if (wide) {
    SysFreeString(wide);
  }

  return result;
}

// OFFSET: 0x00590EB0
// FUNCTION: fn_02832
std::wstring LowercaseWide(const std::string& text) {
  std::wstring result(ATL::CA2WEX<128>(text.c_str(), CP_THREAD_ACP));
  std::transform(result.begin(), result.end(), result.begin(), towlower);
  return result;
}

// OFFSET: 0x0058D6B0
// FUNCTION: fn_02795
int FindSubstring(std::string_view text, std::string_view pattern) {
  return static_cast<int>(LowercaseWide(text.data()).find(LowercaseWide(pattern.data())));
}
