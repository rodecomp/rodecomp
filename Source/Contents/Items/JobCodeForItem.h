#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_JOBCODEFORITEM_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_JOBCODEFORITEM_H

#include "Contents/Jobs/JobId.h"
#include "Utility/Singleton.h"

#include <map>
#include <set>

enum ItemJobCode : unsigned long {
  JOB_CODE_ALL_EXCEPT_NOVICE = 0xFFFFE,
  JOB_CODE_ALL = 0xFFFFF,
};

class CJobCodeForItem : public Singleton<CJobCodeForItem> {
public:
  /* 0004 */ std::map<unsigned int, std::set<JobId>> m_jobGroups;
  /* 000C */ std::map<unsigned long, std::set<JobId>> m_jobCodes;

  // OFFSET: 0x00662B70
  // FUNCTION: fn_51226
  ~CJobCodeForItem() override {}

  template <typename... Groups>
  void AddJobCodeFromGroups(unsigned long code, Groups... groups);
  template <typename... Jobs>
  void AddJobCode(unsigned long code, Jobs... jobs);
  template <typename... Jobs>
  void AddJobGroup(unsigned int group, Jobs... jobs);

  void InitJobGroups();
  void InitJobCodes();
  void Init();
  bool IsArcherOrThief(JobId job);
  bool IsJobAllowed(JobId job, unsigned long code);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CJobCodeForItem) == 0x14);
#endif

#endif
