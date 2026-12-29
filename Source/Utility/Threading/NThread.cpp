#include "Utility/Threading/NThread.h"

#include <process.h>
#include <utility>

namespace {
  struct ThreadNameInfo {
    DWORD type;
    const char* name;
    DWORD threadId;
    DWORD flags;
  };

  // OFFSET: 0x00737510
  // FUNCTION: fn_07647
  void SetDebuggerThreadName(unsigned id, const char* name) {
    ThreadNameInfo info;
    info.type = 0x1000;
    info.name = name;
    info.threadId = id;
    info.flags = 0;
    __try {
      RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), reinterpret_cast<ULONG_PTR*>(&info));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
  }
}

// OFFSET: 0x00737200
// FUNCTION: fn_07643
NThread::NThread(std::string name) : m_state(NTHREAD_STATE_STOPPED), m_name(name) {
  this->m_handle = nullptr;
  this->m_threadId = 0;
  this->m_initFlag = true;
}

// OFFSET: 0x00737290
// FUNCTION: fn_07644
NThread::~NThread() {
  this->Stop();
}

// OFFSET: 0x007375C0
// FUNCTION: fn_07648
unsigned __stdcall NThread::Entry(void* parameter) {
  NThread* thread = static_cast<NThread*>(parameter);
  unsigned result = thread->Run();
  thread->m_state = NTHREAD_STATE_FINISHED;

  return result;
}

// OFFSET: 0x00737420
// FUNCTION: fn_45543
bool NThread::Start() {
  if (this->m_handle || this->m_state != NTHREAD_STATE_STOPPED) {
    return false;
  }

  this->m_handle = reinterpret_cast<HANDLE>(_beginthreadex(nullptr, 0, Entry, this, CREATE_SUSPENDED, &this->m_threadId));
  if (!this->m_handle) {
    return false;
  }

  ResumeThread(this->m_handle);
  this->m_state = NTHREAD_STATE_RUNNING;
  SetDebuggerThreadName(this->m_threadId, this->m_name.c_str());

  return true;
}

// OFFSET: 0x00737480
// FUNCTION: fn_45509
void NThread::Stop() {
  switch (this->m_state) {
  case NTHREAD_STATE_STOPPED:
    return;
  case NTHREAD_STATE_SUSPENDED:
    if (ResumeThread(this->m_handle) != static_cast<DWORD>(-1)) {
      this->m_state = NTHREAD_STATE_RUNNING;
    }
    [[fallthrough]];
  case NTHREAD_STATE_RUNNING:
    this->RequestStop();
    WaitForSingleObject(this->m_handle, 3000);
    [[fallthrough]];
  case NTHREAD_STATE_FINISHED:
    if (this->m_handle) {
      CloseHandle(this->m_handle);
      this->m_handle = nullptr;
    }
    this->m_state = NTHREAD_STATE_STOPPED;
    break;
  }
}

// OFFSET: 0x007374F0
// FUNCTION: fn_07646
void NThread::Resume() {
  if (this->m_state == NTHREAD_STATE_SUSPENDED && ResumeThread(this->m_handle) != static_cast<DWORD>(-1)) {
    this->m_state = NTHREAD_STATE_RUNNING;
  }
}

// OFFSET: 0x007375A0
// FUNCTION: fn_52035
void NThread::Suspend() {
  if (this->m_state == NTHREAD_STATE_RUNNING && SuspendThread(this->m_handle) != static_cast<DWORD>(-1)) {
    this->m_state = NTHREAD_STATE_SUSPENDED;
  }
}

#include "Utility/Threading/ConcurrencyResourceManager.h"

// OFFSET: 0x00E93D70
// FUNCTION: fn_25557
char* DecodeNarrowText(char* text) {
  TimerLock* lock = GetTextLock();
  if (lock->initialized != 0) {
    EnterCriticalSection(lock);
  }
  if (text != nullptr && *text == 1) {
    {
    int key = text[1];
    key *= 3;
    text[2] = static_cast<char>((key + 0x65) ^ text[2]);
    ++key;
    key *= 3;
    text[3] = static_cast<char>((key + 0x65) ^ text[3]);
    ++key;
    const int length = (static_cast<unsigned char>(text[2]) << 8) | static_cast<unsigned char>(text[3]);

    for (int index = 0; index < length; ++index) {
      key *= 3;
      text[index] = static_cast<char>((key + 0x65) ^ text[index + 4]);
      ++key;
    }
    text[length] = '\0';
    }
  }
  if (lock->initialized != 0) {
    LeaveCriticalSection(lock);
  }
  return text;
}
