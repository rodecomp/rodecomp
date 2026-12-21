#ifndef RAGNAROK_SOURCE_UI_PARTY_UIMINIPARTYWND_H
#define RAGNAROK_SOURCE_UI_PARTY_UIMINIPARTYWND_H

#include "Contents/Messenger/MessengerMember.h"
#include "UI/Window/UIFrameWnd.h"

#include <string>
#include <vector>

class UIPcGage;
class UIMiniPartyWnd;

enum MiniPartySizeMode : int {
  MINIPARTY_SIZE_WIDE = 0,
  MINIPARTY_SIZE_COMPACT = 1,
  MINIPARTY_SIZE_MINIMAL = 2,
};

struct MiniPartyInfoEntry {
  // OFFSET: 0x00739BF0
  // FUNCTION: fn_07697
  MiniPartyInfoEntry(const char* text, int value) : text(text), value(value) {
  }

  // OFFSET: 0x0073A030
  // FUNCTION: fn_48587
  ~MiniPartyInfoEntry() = default;
  MiniPartyInfoEntry(const MiniPartyInfoEntry&) = default;
  MiniPartyInfoEntry(MiniPartyInfoEntry&&) = default;
  MiniPartyInfoEntry& operator=(const MiniPartyInfoEntry&) = default;
  MiniPartyInfoEntry& operator=(MiniPartyInfoEntry&&) = default;

  /* 0000 */ std::string text;
  /* 0018 */ int value;
};

class UIMiniPartyInfoWnd : public UIFrameWnd {
public:
  UIMiniPartyInfoWnd();
  ~UIMiniPartyInfoWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnRBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 00B4 */ std::vector<MiniPartyInfoEntry> m_entries;
  /* 00C0 */ UIPcGage* m_gauge;
  /* 00C4 */ UIMiniPartyWnd* m_owner;
};

class UIMiniPartyWnd : public UIFrameWnd {
public:
  UIMiniPartyWnd();
  __declspec(noinline) ~UIMiniPartyWnd() override;
  void OnCreate(int width, int height) override;
  void Move(int x, int y) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void SetSizeMode(int mode);
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  // INLINED
  __forceinline MessengerMember GetMemberImpl() {
    return this->m_member;
  }

  // OFFSET: 0x00740170
  // FUNCTION: fn_07728
  MessengerMember GetMember() {
    return this->m_member;
  }

  /* 00B4 */ MessengerMember m_member;
  /* 0104 */ int m_cell;
  /* 0108 */ UIWindow* m_infoWnd;
  /* 010C */ UIWindow* m_background;
  /* 0110 */ int m_sizeMode;
  /* 0114 */ std::vector<int> m_widths;
  /* 0120 */ std::string m_imageName;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(MiniPartyInfoEntry) == 28);
#endif

#endif
