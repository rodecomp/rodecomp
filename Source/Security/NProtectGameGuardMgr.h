#ifndef RAGNAROK_SOURCE_SECURITY_NPROTECTGAMEGUARDMGR_H
#define RAGNAROK_SOURCE_SECURITY_NPROTECTGAMEGUARDMGR_H

#include <string>
#include <vector>
#include <windows.h>

// VTABLE: vt_00506
class CNProtectGameGuardMgr {
public:
  // VTABLE: vt_00505
  class lcCSAuthToken {
  public:
    // INLINED
    lcCSAuthToken(int id, std::vector<unsigned char> bytes) : id(id), bytes(bytes) {
    }

    // INLINED
    virtual ~lcCSAuthToken() {
    }

    /* 0004 */ int id;
    /* 0008 */ std::vector<unsigned char> bytes;
  };

  // OFFSET: 0x0076C240
  // FUNCTION: fn_47506
  CNProtectGameGuardMgr() : authCounter(0), m_gameLib(nullptr), m_hasError(false) {
    this->m_initialized = false;
    InitializeCriticalSection(&this->m_lock);
    if (this->Initialize()) {
      this->m_initialized = true;
    }
  }

  static bool Create();
  static void Destroy();
  static const char* GameName();

  virtual ~CNProtectGameGuardMgr();

  /* 0004 */ bool m_initialized;
  /* 0008 */ unsigned int authCounter;
  /* 000C */ void* m_gameLib;
  /* 0010 */ bool m_hasError;
  /* 0014 */ std::string m_errorMessage;
  /* 002C */ CRITICAL_SECTION m_lock;
  /* 0044 */ std::vector<lcCSAuthToken> m_tokens;

  void AddToken(const lcCSAuthToken& token);
  void ProcessAuth(int first, int second);
  void SendNextAuthToken();
  void CheckGameMon();
  bool HasError();
  std::string ErrorMessage();
  const char* GetInfo();
  unsigned int GetAuthCounter();
  void SetHwnd(HWND window);
  bool Initialize();
  void ReleaseGameLib();
  void IncrementCounter();
  void SetError(const char* file, int line, std::string message);
  void SendUserId(const char* text);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CNProtectGameGuardMgr, m_errorMessage) == 0x14);
static_assert(offsetof(CNProtectGameGuardMgr, m_lock) == 0x2C);
static_assert(offsetof(CNProtectGameGuardMgr, m_tokens) == 0x44);
static_assert(sizeof(CNProtectGameGuardMgr::lcCSAuthToken) == 0x14);
static_assert(sizeof(CNProtectGameGuardMgr) == 0x50);
#endif

extern CNProtectGameGuardMgr* g_nProtectGameGuardMgr;

int __stdcall GameGuardCallback(int code, const int* packet);

#endif
