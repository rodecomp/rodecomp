#ifndef RAGNAROK_SOURCE_CLIENT_BROWSER_BROWSERCLIENTSITE_H
#define RAGNAROK_SOURCE_CLIENT_BROWSER_BROWSERCLIENTSITE_H

#include "Client/Browser/BrowserCommandTarget.h"
#include "Client/Browser/BrowserDocumentUI.h"
#include "Client/Browser/BrowserInPlace.h"
#include "Client/Browser/BrowserPopupDispatch.h"

class COleClientSiteEx final : public IOleClientSite {
public:
  COleClientSiteEx(HWND window, IUnknown* browser);
  ~COleClientSiteEx();
  COleClientSiteEx(const COleClientSiteEx&) = delete;
  COleClientSiteEx& operator=(const COleClientSiteEx&) = delete;

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** output) override;
  ULONG STDMETHODCALLTYPE AddRef() override;
  ULONG STDMETHODCALLTYPE Release() override;
  HRESULT STDMETHODCALLTYPE SaveObject() override;
  HRESULT STDMETHODCALLTYPE GetMoniker(DWORD assign, DWORD which, IMoniker** moniker) override;
  HRESULT STDMETHODCALLTYPE GetContainer(IOleContainer** container) override;
  HRESULT STDMETHODCALLTYPE ShowObject() override;
  HRESULT STDMETHODCALLTYPE OnShowWindow(BOOL show) override;
  HRESULT STDMETHODCALLTYPE RequestNewObjectLayout() override;

  friend class CIOleInPlaceFrameEx;
  friend class CIOleInPlaceSiteEx;

private:
  /* 0004 */ int referenceCount;
  /* 0008 */ HWND m_window;
  /* 000C */ IUnknown* m_browser;
  /* 0010 */ CIOleInPlaceSiteEx* m_inPlace;
  /* 0014 */ CIDocHostUIHandlerEx* m_documentUI;
  /* 0018 */ CIDispatchEx* m_events;
  /* 001C */ CCmdTargetEx* m_commands;
};

#endif
