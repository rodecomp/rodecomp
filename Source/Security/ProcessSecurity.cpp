#include "Archive/PakCrypto.h"
#include "Client/Input/InputCharset.h"
#include "Security/ProcessSecurity.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <io.h>
#include <psapi.h>

// OFFSET: 0x00AEA5B0
// FUNCTION: fn_18120
int ProcessModuleApi::Bad() const {
  return this->bad;
}

// OFFSET: 0x00AEB0E0
// FUNCTION: fn_52267
void ProcessModuleApi::TypeEncryptedText(HMODULE module, const BYTE* data, DWORD size) {
  char secret[256];
  sprintf(secret, "%x", module);

  char text[1024];
  myGPack::DecryptPakData(reinterpret_cast<const BYTE*>(secret), std::strlen(secret), data, reinterpret_cast<BYTE*>(text), size);
  for (DWORD index = 0; index < size - 1; ++index) {
    g_serverLanguage->Character(text[index], 0);
  }
}

// OFFSET: 0x00AEB180
// FUNCTION: fn_51970
void ProcessModuleApi::InitializeToolhelp() {
  this->bad = 1;
  this->library = LoadLibraryA("kernel32.dll");
  if (this->library != nullptr) {
    this->enumProcessModules = nullptr;
    this->getModuleFileName = nullptr;
    this->createSnapshot = GetProcAddress(this->library, "CreateToolhelp32Snapshot");
    this->moduleFirst = GetProcAddress(this->library, "Module32First");
    this->moduleNext = GetProcAddress(this->library, "Module32Next");
    this->processFirst = GetProcAddress(this->library, "Process32First");
    this->processNext = GetProcAddress(this->library, "Process32Next");
    if (this->createSnapshot && this->moduleFirst && this->moduleNext && this->processFirst && this->processNext) {
      this->bad = 0;
    }
  }
}

// OFFSET: 0x00AEB330
// FUNCTION: fn_51971
void ProcessModuleApi::InitializePsapi() {
  this->bad = 1;
  this->library = LoadLibraryA("psapi.dll");
  if (this->library != nullptr) {
    this->enumProcessModules = GetProcAddress(this->library, "EnumProcessModules");
    this->getModuleFileName = GetProcAddress(this->library, "GetModuleFileNameExA");
    this->createSnapshot = nullptr;
    this->moduleFirst = nullptr;
    this->moduleNext = nullptr;
    this->processFirst = nullptr;
    this->processNext = nullptr;
    if (this->enumProcessModules && this->getModuleFileName) {
      this->bad = 0;
    }
  }
}

// OFFSET: 0x00AEB220
// FUNCTION: fn_51972
void ProcessModuleApi::Initialize() {
  if (IsLegacyWindows() == TRUE) {
    this->usePsapi = 0;
    this->InitializeToolhelp();
  } else {
    this->usePsapi = 1;
    this->InitializePsapi();
  }
}

// OFFSET: 0x00AEB4F0
// FUNCTION: fn_51975
void ProcessModuleApi::Release() {
  if (this->library) {
    FreeLibrary(this->library);
  }
}

// OFFSET: 0x00AEA430
// FUNCTION: fn_51906
ProcessModuleApi::ProcessModuleApi() {
  this->Initialize();
  if (!IsLegacyWindows()) {
    this->SetDebugPrivilege(1);
  }
}

// OFFSET: 0x00AEA550
// FUNCTION: fn_51982
ProcessModuleApi::~ProcessModuleApi() {
  this->Release();
  if (!IsLegacyWindows()) {
    this->SetDebugPrivilege(0);
  }
}

// OFFSET: 0x00AEA780
// FUNCTION: fn_18122
int RemoveProtectionTools() {
  if (_access("nconfig.ini", 6) == 0) {
    _unlink("nconfig.ini");
  }

  if (_access("ffindhack.exe", 6) == 0) {
    _unlink("ffindhack.exe");
  }

  if (_access("gfindhack.exe", 6) == 0) {
    _unlink("gfindhack.exe");
  }

  if (_access("removenp.exe", 6) == 0) {
    _unlink("removenp.exe");
  }

  const int result = _access("cfindhack.exe", 6);
  return result == 0 ? _unlink("cfindhack.exe") : result;
}

