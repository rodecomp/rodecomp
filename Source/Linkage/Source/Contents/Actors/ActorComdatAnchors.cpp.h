#pragma once

#include <string>
#include <vector>

template void std::vector<std::string>::_Tidy() noexcept;
template std::vector<std::string>::~vector() noexcept;

#include "Linkage/Source/Contents/Tables/StringVectorDestructor.h"

#include <map>

template int std::string::compare(const std::string&) const noexcept;
template std::pair<std::_Tree_node<std::pair<const std::string, int>, void*>*, bool> std::map<std::string, int>::_Try_emplace<std::string>(std::string&&);

#include "Client/Session/Session.h"

extern template void std::vector<SessionRecord6178Entry>::_Tidy() noexcept;
template void std::_Destroy_range<std::allocator<SessionRecord6178>>(SessionRecord6178*, SessionRecord6178* const, std::allocator<SessionRecord6178>&) noexcept;
template void std::vector<SearchStoreResult>::_Destroy(SearchStoreResult*, SearchStoreResult*);

#include "Contents/Items/BarterMarketItemMgr.h"

extern template void std::vector<BarterChunk16>::_Buy_raw(const std::size_t);
template std::vector<BarterChunk16>::~vector() noexcept;
template std::vector<BarterChunk16>::vector(const std::vector<BarterChunk16>&);

#include "Linkage/Source/UI/Shop/BarterChunkVectorCopy.h"


#include "Contents/Achievement/AchievementMgr.h"

template std::pair<int, AchievementInfo>::pair(int&, AchievementInfo&);

#include "Contents/Rodex/RodexMailStore.h"

template std::map<__int64, RodexMail, std::greater<__int64>>::_Mybase::iterator std::map<__int64, RodexMail, std::greater<__int64>>::_Mybase::find(const __int64&);

extern template void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, std::pair<int, int>>>>::_Erase_head<std::allocator<std::_Tree_node<std::pair<const int, std::pair<int, int>>, void*>>>(std::allocator<std::_Tree_node<std::pair<const int, std::pair<int, int>>, void*>>&) noexcept;
template void std::vector<std::map<int, std::pair<int, int>>>::_Tidy() noexcept;

#include "Linkage/Source/Contents/Time/MapPairVectorTidy.h"
#include "Contents/Party/PartyBookingMgr.h"

template void std::_Tree_val<std::_Tree_simple_types<std::pair<const int, std::vector<SeekPartyMapEntry>>>>::_Erase_tree<std::allocator<std::_Tree_node<std::pair<const int, std::vector<SeekPartyMapEntry>>, void*>>>(std::allocator<std::_Tree_node<std::pair<const int, std::vector<SeekPartyMapEntry>>, void*>>&, std::_Tree_node<std::pair<const int, std::vector<SeekPartyMapEntry>>, void*>*) noexcept;

#include <set>

template std::pair<std::set<int>::iterator, bool> std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false>>::insert<0, 0>(const int&);

#include "Contents/Hotkeys/UserHotkeyMgr.h"
#include "Contents/Hotkeys/UserHotkeyScript.h"

#include <list>

template std::list<CUserHotkeyMgr::Hotkey>::list(const std::list<CUserHotkeyMgr::Hotkey>&);

// OFFSET: 0x00519A50
// FUNCTION: fn_47700
template std::_Tree_temp_node_alloc<std::allocator<std::_Tree_node<std::pair<const std::string, int>, void*>>>::~_Tree_temp_node_alloc() noexcept;

#include "Contents/Actors/ActorNameCard.h"
#include "Contents/Effects/Core/EffectMemoryPool.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"

template std::string& std::string::operator=(const char* const);

template void std::vector<char>::_Change_array(char* const, const std::size_t, const std::size_t);

#include "Render/Primitives/RenderVertexPool.h"
template void std::wstring::reserve(size_type);
template std::string::basic_string(const char* const);
template std::vector<RenderVertexPool::Vertex>::~vector();

template std::string& std::string::assign(const std::string&);

template std::string std::operator+(const std::string&, const std::string&);

#include "UI/Lists/UIListBoxID.h"
template std::_Tree_find_result<std::map<int, IdListLine>::_Mybase::_Nodeptr> std::map<int, IdListLine>::_Mybase::_Find_lower_bound<int>(const int&) const;
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
template EquipmentProperties::CEquipmentPropertiesMgr* Singleton<EquipmentProperties::CEquipmentPropertiesMgr>::GetInstance();

