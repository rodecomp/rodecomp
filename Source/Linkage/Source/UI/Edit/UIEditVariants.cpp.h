#pragma once
#include <vector>
template <>
constexpr std::vector<bool,std::allocator<bool> >::iterator std::vector<bool,std::allocator<bool> >::erase(const_iterator _Where_arg) noexcept;

#include "UI/Window/UIEnums.h"
#include "Client/Input/InputCharset.h"
#include "UI/Window/UIEnums.h"
#include "Client/Input/Language.h"
#include "Contents/Skin/SkinMgr.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/UIScrollBarVariants.h"
#include "Network/TextEncoding.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include <cstring>
#include <windows.h>
#include <timeapi.h>
#include "UI/Edit/UIItemTagCtrl.h"

extern template void std::vector<unsigned int>::_Tidy() noexcept;
template __forceinline std::vector<bool>::iterator& std::vector<bool>::iterator::operator+=(difference_type) noexcept;
extern template std::size_t std::_Traits_find<std::char_traits<char>>(const char* const, const std::size_t, const std::size_t, const char* const, const std::size_t) noexcept;
template __declspec(noinline) std::vector<bool>::iterator std::vector<bool>::erase(std::vector<bool>::const_iterator) noexcept;
template __declspec(noinline) std::size_t
std::_Traits_find<std::char_traits<char>>(const char* const, std::size_t, std::size_t, const char* const, std::size_t) noexcept;

template <>
// OFFSET: 0x00850C50
// FUNCTION: fn_10683
inline std::list<std::vector<UIItemTagButton *,std::allocator<UIItemTagButton *> >,std::allocator<std::vector<UIItemTagButton *,std::allocator<UIItemTagButton *> > > >::~list() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x0086ADE0
// FUNCTION: fn_10998
constexpr std::vector<bool,std::allocator<bool> >::iterator std::vector<bool,std::allocator<bool> >::erase(const_iterator _Where_arg) noexcept {
    iterator _Where      = _Make_iter(_Where_arg);
    difference_type _Off = _Where - begin();
    std::copy(_Next_iter(_Where), end(), _Where);
    _Trim(this->_Mysize - 1);
    return begin() + _Off;
}

template __declspec(noinline) std::vector<bool,std::allocator<bool> >::iterator std::vector<bool,std::allocator<bool> >::erase(const_iterator) noexcept;