// OFFSET: 0x00AEACD0
// FUNCTION: fn_18124
int LoadLibraryFunctions(HMODULE* module, const char* name, int count, ...) {
  std::va_list arguments;
  va_start(arguments, count);
  *module = LoadLibraryA(name);
  if (*module == nullptr) {
    goto failure;
  }

  for (int index = 0; index < count; ++index) {
    FARPROC* output = va_arg(arguments, FARPROC*);
    const char* symbol = va_arg(arguments, const char*);
    *output = GetProcAddress(*module, symbol);
    if (*output == nullptr) {
      goto failure;
    }
  }

  va_end(arguments);
  return 1;

failure:
  va_end(arguments);
  if (*module != nullptr) {
    FreeLibrary(*module);
  }

  return 0;
}

// OFFSET: 0x00AEA820
// FUNCTION: fn_18123
BOOL ProcessModuleApi::SetDebugPrivilege(int enabled) {
  BOOL result = FALSE;
  HMODULE module = nullptr;
  FARPROC openToken;
  FARPROC lookupPrivilege;
  FARPROC adjustPrivileges;
  if (LoadLibraryFunctions(
        &module, "advapi32.dll", 3, &openToken, "OpenProcessToken", &lookupPrivilege, "LookupPrivilegeValueA", &adjustPrivileges, "AdjustTokenPrivileges"
      ) == 1) {
    HANDLE token;
    const auto open = reinterpret_cast<decltype(&OpenProcessToken)>(openToken);
    if (open(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &token) != FALSE) {
      TOKEN_PRIVILEGES privileges;
      privileges.PrivilegeCount = 1;
      const auto lookup = reinterpret_cast<decltype(&LookupPrivilegeValueA)>(lookupPrivilege);
      lookup(nullptr, "SeDebugPrivilege", &privileges.Privileges[0].Luid);
      privileges.Privileges[0].Attributes = enabled != 0 ? SE_PRIVILEGE_ENABLED : 0;
      const auto adjust = reinterpret_cast<decltype(&AdjustTokenPrivileges)>(adjustPrivileges);
      adjust(token, FALSE, &privileges, sizeof(privileges), nullptr, nullptr);
      result = GetLastError() == ERROR_SUCCESS;
      CloseHandle(token);
    }

    FreeLibrary(module);
  }

  return result;
}

// OFFSET: 0x00AEA8F0
// FUNCTION: fn_51453
int ProcessModuleApi::EnumerateModulesToolhelp(DWORD processId, ProcessModuleCallback callback, void* argument) {
  int result = 0;
  MODULEENTRY32 entry = {};
  const HANDLE snapshot = reinterpret_cast<decltype(&CreateToolhelp32Snapshot)>(this->createSnapshot)(TH32CS_SNAPMODULE, processId);
  if (snapshot == INVALID_HANDLE_VALUE) {
    GetLastError();
    return 0;
  }

  entry.dwSize = sizeof(entry);
  if (reinterpret_cast<decltype(&Module32First)>(this->moduleFirst)(snapshot, &entry)) {
    do {
      callback(entry.hModule, argument);
    } while (reinterpret_cast<decltype(&Module32Next)>(this->moduleNext)(snapshot, &entry));
    result = 1;
  }

  CloseHandle(snapshot);
  return result;
}

// OFFSET: 0x00AEA9D0
// FUNCTION: fn_51455
int ProcessModuleApi::EnumerateModules(DWORD processId, ProcessModuleCallback callback, void* argument) {
  return IsLegacyWindows() == TRUE ? this->EnumerateModulesToolhelp(processId, callback, argument)
                                   : this->EnumerateModulesPsapi(processId, callback, argument);
}

