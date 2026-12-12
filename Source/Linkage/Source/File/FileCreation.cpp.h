#pragma once

#include "Resource/Json/JsonCppLoader.h"

template __declspec(noinline) jsoncons::json::proxy_type jsoncons::json::operator[](const jsoncons::json::string_view_type&);
template __declspec(noinline) jsoncons::json& jsoncons::json::at(const jsoncons::json::string_view_type&);
template jsoncons::range<jsoncons::json::object_iterator, jsoncons::json::const_object_iterator> jsoncons::json::object_range();


template __declspec(noinline) jsoncons::json::object_iterator jsoncons::json::find(const jsoncons::json::string_view_type&);


template <>
template <>
// OFFSET: 0x00510870
// FUNCTION: fn_00905
inline auto std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,EZ2STREffectRecord> >,0> >::_Emplace<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord>>(std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord>&& _Val) -> std::pair<_Nodeptr, bool> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Loc;
  _Nodeptr _Inserted;
  const auto& _Keyval = std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,EZ2STREffectRecord> >,0>::_Kfn(_Val);
  _Loc = _Find_lower_bound(_Keyval);
  if (_Lower_bound_duplicate(_Loc._Bound, _Keyval)) {
    return {_Loc._Bound, false};
  }

  _Check_grow_by_1();
  _Inserted = std::_Tree_temp_node<_Alnode>(_Getal(), _Scary->_Myhead, std::forward<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,EZ2STREffectRecord>>(_Val))._Release();
  return {_Scary->_Insert_node(_Loc._Location, _Inserted), true};
}
