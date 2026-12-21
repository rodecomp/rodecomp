#include "Utility/Threading/ConcurrencyResourceManager.h"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

// GLOBAL: gl_24423
Concurrency::details::ResourceManager* g_resourceState;

// GLOBAL: gl_24422
LogContext* g_logContext;

// GLOBAL: gl_26229
char g_versionLogMessage[28] = "\x01\x4A\x43\x15\x7C\xB8\x4B\xCE\xA0\xD1\x01\xF6\xA0\x64\x21\x3A\xC4\xBC\xC6\x43\xEB\x73\x5B\xCC\x56\xB7\xBF";

// GLOBAL: gl_26236
char g_resourceLogFormat[23] = "\x01\xB6\x87\xDC\xED\x72\xDB\x36\x4B\xD2\x12\xA6\xFF\x92\x7F\x5E\x8E\x42\xCB\xCE\x26\x26";

// GLOBAL: gl_26238
char g_protectLogFormat[73] =
  "\x01\x0D\x8C\x99\x93\xE7\x64\x91\xCF\x0E\x2E\x29\x00\xC9\x54\x65\x25\x71\x4E\xEF\x15\xFD\xEE\x95\x7D\x25\xD0\x0D\xA4\x0E\xEB\x49\xCC\x0B\xEC\xAD\x68\x4C\x0C\xB9\xD8\x4C\xC3\x6F\x26\x35\x25\x62\x72\x31\x49\x19\x9C\x69\x70\x14\xEC\x60\x06\xCD\x25\x4C\xC8\xC5\x8A\x90\x6F\x36\x6A\x09\x91\x20";

// OFFSET: 0x00E87CE0
// FUNCTION: fn_25441
__declspec(noinline) Concurrency::details::ResourceManager::ResourceManager() {
  this->timer = timeSetEvent(10000, 0, fptc, 0, TIME_PERIODIC);
  TimerLock* lock = new TimerLock;
  if (lock != nullptr) {
    lock->initialized = 0;
    InitializeCriticalSection(lock);
    lock->initialized = 1;
    this->lock = lock;
    return;
  }
  this->lock = nullptr;
}

// OFFSET: 0x00E87DB0
// FUNCTION: fn_25442
__declspec(noinline) Concurrency::details::Resource::Resource(int mode) {
  this->mode = mode;
  srand(GetTickCount());
  this->seed = rand();
  if (this->seed == 0) {
    this->seed = 1;
  }

  this->regionSize = this->mode == 0 ? 2 : this->seed % 20 + 10;
  this->size = this->regionSize * 4;
  this->allocation = static_cast<unsigned int*>(VirtualAlloc(nullptr, this->size, MEM_COMMIT, PAGE_READONLY));
  if (this->allocation != nullptr) {
    VirtualQuery(this->allocation, &this->regionInfo, sizeof(this->regionInfo));
    this->pages = this->regionInfo.RegionSize / this->size;
    TimerLock* lock = new TimerLock;
    if (lock != nullptr) {
      lock->initialized = 0;
      InitializeCriticalSection(lock);
      lock->initialized = 1;
    }
    this->lock = lock;
  }

  if (g_logContext != nullptr) {
    sub_E916F0(&g_logContext->writer, sub_E939D0(g_resourceLogFormat), this->allocation, this->size, this->mode);
  }
  this->initialized = 0;
}

// OFFSET: 0x00E88720
// FUNCTION: fn_25450
__declspec(noinline) void Concurrency::details::Resource::sub_E88720() {
  ScopedTimerLock guard(this->lock);

  if (this->mode != 0) {
    if (this->initialized == 0 || this->allocation == nullptr) {
      return;
    }
    if (this->allocation[this->seed % this->regionSize] == (reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[(this->seed + 8) % this->regionSize])) {
      return;
    }
    if (!this->sub_E90560()) {
      return;
    }
    this->allocation[this->seed % this->regionSize] = reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[(this->seed + 8) % this->regionSize];
    this->sub_E8BAF0();
  } else {
    if (this->initialized == 0 || this->allocation == nullptr) {
      return;
    }
    if (this->allocation[0] == (reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[1])) {
      return;
    }
    if (!this->sub_E90560()) {
      return;
    }
    this->allocation[0] = reinterpret_cast<unsigned int>(this->regionInfo.AllocationBase) / this->seed ^ this->allocation[1];
    this->sub_E8BAF0();
  }
}

// OFFSET: 0x00E8BAF0
// FUNCTION: fn_25483
__declspec(noinline) void Concurrency::details::Resource::sub_E8BAF0() {
  DWORD oldProtect;
  this->isProtected = VirtualProtect(this->regionInfo.AllocationBase, this->size, PAGE_READONLY, &oldProtect);
}

// OFFSET: 0x00E8CE30
// FUNCTION: fn_25496
void CALLBACK fptc(UINT, UINT, DWORD_PTR, DWORD_PTR, DWORD_PTR) {
  ScopedTimerLock guard(g_resourceState->lock);
  for (auto it = g_resourceState->resources.begin(); it != g_resourceState->resources.end(); ++it) {
    ScopedTimerLock resourceGuard(it->second->lock);
    it->second->sub_E88720();
    it->second->sub_E8CF10();
  }
}

// OFFSET: 0x00E8CF10
// FUNCTION: fn_25497
__declspec(noinline) void Concurrency::details::Resource::sub_E8CF10() {
  if (this->allocation == nullptr) {
    return;
  }

  unsigned int* target;
  do {
    const unsigned int offset = this->size * (rand() % this->pages);
    target = reinterpret_cast<unsigned int*>(static_cast<unsigned char*>(this->regionInfo.AllocationBase) + offset);
  } while (this->allocation == target);

  ScopedTimerLock guard(this->lock);
  if (this->sub_E90560()) {
    if (target != nullptr) {
      memcpy(target, this->allocation, this->size);
      this->allocation = target;
    }
    this->sub_E8BAF0();
  }
}

// OFFSET: 0x00E903F0
// FUNCTION: fn_25503
__declspec(noinline) void Concurrency::details::ResourceManager::sub_E903F0(unsigned int key, Resource* resource) {
  ScopedTimerLock guard(this->lock);
  this->resources[key] = resource;
}

// OFFSET: 0x00E90560
// FUNCTION: fn_25505
BOOL Concurrency::details::Resource::sub_E90560() {
  if (this->allocation == nullptr) {
    return FALSE;
  }

  DWORD oldProtect;
  BOOL result = VirtualProtect(this->regionInfo.AllocationBase, this->size, PAGE_READWRITE, &oldProtect);
  if (result && oldProtect != PAGE_READONLY && this->isProtected) {
    if (g_logContext != nullptr) {
      sub_E916F0(&g_logContext->writer, sub_E939D0(g_protectLogFormat), result, oldProtect, this->isProtected, this->allocation[0], this->allocation[1]);
    }
    result = FALSE;
  }
  return result;
}

// OFFSET: 0x00E90470
// FUNCTION: fn_25504
int sub_E90470(int key, int mode) {
  if (g_resourceState == nullptr) {
    g_resourceState = new Concurrency::details::ResourceManager;
    if (g_resourceState == nullptr) {
      return 0;
    }
  }

  Concurrency::details::Resource* resource = new Concurrency::details::Resource(mode);
  if (resource == nullptr) {
    if (g_logContext != nullptr) {
      sub_E916F0(&g_logContext->writer, sub_E939D0(g_versionLogMessage));
    }
    return 0;
  }

  g_resourceState->sub_E903F0(key, resource);
  return 1;
}
