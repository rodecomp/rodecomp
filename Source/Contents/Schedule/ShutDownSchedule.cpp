#include "UI/Window/UIEnums.h"
#include "Contents/Schedule/ShutDownSchedule.h"

#include "Client/Mode/ModeMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Events/ShowRankingScheduler.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include "Utility/Timestamp.h"

#include <new>

// GLOBAL: gl_24854
double s_shutDownNoticeSeconds[6] = {
  1800.0,
  900.0,
  600.0,
  300.0,
  180.0,
  60.0,
};

// OFFSET: 0x00BA8B30
// FUNCTION: fn_52203
CShutDownSchedule::CShutDownSchedule(const std::uint64_t& timestamp, const std::int64_t& interval, int scheduleType)
    : CSchedule(timestamp, interval, scheduleType, ++g_schedulerSerial, 0) {
  this->noticeIndex = 0;
}

// OFFSET: 0x00BA8BB0
// FUNCTION: fn_52713
CShutDownSchedule::~CShutDownSchedule() {
  delete this->startTime;
}

// OFFSET: 0x00BA8CC0
// FUNCTION: fn_19730
void CShutDownSchedule::UpdateNotice() {
  while (this->noticeIndex < 6) {
    const int diff = static_cast<int>(static_cast<double>(this->seconds) - s_shutDownNoticeSeconds[this->noticeIndex]);
    if (diff >= 0) {
      this->interval = static_cast<std::int64_t>(diff) * 1000;
      return;
    }

    ++this->noticeIndex;
  }
}

// OFFSET: 0x00BA8D10
// FUNCTION: fn_52218
void CShutDownSchedule::SetStartTime(__time32_t startTime) {
  this->startTime = new (std::nothrow) Timestamp(startTime);
  if (this->IsInShutdownHours()) {
    return;
  }

  const unsigned short day = this->startTime->Day() + 1;
  const unsigned short month = this->startTime->Month();
  const unsigned short year = this->startTime->Year();
  this->endTime.SetDate(year, month, day, 0);
  this->seconds = static_cast<int>(_difftime32(this->endTime.seconds, this->startTime->seconds));
  this->UpdateNotice();
}

// OFFSET: 0x00BA8DF0
// FUNCTION: fn_46724
bool CShutDownSchedule::IsInShutdownHours() const {
  return static_cast<unsigned int>(this->startTime->Hour()) <= 5;
}

// OFFSET: 0x00BA8E00
// FUNCTION: fn_19731
void CShutDownSchedule::Process(const std::uint64_t& now) {
  if (this->noticeIndex < 6) {
    if (g_modeMgr.GetGameMode()) {
      const char* message = LookupMessage(MSI_SHUTDOWN_ALERT_MSG);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF, 0, 0, 0);
      ++this->noticeIndex;
      this->UpdateNotice();
    }
  } else {
    this->active = false;
  }
}
