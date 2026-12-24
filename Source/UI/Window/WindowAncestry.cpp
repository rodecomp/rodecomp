#include "UI/Window/UIEnums.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Replay/Replay.h"
#include "Client/Replay/ReplayEvent.h"
#include "Client/Replay/ReplayRecordOption.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Lists/UIDropDownBox.h"

// OFFSET: 0x00A81C90
// FUNCTION: fn_16985
bool UIWindow::IsDescendantOf(const UIWindow* ancestor) const {
  for (const UIWindow* node = this->parent; node; node = node->parent) {
    if (node == ancestor) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00AA8F30
// FUNCTION: fn_17250
void UIWindowMgr::ClearPreviousMouseWnd() {
  this->previousMouseWnd = nullptr;
}

// OFFSET: 0x00AA8110
// FUNCTION: fn_17241
void UIWindowMgr::CloseWindowExcept251(int id) {
  if (id != 251) {
    this->CloseWindow(id);
  }
}

// OFFSET: 0x00AA8A90
// FUNCTION: fn_17246
void UIWindowMgr::RecordWindowPacket(int argument) {
  if (Replay::Instance().state == REPLAY_STATE_RECORDING &&
      Replay::Instance().header.options.Get(ReplayRecordOption::Item) &&
      Replay::Instance().header.options.Get(ReplayRecordOption::BasicInfo) &&
      Replay::Instance().header.options.Get(ReplayRecordOption::Status)) {
#pragma pack(push, 1)
    struct {
      std::uint32_t header;
      std::uint16_t length;
      std::uint32_t value;
    } packet;
#pragma pack(pop)
    static_assert(sizeof(packet) == 10);
    packet.header = ReplayUiRecordHeader(REPLAY_UI_OPEN_WINDOW);
    packet.length = 10;
    packet.value = static_cast<std::uint32_t>(argument);
    Replay::Instance().Record(packet.length, &packet, REPLAY_PACKET_TIME_CURRENT, 0);
  }
}

// OFFSET: 0x00AA8F40
// FUNCTION: fn_17251
void UIWindowMgr::Nullsub370() {
}

// OFFSET: 0x00A7AA30
// FUNCTION: fn_16924
void UIWindow::PropagateMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (this != sender && !this->SendMsg(sender, message, argument1, argument2, argument3, argument4)) {
    for (UIWindow* child : this->m_children) {
      child->PropagateMsg(sender, message, argument1, argument2, argument3, argument4);
    }
  }
}

// OFFSET: 0x00A81D70
// FUNCTION: fn_16989
void UIWindow::BroadcastMsg4() {
  this->SendMsg(nullptr, UM_PAGEDOWNPUSH, 0, 0, 0, 0);
  for (std::list<UIWindow*>::iterator it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    if (*it) {
      (*it)->SendMsg(nullptr, UM_PAGEDOWNPUSH, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00A81DC0
// FUNCTION: fn_16990
void UIWindow::BroadcastMsg3() {
  this->SendMsg(nullptr, UM_PAGEUPPUSH, 0, 0, 0, 0);
  for (std::list<UIWindow*>::iterator it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    if (*it) {
      (*it)->SendMsg(nullptr, UM_PAGEUPPUSH, 0, 0, 0, 0);
    }
  }
}
