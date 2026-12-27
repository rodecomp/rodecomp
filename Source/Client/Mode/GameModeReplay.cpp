#include "Client/Mode/CGameMode.h"
#include "Client/Replay/Replay.h"
#include "Client/Replay/ReplayEvent.h"
#include "Client/Mode/GameModeEnums.h"

#include <cstring>

#include <windows.h>
#include <timeapi.h>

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
