#pragma once

#include <string>
#include <vector>
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Repute/UIReputeWnd.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Repute/ReputeMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Lists/UIComboBoxEx.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Resource/Json/JsonCppLoader.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <new>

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


#include "UI/Window/UIEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Repute/UIReputeWnd.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Repute/ReputeMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Lists/UIComboBoxEx.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Resource/Json/JsonCppLoader.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <new>
#include <string>
#include <vector>

template <>
// OFFSET: 0x0060F0B0
// FUNCTION: fn_04310
constexpr auto std::vector<ReputeInfo const *,std::allocator<ReputeInfo const *> >::operator=(vector&& _Right) noexcept -> vector& {
  if (this != std::addressof(_Right)) {
    _Move_assign(_Right, std::_Choose_pocma<_Alty>{});
  }

  return *this;
}
