#include "Network/Http/CURLMgr.h"

#include <new>

// STATIC: 0x013898CC
// GLOBAL: gl_24354
CCURLMgr* g_curlMgr;

// OFFSET: 0x005E8E30
// FUNCTION: fn_47504
CCURLMgr::CCURLMgr() : m_module(nullptr) {
  this->m_enabled = false;
  if (this->Load()) {
    this->m_enabled = true;
  }
}

// OFFSET: 0x005E8F10
// FUNCTION: fn_48567
CCURLMgr::~CCURLMgr() {
  this->Release();
}

// OFFSET: 0x005E91D0
// FUNCTION: fn_51684
bool CCURLMgr::Load() {
  this->m_module = LoadLibraryA("libcurl.dll");
  if (!this->m_module) {
    return false;
  }

  this->globalInit = reinterpret_cast<decltype(globalInit)>(GetProcAddress(m_module, "curl_global_init"));
  this->globalCleanup = reinterpret_cast<decltype(globalCleanup)>(GetProcAddress(m_module, "curl_global_cleanup"));
  this->slistAppend = reinterpret_cast<decltype(slistAppend)>(GetProcAddress(m_module, "curl_slist_append"));
  this->formAdd = reinterpret_cast<decltype(formAdd)>(GetProcAddress(m_module, "curl_formadd"));
  this->easyInit = reinterpret_cast<decltype(easyInit)>(GetProcAddress(m_module, "curl_easy_init"));
  this->easySetopt = reinterpret_cast<decltype(easySetopt)>(GetProcAddress(m_module, "curl_easy_setopt"));
  this->easyPerform = reinterpret_cast<decltype(easyPerform)>(GetProcAddress(m_module, "curl_easy_perform"));
  this->easyCleanup = reinterpret_cast<decltype(easyCleanup)>(GetProcAddress(m_module, "curl_easy_cleanup"));
  this->formFree = reinterpret_cast<decltype(formFree)>(GetProcAddress(m_module, "curl_formfree"));
  this->slistFreeAll = reinterpret_cast<decltype(slistFreeAll)>(GetProcAddress(m_module, "curl_slist_free_all"));
  this->easyGetinfo = reinterpret_cast<decltype(easyGetinfo)>(GetProcAddress(m_module, "curl_easy_getinfo"));
  this->globalInit(CURL_GLOBAL_ALL);

  return true;
}

// OFFSET: 0x005E9290
// FUNCTION: fn_03952
bool CCURLMgr::Initialize() {
  if (g_curlMgr) {
    return false;
  }

  g_curlMgr = new (std::nothrow) CCURLMgr;
  if (!g_curlMgr) {
    return false;
  }

  if (!g_curlMgr->m_enabled) {
    delete g_curlMgr;
    g_curlMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x005E9400
// FUNCTION: fn_51949
void CCURLMgr::Release() {
  this->globalCleanup();
  if (this->m_module) {
    FreeLibrary(this->m_module);
    this->m_module = nullptr;
  }
}

// OFFSET: 0x005E9420
// FUNCTION: fn_03953
void CCURLMgr::Shutdown() {
  if (g_curlMgr) {
    delete g_curlMgr;
    g_curlMgr = nullptr;
  }
}
