#pragma once

#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UIListBoxID.h"
#include "Render/Text/FontCache.h"

extern template void std::vector<int>::_Tidy() noexcept;
extern template std::list<std::vector<UIItemTagButton*>>::~list() noexcept;
extern template std::list<std::vector<UINaviLinkButton*>>::~list() noexcept;

extern template std::_Tree_node<std::pair<int const ,IdListLine>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,IdListLine> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,IdListLine>,void *> *>,std::_Tree_node<std::pair<int const ,IdListLine>,void *> * const) noexcept;
template std::pair<std::map<int, IdListLine>::iterator, bool> std::_Tree<std::_Tmap_traits<int, IdListLine, std::less<int>, std::allocator<std::pair<const int, IdListLine>>, false>>::insert(std::pair<const int, IdListLine>&&);

template <>
// OFFSET: 0x0089EBE0
// FUNCTION: fn_11606
constexpr void std::vector<unsigned long,std::allocator<unsigned long> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  if (_Newsize > max_size()) {
    _Xlength();
  }

  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }

  _Buy_raw(_Newcapacity);
}
