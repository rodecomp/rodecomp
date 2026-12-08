#pragma once

#include "Client/Session/Session.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Models/ModelActor.h"
#include "Contents/Movies/BinkMovies.h"
#include "Contents/World/World.h"
#include "Contents/World/WorldSpatialTree.h"
#include "File/File.h"
#include "Resource/World/TerrainResource.h"
#include <vector>

// OFFSET: 0x00AC6F20
// FUNCTION: fn_17653
template <>
constexpr std::vector<C3dActor *, std::allocator<C3dActor *>>::~vector() noexcept {
  this->_Tidy();
}

template __declspec(noinline) C3dActor** std::allocator<C3dActor*>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<C3dActor*>::_Change_array(C3dActor** const, const std::size_t, const std::size_t);

template <>
template <>
// OFFSET: 0x00AC5240
// FUNCTION: fn_17636
constexpr auto std::vector<C3dActor *,std::allocator<C3dActor *> >::_Emplace_reallocate<C3dActor * const &>(const pointer _Whereptr, C3dActor * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<C3dActor * const &>(_Val));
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
// OFFSET: 0x00AC5540
// FUNCTION: fn_17638
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> >>(std::allocator<std::_Tree_node<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