// OFFSET: 0x00AEABD0
// FUNCTION: fn_51459
int ProcessModuleApi::EnumerateModulesPsapi(DWORD processId, ProcessModuleCallback callback, void* argument) {
  DWORD needed = 0;
  int result = 0;
  DWORD count = 0x100;
  const HANDLE process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
  if (process == nullptr) {
    return 0;
  }

  HMODULE* modules = new HMODULE[count];
  BOOL loaded;
  while ((loaded = reinterpret_cast<decltype(&EnumProcessModules)>(this->enumProcessModules)(process, modules, count * sizeof(HMODULE), &needed)) != FALSE &&
         count < needed) {
    delete[] modules;
    count += 6;
    modules = new HMODULE[count];
  }

  if (loaded == FALSE || count != 0) {
    const int total = needed / sizeof(HMODULE);
    for (int index = 0; index < total; ++index) {
      callback(modules[index], argument);
    }
    result = 1;
  }

  CloseHandle(process);
  delete[] modules;
  return result;
}

// OFFSET: 0x00AEAD30
// FUNCTION: fn_51463
int ProcessModuleApi::FindModuleToolhelp(DWORD processId, DWORD moduleId, MODULEENTRY32* output, DWORD size) {
  BOOL result = FALSE;
  BOOL found = FALSE;
  HANDLE snapshot = nullptr;
  MODULEENTRY32 entry = {};

  snapshot = reinterpret_cast<decltype(&CreateToolhelp32Snapshot)>(this->createSnapshot)(TH32CS_SNAPMODULE, processId);
  if (snapshot == INVALID_HANDLE_VALUE) {
    GetLastError();
    return FALSE;
  }

  entry.dwSize = sizeof(entry);
  if (reinterpret_cast<decltype(&Module32First)>(this->moduleFirst)(snapshot, &entry)) {
    do {
      if (entry.th32ModuleID == moduleId) {
        std::memcpy(output, &entry, size);
        found = TRUE;
        break;
      }
    } while (reinterpret_cast<decltype(&Module32Next)>(this->moduleNext)(snapshot, &entry));
    result = found;
  } else {
    result = FALSE;
  }

  CloseHandle(snapshot);
  return result;
}

// OFFSET: 0x00AEAE10
// FUNCTION: fn_51466
ProcessModuleApi* ProcessModuleApi::Instance() {
  // GLOBAL: gl_30408
  static ProcessModuleApi api;
  if (api.bad) {
    return nullptr;
  }

  return &api;
}

// OFFSET: 0x00AEB050
// FUNCTION: fn_18125
BOOL IsLegacyWindows() {
  OSVERSIONINFOEXA version;
  std::memset(reinterpret_cast<unsigned char*>(&version) + sizeof(version.dwOSVersionInfoSize), 0, sizeof(version) - sizeof(version.dwOSVersionInfoSize));
  version.dwOSVersionInfoSize = sizeof(version);
  if (GetVersionExA(reinterpret_cast<OSVERSIONINFOA*>(&version)) == FALSE) {
    version.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
    if (GetVersionExA(reinterpret_cast<OSVERSIONINFOA*>(&version)) == FALSE) {
      return FALSE;
    }
  }

  return version.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS;
}

// OFFSET: 0x00AEB3A0
// FUNCTION: fn_51977
char* ExpandShortPath(const char* path, char* output) {
  char partial[MAX_PATH];
  WIN32_FIND_DATAA data;
  const char* source = path;
  char* target = output;
  char* current = partial;

  *output = '\0';
  if (source[1] == ':') {
    *current++ = *target++ = *source++;
    *current++ = *target++ = *source++;
    *target = '\0';
  }

  if (source[0] == '\\' && source[1] == '\\') {
    *target++ = *current++ = *source++;
    *target++ = *current++ = *source++;
    while (*source != '\\' && *source != '\0') {
      *current++ = *target++ = *source++;
    }
    *target++ = *current++ = *source++;
    while (*source != '\\' && *source != '\0') {
      *target++ = *current++ = *source++;
    }
    *target = '\0';
  }

  if (*source == '\\') {
    *current++ = *source++;
  }

  while (true) {
    while (*source != '\\' && *source != '\0') {
      *current++ = *source++;
    }

    *current = '\0';
    const HANDLE find = FindFirstFileA(partial, &data);
    if (find == INVALID_HANDLE_VALUE) {
      *output = '\0';
      return nullptr;
    }

    FindClose(find);
    lstrcatA(output, "\\");
    lstrcatA(output, data.cFileName);
    if (*source == '\0') {
      return output;
    }

    *current++ = *source++;
  }
}
