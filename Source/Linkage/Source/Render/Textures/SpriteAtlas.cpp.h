#pragma once

class CTexture;
#include <vector>
template <>
constexpr void std::vector<CTexture*, std::allocator<CTexture*>>::_Change_array(const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity);
#include <vector>

#include "Render/Textures/SpriteAtlas.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Render/RenderSystemBase.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include <bit>
#include <cstring>
#include <utility>
#include <list>
#include <windows.h>
#include <timeapi.h>

template <>
constexpr auto std::vector<SpriteAtlasRecord,std::allocator<SpriteAtlasRecord> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer;
template <>
constexpr void std::vector<SpriteAtlasRecord,std::allocator<SpriteAtlasRecord> >::_Umove_if_noexcept(pointer _First, pointer _Last, pointer _Dest);

template <>
template <>
// OFFSET: 0x0056EB20
// FUNCTION: fn_02398
constexpr auto std::vector<CTexture *,std::allocator<CTexture *> >::_Emplace_reallocate<CTexture * const &>(const pointer _Whereptr, CTexture * const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<CTexture * const &>(_Val0));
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

template <>
template <>
// OFFSET: 0x0056ED50
// FUNCTION: fn_02400
constexpr void std::vector<SpriteAtlasRecord,std::allocator<SpriteAtlasRecord> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, const std::_Value_init_tag& _Val) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}

template <>
// OFFSET: 0x00570400
// FUNCTION: fn_02418
constexpr auto std::vector<SpriteAtlasRecord,std::allocator<SpriteAtlasRecord> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}

template <>
constexpr void std::vector<SpriteAtlasRecord,std::allocator<SpriteAtlasRecord> >::_Umove_if_noexcept(pointer _First, pointer _Last, pointer _Dest) {
  for (; _First != _Last; ++_First, ++_Dest) {
    ::new (static_cast<void*>(_Dest)) SpriteAtlasRecord(std::move(*_First));
  }
}

template <>
// OFFSET: 0x00561FF0
// FUNCTION: fn_02174
constexpr std::vector<SpriteAtlasRecord,std::allocator<SpriteAtlasRecord> >::~vector() noexcept {
  _Tidy();
}

template <>
// OFFSET: 0x00570310
// FUNCTION: fn_02417
constexpr void std::vector<CTexture *,std::allocator<CTexture *> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}

template <>
// OFFSET: 0x00570020
// FUNCTION: fn_02413
constexpr void std::vector<CTexture *,std::allocator<CTexture *> >::_Change_array(
  const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
  }

  _Myfirst = _Newvec;
  _Mylast = _Newvec + _Newsize;
  _Myend = _Newvec + _Newcapacity;
}
