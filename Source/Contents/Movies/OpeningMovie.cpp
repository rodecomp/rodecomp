#include "Client/Application/Registry.h"
#include "Contents/Movies/OpeningMovie.h"

#include <cstdint>

// GLOBAL: gl_30463
static std::uint64_t g_waitFrequency = 1000;
// GLOBAL: gl_30464
static int g_waitPending;
// GLOBAL: gl_30465
static int g_waitOverrun;
// GLOBAL: gl_30466
static int g_waitInitialized;

// OFFSET: 0x00AE7C10
// FUNCTION: fn_18080
COpeningMovie::COpeningMovie() : m_handle(nullptr), unknown_0004(0), m_playing(false) {
}

// OFFSET: 0x00AE7C30
// FUNCTION: fn_52196
void COpeningMovie::WaitMicroseconds(int microseconds) {
  if (!g_waitInitialized) {
    g_waitInitialized = 1;
    QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER*>(&g_waitFrequency));
  }

  g_waitPending += microseconds;
  if (g_waitPending - g_waitOverrun > 1000) {
    std::uint64_t start;
    std::uint64_t elapsed;

    g_waitPending -= g_waitOverrun;
    QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&start));
    Sleep(g_waitPending / 1000);
    QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&elapsed));
    elapsed = (elapsed - start) * 1000000 / g_waitFrequency;
    g_waitOverrun = static_cast<std::uint32_t>(elapsed) - g_waitPending;
    g_waitPending %= 1000;
  }
}

// OFFSET: 0x00AE7D30
// FUNCTION: fn_52198
int COpeningMovie::HandleCommand(unsigned short command) {
  if (this->m_playing) {
    if (command == 0x67) {
      BinkGoto(this->m_handle, 1500, 1);
    } else {
      this->m_playing = false;
    }

    this->m_mode = command != 0x52;
    return 0;
  }

  return 1;
}

// OFFSET: 0x00AE7D90
// FUNCTION: fn_52201
int COpeningMovie::Close() {
  if (this->m_handle) {
    BinkClose(this->m_handle);
    this->m_handle = nullptr;
  }

  return 1;
}

// OFFSET: 0x00AE7DB0
// FUNCTION: fn_52205
int COpeningMovie::Open() {
  BinkSetSoundSystem(BinkOpenDirectSound, 0);
  this->m_handle = BinkOpen("openning.bik", 0);
  return this->m_handle != nullptr;
}

// OFFSET: 0x00AE7DE0
// FUNCTION: fn_52208
void COpeningMovie::Play(int skipSeen) {
  this->LoadMode();
  if (this->m_mode == 1 && skipSeen == 1) {
    return;
  }

  if (!this->Open()) {
    return;
  }

  this->m_playing = true;

  MSG message;
  while (true) {
    if (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
      if (message.message == WM_QUIT) {
        break;
      }
      TranslateMessage(&message);
      DispatchMessageA(&message);
    } else {
      if (!BinkWait(this->m_handle)) {
        break;
      }
      this->WaitMicroseconds(500);
    }
  }

  this->m_playing = false;
  this->Close();
  this->SaveMode();
}

// OFFSET: 0x00AE8010
// FUNCTION: fn_52211
void COpeningMovie::Pause(int pause) {
  BinkPause(this->m_handle, pause);
}

// OFFSET: 0x00AE8030
// FUNCTION: fn_52219
int COpeningMovie::LoadMode() {
  HKEY key;
  if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, g_subKey, 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
    DWORD type = REG_DWORD;
    DWORD size = sizeof(this->m_mode);
    RegQueryValueExA(key, "BINKMODE", nullptr, &type, reinterpret_cast<BYTE*>(&this->m_mode), &size);
    RegCloseKey(key);
  }

  return 1;
}

// OFFSET: 0x00AE80A0
// FUNCTION: fn_52220
int COpeningMovie::SaveMode() {
  HKEY key;
  DWORD disposition = 0;
  if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, g_subKey, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
    RegSetValueExA(key, "BINKMODE", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&this->m_mode), sizeof(this->m_mode));
    RegCloseKey(key);
  }

  return 1;
}
