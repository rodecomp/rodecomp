#ifndef RAGNAROK_SOURCE_UTILITY_HASH_GGHASHMGR_H
#define RAGNAROK_SOURCE_UTILITY_HASH_GGHASHMGR_H

#include "Utility/Hash/GGHash.h"

#include <windows.h>

// VTABLE: vt_00504
class CGGHashMgr {
public:
  CGGHashMgr();
  virtual ~CGGHashMgr();

  static bool Create();
  static void Destroy();

  bool IsValid();
  bool VerifyList();
  void DestroyHash();
  bool VerifyFile(const char* filename);
  bool VerifyBuffer(const char* name, const unsigned char* buf, unsigned int size);
  void VerifyPendingFiles();
  bool Init();

  /* 0004 */ bool m_initialized;
  /* 0008 */ CGGHash* m_hash;
  /* 000C */ CRITICAL_SECTION m_lock;
};

extern CGGHashMgr* g_ggHashMgr;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CGGHashMgr) == 0x24);
#endif

#endif
