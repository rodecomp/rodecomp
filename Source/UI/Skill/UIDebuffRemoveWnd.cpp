#include "UI/Skill/UIDebuffRemoveWnd.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "UI/Window/UIEnums.h"

#include <cstdint>

namespace {
#pragma pack(push, 1)
struct DebuffRemovePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::int16_t unknown_0002;
};
#pragma pack(pop)
}

// OFFSET: 0x0094D260
// FUNCTION: fn_12903
void UIDebuffRemoveWnd::Paint() {
  this->DrawTitleBar(false, "", 0);
  this->DrawPanelBackground(17, 0, "");
}

// OFFSET: 0x0094EE60
// FUNCTION: fn_12917
void UIDebuffRemoveWnd::OnLBtnDown(int x, int y) {
}

// OFFSET: 0x0094EF00
// FUNCTION: fn_12922
void UIDebuffRemoveWnd::OnLBtnUp(int x, int y) {
}

// OFFSET: 0x0094F030
// FUNCTION: fn_12928
void UIDebuffRemoveWnd::OnMouseMove(int x, int y) {
}

// OFFSET: 0x00950400
// FUNCTION: fn_12940
int UIDebuffRemoveWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  if (a == ID_OK) {
    DebuffRemovePacket packet = {0xC2A};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  }

  return 0;
}

// OFFSET: 0x00946970
// FUNCTION: fn_12848
UIDebuffRemoveWnd::UIDebuffRemoveWnd()
    : UIFrameWnd(0), m_button(nullptr) {
}

// OFFSET: 0x009476B0
// FUNCTION: fn_51299
UIDebuffRemoveWnd::~UIDebuffRemoveWnd() = default;

