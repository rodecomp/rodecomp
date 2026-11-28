#include "Client/Mode/CMode.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"

// OFFSET: 0x00AD5290
// FUNCTION: fn_17819
int CSession::SetServiceFlags(int first, int second) {
  const int serviceType = g_serviceType;
  if (serviceType == ServiceKorea || serviceType == ServiceIndonesia || serviceType == ServiceGermany || serviceType == ServiceBrazil || serviceType == ServiceJapan) {
    g_serviceFlag05 = first != 0;
    g_serviceFlag06 = second != 0;
  }
  return serviceType;
}

// OFFSET: 0x00AD53C0
// FUNCTION: fn_17822
__declspec(noinline) CMode::~CMode() {
}
