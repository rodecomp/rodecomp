#include "Contents/Emblems/EmblemDataMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/PacketId.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Async/AsyncDiagnostic.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"

#include "Resource/MSGSTRINGID.h"
#include <json/reader.h>
#include <json/value.h>

namespace {
  enum EmblemUploadResult : int {
    EMBLEM_UPLOAD_SUCCESS = 1,
    EMBLEM_UPLOAD_UNKNOWN_2 = 2,
    EMBLEM_UPLOAD_UNKNOWN_3 = 3,
    EMBLEM_UPLOAD_UNKNOWN_4 = 4,
  };

#pragma pack(push, 1)
  struct EmblemVersionPacket {
    short id;
    std::uint32_t guildId;
    std::int32_t version;
  };
#pragma pack(pop)
  static_assert(sizeof(EmblemVersionPacket) == 10);

}

// OFFSET: 0x005EBAD0
// FUNCTION: fn_03976
void CEmblemDataMgr::CompleteUpload(AsyncDiagnostic diagnostic, std::string response, std::uint32_t guildId) {
  if (!std::get<0>(diagnostic)) {
    return;
  }

  Json::Value root;
  Json::Reader reader;

  if (!reader.parse(response.c_str(), root, true)) {
    return;
  }

  switch (root[(OBFUSCATE_DECRYPT_BYTES(0xC52FB5FBB94FF917ULL, 5, {0x43, 0x80, 0x3F, 0xDC, 0xFB}))].asInt()) {
  case EMBLEM_UPLOAD_SUCCESS: {
    const int version = root[(OBFUSCATE_DECRYPT_BYTES(0x812BE72BCD5707B7ULL, 8, {0xC1, 0x62, 0x25, 0xBE, 0x42, 0x88, 0x45, 0x81}))].asInt();
    EmblemVersionPacket packet;
    packet.id = ID_CZ_REQ_ADD_NEW_EMBLEM;
    packet.guildId = guildId;
    packet.version = version;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    break;
  }
  case EMBLEM_UPLOAD_UNKNOWN_2:
  case EMBLEM_UPLOAD_UNKNOWN_3:
  case EMBLEM_UPLOAD_UNKNOWN_4: {
    g_windowMgr.Confirm(LookupMessage(MSI_EMBLEM_UPLOAD_FAILED_BUSY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    break;
  }
  default:
    break;
  }

  this->m_uploading = false;
}
