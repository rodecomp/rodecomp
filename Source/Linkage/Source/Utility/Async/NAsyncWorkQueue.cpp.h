#pragma once

#include "Utility/Async/NAsyncWorkQueue.h"
#include "Utility/Threading/NSyncObject.h"
#include <algorithm>

// OFFSET: 0x00731FA0
// FUNCTION: fn_07566
template <>
std::list<NAsyncWorkPtr, std::allocator<NAsyncWorkPtr>>::~list() noexcept {
  this->_Tidy();
}

template <>
template <>
// OFFSET: 0x00731CC0
// FUNCTION: fn_07564
inline auto std::list<NAsyncWorkPtr,std::allocator<NAsyncWorkPtr> >::_Emplace<NAsyncWorkPtr &>(const _Nodeptr _Where, NAsyncWorkPtr & _Val0) -> _Nodeptr {
  size_type& _Mysize = _Mypair._Myval2._Mysize;
  if (_Mysize == max_size()) {
    std::_Xlength_error("list too long");
  }

  std::_List_node_emplace_op2<_Alnode> _Op{_Getal(), std::forward<NAsyncWorkPtr &>(_Val0)};
  ++_Mysize;
  return _Op._Transfer_before(_Where);
}

// OFFSET: 0x00732020
// FUNCTION: fn_49436
template <>
inline std::list<std::pair<std::uint32_t, std::uint32_t>>::~list() noexcept {
  this->_Tidy();
}