#include "Contents/Navigation/NavigationManager.h"
template std::vector<int>* std::allocator<std::vector<int>>::allocate(const std::size_t);
template std::string* std::allocator<std::string>::allocate(const std::size_t);
template NaviCell* std::allocator<NaviCell>::allocate(const std::size_t);
template void std::vector<NaviCell>::_Change_array(NaviCell* const, const std::size_t, const std::size_t);
template void std::vector<NaviCell>::_Umove_if_noexcept(NaviCell*, NaviCell*, NaviCell*);
template NaviCell* std::vector<NaviCell>::_Umove(NaviCell*, NaviCell*, NaviCell*);
template std::vector<char>::vector(const std::size_t, const char&, const std::allocator<char>&);
#include <algorithm>
#include "UI/Shortcuts/ShortcutDropPredicates.h"
template std::list<CooldownState>::iterator std::list<CooldownState>::erase(std::list<CooldownState>::const_iterator) noexcept;

#include "UI/GameSettings/GameSettingsUI.h"
template void CUIListBoxEx<GameSettingsUI::CUIComboItem, std::string>::SelectItem(CUIListItem*);

#include "UI/Enchant/EnchantUI.h"
#include "Contents/Items/EnchantMgr.h"
extern template void CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::SelectItem(CUIListItem*);
extern template void CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::SelectItem(CUIListItem*);
template int CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::AddData(const EnchantUI::CEnchantItemData&, bool);
template EnchantUI::CUIEnchantItem* CUIListBoxEx<EnchantUI::CUIEnchantItem, EnchantUI::CEnchantItemData>::AddNewItem();
template EnchantUI::CUITargetItem* CUIListBoxEx<EnchantUI::CUITargetItem, ITEM_INFO>::AddNewItem();

#include "Render/Device/RenderAdapter.h"
#include "Render/Device/DisplayMode.h"
#include "Render/Device/RenderBackends.h"

