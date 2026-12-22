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
