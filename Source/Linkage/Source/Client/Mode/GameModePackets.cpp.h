#pragma once
#include <list>
#include <string>
struct BroadcastBalloonLine;
template <>
template <>
inline decltype(auto) std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::emplace_back<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, int const &>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Val0, int const & _Val1);
template <>
template <>
inline decltype(auto) std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::emplace_back<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, int>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Val0, int&& _Val1);
template <>
template <>
inline decltype(auto) std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::emplace_back<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, unsigned int &>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Val0, unsigned int & _Val1);

#include <list>
#include <map>
class CSkill;
struct CooldownState;
template <>
inline std::list<CooldownState,std::allocator<CooldownState> >::list(const list& _Right);
template <>
inline auto std::map<unsigned int,unsigned int,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,unsigned int> > >::operator[](const key_type& _Keyval) -> mapped_type&;
template <>
inline void std::list<CSkill *,std::allocator<CSkill *> >::push_back(value_type&& _Val);
template <>
inline void std::list<CSkill *,std::allocator<CSkill *> >::push_back(const value_type& _Val);
template <>
inline std::map<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> > >::map();
template <>
inline std::_Tree<std::_Tmap_traits<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> >,0> >::~_Tree() noexcept;
template <>
inline auto std::map<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> > >::operator[](key_type&& _Keyval) -> mapped_type&;

#include <vector>

#include "UI/Window/WindowId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillUnitId.h"
#include "Network/Packets/NoticeEnums.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Resource/World/TerrainResource.h"
#include "Client/Application/Launcher.h"
#include "File/ShortcutFilename.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "UI/Macro/UIMacroDetectorWnd.h"
#include "UI/Macro/UIMacroBlackListCheckWnd.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Macro/UICaptchaPreviewWnd.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/MousePointer.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/Events/RouletteMgr.h"
#include "Contents/World/World.h"
#include "Contents/Camera/Camera.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/RenderSystemBase.h"
#include "Render/Renderer.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Resource/ResourceMgr.h"
#include "Network/TextEncoding.h"
#include "Contents/Events/SpecialPopupMgr.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Items/UIItemRepairWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "Contents/Sound/SoundMgr.h"
#include "UI/Status/UIStatusWnd.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Dialogs/UIWaitWnd.h"
#include "Utility/Math/Vector3d.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Items/EnchantMgr.h"
#include "Contents/Items/ItemReformMgr.h"
#include "Contents/Repute/ReputeMgr.h"
#include "Contents/Quest/RenewQuestMgr.h"
template <>
__declspec(noinline) inline std::pair<unsigned int const ,RenewQuestOngoingInfo>::~pair();
#include "Contents/Items/BarterMarketItemMgr.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/EmotionSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Text/UITextViewer.h"
#include "Utility/Cipher/XorBytes.h"
#include <algorithm>
#include <set>
#include <direct.h>
#include <io.h>
#include <timeapi.h>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <xtimec.h>
#include "Contents/Monster/ChampionMonsterMgr.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/GraffiSkill.h"
#include "UI/Party/UIRequestJoinPartyMgr.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Party/PartyJoinResult.h"
#include "Security/NProtectGameGuardMgr.h"
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "UI/Buttons/UIBalloonOpenBtn.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Application/ErrorDialog.h"
#include "UI/Items/UIItemCollectionWnd.h"
#include "Contents/Map/MapPropertyMgr.h"
#include <ctime>
#include "UI/Chat/UIChatRoomWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Utility/Text/LanguageCharset.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Client/Mode/CLoginMode.h"
#include "Contents/Jobs/JobInheritance.h"
#include "UI/Items/UIParaItemShopWnd.h"
#include "Script/LuaScript.h"
#include "Contents/Actors/Item.h"
#include "Contents/ClientState.h"
#include "Contents/Items/ClientItemLists.h"
#include "Contents/Sound/SoundMaker.h"
#include "Contents/Pet/PetEvolutionMgr.h"
#include "UI/Status/UIPetInfoWnd.h"
#include "UI/Items/UIItemIdentifyWnd.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "Network/Packets/ActorNamePacket.h"
#include "UI/Guild/UIGuild_Storage_Log.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UIItemWnd.h"
#include "UI/Navigation/UIMemorialDunWnd.h"
#include "UI/Party/UIPartySettingWnd.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Replay/UIReplayControlWnd.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "UI/Shop/UIMerchantItemPurchaseWnd.h"
#include "UI/Shop/UIMerchantItemWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Skill/UISkillListWnd.h"
#include "UI/Status/UIPetTamingDeceiveWnd.h"
#include <new>
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/GameModeResultEnums.h"
#include "UI/Items/UINotifyItemObtainWnd.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Items/ItemId.h"
#include "Utility/Math/ClientAngles.h"
#include "Network/Packets/ActorEntryPacket.h"
#include "Client/Session/MemorialDungeonState.h"
#include "Contents/Items/ItemDescriptionCopy.h"
#include "Render/Projection/RenderProjection.h"
#include "UI/Dialogs/AccountLimitedOperation.h"
template __declspec(noinline) unsigned int* std::allocator<unsigned int>::allocate(const std::size_t);
template __declspec(noinline) void std::vector<unsigned int>::_Change_array(unsigned int* const, const std::size_t, const std::size_t);

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
extern template std::vector<int>::vector(const std::vector<int>&);
extern template std::vector<const char*>::vector(const std::vector<const char*>&);

