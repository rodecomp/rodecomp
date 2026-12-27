#include "Client/Application/Launcher.h"
#include "Contents/CombatTypes.h"
#include "Contents/Jobs/JobId.h"
#include "Network/Packets/NoticeEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/MousePointer.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Guild/GuildMgr.h"
#include "File/File.h"

#include <cstdio>
#include <cstring>

struct SelectionTraceText {
  char text[8];
};

// INLINED
inline void WriteSelectionTrace(SelectionTraceText trace) {
}

// OFFSET: 0x00AD1C50
// FUNCTION: fn_17815
void TraceSelectionRange(int first, int last) {
  SelectionTraceText trace;
  trace.text[0] = 0;
  WriteSelectionTrace(trace);
}

// OFFSET: 0x00AD1C70
// FUNCTION: fn_17816
void TraceSelection(int selection) {
  SelectionTraceText trace;
  trace.text[0] = 0;
  WriteSelectionTrace(trace);
}

// OFFSET: 0x00CD3400
// FUNCTION: fn_21263
std::uint32_t CGameMode::FindChatRoomActorId(std::uint32_t key) {
  const auto found = this->chatRoomActorIds.find(key);
  if (found != this->chatRoomActorIds.end()) {
    return found->second;
  }

  return 0;
}

// OFFSET: 0x00CD3470
// FUNCTION: fn_21264
std::string CGameMode::ActorName(std::uint32_t id) {
  return this->nameCard.Name(id);
}

// OFFSET: 0x00CD34D0
// FUNCTION: fn_21265
std::uint32_t CGameMode::ActorNameColor(int job, std::uint32_t aid) {
  if (IsMonsterJob(aid)) {
    return 0xFFFF;
  }

  if (MonsterJobColor(aid)) {
    return MonsterJobColor(aid);
  }

  if (g_session.IsAllyActor(aid, job) == 1) {
    return 0xF7B895;
  }

  if ((job > JT_MON_BEGIN && job < JT_MONSTER_LAST) ||
      (job >= JT_EXTENDED_JOB_NAME_START && job < JT_EXTENDED_JOB_NAME_END)) {
    return 0xC3C3FF;
  }

  return 0xFFFFFF;
}

// OFFSET: 0x00CD3560
// FUNCTION: fn_52382
std::size_t CGameMode::SaveNameCards(std::vector<char>& output) {
  return this->nameCard.Save(output);
}

// OFFSET: 0x00CD3570
// FUNCTION: fn_21266
const CActorNameCard& CGameMode::LookupNameCard(std::uint32_t id) {
  return this->nameCard.Lookup(id);
}

// OFFSET: 0x00CD3A30
// FUNCTION: fn_21272
const char* CGameMode::DragItemName() {
  switch (this->drag.source) {
  case DRAG_ITEM_EQUIP:
  case DRAG_ITEM_EQUIP_COSTUME: {
    const ITEM_INFO item = g_session.GetEquippedItemAt(this->drag.slot);
    return item.itemIndex > 0 ? item.itemId.c_str() : nullptr;
  }
  default:
    if (this->drag.name.size() == 0) {
      return nullptr;
    }

    return this->drag.name.c_str();
  }
}

// OFFSET: 0x00CD3B10
// FUNCTION: fn_21273
bool CGameMode::AppendGuildEmblem(std::vector<char>& output, std::vector<std::string>& names, int guildId, int) {
  if (guildId <= 0) {
    return false;
  }

  char path[260];
  std::memset(path, 0, sizeof(path));
  std::string name = g_guildMgr->GetEmblemFilename(guildId);

  for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); ++it) {
    if (std::strcmp(name.c_str(), it->c_str()) == 0) {
      return false;
    }
  }

  std::sprintf(path, "%s\\_tmpEmblem\\%s", g_applicationDirectory, name.c_str());
  CFile file;
  if (!file.Open(path, 0, true, false)) {
    file.Close();
    return false;
  }

  std::vector<char>& emblem = output;
  emblem.resize(file.GetSize() + 4 + name.size(), 0);
  const std::uint32_t length = name.size();
  std::memcpy(emblem.data(), &length, 4);
  std::memcpy(emblem.data() + 4, name.c_str(), length);
  file.Read(emblem.data() + name.size() + 4, file.GetSize());
  file.Close();
  names.push_back(name);
  return true;
}

// OFFSET: 0x00CCFCF0
// FUNCTION: fn_21247
void CGameMode::CompleteGuildMemberStatusLookup(std::uint32_t id, const std::string& text) {
  auto it = this->guildMemberStatusCache.find(id);
  if (it != this->guildMemberStatusCache.end()) {
    this->SendMsg(MM_GUILD_MEMBER_STATUS_CHANGE, reinterpret_cast<int>(text.c_str()), it->second, 0, 0);
    this->guildMemberStatusCache.erase(it);
  }
}

// OFFSET: 0x00CD5CD0
// FUNCTION: fn_21287
void CGameMode::SendMousePointerState(int value) {
  if (this->mousePointer) {
    this->mousePointer->SendMsg(nullptr, AM_HIDEMOUSE, value, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00D07720
// FUNCTION: fn_21582
int CGameMode::IsExcludedSkillEffectId(std::uint32_t id) {
  return id == 0x28 || id == 0x2A;
}

// OFFSET: 0x00CED2E0
// FUNCTION: fn_21365
void CGameMode::SendMousePointerPosition(float x, float y, int value) {
  float position[2];
  position[0] = x;
  position[1] = y;
  const std::intptr_t address = reinterpret_cast<std::intptr_t>(position);
  this->mousePointer->SendMsg(nullptr, AM_SETPOSMOUSE, address, value, 0, 0, 0, 0);
}
