#include "Security/ReassemblyPacketMgr.h"
#include "Security/NProtectGameGuardMgr.h"
#include "Security/NProtectGameMon.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Application/Launcher.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Threading/NSyncObject.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"

#include "Resource/MSGSTRINGID.h"
#include <array>
#include <cstdint>
#include <cstring>
#include <malloc.h>
#include <new>
#include <string>

// GLOBAL: gl_24848
CNProtectGameGuardMgr* g_nProtectGameGuardMgr;

// STRING: st_16836
static const char g_devClientTag[] = "Dev";

// STRING: st_02591
static const char g_nprotectSource[] = "C:\\repositories\\RagnarokClient\\RagnarokClient\\Security Solution\\nProtectGameGuard\\CNProtectGameGuardMgr.cpp";

class CNPGameLib {
public:
  // INLINED
  explicit CNPGameLib(const char* gameName) {
    PreInitNPGameMonA(gameName);
  }

  // INLINED
  int Init() {
    return InitNPGameMon();
  }
};

// OFFSET: 0x0076C3E0
// FUNCTION: fn_45544
CNProtectGameGuardMgr::~CNProtectGameGuardMgr() {
  this->ReleaseGameLib();
  DeleteCriticalSection(&this->m_lock);
}

// OFFSET: 0x0076C5D0
// FUNCTION: fn_49058
void CNProtectGameGuardMgr::AddToken(const lcCSAuthToken& token) {
  NSyncObject lock(&this->m_lock);
  this->m_tokens.push_back(token);
}

// OFFSET: 0x0076C670
// FUNCTION: fn_08205
void CNProtectGameGuardMgr::ProcessAuth(int first, int second) {
  NSyncObject lock(&this->m_lock);
  Send_CSAuth3ToGameMon(reinterpret_cast<const unsigned char*>(first), second, this->authCounter);
}

// OFFSET: 0x0076C6E0
// FUNCTION: fn_08207
void CNProtectGameGuardMgr::Stop() {
  NSyncObject lock(&this->m_lock);
  if (this->m_tokens.empty()) {
    return;
  }

  const CNProtectGameGuardMgr::lcCSAuthToken& token = this->m_tokens.front();
  const unsigned int counter = g_nProtectGameGuardMgr->GetAuthCounter();
  if (token.id == static_cast<int>(counter) && token.bytes.size() != 0) {
    struct CsAuthPacket {
      /* 0000 */ std::uint16_t id;
      /* 0002 */ std::uint16_t length;
      /* 0004 */ unsigned char data[1];
    };

    const std::size_t byteCount = token.bytes.size();
    const std::size_t length = byteCount + 4;
    CsAuthPacket* const packet = static_cast<CsAuthPacket*>(_malloca(length));
    if (packet) {
      memcpy_s(packet->data, byteCount, token.bytes.data(), token.bytes.size());
      packet->id = static_cast<std::uint16_t>(ID_CZ_NPROTECTGAMEGUARDCSAUTH);
      packet->length = static_cast<std::uint16_t>(length);
      GetRagConnection().Send(packet->length, packet);
      _freea(packet);
    }
  }

  this->m_tokens.erase(this->m_tokens.begin());
}

// OFFSET: 0x0076C930
// FUNCTION: fn_08208
void CNProtectGameGuardMgr::Tick() {
  NSyncObject lock(&this->m_lock);
  if (CheckNPGameMon() != NPGAMEMON_SUCCESS) {
    this->SetError(g_nprotectSource, 0x1E4, "");
  }
}

