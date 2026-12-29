#pragma once

#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Repute/ReputeMgr.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Resource/Json/JsonCppLoader.h"

extern template std::vector<std::string>::~vector();
template CReputeMgr* Singleton<CReputeMgr>::GetInstance();


template <>
// OFFSET: 0x00610CD0
// FUNCTION: fn_04319
constexpr void std::vector<ReputeInfo const *,std::allocator<ReputeInfo const *>>::_Tidy() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }
}

template <>
// OFFSET: 0x0060F0B0
// FUNCTION: fn_04310
constexpr auto std::vector<ReputeInfo const *,std::allocator<ReputeInfo const *> >::operator=(vector&& _Right) noexcept -> vector& {
  if (this != std::addressof(_Right)) {
    _Move_assign(_Right, std::_Choose_pocma<_Alty>{});
  }

  return *this;
}