template __declspec(noinline) decltype(auto) std::list<BroadcastBalloonLine>::emplace_back<std::string&, const int&>(std::string&, const int&);
template <>
// OFFSET: 0x00D01210
// FUNCTION: fn_21524
template <>
__declspec(noinline) std::list<BroadcastBalloonLine>::_Nodeptr std::list<BroadcastBalloonLine>::_Emplace<const char*, std::uint32_t&>(const _Nodeptr _Where, const char*&& _Val0, std::uint32_t& _Val1) {
  size_type& _Mysize = _Mypair._Myval2._Mysize;
  if (_Mysize == max_size()) {
    std::_Xlength_error("list too long");
  }

  std::_List_node_emplace_op2<_Alnode> _Op{_Getal(), std::forward<const char*>(_Val0), _Val1};
  ++_Mysize;
  return _Op._Transfer_before(_Where);
}
template __declspec(noinline) void std::list<CSkillInfo>::clear() noexcept;
template __declspec(noinline) void std::vector<ActiveSkillEffect>::push_back(const ActiveSkillEffect&);
template void std::list<BarterMarketItem>::push_back(const BarterMarketItem&);
template bool std::operator==<char, std::char_traits<char>, std::allocator<char>>(const std::string&, const std::string&) noexcept;
template <>
// OFFSET: 0x00D52A00
// FUNCTION: fn_21899
__declspec(noinline) constexpr std::vector<SkillListEntry>::pointer std::vector<SkillListEntry>::_Umove(pointer _First, pointer _Last, pointer _Dest) {
  return std::_Uninitialized_move(_First, _Last, _Dest, _Getal());
}
template <>
// OFFSET: 0x00D01A90
// FUNCTION: fn_21529
template <>
constexpr std::vector<SkillListEntry>::pointer std::vector<SkillListEntry>::_Emplace_reallocate<const SkillListEntry&>(const pointer _Whereptr, const SkillListEntry& _Val) {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<const SkillListEntry&>(_Val));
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
// OFFSET: 0x00D05150
// FUNCTION: fn_21562
constexpr std::vector<SkillListEntry>::~vector() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00D51FB0
// FUNCTION: fn_21894
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,MiniMapEffectMarker>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,MiniMapEffectMarker>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
  ++_Mysize;
  const auto _Head = _Myhead;
  _Newnode->_Parent = _Loc._Parent;
  if (_Loc._Parent == _Head) {
    _Head->_Left = _Newnode;
    _Head->_Parent = _Newnode;
    _Head->_Right = _Newnode;
    _Newnode->_Color = _Black;
    return _Newnode;
  }

  if (_Loc._Child == _Tree_child::_Right) {
    _Loc._Parent->_Right = _Newnode;
    if (_Loc._Parent == _Head->_Right) {
      _Head->_Right = _Newnode;
    }
  } else {
    _Loc._Parent->_Left = _Newnode;
    if (_Loc._Parent == _Head->_Left) {
      _Head->_Left = _Newnode;
    }
  }

  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == _Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Right;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      const auto _Parent_sibling = _Pnode->_Parent->_Parent->_Left;
      if (_Parent_sibling->_Color == _Red) {
        _Pnode->_Parent->_Color = _Black;
        _Parent_sibling->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = _Black;
        _Pnode->_Parent->_Parent->_Color = _Red;
        _Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _Head->_Parent->_Color = _Black;
  return _Newnode;
}

template <>
template <>
// OFFSET: 0x00D01610
// FUNCTION: fn_21527
constexpr auto std::vector<GuildStorageLogEntry,std::allocator<GuildStorageLogEntry> >::_Emplace_reallocate<GuildStorageLogEntry const &>(const pointer _Whereptr, GuildStorageLogEntry const & _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<GuildStorageLogEntry const &>(_Val0));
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

