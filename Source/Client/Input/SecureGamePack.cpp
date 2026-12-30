#include "Client/Input/SecureGamePack.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"

typedef int(__cdecl* ImeHelperProc)(HWND window, const char* version);
typedef ImeHelperProc(__stdcall* QueryImeHelperProc)(DWORD command, const char* version);

// GLOBAL: gl_30457
SecureGamePack* SecureGamePack::s_instance;

// OFFSET: 0x00AFB280
// FUNCTION: fn_51998
SecureGamePack::SecureGamePack() {
  if (s_instance == nullptr) {
    s_instance = this;
  }
}

// OFFSET: 0x00AFB2A0
// FUNCTION: fn_18303
SecureGamePack::~SecureGamePack() {
  this->Stop();
}

typedef void(__cdecl* ImeStopProc)(const char* version);
typedef ImeStopProc(__stdcall* QueryImeStopProc)(DWORD command, const char* version);

// OFFSET: 0x00AFB3B0
// FUNCTION: fn_52000
void SecureGamePack::Stop() {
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
void SecureGamePack::DestroyInstance() {
  if (s_instance) {
    delete s_instance;
    s_instance = nullptr;
  }
}

// OFFSET: 0x00AFB5D0
// FUNCTION: fn_18304
void SecureGamePack::Notify() {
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
void HandleSecureGamePackAlert(const int* error) {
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

  SecureGamePack::s_instance->Notify();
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
bool SecureGamePack::Start() {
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
    const int result = start(hWnd, buffer, HandleSecureGamePackAlert, "5,01,2600,1832");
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
