#include "File/CommonObject.h"
#include "Client/Replay/Replay.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Skills/SkillInfo.h"
#include "Client/Session/Session.h"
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

// GLOBAL: gl_24630
static int g_replayFlushCounter = 0;

// STRING: st_16831
static const char g_replayHeaderText[] = "<< Ragnarok Replay File Version 0.%02d >>\r\n \xA1\xD8 Do not modify file! ";

// STRING: st_16832
static const char g_replayHeaderPrefix[] = "\r\n";

#pragma pack(push, 1)
struct ReplayRecordHeader {
  /* 0000 */ std::uint32_t frame;
  /* 0004 */ std::uint32_t tick;
  /* 0008 */ std::uint16_t bytes;
  // INLINED
  ReplayRecordHeader() : frame(0), tick(0), bytes(0) {}
  ~ReplayRecordHeader();
};

struct ReplayMetadataTag {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t bytes;

  // INLINED
  ReplayMetadataTag() {
    this->Clear();
  }
  // INLINED
  ~ReplayMetadataTag() {
    this->Clear();
  }

  // INLINED
  void Clear() {
    this->id = 0;
    this->bytes = 0;
  }
};

struct ReplayStatusPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint16_t status;
  /* 0004 */ std::uint32_t accountId;
  /* 0008 */ unsigned char enabled;
  /* 0009 */ std::uint32_t remaining;
  /* 000D */ std::uint32_t total;
  /* 0011 */ std::uint32_t mode;
  /* 0015 */ unsigned char padding_0015[8];
};

struct ReplayMapPropertyPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::int16_t type;
};

struct ReplaySkillInfo {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ int type;
  /* 0006 */ std::int16_t level;
  /* 0008 */ std::int16_t spCost;
  /* 000A */ std::int16_t range;
  /* 000C */ char name[24];
  /* 0024 */ unsigned char upgradable;
};

struct ReplaySkillInfoListHeader {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint16_t bytes;
};

#pragma pack(pop)

static_assert(sizeof(ReplayTaggedRecordHeader) == 6);
static_assert(sizeof(ReplaySkillInfo) == 0x25);
static_assert(sizeof(ReplaySkillInfoListHeader) == 4);
static_assert(sizeof(ReplayMetadataTag) == 6);
static_assert(sizeof(ReplayRecordHeader) == 10);
static_assert(sizeof(ReplayStatusPacket) == 29);
static_assert(sizeof(ReplayMapPropertyPacket) == 4);
static_assert(offsetof(ReplayStatusPacket, mode) == 17);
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

// OFFSET: 0x00E3DBA0
// FUNCTION: fn_24195
std::vector<unsigned char> CSession::BuildEntryQueueReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_BEGIN, nullptr, 0));
  if (g_entryQueueMgr->current != nullptr) {
    const int id = g_entryQueueMgr->current->id;
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_ID, &id, sizeof(id)));
  }
  const unsigned char ready = g_entryQueueMgr->ready;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_READY, &ready, sizeof(ready)));
  std::string text = g_entryQueueMgr->queueName.text;
  if (text.size() != 0) {
    AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_NAME, text.c_str(), text.size()));
  }
  text = g_entryQueueMgr->characterName.text;
  if (text.size() != 0) {
    AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_CHARACTER_NAME, text.c_str(), text.size()));
  }
  if (UIEntryQueueWnd* window = dynamic_cast<UIEntryQueueWnd*>(g_windowMgr.LookupWindow(WID_JOINTO_BATTLEFIELDWND))) {
    const int selected = window->SelectedIndex();
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_SELECTION, &selected, sizeof(selected)));
  }
  if (UIEntryQueueStandByWnd* window = dynamic_cast<UIEntryQueueStandByWnd*>(g_windowMgr.LookupWindow(WID_ENTRYQUEUESTANDBYWND))) {
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_WAITING, &window->m_waiting, sizeof(window->m_waiting)));
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_RANKING, &window->m_ranking, sizeof(window->m_ranking)));
    AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_STAND_BY_NAME, window->m_queueName.c_str(), window->m_queueName.size()));
  }
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ENTRY_QUEUE_END, nullptr, 0));
  return records;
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

// INLINED
static __forceinline std::size_t WriteReplaySection(Replay& replay, int id, std::uint32_t size, unsigned char* data, int event) {
  if (event == 14) {
    replay.sections[id].id = static_cast<std::uint16_t>(id);
    replay.sections[id].bytes = size;
    replay.sections[id].fileOffset = replay.fileOffset;
    replay.fileOffset += size;
  }

  const std::uint32_t sectionBytes = replay.sections[id].bytes;
  if (sectionBytes != 0) {
    replay.cipherState.cipherBase = replay.header.key0 >> 5;
    const int count = sectionBytes / 4;
    replay.cipherState.cipherIndex = 0;
    replay.cipherState.cipherKey = replay.header.key1 >> 3;

    for (int index = 0; index < count; ++index) {
      ++replay.cipherState.cipherIndex;
      std::uint32_t word;
      std::memcpy(&word, data + index * sizeof(word), sizeof(word));
      word ^= (replay.cipherState.cipherBase + replay.cipherState.cipherIndex) * replay.cipherState.cipherKey;
      std::memcpy(data + index * sizeof(word), &word, sizeof(word));
    }
  }

  std::fseek(replay.file, static_cast<long>(replay.sections[id].fileOffset), SEEK_SET);
  return std::fwrite(data, replay.sections[id].bytes, 1, replay.file);
}

