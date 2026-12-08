#pragma once

#include "Contents/UserData/AccountLinkedUserDataLoadAsyncWork.h"
#include "Contents/UserData/AccountLinkedUserDataSaveAsyncWork.h"
#include "Contents/Async/AsyncWorkRecycleObjectPoolMgr.h"
#include "Contents/Party/ChangePartyMasterAsyncWork.h"
#include "Contents/UserData/CharacterLinkedUserDataLoadAsyncWork.h"
#include "Contents/UserData/CharacterLinkedUserDataSaveAsyncWork.h"
#include "Contents/Emblems/EmblemDataDownloadAsyncWork.h"
#include "Contents/Emblems/EmblemDataUploadAsyncWork.h"
#include "Contents/Party/LoadMyPartyAsyncWork.h"
#include "Contents/Party/LoadPartyInfoAsyncWork.h"
#include "Contents/Party/LoadPartyListAsyncWork.h"
#include "Contents/Store/MCStoreInfoBackupAsyncWork.h"
#include "Contents/Party/RegisterPartyAsyncWork.h"
#include "Contents/Party/StopRecruitingAsyncWork.h"
#include <utility>
#include <new>

extern template void std::deque<CAccountLinkedUserDataLoadAsyncWork*>::push_back(CAccountLinkedUserDataLoadAsyncWork*&&);
extern template void std::deque<CAccountLinkedUserDataSaveAsyncWork*>::push_back(CAccountLinkedUserDataSaveAsyncWork*&&);
extern template void std::deque<CChangePartyMasterAsyncWork*>::push_back(CChangePartyMasterAsyncWork*&&);
extern template void std::deque<CCharacterLinkedUserDataLoadAsyncWork*>::push_back(CCharacterLinkedUserDataLoadAsyncWork*&&);
extern template void std::deque<CCharacterLinkedUserDataSaveAsyncWork*>::push_back(CCharacterLinkedUserDataSaveAsyncWork*&&);
extern template void std::deque<CEmblemDataDownloadAsyncWork*>::push_back(CEmblemDataDownloadAsyncWork*&&);
extern template void std::deque<CEmblemDataUploadAsyncWork*>::push_back(CEmblemDataUploadAsyncWork*&&);
extern template void std::deque<CLoadMyPartyAsyncWork*>::push_back(CLoadMyPartyAsyncWork*&&);
extern template void std::deque<CLoadPartyInfoAsyncWork*>::push_back(CLoadPartyInfoAsyncWork*&&);
extern template void std::deque<CLoadPartyListAsyncWork*>::push_back(CLoadPartyListAsyncWork*&&);
extern template void std::deque<CMCStoreInfoBackupSaveAsyncWork*>::push_back(CMCStoreInfoBackupSaveAsyncWork*&&);
extern template void std::deque<CMCStoreInfoBackupLoadAsyncWork*>::push_back(CMCStoreInfoBackupLoadAsyncWork*&&);
extern template void std::deque<CRegisterPartyAsyncWork*>::push_back(CRegisterPartyAsyncWork*&&);
extern template void std::deque<CStopRecruitingAsyncWork*>::push_back(CStopRecruitingAsyncWork*&&);

// OFFSET: 0x005772C0
// FUNCTION: fn_02532
template <>
std::deque<NRecycleObject *, std::allocator<NRecycleObject *>>::~deque() noexcept {
  this->_Tidy();
  _Alproxy_ty _Proxy_allocator(this->_Getal());
  std::_Delete_plain_internal(_Proxy_allocator, std::exchange(this->_Get_data()._Myproxy, nullptr));
}

template <>
// OFFSET: 0x0057B5F0
// FUNCTION: fn_02587
constexpr __declspec(allocator) std::_List_node<NRecycleObject *,void *>* std::allocator<std::_List_node<NRecycleObject *,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<NRecycleObject *,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}


template <>
template <>
// OFFSET: 0x00575890
// FUNCTION: fn_02527
inline auto std::_Hash<stdext::_Hmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,NRecycleObjectPoolInter *,stdext::hash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *> >,0> >::_Find_last<std::basic_string<char,std::char_traits<char>,std::allocator<char> >>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > const& _Keyval, const std::size_t _Hashval) const -> std::_Hash_find_last_result<_Nodeptr> {
  const size_type _Bucket = _Hashval & _Mask;
  _Nodeptr _Where = _Vec._Mypair._Myval2._Myfirst[(_Bucket << 1) + 1]._Ptr;
  const _Nodeptr _End = _List._Mypair._Myval2._Myhead;
  if (_Where == _End) {
    return {_End, _Nodeptr{}};
  }

  const _Nodeptr _Bucket_lo = _Vec._Mypair._Myval2._Myfirst[_Bucket << 1]._Ptr;
  for (;;) {
    if (!_Traitsobj(_Keyval, stdext::_Hmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,NRecycleObjectPoolInter *,stdext::hash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *> >,0>::_Kfn(_Where->_Myval))) {
      if constexpr (!stdext::_Hmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,NRecycleObjectPoolInter *,stdext::hash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *> >,0>::_Standard) {
        if (_Traitsobj(stdext::_Hmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,NRecycleObjectPoolInter *,stdext::hash_compare<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *> >,0>::_Kfn(_Where->_Myval), _Keyval)) {
          return {_Where->_Next, _Nodeptr{}};
        }
      }

      return {_Where->_Next, _Where};
    }

    if (_Where == _Bucket_lo) {
      return {_Where, _Nodeptr{}};
    }

    _Where = _Where->_Prev;
  }
}

template __forceinline bool stdext::hash_compare<std::string, std::less<std::string>>::operator()(const std::string&, const std::string&) const;
template __forceinline bool std::less<std::string>::operator()(const std::string&, const std::string&) const;
template __forceinline std::strong_ordering std::operator<=>(const std::string&, const std::string&) noexcept;
template __forceinline int std::string::compare(const std::string&) const noexcept;

template <>
// OFFSET: 0x0057B720
// FUNCTION: fn_02590
inline auto std::list<NRecycleObject *,std::allocator<NRecycleObject *> >::push_back(value_type&& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, std::move(_Val));
}

template <>
// OFFSET: 0x00576620
// FUNCTION: fn_02530
inline std::deque<NRecycleObject *,std::allocator<NRecycleObject *> >::deque() : _Mypair(std::_Zero_then_variadic_args_t{}) {
  _Get_data()._Alloc_proxy(static_cast<_Alproxy_ty>(_Getal()));
}

template <>
// OFFSET: 0x0057B690
// FUNCTION: fn_02589
inline void std::deque<NRecycleObject *,std::allocator<NRecycleObject *> >::push_back(const value_type& _Val) {
  _Orphan_all();
  _Emplace_back_internal(_Val);
}

template <>
// OFFSET: 0x0057B650
// FUNCTION: fn_02588
constexpr void std::allocator<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *>,void *> >::deallocate(std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *>,void *>* const _Ptr, const size_t _Count) {
  std::_Deallocate<std::_New_alignof<std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *>,void *>>>(_Ptr, sizeof(std::_List_node<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,NRecycleObjectPoolInter *>,void *>) * _Count);
}
