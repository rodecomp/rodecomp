#pragma once

#include <cstddef>
#include <string>
#include "UI/Window/UIEnums.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Window/WindowId.h"
#include "UI/Items/UIEquipmentPropertiesWnd.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIRegisterMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/StringUtil.h"
#include "Resource/MSGSTRINGID.h"
#include <array>
#include <cstdint>
#include <cstring>
#include <list>
#include <map>
#include <new>
#include <windows.h>

#include <functional>
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
// OFFSET: 0x00A08A40
// FUNCTION: fn_15028
inline std::function<void __cdecl(EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &)> & std::function<void __cdecl(EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

template <>
// OFFSET: 0x00A0E4D0
// FUNCTION: fn_15129
inline void std::_Func_class<void,int,int>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}

template <>
// OFFSET: 0x00A0E790
// FUNCTION: fn_15131
inline void std::_Func_class<void,CUITabButton *>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}

extern template bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;
template std::function<void(CUIListItem*)>& std::function<void(CUIListItem*)>::operator=(const std::function<void(CUIListItem*)>&);
template void CUIListBoxEx<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine, std::string>::Paint();
template void CUIListBoxEx<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine, std::string>::OnWheel(int);
template void CUIListBoxEx<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine, std::string>::ClearItems();

// OFFSET: 0x00A08900
// FUNCTION: fn_15027
template <>
constexpr std::vector<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *, std::allocator<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00A08260
// FUNCTION: fn_15020
constexpr void std::vector<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *,std::allocator<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

// OFFSET: 0x00A08460
// FUNCTION: fn_15024
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *>>> _Last) {
  _Adl_verify_range(_First, _Mid);
  _Adl_verify_range(_Mid, _Last);
  auto _UFirst = _Get_unwrapped(_First);
  auto _UMid = _Get_unwrapped(_Mid);
  const auto _ULast = _Get_unwrapped(_Last);
  if (_UFirst == _UMid) {
    return _Last;
  }

  if (_UMid == _ULast) {
    return _First;
  }

  std::reverse(_UFirst, _UMid);
  std::reverse(_UMid, _ULast);
  std::reverse(_UFirst, _ULast);
  _Seek_wrapped(_First, _UFirst + (_ULast - _UMid));
  return _First;
}

template <>
// OFFSET: 0x00A0E630
// FUNCTION: fn_15130
inline void std::_Func_class<void,EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &>::_Swap(_Func_class& _Right) noexcept {
  if (!_Local() && !_Right._Local()) {
    _Ptrt* _Temp = _Getimpl();
    _Set(_Right._Getimpl());
    _Right._Set(_Temp);
  } else {
    _Func_class _Temp;
    _Temp._Reset_move(std::move(*this));
    _Reset_move(std::move(_Right));
    _Right._Reset_move(std::move(_Temp));
  }
}
