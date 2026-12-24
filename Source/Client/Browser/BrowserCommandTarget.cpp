#include "Client/Browser/BrowserClientSite.h"
#include "Client/Browser/BrowserCommandTarget.h"

#include <mshtmhst.h>

// OFFSET: 0x00AB1A80
// FUNCTION: fn_17379
HRESULT STDMETHODCALLTYPE CCmdTargetEx::QueryInterface(REFIID iid, void** output) {
  return static_cast<IOleClientSite*>(this->m_site)->QueryInterface(iid, output);
}

// OFFSET: 0x00AB15D0
// FUNCTION: fn_17340
ULONG STDMETHODCALLTYPE CCmdTargetEx::AddRef() {
  return 1;
}

// OFFSET: 0x00AB1C60
// FUNCTION: fn_17386
ULONG STDMETHODCALLTYPE CCmdTargetEx::Release() {
  return 1;
}

// OFFSET: 0x00AB1C50
// FUNCTION: fn_17385
HRESULT STDMETHODCALLTYPE CCmdTargetEx::QueryStatus(const GUID*, ULONG, OLECMD[], OLECMDTEXT*) {
  return S_OK;
}

// OFFSET: 0x00AB16A0
// FUNCTION: fn_17353
HRESULT STDMETHODCALLTYPE CCmdTargetEx::Exec(const GUID* group, DWORD command, DWORD, VARIANT*, VARIANT*) {
  // STATIC: 0x011B0880
  if (!group || !IsEqualGUID(*group, CGID_DocHostCommandHandler)) {
    return OLECMDERR_E_UNKNOWNGROUP;
  }

  switch (command) {
  case OLECMDID_SHOWSCRIPTERROR:
  case OLECMDID_SHOWMESSAGE:
    return S_OK;
  }

  return OLECMDERR_E_NOTSUPPORTED;
}
