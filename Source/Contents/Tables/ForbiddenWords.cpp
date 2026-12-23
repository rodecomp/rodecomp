#include "Contents/Tables/ForbiddenWords.h"
#include "File/CommonObject.h"
#include "Network/TextEncoding.h"
#include "UI/Window/UIWindowMgr.h"

#include <atlconv.h>
#include <atlexcept.h>
#include <cctype>
#include <cstring>
#include <malloc.h>
#include <mbstring.h>
#include <windows.h>

// GLOBAL: gl_24641
ForbiddenWords g_forbiddenWords;

// OFFSET: 0x004A94F0
// FUNCTION: fn_49056
// GLOBAL: gl_24642
static CCommonObject g_forbiddenWordsObject;

// OFFSET: 0x00AE5DD0
// FUNCTION: fn_52116
ForbiddenWords::ForbiddenWords() {
}

// OFFSET: 0x00AE5EE0
// FUNCTION: fn_48711
ForbiddenWords::~ForbiddenWords() {
}

namespace {
  // INLINED
  char* LowercaseMatchedWord(char* text) {
    for (char* current = text; current < text + std::strlen(text); current = CharNextExA(static_cast<unsigned short>(g_textCodePage), current, 0)) {
      if (*current > 0 && std::isupper(*current)) {
        *current += 32;
      }
    }

    return text;
  }

  // OFFSET: 0x00AE7060
  // FUNCTION: fn_18065
  __declspec(noinline) char* Lowercase(char* text) {
    for (char* current = text; current < text + std::strlen(text); current = CharNextExA(static_cast<unsigned short>(g_textCodePage), current, 0)) {
      if (*current > 0 && std::isupper(*current)) {
        *current += 32;
      }
    }

    return text;
  }

  // INLINED
  bool StartsWithWord(const char* text, const char* word) {
    if (std::strncmp(word, text, std::strlen(word)) == 0) {
      return true;
    }
    return false;
  }
}

// OFFSET: 0x00AE5E30
// FUNCTION: fn_52471
ForbiddenWord::ForbiddenWord(char* value) : text(Lowercase(value)) {
}

// OFFSET: 0x00AE6F30
// FUNCTION: fn_18064
bool ForbiddenWords::Load(const char* name) {
  std::vector<char*> tokens;
  const bool loaded = g_forbiddenWordsObject.LoadTokens(tokens, name, COMMON_OBJECT_TOKENS_HASH_OR_LINE);

  for (std::vector<char*>::iterator it = tokens.begin(); it != tokens.end(); ++it) {
    this->Add(*it);
  }

  return loaded;
}

// GLOBAL: gl_24643
static int g_forbiddenWordCloseTagLength = 8;
// OFFSET: 0x004A8F80
// FUNCTION: fn_49101
// GLOBAL: gl_24644
static const std::string g_forbiddenWordOpenTag = "<iteml>";
// OFFSET: 0x004A8F20
// FUNCTION: fn_49102
// GLOBAL: gl_24645
static const std::string g_forbiddenWordCloseTag = "</iteml>";

// OFFSET: 0x00AE6CB0
// FUNCTION: fn_52106
void ForbiddenWords::Add(char* token) {
  char* cursor = token;

  while (*cursor == ' ' || *cursor == '\t') {
    ++cursor;
  }

  char* first = cursor;

  if (*cursor != '\0') {
    while (*++cursor != '\0') {
    }
  }

  *cursor = '\0';

  if (*first != '\0') {
    this->words.emplace_back(static_cast<const char*>(Lowercase(token)));
  }
}

// OFFSET: 0x00AE6D40
// FUNCTION: fn_18063
bool ForbiddenWords::Allows(const char* text) const {
  const std::size_t size = std::strlen(text) + 1;
  char* storage = static_cast<char*>(_malloca(size));
  if (!storage) {
    return false;
  }
  strncpy_s(storage, size, text, _TRUNCATE);
  const char* current = Lowercase(storage);
  const char* end = current + std::strlen(current);

  while (current < end) {
    const auto* open = _mbsstr(reinterpret_cast<const unsigned char*>(current), reinterpret_cast<const unsigned char*>(g_forbiddenWordOpenTag.c_str()));
    const auto* close = _mbsstr(reinterpret_cast<const unsigned char*>(current), reinterpret_cast<const unsigned char*>(g_forbiddenWordCloseTag.c_str()));
    if (open && close && std::strlen(current) != 0 && std::strlen(current) <= std::strlen(reinterpret_cast<const char*>(open))) {
      const auto skip = reinterpret_cast<const char*>(close) + g_forbiddenWordCloseTagLength - reinterpret_cast<const char*>(open);

      for (std::ptrdiff_t index = 0; index < skip; ++index) {
        current = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
      }
    }
    for (auto it = this->words.begin(); it != this->words.end(); ++it) {
      if (StartsWithWord(current, it->text)) {
        _freea(storage);
        return false;
      }
    }

    current = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
  }
  _freea(storage);
  return true;
}

