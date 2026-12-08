#pragma once

#include <cstddef>
#include <string>

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);

#include "UI/Window/WindowId.h"
#include "Client/Application/Launcher.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Emblems/GuildEmblemReqBundle.h"
#include "Contents/Guild/GuildMgr.h"
#include "File/FileEnumeration.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include <cstdio>
#include <cstring>
#include <direct.h>
#include <io.h>
#include <list>
#include <memory>
#include <sstream>
#include <sys/stat.h>
#include <windows.h>
#include <zlib.h>

template <>
template <>
// OFFSET: 0x00D53E50
// FUNCTION: fn_21930
constexpr void std::vector<unsigned char,std::allocator<unsigned char> >::_Insert_range<char const *>(const_iterator _Where, char const * _First, char const * _Last, std::forward_iterator_tag) {
  const pointer _Whereptr = _Where._Ptr;
  const auto _Count = std::_Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));

  auto& _My_data = _Mypair._Myval2;
  pointer& _Mylast = _My_data._Mylast;

  const pointer _Oldfirst = _My_data._Myfirst;
  const pointer _Oldlast = _Mylast;
  const auto _Unused_capacity = static_cast<size_type>(_My_data._Myend - _Oldlast);

  if (_Count == 0) {
  } else if (_Count > _Unused_capacity) {
    const auto _Oldsize = static_cast<size_type>(_Oldlast - _Oldfirst);

    if (_Count > max_size() - _Oldsize) {
      _Xlength();
    }

    const size_type _Newsize = _Oldsize + _Count;
    const size_type _Newcapacity = _Calculate_growth(_Newsize);

    const pointer _Newvec = _Getal().allocate(_Newcapacity);
    const auto _Whereoff = static_cast<size_type>(_Whereptr - _Oldfirst);
    const pointer _Constructed_last = _Newvec + _Whereoff + _Count;
    pointer _Constructed_first = _Constructed_last;

    _TRY_BEGIN
    _Ucopy(_First, _Last, _Newvec + _Whereoff);
    _Constructed_first = _Newvec + _Whereoff;

    if (_Count == 1 && _Whereptr == _Oldlast) {
      _Umove_if_noexcept(_Oldfirst, _Oldlast, _Newvec);
    } else {
      _Umove(_Oldfirst, _Whereptr, _Newvec);
      _Constructed_first = _Newvec;
      _Umove(_Whereptr, _Oldlast, _Newvec + _Whereoff + _Count);
    }
    _CATCH_ALL
    _Destroy(_Constructed_first, _Constructed_last);
    _Getal().deallocate(_Newvec, _Newcapacity);
    _RERAISE;
    _CATCH_END

    _Change_array(_Newvec, _Newsize, _Newcapacity);
  } else {
    const auto _Affected_elements = static_cast<size_type>(_Oldlast - _Whereptr);

    if (_Count < _Affected_elements) {
      _Mylast = _Umove(_Oldlast - _Count, _Oldlast, _Oldlast);
      std::_Move_backward_unchecked(_Whereptr, _Oldlast - _Count, _Oldlast);
      _Destroy(_Whereptr, _Whereptr + _Count);

      _TRY_BEGIN
      _Ucopy(_First, _Last, _Whereptr);
      _CATCH_ALL

      _TRY_BEGIN
      _Umove(_Whereptr + _Count, _Whereptr + 2 * _Count, _Whereptr);
      _CATCH_ALL
      _Orphan_range(_Whereptr, _Oldlast);
      _Destroy(_Whereptr + _Count, _Mylast);
      _Mylast = _Whereptr;
      _RERAISE;
      _CATCH_END

      std::_Move_unchecked(_Whereptr + 2 * _Count, _Mylast, _Whereptr + _Count);
      _Destroy(_Oldlast, _Mylast);
      _Mylast = _Oldlast;
      _RERAISE;
      _CATCH_END
    } else {
      const pointer _Relocated = _Whereptr + _Count;
      _Mylast = _Umove(_Whereptr, _Oldlast, _Relocated);
      _Destroy(_Whereptr, _Oldlast);

      _TRY_BEGIN
      _Ucopy(_First, _Last, _Whereptr);
      _CATCH_ALL

      _TRY_BEGIN
      _Umove(_Relocated, _Mylast, _Whereptr);
      _CATCH_ALL
      _Orphan_range(_Whereptr, _Oldlast);
      _Destroy(_Relocated, _Mylast);
      _Mylast = _Whereptr;
      _RERAISE;
      _CATCH_END

      _Destroy(_Relocated, _Mylast);
      _Mylast = _Oldlast;
      _RERAISE;
      _CATCH_END
    }

    _Orphan_range(_Whereptr, _Oldlast);
  }
}

template __forceinline unsigned char* std::vector<unsigned char>::_Umove(unsigned char*, unsigned char*, unsigned char*);
template __forceinline unsigned char* std::allocator<unsigned char>::allocate(const std::size_t);
