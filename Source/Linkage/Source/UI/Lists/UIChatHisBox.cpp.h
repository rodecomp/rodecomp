#pragma once

#include <string>
#include "Render/Text/FontCache.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemLink.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Network/TextEncoding.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Lists/UIChatHisBox.h"
#include "Resource/MSGSTRINGID.h"
#include <cstring>
#include <new>
#include <vector>

extern template std::string::basic_string(const std::string&);
extern template std::string& std::string::replace(std::string::size_type, std::string::size_type, const char*, std::string::size_type);
template std::string& std::string::operator=(std::string&&) noexcept;


template __declspec(noinline) unsigned long* std::allocator<unsigned long>::allocate(const std::size_t);


template <>
// OFFSET: 0x00638940
// FUNCTION: fn_04744
constexpr void std::vector<unsigned long,std::allocator<unsigned long> >::_Reallocate_exactly(const size_type _Newcapacity) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Size = static_cast<size_type>(_Mylast - _Myfirst);
  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  _TRY_BEGIN
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Size, _Newcapacity);
}
