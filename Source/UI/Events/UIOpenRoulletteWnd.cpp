#include "UI/Events/UIOpenRoulletteWnd.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIEnums.h"

#include <cstdint>

namespace {
#pragma pack(push, 1)
struct PACKET_CZ_REQ_OPEN_ROULETTE {
  /* 0000 */ std::int16_t id;
};
#pragma pack(pop)
}

// OFFSET: 0x0094F1C0
// FUNCTION: fn_12933
void UIOpenRoulletteWnd::OnProcess() {
}

// OFFSET: 0x0094C4E0
// FUNCTION: fn_12897
void UIOpenRoulletteWnd::OnCreate(int width, int height) {
  auto* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\roullette\\RoulletteIcon.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\roullette\\RoulletteIcon.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\roullette\\RoulletteIcon.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->SetId(ID_STATUS);
  this->AddChild(button);
}

// OFFSET: 0x0094D900
// FUNCTION: fn_12910
void UIOpenRoulletteWnd::Paint() {
}

// OFFSET: 0x00950B60
// FUNCTION: fn_12946
int UIOpenRoulletteWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return this->UIWindow::SendMsg(sender, message, a, b, c, d);
  }

  if (a == ID_STATUS && g_windowMgr.roulletteWnd == nullptr) {
    PACKET_CZ_REQ_OPEN_ROULETTE packet;
    packet.id = ID_CZ_REQ_OPEN_ROULETTE;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  }

  return 0;
}

// OFFSET: 0x00946E40
// FUNCTION: fn_12854
UIOpenRoulletteWnd::UIOpenRoulletteWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x009479C0
// FUNCTION: fn_51255
UIOpenRoulletteWnd::~UIOpenRoulletteWnd() = default;
