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
// OFFSET: 0x00AC5540
// FUNCTION: fn_17638
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > > > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> >>(std::allocator<std::_Tree_node<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> >& _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<float const ,std::list<unsigned int,std::allocator<unsigned int> > >,void *> >::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}
