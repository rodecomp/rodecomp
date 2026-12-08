#pragma once

#include "UI/Window/WindowId.h"
#include "UI/ProbabilityTable/UIProbabilityTable.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Network/TextEncoding.h"
#include "UI/Edit/UIEditBoxEx.h"
#include "UI/Lists/UIVScrollBar.h"
#include "UI/Window/UIControl.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Text/UIStaticTextControl.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Renderer.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Resource/MSGSTRINGID.h"
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <cstring>
#include <iterator>
#include <string>
#include <string_view>

#include <functional>

template <>
// OFFSET: 0x00A48470
// FUNCTION: fn_16112
inline std::function<void __cdecl(ProbabilityTable::CUIItem *,ProbabilityTable::CItemData const &)> & std::function<void __cdecl(ProbabilityTable::CUIItem *,ProbabilityTable::CItemData const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const std::function<void(CUIListItem*)>&);

// OFFSET: 0x00A48350
// FUNCTION: fn_16110
template <>
std::list<ProbabilityTable::CItemData, std::allocator<ProbabilityTable::CItemData>>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A483E0
// FUNCTION: fn_16111
template <>
constexpr std::vector<ProbabilityTable::CUIItem *, std::allocator<ProbabilityTable::CUIItem *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A4D300
// FUNCTION: fn_16185
template <>
template <>
inline void std::_List_node<ProbabilityTable::CItemData,void *>::_Free_non_head<std::allocator<std::_List_node<ProbabilityTable::CItemData,void *> > >(std::allocator<std::_List_node<ProbabilityTable::CItemData,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}