// OFFSET: 0x0076CD60
// FUNCTION: fn_08210
bool CNProtectGameGuardMgr::Create() {
  if (g_nProtectGameGuardMgr != nullptr) {
    return false;
  }

  CNProtectGameGuardMgr* manager = new (std::nothrow) CNProtectGameGuardMgr;
  g_nProtectGameGuardMgr = manager;
  if (manager == nullptr) {
    return false;
  }

  if (!manager->m_initialized) {
    delete manager;
    g_nProtectGameGuardMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x0076CE70
// FUNCTION: fn_52295
void CNProtectGameGuardMgr::ReleaseGameLib() {
  void* gameLib = this->m_gameLib;
  if (gameLib) {
    CloseNPGameMon();
    ::operator delete(gameLib, 1);
    this->m_gameLib = nullptr;
  }
}

// OFFSET: 0x0076CEA0
// FUNCTION: fn_08212
void CNProtectGameGuardMgr::Destroy() {
  if (g_nProtectGameGuardMgr) {
    delete g_nProtectGameGuardMgr;
    g_nProtectGameGuardMgr = nullptr;
  }
}

// OFFSET: 0x0076CEC0
// FUNCTION: fn_08213
bool CNProtectGameGuardMgr::HasError() {
  NSyncObject lock(&this->m_lock);
  return this->m_hasError;
}

// OFFSET: 0x0076CF30
// FUNCTION: fn_08215
std::string CNProtectGameGuardMgr::ErrorMessage() {
  NSyncObject lock(&this->m_lock);
  return this->m_errorMessage;
}

// OFFSET: 0x0076CFB0
// FUNCTION: fn_08216
const char* CNProtectGameGuardMgr::GameName() {
  switch (g_serviceType) {
  case ServiceChina: {
    return OBFUSCATE_TEXT("ROCN", 0x7321C3814F8799E1ULL);
  }
  case ServiceKorea:
    if (std::strstr(g_session.m_launchServerName, g_devClientTag) != nullptr) {
      return OBFUSCATE_TEXT("RagnarokKR", 0x7941D76335CFA14FULL);
    } else {
      return OBFUSCATE_TEXT("RagnarokKR", 0x0F15B16B5BAFD57FULL);
    }
  case ServiceJapan: {
    return OBFUSCATE_TEXT("RagnarokJP", 0x7DE349D717D7F123ULL);
  }
  case ServiceBrazil: {
    return OBFUSCATE_TEXT("RagnarokBR", 0x9FED7DA189490D5DULL);
  }
  case ServicePhilippine: {
    return OBFUSCATE_TEXT("RagnarokPH", 0x452FEF0D7FC95565ULL);
  }
  case ServiceTaiwan: {
    return OBFUSCATE_TEXT("ROTW", 0xF3CB6F7711A71B6DULL);
  }
  default: {
    return OBFUSCATE_TEXT("Ragnarok", 0x839B27DF8F5967B3ULL);
  }
  }
}

// OFFSET: 0x0076D5E0
// FUNCTION: fn_51671
const char* CNProtectGameGuardMgr::GetInfo() {
  NSyncObject lock(&this->m_lock);
  if (this == nullptr) {
    return OBFUSCATE_TEXT("unknown", 0x793F370985ED674FULL);
  }

  if (this->m_gameLib == nullptr) {
    return OBFUSCATE_TEXT("unknown", 0xCB1D253B7FE1F563ULL);
  }

  if (GetGameMonInfo() == nullptr) {
    return OBFUSCATE_TEXT("unknown", 0x7115D9F973F913C9ULL);
  }

  return GetGameMonInfo();
}

// OFFSET: 0x0076D840
// FUNCTION: fn_51673
unsigned int CNProtectGameGuardMgr::GetAuthCounter() {
  NSyncObject lock(&this->m_lock);
  return this->authCounter;
}

// OFFSET: 0x0076D8A0
// FUNCTION: fn_08217
void CNProtectGameGuardMgr::SetHwnd(HWND window) {
  NSyncObject lock(&this->m_lock);
  SetHwndToGameMon(reinterpret_cast<unsigned long>(window));
}

// OFFSET: 0x0076DF40
// FUNCTION: fn_08220
void CNProtectGameGuardMgr::IncrementCounter() {
  NSyncObject lock(&this->m_lock);
  ++this->authCounter;
}

// OFFSET: 0x0076DFA0
// FUNCTION: fn_08221
void CNProtectGameGuardMgr::SetError(const char*, int, std::string message) {
  NSyncObject lock(&this->m_lock);
  if (!this->m_hasError) {
    this->m_hasError = true;
    this->m_errorMessage = message;
  }
}

// OFFSET: 0x0076E040
// FUNCTION: fn_08222
void CNProtectGameGuardMgr::Send(const char* text) {
  NSyncObject lock(&this->m_lock);
  SendUserIDToGameMon(text);
}

struct GameGuardAuthRequest {
  /* 0000 */ int id;
  /* 0004 */ int length;
  /* 0008 */ unsigned char data[1];
};

static_assert(offsetof(GameGuardAuthRequest, data) == 8);

// OFFSET: 0x0076D910
// FUNCTION: fn_08219
int __stdcall GameGuardCallback(int code, const int* packet) {
  switch (code) {
  case NPGAMEMON_SPEEDHACK: {
    CNProtectGameGuardMgr* manager = g_nProtectGameGuardMgr;
    manager->SetError(
      g_nprotectSource, 0x136,
      std::string(FormatString([]() { return OBFUSCATE_TEXT("%s(%d)", 0x0F41EBBDA32D1B17ULL); }(), LookupMessage(MSI_SPEEDHACK_DETECT), code))
    );
    return 0;
  }
  case NPGAMEMON_COMM_ERROR:
  case NPGAMEMON_COMM_CLOSE: {
    CNProtectGameGuardMgr* manager = g_nProtectGameGuardMgr;
    manager->SetError(g_nprotectSource, 0x13B, std::string(FormatString(OBFUSCATE_TEXT("unknown(%d)", 0x2D51E3B7236175EDULL), code)));
    return 0;
  }
  case NPGAMEMON_INIT_ERROR: {
    CNProtectGameGuardMgr* manager = g_nProtectGameGuardMgr;
    manager->SetError(
      g_nprotectSource, 0x13F,
      std::string(FormatString([]() { return OBFUSCATE_TEXT("%s(%d)", 0x176F138D5DD7F365ULL); }(), LookupMessage(MSI_INIT_ERROR), code))
    );
    return 0;
  }
  case NPGAMEMON_GAMEHACK_KILLED:
  case NPGAMEMON_GAMEHACK_DETECT: {
    CNProtectGameGuardMgr* manager = g_nProtectGameGuardMgr;
    manager->SetError(g_nprotectSource, 0x14B, std::string(LookupMessage(MSI_GAMEHACK_DETECT2)));
    return 0;
  }
  case NPGAMEMON_GAMEHACK_DOUBT: {
    CNProtectGameGuardMgr* manager = g_nProtectGameGuardMgr;
    manager->SetError(
      g_nprotectSource, 0x151,
      std::string(FormatString([]() { return OBFUSCATE_TEXT("%s(%d)", 0xFBD599E117C547C1ULL); }(), LookupMessage(MSI_GAMEHACK_DOUBT), code))
    );
    return 0;
  }
  case NPGAMEMON_CHECK_CSAUTH2:
  case NPGAMEMON_GAMEHACK_REPORT:
    return 1;
  case NPGAMEMON_CHECK_CSAUTH3: {
    CNProtectGameGuardMgr* manager = g_nProtectGameGuardMgr;
    const auto* request = reinterpret_cast<const GameGuardAuthRequest*>(packet);
    manager->AddToken(CNProtectGameGuardMgr::lcCSAuthToken(request->id, std::vector<unsigned char>(request->data, request->data + request->length)));
    break;
  }
  default:
    break;
  }
  return 1;
}

// OFFSET: 0x0076C9D0
// FUNCTION: fn_08209
bool CNProtectGameGuardMgr::Initialize() {
  CNPGameLib* gameLib = new (std::nothrow) CNPGameLib(GameName());
  this->m_gameLib = gameLib;
  if (gameLib == nullptr) {
    return false;
  }

  const int status = gameLib->Init();
  if (status != NPGAMEMON_SUCCESS) {
    char message[0x400] = {};
    StringFormat(message, sizeof(message), static_cast<std::size_t>(-1), OBFUSCATE_KEY("GameGuard Error: %lu", 0xCFF3899D95AF355FULL).Text(), status);

    char title[0x100] = {};
    StringFormat(title, sizeof(title), static_cast<std::size_t>(-1), OBFUSCATE_KEY("GameGuard Error : %lu", 0xE52DF30DCBAF7125ULL).Text(), status);

    if (std::strstr(g_commandLine, OBFUSCATE_KEY("ApplyNPGE", 0x4F99DF03C3EF31B7ULL).Text()) == nullptr) {
      MessageBoxA(hWnd, message, title, 0);
      return false;
    }
    WriteMyLog(g_nprotectSource, 0x284, title);
  }

  SetCallbackToGameMon(GameGuardCallback);
  return true;
}

// OFFSET: 0x00B156D0
// FUNCTION: fn_47503
bool CReassemblyPacketMgr::Init() {
  return CReassemblyPacketImpl::Create() != false;
}

// OFFSET: 0x00B156E0
// FUNCTION: fn_18424
bool CReassemblyPacketMgr::CreateInstance() {
  if (g_reassemblyPacketMgr == nullptr) {
    g_reassemblyPacketMgr = new (std::nothrow) CReassemblyPacketMgr();
    if (g_reassemblyPacketMgr != nullptr) {
      if (!g_reassemblyPacketMgr->m_valid) {
        delete g_reassemblyPacketMgr;
        g_reassemblyPacketMgr = nullptr;
        return false;
      }
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00B157A0
// FUNCTION: fn_18425
void CReassemblyPacketMgr::Release() {
  CReassemblyPacketImpl::Destroy();
}

// OFFSET: 0x00B157B0
// FUNCTION: fn_18426
void CReassemblyPacketMgr::DestroyInstance() {
  if (g_reassemblyPacketMgr != nullptr) {
    delete g_reassemblyPacketMgr;
    g_reassemblyPacketMgr = nullptr;
  }
}
