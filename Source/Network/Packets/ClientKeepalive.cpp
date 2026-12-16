#include "Client/Mode/CLoginMode.h"
#include "Client/Session/Session.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"

#include <timeapi.h>

namespace {
#pragma pack(push, 1)
  struct KeepalivePacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ std::uint32_t accountId;
  };
#pragma pack(pop)
  static_assert(sizeof(KeepalivePacket) == 6);
}

// OFFSET: 0x00D8D960
// FUNCTION: fn_22268
void CLoginMode::SendKeepalive() {
  if (this->cursorType != LOGIN_STATE_SELECT_CHARACTER && this->cursorType != LOGIN_STATE_CREATE_CHARACTER &&
      this->cursorType != LOGIN_STATE_REQUEST_DELETE_CHARACTER && this->cursorType != LOGIN_STATE_SELECT_UNION_CHARACTER) {
    return;
  }

  if (timeGetTime() > this->nextKeepaliveTime) {
    this->nextKeepaliveTime = timeGetTime() + 12000;

    KeepalivePacket packet;
    packet.id = ID_CZ_PING;
    packet.accountId = g_session.m_aid;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  }
}

// OFFSET: 0x00D8D9E0
// FUNCTION: fn_22269
void CSession::ClearAchievements() {
  this->achievements.clear();
  this->achievementLevel = 0;
  this->achievementCompleted = 0;
  this->achievementTotal = 0;
  this->jobTitles.clear();
  this->achievementScore = 0;
  this->achievementIds.clear();
  this->jobTitle = 0;
  this->trackedAchievements.clear();
}

// OFFSET: 0x00D8E1D0
// FUNCTION: fn_22270
int GetClientType() {
  if (g_serviceMode != ServerSakray) {
    if (g_serviceMode != ServerPk) {
      switch (g_serviceType) {
      case ServiceAmerica:
        return 1;
      case ServiceJapan:
        return 3;
      case ServiceChina:
        return 4;
      case ServiceTaiwan:
        return 5;
      case ServiceThai:
        return 7;
      case ServiceIndonesia:
        return 12;
      case ServicePhilippine:
        return 15;
      case ServiceMalaysia:
        return 16;
      case ServiceSingapore:
        return 17;
      case ServiceGermany:
        return 20;
      case ServiceIndia:
        return 21;
      case ServiceBrazil:
        return 22;
      case ServiceAustralia:
        return 23;
      case ServiceRussia:
        return 25;
      case ServiceVietnam:
        return 26;
      case ServiceChile:
        return 30;
      case ServiceFrance:
        return 31;
      case ServiceUae:
        return 35;
      case ServiceEu:
        return 36;
      default:
        return 0;
      }
    }
    switch (g_serviceType) {
    case ServicePhilippine:
      return 27;
    case ServiceJapan:
      return 28;
    case ServiceThai:
      return 29;
    case ServiceVietnam:
      return 32;
    case ServiceIndonesia:
      return 34;
    default:
      return 0;
    }
  }
  switch (g_serviceType) {
  case ServiceAmerica:
    return 14;
  case ServiceJapan:
    return 9;
  case ServiceChina:
    return 4;
  case ServiceTaiwan:
    return 5;
  case ServiceThai:
    return 7;
  case ServiceIndonesia:
    return 13;
  case ServicePhilippine:
    return 18;
  case ServiceMalaysia:
    return 16;
  case ServiceSingapore:
    return 17;
  case ServiceGermany:
    return 20;
  case ServiceIndia:
    return 21;
  case ServiceBrazil:
    return 22;
  case ServiceAustralia:
    return 23;
  case ServiceVietnam:
    return 33;
  case ServiceUae:
    return 35;
  case ServiceRussia:
    return 25;
  case ServiceEu:
    return 36;
  default:
    return 2;
  }
}
