#ifndef RAGNAROK_SOURCE_RESOURCE_RESOURCE_H
#define RAGNAROK_SOURCE_RESOURCE_RESOURCE_H

#include "Archive/PakName.h"

#include <cstddef>
#include <cstdint>

class CRenderSystemBase;

class CRes {
public:
  CRes();
  virtual ~CRes();
  virtual bool LoadFromBuffer(int argument1, int argument2, int argument3);
  virtual void OnProcess();
  virtual bool IsTransient();
  virtual CRes* Create() = 0;
  virtual bool Load(const char* name) = 0;
  virtual void Unload();
  virtual void MissingFile(const char* name);
  std::uint32_t Lock();
  std::uint32_t Unlock();
  const char* GetName();
  void SetName(const char* name, int type);
  void Touch();

  /* 0004 */ std::uint32_t references;
  /* 0008 */ std::uint32_t lastUse;
  /* 000C */ int type;
  /* 0010 */ myGPack::PakName name;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CRes) == 272);
#endif

// OFFSET: 0x007467C0
// FUNCTION: fn_07777
inline CRes::~CRes() {
}

#endif
