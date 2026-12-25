#ifndef RAGNAROK_SOURCE_UI_PARTY_MINIPARTYWNDAREAMGR_H
#define RAGNAROK_SOURCE_UI_PARTY_MINIPARTYWNDAREAMGR_H

#include <cstddef>
#include <vector>
#include <windows.h>

#include "UI/Party/MiniPartyGrid.h"
#include "Utility/Singleton.h"

class CMiniPartyWndAreaMgr : public Singleton<CMiniPartyWndAreaMgr> {
public:
  /* 0004 */ RECT area;
  /* 0014 */ int columns;
  /* 0018 */ int rows;
  /* 001C */ std::vector<RECT> excluded;
  /* 0028 */ std::vector<int> available;

  // INLINED
  // INLINED
  virtual ~CMiniPartyWndAreaMgr() {
  }

  CMiniPartyWndAreaMgr();
  int FindFreeCell();
  MiniPartyGridPoint GetCellPosition(int index) const;
  int FindCell(int x, int y) const;
  void BuildAvailableCells();
};

template <>
CMiniPartyWndAreaMgr* Singleton<CMiniPartyWndAreaMgr>::s_instance;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CMiniPartyWndAreaMgr, excluded) == 0x1C);
static_assert(offsetof(CMiniPartyWndAreaMgr, available) == 0x28);
static_assert(sizeof(CMiniPartyWndAreaMgr) == 0x34);
#endif

#endif
