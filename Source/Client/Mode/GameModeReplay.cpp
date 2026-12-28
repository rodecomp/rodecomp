#include "Client/Mode/CGameMode.h"
#include "Client/Replay/Replay.h"
#include "Client/Replay/ReplayEvent.h"
#include "Client/Mode/GameModeEnums.h"

#include <cstring>


#include <windows.h>
#include <timeapi.h>

// GLOBAL: gl_24630
static int g_replayFlushCounter = 0;

// STRING: st_16831
static const char g_replayHeaderText[] = "<< Ragnarok Replay File Version 0.%02d >>\r\n \xA1\xD8 Do not modify file! ";

// STRING: st_16832
static const char g_replayHeaderPrefix[] = "\r\n";

// OFFSET: 0x00CED670
// FUNCTION: fn_21368
bool CGameMode::UpdateReplayPause(bool resume) {
  if (resume == true && this->replayPauseTick != 0) {
    if (Replay::Instance().state != REPLAY_STATE_PLAYING) {
      const std::uint32_t paused = timeGetTime() - this->replayPauseTick;
      Replay::Instance().started += paused;
    }
  } else if (Replay::Instance().state == REPLAY_STATE_PLAYING) {
    this->replayPauseTick = timeGetTime();
  }

  if (this->replayPauseTick == 0) {
    Replay::Instance().RestartClock();
  }

  return resume;
}

#pragma pack(push, 1)
struct GameModeReplayPacket {
  /* 0000 */ std::uint32_t header;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ unsigned char info[0x19];
  /* 001F */ unsigned char data[0xDF];
};

struct GameModeMessageRecord {
  /* 0000 */ std::uint32_t header;
  /* 0004 */ std::uint16_t length;
  /* 0006 */ int message;
  /* 000A */ int value;
  /* 000E */ int first;
  /* 0012 */ int second;
};
#pragma pack(pop)

static_assert(sizeof(GameModeMessageRecord) == 0x16);

// OFFSET: 0x00CE8F10
// FUNCTION: fn_21344
void CGameMode::RecordWhisper(const void* info, const unsigned char* data) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

  if (Replay::Instance().header.options.recordRestricted == 0) {
    return;
  }

  GameModeReplayPacket packet;
  packet.header = ReplayUiRecordHeader(REPLAY_UI_WHISPER);
  packet.length = 0xFE;
  std::memcpy(&packet.info, info, sizeof(packet.info));
  std::memcpy(packet.data, data, sizeof(packet.data));
  Replay::Instance().Record(packet.length, &packet, REPLAY_PACKET_TIME_CURRENT, 0);
}

// OFFSET: 0x00CE8FC0
// FUNCTION: fn_21345
bool CGameMode::RecordReplayMessage(int message, int value, int first, int second) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING || message != 0x45 || value != TARGET_SELECTION_SKILL_CAPTURE) {
    return false;
  }

  GameModeMessageRecord record;
  record.header = ReplayUiRecordHeader(REPLAY_UI_MODE_MESSAGE);
  record.length = sizeof(GameModeMessageRecord);
  record.message = 0x45;
  record.value = TARGET_SELECTION_SKILL_CAPTURE;
  record.first = first;
  record.second = second;

  Replay::Instance().Record(record.length, &record, REPLAY_PACKET_TIME_CURRENT, 0);
  return true;
}

// OFFSET: 0x00CF1060
// FUNCTION: fn_21425
std::uint32_t CGameMode::StopReplayRecording() {
  if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
    Replay::Instance().SetState(REPLAY_STATE_IDLE);
    Replay::Instance().UpdateDuration();
    const std::uint32_t duration = Replay::Instance().Duration();
    Replay::Instance().CloseFile();
    return duration;
  }

  return 0;
}

// OFFSET: 0x00B857E0
// FUNCTION: fn_19327
int Replay::WriteHeader(int event) {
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

// OFFSET: 0x00B83E40
// FUNCTION: fn_19310
bool Replay::Cipher(std::uint32_t bytes, void* data) {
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

// OFFSET: 0x00B86440
// FUNCTION: fn_19329
void Replay::CachePacket(std::int16_t id, std::uint16_t size, const unsigned char* data) {
  if (0 < size && 0 <= id && id <= 3142 && data != nullptr) {
    if (this->cachedPackets[id].enabled) {
      this->cachedPackets[id].bytes.resize(size);
      this->cachedPackets[id].bytes.assign(data, data + size);
    }
  }
}

