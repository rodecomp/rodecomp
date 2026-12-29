#include "Utility/Timestamp.h"
#include <ctime>

// OFFSET: 0x00AE8110
// FUNCTION: fn_52238
Timestamp::Timestamp(int year, int month, int day, int hour, int minute, int second, int daylight) {
  std::tm local{};
  local.tm_sec = second;
  local.tm_min = minute;
  local.tm_hour = hour;
  local.tm_mday = day;
  local.tm_mon = month - 1;
  local.tm_year = year - 1900;
  local.tm_isdst = daylight;
  this->seconds = _mktime32(&local);
}

// OFFSET: 0x00AE8180
// FUNCTION: fn_18082
Timestamp::Timestamp(__time32_t value) : seconds(value) {
}

// OFFSET: 0x00AE8190
// FUNCTION: fn_18083
Timestamp::Timestamp() : seconds(0) {
}

// OFFSET: 0x00AE81A0
// FUNCTION: fn_18084
Timestamp::~Timestamp() {
}

// OFFSET: 0x00AE81B0
// FUNCTION: fn_18085
TIMESTAMP_STRUCT Timestamp::ToSqlTimestamp() {
  TIMESTAMP_STRUCT result{};
  if (this->seconds < 0) {
    this->seconds = 0;
  }

  const std::tm local = *_localtime32(&this->seconds);
  result.fraction = 0;
  result.year = static_cast<SQLSMALLINT>(local.tm_year + 1900);
  result.month = static_cast<SQLUSMALLINT>(local.tm_mon + 1);
  result.day = static_cast<SQLUSMALLINT>(local.tm_mday);
  result.hour = static_cast<SQLUSMALLINT>(local.tm_hour);
  result.minute = static_cast<SQLUSMALLINT>(local.tm_min);
  result.second = static_cast<SQLUSMALLINT>(local.tm_sec);
  return result;
}

// OFFSET: 0x00AE8250
// FUNCTION: fn_52101
void Timestamp::Add(int days, int hours, int minutes) {
  std::tm* local = _localtime32(&this->seconds);
  local->tm_mday += days;
  local->tm_hour += hours;
  local->tm_min += minutes;
  this->seconds = _mktime32(local);
}

// OFFSET: 0x00AE8280
// FUNCTION: fn_18086
int Timestamp::IsBefore(__time32_t other) const {
  return _difftime32(this->seconds, other) < 0.0;
}

// OFFSET: 0x00AE82B0
// FUNCTION: fn_18087
int Timestamp::IsBeforeNow() const {
  __time32_t now;
  _time32(&now);
  return _difftime32(this->seconds, now) < 0.0;
}

// OFFSET: 0x00AE82F0
// FUNCTION: fn_18088
int Timestamp::Day() const {
  return _localtime32(&this->seconds)->tm_mday;
}

// OFFSET: 0x00AE8300
// FUNCTION: fn_18089
int Timestamp::Hour() const {
  return _localtime32(&this->seconds)->tm_hour;
}

// OFFSET: 0x00AE8310
// FUNCTION: fn_18090
int Timestamp::Minute() const {
  return _localtime32(&this->seconds)->tm_min;
}

// OFFSET: 0x00AE8320
// FUNCTION: fn_18091
int Timestamp::Month() const {
  return _localtime32(&this->seconds)->tm_mon + 1;
}

// OFFSET: 0x00AE8330
// FUNCTION: fn_52102
void Timestamp::SetNow() {
  __time32_t now;
  this->seconds = _time32(&now);
}

// OFFSET: 0x00AE8350
// FUNCTION: fn_18092
int Timestamp::Second() const {
  return _localtime32(&this->seconds)->tm_sec;
}

// OFFSET: 0x00AE8360
// FUNCTION: fn_52105
void Timestamp::GetDate(short* year, short* month, short* day, short* hour) const {
  const std::tm* local = _localtime32(&this->seconds);
  *year = static_cast<short>(local->tm_year + 1900);
  *month = static_cast<short>(local->tm_mon + 1);
  *day = static_cast<short>(local->tm_mday);
  *hour = static_cast<short>(local->tm_hour);
}

// OFFSET: 0x00AE83B0
// FUNCTION: fn_18093
int Timestamp::Year() const {
  return _localtime32(&this->seconds)->tm_year + 1900;
}

// OFFSET: 0x00AE83D0
// FUNCTION: fn_18094
__time32_t Timestamp::SetDate(short year, short month, short day, short hour) {
  std::tm local{};
  local.tm_hour = hour;
  local.tm_mday = day;
  local.tm_mon = month - 1;
  local.tm_year = year - 1900;
  local.tm_isdst = 0;
  local.tm_sec = 0;
  local.tm_min = 0;
  this->seconds = _mktime32(&local);
  return this->seconds;
}

// OFFSET: 0x00AE8450
// FUNCTION: fn_18095
void Timestamp::Set(__time32_t value) {
  this->seconds = value;
}