// OFFSET: 0x00B856D0
// FUNCTION: fn_46477
bool Replay::WriteSection(int id, std::uint32_t size, unsigned char* data, int event) {
  if (id > 0 && id < 26 && size != 0 && data != nullptr) {
    if (WriteReplaySection(*this, id, size, data, event) != 0) {
      return true;
    }
  }
  return false;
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
  if (id <= 0 || id >= 26 || size == 0 || data == nullptr) {
    return false;
  }

  return WriteReplaySection(*this, id, size, data, event) != 0;
}

// OFFSET: 0x00B857E0
// FUNCTION: fn_19327
__declspec(noinline) int Replay::WriteHeader(int event) {
  this->header.records = this->records;
  this->header.fileOffset = this->fileOffset;
  this->header.closingSignature = 0x52414705;
  this->header.signature = 0x52414705;
  if (event == 11) {
    this->sections[25].id = 111;
    if (!this->WriteSection(2, this->BuildMetadata(), 14)) {
      return 0;
    }
    char text[100] = {};
    std::sprintf(text, g_replayHeaderText, 5);
    std::sprintf(text + 95, g_replayHeaderPrefix);
    std::fseek(this->file, 0, SEEK_SET);
    std::fwrite(text, sizeof(text), 1, this->file);
    std::fwrite(&this->header, 12, 1, this->file);
    return 1;
  } else if (event == 12) {
    if (++g_replayFlushCounter == 1200) {
      this->header.closingSignature = 0x51404605;
      this->header.signature = 0x51404605;
      if (!this->WriteSection(2, this->BuildMetadata(), 15)) {
        return 0;
      }
      std::fseek(this->file, 112, SEEK_SET);
      std::fwrite(this->sections, sizeof(this->sections), 1, this->file);
      g_replayFlushCounter = 0;
    }
    return 1;
  } else if (event == 13) {
    if (!this->WriteSection(2, this->BuildMetadata(), 15)) {
      return 0;
    }
    std::fseek(this->file, 112, SEEK_SET);
    std::fwrite(this->sections, sizeof(this->sections), 1, this->file);
    return 1;
  }
  return 0;
}

// OFFSET: 0x00B85A20
// FUNCTION: fn_19328
std::vector<unsigned char> Replay::BuildMetadata() {
  std::vector<unsigned char> metadata;
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_BEGIN, nullptr, 0));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_SERVICE, &this->header.service, sizeof(this->header.service)));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_SERVICE_TYPE, &this->header.serviceType, sizeof(this->header.serviceType)));
  AppendBytes(metadata, MakeReplayTaggedRecord(REPLAY_CHUNK_METADATA_SESSION_SYNC_VALUE, &this->header.sessionSyncValue, sizeof(this->header.sessionSyncValue)));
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
  AppendBytes(metadata, BuildReplayTaggedRecord(REPLAY_CHUNK_METADATA_CLOSING_SIGNATURE, &this->header.closingSignature, sizeof(this->header.closingSignature)));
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

