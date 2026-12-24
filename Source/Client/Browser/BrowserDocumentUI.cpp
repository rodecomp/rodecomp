#include "Client/Browser/BrowserClientSite.h"
#include "Client/Browser/BrowserDocumentUI.h"

// OFFSET: 0x00AB1AC0
// FUNCTION: fn_17381
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::QueryInterface(REFIID iid, void** output) {
  return static_cast<IOleClientSite*>(this->m_site)->QueryInterface(iid, output);
}

// OFFSET: 0x00AB15F0
// FUNCTION: fn_17342
ULONG STDMETHODCALLTYPE CIDocHostUIHandlerEx::AddRef() {
  return 1;
}

// OFFSET: 0x00AB1C80
// FUNCTION: fn_17388
ULONG STDMETHODCALLTYPE CIDocHostUIHandlerEx::Release() {
  return 1;
}

// OFFSET: 0x00AB1D60
// FUNCTION: fn_17402
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::ShowContextMenu(DWORD, POINT*, IUnknown*, IDispatch*) {
  return S_OK;
}

// OFFSET: 0x00AB1770
// FUNCTION: fn_17359
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::GetHostInfo(DOCHOSTUIINFO* info) {
  info->cbSize = sizeof(*info);
  info->dwFlags = DOCHOSTUIFLAG_NO3DBORDER;
  info->dwDoubleClick = DOCHOSTUIDBLCLK_DEFAULT;

  return S_OK;
}

// OFFSET: 0x00AB1D80
// FUNCTION: fn_17404
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::ShowUI(DWORD, IOleInPlaceActiveObject*, IOleCommandTarget*, IOleInPlaceFrame*, IOleInPlaceUIWindow*) {
  return S_OK;
}

// OFFSET: 0x00AB1860
// FUNCTION: fn_17368
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::HideUI() {
  return S_OK;
}

// OFFSET: 0x00AB1DD0
// FUNCTION: fn_17408
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::UpdateUI() {
  return S_OK;
}

// OFFSET: 0x00AB1680
// FUNCTION: fn_17351
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::EnableModeless(BOOL) {
  return S_OK;
}

// OFFSET: 0x00AB19B0
// FUNCTION: fn_17371
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::OnDocWindowActivate(BOOL) {
  return S_OK;
}

// OFFSET: 0x00AB19C0
// FUNCTION: fn_17372
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::OnFrameWindowActivate(BOOL) {
  return S_OK;
}

// OFFSET: 0x00AB1CF0
// FUNCTION: fn_17395
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::ResizeBorder(const RECT*, IOleInPlaceUIWindow*, BOOL) {
  return S_OK;
}

// OFFSET: 0x00AB1D90
// FUNCTION: fn_17405
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::TranslateAccelerator(MSG*, const GUID*, DWORD) {
  return S_FALSE;
}

// OFFSET: 0x00AB17B0
// FUNCTION: fn_17362
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::GetOptionKeyPath(LPOLESTR*, DWORD) {
  return S_FALSE;
}

// OFFSET: 0x00AB1740
// FUNCTION: fn_17357
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::GetDropTarget(IDropTarget*, IDropTarget**) {
  return S_FALSE;
}

// OFFSET: 0x00AB1750
// FUNCTION: fn_17358
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::GetExternal(IDispatch** dispatch) {
  *dispatch = nullptr;
  return S_FALSE;
}

// OFFSET: 0x00AB1DB0
// FUNCTION: fn_17407
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::TranslateUrl(DWORD, OLECHAR*, OLECHAR** translated) {
  *translated = nullptr;
  return S_FALSE;
}

// OFFSET: 0x00AB16F0
// FUNCTION: fn_17354
HRESULT STDMETHODCALLTYPE CIDocHostUIHandlerEx::FilterDataObject(IDataObject*, IDataObject** filtered) {
  *filtered = nullptr;
  return S_FALSE;
}
