#pragma once

#include <cstddef>
#include <string>
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/RuneSystem/UIRuneSystemWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Client/Mode/CMode.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Buttons/ButtonState.h"
#include "Contents/Items/ItemId.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include <vector>

extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;


template __forceinline RuneSetInfoLine * std::_Uninitialized_move<RuneSetInfoLine *,std::allocator<RuneSetInfoLine> >(RuneSetInfoLine * const,RuneSetInfoLine * const,RuneSetInfoLine *,std::allocator<RuneSetInfoLine> &);

template <>
// OFFSET: 0x0081F4C0
// FUNCTION: fn_10237
constexpr auto std::vector<RuneSetInfoLine,std::allocator<RuneSetInfoLine> >::_Umove(pointer _First, pointer _Last, pointer _Dest) -> pointer {
  return std::_Uninitialized_move(_First, _Last, _Dest, _Getal());
}

template <>
// OFFSET: 0x0081F560
// FUNCTION: fn_10238
constexpr void std::vector<RuneSetInfoLine,std::allocator<RuneSetInfoLine> >::_Umove_if_noexcept(pointer _First, pointer _Last, pointer _Dest) {
  _Umove_if_noexcept1(_First, _Last, _Dest, std::bool_constant<std::disjunction_v<std::is_nothrow_move_constructible<RuneSetInfoLine>, std::negation<std::is_copy_constructible<RuneSetInfoLine>>>>{});
}

template <>
template <>
// OFFSET: 0x00814080
// FUNCTION: fn_10126
constexpr auto std::vector<RuneSetInfoLine,std::allocator<RuneSetInfoLine> >::_Emplace_reallocate<RuneSetInfoLine const &>(const pointer _Whereptr, RuneSetInfoLine const & _Val) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<RuneSetInfoLine const &>(_Val));
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}
