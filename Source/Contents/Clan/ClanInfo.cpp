#include "Resource/Json/JsonCppLoader.h"
#include "Contents/Clan/ClanInfo.h"

#include <new>

// GLOBAL: gl_24376
CClanInfoMgr* g_clanInfo;

// OFFSET: 0x00ADED90
// FUNCTION: fn_46478
CClanInfoMgr::CClanInfoMgr() {
  this->m_isInitialized = false;
  this->Clear();
  this->m_isInitialized = true;
}

// OFFSET: 0x00ADEF30
// FUNCTION: fn_46479
CClanInfoMgr::~CClanInfoMgr() {
  this->m_relations.clear();
}

// OFFSET: 0x00ADF090
// FUNCTION: fn_17964
bool CClanInfoMgr::Create() {
  if (g_clanInfo) {
    return false;
  }

  g_clanInfo = new (std::nothrow) CClanInfoMgr();
  if (!g_clanInfo) {
    return false;
  }

  if (!g_clanInfo->m_isInitialized) {
    delete g_clanInfo;
    g_clanInfo = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00ADF240
// FUNCTION: fn_17965
void CClanInfoMgr::Destroy() {
  if (g_clanInfo) {
    delete g_clanInfo;
    g_clanInfo = nullptr;
  }
}

// OFFSET: 0x00ADF260
// FUNCTION: fn_17966
void CClanInfoMgr::Clear() {
  this->m_clanName = "";
  this->m_masterName = "";
  this->m_clanLevel = 0;
  this->m_connectedMembers = 0;
  this->m_totalMembers = 0;
  this->m_mapName = "";
  this->m_clanId = 0;
  this->m_hasClan = false;
  this->m_relations.clear();
}
