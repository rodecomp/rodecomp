#pragma once

#include "UI/Window/UIEnums.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Window/UIBitmapTab.h"
#include "Utility/Text/FormatString.h"
#include <vector>

template __declspec(noinline) void std::vector<BitmapTabEntry>::clear() noexcept;

template <>
// OFFSET: 0x0086AB10
// FUNCTION: fn_10991
constexpr void std::vector<BitmapTabEntry,std::allocator<BitmapTabEntry> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  _My_data._Orphan_all();
  _Destroy(_Myfirst, _Mylast);
  _Mylast = _Myfirst;
}
