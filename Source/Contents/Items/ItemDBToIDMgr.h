#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMDBTOIDMGR_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMDBTOIDMGR_H

#include "Script/LuaInstance.h"
#include "Utility/Singleton.h"

#include <string>

class CItemDBToIDMgr : public Singleton<CItemDBToIDMgr> {
public:
  __declspec(noinline) CItemDBToIDMgr();
  virtual ~CItemDBToIDMgr();

  static CItemDBToIDMgr* GetInstance();

  void Init();
  bool Load();
  int GetItemID(std::string itemDBName);

protected:
  /* 0004 */ CLuaInstance m_lua;
};

extern CItemDBToIDMgr* g_itemDbToIdMgr;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CItemDBToIDMgr) == 12);
#endif

#endif
