#pragma once

#include "UI/Dialogs/UIEditctrlWnd.h"
#include "Contents/Navigation/NavigationManager.h"

extern template std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::pair<int,int> > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> *>,std::_Tree_node<std::pair<int const ,std::pair<int,int> >,void *> * const) noexcept;
template <>
template <>
// OFFSET: 0x008C5EE0
// FUNCTION: fn_11904
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<const int,UIBitmapButton *>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int,UIBitmapButton *>,void *>>>(std::allocator<std::_Tree_node<std::pair<const int,UIBitmapButton *>,void *>>& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<const int,UIBitmapButton *>,void *>>::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

template <>
// OFFSET: 0x0099B380
// FUNCTION: fn_13551
inline std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,UIBitmapButton *> > > >& std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,UIBitmapButton *> > > >::operator++() noexcept {
  _Mybase::operator++();
  return *this;
}

template <>
template <>
// OFFSET: 0x0099AE80
// FUNCTION: fn_13546
constexpr void std::vector<NaviCell,std::allocator<NaviCell> >::_Resize_reallocate<NaviCell>(const size_type _Newsize, NaviCell const& _Val) {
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
template <>
// OFFSET: 0x0099AF80
// FUNCTION: fn_13547
inline auto std::map<int, UIBitmapButton*>::_Mybase::insert<false, 0>(value_type&& _Val) -> std::pair<iterator, bool> {
  const auto _Result = _Emplace(std::move(_Val));
  return {iterator(_Result.first, _Get_scary()), _Result.second};
}
