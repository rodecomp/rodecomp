#include "Client/Input/ImeHelper.h"
#include "Client/Input/VietnameseInput.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdio>
#include <cstring>
#include <windows.h>

typedef int(__cdecl* ImeHelperProc)(HWND window, const char* version);
typedef ImeHelperProc(__stdcall* QueryImeHelperProc)(DWORD command, const char* version);

// GLOBAL: gl_30457
ImeHelper* ImeHelper::s_instance;

// OFFSET: 0x00AFB280
// FUNCTION: fn_51998
ImeHelper::ImeHelper() {
  if (s_instance == nullptr) {
    s_instance = this;
  }
}

// OFFSET: 0x00AFB2A0
// FUNCTION: fn_18303
ImeHelper::~ImeHelper() {
  this->Stop();
}

typedef void(__cdecl* ImeStopProc)(const char* version);
typedef ImeStopProc(__stdcall* QueryImeStopProc)(DWORD command, const char* version);

// OFFSET: 0x00AFB3B0
// FUNCTION: fn_52000
void ImeHelper::Stop() {
  constexpr DWORD SGP_COMMAND_STOP = 0x9000F004;
  HMODULE module = LoadLibraryA("IMESCHLP");
  if (module) {
    QueryImeStopProc query = reinterpret_cast<QueryImeStopProc>(GetProcAddress(module, "QueryIMEHelper"));
    if (query) {
      ImeStopProc stop = query(SGP_COMMAND_STOP, "5,01,2600,1832");
      if (stop) {
        stop("5,01,2600,1832");
      }

      FreeLibrary(GetModuleHandleA("IMESCHLP"));
      OutputDebugStringA("Secure Game Pack이 정상적으로 해제하였습니다");
    }
  }
}

// OFFSET: 0x00AFB330
// FUNCTION: fn_51999
void ImeHelper::DestroyInstance() {
  if (s_instance) {
    delete s_instance;
    s_instance = nullptr;
  }
}

// OFFSET: 0x00AFB5D0
// FUNCTION: fn_18304
void ImeHelper::Notify() {
  constexpr DWORD SGP_COMMAND_UNKNOWN_0x9000F003 = 0x9000F003;
  QueryImeHelperProc query = reinterpret_cast<QueryImeHelperProc>(GetProcAddress(LoadLibraryA("IMESCHLP"), "QueryIMEHelper"));
  if (query) {
    ImeHelperProc helper = query(SGP_COMMAND_UNKNOWN_0x9000F003, "5,01,2600,1832");
    if (helper) {
      helper(hWnd, "5,01,2600,1832");
    }
  }
}

