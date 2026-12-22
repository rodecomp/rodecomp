#include "Contents/Time/ServerTimeManager.h"

#include <windows.h>

#undef GetCurrentTime

#include <cstdlib>
#include <cstring>
#include <ctime>

// OFFSET: 0x0053E4A0
// FUNCTION: fn_49220
ServerTimeManager::ServerTimeManager()
    : now(std::chrono::system_clock::now()), offset(0), year(0), month(0), day(0), hour(0), minute(0), second(0) {
}

// OFFSET: 0x0053E4F0
// FUNCTION: fn_01685
void ServerTimeManager::Initialize() {
}

// OFFSET: 0x0053E500
// FUNCTION: fn_01686
ServerTimeManager::~ServerTimeManager() {
}

// OFFSET: 0x0053E560
// FUNCTION: fn_52189
void ServerTimeManager::AddOffset(const std::chrono::seconds& seconds, const std::chrono::minutes& minutes, const std::chrono::hours& hours) {
  this->offset += seconds + minutes + hours;
  this->now += this->offset;

  const std::time_t time = std::chrono::system_clock::to_time_t(this->now);
  std::tm local;
  if (localtime_s(&local, &time) == 0) {
    this->year = local.tm_year + 1900;
    this->month = local.tm_mon + 1;
    this->day = local.tm_mday;
    this->hour = local.tm_hour;
    this->minute = local.tm_min;
    this->second = local.tm_sec;
  }
}

// OFFSET: 0x0053E630
// FUNCTION: fn_52191
bool ServerTimeManager::GetLocalTime(std::tm* out) const {
  const std::time_t time = std::chrono::system_clock::to_time_t(this->now);
  return localtime_s(out, &time) == 0;
}

// OFFSET: 0x0053E670
// FUNCTION: fn_52194
std::chrono::system_clock::duration ServerTimeManager::Absolute(const std::chrono::system_clock::duration& value) const {
  return std::chrono::system_clock::duration(std::abs(value.count()));
}

// OFFSET: 0x0053E6A0
// FUNCTION: fn_01689
int ServerTimeManager::GetDay() const {
  return this->day;
}

// OFFSET: 0x0053E6B0
// FUNCTION: fn_01690
int ServerTimeManager::GetHour() const {
  return this->hour;
}

// OFFSET: 0x0053E6C0
// FUNCTION: fn_01691
int ServerTimeManager::GetMinute() const {
  return this->minute;
}

// OFFSET: 0x0053E6D0
// FUNCTION: fn_01692
int ServerTimeManager::GetMonth() const {
  return this->month;
}

// OFFSET: 0x0053E6E0
// FUNCTION: fn_01693
int ServerTimeManager::GetSecond() const {
  return this->second;
}

// OFFSET: 0x0053E840
// FUNCTION: fn_01694
int ServerTimeManager::GetYear() const {
  return this->year;
}

// OFFSET: 0x0053E6F0
// FUNCTION: fn_46672
std::chrono::system_clock::duration* ServerTimeManager::GetAbsoluteTimeSinceEpoch(std::chrono::system_clock::duration* out) {
  this->Update();
  *out = std::chrono::system_clock::duration(std::abs(this->now.time_since_epoch().count()));
  return out;
}

// OFFSET: 0x0053E720
// FUNCTION: fn_46674
std::chrono::system_clock::time_point* ServerTimeManager::GetCurrentTime(std::chrono::system_clock::time_point* out) {
  this->Update();
  *out = this->now;
  return out;
}

// OFFSET: 0x0053E740
// FUNCTION: fn_52195
std::chrono::system_clock::duration ServerTimeManager::GetDifference(const std::chrono::system_clock::time_point& time, int unit) {
  this->Update();
  const std::chrono::system_clock::time_point current = this->now;
  const std::chrono::system_clock::time_point target = time;
  switch (unit) {
  case SERVER_TIME_NANOSECONDS:
    return std::chrono::system_clock::duration(std::abs((target - current).count()) * 100);
  case SERVER_TIME_MICROSECONDS:
    return std::chrono::system_clock::duration(std::abs((target - current).count()) / 10);
  case SERVER_TIME_MILLISECONDS:
    return std::chrono::system_clock::duration(std::abs((target - current).count()) / 10000);
  case SERVER_TIME_SECONDS:
    return std::chrono::system_clock::duration(std::abs((target - current).count()) / 10000000);
  default:
    return std::chrono::system_clock::duration(std::abs((target - current).count()));
  }
}

// OFFSET: 0x0053E850
// FUNCTION: fn_46675
std::chrono::system_clock::duration* ServerTimeManager::GetAbsoluteTimeAfter(std::chrono::system_clock::duration* out, const std::chrono::milliseconds& after) {
  this->Update();
  const auto ticks = this->now.time_since_epoch() + std::chrono::duration_cast<std::chrono::system_clock::duration>(after);
  *out = std::chrono::system_clock::duration(std::abs(ticks.count()));
  return out;
}

// OFFSET: 0x0053E8A0
// FUNCTION: fn_46678
void ServerTimeManager::FormatDateTime(std::string* out) {
  char buffer[1024];
  wsprintfA(buffer, "%04d/%02d/%02d %02d:%02d:%02d", this->year, this->month, this->day, this->hour, this->minute, this->second);
  out->assign(buffer, std::strlen(buffer));
}

// OFFSET: 0x0053E910
// FUNCTION: fn_01695
void ServerTimeManager::Reset() {
  this->offset = std::chrono::seconds::zero();
  this->Update();
}

// OFFSET: 0x0053E930
// FUNCTION: fn_01696
__declspec(noinline) void ServerTimeManager::Update() {
  this->now = std::chrono::system_clock::now();
  this->now += this->offset;

  const std::time_t seconds = std::chrono::system_clock::to_time_t(this->now);
  std::tm local;
  if (localtime_s(&local, &seconds) == 0) {
    this->year = local.tm_year + 1900;
    this->month = local.tm_mon + 1;
    this->day = local.tm_mday;
    this->hour = local.tm_hour;
    this->minute = local.tm_min;
    this->second = local.tm_sec;
  }
}
