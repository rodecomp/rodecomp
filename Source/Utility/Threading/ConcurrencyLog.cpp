#include "Utility/Threading/ConcurrencyResourceManager.h"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mbstring.h>
#include <new>

// GLOBAL: gl_26237
char g_logLineFormat[31] = "\x01\xC8\xBD\x6A\xAC\xE4\x87\x3C\x7B\xD9\x1D\xF2\x1D\x9E\x00\x98\x03\xA8\xA7\x35\x59\x47\xF1\xD8\x01\xBC\x28\x13\x54\x4E";

// GLOBAL: gl_24424
char* g_logTextSlots[20];

// GLOBAL: gl_26233
unsigned int g_logTextSlotCount;

// GLOBAL: gl_26234
DWORD g_logTextThreadIds[20];

struct WindowSlot {
  /* 0000 */ int active;
  /* 0004 */ unsigned char padding_0004[796];
};

// GLOBAL: gl_31272
WindowSlot* g_windowSlots;

// OFFSET: 0x00E916F0
// FUNCTION: fn_25523
bool WriteLogLine(LogWriter* writer, const char* format, ...) {
  char message[4096];

  if (writer->file == INVALID_HANDLE_VALUE) {
    return false;
  }

  if (writer->lineLimit != 0 && *format != '!') {
    if (writer->lineCount > writer->lineLimit) {
      return false;
    }
    ++writer->lineCount;
  }

  ScopedTimerLock guard(&writer->lock);

  va_list arguments;
  va_start(arguments, format);
  vsprintf(message, format, arguments);
  va_end(arguments);

  GetLocalTime(&writer->time);
  sprintf(
    writer->buffer, DecodeNarrowText(g_logLineFormat), writer->time.wHour, writer->time.wMinute, writer->time.wSecond, writer->time.wMilliseconds, message
  );
  DWORD length = static_cast<DWORD>(strlen(writer->buffer));

  if (writer->xorKey != 0) {
    for (int index = 0; index < static_cast<int>(length); ++index) {
      const int key = writer->xorKey + 2;
      writer->xorKey = key;
      writer->buffer[index] ^= static_cast<char>(key + 0x43);
    }
  } else {
    Rc4Crypt(&writer->cipher, length, reinterpret_cast<unsigned char*>(writer->buffer), reinterpret_cast<unsigned char*>(writer->buffer));
  }

  DWORD written;
  WriteFile(writer->file, writer->buffer, length, &written, nullptr);
  return true;
}

// OFFSET: 0x00E939A0
// FUNCTION: fn_52938
int IsWindowSlotActive(unsigned int slot) {
  if (slot < 50 && g_windowSlots[slot].active != 0) {
    return 1;
  }
  return 0;
}

// OFFSET: 0x00E939D0
// FUNCTION: fn_25555
char* DecodeThreadText(char* text) {
  ScopedTimerLock guard(GetTextLock());
  if (text == nullptr) {
    return nullptr;
  }
  if (*text != 1) {
    return text;
  }

  {
  int key = text[1];
  key *= 3;
  text[2] = static_cast<char>((key + 0x65) ^ text[2]);
  ++key;
  key *= 3;
  text[3] = static_cast<char>((key + 0x65) ^ text[3]);
  ++key;
  const int length = (static_cast<unsigned char>(text[2]) << 8) | static_cast<unsigned char>(text[3]);

  for (int index = 0; index < length; ++index) {
    key *= 3;
    text[index] = static_cast<char>((key + 0x65) ^ text[index + 4]);
    ++key;
  }
  text[length] = '\0';
  }

  int slot = 0;
  {
  const DWORD threadId = GetCurrentThreadId();
  for (int index = 1; index < 20; ++index) {
    if (g_logTextThreadIds[index] == threadId) {
      slot = index;
      break;
    }
  }
  if (slot == 0 && g_logTextSlotCount < 19) {
    g_logTextThreadIds[++g_logTextSlotCount] = threadId;
    slot = g_logTextSlotCount;
  }
  }
  char* previous = g_logTextSlots[slot];
  g_logTextSlots[slot] = text;
  if (previous != nullptr && previous != text && *text != 1 && *previous != 1) {
    {
    char plain[2048];
    lstrcpynA(plain, previous, sizeof(plain));
    const int length = lstrlenA(plain);
    if (length != 0) {
      int out = 4;
      previous[0] = 1;
      int key = reinterpret_cast<std::uintptr_t>(plain) & 0xFF;
      previous[1] = static_cast<char>(key);
      key *= 3;
      const int lengthKey = key + 0x65;
      ++key;
      key *= 3;
      const int lowKey = key + 0x65;
      ++key;
      for (int index = 0; index < length; ++index) {
        key *= 3;
        previous[out] = static_cast<char>((key + 0x65) ^ plain[index]);
        ++key;
        ++out;
      }
      previous[out] = '\0';
      const int written = out - 4;
      previous[2] = static_cast<char>(written >> 8 ^ lengthKey);
      previous[3] = static_cast<char>(written ^ lowKey);
    }
    }
  }
  return text;
}

