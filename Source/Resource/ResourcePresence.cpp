#include "File/ResourcePath.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/GroupedInteger.h"

#include <string>
#include <windows.h>
#include <timeapi.h>

namespace {
  // INLINED
  void ToLower(char* text) {
    unsigned char* cursor = reinterpret_cast<unsigned char*>(text);
    while (*cursor) {
      *cursor = g_lowercaseTable[*cursor];
      ++cursor;
    }
  }
}

// OFFSET: 0x00AEF940
// FUNCTION: fn_18182
bool ResourceMgr::Exists(std::string name) {
  const auto exists = [this](const char* text) -> bool {
    if (!text) {
      return false;
    }

    char normalized[260] = "";
    strncpy_s(normalized, sizeof(normalized), text, _TRUNCATE);
    ::ToLower(normalized);

    const char* dot = ReverseFindChar(normalized, '.');
    const int type = this->FindType(dot ? dot + 1 : nullptr);
    if (type < 0) {
      return false;
    }

    const std::string resolved = this->AddResourcePrefix(normalized, this->m_prefixes[type]);
    if (CRes* existing = this->Find(type, resolved.c_str())) {
      existing->lastUse = timeGetTime();
      return true;
    }

    return ResourceExists(resolved.c_str(), 0);
  };

  return exists(name.c_str());
}
