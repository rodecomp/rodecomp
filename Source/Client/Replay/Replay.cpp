#include "File/CommonObject.h"
#include "Client/Replay/Replay.h"
#include "Client/Replay/ReplayEvent.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Skills/SkillInfo.h"
#include "Client/Session/Session.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <string>
#include <windows.h>
#include <timeapi.h>
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "UI/EntryQueue/UIEntryQueueWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/ClientState.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Messenger/MessengerMember.h"

// GLOBAL: gl_24549
int g_replayAnimationScaling = 0;

#pragma pack(push, 1)
struct ReplayRecordHeader {
  /* 0000 */ std::uint32_t frame;
  /* 0004 */ std::uint32_t tick;
  /* 0008 */ std::uint16_t bytes;
  // INLINED
  ReplayRecordHeader() : frame(0), tick(0), bytes(0) {}
  ~ReplayRecordHeader();
};

#pragma pack(pop)

static_assert(sizeof(ReplayTaggedRecordHeader) == 6);
static_assert(sizeof(ReplayRecordHeader) == 10);
// OFFSET: 0x00B84570
// FUNCTION: fn_19317
float Replay::DelayScale() const {
  if (0.25f == this->speed) {
    return 4.0f;
  }
  if (0.5f == this->speed) {
    return 2.0f;
  }
  if (1.0f == this->speed) {
    return 1.0f;
  }
  if (2.0f == this->speed) {
    return 0.5f;
  }
  if (4.0f == this->speed) {
    return 0.25f;
  }
  if (8.0f == this->speed) {
    return 0.125f;
  }
  if (16.0f == this->speed) {
    return 0.0625f;
  }
  return 1.0f;
}

// OFFSET: 0x00B83920
// FUNCTION: fn_19301
ReplayCachedPacket::ReplayCachedPacket(const ReplayCachedPacket& other)
    : enabled(other.enabled), bytes(other.bytes) {
}

// OFFSET: 0x00B839D0
// FUNCTION: fn_19302
ReplaySection::ReplaySection() : id(0), bytes(0), fileOffset(0) {
}

// OFFSET: 0x00B83D00
// FUNCTION: fn_19305
inline ReplayRecordHeader::~ReplayRecordHeader() {
  this->frame = 0;
  this->tick = 0;
  this->bytes = 0;
}

// OFFSET: 0x00B83D20
// FUNCTION: fn_19306
ReplaySection::~ReplaySection() {
  this->id = 0;
  this->bytes = 0;
  this->fileOffset = 0;
}

// OFFSET: 0x00B83540
// FUNCTION: fn_19300
Replay::Replay() {
  this->state = REPLAY_STATE_IDLE;
  this->baseFrame = 0;
  this->started = 0;
  this->frame = 0;
  this->elapsed = 0;
  this->speed = 1.0f;
  std::memset(&this->header, 0, sizeof(this->header));
  std::memset(&this->header.options, 1, sizeof(this->header.options));
  const ReplayOptions savedOptions = this->header.options;
  std::memset(&this->header, 0, sizeof(this->header));
  this->header.options = savedOptions;
  this->header.signature = 0x52414705;
  this->header.closingSignature = 0x52414705;
  this->records = 0;
  this->fileMode = REPLAY_FILE_NONE;
  this->file = nullptr;
  this->fileOffset = 0;
  this->previousTick = timeGetTime();
  this->cipherState.playbackState = 0;
  this->cipherState.recordingState = 0;
  this->cachedPackets.resize(3143, ReplayCachedPacket{});
  this->cachedPackets[2459].enabled = true;
  this->cachedPackets[470].enabled = true;
}

// OFFSET: 0x00B856D0
// FUNCTION: fn_46477
bool Replay::WriteSection(int id, std::uint32_t size, unsigned char* data, int event) {
  if (id <= 0 || id >= 26 || size == 0 || data == nullptr) {
    return false;
  }

  if (event == 14) {
    this->sections[id].id = static_cast<std::uint16_t>(id);
    this->sections[id].bytes = size;
    this->sections[id].fileOffset = this->fileOffset;
    this->fileOffset += size;
  }

  const std::uint32_t sectionBytes = this->sections[id].bytes;
  if (sectionBytes != 0) {
    this->cipherState.cipherBase = this->header.key0 >> 5;
    const int count = sectionBytes / 4;
    this->cipherState.cipherIndex = 0;
    this->cipherState.cipherKey = this->header.key1 >> 3;

    for (int index = 0; index < count; ++index) {
      ++this->cipherState.cipherIndex;
      std::uint32_t word;
      std::memcpy(&word, data + index * sizeof(word), sizeof(word));
      word ^= (this->cipherState.cipherBase + this->cipherState.cipherIndex) * this->cipherState.cipherKey;
      std::memcpy(data + index * sizeof(word), &word, sizeof(word));
    }
  }

  std::fseek(this->file, static_cast<long>(this->sections[id].fileOffset), SEEK_SET);
  if (std::fwrite(data, this->sections[id].bytes, 1, this->file) == 0) {
    return false;
  }
  return true;
}

