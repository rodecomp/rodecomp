#pragma once

#include <cstddef>
#include <string>
#include "Contents/Movies/BinkMovies.h"
#include "Render/Textures/TextureCache.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/World/World.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Sound/SoundMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ScalarConversion.h"
#include <algorithm>
#include <cmath>
#include <new>

extern template int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) int std::_Traits_compare<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;

extern template std::string::basic_string(std::_String_constructor_concat_tag, const std::string&, const char*, std::size_t, const char*, std::size_t);

template <>
// OFFSET: 0x007AFA30
// FUNCTION: fn_09160
inline std::basic_string<char,std::char_traits<char>,std::allocator<char> > std::operator+<char,std::char_traits<char>,std::allocator<char>>(const char* const _Left, const std::basic_string<char,std::char_traits<char>,std::allocator<char> >& _Right) {
  const auto _Left_size = std::_Convert_size<std::basic_string<char,std::char_traits<char>,std::allocator<char> >::size_type>(std::char_traits<char>::length(_Left));
  const auto _Right_size = _Right.size();
  if (_Right.max_size() - _Right_size < _Left_size) {
    std::_Xlen_string();
  }

  return {std::_String_constructor_concat_tag{}, _Right, _Left, _Left_size, _Right.c_str(), _Right_size};
}
