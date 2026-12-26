#include "Client/Session/Session.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Script/LuaScript.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Contents/UserData/AccountUserData.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/Hotkeys/UserHotkeyMgr.h"
#include "Contents/Hotkeys/UserHotkeyScript.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Network/TextEncoding.h"
#include "Utility/Async/AsyncDiagnostic.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <json/reader.h>
#include <json/writer.h>
#include <algorithm>
#include <cstddef>
#include <new>

namespace {
  enum AccountDataLoadType : int {
    ACCOUNT_DATA_LOAD_WITH_PAYLOAD = 1,
    ACCOUNT_DATA_LOAD_UNKNOWN_2 = 2,
  };

  // INLINED
  const char* DefaultWorldName() {
    return OBFUSCATE_KEY("unknown", 0x1D6D75EDE7CD311FULL).Text();
  }
}

// STATIC: 0x01389760
// GLOBAL: gl_24351
CAccountLinkedUserDataMgr* g_accountLinkedUserDataMgr;

// OFFSET: 0x005BB530
// FUNCTION: fn_46463
CAccountLinkedUserDataMgr::CAccountLinkedUserDataMgr()
    : m_accountId(0), m_worldName(DefaultWorldName()), m_loaded(false), m_pendingLoads(0), m_saveUrl(""), m_loadUrl("") {
  this->m_enabled = true;
}

// OFFSET: 0x005BBB00
// FUNCTION: fn_46464
__declspec(noinline) CAccountLinkedUserDataMgr::~CAccountLinkedUserDataMgr() = default;

class WhisperNameAppender {
  /* 0000 */ Json::Value& values;

public:
  // INLINED
  explicit WhisperNameAppender(Json::Value& output) : values(output) {}

  // INLINED
  void operator()(std::string name) const {
    this->values.append(ToUtf8(name, g_textCodePage));
  }
};

// OFFSET: 0x005BB190
// FUNCTION: fn_03454
template <>
__declspec(noinline) WhisperNameAppender std::for_each(std::set<std::string>::const_iterator first, std::set<std::string>::const_iterator last, WhisperNameAppender function) {
  std::_Adl_verify_range(first, last);
  auto unwrappedFirst = std::_Get_unwrapped(first);
  const auto unwrappedLast = std::_Get_unwrapped(last);
  for (; unwrappedFirst != unwrappedLast; ++unwrappedFirst) {
    function(*unwrappedFirst);
  }

  return function;
}

// INLINED
void CWhisperBlockMgr::Export(Json::Value& values) const {
  std::for_each(this->m_names.begin(), this->m_names.end(), WhisperNameAppender{values});
}

// OFFSET: 0x005BBEC0
// FUNCTION: fn_48909
void ExportWhisperBlockList(Json::Value& data) {
  Json::Value values;
  g_whisperBlockMgr->Export(values);
  data["WhisperBlockList"] = values;
}