// OFFSET: 0x00B855B0
// FUNCTION: fn_19326
bool Replay::WriteSection(int id, const std::vector<unsigned char>& bytes, int event) {
  const auto end = bytes.end();
  if (bytes.begin() == end) {
    return false;
  }

  const std::uint32_t size = static_cast<std::uint32_t>(end - bytes.begin());
  unsigned char* data = const_cast<unsigned char*>(bytes.data());
  return this->WriteSection(id, size, data, event);
}


// OFFSET: 0x00B85A20
// FUNCTION: fn_19328
std::vector<unsigned char> Replay::BuildMetadata() {
  std::vector<unsigned char> metadata;
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_BEGIN, nullptr, 0));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_SERVICE, &this->header.service, sizeof(this->header.service)));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_SERVICE_TYPE, &this->header.serviceType, sizeof(this->header.serviceType)));
  AppendBytes(
    metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_SESSION_SYNC_VALUE, &this->header.sessionSyncValue, sizeof(this->header.sessionSyncValue))
  );
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_CHARACTER_NAME, this->header.characterName, sizeof(this->header.characterName)));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_MAP_NAME, this->header.mapName, sizeof(this->header.mapName)));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_ACCOUNT_ID, &this->header.accountId, sizeof(this->header.accountId)));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_CELL_X, &this->header.cellX, sizeof(this->header.cellX)));
  AppendBytes(metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_CELL_Y, &this->header.cellY, sizeof(this->header.cellY)));
  AppendBytes(metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_PLAYER_DIRECTION, &this->header.playerDirection, sizeof(this->header.playerDirection)));
  AppendBytes(metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_DURATION, &this->header.duration, sizeof(this->header.duration)));
  AppendBytes(metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_RECORDS, &this->header.records, sizeof(this->header.records)));
  AppendBytes(metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_FILE_OFFSET, &this->header.fileOffset, sizeof(this->header.fileOffset)));
  AppendBytes(metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_OPTIONS, &this->header.options, sizeof(this->header.options)));
  AppendBytes(
    metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_CLOSING_SIGNATURE, &this->header.closingSignature, sizeof(this->header.closingSignature))
  );
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_END, nullptr, 0));
  return metadata;
}

// OFFSET: 0x00B875E0
// FUNCTION: fn_19354
Replay& Replay::Instance() {
  // GLOBAL: gl_24631
  static Replay g_replay;
  return g_replay;
}

// OFFSET: 0x00B83D50
// FUNCTION: fn_19307
bool Replay::MatchesService(int mode) const {
  const int type = this->header.serviceType;
  if (mode == ServerLocal) {
    if (type == ServerPrimary || type == ServerStage || type == ServerSakray || type == ServerLocal) {
      return true;
    }
  } else if (g_serviceMode == type) {
    return true;
  }

  return false;
}

// OFFSET: 0x00B83D90
// FUNCTION: fn_19308
int Replay::AdvanceFrame() {
  if (!g_replayAnimationScaling) {
    ++this->frame;
  } else {
    const std::uint32_t now = timeGetTime();
    if (this->state != REPLAY_STATE_PLAYBACK_PAUSED) {
      ++this->frame;
      this->elapsed += static_cast<std::uint32_t>(static_cast<float>(now - this->previousTick) * this->speed);
      if (static_cast<int>(this->elapsed) >= static_cast<int>(this->header.duration)) {
        this->previousTick = now;
        this->elapsed = this->header.duration;
        this->state = REPLAY_STATE_PLAYBACK_PAUSED;
        return 0;
      }
    }

    this->previousTick = now;
  }
  return 1;
}

// OFFSET: 0x00B83E10
// FUNCTION: fn_19309
void Replay::ResetPlayback() {
  if (this->state != REPLAY_STATE_RECORDING_MAP_CHANGE && this->state != REPLAY_STATE_PLAYING_MAP_CHANGE) {
    this->records = 0;
    this->frame = 0;
    this->elapsed = 0;
  }
}


// INLINED
static bool Decipher(Replay& replay, std::uint32_t bytes, void* data) {
  if (!data || !bytes) {
    return false;
  }

  auto* words = static_cast<std::uint32_t*>(data);
  const std::uint32_t key = replay.header.key1 >> 3;
  const int count = bytes / 4;
  const std::uint32_t base = replay.header.key0 >> 5;
  replay.cipherState.cipherKey = key;
  replay.cipherState.cipherIndex = 0;
  replay.cipherState.cipherBase = base;

  for (int index = 0; index < count; ++index) {
    ++replay.cipherState.cipherIndex;
    words[index] ^= (replay.cipherState.cipherBase + replay.cipherState.cipherIndex) * replay.cipherState.cipherKey;
  }

  return true;
}

// OFFSET: 0x00B83F20
// FUNCTION: fn_19312
void Replay::CloseFile() {
  if (this->file) {
    if (this->fileMode == REPLAY_FILE_WRITE) {
      this->WriteHeader(13);
    }

    std::fclose(this->file);
    this->file = nullptr;
  }
}