// OFFSET: 0x00D01F60
// FUNCTION: fn_21532
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,MiniMapEffectMarker,std::less<int>,std::allocator<std::pair<int const ,MiniMapEffectMarker> >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,MiniMapEffectMarker,std::less<int>,std::allocator<std::pair<int const ,MiniMapEffectMarker> >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
      _Result._Location._Child = std::_Tree_child::_Right;
      _Trynode = _Trynode->_Right;
    } else {
      _Result._Location._Child = std::_Tree_child::_Left;
      _Result._Bound = _Trynode;
      _Trynode = _Trynode->_Left;
    }
  }

  return _Result;
}

template <>
// OFFSET: 0x00D8ADF0
// FUNCTION: fn_22229
constexpr void std::vector<ITEM_INFO,std::allocator<ITEM_INFO> >::_Reallocate_exactly(const size_type _Newcapacity) {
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

template <>
// OFFSET: 0x00D8B090
// FUNCTION: fn_22237
__forceinline constexpr __declspec(allocator) std::_List_node<BroadcastBalloonLine,void *>* std::allocator<std::_List_node<BroadcastBalloonLine,void *> >::allocate(const size_t _Count) {
  return static_cast<std::_List_node<BroadcastBalloonLine,void *>*>(std::_Allocate<std::_New_alignof<value_type>>(std::_Get_size_of_n<sizeof(value_type)>(_Count)));
}

// OFFSET: 0x00D03230
// FUNCTION: fn_21539
template <>
constexpr void std::_Sort_unchecked<GuildStorageLogEntry *, std::_Ref_fn<GuildStorageLogEntry>>(GuildStorageLogEntry * _First, GuildStorageLogEntry * _Last, std::_Iter_diff_t<GuildStorageLogEntry *> _Ideal, std::_Ref_fn<GuildStorageLogEntry> _Pred) {
  for (;;) {
    if (_Last - _First <= _ISORT_MAX) {
      _Insertion_sort_unchecked(_First, _Last, _Pred);
      return;
    }

    if (_Ideal <= 0) {
      _Make_heap_unchecked(_First, _Last, _Pred);
      _Sort_heap_unchecked(_First, _Last, _Pred);
      return;
    }

    auto _Mid = _Partition_by_median_guess_unchecked(_First, _Last, _Pred);

    _Ideal = (_Ideal >> 1) + (_Ideal >> 2);

    if (_Mid.first - _First < _Last - _Mid.second) {
      _Sort_unchecked(_First, _Mid.first, _Ideal, _Pred);
      _First = _Mid.second;
    } else {
      _Sort_unchecked(_Mid.second, _Last, _Ideal, _Pred);
      _Last = _Mid.first;
    }
  }
}

template <>
// OFFSET: 0x00CA70B0
// FUNCTION: fn_20966
inline auto std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const ,CooldownState> > >::_Extract(_Unchecked_const_iterator _Where) noexcept -> _Nodeptr {
    _Nodeptr _Erasednode = _Where._Ptr;
    ++_Where;

    _Nodeptr _Fixnode;
    _Nodeptr _Fixnodeparent;
    _Nodeptr _Pnode = _Erasednode;

    if (_Pnode->_Left->_Isnil) {
        _Fixnode = _Pnode->_Right;
    } else if (_Pnode->_Right->_Isnil) {
        _Fixnode = _Pnode->_Left;
    } else {
        _Pnode   = _Where._Ptr;
        _Fixnode = _Pnode->_Right;
    }

    if (_Pnode == _Erasednode) {
        _Fixnodeparent = _Erasednode->_Parent;
        if (!_Fixnode->_Isnil) {
            _Fixnode->_Parent = _Fixnodeparent;
        }

        if (_Myhead->_Parent == _Erasednode) {
            _Myhead->_Parent = _Fixnode;
        } else if (_Fixnodeparent->_Left == _Erasednode) {
            _Fixnodeparent->_Left = _Fixnode;
        } else {
            _Fixnodeparent->_Right = _Fixnode;
        }

        if (_Myhead->_Left == _Erasednode) {
            _Myhead->_Left = _Fixnode->_Isnil ? _Fixnodeparent
                                              : _Min(_Fixnode);
        }

        if (_Myhead->_Right == _Erasednode) {
            _Myhead->_Right = _Fixnode->_Isnil ? _Fixnodeparent
                                               : _Max(_Fixnode);
        }
    } else {
        _Erasednode->_Left->_Parent = _Pnode;
        _Pnode->_Left               = _Erasednode->_Left;

        if (_Pnode == _Erasednode->_Right) {
            _Fixnodeparent = _Pnode;
        } else {
            _Fixnodeparent = _Pnode->_Parent;
            if (!_Fixnode->_Isnil) {
                _Fixnode->_Parent = _Fixnodeparent;
            }

            _Fixnodeparent->_Left        = _Fixnode;
            _Pnode->_Right               = _Erasednode->_Right;
            _Erasednode->_Right->_Parent = _Pnode;
        }

        if (_Myhead->_Parent == _Erasednode) {
            _Myhead->_Parent = _Pnode;
        } else if (_Erasednode->_Parent->_Left == _Erasednode) {
            _Erasednode->_Parent->_Left = _Pnode;
        } else {
            _Erasednode->_Parent->_Right = _Pnode;
        }

        _Pnode->_Parent = _Erasednode->_Parent;
        std::swap(_Pnode->_Color, _Erasednode->_Color);
    }

    if (_Erasednode->_Color == _Black) {
        for (; _Fixnode != _Myhead->_Parent && _Fixnode->_Color == _Black; _Fixnodeparent = _Fixnode->_Parent) {
            if (_Fixnode == _Fixnodeparent->_Left) {
                _Pnode = _Fixnodeparent->_Right;
                if (_Pnode->_Color == _Red) {
                    _Pnode->_Color         = _Black;
                    _Fixnodeparent->_Color = _Red;
                    _Lrotate(_Fixnodeparent);
                    _Pnode = _Fixnodeparent->_Right;
                }

                if (_Pnode->_Isnil) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Pnode->_Left->_Color == _Black
                           && _Pnode->_Right->_Color == _Black) {
                    _Pnode->_Color = _Red;
                    _Fixnode       = _Fixnodeparent;
                } else {
                    if (_Pnode->_Right->_Color == _Black) {
                        _Pnode->_Left->_Color = _Black;
                        _Pnode->_Color        = _Red;
                        _Rrotate(_Pnode);
                        _Pnode = _Fixnodeparent->_Right;
                    }

                    _Pnode->_Color         = _Fixnodeparent->_Color;
                    _Fixnodeparent->_Color = _Black;
                    _Pnode->_Right->_Color = _Black;
                    _Lrotate(_Fixnodeparent);
                    break;
                }
            } else {
                _Pnode = _Fixnodeparent->_Left;
                if (_Pnode->_Color == _Red) {
                    _Pnode->_Color         = _Black;
                    _Fixnodeparent->_Color = _Red;
                    _Rrotate(_Fixnodeparent);
                    _Pnode = _Fixnodeparent->_Left;
                }

                if (_Pnode->_Isnil) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Pnode->_Right->_Color == _Black
                           && _Pnode->_Left->_Color == _Black) {
                    _Pnode->_Color = _Red;
                    _Fixnode       = _Fixnodeparent;
                } else {
                    if (_Pnode->_Left->_Color == _Black) {
                        _Pnode->_Right->_Color = _Black;
                        _Pnode->_Color         = _Red;
                        _Lrotate(_Pnode);
                        _Pnode = _Fixnodeparent->_Left;
                    }

                    _Pnode->_Color         = _Fixnodeparent->_Color;
                    _Fixnodeparent->_Color = _Black;
                    _Pnode->_Left->_Color  = _Black;
                    _Rrotate(_Fixnodeparent);
                    break;
                }
            }
        }

        _Fixnode->_Color = _Black;
    }

    if (0 < _Mysize) {
        --_Mysize;
    }

    return _Erasednode;
}

