#include "Contents/Guild/GuildMgr.h"
#include "Contents/Emblems/GuildEmblemReqBundle.h"

#include <new>

// GLOBAL: gl_24555
CGuildMgr* g_guildMgr = nullptr;

// OFFSET: 0x0065D760
// FUNCTION: fn_46445
CGuildMgr::CGuildMgr() : m_reqBundle(nullptr), m_maxEmblemSize(0xC800) {
  this->m_initialized = false;
  if (this->CreateEmblemRequestBundle()) {
    this->m_initialized = true;
  }
}

// OFFSET: 0x0065DBC0
// FUNCTION: fn_46446
__declspec(noinline) CGuildMgr::~CGuildMgr() {
  this->ReleaseEmblemRequestBundle();
}

// OFFSET: 0x0065E220
// FUNCTION: fn_50999
bool CGuildMgr::CreateEmblemRequestBundle() {
  this->m_reqBundle = new (std::nothrow) CGuildEmblemReqBundle();
  return this->m_reqBundle != nullptr;
}

// OFFSET: 0x0065E290
// FUNCTION: fn_05172
bool CGuildMgr::Create() {
  if (g_guildMgr) {
    return false;
  }

  g_guildMgr = new (std::nothrow) CGuildMgr();
  if (!g_guildMgr) {
    return false;
  }

  if (!g_guildMgr->m_initialized) {
    delete g_guildMgr;
    g_guildMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x0065E410
// FUNCTION: fn_46726
void CGuildMgr::ReleaseEmblemRequestBundle() {
  if (this->m_reqBundle) {
    delete this->m_reqBundle;
    this->m_reqBundle = nullptr;
  }
}

// OFFSET: 0x0065E430
// FUNCTION: fn_05173
void CGuildMgr::Destroy() {
  if (g_guildMgr) {
    delete g_guildMgr;
    g_guildMgr = nullptr;
  }
}