// OFFSET: 0x00B83F60
// FUNCTION: fn_51369
__forceinline bool Replay::ReadHeader() {
  if (!this->file) {
    return false;
  }

  std::fseek(this->file, 100, SEEK_SET);
  std::memset(&this->header, 0, 0xC);
  std::fread(&this->header, 0xC, 1, this->file);
  if (this->header.signature != 0x52414705u && this->header.signature != 0x51404605u) {
    return false;
  }

  ReplaySection section;
  bool reading = true;
  for (int index = 0; reading && index <= 0x1A; ++index) {
    std::fread(&section, sizeof(section), 1, this->file);
    if (section.id < 0 || section.id > 0x1A) {
      reading = false;
    } else {
      this->sections[section.id].id = section.id;
      this->sections[section.id].bytes = section.bytes;
      this->sections[section.id].fileOffset = section.fileOffset;
      section.id = 0;
      section.bytes = 0;
      section.fileOffset = 0;
    }
  }

  if (this->ParseMetadata(this->ReadSection(2)) == 0xFFFFFFFFu) {
    std::memset(&this->header, 0, sizeof(this->header));
    return false;
  }

  return true;
}

// OFFSET: 0x00B84340
// FUNCTION: fn_19314
std::uint32_t Replay::Duration() const {
  const unsigned seconds = static_cast<int>(this->header.duration) / 1000;
  const unsigned minutes = seconds / 60;
  const unsigned hours = minutes / 60;
  return MAKELONG(hours, MAKEWORD(minutes % 60, seconds % 60));
}

// OFFSET: 0x00B843A0
// FUNCTION: fn_19315
int Replay::FindSection(int id) const {
  if (id < 1 || id > 25) {
    return -1;
  }

  if (id == this->sections[id].id) {
    return id;
  }

  for (int index = 0; index < 26; ++index) {
    if (this->sections[index].id == id) {
      return index;
    }
  }

  return -1;
}

// OFFSET: 0x00B84400
// FUNCTION: fn_49168
std::uint32_t Replay::LastRecordTick() {
  std::uint32_t offset = this->fileOffset;
  ReplayRecordHeader record;
  const int count = static_cast<int>(this->header.records) - 1;
  for (int index = 0; index < count; ++index) {
    std::fseek(this->file, static_cast<long>(offset), SEEK_SET);
    std::fread(&record, sizeof(record), 1, this->file);
    offset += record.bytes + sizeof(record);
  }
  return record.tick;
}

// OFFSET: 0x00B84AC0
// FUNCTION: fn_49170
std::size_t Replay::CopySection(int id, void* buffer) {
  if (!buffer) {
    return 0;
  }

  const std::vector<unsigned char> data = this->ReadSection(id);
  std::size_t bytes;
  if (data.empty()) {
    bytes = 0;
  } else {
    bytes = data.size();
    std::memcpy(buffer, data.data(), bytes);
  }
  return bytes;
}

// OFFSET: 0x00B84620
// FUNCTION: fn_19318
int Replay::SpeedLevel() const {
  if (0.25f == this->speed) {
    return 1;
  }
  if (0.5f == this->speed) {
    return 2;
  }
  if (1.0f == this->speed) {
    return 3;
  }
  if (2.0f == this->speed) {
    return 4;
  }
  if (4.0f == this->speed) {
    return 5;
  }
  if (8.0f == this->speed) {
    return 6;
  }
  if (16.0f == this->speed) {
    return 7;
  }
  return 0;
}

// OFFSET: 0x00B846D0
// FUNCTION: fn_19319
void Replay::ResetFile() {
  const ReplayOptions savedOptions = this->header.options;
  std::memset(&this->header.key0, 0, offsetof(ReplayHeader, options) - offsetof(ReplayHeader, key0));
  this->header.signature = 0x52414705;
  this->header.closingSignature = 0x52414705;
  this->records = 0;
  this->header.options = savedOptions;
  this->fileMode = REPLAY_FILE_NONE;
  this->file = nullptr;
  this->fileOffset = 0;
}

