#include "Client/Application/Launcher.h"
#include "Client/Mode/CGameMode.h"
#include "UI/Window/UIWindow.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Emblems/GuildEmblemReqBundle.h"
#include "Contents/Guild/GuildMgr.h"
#include "File/FileEnumeration.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Text/FormatString.h"

#include <cstdio>
#include <direct.h>
#include <io.h>
#include <list>
#include <sstream>
#include <sys/stat.h>
#include <zlib.h>
#include "UI/Window/WindowManagerWindows.h"

// OFFSET: 0x0065E450
// FUNCTION: fn_05174
std::string CGuildMgr::GetEmblemFilename(std::uint32_t guildId) {
  const auto found = this->m_guilds.find(static_cast<std::uint32_t>(guildId));
  if (this->m_guilds.end() == found || found->second.m_emblemVersion <= 0) {
    return "";
  }

  std::string filename = this->EmblemFilename(guildId, found->second.m_emblemVersion);
  if (!ResourceMgr::Instance().Load(filename) && g_replayAnimationScaling == 0) {
    this->RequestEmblem(guildId);
  }

  return filename;
}

// OFFSET: 0x0065E640
// FUNCTION: fn_05175
int CGuildMgr::GetEmblemVersion(std::uint32_t guildId) const {
  const auto it = this->m_guilds.find(guildId);
  if (this->m_guilds.end() == it) {
    return 0;
  }
  return it->second.m_emblemVersion;
}

// OFFSET: 0x0065E690
// FUNCTION: fn_50995
void CGuildMgr::RequestEmblem(std::uint32_t guildId) {
  this->m_reqBundle->Add(guildId, this->GetEmblemVersion(guildId));
}

// OFFSET: 0x0065E890
// FUNCTION: fn_05177
void CGuildMgr::StoreEmblem(const void* bytes, std::uint32_t size, std::uint32_t guild, std::uint32_t revision) {
  const std::string directory = FormatOwnedString("%s\\_tmpEmblem\\", g_applicationDirectory);
  const std::string filename = g_guildMgr->EmblemFilename(guild, revision);
  uLongf compressedSize = compressBound(size);
  Bytef* compressed = new Bytef[compressedSize];

  if (compress(compressed, &compressedSize, static_cast<const Bytef*>(bytes), size) == Z_OK) {
    if (_access(directory.c_str(), 0) != 0 && _mkdir(directory.c_str()) == -1) {
      return;
    }

    {
      std::stringstream stream;
      stream << g_session.m_worldName << "_" << guild << "_*.ebm";
      std::string path = stream.str();
      std::list<std::string> names;
      EnumerateFileNames(names, directory.c_str(), path.c_str());

      for (auto nameIt = names.begin(); nameIt != names.end(); ++nameIt) {
        const std::string& name = *nameIt;
        path = directory + name;
        _chmod(path.c_str(), _S_IWRITE);
        _unlink(path.c_str());
      }
    }

    const std::string path = directory + filename;
    FILE* file = std::fopen(path.c_str(), "wb");

    if (file) {
      std::fwrite(compressed, compressedSize, 1, file);
      std::fclose(file);
    }
  } else {
    CGuildMgr* manager = g_guildMgr;
    manager->MarkInvalidEmblem(filename);
  }

  delete compressed;
}

// OFFSET: 0x0065ED00
// FUNCTION: fn_05178
std::string CGuildMgr::EmblemFilename(std::uint32_t guild, std::uint32_t revision) const {
  std::stringstream name;
  name << g_session.m_worldName << "_" << guild << "_" << (revision + 0x7FFFFFFFu) << ".ebm";
  return name.str();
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

// OFFSET: 0x0065EEA0
// FUNCTION: fn_05181
void CGuildMgr::SetEmblemVersion(std::uint32_t guildId, int version) {
  this->m_guilds[guildId].m_emblemVersion = version;
}
