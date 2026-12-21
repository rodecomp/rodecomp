#ifndef RAGNAROK_SOURCE_CONTENTS_REPUTE_REPUTERECORDS_H
#define RAGNAROK_SOURCE_CONTENTS_REPUTE_REPUTERECORDS_H

#include <string>
#include <vector>

struct ReputeGroupRecord {
  ReputeGroupRecord() = default;
  ReputeGroupRecord(const ReputeGroupRecord&) = default;
  ReputeGroupRecord(ReputeGroupRecord&&) = default;
  ReputeGroupRecord& operator=(const ReputeGroupRecord&) = default;
  ReputeGroupRecord& operator=(ReputeGroupRecord&&) = default;
  // OFFSET: 0x0051A6D0
  // FUNCTION: fn_46601
  ~ReputeGroupRecord() = default;

  /* 0000 */ std::string id;
  /* 0018 */ std::string name;
  /* 0030 */ std::vector<int> reputes;
};

struct ReputeInfoRecord {
  ReputeInfoRecord() = default;
  ReputeInfoRecord(const ReputeInfoRecord&) = default;
  ReputeInfoRecord(ReputeInfoRecord&&) = default;
  ReputeInfoRecord& operator=(const ReputeInfoRecord&) = default;
  ReputeInfoRecord& operator=(ReputeInfoRecord&&) = default;
  // OFFSET: 0x0051A740
  // FUNCTION: fn_46602
  ~ReputeInfoRecord() = default;

  /* 0000 */ std::string name;
  /* 0018 */ int maxPointPositive;
  /* 001C */ int maxPointNegative;
  /* 0020 */ std::string invisible;
};

#if defined(_WIN32) && !defined(_WIN64)
#include <cstddef>
static_assert(sizeof(ReputeGroupRecord) == 0x3C);
static_assert(sizeof(ReputeInfoRecord) == 0x38);
#endif

#endif
