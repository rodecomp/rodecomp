#ifndef RAGNAROK_SOURCE_CONTENTS_SCHEDULE_SHUTDOWNSCHEDULE_H
#define RAGNAROK_SOURCE_CONTENTS_SCHEDULE_SHUTDOWNSCHEDULE_H

#include "Contents/Schedule/Schedule.h"
#include "Utility/Timestamp.h"

extern double s_shutDownNoticeSeconds[6];

class CShutDownSchedule : public CSchedule {
public:
  CShutDownSchedule(const std::uint64_t& timestamp, const std::int64_t& interval, int scheduleType);
  ~CShutDownSchedule() override;
  void Process(const std::uint64_t& now) override;
  __declspec(noinline) void UpdateNotice();

  void SetStartTime(__time32_t startTime);
  bool IsInShutdownHours() const;

  /* 0030 */ Timestamp* startTime;
  /* 0034 */ Timestamp endTime;
  /* 0038 */ int seconds;
  /* 003C */ int noticeIndex;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CShutDownSchedule) == 0x40);
static_assert(offsetof(CShutDownSchedule, seconds) == 0x38);
static_assert(offsetof(CShutDownSchedule, noticeIndex) == 0x3C);
#endif

#endif