template <>
// OFFSET: 0x00D52E60
// FUNCTION: fn_21913
inline auto std::list<CGameActor *,std::allocator<CGameActor *> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x00D52F10
// FUNCTION: fn_21914
inline auto std::list<CItem *,std::allocator<CItem *> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x00D53210
// FUNCTION: fn_21918
inline auto std::list<GuildInfo::RelatedGuild,std::allocator<GuildInfo::RelatedGuild> >::push_back(const value_type& _Val) -> void {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x00D52BC0
// FUNCTION: fn_21906
inline void std::list<GuildInfo::Unknown00ECEntry,std::allocator<GuildInfo::Unknown00ECEntry> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}

template <>
// OFFSET: 0x00D52C70
// FUNCTION: fn_21907
inline void std::list<CSkillInfo,std::allocator<CSkillInfo> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}

template <>
// OFFSET: 0x00D03BD0
// FUNCTION: fn_21548
inline std::list<CooldownState,std::allocator<CooldownState> >::list(const list& _Right)
    : _Mypair(std::_One_then_variadic_args_t{}, _Alnode_traits::select_on_container_copy_construction(_Right._Getal())) {
  _Construct_range_unchecked(_Right._Unchecked_begin(), _Right._Unchecked_end());
}

template <>
// OFFSET: 0x00D05670
// FUNCTION: fn_21568
inline auto std::map<unsigned int,unsigned int,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,unsigned int> > >::operator[](const key_type& _Keyval) -> mapped_type& {
  return _Try_emplace(_Keyval).first->_Myval.second;
}

