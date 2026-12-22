#include "Utility/Text/TextEscapes.h"
#include "Client/Application/ApplicationWindow.h"
#include "Utility/Text/FormatString.h"

#include <cstring>
#include <windows.h>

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

  int index = 0;
  const int length = static_cast<int>(std::strlen(bytes));
  std::string result = "";
  result += FormatOwnedString("0x%02x", static_cast<unsigned char>(bytes[index]));
  for (index = 1; index < length; ++index) {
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

// OFFSET: 0x00AFA170
// FUNCTION: fn_52234
std::string RemoveEscapeCharacters(const std::string& text) {
  std::string result;
  bool escaped = false;
  for (char character : text) {
    if (character == '\\') {
      if (escaped) {
        result += '\\';
        escaped = false;
      } else {
        escaped = true;
      }
    } else {
      escaped = false;
      result += character;
    }
  }

  return result;
}
