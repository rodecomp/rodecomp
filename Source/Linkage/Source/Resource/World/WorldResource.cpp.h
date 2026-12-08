#pragma once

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
#include <list>

template <>
// OFFSET: 0x00763690
// FUNCTION: fn_08078
inline void std::list<WorldSoundRecord *,std::allocator<WorldSoundRecord *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