template <>
// OFFSET: 0x00D52FC0
// FUNCTION: fn_21915
inline __declspec(noinline) void std::list<CSkill *,std::allocator<CSkill *> >::push_back(value_type&& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, std::move(_Val));
}

template <>
// OFFSET: 0x00D53070
// FUNCTION: fn_21916
inline void std::list<CSkill *,std::allocator<CSkill *> >::push_back(const value_type& _Val) {
  _Emplace(_Mypair._Myval2._Myhead, _Val);
}

template <>
// OFFSET: 0x00D54EE0
// FUNCTION: fn_21943
inline std::map<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> > >::map() : _Mybase(key_compare()) {}

template <>
// OFFSET: 0x00D55190
// FUNCTION: fn_21947
inline std::_Tree<std::_Tmap_traits<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> >,0> >::~_Tree() noexcept {
  const auto _Scary = _Get_scary();
  _Scary->_Erase_head(_Getal());
}

template <>
// OFFSET: 0x00D557B0
// FUNCTION: fn_21950
inline auto std::map<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> > >::operator[](key_type&& _Keyval) -> mapped_type& {
  return _Try_emplace(std::move(_Keyval)).first->_Myval.second;
}

// OFFSET: 0x00D03730
// FUNCTION: fn_21543
template <>
template <>
inline auto std::_Hash<std::_Umap_traits<int,int,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,int> >,false> >::emplace<std::pair<int,unsigned short>>(std::pair<int,unsigned short> && _V0) -> std::pair<iterator, bool> {
  const auto& _Keyval = _V0.first;
  const auto _Hashval = _Traitsobj(_Keyval);
  auto _Target = _Find_last(_Keyval, _Hashval);
  if (_Target._Duplicate) {
    return {_List._Make_iter(_Target._Duplicate), false};
  }

  _Check_max_size();
  std::_List_node_emplace_op2<_Alnode> _Newnode(_List._Getal(), std::forward<std::pair<int,unsigned short>>(_V0));
  if (_Check_rehash_required_1()) {
    _Rehash_for_1();
    _Target = _Find_last(std::_Umap_traits<int,int,std::_Uhash_compare<int,std::hash<int>,std::equal_to<int> >,std::allocator<std::pair<int const ,int> >,false>::_Kfn(_Newnode._Ptr->_Myval), _Hashval);
  }

  return {_List._Make_iter(_Insert_new_node_before(_Hashval, _Target._Insert_before, _Newnode._Release())), true};
}

template <>
template <>
// OFFSET: 0x00D03950
// FUNCTION: fn_21544
inline decltype(auto) std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::emplace_back<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, int const &>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Val0, int const & _Val1) {
  reference _Result = _Emplace(_Mypair._Myval2._Myhead, std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &>(_Val0), std::forward<int const &>(_Val1))->_Myval;

  return _Result;
}

template <>
template <>
// OFFSET: 0x00D03A30
// FUNCTION: fn_21545
inline decltype(auto) std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::emplace_back<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, int>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Val0, int&& _Val1) {
  reference _Result = _Emplace(_Mypair._Myval2._Myhead, std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &>(_Val0), std::forward<int>(_Val1))->_Myval;

  return _Result;
}

template <>
template <>
// OFFSET: 0x00D54B80
// FUNCTION: fn_21939
inline decltype(auto) std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::emplace_back<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, unsigned int &>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Val0, unsigned int & _Val1) {
  reference _Result = _Emplace(_Mypair._Myval2._Myhead, std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &>(_Val0), std::forward<unsigned int &>(_Val1))->_Myval;

  return _Result;
}

template <>
// OFFSET: 0x00D8B2B0
// FUNCTION: fn_22244
inline auto std::_Tree<std::_Tmap_traits<__int64,__int64,std::less<__int64>,std::allocator<std::pair<__int64 const ,__int64> >,0>>::find(const key_type& _Keyval) -> iterator {
  return iterator(_Find(_Keyval), _Get_scary());
}

#include <cstdint>
#include <functional>
template std::function<std::int64_t()>::function(std::int64_t (*)());