// OFFSET: 0x00AFB610
// FUNCTION: fn_18305
void HandleImeError(const int* error) {
  switch (*error) {
  case SGP_CODE_ALREADY_RUNNING:
    g_windowMgr.Confirm(LookupMessage(MSI_SGP_CODE_ALREADY_RUNNING), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case SGP_CODE_DETECTED_MACRO:
    g_windowMgr.Confirm(LookupMessage(MSI_SGP_CODE_DETECTED_MACRO), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case SGP_CODE_DETECTED_SPEEDHACK:
    g_windowMgr.Confirm(LookupMessage(MSI_SGP_CODE_DETECTED_SPEEDHACK), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case SGP_CODE_DETECTED_APIHOOK:
    g_windowMgr.Confirm(LookupMessage(MSI_SGP_CODE_DETECTED_APIHOOK), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  case SGP_CODE_DETECTED_MSGHOOK:
    g_windowMgr.Confirm(LookupMessage(MSI_SGP_CODE_DETECTED_MSGHOOK), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  }

  ImeHelper::s_instance->Notify();
  GetRagConnection().Close();
  g_modeMgr.Quit();
}

typedef int(__cdecl* ImeStartProc)(HWND window, char* buffer, void(__cdecl* callback)(const int* error), const char* version);
typedef ImeStartProc(__stdcall* QueryImeStartProc)(DWORD command, const char* version);
typedef DWORD(__cdecl* ImeErrorProc)();
typedef ImeErrorProc(__stdcall* QueryImeErrorProc)(DWORD command, const char* version);
typedef int(__cdecl* ImeCheckProc)(HWND window, char* buffer);
typedef ImeCheckProc(__stdcall* QueryImeCheckProc)(DWORD command, const char* version);

// OFFSET: 0x00AFB410
// FUNCTION: fn_51502
bool ImeHelper::Start() {
  constexpr DWORD SGP_COMMAND_CHECK = 0x9000F001;
  constexpr DWORD SGP_COMMAND_START = 0x9000F002;
  constexpr DWORD SGP_COMMAND_GET_ERROR = 0x9000F005;
  FARPROC query = GetProcAddress(LoadLibraryA("IMESCHLP"), "QueryIMEHelper");
  if (!query) {
    MessageBoxA(hWnd, "IMESCHLP.dll을 로드하는데 실패", ":::Warning:::", MB_ICONINFORMATION);
    return false;
  }

  char buffer[128];
  std::memset(buffer, 0, sizeof(buffer));
  ImeStartProc start = reinterpret_cast<QueryImeStartProc>(query)(SGP_COMMAND_START, "5,01,2600,1832");
  if (start) {
    const int result = start(hWnd, buffer, HandleImeError, "5,01,2600,1832");
    if (result != 1) {
      if (result == SGP_CODE_ALREADY_RUNNING) {
        g_windowMgr.Confirm(LookupMessage(MSI_SGP_CODE_ALREADY_RUNNING), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->Notify();
      }

      ImeErrorProc error = reinterpret_cast<QueryImeErrorProc>(query)(SGP_COMMAND_GET_ERROR, "5,01,2600,1832");
      if (error) {
        char text[256];
        std::sprintf(text, "내부적인 오류가 발생하여 더 이상 진행할 수 없습니다     \n\n에러 코드: 0x%08X, 0x%08X", result, error());
        MessageBoxA(hWnd, text, ":::Warning:::", 0);
      }
    } else {
      ImeCheckProc verify = reinterpret_cast<QueryImeCheckProc>(query)(SGP_COMMAND_CHECK, "5,01,2600,1832");
      if (verify && !verify(hWnd, buffer)) {
        MessageBoxA(hWnd, LookupMessage(MSI_SGP_CODE_NOT_EQUALENCRYPTEDDATA), "::: Warning :::", MB_OKCANCEL);
        return false;
      }

      OutputDebugStringA("Secure Game Pack이 정상적으로 실행되었습니다");
    }
  }

  return true;
}

// OFFSET: 0x00AFB740
// FUNCTION: fn_52001
CVietnameseIme::CVietnameseIme(HWND window) {
  this->m_window = window;
  this->m_input = nullptr;
  this->m_lastCharacter = 0;
  this->m_enabled = 0;
}

// OFFSET: 0x00AFB760
// FUNCTION: fn_52003
CVietnameseIme::CVietnameseIme() {
  this->m_window = nullptr;
  this->m_input = nullptr;
  this->m_lastCharacter = 0;
  this->m_enabled = 0;
}

// OFFSET: 0x00AFB780
// FUNCTION: fn_18306
void ImeHelperNoop() {
}

// OFFSET: 0x00AFB790
// FUNCTION: fn_51161
int CVietnameseIme::ChangeMode(int type) {
  if (this->m_input) {
    return this->m_input->ChangeMode(type);
  }

  return 0;
}

// OFFSET: 0x00AFB7B0
// FUNCTION: fn_51162
void CVietnameseIme::ReplaceCharacter(int character) {
  if (this->m_lastBytes[1]) {
    SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  }

  SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  SendMessageA(this->m_window, WM_USER + 100, character, 1);
  this->m_lastCharacter = character;
}

// OFFSET: 0x00AFB800
// FUNCTION: fn_51163
void CVietnameseIme::ReplaceComposed(int character) {
  if (this->m_lastBytes[1]) {
    SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  }

  SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  SendMessageA(this->m_window, WM_USER + 100, character, 1);
  this->m_lastCharacter = character;
}

// OFFSET: 0x00AFB850
// FUNCTION: fn_51164
void CVietnameseIme::Release() {
  if (this->m_input) {
    this->m_input->Release();
    delete this->m_input;
  }
}

// OFFSET: 0x00AFB870
// FUNCTION: fn_51165
std::uint16_t CVietnameseIme::ComposeKey(char key, int) {
  unsigned short output = 0xFFFF;
  int replaced = 1;
  const int state = this->m_input->Compose(key, &output, &replaced);
  if (state == VIETNAMESE_COMPOSE_MODIFYING) {
    if (replaced == 1) {
      this->OutputCharacter(output);
    } else {
      this->ReplaceCharacter(output);
    }
  } else if (state != VIETNAMESE_COMPOSE_BASE_PENDING) {
    if (state == VIETNAMESE_COMPOSE_IDLE) {
      this->ReplaceComposed(output);
      this->OutputCharacter(key);
    }
  }

  return this->m_result;
}

// OFFSET: 0x00AFB970
// FUNCTION: fn_51166
int CVietnameseIme::Initialize(HWND__* window, int language, int type) {
  this->m_window = window;
  if (language == 102) {
    if (this->m_input) {
      delete this->m_input;
    }
    this->m_input = new CVietnameseInput;
  }

  if (this->m_input) {
    return this->m_input->SetMode(type);
  }

  return 0;
}

// OFFSET: 0x00AFBA20
// FUNCTION: fn_51167
int CVietnameseIme::ProcessKey(char key) {
  if (this->m_enabled && this->m_input->IsComposeKey(key)) {
    return 1;
  }

  this->OutputCharacter(key);
  return 0;
}

// OFFSET: 0x00AFBA70
// FUNCTION: fn_51168
void CVietnameseIme::OutputCharacter(int character) {
  SendMessageA(this->m_window, WM_USER + 100, character, 1);
  this->m_lastCharacter = character;
}

// OFFSET: 0x00AFBAA0
// FUNCTION: fn_51169
void CVietnameseIme::OnKeyDown(int key) {
  switch (key) {
  case VK_CONTROL:
    this->m_controlDown = 1;
    break;
  case VK_MENU:
    this->m_altDown = 1;
    break;
  }
}

// OFFSET: 0x00AFBAD0
// FUNCTION: fn_51170
void CVietnameseIme::OnKeyUp(int key) {
  if (this->m_controlDown && this->m_altDown) {
    this->m_enabled = !this->m_enabled;
  }

  switch (key) {
  case VK_CONTROL:
    this->m_controlDown = 0;
    break;
  case VK_MENU:
    this->m_altDown = 0;
    break;
  }
}

// OFFSET: 0x00AFBB10
// FUNCTION: fn_51172
void CVietnameseIme::Reset() {
  if (this->m_input) {
    this->m_input->Reset(1);
  }
}

// OFFSET: 0x00AFBB20
// FUNCTION: fn_18307
TELEXInputMode::TELEXInputMode() {
}

// OFFSET: 0x00AFC1F0
// FUNCTION: fn_18317
VNIInputMode::VNIInputMode() {
}

