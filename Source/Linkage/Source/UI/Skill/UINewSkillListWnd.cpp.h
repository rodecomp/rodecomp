#pragma once

#include "UI/Skill/UINewSkillListWnd.h"

template std::_Tree_find_result<std::map<int, std::int64_t>::_Mybase::_Nodeptr> std::map<int, std::int64_t>::_Mybase::_Find_lower_bound<int>(const int&) const;

template <>
// OFFSET: 0x009B41B0
// FUNCTION: fn_13828
inline void std::list<NewSkillListValue,std::allocator<NewSkillListValue> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}

template <>
template <>
// OFFSET: 0x009AE180
// FUNCTION: fn_13795
inline auto std::list<NewSkillListValue,std::allocator<NewSkillListValue> >::_Emplace<NewSkillListValue>(const _Nodeptr _Where, NewSkillListValue&& _Val0) -> _Nodeptr {
  size_type& _Mysize = _Mypair._Myval2._Mysize;
  if (_Mysize == max_size()) {
    std::_Xlength_error("list too long");
  }

  std::_List_node_emplace_op2<_Alnode> _Op{_Getal(), std::forward<NewSkillListValue>(_Val0)};
  ++_Mysize;
  return _Op._Transfer_before(_Where);
}

template <>
// OFFSET: 0x009AE230
// FUNCTION: fn_13796
inline std::list<CSkillInfo,std::allocator<CSkillInfo> >::list() : _Mypair(std::_Zero_then_variadic_args_t{}) {
  _Alloc_sentinel_and_proxy();
}
