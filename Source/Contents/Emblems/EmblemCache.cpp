#include "UI/Window/WindowId.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Emblems/GuildEmblemReqBundle.h"
#include "Contents/Guild/GuildMgr.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"

// OFFSET: 0x0065E6F0
// FUNCTION: fn_05176
bool CGuildMgr::IsInvalidEmblem(std::string path) const {
  std::string name = path;
  const auto separator = path.rfind('\\');
  if (separator != std::string::npos) {
    name = path.substr(separator + 1, path.size());
  }

  if (this->m_invalidEmblems.end() != this->m_invalidEmblems.find(name)) {
    return true;
  }
  return false;
}

// OFFSET: 0x0065DFB0
// FUNCTION: fn_05171
void CGuildMgr::MarkInvalidEmblem(std::string path) {
  std::string name = path;
  const auto separator = path.rfind('\\');
  if (separator != std::string::npos) {
    name = path.substr(separator + 1, path.size());
  }

  if (this->m_invalidEmblems.end() == this->m_invalidEmblems.find(name)) {
    this->m_invalidEmblems.insert(name);
  }
}

// OFFSET: 0x00D588E0
// FUNCTION: fn_21954
void __stdcall CGuildMgr::ReceiveEmblem(std::uint16_t state, std::uint32_t guild, std::uint32_t revision, const unsigned char* bytes, int size) {
  CGuildMgr* manager = g_guildMgr;
  switch (static_cast<std::int16_t>(state)) {
  case EMBLEM_RECEIVE_BEGIN:
    manager->m_receivedEmblem.guildId = guild;
    manager->m_receivedEmblem.version = revision;
    manager->m_receivedEmblem.data.clear();
    break;
  case EMBLEM_RECEIVE_DATA:
    if (guild == manager->m_receivedEmblem.guildId && revision == manager->m_receivedEmblem.version) {
      manager->m_receivedEmblem.data.insert(manager->m_receivedEmblem.data.end(), reinterpret_cast<const char*>(bytes), reinterpret_cast<const char*>(bytes) + size);
    }
    break;
  case EMBLEM_RECEIVE_END:
    if (guild == manager->m_receivedEmblem.guildId && revision == manager->m_receivedEmblem.version) {
      StoreEmblem(manager->m_receivedEmblem.data.data(), static_cast<std::uint32_t>(manager->m_receivedEmblem.data.size()), guild, revision);
      RefreshEmblem(guild);
    }
    break;
  }
}

// OFFSET: 0x0065EE40
// FUNCTION: fn_05179
void CGuildMgr::UpdateEmblemRequests() {
  this->m_reqBundle->Update();
}

// OFFSET: 0x0065EE50
// FUNCTION: fn_05180
void CGuildMgr::RefreshEmblem(std::uint32_t guild) {
  if (g_modeMgr.GetGameMode()) {
    g_modeMgr.GetGameMode()->RefreshNotificationWindows(guild);
  }

  UIWindow* window = g_windowMgr.LookupWindow(WID_GUILDINFOMANAGEWND);

  if (window) {
    window->Invalidate();
  }
}
