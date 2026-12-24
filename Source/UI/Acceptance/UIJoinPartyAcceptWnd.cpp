#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Client/Mode/CMode.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Replay/Replay.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/WindowManagerWindows.h"

#include "Resource/MSGSTRINGID.h"
#include <cstring>

// OFFSET: 0x008FE780
// FUNCTION: fn_12353
int UIJoinPartyAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    this->RecordResponse(a, b, c, d);

    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_JOINPARTYACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_GROUP, this->identity, 1, 0, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_JOINPARTYACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_GROUP, this->identity, 0, 0, 0);
      break;
    }
    break;

  case UM_SET_JOIN_PARTY_MSG: {
    this->identity = static_cast<std::uint32_t>(a);
    std::string text = "(";
    text += reinterpret_cast<const char*>(b);
    text += ")";
    text += LookupMessage(MSI_SUGGEST_JOIN_PARTY);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    break;
  }

  case UM_REPLAY_FRAMED_DATA: {
    const auto* bytes = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes);
    unsigned int offset = sizeof(ReplayTaggedRecordHeader);
    if (REPLAY_CHUNK_JOIN_PARTY_ACCEPT_BEGIN != header.id) {
      break;
    }

    bool scanning = true;
    while (scanning && static_cast<unsigned int>(b) > offset) {
      header = *reinterpret_cast<const ReplayTaggedRecordHeader*>(bytes + offset);
      offset += sizeof(ReplayTaggedRecordHeader);
      switch (header.id) {
      case REPLAY_CHUNK_JOIN_PARTY_ACCEPT_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_JOIN_PARTY_ACCEPT_TEXT: {
        char text[260] = {};
        std::memcpy(text, bytes + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_SET_JOIN_PARTY_MSG, 0, reinterpret_cast<std::intptr_t>(text), 0, 0);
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