// OFFSET: 0x00E93D70
// FUNCTION: fn_25557
__declspec(noinline) char* DecodeNarrowText(char* text) {
  TimerLock* lock = GetTextLock();
  if (lock->initialized != 0) {
    EnterCriticalSection(lock);
  }
  if (text != nullptr && *text == 1) {
    {
    int key = text[1];
    key *= 3;
    text[2] = static_cast<char>((key + 0x65) ^ text[2]);
    ++key;
    key *= 3;
    text[3] = static_cast<char>((key + 0x65) ^ text[3]);
    ++key;
    const int length = (static_cast<unsigned char>(text[2]) << 8) | static_cast<unsigned char>(text[3]);

    for (int index = 0; index < length; ++index) {
      key *= 3;
      text[index] = static_cast<char>((key + 0x65) ^ text[index + 4]);
      ++key;
    }
    text[length] = '\0';
    }
  }
  if (lock->initialized != 0) {
    LeaveCriticalSection(lock);
  }
  return text;
}

// OFFSET: 0x00E93EF0
// FUNCTION: fn_52944
char* DecodeHexText(char* text) {
  ScopedTimerLock guard(GetTextLock());
  char digits[3] = {};
  const int count = lstrlenA(text) / 2;
  for (int index = 0; index < count; ++index) {
    _mbsnbcpy(reinterpret_cast<unsigned char*>(digits), reinterpret_cast<unsigned char*>(text + index * 2), 2);
    text[index] = static_cast<char>(strtol(digits, nullptr, 16));
  }
  if (text != nullptr && *text == 2) {
    int key = text[1];
    key *= 7;
    text[2] = static_cast<char>((key + 0x46) ^ text[2]);
    ++key;
    key *= 7;
    text[3] = static_cast<char>((key + 0x46) ^ text[3]);
    ++key;
    const int length = (static_cast<unsigned char>(text[2]) << 8) | static_cast<unsigned char>(text[3]);

    for (int index = 0; index < length; ++index) {
      key *= 7;
      text[index] = static_cast<char>((key + 0x46) ^ text[index + 4]);
      ++key;
    }
    text[length] = '\0';
  }
  return text;
}

// OFFSET: 0x00E93FE0
// FUNCTION: fn_52939
char* EncodeHexText(char* text, int seed) {
  char encoded[2048];
  char digits[3];

  ScopedTimerLock guard(GetTextLock());
  const int length = lstrlenA(text);
  if (length != 0) {
    encoded[0] = 2;
    int out = 4;
    int key = seed & 0xFF;
    encoded[1] = static_cast<char>(key);
    key *= 7;
    const int lengthKey = key + 0x46;
    ++key;
    key *= 7;
    const int lowKey = key + 0x46;
    ++key;

    for (int index = 0; index < length; ++index) {
      key *= 7;
      encoded[out] = static_cast<char>((key + 0x46) ^ text[index]);
      ++key;
      ++out;
    }
    encoded[out] = '\0';
    const int written = out - 4;
    encoded[2] = static_cast<char>(written >> 8 ^ lengthKey);
    encoded[3] = static_cast<char>(written ^ lowKey);
    memset(text, 0, written);
    for (int index = 0; index < out; ++index) {
      sprintf(digits, "%02X", static_cast<unsigned char>(encoded[index]));
      _mbsnbcat(reinterpret_cast<unsigned char*>(text), reinterpret_cast<unsigned char*>(digits), 2);
    }
  }
  return text;
}

// OFFSET: 0x00E94390
// FUNCTION: fn_52113
wchar_t* DecodeWideText(wchar_t* text) {
  TimerLock* lock = GetTextLock();
  if (lock->initialized != 0) {
    EnterCriticalSection(lock);
  }
  if (text != nullptr && *text == 1) {
    int key = text[1];
    key *= 3;
    text[2] = static_cast<wchar_t>((key + 0x65) ^ text[2]);
    ++key;
    key *= 3;
    text[3] = static_cast<wchar_t>((key + 0x65) ^ text[3]);
    ++key;
    const int length = (static_cast<unsigned char>(text[2]) << 8) | static_cast<unsigned char>(text[3]);

    for (int index = 0; index < length; ++index) {
      key *= 3;
      text[index] = static_cast<wchar_t>((key + 0x65) ^ text[index + 4]);
      ++key;
    }
    text[length] = L'\0';
  }
  if (lock->initialized != 0) {
    LeaveCriticalSection(lock);
  }
  return text;
}

