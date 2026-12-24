#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/TimeScheduler.h"

#include "Client/Mode/ModeMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Events/ShowRankingScheduler.h"
#include "Network/Connection/Connection.h"
#include "Network/Connection/ConnectionRuntime.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdlib>
#include <windows.h>

// OFFSET: 0x00BA7FE0
// FUNCTION: fn_19716
CCheckGDISchedule::CCheckGDISchedule(const std::uint64_t& timestamp, const std::int64_t& interval, int scheduleType)
    : CSchedule(timestamp, interval, scheduleType, ++g_schedulerSerial, 4) {
}

// OFFSET: 0x00BA8050
// FUNCTION: fn_51229
CCheckGDISchedule::~CCheckGDISchedule() {
}

// OFFSET: 0x00BA8110
// FUNCTION: fn_52193
bool CCheckGDISchedule::CheckTextOut() {
  HMODULE gdi32 = LoadLibraryA("GDI32.dll");
  if (gdi32 != nullptr) {
    FARPROC proc = GetProcAddress(gdi32, "TextOutW");
    if (proc != reinterpret_cast<FARPROC>(TextOutW)) {
      FreeLibrary(gdi32);
      return false;
    }
    FreeLibrary(gdi32);
  }
  return true;
}

// OFFSET: 0x00BA8150
// FUNCTION: fn_50934
bool CCheckGDISchedule::IsTampered() {
  if (GetRagConnection().CheckConnectionRuntime()) {
    if (this->CheckTextOut() && !IsDebuggerPresent()) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00BA82D0
// FUNCTION: fn_51159
void CCheckGDISchedule::Punish() {
  const int roll = static_cast<int>((static_cast<double>(std::rand()) / 32767.0) * 5.0 + 1.0);
  if (roll != 2 && roll != 4 && roll != 5) {
    return;
  }

  g_timeScheduler->m_processingStopped = true;

  if (roll == 2) {
    g_windowMgr.Confirm(LookupMessage(MSI_NPGAMEMON_XP_COMPATIBILITY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  } else if (roll == 4) {
    g_windowMgr.Confirm(LookupMessage(MSI_NPGAMEMON_ERROR_ILLEGAL_PRG), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  }

  GetRagConnection().Close();
  g_modeMgr.Quit();
}

// OFFSET: 0x00BA81B0
// FUNCTION: fn_19718
void CCheckGDISchedule::Process(const std::uint64_t& now) {
  this->CSchedule::Process(now);
  if (!this->IsTampered()) {
    return;
  }

  if (g_serviceType != ServiceKorea) {
    return;
  }

  this->Punish();
}
