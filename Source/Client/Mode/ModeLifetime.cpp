#include "Client/Mode/CMode.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"

// OFFSET: 0x00AD5290
// FUNCTION: fn_17819
int CSession::SetNameBalloonStyle(int first, int second) {
  const int serviceType = g_serviceType;
  if (
    serviceType == ServiceKorea || serviceType == ServiceIndonesia || serviceType == ServiceGermany || serviceType == ServiceBrazil ||
    serviceType == ServiceJapan
  ) {
    g_nameBalloonHidesPartyAndGuild = first != 0;
    g_nameBalloonBold = second != 0;
  }
  return serviceType;
}

// OFFSET: 0x00AD53C0
// FUNCTION: fn_17822
CMode::~CMode() {
}
