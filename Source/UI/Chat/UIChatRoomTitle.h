#ifndef RAGNAROK_SOURCE_UI_CHAT_UICHATROOMTITLE_H
#define RAGNAROK_SOURCE_UI_CHAT_UICHATROOMTITLE_H

#include "UI/Window/UIWindow.h"

#include <string>

class UIStaticText;

enum ChatRoomType : int {
  CHAT_ROOM_TYPE_PRIVATE = 0,
  CHAT_ROOM_TYPE_PUBLIC = 1,
  CHAT_ROOM_TYPE_NPC_WAITING_ROOM = 2,
  CHAT_ROOM_TYPE_PK_ZONE = 3,
};

struct ChatRoomTitleInfo {
  /* 0000 */ std::string title;
  /* 0018 */ std::string password;
  /* 0030 */ int type;
  /* 0034 */ int memberCount;
  /* 0038 */ int memberLimit;
  /* 003C */ int id;

  // OFFSET: 0x008C6DA0
  // FUNCTION: fn_11922
  ChatRoomTitleInfo() = default;
  // OFFSET: 0x00D03D40
  // FUNCTION: fn_21549
  ChatRoomTitleInfo(const ChatRoomTitleInfo& other) = default;
  // OFFSET: 0x00D05410
  // FUNCTION: fn_21565
  ChatRoomTitleInfo& operator=(const ChatRoomTitleInfo& other) = default;
  // OFFSET: 0x00850F80
  // FUNCTION: fn_10688
  ~ChatRoomTitleInfo() = default;
};

class UIChatRoomTitle : public UIWindow {
  friend class UIWindowMgr;
  friend class CGameMode;

public:
  UIChatRoomTitle();
  ~UIChatRoomTitle() override;
  void OnCreate(int width, int height) override;
  void OnLBtnDblClk(int x, int y) override;
  void Paint() override;
  void ResetCursor(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

  /* 007C */ UIStaticText* label;
  /* 0080 */ ChatRoomTitleInfo info;

protected:
  /* 00C0 */ short roomOption;
};

#endif
