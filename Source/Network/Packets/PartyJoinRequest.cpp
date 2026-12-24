#include "Client/Mode/CGameMode.h"
#include "Network/Packets/PartyJoinPacket.h"
#include "UI/Party/UIRequestJoinPartyMgr.h"

#include <cstring>

// OFFSET: 0x00D3BCE0
// FUNCTION: fn_21789
void CGameMode::ReceivePartyMasterJoinRequest(const unsigned char* data) {
  const auto* request = reinterpret_cast<const PACKET_ZC_PARTY_REQ_MASTER_TO_JOIN*>(data);
  char name[25];
  std::strncpy(name, request->name, 24);
  name[24] = '\0';

  g_requestJoinPartyMgr->Add(request->accountId, request->characterId, name, request->level, request->job);
}
