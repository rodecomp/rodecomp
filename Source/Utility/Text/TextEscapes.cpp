#include "Utility/Text/TextEscapes.h"
#include "Client/Application/ApplicationWindow.h"
#include "Utility/Text/FormatString.h"

#include <cstring>
#include <windows.h>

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
