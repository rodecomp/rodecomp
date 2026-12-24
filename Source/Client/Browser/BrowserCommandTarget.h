#ifndef RAGNAROK_SOURCE_CLIENT_BROWSER_BROWSERCOMMANDTARGET_H
#define RAGNAROK_SOURCE_CLIENT_BROWSER_BROWSERCOMMANDTARGET_H

#include <windows.h>
#include <ole2.h>
#include <docobj.h>

class COleClientSiteEx;

class CCmdTargetEx final : public IOleCommandTarget {
public:
  explicit CCmdTargetEx(COleClientSiteEx* site);
  ~CCmdTargetEx();

  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** output) override;
  ULONG STDMETHODCALLTYPE AddRef() override;
  ULONG STDMETHODCALLTYPE Release() override;
  HRESULT STDMETHODCALLTYPE QueryStatus(const GUID* group, ULONG count, OLECMD commands[], OLECMDTEXT* text) override;
  HRESULT STDMETHODCALLTYPE Exec(const GUID* group, DWORD command, DWORD options, VARIANT* input, VARIANT* output) override;

private:
  /* 0004 */ int unknown_0004;
  /* 0008 */ COleClientSiteEx* m_site;
};

#endif
