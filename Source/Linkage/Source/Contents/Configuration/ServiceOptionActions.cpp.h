#pragma once

#include "Contents/Configuration/GameSettingsMgr.h"
extern "C" {
}
#include <format>

template <>
void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int,std::function<void __cdecl(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>>>>>>::_Assign_grow(const size_type, const value_type);

extern template void std::_List_node<std::pair<const int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>, void*>::_Free_non_head<std::allocator<std::_List_node<std::pair<const int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>, void*>>>(std::allocator<std::_List_node<std::pair<const int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>, void*>>&, std::_List_node<std::pair<const int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>, void*>*) noexcept;
extern template void std::_List_node<std::pair<const int, std::function<void()>>, void*>::_Free_non_head<std::allocator<std::_List_node<std::pair<const int, std::function<void()>>, void*>>>(std::allocator<std::_List_node<std::pair<const int, std::function<void()>>, void*>>&, std::_List_node<std::pair<const int, std::function<void()>>, void*>*) noexcept;
extern template std::_Hash_find_last_result<std::_List_node<std::pair<const int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>, void*>*> std::_Hash<std::_Umap_traits<int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>, std::_Uhash_compare<int, std::hash<int>, std::equal_to<int>>, std::allocator<std::pair<const int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>>, false>>::_Find_last<int>(const int&, const std::size_t) const;
template __forceinline bool std::operator==(const std::string&, const char* const);
using GameSettingsActionIterator = std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>>>>>;
extern template void std::fill(GameSettingsActionIterator* const, GameSettingsActionIterator* const, const GameSettingsActionIterator&);

// OFFSET: 0x006C32F0
// FUNCTION: fn_06336
template <>
template <>
std::function<void()>& std::function<void()>::operator=<void (&)(), 0>(void (&_Func)()) {
  function(std::forward<void (&)()>(_Func)).swap(*this);
  return *this;
}

template <>
template <>
// OFFSET: 0x006C3800
// FUNCTION: fn_06344
inline auto std::_Hash<std::_Umap_traits<int,std::function<void __cdecl(void)>,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,std::function<void __cdecl(void)> > >,0> >::_Try_emplace<int>(int&& _Keyval_arg) -> std::pair<_Nodeptr, bool> {
  const auto& _Keyval = _Keyval_arg;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_Target._Duplicate, false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::piecewise_construct, std::forward_as_tuple(std::forward<int>(_Keyval_arg)), std::forward_as_tuple());
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,std::function<void __cdecl(void)>,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,std::function<void __cdecl(void)> > >,0>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release()), true};
}

// OFFSET: 0x006C3B00
// FUNCTION: fn_06347
template <>
std::string std::format<const char*, const char*, int&, int&>(const std::_Fmt_string<const char*, const char*, int&, int&> _Fmt, const char*&& _Arg0, const char*&& _Arg1, int& _Arg2, int& _Arg3) {
  return std::vformat(_Fmt._Str, std::make_format_args(_Arg0, _Arg1, _Arg2, _Arg3));
}

template <>
// OFFSET: 0x006C6C40
// FUNCTION: fn_06407
inline void std::_Func_class<void>::_Swap(_Func_class& _Right) noexcept {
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
// OFFSET: 0x006C6DA0
// FUNCTION: fn_06408
inline void std::_Func_class<void,int,bool,bool,int,int>::_Swap(_Func_class& _Right) noexcept {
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

extern template void std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::function<void()>>>>>>>::_Assign_grow(const std::size_t, const std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const int, std::function<void()>>>>>);