template <>
template <>
// OFFSET: 0x00A3C230
// FUNCTION: fn_15883
void std::_List_node<RenderAdapterInfo,void *>::_Free_non_head<std::allocator<std::_List_node<RenderAdapterInfo,void *> > >(std::allocator<std::_List_node<RenderAdapterInfo,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x00A3C2B0
// FUNCTION: fn_15884
void std::_List_node<RenderResolutionInfo,void *>::_Free_non_head<std::allocator<std::_List_node<RenderResolutionInfo,void *> > >(std::allocator<std::_List_node<RenderResolutionInfo,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template <>
template <>
// OFFSET: 0x00A3C320
// FUNCTION: fn_15885
void std::_List_node<RenderSystemInfo,void *>::_Free_non_head<std::allocator<std::_List_node<RenderSystemInfo,void *> > >(std::allocator<std::_List_node<RenderSystemInfo,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}


#include "UI/Exchange/UIExchangeUI.h"

// OFFSET: 0x00A16930
// FUNCTION: fn_15280
template <>
template <>
void std::_List_node<ExchangeUI::CItemData,void *>::_Free_non_head<std::allocator<std::_List_node<ExchangeUI::CItemData,void *> > >(std::allocator<std::_List_node<ExchangeUI::CItemData,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

#include <iterator>
template std::back_insert_iterator<std::vector<int>> std::copy(std::vector<int>::const_iterator, std::vector<int>::const_iterator, std::back_insert_iterator<std::vector<int>>);

#include <regex>
template void std::_Parser<const char *,char,std::regex_traits<char> >::_Error(std::regex_constants::error_type);
template std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_Begin_capture_group(unsigned int);
template std::_Node_base* std::_Builder<const char *,char,std::regex_traits<char> >::_New_node(std::_Node_type);

template int& std::map<int, int>::operator[](const int&);

template decltype(auto) std::list<unsigned int>::emplace_back<unsigned int&>(unsigned int&);
#include <vector>
template void std::vector<char>::_Buy_raw(std::vector<char>::size_type);


template <>
template <>
inline std::string* std::vector<std::string>::_Ucopy<std::string*>(std::string* _First, std::string* _Last, std::string* _Dest) {
  return std::_Uninitialized_copy(_First, _Last, _Dest, _Getal());
}

#include "Contents/Movement/TerrainPathSearch.h"

// OFFSET: 0x00AD83D0
// FUNCTION: fn_17863
template <>
constexpr std::vector<PathNode *, std::allocator<PathNode *>>::~vector() noexcept {
  this->_Tidy();
}

// OFFSET: 0x00AD84F0
// FUNCTION: fn_17864
template <>
constexpr std::vector<PathNode, std::allocator<PathNode>>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x0051DBF0
// FUNCTION: fn_01043
inline constexpr void std::vector<std::vector<int>>::_Tidy() noexcept {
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

#include "UI/SelectPackageItemBox/SelectPackageItemBox.h"

// OFFSET: 0x00A6F380
// FUNCTION: fn_16770
template <>
template <>
void std::_List_node<SelectPackageItemBox::CTabInfoData,void *>::_Free_non_head<std::allocator<std::_List_node<SelectPackageItemBox::CTabInfoData,void *> > >(std::allocator<std::_List_node<SelectPackageItemBox::CTabInfoData,void *> > & _Al, _Nodeptr _Head) noexcept {
  _Head->_Prev->_Next = nullptr;

  auto _Pnode = _Head->_Next;
  for (_Nodeptr _Pnext; _Pnode; _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    _Freenode(_Al, _Pnode);
  }
}

template bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;

#include "Contents/CashEmotion/CashEmotionMgr.h"

// OFFSET: 0x00597310
// FUNCTION: fn_02923
template <>
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<int const, CashEmotionData>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

#include "Contents/Sprites/SpriteLayerDrawing.h"

template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,SpriteLayerQuad,std::less<int>,std::allocator<std::pair<int const ,SpriteLayerQuad> >,0>>::emplace<std::pair<int,SpriteLayerQuad> >(std::pair<int,SpriteLayerQuad>&& _Vals) -> std::pair<iterator, bool> {
  const auto _Result = _Emplace(std::forward<std::pair<int,SpriteLayerQuad> >(_Vals));
  return {iterator(_Result.first, _Get_scary()), _Result.second};
}

// OFFSET: 0x00E040C0
// FUNCTION: fn_23712
template void std::vector<std::string>::resize(size_type, const std::string&);

#include <memory>
#include "Render/DX7/SurfaceDX7.h"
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

template <>
// OFFSET: 0x0056B3F0
// FUNCTION: fn_02312
inline std::shared_ptr<CSurface>& std::shared_ptr<CSurface>::operator=(shared_ptr&& _Right) noexcept {
  shared_ptr(std::move(_Right)).swap(*this);
  return *this;
}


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

template inline bool stdext::hash_compare<std::string, std::less<std::string>>::operator()(const std::string&, const std::string&) const;
template inline bool std::less<std::string>::operator()(const std::string&, const std::string&) const;
template inline std::strong_ordering std::operator<=>(const std::string&, const std::string&) noexcept;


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

template std::string& std::string::assign(std::string&&) noexcept;
template std::pair<std::string, std::vector<std::string>>::pair(std::string&, std::vector<std::string>&);
template std::map<unsigned, const char*>::iterator std::map<unsigned, const char*>::_Mybase::find(const unsigned&);
template std::map<int, EnchantPerfectInfo>::iterator std::map<int, EnchantPerfectInfo>::_Mybase::find(const int&);

#include <deque>
#include <string_view>
template void std::deque<std::uint32_t>::pop_front() noexcept;
template std::list<std::string>::const_iterator std::find<std::list<std::string>::const_iterator, std::string_view>(std::list<std::string>::const_iterator, const std::list<std::string>::const_iterator, const std::string_view&);

#include "Resource/Models/ModelResource.h"
template void std::vector<ModelTextureKey>::_Change_array(ModelTextureKey* const, const std::size_t, const std::size_t);

#include "Script/MiniMapPosition.h"
template std::_Tree_find_result<std::map<std::string, MiniMapPosition>::_Mybase::_Nodeptr> std::map<std::string, MiniMapPosition>::_Mybase::_Find_lower_bound<std::string>(const std::string&) const;
template MiniMapPosition& std::map<std::string, MiniMapPosition>::operator[](const std::string&);

#include "UI/Cooldowns/CooldownState.h"
template std::_Tree<std::_Tmap_traits<unsigned, CooldownEdge, std::less<unsigned>, std::allocator<std::pair<const unsigned, CooldownEdge>>, false>>::~_Tree() noexcept;

#include "UI/SkillDelayInfo/SkillDelayInfo.h"
template void std::_List_node<SkillDelayInfo::CDelayItemData, void*>::_Free_non_head(std::allocator<std::_List_node<SkillDelayInfo::CDelayItemData, void*>>&, std::_List_node<SkillDelayInfo::CDelayItemData, void*>*) noexcept;

#include "UI/Quest/UIRenewQuestUI.h"
template void CUIListBoxEx<RenewQuestUI::CUIQuestItem, unsigned long>::SelectItem(CUIListItem*);

#include <jsoncons/json.hpp>
template <>
jsoncons::detail::string_wrapper<char, std::allocator<char>>::~string_wrapper() noexcept;
template <>
jsoncons::detail::tagged_string_wrapper<unsigned char, std::allocator<char>>::~tagged_string_wrapper() noexcept;
template jsoncons::json& jsoncons::json::at(const jsoncons::json::string_view_type&);

#include "Contents/Movement/MovementRouteInterpolation.h"
template <>
// OFFSET: 0x00ADA340
// FUNCTION: fn_17897
constexpr auto std::vector<PathCell,std::allocator<PathCell> >::_Ufill(pointer _Dest, const size_type _Count, std::_Value_init_tag) -> pointer {
  return std::_Uninitialized_value_construct_n(_Dest, _Count, _Getal());
}
template std::vector<PathCell>::pointer std::vector<PathCell>::_Ufill(std::vector<PathCell>::pointer, std::vector<PathCell>::size_type, std::_Value_init_tag);
