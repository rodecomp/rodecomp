#ifndef RAGNAROK_SOURCE_CONTENTS_SCHEDULE_CHECKGDISCHEDULE_H
#define RAGNAROK_SOURCE_CONTENTS_SCHEDULE_CHECKGDISCHEDULE_H

#include "Contents/Schedule/Schedule.h"

class CCheckGDISchedule : public CSchedule {
public:
  CCheckGDISchedule(const std::uint64_t& timestamp, const std::int64_t& interval, int scheduleType);
  ~CCheckGDISchedule() override;
  void Process(const std::uint64_t& now) override;
  bool CheckTextOut();
  bool IsTampered();
  void Punish();
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CCheckGDISchedule) == 0x30);
#endif

#endif
