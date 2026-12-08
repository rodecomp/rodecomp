#pragma once

#include "Client/Application/ApplicationWindow.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include <vector>

template __declspec(noinline) std::_Tree_find_result<std::map<int, std::int64_t>::_Mybase::_Nodeptr> std::map<int, std::int64_t>::_Mybase::_Find_lower_bound<int>(const int&) const;
template __declspec(noinline) std::_Tree_find_result<std::set<UIWindow*>::_Mybase::_Nodeptr> std::set<UIWindow*>::_Mybase::_Find_lower_bound<UIWindow*>(UIWindow* const&) const;

template <>
template <>
// OFFSET: 0x00A87630
// FUNCTION: fn_17065
constexpr auto std::vector<UIMessageBox *,std::allocator<UIMessageBox *> >::_Emplace_reallocate<UIMessageBox * const &>(const pointer _Whereptr, UIMessageBox * const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<UIMessageBox * const &>(_Val));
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
// OFFSET: 0x00A88350
// FUNCTION: fn_17085
inline auto std::_Tree<std::_Tset_traits<UIWindow *,std::less<UIWindow *>,std::allocator<UIWindow *>,0> >::insert<false, 0>(value_type&& _Val) -> std::pair<iterator, bool> {
  const auto _Result = _Emplace(std::move(_Val));
  return {iterator(_Result.first, _Get_scary()), _Result.second};
}
