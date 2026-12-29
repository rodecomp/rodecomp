#include "Client/Browser/BrowserClientSite.h"
#include "Client/Browser/BrowserInPlace.h"

// OFFSET: 0x00AB1200
// FUNCTION: fn_49754
CCmdTargetEx::CCmdTargetEx(COleClientSiteEx* site) : unknown_0004(0), m_site(site) {
}

// OFFSET: 0x00AB1220
// FUNCTION: fn_49755
CIDispatchEx::CIDispatchEx(COleClientSiteEx* site) : m_dispatchState(0), m_site(site) {
}

// OFFSET: 0x00AB1240
// FUNCTION: fn_49756
CIDocHostUIHandlerEx::CIDocHostUIHandlerEx(COleClientSiteEx* site) : unknown_0004(0), m_site(site) {
}

// OFFSET: 0x00AB1260
// FUNCTION: fn_49757
CIOleInPlaceFrameEx::CIOleInPlaceFrameEx(COleClientSiteEx* site) : unknown_0004(0), m_site(site) {
}

// OFFSET: 0x00AB1280
// FUNCTION: fn_47484
CIOleInPlaceSiteEx::CIOleInPlaceSiteEx(COleClientSiteEx* site) : unknown_0004(0), m_frame(new CIOleInPlaceFrameEx(site)), m_site(site) {
}

// OFFSET: 0x00AB1310
// FUNCTION: fn_17334
COleClientSiteEx::COleClientSiteEx(HWND window, IUnknown* browser)
    : referenceCount(0), m_window(window), m_browser(browser) {
  this->m_inPlace = new CIOleInPlaceSiteEx(this);
  this->m_documentUI = new CIDocHostUIHandlerEx(this);
  this->m_events = new CIDispatchEx(this);
  this->m_commands = new CCmdTargetEx(this);
  this->m_browser->AddRef();
}

// OFFSET: 0x00AB1480
// FUNCTION: fn_17335
CCmdTargetEx::~CCmdTargetEx() = default;
// OFFSET: 0x00AB1490
// FUNCTION: fn_17336
CIDispatchEx::~CIDispatchEx() = default;
// OFFSET: 0x00AB14A0
// FUNCTION: fn_17337
CIDocHostUIHandlerEx::~CIDocHostUIHandlerEx() = default;
// OFFSET: 0x00AB14B0
// FUNCTION: fn_17338
CIOleInPlaceFrameEx::~CIOleInPlaceFrameEx() = default;
// OFFSET: 0x00AB14C0
// FUNCTION: fn_52354
CIOleInPlaceSiteEx::~CIOleInPlaceSiteEx() {
  delete this->m_frame;
}
// OFFSET: 0x00AB14E0
// FUNCTION: fn_17339
COleClientSiteEx::~COleClientSiteEx() {
  IOleObject* object;
  if (SUCCEEDED(this->m_browser->QueryInterface(IID_IOleObject, reinterpret_cast<void**>(&object)))) {
    object->Close(OLECLOSE_NOSAVE);
    object->Release();
  }

  delete this->m_commands;
  delete this->m_events;
  delete this->m_documentUI;
  delete this->m_inPlace;
  this->m_browser->Release();
}

// OFFSET: 0x00AB1B20
// FUNCTION: fn_17384
HRESULT STDMETHODCALLTYPE COleClientSiteEx::QueryInterface(REFIID iid, void** output) {
  if (iid == IID_IUnknown || iid == IID_IOleClientSite) {
    *output = static_cast<IOleClientSite*>(this);
  } else if (iid == IID_IOleInPlaceSite) {
    *output = static_cast<IOleInPlaceSite*>(this->m_inPlace);
  } else if (iid == IID_IDocHostUIHandler) {
    *output = static_cast<IDocHostUIHandler*>(this->m_documentUI);
  } else if (iid == IID_IDispatch) {
    *output = static_cast<IDispatch*>(this->m_events);
  } else if (iid == IID_IOleCommandTarget) {
    *output = static_cast<IOleCommandTarget*>(this->m_commands);
  } else {
    return E_NOINTERFACE;
  }

  return S_OK;
}

// OFFSET: 0x00AB1620
// FUNCTION: fn_17345
ULONG STDMETHODCALLTYPE COleClientSiteEx::AddRef() {
  return 1;
}

// OFFSET: 0x00AB1CB0
// FUNCTION: fn_17391
ULONG STDMETHODCALLTYPE COleClientSiteEx::Release() {
  return 1;
}

// OFFSET: 0x00AB1D00
// FUNCTION: fn_17396
HRESULT STDMETHODCALLTYPE COleClientSiteEx::SaveObject() {
  return E_NOTIMPL;
}

// OFFSET: 0x00AB17A0
// FUNCTION: fn_17361
HRESULT STDMETHODCALLTYPE COleClientSiteEx::GetMoniker(DWORD, DWORD, IMoniker**) {
  return E_NOTIMPL;
}

// OFFSET: 0x00AB1720
// FUNCTION: fn_17356
HRESULT STDMETHODCALLTYPE COleClientSiteEx::GetContainer(IOleContainer** container) {
  *container = nullptr;
  return E_NOINTERFACE;
}

// OFFSET: 0x00AB1D70
// FUNCTION: fn_17403
HRESULT STDMETHODCALLTYPE COleClientSiteEx::ShowObject() {
  return S_OK;
}

// OFFSET: 0x00AB1A50
// FUNCTION: fn_17376
HRESULT STDMETHODCALLTYPE COleClientSiteEx::OnShowWindow(BOOL) {
  return E_NOTIMPL;
}

// OFFSET: 0x00AB1CE0
// FUNCTION: fn_17394
HRESULT STDMETHODCALLTYPE COleClientSiteEx::RequestNewObjectLayout() {
  return E_NOTIMPL;
}
