#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "File/File.h"
#include "File/ShortcutFilename.h"
#include "Network/TextEncoding.h"
#include "Script/LuaInstance.h"
#include "Resource/MSGSTRINGID.h"
#include <direct.h>
#include <format>
#include <json/value.h>
#include <io.h>

template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;

// OFFSET: 0x005BC230
// FUNCTION: fn_03463
void CAccountLinkedUserDataMgr::LoadEmotionHotkeys(Json::Value& data) {
  Json::Value values = data["EmotionHotkey"];
  g_session.m_savedEmotionHotkeys.clear();
  g_session.m_savedEmotionHotkeys.resize(10);

  for (Json::UInt i = 0; i < values.size(); ++i) {
    g_session.m_emotionHotkeys[i] = static_cast<const std::string&>(FromUtf8(values[i].asString(), g_textCodePage));
    g_session.m_savedEmotionHotkeys[i] = static_cast<const std::string&>(FromUtf8(values[i].asString(), g_textCodePage));
  }
}

// OFFSET: 0x00E24D10
// FUNCTION: fn_23900
bool CSession::HasEmotionHotkeyChanges() const {
  auto saved = this->m_savedEmotionHotkeys.begin();
  if (saved == this->m_savedEmotionHotkeys.end()) {
    return true;
  }

  for (int i = 0; i < 10; ++i) {
    if (saved[i] != this->m_emotionHotkeys[i]) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00E48460
// FUNCTION: fn_24220
void CSession::SaveEmotionHotkeys() const {
  if (this->m_emotionHotkeys.empty()) {
    return;
  }

  std::string output;
  output += "tbl = \r\n";
  output += "{\r\n";
  for (const std::string& entry : this->m_emotionHotkeys) {
    output += std::format("\t[=[{}]=],\r\n", entry);
  }
  output += "}\r\n";

  if (output.empty()) {
    return;
  }

  const std::string directory = "savedata\\shortcutlist";
  if (_access_s(directory.c_str(), 0) != 0) {
    _mkdir(directory.c_str());
  }

  CFile file;
  if (file.Open(std::format("{}\\{}.lua", directory, this->ShortcutFilename(this->m_aid)).c_str(), 0x1001, false, true)) {
    file.Write(output.data(), static_cast<std::uint32_t>(output.size()));
    file.Close();
  }
}

// OFFSET: 0x00E3D4D0
// FUNCTION: fn_24191
bool CSession::LoadEmotionHotkeyDefaults() {
  this->m_emotionHotkeys.clear();
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_SURPRISE));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_QUESTION));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_DELIGHT));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_THROB));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_SWEAT));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_AHA));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_FRET));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_ANGER));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_MONEY));
  this->m_emotionHotkeys.emplace_back(LookupMessage(MSI_EMOTION_THINK));

  CLuaInstance script;
  if (!script.LoadFile(std::format("savedata\\shortcutlist\\{}.lua", this->ShortcutFilename(this->m_aid)), false)) {
    return false;
  }
  return script.ReadStrings(this->m_emotionHotkeys, "tbl") == 0 && this->m_emotionHotkeys.size() == 10;
}