// OFFSET: 0x00E94430
// FUNCTION: fn_52114
wchar_t* EncodeWideText(const wchar_t* text) {
  // GLOBAL: gl_30460
  static wchar_t s_encodedText[2048];

  TimerLock* lock = GetTextLock();
  if (lock->initialized != 0) {
    EnterCriticalSection(lock);
  }
  const int length = lstrlenW(text);
  memset(s_encodedText, 0, sizeof(s_encodedText));
  if (length != 0) {
    int out = 4;
    s_encodedText[0] = 1;
    int key = static_cast<unsigned char>(reinterpret_cast<std::uintptr_t>(text));
    s_encodedText[1] = static_cast<wchar_t>(key);
    key *= 3;
    const int lengthKey = key + 0x65;
    ++key;
    key *= 3;
    const int lowKey = key + 0x65;
    ++key;

    for (int index = 0; index < length; ++index) {
      key *= 3;
      s_encodedText[out] = static_cast<wchar_t>((key + 0x65) ^ text[index]);
      ++key;
      ++out;
    }
    s_encodedText[out] = L'\0';
    const int written = out - 4;
    s_encodedText[2] = static_cast<wchar_t>(written >> 8 ^ lengthKey);
    s_encodedText[3] = static_cast<wchar_t>(written ^ lowKey);
  }
  if (lock->initialized != 0) {
    LeaveCriticalSection(lock);
  }
  return s_encodedText;
}

// OFFSET: 0x00E94520
// FUNCTION: fn_25561
TimerLock* GetTextLock() {
  // GLOBAL: gl_26235
  static TimerLock s_textLock;
  return &s_textLock;
}

// INLINED
static unsigned int Rc4Next(unsigned int* data, unsigned int& x, unsigned int& y) {
  x = (x + 1) & 0xFF;
  const unsigned int tx = data[x];
  y = (tx + y) & 0xFF;
  const unsigned int ty = data[y];
  data[x] = ty;
  data[y] = tx;
  return data[(tx + ty) & 0xFF];
}

// OFFSET: 0x00E97C60
// FUNCTION: fn_25600
void Rc4Crypt(Rc4State* key, unsigned int length, const unsigned char* input, unsigned char* output) {
  unsigned int x = key->x;
  unsigned int y = key->y;
  unsigned int* data = key->data;

  int count = length >> 3;
  if (count != 0) {
    for (;;) {
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
    }
  }

  count = length & 7;
  if (count != 0) {
    for (;;) {
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
      *output++ = static_cast<unsigned char>(Rc4Next(data, x, y) ^ *input++);
      if (--count == 0) {
        break;
      }
    }
  }

  key->x = x;
  key->y = y;
}

// OFFSET: 0x00E8CF10
// FUNCTION: fn_25497
void Concurrency::details::Resource::Relocate() {
  if (this->allocation == nullptr) {
    return;
  }

  unsigned int* target;
  do {
    const unsigned int offset = this->size * (rand() % this->pages);
    target = reinterpret_cast<unsigned int*>(static_cast<unsigned char*>(this->regionInfo.AllocationBase) + offset);
  } while (this->allocation == target);

  ScopedTimerLock guard(this->lock);
  if (this->Unprotect()) {
    if (target != nullptr) {
      memcpy(target, this->allocation, this->size);
      this->allocation = target;
    }
    this->Protect();
  }
}

// OFFSET: 0x00E88720
// FUNCTION: fn_25450
void Concurrency::details::Resource::RestoreChecksum() {
  ScopedTimerLock guard(this->lock);

  if (this->mode != 0) {
    if (this->initialized == 0 || this->allocation == nullptr) {
      return;
    }
    if (
      this->allocation[this->seed % this->regionSize] ==
      (reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[(this->seed + 8) % this->regionSize])
    ) {
      return;
    }
    if (!this->Unprotect()) {
      return;
    }
    this->allocation[this->seed % this->regionSize] =
      reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[(this->seed + 8) % this->regionSize];
    this->Protect();
  } else {
    if (this->initialized == 0 || this->allocation == nullptr) {
      return;
    }
    if (this->allocation[0] == (reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[1])) {
      return;
    }
    if (!this->Unprotect()) {
      return;
    }
    this->allocation[0] = reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[1];
    this->Protect();
  }
}

// OFFSET: 0x00E90470
// FUNCTION: fn_25504
int CreateResource(int key, int mode) {
  if (g_resourceState == nullptr) {
    g_resourceState = new Concurrency::details::ResourceManager;
    if (g_resourceState == nullptr) {
      return 0;
    }
  }

  Concurrency::details::Resource* resource = new Concurrency::details::Resource(mode);
  if (resource == nullptr) {
    if (g_logContext != nullptr) {
      WriteLogLine(&g_logContext->writer, DecodeThreadText(g_versionLogMessage));
    }
    return 0;
  }

  g_resourceState->AddResource(key, resource);
  return 1;
}
