#pragma once

#include "Contents/AdventureGuide/AdventureGuideMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Items/JobCodeForItem.h"
#include "Script/LuaScript.h"
#include "Utility/Text/FormatString.h"
#include <algorithm>
#include <iterator>
#include <new>
#include <optional>
#include <windows.h>

extern template bool std::string_view::_Equal(std::string_view) const noexcept;

template <>
// OFFSET: 0x00661A40
// FUNCTION: fn_47472
std::_Tree<std::_Tset_traits<JobId, std::less<JobId>, std::allocator<JobId>, false>>::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}
