#pragma once

#include <list>

struct WorldModelRecord;
struct WorldEffectRecord;
struct WorldSoundRecord;

template <>
// OFFSET: 0x00763400
// FUNCTION: fn_49475
inline std::list<WorldModelRecord*>::~list() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00763470
// FUNCTION: fn_49476
inline std::list<WorldEffectRecord*>::~list() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x007634E0
// FUNCTION: fn_49477
inline std::list<WorldSoundRecord*>::~list() noexcept {
  this->_Tidy();
}

#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Resource/World/WorldResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Resource/ResourceMgr.h"
#include <compare>
#include <cstdio>
#include <cstring>
#include <tuple>

template <>
// OFFSET: 0x00763690
// FUNCTION: fn_08078
inline void std::list<WorldSoundRecord *,std::allocator<WorldSoundRecord *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}
