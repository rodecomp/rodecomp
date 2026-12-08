#pragma once

#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Lists/UITagListBox.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Skin/SkinMgr.h"
#include "Network/TextEncoding.h"
#include "UI/Buttons/UITagButton.h"
#include "UI/Edit/ItemTagRetirement.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/CreateLineInfo.h"
#include "UI/Text/PixelTextWrapping.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/TextTokens.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <windows.h>

// OFFSET: 0x009B7470
// FUNCTION: fn_13864
template <>
constexpr std::vector<UITagButton *, std::allocator<UITagButton *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x009B7670
// FUNCTION: fn_13865
template <>
constexpr std::vector<STagString, std::allocator<STagString>>::~vector() noexcept {
  this->_Tidy();
}
