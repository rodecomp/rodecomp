#include <algorithm>
#include "UI/Text/UIStaticText.h"
#include "Security/SecondPwdRandom.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Client/Session/Session.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/CMode.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Network/Packets/NoticeEnums.h"
#include "Render/Renderer.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Replay/Replay.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "File/ShortcutFilename.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/WindowManagerWindows.h"

#include "Resource/MSGSTRINGID.h"
#include <cstring>
#include <format>

namespace {
  // INLINED
  void SetExchangeName(CGameMode* mode, std::string name) {
    mode->exchangeName = name;
  }
}

// OFFSET: 0x008FA8C0
// FUNCTION: fn_12343
int UIExchangeAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO:
    this->saved = reinterpret_cast<ExchangeAcceptWndInfo*>(a);
    if (!this->saved->IsValid()) {
      this->saved->Reset();
    }
    this->Move(this->saved->x, this->saved->y);
    return 0;
  case UM_SET_EXCHANGE_CHAR_NAME: {
    std::string text = "(";
    text += reinterpret_cast<const char*>(a);
    text += ")";
    text += LookupMessage(MSI_SUGGEST_DEAL);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 138, 0, 0);
    const std::string code = std::format("C-Code : {}     {}{}",
                                         g_session.ShortcutFilename(static_cast<std::uint32_t>(b)), g_serviceType == ServiceBrazil ? "Nv." : "Lv.", c);
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(code.c_str()), 138, 0, 0);
    return 0;
  }
  case UM_COMMAND:
    this->RecordResponse(a, b, c, d);
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_EXCHANGEACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_ACK_EXCHANGE_ITEM, TRADE_ACK_ACCEPT, 0, 0, 0);
      return 0;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_EXCHANGEACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_ACK_EXCHANGE_ITEM, TRADE_ACK_CANCEL, 0, 0, 0);
      return 0;
    }
    break;
  case UM_REPLAY_FRAMED_DATA: {
    const auto* bytes = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes);
    unsigned offset = 6;
    if (REPLAY_CHUNK_EXCHANGE_ACCEPT_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes + offset);
      offset += 6;
      switch (header.id) {
      case REPLAY_CHUNK_EXCHANGE_ACCEPT_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_EXCHANGE_ACCEPT_TEXT: {
        char text[260] = {};
        std::memcpy(text, bytes + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_SET_EXCHANGE_CHAR_NAME, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
        const std::string name = text;
        CGameMode* mode = g_modeMgr.GetGameMode();
        SetExchangeName(mode, name);
        break;
      }
      default:
        offset += header.bytes;
        break;
      }
    }
    break;
  }
  default:
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x00909EC0
// FUNCTION: fn_12405
void UIExchangeAcceptWnd::StoreInfo() {
  if (this->saved) {
    this->saved->x = this->geometry.x;
    this->saved->y = this->geometry.y;
    this->saved->width = this->geometry.width;
    this->saved->height = this->geometry.height;
  }
}
