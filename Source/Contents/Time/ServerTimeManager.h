#ifndef RAGNAROK_SOURCE_CONTENTS_TIME_SERVERTIMEMANAGER_H
#define RAGNAROK_SOURCE_CONTENTS_TIME_SERVERTIMEMANAGER_H

#include "Utility/Singleton.h"

#include <chrono>
#include <cstddef>
#include <ctime>
#include <string>

enum ServerTimeUnit : int {
  SERVER_TIME_NANOSECONDS = 0,
  SERVER_TIME_MICROSECONDS = 1,
  SERVER_TIME_MILLISECONDS = 2,
  SERVER_TIME_SECONDS = 3,
};

// VTABLE: vt_00057
class ServerTimeManager : public Singleton<ServerTimeManager> {
public:
  /* 0008 */ std::chrono::system_clock::time_point now;
  /* 0010 */ std::chrono::seconds offset;
  /* 0018 */ int year;
  /* 001C */ int month;
  /* 0020 */ int day;
  /* 0024 */ int hour;
  /* 0028 */ int minute;
  /* 002C */ int second;

  ServerTimeManager();
  ~ServerTimeManager() override;

  void Initialize();
  int GetDay() const;
  int GetHour() const;
  int GetMinute() const;
  int GetMonth() const;
  int GetSecond() const;
  int GetYear() const;
  std::chrono::system_clock::duration* GetAbsoluteTimeSinceEpoch(std::chrono::system_clock::duration* out);
  std::chrono::system_clock::time_point* GetCurrentTime(std::chrono::system_clock::time_point* out);
  std::chrono::system_clock::duration* GetAbsoluteTimeAfter(std::chrono::system_clock::duration* out, const std::chrono::milliseconds& after);
  void FormatDateTime(std::string* out);
  void AddOffset(const std::chrono::seconds& seconds, const std::chrono::minutes& minutes, const std::chrono::hours& hours);
  bool GetLocalTime(std::tm* out) const;
  std::chrono::system_clock::duration Absolute(const std::chrono::system_clock::duration& value) const;
  std::chrono::system_clock::duration GetDifference(const std::chrono::system_clock::time_point& time, int unit);
  void Reset();
  void Update();
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(ServerTimeManager, now) == 0x8);
static_assert(offsetof(ServerTimeManager, offset) == 0x10);
static_assert(offsetof(ServerTimeManager, second) == 0x2C);
static_assert(sizeof(ServerTimeManager) == 0x30);
#endif

#endif