// OFFSET: 0x005BBF50
// FUNCTION: fn_03459
bool CAccountLinkedUserDataMgr::Initialize() {
  if (g_accountLinkedUserDataMgr) {
    return false;
  }

  g_accountLinkedUserDataMgr = new (std::nothrow) CAccountLinkedUserDataMgr;
  if (!g_accountLinkedUserDataMgr) {
    return false;
  }

  if (!g_accountLinkedUserDataMgr->m_enabled) {
    delete g_accountLinkedUserDataMgr;
    g_accountLinkedUserDataMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x005BC150
// FUNCTION: fn_03460
void CAccountLinkedUserDataMgr::Shutdown() {
  if (g_accountLinkedUserDataMgr) {
    delete g_accountLinkedUserDataMgr;
    g_accountLinkedUserDataMgr = nullptr;
  }
}

// OFFSET: 0x005BC170
// FUNCTION: fn_03461
std::string CAccountLinkedUserDataMgr::LoadUrl() const {
  return this->m_loadUrl;
}

// OFFSET: 0x005BC1D0
// FUNCTION: fn_03462
std::string CAccountLinkedUserDataMgr::SaveUrl() const {
  return this->m_saveUrl;
}

// OFFSET: 0x005BC520
// FUNCTION: fn_03465
void CAccountLinkedUserDataMgr::CompleteLoad(
  AsyncDiagnostic diagnostic, std::uint32_t accountId, std::string worldName, std::string response
) {
  if (std::get<0>(diagnostic) && this->m_accountId == 0) {
    Json::Value root;
    Json::Reader reader;
    if (reader.parse(response, root, true)) {
      constexpr std::array<std::uint8_t, 5> typeSourceArray = OBFUSCATE_SOURCE("Type", 0xC52FB5FBB94FF917ULL);
      const std::uint8_t (&typeSource)[5] = typeSourceArray._Elems;
      const int type = root[(OBFUSCATE_DECRYPT(0xC52FB5FBB94FF917ULL, typeSource))].asInt();
      if (type == ACCOUNT_DATA_LOAD_WITH_PAYLOAD || type == ACCOUNT_DATA_LOAD_UNKNOWN_2) {
        if (type == ACCOUNT_DATA_LOAD_WITH_PAYLOAD) {
          constexpr std::array<std::uint8_t, 5> whisperSourceArray = OBFUSCATE_SOURCE("data", 0x93E7A3A1F587CDC5ULL);
          const std::uint8_t (&whisperSource)[5] = whisperSourceArray._Elems;
          LoadWhisperBlockList(root[(OBFUSCATE_DECRYPT(0x93E7A3A1F587CDC5ULL, whisperSource))]);
          constexpr std::array<std::uint8_t, 5> emotionSourceArray = OBFUSCATE_SOURCE("data", 0x2FF3C5036D070127ULL);
          const std::uint8_t (&emotionSource)[5] = emotionSourceArray._Elems;
          this->LoadEmotionHotkeys(root[(OBFUSCATE_DECRYPT(0x2FF3C5036D070127ULL, emotionSource))]);
          constexpr std::array<std::uint8_t, 5> hotkeySourceArray = OBFUSCATE_SOURCE("data", 0x17359BF953C367B3ULL);
          const std::uint8_t (&hotkeySource)[5] = hotkeySourceArray._Elems;
          this->LoadUserHotkeysV2(root[(OBFUSCATE_DECRYPT(0x17359BF953C367B3ULL, hotkeySource))]);
        }
        g_whisperBlockMgr->m_tracking = true;
        g_userHotkeyMgr->m_loaded = true;
        this->m_accountId = accountId;
        this->m_worldName = worldName;
        this->m_loaded = true;
        g_session.SaveEmotionHotkeys();
      }
    }
  }
}

// OFFSET: 0x005BCB10
// FUNCTION: fn_03467
void CAccountLinkedUserDataMgr::RefreshUrls() {
  const std::string base = g_session.ResolveAccountServiceBase();
  if (!base.empty()) {
    this->m_saveUrl = base + OBFUSCATE_TEXT("/userconfig/save", 0x59278F63D79F3DA1ULL);
    this->m_loadUrl = base + OBFUSCATE_TEXT("/userconfig/load", 0x812BE72BCD5707B7ULL);
  }
}

// OFFSET: 0x005BD170
// FUNCTION: fn_03470
void CAccountLinkedUserDataMgr::Reset() {
  this->m_accountId = 0;
  this->m_worldName = "unknown";
  this->m_loaded = false;
  g_whisperBlockMgr->Reset();
  g_session.m_savedEmotionHotkeys.clear();
  g_userHotkeyMgr->Reset();
  this->RefreshUrls();
}

// OFFSET: 0x005BD1E0
// FUNCTION: fn_48910
void CAccountLinkedUserDataMgr::ExportEmotionHotkeys(Json::Value& data) {
  Json::Value values;

  for (int index = 0; index < 10; ++index) {
    values.append(ToUtf8(g_session.m_emotionHotkeys[index], g_textCodePage));
  }

  data["EmotionHotkey"] = values;
}

// OFFSET: 0x005BD2C0
// FUNCTION: fn_03471
void CAccountLinkedUserDataMgr::ExportUserHotkey(Json::Value& data) {
  g_userHotkeyMgr->Capture();
  Json::Value version2;
  const std::list<CUserHotkeyMgr::Hotkey> snapshot = g_userHotkeyMgr->m_original;
  auto it = snapshot.begin();
  Json::Value skillBar1;
  Json::Value skillBar2;
  Json::Value interfaceTab;
  Json::Value emotionTab;

  while (it != snapshot.end()) {
    const CUserHotkeyMgr::Hotkey& hotkey = *it;
    Json::Value value;
    value["index"] = hotkey.index;
    value["key1"] = hotkey.key1;
    value["key2"] = hotkey.key2;
    value["desc"] = ToUtf8(hotkey.description, g_textCodePage);

    switch (hotkey.tab) {
    case HOTKEY_TAB_SKILL_BAR_1:
      skillBar1.append(value);
      break;
    case HOTKEY_TAB_SKILL_BAR_2:
      skillBar2.append(value);
      break;
    case HOTKEY_TAB_INTERFACE:
      interfaceTab.append(value);
      break;
    case HOTKEY_TAB_EMOTION:
      emotionTab.append(value);
      break;
    }

    ++it;
  }

  version2["SkillBar_1Tab"] = skillBar1;
  version2["SkillBar_2Tab"] = skillBar2;
  version2["InterfaceTab"] = interfaceTab;
  version2["EmotionTab"] = emotionTab;
  data["UserHotkey_V2"] = version2;
  Json::Value empty;
  data["UserHotkey"] = empty;
}

// OFFSET: 0x005BD650
// FUNCTION: fn_03472
void CAccountLinkedUserDataMgr::CompleteSave() {
  --this->m_pendingLoads;
}

// OFFSET: 0x005BCE50
// FUNCTION: fn_03469
void CAccountLinkedUserDataMgr::Save() {
  g_session.SaveEmotionHotkeys();
  if (!this->m_loaded) {
    return;
  }

  Json::Value root;
  Json::Value data;
  if (g_whisperBlockMgr->m_changes > 0) {
    ExportWhisperBlockList(data);
  }

  if (g_session.HasEmotionHotkeyChanges() == true) {
    this->ExportEmotionHotkeys(data);
  }

  if (g_userHotkeyMgr->HasChanges() == true) {
    this->ExportUserHotkey(data);
  }

  if (data.isNull() == true) {
    return;
  }

  root["data"] = data;
  Json::StyledWriter writer;
  const std::string response = writer.write(root);
  CAsyncWorkMgr* asyncWorkMgr = g_asyncWorkMgr;
  asyncWorkMgr->SaveAccount(
    this->m_accountId, this->m_worldName, this->SaveUrl(), std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16), response
  );
  ++this->m_pendingLoads;
}

// OFFSET: 0x005BCD80
// FUNCTION: fn_03468
void CAccountLinkedUserDataMgr::Load(std::uint32_t accountId, std::string worldName) {
  g_session.LoadEmotionHotkeyDefaults();

  if (this->m_accountId == accountId && this->m_worldName == worldName) {
    return;
  }

  CAsyncWorkMgr* asyncWorkMgr = g_asyncWorkMgr;
  asyncWorkMgr->LoadAccount(accountId, worldName, this->LoadUrl());
}

// OFFSET: 0x005BD660
// FUNCTION: fn_03473
void CAccountLinkedUserDataMgr::LoadUserHotkeyTab(Json::Value& values, int tab) {
  Json::Value entries = values;

  for (auto item = entries.begin(); item != entries.end(); ++item) {
    if ((*item).isObject()) {
      int index = (*item).get("index", "-1").asInt();
      int key1 = (*item).get("key1", "-1").asInt();
      int key2 = (*item).get("key2", "-1").asInt();
      std::string description = FromUtf8((*item).get("desc", "").asString(), g_textCodePage);

      if (index != -1 || description.empty()) {
        g_userHotkeyMgr->ChangeUserHotkey(tab, index, key1, key2, description);
      }
    }
  }
}
