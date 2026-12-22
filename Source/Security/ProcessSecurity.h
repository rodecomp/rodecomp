#ifndef RAGNAROK_SOURCE_SECURITY_PROCESSSECURITY_H
#define RAGNAROK_SOURCE_SECURITY_PROCESSSECURITY_H

#include <cstddef>
#include <windows.h>
#include <tlhelp32.h>

using ProcessModuleCallback = void(CALLBACK*)(HMODULE module, void* argument);

class ProcessModuleApi {
public:
  static ProcessModuleApi* Instance();

  /* 0000 */ FARPROC enumProcessModules;
  /* 0004 */ FARPROC getModuleFileName;
  /* 0008 */ FARPROC createSnapshot;
  /* 000C */ FARPROC processFirst;
  /* 0010 */ FARPROC processNext;
  /* 0014 */ FARPROC moduleFirst;
  /* 0018 */ FARPROC moduleNext;
  /* 001C */ HMODULE library;
  /* 0020 */ int bad;
  /* 0024 */ int usePsapi;

  ProcessModuleApi();
  ~ProcessModuleApi();

  void Initialize();
  void InitializeToolhelp();
  void InitializePsapi();
  void Release();
  int Bad() const;
  void TypeEncryptedText(HMODULE module, const BYTE* data, DWORD size);
  BOOL SetDebugPrivilege(int enabled);
  int EnumerateModulesToolhelp(DWORD processId, ProcessModuleCallback callback, void* argument);
  int EnumerateModules(DWORD processId, ProcessModuleCallback callback, void* argument);
  int EnumerateModulesPsapi(DWORD processId, ProcessModuleCallback callback, void* argument);
  int FindModuleToolhelp(DWORD processId, DWORD moduleId, MODULEENTRY32* output, DWORD size);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(ProcessModuleApi, bad) == 0x20);
static_assert(offsetof(ProcessModuleApi, usePsapi) == 0x24);
#endif

int RemoveProtectionTools();
int LoadLibraryFunctions(HMODULE* module, const char* name, int count, ...);
BOOL IsLegacyWindows();
char* ExpandShortPath(const char* path, char* output);

#endif
