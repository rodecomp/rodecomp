#pragma once

#include "UI/Shop/UIBartermarketWnd.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Text/ColoredText.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fmt/core.h>
#include <format>
#include <map>
#include <new>
#include <string>

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);

extern template std::vector<int>::vector(const std::vector<int>&);
extern template std::vector<const char*>::vector(const std::vector<const char*>&);
template __declspec(noinline) std::map<int, int>::map(const std::map<int, int>&);
template __declspec(noinline) std::vector<int>::~vector() noexcept;
template __declspec(noinline) std::vector<const char*>::~vector() noexcept;
template __forceinline std::pair<bool, BarterMarketItem> std::make_pair<bool, BarterMarketItem&>(bool&&, BarterMarketItem&);
template __forceinline std::pair<bool, BarterMarketEntry> std::make_pair<bool, BarterMarketEntry&>(bool&&, BarterMarketEntry&);