// OFFSET: 0x00B83E40
// FUNCTION: fn_19310
__declspec(noinline) bool Replay::Cipher(std::uint32_t bytes, void* data) {
  if (!data || !bytes) {
    return false;
  }

  auto* words = static_cast<std::uint32_t*>(data);
  this->cipherState.cipherBase = this->header.key0 >> 5;
  const int count = bytes / 4;
  this->cipherState.cipherIndex = 0;
  this->cipherState.cipherKey = this->header.key1 >> 3;

  for (int index = 0; index < count; ++index) {
    ++this->cipherState.cipherIndex;
    words[index] ^= (this->cipherState.cipherBase + this->cipherState.cipherIndex) * this->cipherState.cipherKey;
  }

  return true;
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

  ReplayMetadataTag tag;
  std::uint32_t offset = 0;
  tag.Clear();
  tag = *reinterpret_cast<const ReplayMetadataTag*>(&data[offset]);
  offset += sizeof(tag);
  if (REPLAY_CHUNK_METADATA_BEGIN != tag.id) {
    offset = 0xFFFFFFFF;
  } else {
    while (data.size() > offset) {
      tag.Clear();
      tag = *reinterpret_cast<const ReplayMetadataTag*>(&data[offset]);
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
  if (!g_replayAnimationScaling) {
    return false;
  }

  if (event == 271 || event == 510 || event == 201 || event == 286 || event == 580) {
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
  this->fileState = 0;
  SecureZeroMemory(this->buffer, sizeof(this->buffer));
}

// OFFSET: 0x00B83EC0
// FUNCTION: fn_19311
__declspec(noinline) void ReplayFileList::Clear() {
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
__forceinline bool ReplayFileList::PathExists() {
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
static __forceinline int MakeRecordPath(ReplayFileList* list, char (&name)[0x104]) {
  list->Refresh();
  if (list->pathEnabled) {
    if (list->rejectExistingName && list->PathExists()) {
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
  return MakeRecordPath(this, name);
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
    const int result = MakeRecordPath(this, name);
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

// OFFSET: 0x00E3E460
// FUNCTION: fn_24196
std::vector<char> CSession::BuildStatusReplayPacket() {
  std::vector<char> packet(29, 0);
  auto* data = reinterpret_cast<ReplayStatusPacket*>(packet.data());
  data->id = ID_ZC_MSG_STATE_CHANGE3;
  data->status = 0x2A1;
  data->remaining = 9999;
  data->accountId = this->m_aid;
  data->enabled = 1;
  data->total = 9999;
  data->mode = this->cartType;
  return packet;
}

// OFFSET: 0x00E31240
// FUNCTION: fn_24172
std::vector<char> BuildSkillInfoListPacket(int id, const std::list<CSkillInfo>& skills) {
  const int bytes = static_cast<int>(skills.size()) * sizeof(ReplaySkillInfo) + sizeof(ReplaySkillInfoListHeader);
  std::vector<char> packet(bytes, 0);
  ReplaySkillInfoListHeader* header = reinterpret_cast<ReplaySkillInfoListHeader*>(packet.data());
  header->id = static_cast<std::uint16_t>(id);
  header->bytes = static_cast<std::uint16_t>(bytes);
  int index = 0;
  for (auto it = skills.begin(); it != skills.end(); ++it) {
    ReplaySkillInfo& record = reinterpret_cast<ReplaySkillInfo*>(header + 1)[index];
    record.id = static_cast<std::uint16_t>(it->id);
    record.type = it->type;
    record.level = static_cast<std::int16_t>(it->level);
    record.spCost = static_cast<std::int16_t>(it->spCost);
    record.upgradable = it->upgradable != 0;
    record.range = static_cast<std::int16_t>(it->range);
    const char* name = it->name;
    std::memcpy(record.name, name, (std::min)(sizeof(record.name), std::strlen(name)));
    record.name[sizeof(record.name) - 1] = 0;
    ++index;
  }
  return packet;
}

// OFFSET: 0x00E44640
// FUNCTION: fn_24205
std::vector<unsigned char> CSession::BuildRenewQuestReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_QUESTS_BEGIN, nullptr, 0));
  {
    const int version = 51;
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_QUESTS_PARAMETER, &version, sizeof(version)));
  }
  const int size = g_renewQuestMgr->GetOngoingQuestsSize();
  char* buffer = new char[size];
  g_renewQuestMgr->WriteOngoingQuests(buffer);
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_QUESTS_ONGOING, buffer, size));
  if (buffer != nullptr) {
    delete buffer;
  }
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_QUESTS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E449C0
// FUNCTION: fn_24206
std::vector<unsigned char> CSession::BuildShortcutReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_SLOTS, this->m_shortcutSlots, sizeof(this->m_shortcutSlots)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_QUICK_SLOT, &this->quickSlot, sizeof(this->quickSlot) + sizeof(this->alternateQuickSlot)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHORTCUTS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E44DF0
// FUNCTION: fn_24207
std::vector<char> CSession::BuildSkillListReplayPacket(short id) {
  switch (id) {
  case ID_ZC_SKILLINFO_LIST:
    return BuildSkillInfoListPacket(ID_ZC_SKILLINFO_LIST, this->m_skillBundle.skills);
  case ID_ZC_HOSKILLINFO_LIST:
    return BuildSkillInfoListPacket(ID_ZC_HOSKILLINFO_LIST, this->m_homunSkills);
  case ID_ZC_MER_SKILLINFO_LIST:
    return BuildSkillInfoListPacket(ID_ZC_MER_SKILLINFO_LIST, this->m_mercSkills);
  default:
    return {};
  }
}

// OFFSET: 0x00B86440
// FUNCTION: fn_19329
void Replay::CachePacket(std::uint16_t id, std::uint16_t size, const unsigned char* data) {
  if (0 < size && 0 <= static_cast<short>(id) && static_cast<short>(id) <= 3142 && data != nullptr) {
    if (this->cachedPackets[static_cast<short>(id)].enabled) {
      this->cachedPackets[static_cast<short>(id)].bytes.resize(size);
      this->cachedPackets[static_cast<short>(id)].bytes.assign(data, data + size);
    }
  }
}

// OFFSET: 0x00E42EB0
// FUNCTION: fn_24203
std::vector<unsigned char> CSession::BuildReservedReplayRecords() {
  std::vector<unsigned char> records;
  return records;
}

// OFFSET: 0x00E41290
// FUNCTION: fn_24200
std::vector<unsigned char> CSession::BuildItemReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_EXCHANGE_MONEY, &this->exchangeMoney, sizeof(this->exchangeMoney)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_OTHER_EXCHANGE_MONEY, &this->otherExchangeMoney, sizeof(this->otherExchangeMoney)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_INVENTORY, SerializeItems(this->m_inventoryItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_SHOP, SerializeItems(this->m_shopItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_PURCHASE, SerializeItems(this->m_purchaseItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_SELL, SerializeItems(this->m_sellItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_STORAGE, SerializeItems(this->m_storageItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_CART, SerializeItems(this->m_cartItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_MERCHANT_SHOP, SerializeItems(this->m_merchantShopItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_MERCHANT_MIRROR, SerializeItems(this->m_merchantMirrorItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_MERCHANT_MY_SHOP, SerializeItems(this->m_merchantMyShopItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_MERCHANT_PURCHASE, SerializeItems(this->m_merchantPurchaseItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_MERCHANT_HOPE_TO_SELL, SerializeItems(this->m_merchantHopeToSellItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_MERCHANT_PURCHASE_SAVED, SerializeItems(this->m_merchantPurchaseSavedItems)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_FILTERED_INVENTORY, SerializeItems(this->m_filteredInventoryItems)));
  auto& equippedItemsRef = this->equippedItems;
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_EQUIPPED, SerializeItems(std::list<ITEM_INFO>(std::begin(equippedItemsRef), std::end(equippedItemsRef)))));
  auto& alternateEquippedItemsRef = this->alternateEquippedItems;
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_ALTERNATE_EQUIPPED, SerializeItems(std::list<ITEM_INFO>(std::begin(alternateEquippedItemsRef), std::end(alternateEquippedItemsRef)))));
  auto& costumeItemsRef = this->costumeItems;
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_COSTUME, SerializeItems(std::list<ITEM_INFO>(std::begin(costumeItemsRef), std::end(costumeItemsRef)))));
  auto& alternateCostumeItemsRef = this->alternateCostumeItems;
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_ALTERNATE_COSTUME, SerializeItems(std::list<ITEM_INFO>(std::begin(alternateCostumeItemsRef), std::end(alternateCostumeItemsRef)))));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_EXCHANGE, SerializeItems(std::list<ITEM_INFO>(std::begin(this->m_exchangeItems), std::end(this->m_exchangeItems)))));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_ITEMS_SLOTS, SerializeItems(std::list<ITEM_INFO>(std::begin(this->m_itemSlots), std::end(this->m_itemSlots)))));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEMS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E42F20
// FUNCTION: fn_24204
std::vector<unsigned char> CSession::BuildCompanionReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_AID, &this->m_homunAid, sizeof(this->m_homunAid)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_NAME, this->m_homunName, sizeof(this->m_homunName)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_0, &this->m_homunStats[0], sizeof(this->m_homunStats[0])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_1, &this->m_homunStats[1], sizeof(this->m_homunStats[1])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_2, &this->m_homunStats[2], sizeof(this->m_homunStats[2])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_3, &this->m_homunStats[3], sizeof(this->m_homunStats[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_4, &this->m_homunStats[4], sizeof(this->m_homunStats[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_5, &this->m_homunStats[5], sizeof(this->m_homunStats[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_6, &this->m_homunStats[6], sizeof(this->m_homunStats[6])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_STAT_7, &this->m_homunStats[7], sizeof(this->m_homunStats[7])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_JOB, &this->m_homunJob, sizeof(this->m_homunJob)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_LEVEL, &this->m_homunLevel, sizeof(this->m_homunLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_HP, &this->m_homunHp, sizeof(this->m_homunHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_HP, &this->m_homunMaxHp, sizeof(this->m_homunMaxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_SP, &this->m_homunSp, sizeof(this->m_homunSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_SP, &this->homunMaxSp, sizeof(this->homunMaxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_FRIENDLY, &this->homunFriendly, sizeof(this->homunFriendly)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ACCESSORY, &this->homunAccessory, sizeof(this->homunAccessory)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_EXP, &this->m_homunExp, sizeof(this->m_homunExp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_EXP, &this->m_homunMaxExp, sizeof(this->m_homunMaxExp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_HUNGER, &this->homunHunger, sizeof(this->homunHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MAX_HUNGER, &this->homunMaxHunger, sizeof(this->homunMaxHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_NAME_MODIFIED, &this->homunNameModified, sizeof(this->homunNameModified)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_GID, &this->homunEnemyGid, sizeof(this->homunEnemyGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_X, &this->homunEnemyX, sizeof(this->homunEnemyX)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ENEMY_Y, &this->homunEnemyY, sizeof(this->homunEnemyY)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_MOVE_ENEMY, &this->moveHomunEnemy, sizeof(this->moveHomunEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_SELECT_ENEMY, &this->selectHomunEnemy, sizeof(this->selectHomunEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ATTACK_ENEMY, &this->attackHomunEnemy, sizeof(this->attackHomunEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ALIVE, &this->homunAlive, sizeof(this->homunAlive)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_TRACE_AI, &this->m_traceAi, sizeof(this->m_traceAi)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ACTION_STATE, &this->m_homunActionState, sizeof(this->m_homunActionState)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_HUNGER_NOTIFIED, &this->m_homunHungerNotified, sizeof(this->m_homunHungerNotified)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_HOMUN_ATTACK_RANGE, &this->m_homunAttackRange, sizeof(this->m_homunAttackRange)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_AID, &this->m_mercenaryAid, sizeof(this->m_mercenaryAid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_NAME, this->m_mercenaryName, sizeof(this->m_mercenaryName)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_0, &this->m_mercenaryStats[0], sizeof(this->m_mercenaryStats[0])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_1, &this->m_mercenaryStats[1], sizeof(this->m_mercenaryStats[1])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_2, &this->m_mercenaryStats[2], sizeof(this->m_mercenaryStats[2])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_3, &this->m_mercenaryStats[3], sizeof(this->m_mercenaryStats[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_4, &this->m_mercenaryStats[4], sizeof(this->m_mercenaryStats[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_5, &this->m_mercenaryStats[5], sizeof(this->m_mercenaryStats[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_6, &this->m_mercenaryStats[6], sizeof(this->m_mercenaryStats[6])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_STAT_7, &this->m_mercenaryStats[7], sizeof(this->m_mercenaryStats[7])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_HP, &this->m_mercenaryHp, sizeof(this->m_mercenaryHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_MAX_HP, &this->m_mercenaryMaxHp, sizeof(this->m_mercenaryMaxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_CLASS, &this->m_mercenaryClass, sizeof(this->m_mercenaryClass)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_LEVEL, &this->m_mercenaryLevel, sizeof(this->m_mercenaryLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_SP, &this->m_mercenarySp, sizeof(this->m_mercenarySp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_MAX_SP, &this->m_mercenaryMaxSp, sizeof(this->m_mercenaryMaxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_LOYALTY, &this->m_mercenaryLoyalty, sizeof(this->m_mercenaryLoyalty)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_SUMMONS, &this->m_mercenarySummons, sizeof(this->m_mercenarySummons)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_KILLS, &this->m_mercenaryKills, sizeof(this->m_mercenaryKills)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ATTACK_RANGE, &this->m_mercenaryAttackRange, sizeof(this->m_mercenaryAttackRange)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_EXPIRATION, &this->m_mercenaryExpiration, sizeof(this->m_mercenaryExpiration)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_GID, &this->mercenaryEnemyGid, sizeof(this->mercenaryEnemyGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_X, &this->mercenaryEnemyX, sizeof(this->mercenaryEnemyX)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ENEMY_Y, &this->mercenaryEnemyY, sizeof(this->mercenaryEnemyY)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_MOVE_ENEMY, &this->moveMercenaryEnemy, sizeof(this->moveMercenaryEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_SELECT_ENEMY, &this->selectMercenaryEnemy, sizeof(this->selectMercenaryEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ATTACK_ENEMY, &this->attackMercenaryEnemy, sizeof(this->attackMercenaryEnemy)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ALIVE, &this->mercenaryAlive, sizeof(this->mercenaryAlive)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_MERCENARY_ACTION_STATE, &this->m_mercenaryActionState, sizeof(this->m_mercenaryActionState)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_GID, &this->petGid, sizeof(this->petGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_NAME_MODIFIED, &this->m_petNameModified, sizeof(this->m_petNameModified)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_NAME, this->petName, 32));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_ACCESSORY, &this->petAccessory, sizeof(this->petAccessory)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_JOB, &this->petJob, sizeof(this->petJob)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_LEVEL, &this->petLevel, sizeof(this->petLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_HUNGER, &this->petHunger, sizeof(this->petHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_FRIENDLY, &this->m_petFriendly, sizeof(this->m_petFriendly)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_EGG_INDEX, &this->petEggIndex, sizeof(this->petEggIndex)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_PET_PREVIOUS_HUNGER, &this->petPreviousHunger, sizeof(this->petPreviousHunger)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_GID, &this->elementalGid, sizeof(this->elementalGid)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_HP, &this->elementalHp, sizeof(this->elementalHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_SP, &this->elementalSp, sizeof(this->elementalSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_MAX_HP, &this->elementalMaxHp, sizeof(this->elementalMaxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_ELEMENTAL_MAX_SP, &this->elementalMaxSp, sizeof(this->elementalMaxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_COMPANIONS_END, nullptr, 0));
  return records;
}

namespace {
#pragma pack(push, 1)
  struct ReplayShopNameRecord {
    /* 0000 */ std::int16_t reserved;
    /* 0002 */ char name[16];
    /* 0012 */ int shopId;
  };
#pragma pack(pop)

  struct ReplayShopItemRecord {
    // INLINED
    ReplayShopItemRecord(int shopId, unsigned int index, int itemId, int first, int second)
      : shopId(shopId), index(index), itemId(itemId), first(first), second(second) {}

    /* 0000 */ int shopId;
    /* 0004 */ unsigned int index;
    /* 0008 */ int itemId;
    /* 000C */ int first;
    /* 0010 */ int second;
  };

  struct ReplayShopFlagRecord {
    /* 0000 */ int shopId;
    /* 0004 */ char flag;
  };
}

// OFFSET: 0x00E30A90
// FUNCTION: fn_24171
std::vector<unsigned char> MessengerMember::Serialize() const {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_VALID, &this->valid, sizeof(this->valid)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_ACCOUNT_ID, &this->accountId, sizeof(this->accountId)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_CHARACTER_ID, &this->characterId, sizeof(this->characterId)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_LEADER, &this->leader, sizeof(this->leader)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_OFFLINE, &this->offline, sizeof(this->offline)));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_COLOR, &this->color, sizeof(this->color)));
  AppendBytes(records, BuildReplayTaggedRecord(MESSENGER_MEMBER_RECORD_NAME, this->name.c_str(), this->name.size()));
  AppendBytes(records, BuildReplayTaggedRecord(MESSENGER_MEMBER_RECORD_MAP, this->map.c_str(), this->map.size()));
  AppendBytes(records, MakeReplayTaggedRecord(MESSENGER_MEMBER_RECORD_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E3E550
// FUNCTION: fn_24197
std::vector<unsigned char> CSession::BuildCharacterReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_AID, &this->m_aid, sizeof(this->m_aid)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_GID, &this->m_gid, sizeof(this->m_gid)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_VALUE_0, &this->replayCharacterValues[0], sizeof(this->replayCharacterValues[0])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_VALUE_1, &this->replayCharacterValues[1], sizeof(this->replayCharacterValues[1])));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB, &this->m_job, sizeof(this->m_job)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EXP, &this->m_exp, 8));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_LEVEL, &this->m_level, sizeof(this->m_level)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT, &this->m_statusPoint, sizeof(this->m_statusPoint)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_NEXT_EXP, &this->m_nextExp, 8));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB_LEVEL, &this->m_jobLevel, sizeof(this->m_jobLevel)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SKILL_POINT, &this->m_skillPoint, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_GUILD_SKILL_POINT, &this->m_guildSkillPoint, sizeof(this->m_guildSkillPoint)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HOMUN_SKILL_POINT, &this->m_homunSkillPoint, sizeof(this->m_homunSkillPoint)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MERCENARY_SKILL_POINT, &this->m_mercenarySkillPoint, sizeof(this->m_mercenarySkillPoint)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_0, &this->m_standardStats[0], sizeof(this->m_standardStats[0])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_1, &this->m_standardStats[1], sizeof(this->m_standardStats[1])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_2, &this->m_standardStats[2], sizeof(this->m_standardStats[2])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_3, &this->m_standardStats[3], sizeof(this->m_standardStats[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_4, &this->m_standardStats[4], sizeof(this->m_standardStats[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STANDARD_STAT_5, &this->m_standardStats[5], sizeof(this->m_standardStats[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_0, &this->m_statusPointCost[0], sizeof(this->m_statusPointCost[0])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_1, &this->m_statusPointCost[1], sizeof(this->m_statusPointCost[1])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_2, &this->m_statusPointCost[2], sizeof(this->m_statusPointCost[2])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_3, &this->m_statusPointCost[3], sizeof(this->m_statusPointCost[3])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_4, &this->m_statusPointCost[4], sizeof(this->m_statusPointCost[4])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STATUS_POINT_COST_5, &this->m_statusPointCost[5], sizeof(this->m_statusPointCost[5])));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ASPD, &this->m_aspd, sizeof(this->m_aspd)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ATK1, &this->m_atk1, sizeof(this->m_atk1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MDEF1, &this->m_mdef1, sizeof(this->m_mdef1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PLUS_ASPD, &this->m_plusAspd, sizeof(this->m_plusAspd)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_DEF1, &this->m_def1, sizeof(this->m_def1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_DEF2, &this->m_def2, sizeof(this->m_def2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ATK2, &this->m_atk2, sizeof(this->m_atk2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MATK1, &this->m_matk1, sizeof(this->m_matk1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MATK2, &this->m_matk2, sizeof(this->m_matk2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MDEF2, &this->m_mdef2, sizeof(this->m_mdef2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HIT, &this->m_hit, sizeof(this->m_hit)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_FLEE1, &this->m_flee1, sizeof(this->m_flee1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CRITICAL, &this->m_critical, sizeof(this->m_critical)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_FLEE2, &this->m_flee2, sizeof(this->m_flee2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIPPED_ARROW_INDEX, &this->equippedArrowIndex, sizeof(this->equippedArrowIndex)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ZENY, &this->m_zeny, sizeof(this->m_zeny)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MOVE_SPEED, &this->m_moveSpeed, sizeof(this->m_moveSpeed)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MANNER, &this->m_manner, sizeof(this->m_manner)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_NEXT_JOB_EXP, &this->m_nextJobExp, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB_EXP, &this->m_jobExp, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_KARMA, &this->m_karma, sizeof(this->m_karma)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_MONSTER_INFO_ENABLED, &this->monsterInfoEnabled, sizeof(this->monsterInfoEnabled)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CLIENT_TIME_OFFSET, &this->m_clientTimeOffset, sizeof(this->m_clientTimeOffset)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CHARACTER_FLAGS, &this->m_characterFlags, sizeof(this->m_characterFlags)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HEAD, &this->m_head, sizeof(this->m_head)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_WEAPON_LOOK, &this->m_weaponLook, sizeof(this->m_weaponLook)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SHIELD, &this->m_shield, sizeof(this->m_shield)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BODY_STYLE, &this->m_bodyStyle, sizeof(this->m_bodyStyle)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_HEAD_PALETTE, &this->m_headPalette, sizeof(this->m_headPalette)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ACCESSORY, &this->m_accessory, sizeof(this->m_accessory)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ACCESSORY2, &this->m_accessory2, sizeof(this->m_accessory2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ACCESSORY3, &this->m_accessory3, sizeof(this->m_accessory3)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BODY_STATE, &this->m_bodyState, sizeof(this->m_bodyState)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EFFECT_STATE, &this->m_effectState, sizeof(this->m_effectState)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_JOB_FLAGS, &this->m_jobFlags, sizeof(this->m_jobFlags)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ROBE, &this->m_robe, sizeof(this->m_robe)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_0, &this->m_equipViewLook[0], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_1, &this->m_equipViewLook[1], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_2, &this->m_equipViewLook[2], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_3, &this->m_equipViewLook[3], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_4, &this->m_equipViewLook[4], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_5, &this->m_equipViewLook[5], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_6, &this->m_equipViewLook[6], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_7, &this->m_equipViewLook[7], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_LOOK_8, &this->m_equipViewLook[8], 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EQUIP_VIEW_NAME, this->m_equipViewName, 0x18));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PLAYER_TEAM, &this->playerTeam, 1));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SCORE1, &this->m_score1, sizeof(this->m_score1)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SCORE2, &this->m_score2, sizeof(this->m_score2)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CHAT_FONT, &this->chatFont, 1));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_COUNT, &this->cartCount, sizeof(this->cartCount)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_MAX_COUNT, &this->cartMaxCount, sizeof(this->cartMaxCount)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_WEIGHT, &this->cartWeight, sizeof(this->cartWeight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CART_MAX_WEIGHT, &this->cartMaxWeight, sizeof(this->cartMaxWeight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_VENDING_SLOT_COUNT, &this->m_vendingSlotCount, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BUYING_STORE_SLOT_COUNT, &this->m_buyingStoreSlotCount, 4));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_CHAT_TARGET, &this->m_chatTarget, sizeof(this->m_chatTarget)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_REPLAY_VALUE, &this->m_replayValue1093, sizeof(this->m_replayValue1093)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PARTY_EXP_SHARE, &this->partyExpShare, sizeof(this->partyExpShare)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PARTY_ITEM_COLLECT, &this->partyItemCollect, sizeof(this->partyItemCollect)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_PARTY_ITEM_DISTRIBUTE, &this->partyItemDistribute, sizeof(this->partyItemDistribute)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_STORE_TITLE, this->storeTitle.c_str(), this->storeTitle.size()));
  const unsigned char option = g_serviceOptions.Get(TT_SHOW_EMBLEM_ON_OFF);
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_SHOW_EMBLEM, &option, sizeof(option)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_ADOPTION_SKILL_AVAILABLE, &this->adoptionSkillAvailable, sizeof(this->adoptionSkillAvailable)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_BODY_COSTUME, &this->m_bodyCostume, sizeof(this->m_bodyCostume)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_EXTRA_INVENTORY_SLOTS, &this->extraInventorySlots, sizeof(this->extraInventorySlots)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_CHARACTER_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E41E60
// FUNCTION: fn_24201
std::vector<unsigned char> CSession::BuildShopReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHOPS_BEGIN, nullptr, 0));
  for (auto it = this->m_nameToId.begin(); it != this->m_nameToId.end(); ++it) {
    ReplayShopNameRecord value = {};
    value.reserved = 0;
    value.shopId = it->second;
    const std::size_t length = (std::min)(it->first.size(), sizeof(value.name));
    std::memcpy(value.name, it->first.c_str(), length);
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHOPS_NAME, &value, sizeof(value)));
  }
  for (const auto& shop : this->m_shops) {
    for (unsigned int index = 0; index < shop.second.items.size(); ++index) {
      const std::map<int, std::pair<int, int>>& items = shop.second.items[index];
      for (const auto& item : items) {
        const ReplayShopItemRecord value(shop.first, index, item.first, item.second.first, item.second.second);
        AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHOPS_ITEM, &value, sizeof(value)));
      }
    }
    ReplayShopFlagRecord value;
    value.shopId = shop.first;
    value.flag = shop.second.flag;
    AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHOPS_FLAG, &value, sizeof(value)));
  }
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SHOPS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E42540
// FUNCTION: fn_52120
std::vector<unsigned char> CSession::BuildMapPropertyPacket() const {
  std::vector<unsigned char> bytes(sizeof(ReplayMapPropertyPacket), 0);
  ReplayMapPropertyPacket* packet = reinterpret_cast<ReplayMapPropertyPacket*>(bytes.data());
  packet->id = ID_ZC_NOTIFY_MAPPROPERTY2;
  packet->type = static_cast<std::int16_t>(this->mapPropertyId);
  return bytes;
}

// OFFSET: 0x00E42600
// FUNCTION: fn_24202
std::vector<unsigned char> CSession::BuildExtraReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_WINDOW_OPEN, &this->memorialWindowOpen, sizeof(this->memorialWindowOpen)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_WINDOW_X, &this->memorialWindowX, sizeof(this->memorialWindowX)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_WINDOW_Y, &this->memorialWindowY, sizeof(this->memorialWindowY)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_DUNGEON_STATE, &this->memorialDungeonState, sizeof(this->memorialDungeonState)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_VALUE, &this->memorialReplayValue, sizeof(this->memorialReplayValue)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_DUNGEON_NAME, this->memorialDungeonName.c_str(), this->memorialDungeonName.size()));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_QUEUE_POSITION, &this->memorialQueuePosition, sizeof(this->memorialQueuePosition)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_CREATION_TIME, &this->memorialCreationTime, sizeof(this->memorialCreationTime)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_EXPIRATION_TIME, &this->memorialExpirationTime, sizeof(this->memorialExpirationTime)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MEMORIAL_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E3FF30
// FUNCTION: fn_24198
std::vector<unsigned char> CSession::BuildStatsReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_STRENGTH_BONUS, &this->strengthBonus, sizeof(this->strengthBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_AGILITY_BONUS, &this->agilityBonus, sizeof(this->agilityBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_VITALITY_BONUS, &this->vitalityBonus, sizeof(this->vitalityBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_INTELLIGENCE_BONUS, &this->intelligenceBonus, sizeof(this->intelligenceBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_DEXTERITY_BONUS, &this->dexterityBonus, sizeof(this->dexterityBonus)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_LUCK_BONUS, &this->luckBonus, sizeof(this->luckBonus)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_STORE_ITEM_LIMIT, &this->attackRange, sizeof(this->attackRange)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_WEIGHT, &this->m_weight, sizeof(this->m_weight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MAX_WEIGHT, &this->m_maxWeight, sizeof(this->m_maxWeight)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_A, &this->randomStatIndexA, sizeof(this->randomStatIndexA)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_B, &this->randomStatIndexB, sizeof(this->randomStatIndexB)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_C, &this->randomStatIndexC, sizeof(this->randomStatIndexC)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_D, &this->randomStatIndexD, sizeof(this->randomStatIndexD)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_INDEX_E, &this->randomStatIndexE, sizeof(this->randomStatIndexE)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_RANDOM_STAT_VALUES, this->randomStatValues, sizeof(this->randomStatValues)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_A, this->replayStatValuesA, sizeof(this->replayStatValuesA)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_B, this->replayStatValuesB, sizeof(this->replayStatValuesB)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_C, this->replayStatValuesC, sizeof(this->replayStatValuesC)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_VALUES_D, this->replayStatValuesD, 0x30));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_HP, &this->hp, sizeof(this->hp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MAX_HP, &this->maxHp, sizeof(this->maxHp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_SP, &this->m_sp, sizeof(this->m_sp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MAX_SP, &this->m_maxSp, sizeof(this->m_maxSp)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_PROHIBITION_TARGET, &this->m_prohibitionTarget, sizeof(this->m_prohibitionTarget)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_QUIT_BLOCKED, &this->quitBlocked, sizeof(this->quitBlocked)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_BATTLE_CHAT, &this->battleChat, sizeof(this->battleChat)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_QUIT_ALLOWED, &this->quitAllowed, sizeof(this->quitAllowed)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_SESSION_FLAG, &this->sessionFlag, sizeof(this->sessionFlag)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_ACCOUNT_NAME, this->m_accountName.c_str(), this->m_accountName.size()));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_STATS_MADOGEAR_TYPE, &this->madogearType, sizeof(this->madogearType)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STATS_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00E40C60
// FUNCTION: fn_24199
std::vector<unsigned char> CSession::BuildMessengerReplayRecords() {
  std::vector<unsigned char> records;
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_BEGIN, nullptr, 0));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_SESSION_FLAG, &this->replaySessionFlag, 1));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_BLOCKED, &this->partyBlocked, sizeof(this->partyBlocked)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_LEADER, &this->partyLeader, sizeof(this->partyLeader)));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_REQUEST_NAME, this->partyRequestName.c_str(), this->partyRequestName.size()));
  AppendBytes(records, BuildReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_PARTY_NAME, this->partyName.c_str(), this->partyName.size()));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_MESSENGER_PARTY_MEMBERS, SerializeMessengerMembers(this->m_partyMembers)));
  AppendBytes(records, MakeFramedMessage(REPLAY_CHUNK_MESSENGER_FRIENDS, SerializeMessengerMembers(this->m_friends)));
  AppendBytes(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MESSENGER_END, nullptr, 0));
  return records;
}

// OFFSET: 0x00B83CB0
// FUNCTION: fn_46521
ReplayCachedPacket::~ReplayCachedPacket() {
  this->bytes.clear();
}

template __declspec(noinline) void std::vector<char>::assign<const unsigned char*, 0>(const unsigned char*, const unsigned char*);