// OFFSET: 0x00B847D0
// FUNCTION: fn_51150
unsigned char Replay::AllowsPacket(std::uint16_t id) const {
  if (ID_CC_REPLAYPACKET == id) {
    return 1;
  }

  if (g_packetLengths.IsRecorded(id)) {
    switch (id) {
    case ID_ZC_NOTIFY_CHAT:
    case ID_ZC_NOTIFY_PLAYERCHAT:
    case ID_ZC_WHISPER:
    case ID_ZC_NOTIFY_CHAT_PARTY:
    case ID_ZC_GUILD_CHAT:
    case ID_ZC_BATTLEFIELD_CHAT:
    case ID_ZC_ALLY_CHAT:
      return this->header.options.Get(ReplayRecordOption::Chatting);
    default:
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00B84930
// FUNCTION: fn_19320
std::vector<unsigned char> Replay::ReadSection(int id) {
  std::vector<unsigned char> data;

  if (id < 1 || id > 25) {
    return data;
  }

  const int index = this->FindSection(id);
  if (index != -1) {
    if (this->sections[index].fileOffset == 0 || this->sections[index].bytes == 0) {
      return data;
    }
    const int bytes = static_cast<int>(this->sections[index].bytes);
    data.resize(bytes, 0);
    std::fseek(this->file, static_cast<long>(this->sections[index].fileOffset), SEEK_SET);
    std::fread(data.data(), this->sections[index].bytes, 1, this->file);
    this->Cipher(this->sections[index].bytes, data.data());
  }

  return data;
}

// OFFSET: 0x00B84E40
// FUNCTION: fn_19322
std::uint32_t Replay::ParseMetadata(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader tag;
  std::uint32_t offset = 0;
  tag.Clear();
  tag = *reinterpret_cast<const ReplayTaggedRecordHeader*>(&data[offset]);
  offset += sizeof(tag);
  if (REPLAY_CHUNK_METADATA_BEGIN != tag.id) {
    offset = 0xFFFFFFFF;
  } else {
    while (data.size() > offset) {
      tag.Clear();
      tag = *reinterpret_cast<const ReplayTaggedRecordHeader*>(&data[offset]);
      offset += 6;

      switch (tag.id) {
      case REPLAY_CHUNK_METADATA_END:
        return offset;
      case REPLAY_CHUNK_METADATA_SERVICE:
        std::memcpy(&this->header.service, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_SERVICE_TYPE:
        std::memcpy(&this->header.serviceType, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_SESSION_SYNC_VALUE:
        std::memcpy(&this->header.sessionSyncValue, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_ACCOUNT_ID:
        std::memcpy(&this->header.accountId, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_CHARACTER_NAME:
        std::memcpy(this->header.characterName, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_MAP_NAME:
        std::memcpy(this->header.mapName, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_CELL_X:
        std::memcpy(&this->header.cellX, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_CELL_Y:
        std::memcpy(&this->header.cellY, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_PLAYER_DIRECTION:
        std::memcpy(&this->header.playerDirection, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_DURATION:
        std::memcpy(&this->header.duration, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_RECORDS:
        std::memcpy(&this->header.records, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_FILE_OFFSET:
        std::memcpy(&this->header.fileOffset, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_OPTIONS:
        std::memcpy(&this->header.options, &data[offset], tag.bytes);
        offset += tag.bytes;
        break;
      case REPLAY_CHUNK_METADATA_CLOSING_SIGNATURE:
        std::memcpy(&this->header.closingSignature, &data[offset], tag.bytes);
        offset += tag.bytes;

        if (this->header.signature != this->header.closingSignature) {
          this->header.duration = this->LastRecordTick();
        }
        break;
      default:
        offset += tag.bytes;
        break;
      }
    }
  }

  return offset;
}

// OFFSET: 0x00B85350
// FUNCTION: fn_19323
bool Replay::ReadRecord(unsigned char* buffer, std::uint16_t& id, bool force) {
  if (!force && this->state != REPLAY_STATE_PLAYING) {
    return false;
  }

  bool result = false;
  ReplayRecordHeader record;
  std::fseek(this->file, static_cast<long>(this->fileOffset), SEEK_SET);
                std::fread(&record, sizeof(record), 1, this->file);
  if (this->header.records > this->records && this->elapsed >= record.tick) {
    std::fread(buffer, record.bytes, 1, this->file);
    Decipher(*this, record.bytes, buffer);
    std::memcpy(&id, buffer, sizeof(id));
    this->fileOffset += record.bytes + sizeof(record);
    result = true;
    ++this->records;
  }

  return result;
}

// OFFSET: 0x00B854C0
// FUNCTION: fn_19324
bool Replay::AllowsEvent(int event) const {
  if (!g_replayAnimationScaling || event == 271 || event == 510 || event == 201 || event == 286 || event == 580) {
    return false;
  }

  if (event == 195) {
    return this->header.options.Get(ReplayRecordOption::Equip) == 0;
  }
  if (event == 194) {
    return this->header.options.Get(ReplayRecordOption::Item) == 0;
  }
  if (event == 196) {
    return this->header.options.Get(ReplayRecordOption::Skill) == 0;
  }
  if (event == 199) {
    return this->header.options.Get(ReplayRecordOption::Party) == 0;
  }
  if (event == 192) {
    return this->header.options.Get(ReplayRecordOption::Status) == 0;
  }

  return true;
}

// OFFSET: 0x00B85580
// FUNCTION: fn_19325
void Replay::Rewind() {
  this->records = 0;
  this->fileOffset = this->sections[this->FindSection(1)].fileOffset;
}

// OFFSET: 0x00B83C30
// FUNCTION: fn_52711
ReplayFileList::~ReplayFileList() {
  this->replay = nullptr;
  this->Clear();
  this->serverCount = 0;
  SecureZeroMemory(this->buffer, sizeof(this->buffer));
}

// OFFSET: 0x00B83EC0
// FUNCTION: fn_19311
void ReplayFileList::Clear() {
  this->selected = -1;
  this->files.erase(this->files.begin(), this->files.end());
}

// INLINED
static BOOL HasReplayExtension(const char* name) {
  const std::size_t length = std::strlen(name);
  BOOL valid = FALSE;
  if (name[length - 1] == 'f' && name[length - 2] == 'r' && name[length - 3] == 'r') {
    valid = name[length - 4] == '.';
  }
  return valid;
}

// OFFSET: 0x00B84780
// FUNCTION: fn_49166
BOOL ReplayFileList::IsReplayFile(const char* name) {
  return name && HasReplayExtension(name);
}

// OFFSET: 0x00B84B60
// FUNCTION: fn_19321
bool ReplayFileList::Refresh() {
  this->Clear();
  BOOL more = TRUE;
  char directory[260] = {};
  GetCurrentDirectoryA(sizeof(directory), directory);
  std::string pattern(directory);
  pattern.append("\\Replay\\*.rrf", 13);
  WIN32_FIND_DATAA found;
  HANDLE search = FindFirstFileA(pattern.c_str(), &found);
  while (search != INVALID_HANDLE_VALUE && more) {
    if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
      if (HasReplayExtension(found.cFileName)) {
        ReplayFileEntry entry = {};
        const std::size_t length = std::strlen(found.cFileName);
        std::memcpy(entry.name, found.cFileName, length);
        entry.name[length] = '\0';
        entry.index = 0;

        if (length == 23) {
          char number[6] = {};
          std::memcpy(number, entry.name + 15, 4);
          entry.index = std::atoi(number);
        }

        this->files.push_back(entry);
      }
    }

    more = FindNextFileA(search, &found);
  }

  FindClose(search);
  return true;
}

// OFFSET: 0x00B84300
// FUNCTION: fn_19313
const char* ReplayFileList::FileName(int index) const {
  if (this->files.size() <= static_cast<unsigned>(index)) {
    return nullptr;
  }

  return this->files[index].name;
}

// OFFSET: 0x00B86AF0
// FUNCTION: fn_19336
char* ReplayFileList::SetPath(const char* value) {
  if (!value || !this->pathEnabled) {
    return nullptr;
  }

  std::memset(this->path, 0, sizeof(this->path));
  std::memcpy(this->path, value, std::strlen(value));
  return this->path;
}

// OFFSET: 0x00B870D0
// FUNCTION: fn_19338
bool ReplayFileList::Select(int index) {
  if (index < 0) {
    return false;
  }

  const int count = static_cast<int>(this->files.size());
  if (count <= index) {
    index = count - 1;
  }

  this->selected = index;
  return true;
}

// STRING: st_10400
static const char g_replayExtensionFormat[] = "%s.rrf";

// STRING: st_10401
static const char g_replayPathFormat[] = "Replay\\%s.rrf";

// STRING: st_10402
static const char g_replayNewFileFormat[] = "Replay\\RagnarokReplay_%04d.rrf";

// OFFSET: 0x00B87360
// FUNCTION: fn_19344
bool Replay::SetOptions(const void* data, int bytes) {
  std::memset(&this->header.options, 0, bytes);
  std::memcpy(&this->header.options, data, bytes);
  return true;
}

// OFFSET: 0x00B840D0
// FUNCTION: fn_49163
__forceinline bool Replay::OpenFile(const char* path, int mode, int, int) {
  if (!path) {
    return false;
  }

  this->fileMode = mode;

  if (this->fileMode == REPLAY_FILE_WRITE) {
    this->file = std::fopen(path, "wb");
    if (!this->file) {
      return false;
    }

    this->fileOffset = 0x174;
    return true;
  }

  if (this->fileMode != REPLAY_FILE_READ) {
    return false;
  }

  this->file = std::fopen(path, "rb");
  if (!this->file) {
    return false;
  }

  if (this->ReadHeader()) {
    return true;
  }

  if (this->file) {
    std::fclose(this->file);
    this->file = nullptr;
  }

  std::memset(&this->header, 0, sizeof(this->header));
  std::memset(this->sections, 0, sizeof(this->sections));
  return false;
}

// OFFSET: 0x00B84850
// FUNCTION: fn_52117
bool Replay::IsLive() const {
  return this->state == REPLAY_STATE_RECORDING || this->state == REPLAY_STATE_IDLE || this->state == REPLAY_STATE_RECORDING_MAP_CHANGE;
}

// OFFSET: 0x00B84870
// FUNCTION: fn_49165
bool ReplayFileList::PathExists() {
  auto file = this->files.begin();
  const auto end = this->files.end();
  char existing[0x104];
  std::memset(existing, 0, sizeof(existing));
  std::sprintf(existing, g_replayExtensionFormat, this->path);
  for (; file != end; ++file) {
    if (std::strcmp(existing, file->name) == 0) {
      return true;
    }
  }
  return false;
}

// INLINED
static int MakeRecordPath(ReplayFileList* list, char (&name)[0x104]) {
  list->Refresh();
  if (list->pathEnabled) {
    if (list->rejectExistingName && [&]() -> bool {
  auto file = list->files.begin();
  const auto end = list->files.end();
  char existing[0x104];
  std::memset(existing, 0, sizeof(existing));
  std::sprintf(existing, g_replayExtensionFormat, list->path);
  for (; file != end; ++file) {
    if (std::strcmp(existing, file->name) == 0) {
      return true;
    }
  }
  return false;
    }()) {
      std::memset(list->path, 0, sizeof(list->path));
      return -2;
    }

    std::memset(name, 0, sizeof(name));
    std::sprintf(name, g_replayPathFormat, list->path);
    std::memcpy(list->path, name, sizeof(list->path));
  } else {
    int index = 1;

    for (auto it = list->files.begin(); it != list->files.end(); ++it) {
      if (it->index == index) {
        ++index;
      }
    }

    std::memset(list->path, 0, sizeof(list->path));
    std::sprintf(list->path, g_replayNewFileFormat, index);
  }

  return 1;
}

// OFFSET: 0x00B851E0
// FUNCTION: fn_49164
int ReplayFileList::BuildRecordPath() {
  char name[0x104];
  return [&, this]() -> int {
  this->Refresh();
  if (this->pathEnabled) {
    if (this->rejectExistingName && [&, this]() -> bool {
  auto file = this->files.begin();
  const auto end = this->files.end();
  char existing[0x104];
  std::memset(existing, 0, sizeof(existing));
  std::sprintf(existing, g_replayExtensionFormat, this->path);
  for (; file != end; ++file) {
    if (std::strcmp(existing, file->name) == 0) {
      return true;
    }
  }
  return false;
    }()) {
      std::memset(this->path, 0, sizeof(this->path));
      return -2;
    }

    std::memset(name, 0, sizeof(name));
    std::sprintf(name, g_replayPathFormat, this->path);
    std::memcpy(this->path, name, sizeof(this->path));
  } else {
    int index = 1;

    for (auto it = this->files.begin(); it != this->files.end(); ++it) {
      if (it->index == index) {
        ++index;
      }
    }

    std::memset(this->path, 0, sizeof(this->path));
    std::sprintf(this->path, g_replayNewFileFormat, index);
  }

  return 1;
  }();
}

// OFFSET: 0x00B86B50
// FUNCTION: fn_19337
int ReplayFileList::Open(int mode, int argument1, int argument2) {
  if (!this->replay) {
    return 0;
  }

  if (mode == REPLAY_FILE_READ) {
    if (this->selected < 0 || this->files.empty()) {
      return 0;
    }

    std::string name("Replay\\");
    name += this->files[this->selected].name;
    std::memset(this->path, 0, sizeof(this->path));
    std::memcpy(this->path, name.data(), name.size());
    if (this->replay->OpenFile(this->path, REPLAY_FILE_READ, argument1, argument2)) {
      return 1;
    }
  } else {
    char name[0x104];
    const int result = [&, this]() -> int {
  this->Refresh();
  if (this->pathEnabled) {
    if (this->rejectExistingName && [&, this]() -> bool {
  auto file = this->files.begin();
  const auto end = this->files.end();
  char existing[0x104];
  std::memset(existing, 0, sizeof(existing));
  std::sprintf(existing, g_replayExtensionFormat, this->path);
  for (; file != end; ++file) {
    if (std::strcmp(existing, file->name) == 0) {
      return true;
    }
  }
  return false;
    }()) {
      std::memset(this->path, 0, sizeof(this->path));
      return -2;
    }

    std::memset(name, 0, sizeof(name));
    std::sprintf(name, g_replayPathFormat, this->path);
    std::memcpy(this->path, name, sizeof(this->path));
  } else {
    int index = 1;

    for (auto it = this->files.begin(); it != this->files.end(); ++it) {
      if (it->index == index) {
        ++index;
      }
    }

    std::memset(this->path, 0, sizeof(this->path));
    std::sprintf(this->path, g_replayNewFileFormat, index);
  }

  return 1;
    }();
    if (result != 1) {
      return result;
    }
    if (this->replay->OpenFile(this->path, REPLAY_FILE_WRITE, argument1, argument2)) {
      return 1;
    }
    std::fill(std::begin(name), std::end(name), 0);
  }

  return 0;
}

// OFFSET: 0x00B87680
// FUNCTION: fn_19355
ReplayFileList& ReplayFileList::Instance() {
  // GLOBAL: gl_24867
  static ReplayFileList g_replayFileList;
  return g_replayFileList;
}

// OFFSET: 0x00B87110
// FUNCTION: fn_19339
bool Replay::SetHeaderInfo(
  std::uint32_t key0, std::uint32_t key1, const char* characterName, const char* mapName, int accountId, int cellX, int cellY, int playerDirection, int service,
  int serviceType, int sessionSyncValue
) {
  if (!characterName || !mapName) {
    return false;
  }
  std::memcpy(this->header.mapName, mapName, sizeof(this->header.mapName));
  std::memcpy(this->header.characterName, characterName, sizeof(this->header.characterName));
  this->header.service = service;
  this->header.serviceType = serviceType;
  this->header.sessionSyncValue = sessionSyncValue;
  this->header.key0 = key0;
  this->header.key1 = key1;
  this->header.accountId = accountId;
  this->header.cellX = cellX;
  this->header.cellY = cellY;
  this->header.playerDirection = playerDirection;
  this->header.signature = 0x52414705;
  this->header.closingSignature = 0x52414705;
  return true;
}

// OFFSET: 0x00B871C0
// FUNCTION: fn_19340
void Replay::IncreaseSpeed() {
  if (0.25f == this->speed) {
    this->speed = 0.5f;
  } else if (0.5f == this->speed) {
    this->speed = 1.0f;
  } else if (1.0f == this->speed) {
    this->speed = 2.0f;
  } else if (2.0f == this->speed || 4.0f == this->speed) {
    this->speed = 4.0f;
  }
}

// OFFSET: 0x00B87240
// FUNCTION: fn_19341
void Replay::DecreaseSpeed() {
  if (0.25f == this->speed || 0.5f == this->speed) {
    this->speed = 0.25f;
  } else if (1.0f == this->speed) {
    this->speed = 0.5f;
  } else if (2.0f == this->speed) {
    this->speed = 1.0f;
  } else if (4.0f == this->speed) {
    this->speed = 2.0f;
  }
}

// OFFSET: 0x00B872C0
// FUNCTION: fn_19342
void Replay::RestartClock() {
  if (this->state != REPLAY_STATE_RECORDING_MAP_CHANGE && this->state != REPLAY_STATE_PLAYING_MAP_CHANGE) {
    this->baseFrame = this->frame;
    this->started = this->previousTick = timeGetTime();
  }
}

// OFFSET: 0x00B83CB0
// FUNCTION: fn_46521
ReplayCachedPacket::~ReplayCachedPacket() {
  this->bytes.clear();
}

// OFFSET: 0x00B844C0
// FUNCTION: fn_19316
float Replay::AnimationScale() const {
  if (0.25f == this->speed) {
    return 1.4f;
  }
  if (0.5f == this->speed) {
    return 1.2f;
  }
  if (1.0f == this->speed) {
    return 1.0f;
  }
  if (2.0f == this->speed) {
    return 0.8f;
  }
  if (4.0f == this->speed) {
    return 0.6f;
  }
  if (8.0f == this->speed) {
    return 0.4f;
  }
  if (16.0f == this->speed) {
    return 0.2f;
  }
  return 1.0f;
}

// OFFSET: 0x00B872F0
// FUNCTION: fn_19343
bool Replay::SetState(int state) {
  if (state == REPLAY_STATE_UNKNOWN_4) {
    this->state = REPLAY_STATE_IDLE;
    return true;
  }
  if (state == REPLAY_STATE_UNKNOWN_5) {
    this->state = REPLAY_STATE_PLAYBACK_PAUSED;
    return true;
  }
  if (state >= REPLAY_STATE_IDLE && state <= REPLAY_STATE_PLAYING_MAP_CHANGE) {
    this->state = state;
    g_replayAnimationScaling =
      static_cast<unsigned>(state - REPLAY_STATE_IDLE) <= REPLAY_STATE_RECORDING_MAP_CHANGE - REPLAY_STATE_IDLE ? 0 : g_replayAnimationScaling;
  } else {
    this->state = REPLAY_STATE_IDLE;
  }
  g_replayAnimationScaling = state >= REPLAY_STATE_PLAYBACK_PAUSED && state <= REPLAY_STATE_PLAYING_MAP_CHANGE ? 1 : g_replayAnimationScaling;
  return true;
}

namespace {
#pragma pack(push, 1)
  struct ReplayCipherWord {
    /* 0000 */ std::uint32_t value;
  };
#pragma pack(pop)
  static_assert(sizeof(ReplayCipherWord) == 4);
}

// OFFSET: 0x00B86880
// FUNCTION: fn_19332
__forceinline bool Replay::Record(std::uint16_t bytes, const void* packet, int event, std::uint32_t delay) {
  if (0 == bytes) {
    return false;
  }
  if (!packet) {
    return false;
  }

  std::uint16_t id;
  std::memcpy(&id, packet, sizeof(id));
  if (ID_CC_REPLAYPACKET != id) {
    if (g_packetLengths.IsRecorded(id) == 0) {
      return false;
    }

    switch (id) {
    case ID_ZC_NOTIFY_CHAT:
    case ID_ZC_NOTIFY_PLAYERCHAT:
    case ID_ZC_WHISPER:
    case ID_ZC_NOTIFY_CHAT_PARTY:
    case ID_ZC_GUILD_CHAT:
    case ID_ZC_BATTLEFIELD_CHAT:
    case ID_ZC_ALLY_CHAT:
      if (this->header.options.Get(ReplayRecordOption::Chatting) == 0) {
        return false;
      }

      break;
    default:
      break;
    }
  }

  std::vector<unsigned char> record(static_cast<std::size_t>(bytes) + 10, 0);
  ReplayRecordHeader* recordHeader = reinterpret_cast<ReplayRecordHeader*>(record.data());
  recordHeader->bytes = bytes;
  recordHeader->frame = 0;
  recordHeader->tick = 0;

  if (event == REPLAY_PACKET_TIME_DELAYED) {
    recordHeader->frame = this->frame - this->baseFrame;
    recordHeader->tick = timeGetTime() + (delay - this->started);
  } else if (event == REPLAY_PACKET_TIME_CURRENT) {
    recordHeader->frame = this->frame - this->baseFrame;
    recordHeader->tick = timeGetTime() - this->started;
  }

  std::memcpy(record.data() + 10, packet, bytes);
  auto* words = reinterpret_cast<ReplayCipherWord*>(record.data() + 10);
  if (words) {
    const std::uint32_t key = this->header.key1 >> 3;
    const int count = bytes / 4;
    const std::uint32_t base = this->header.key0 >> 5;
    this->cipherState.cipherKey = key;
    this->cipherState.cipherIndex = 0;
    this->cipherState.cipherBase = base;
    for (int index = 0; index < count; ++index) {
      ++this->cipherState.cipherIndex;
      words[index].value ^= (this->cipherState.cipherBase + this->cipherState.cipherIndex) * this->cipherState.cipherKey;
    }
  }

  std::fseek(this->file, static_cast<long>(this->fileOffset), SEEK_SET);
  std::fwrite(record.data(), record.size(), 1, this->file);
  this->fileOffset += record.size();
  ++this->records;

  return true;
}

// OFFSET: 0x00B86AB0
// FUNCTION: fn_19334
bool ReplayFileList::SetReplay(Replay* value) {
  if (!value) {
    return false;
  }
  this->replay = value;
  return true;
}

// OFFSET: 0x00B86AD0
// FUNCTION: fn_19335
void Replay::UpdateDuration() {
  this->header.duration = timeGetTime() - this->started;
}

// OFFSET: 0x00B86A80
// FUNCTION: fn_19333
bool Replay::WriteFinalSection() {
  if (this->records == 0) {
    this->sections[1].id = 1;
    this->sections[1].bytes = 0;
    this->sections[1].fileOffset = this->fileOffset;
  }
  return true;
}

// OFFSET: 0x00B86660
// FUNCTION: fn_19331
bool Replay::RecordPacket(const std::vector<char>& packet, int event, std::uint32_t delay) {
  const auto end = packet.end();
  if (packet.begin() == end) {
    return false;
  }
  return this->Record(static_cast<std::uint16_t>(packet.size()), packet.data(), event, delay);
}

// OFFSET: 0x00B86500
// FUNCTION: fn_19330
void Replay::RecordCachedPackets() {
  Replay::Instance().RecordPacket(this->cachedPackets[2459].bytes, REPLAY_PACKET_TIME_ZERO, 0);
  Replay::Instance().RecordPacket(this->cachedPackets[470].bytes, REPLAY_PACKET_TIME_ZERO, 0);
  Replay::Instance().RecordPacket(g_session.BuildSkillListReplayPacket(ID_ZC_SKILLINFO_LIST), REPLAY_PACKET_TIME_ZERO, 0);
  Replay::Instance().RecordPacket(g_session.BuildSkillListReplayPacket(ID_ZC_HOSKILLINFO_LIST), REPLAY_PACKET_TIME_ZERO, 0);
  Replay::Instance().RecordPacket(g_session.BuildSkillListReplayPacket(ID_ZC_MER_SKILLINFO_LIST), REPLAY_PACKET_TIME_ZERO, 0);
  if (g_session.cartType != 0) {
    Replay::Instance().RecordPacket(g_session.BuildStatusReplayPacket(), REPLAY_PACKET_TIME_ZERO, 0);
  }
}

// INLINED
std::vector<unsigned char> BuildEntryQueueReplayRecords() {
  return g_session.BuildEntryQueueReplayRecords();
}

// INLINED
std::vector<unsigned char> BuildRenewQuestReplayRecords() {
  return g_session.BuildRenewQuestReplayRecords();
}

template void std::vector<char>::assign<const unsigned char*, 0>(const unsigned char*, const unsigned char*);

// OFFSET: 0x0090C8C0
// FUNCTION: fn_12450
std::vector<unsigned char> MakeFramedMessage(std::uint16_t type, const std::vector<unsigned char>& body) {
  std::vector<unsigned char> message(body.size() + sizeof(ReplayTaggedRecordHeader), 0);
  ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(message.data());
  header->id = type;
  header->bytes = static_cast<std::uint32_t>(body.size());
  if (body.size() != 0) {
    std::memcpy(message.data() + sizeof(ReplayTaggedRecordHeader), body.data(), body.size());
  }
  return message;
}

