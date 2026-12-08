#pragma once

#include "UI/Window/WindowId.h"
#include "Contents/Skin/SkinMgr.h"
#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Items/MergeItemWnd.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cstdlib>
#include <string>
#include <windows.h>
#include <vector>

// OFFSET: 0x007DEE10
// FUNCTION: fn_09660
template <>
constexpr std::vector<UICheckBox *, std::allocator<UICheckBox *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x007DE5F0
// FUNCTION: fn_09656
constexpr auto std::vector<UICheckBox *,std::allocator<UICheckBox *> >::_Emplace_reallocate<UICheckBox * const &>(const pointer _Whereptr, UICheckBox * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UICheckBox * const &>(_Val));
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


#include "UI/Window/WindowId.h"
#include "Contents/Skin/SkinMgr.h"
#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Items/MergeItemWnd.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cstdlib>
#include <string>
#include <windows.h>

template <>
template <>
// OFFSET: 0x007DE7C0
// FUNCTION: fn_09657
constexpr auto std::vector<unsigned short,std::allocator<unsigned short> >::_Emplace_reallocate<unsigned short>(const pointer _Whereptr, unsigned short&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<unsigned short>(_Val0));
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

#include "UI/Window/WindowId.h"
#include "Contents/Skin/SkinMgr.h"
#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Items/MergeItemWnd.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Window/UIResizer.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cstdlib>
#include <string>
#include <windows.h>

template <>
template <>
// OFFSET: 0x007DE990
// FUNCTION: fn_09658
constexpr void std::vector<char,std::allocator<char> >::_Insert_range<char *>(const_iterator _Where, char * _First, char * _Last, std::forward_iterator_tag) {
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

template __forceinline char* std::vector<char>::_Umove(char*, char*, char*);
template __declspec(noinline) void std::vector<char>::_Change_array(char* const, const std::size_t, const std::size_t);
