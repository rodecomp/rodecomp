#pragma once

#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Quest/UIRenewQuestUI.h"
#include "UI/Window/UIEnums.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Client/Replay/Replay.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/TextEncoding.h"
#include "Render/Renderer.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIRadioButton.h"
#include "UI/Edit/UIEditBoxEx.h"
#include "UI/Quest/UIOngoingQuestInfo.h"
#include "UI/Quest/UIRecommendedQuestInfo.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Utility/Cipher/CryptName.h"
#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include "Utility/Cipher/Obfuscate.h"

#include <functional>
#include <vector>

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
template <>
// OFFSET: 0x00A59F30
// FUNCTION: fn_16370
inline std::function<void __cdecl(RenewQuestUI::CUIQuestItem *,unsigned long const &)> & std::function<void __cdecl(RenewQuestUI::CUIQuestItem *,unsigned long const &)>::operator=(const function& _Right) {
  function(_Right).swap(*this);
  return *this;
}

using RenewQuestOngoingTree = std::_Tree<
  std::_Tmap_traits<unsigned int, RenewQuestOngoingInfo, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, RenewQuestOngoingInfo>>, false>>;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const unsigned int, RenewQuestOngoingInfo>, void*>*>
RenewQuestOngoingTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
using RenewQuestRecommendedTree = std::_Tree<std::_Tmap_traits<
  unsigned int, RenewQuestRecommendedInfo, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, RenewQuestRecommendedInfo>>, false>>;
template __declspec(noinline) std::_Tree_find_result<std::_Tree_node<std::pair<const unsigned int, RenewQuestRecommendedInfo>, void*>*>
RenewQuestRecommendedTree::_Find_lower_bound<unsigned int>(const unsigned int&) const;
extern template std::function<void()>& std::function<void()>::operator=(const std::function<void()>&);
template void CUIListBoxEx<RenewQuestUI::CUIQuestItem, unsigned long>::ClearData();
template __declspec(noinline) void CUIListBoxEx<RenewQuestUI::CUIQuestItem, unsigned long>::SelectItem(CUIListItem*);


template const char* EncryptedName<6, 0xE33F2FF779878559ULL>::Text();
template const char* EncryptedName<6, 0xB7AFBD2FD9FD7501ULL>::Text();
template __declspec(noinline) const char* EncryptedName<6, 0x114901C7E37F6D49ULL>::Text();
template const char* EncryptedName<6, 0x1767DDE18D779D8BULL>::Text();
template const char* EncryptedName<44, 0xB3E307A5F753D5E3ULL>::Text();
template const char* EncryptedName<44, 0xA597A7E7492B39D5ULL>::Text();
template const char* EncryptedName<45, 0xD5A78DB38D8DAFABULL>::Text();
template const char* EncryptedName<45, 0xFFABE3D5D1BBEF73ULL>::Text();
template __declspec(noinline) const char* EncryptedName<45, 0xF15F8785CDE369BFULL>::Text();
template const char* EncryptedName<45, 0x192D654D29337BE5ULL>::Text();
template const char* EncryptedName<45, 0x0399459DAF454F0FULL>::Text();
template const char* EncryptedName<45, 0x79E915E9AF6F55DDULL>::Text();
template const char* EncryptedName<46, 0x271B45771F83DD9FULL>::Text();
template const char* EncryptedName<46, 0x792FFD1325418FB5ULL>::Text();
template const char* EncryptedName<47, 0xC5B1BBCD9BC9C997ULL>::Text();
template const char* EncryptedName<47, 0xC1BB8111EDD183E1ULL>::Text();
template const char* EncryptedName<47, 0x8783C33941E15117ULL>::Text();
template const char* EncryptedName<47, 0x01CB4F1DF9D3F931ULL>::Text();
template const char* EncryptedName<47, 0x49D33529F1556333ULL>::Text();
template __declspec(noinline) const char* EncryptedName<47, 0x0B23D10F2F49D72BULL>::Text();
template const char* EncryptedName<47, 0x0B8745519B1F95D7ULL>::Text();
template __declspec(noinline) const char* EncryptedName<48, 0x136F2F9915D1DBCFULL>::Text();
template __declspec(noinline) const char* EncryptedName<48, 0x674D9F3975573D41ULL>::Text();
template __declspec(noinline) const char* EncryptedName<48, 0x6BDF334F2BFDAD51ULL>::Text();
template const char* EncryptedName<49, 0x659975C121557D3DULL>::Text();
template const char* EncryptedName<50, 0x85E1F5A7A5755B7FULL>::Text();
template const char* EncryptedName<51, 0xAD6153019F93A527ULL>::Text();
template const char* EncryptedName<52, 0xBFF5C517A1A77F59ULL>::Text();


// OFFSET: 0x00A59EA0
// FUNCTION: fn_16369
template <>
constexpr std::vector<RenewQuestUI::CUIQuestItem *, std::allocator<RenewQuestUI::CUIQuestItem *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00A65C70
// FUNCTION: fn_16600
template <>
constexpr std::vector<RenewQuestUI::CUIQuestList *, std::allocator<RenewQuestUI::CUIQuestList *>>::~vector() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00A595C0
// FUNCTION: fn_16360
constexpr auto std::vector<RenewQuestUI::CUIQuestList *,std::allocator<RenewQuestUI::CUIQuestList *> >::_Emplace_reallocate<RenewQuestUI::CUIQuestList * const &>(const pointer _Whereptr, RenewQuestUI::CUIQuestList * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<RenewQuestUI::CUIQuestList * const &>(_Val));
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
// OFFSET: 0x00A59790
// FUNCTION: fn_16361
constexpr void std::vector<RenewQuestUI::CUIQuestItem *,std::allocator<RenewQuestUI::CUIQuestItem *> >::_Resize_reallocate<std::_Value_init_tag>(const size_type _Newsize, std::_Value_init_tag const& _Val) {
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

// OFFSET: 0x00A59990
// FUNCTION: fn_16365
template <>
constexpr std::_Vector_iterator<std::_Vector_val<std::_Simple_types<RenewQuestUI::CUIQuestItem *>>> std::rotate(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<RenewQuestUI::CUIQuestItem *>>> _First, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<RenewQuestUI::CUIQuestItem *>>> _Mid, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<RenewQuestUI::CUIQuestItem *>>> _Last) {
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
// OFFSET: 0x00A65540
// FUNCTION: fn_16567
inline void std::_Func_class<void,RenewQuestUI::CUIQuestItem *,unsigned long const &>::_Swap(_Func_class& _Right) noexcept {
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

template __forceinline const char* EncryptedName<45, 0x87E3D1C50D572DEFULL>::Text();

template <>
// OFFSET: 0x009BEED0
// FUNCTION: fn_49429
inline std::_Func_class<CUIFrameWnd*>::~_Func_class() noexcept {
  this->_Tidy();
}

template void CUIListBoxEx<RenewQuestUI::CUIQuestItem, unsigned long>::ClearItems();
