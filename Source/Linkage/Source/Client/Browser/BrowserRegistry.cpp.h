#pragma once

#include "Client/Browser/WebBrowser.h"
#include "UI/Window/UIWindowMgr.h"

using BrowserTree = std::_Tree<std::_Tmap_traits<HWND, CWebBrowser*, std::less<HWND>, std::allocator<std::pair<HWND const, CWebBrowser*>>, false>>;