// OFFSET: 0x00AE6D20
// FUNCTION: fn_18062
bool ForbiddenWords::Contains(const char* text) const {
  return !this->Allows(text);
}

// OFFSET: 0x00AE5F30
// FUNCTION: fn_48928
bool ForbiddenWords::CheckAndMask(char* text) const {
  if (!g_forbiddenWords.Allows(text)) {
    {
      std::string masked = "";
      g_forbiddenWords.Mask(text, &masked);
    }
    g_windowMgr.SetChatInputText(text);
  }
  return true;
}

// OFFSET: 0x00AE6050
// FUNCTION: fn_18061
void ForbiddenWords::Mask(char* text, std::string* value) const {
  // STATIC: 0x016D4E60
  // GLOBAL: gl_24379
  static char valueBuffer[2048];
  // STATIC: 0x016D4660
  // GLOBAL: gl_24378
  static char scanBuffer[2048];
  // STATIC: 0x016D4558
  // GLOBAL: gl_24377
  static char matchedWord[264];
  bool fromString = false;

  if (text == nullptr) {
    fromString = true;
    strcpy_s(valueBuffer, sizeof(valueBuffer), value->c_str());
    text = valueBuffer;
  }

  std::string lowercase(text);

  std::transform(lowercase.begin(), lowercase.end(), lowercase.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

  strcpy_s(scanBuffer, sizeof(scanBuffer), text);
  char* current = Lowercase(scanBuffer);
  const auto skipCharacters = [&current](int count) {
    for (int index = 0; index < count; ++index) {
      current = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    }
  };
  int advance = 1;

  while (std::strlen(current) != 0) {
    const auto* open = _mbsstr(reinterpret_cast<const unsigned char*>(current), reinterpret_cast<const unsigned char*>(g_forbiddenWordOpenTag.c_str()));
    const auto* close = _mbsstr(reinterpret_cast<const unsigned char*>(current), reinterpret_cast<const unsigned char*>(g_forbiddenWordCloseTag.c_str()));

    if (open && close && std::strlen(current) != 0 && std::strlen(current) <= std::strlen(reinterpret_cast<const char*>(open))) {
      const auto skip = reinterpret_cast<const char*>(close) + g_forbiddenWordCloseTagLength - reinterpret_cast<const char*>(open);
      skipCharacters(skip);
    }

    for (auto it = this->words.begin(); it != this->words.end(); ++it) {
      if (StartsWithWord(current, it->text)) {
        std::strcpy(matchedWord, it->text);
        LowercaseMatchedWord(matchedWord);
        const char* character = matchedWord;
        const char* end = character + std::strlen(character);
        int length = 0;

        while (character < end) {
          character = CharNextExA(static_cast<WORD>(g_textCodePage), character, 0);
          ++length;
        }

        std::wstring wide(ATL::CA2WEX<128>(lowercase.c_str(), CP_THREAD_ACP));
        const std::wstring wordWide(ATL::CA2WEX<128>(it->text, CP_THREAD_ACP));
        const std::size_t position = wide.find(wordWide, wide.size() - std::wstring(ATL::CA2WEX<128>(current, CP_THREAD_ACP)).size());

        if (position == std::wstring::npos) {
          break;
        }

        wide = std::wstring(ATL::CA2WEX<128>(text, CP_THREAD_ACP));
        const std::wstring prefix = wide.substr(0, position);
        const std::wstring suffix = wide.substr(position + std::wcslen(wordWide.c_str()));
        wide = prefix;
        for (int index = 0; index < length; ++index) {
          wide += L"*";
        }
        wide += suffix;
        const std::string converted(ATL::CW2AEX<128>(wide.c_str(), CP_THREAD_ACP));
        strcpy_s(text, std::strlen(text) + 1, converted.c_str());
        advance = length;
        break;
      }
    }

    skipCharacters(advance);
    advance = 1;
  }

  if (fromString) {
    value->assign(valueBuffer, std::strlen(valueBuffer));
  }
}
