#ifndef RAGNAROK_SOURCE_CONTENTS_TABLES_TABLEMNG_H
#define RAGNAROK_SOURCE_CONTENTS_TABLES_TABLEMNG_H

#include "Contents/EntryQueue/EntryQueueMgr.h"

#include <map>

// VTABLE: vt_01823
class CTableMng {
public:
  CTableMng();
  virtual ~CTableMng();

  void ResetTables();
  EntryQueueInfo* GetEntryQueueInfo(unsigned int id);
  bool Init();
  bool ReadEntryQueueBinary();
  void Clear();
  bool AddEntryQueueInfo(unsigned int id, EntryQueueInfo* info);
  void Release();
  bool ReadEntryQueue();
  bool ReadEntryQueueFromXls();
  bool ReadEntryQueueXls(void* excel);
  bool WriteEntryQueue();
  bool WriteEntryQueueXls();

  /* 0004 */ std::map<unsigned int, EntryQueueInfo*> m_entryQueue;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(EntryQueueInfo) == 0x738);
static_assert(sizeof(CTableMng) == 0xC);
#endif

#endif
