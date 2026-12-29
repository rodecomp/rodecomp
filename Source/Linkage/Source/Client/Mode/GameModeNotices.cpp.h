#pragma once
#include <list>
struct BroadcastBalloonLine;
template <>
template <>
inline auto std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::_Emplace<char const *, int>(const _Nodeptr _Where, char const *&& _Val0, int&& _Val1) -> _Nodeptr;

#include "UI/Chat/UINewChatWnd.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Stove/StoveMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Item.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/ClientState.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "Contents/Events/RouletteMgr.h"
#include "Contents/Schedule/CaptchaUploadSchedule.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "File/ShortcutFilename.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/NoticeEnums.h"
#include "Render/Renderer.h"
#include "Resource/World/TerrainResource.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"
#include "UI/CashShop/UICashShopWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Guild/UIGuild_Storage_Log.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Text/UITagTextViewer.h"
#include "UI/Macro/UICaptchaPreviewWnd.h"
#include "UI/Macro/UICaptchaRegisterWnd.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Items/UILapineUpgradeBoxWnd.h"
#include "UI/Macro/UIMacroBlackListCheckWnd.h"
#include "UI/Macro/UIMacroDetectorWnd.h"
#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Status/UIStatusWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Rodex/UIRodexContentsWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Math/AffineMatrix.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/UITextViewer.h"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <xtimec.h>
#include "Resource/MSGSTRINGID.h"
#include "Contents/Actors/Skill.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Rodex/UIRodexInboxWnd.h"
#include "Network/Packets/PacketId.h"
#include <atlbase.h>
#include <statreg.h>
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/GameModeResultEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/Dialogs/AccountLimitedOperation.h"
#include "UI/Shop/UInCash_CallWnd.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Models/ModelAnimation.h"
#include "Contents/Camera/Camera.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "Contents/Effects/Particles/EmitterEffect.h"
#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"
#include "Contents/Skills/ClientSkills.h"

extern template std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> *>,std::_Tree_node<std::pair<int const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,void *> * const) noexcept;
extern template void std::list<CGameObject*>::push_back(CGameObject*&&);
template void std::vector<std::string>::_Change_array(std::string* const, const std::size_t, const std::size_t);

#include "Linkage/Source/UI/Edit/StringVectorGrowth.h"

template std::size_t std::_Traits_find<std::char_traits<char>>(const char* const, const std::size_t, const std::size_t, const char* const, const std::size_t) noexcept;
extern template void std::vector<char>::_Buy_raw(size_type);

template <>
// OFFSET: 0x00D521C0
// FUNCTION: fn_21895
std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::pair<std::pair<char const *,unsigned int>,unsigned int>>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int,std::pair<std::pair<char const *,unsigned int>,unsigned int>>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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
// OFFSET: 0x00D8A920
// FUNCTION: fn_22226
std::_Tree_val<std::_Tree_simple_types<std::pair<const __int64,RodexMail>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const __int64,RodexMail>>>::_Insert_node(const std::_Tree_id<_Nodeptr> _Loc, const _Nodeptr _Newnode) noexcept {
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

// OFFSET: 0x007FE080
// FUNCTION: fn_09982
template <>
template <>
inline void std::_Tree_val<std::_Tree_simple_types<std::pair<__int64 const ,RodexMail> > >::_Erase_tree<std::allocator<std::_Tree_node<std::pair<__int64 const ,RodexMail>,void *> > >(std::allocator<std::_Tree_node<std::pair<__int64 const ,RodexMail>,void *> > & _Al, _Nodeptr _Rootnode) noexcept {
  while (!_Rootnode->_Isnil) {
    _Erase_tree(_Al, _Rootnode->_Right);
    std::allocator<std::_Tree_node<std::pair<__int64 const ,RodexMail>,void *> > ::value_type::_Freenode(_Al, std::exchange(_Rootnode, _Rootnode->_Left));
  }
}

// OFFSET: 0x00D01FB0
// FUNCTION: fn_21533
template <>
template <>
inline auto std::_Tree<std::_Tmap_traits<int,std::pair<std::pair<char const *,unsigned int>,unsigned int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<std::pair<char const *,unsigned int>,unsigned int> > >,0> >::_Find_lower_bound<int>(const int& _Keyval) const -> std::_Tree_find_result<_Nodeptr> {
  const auto _Scary = _Get_scary();
  std::_Tree_find_result<_Nodeptr> _Result{{_Scary->_Myhead->_Parent, std::_Tree_child::_Right}, _Scary->_Myhead};
  _Nodeptr _Trynode = _Result._Location._Parent;
  while (!_Trynode->_Isnil) {
    _Result._Location._Parent = _Trynode;
    if (_Getcomp()(std::_Tmap_traits<int,std::pair<std::pair<char const *,unsigned int>,unsigned int>,std::less<int>,std::allocator<std::pair<int const ,std::pair<std::pair<char const *,unsigned int>,unsigned int> > >,0> ::_Kfn(_Trynode->_Myval), _Keyval)) {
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
// OFFSET: 0x00951900
// FUNCTION: fn_12963
constexpr void std::vector<GuildStorageLogEntry,std::allocator<GuildStorageLogEntry> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  _My_data._Orphan_all();
  _Destroy(_Myfirst, _Mylast);
  _Mylast = _Myfirst;
}

#include <atlbase.h>
#include <statreg.h>
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/GameModeResultEnums.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Contents/Actors/Skill.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Stove/StoveMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Item.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/ClientState.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/Events/RouletteMgr.h"
#include "Contents/Schedule/CaptchaUploadSchedule.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "File/ShortcutFilename.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/NoticeEnums.h"
#include "Render/Renderer.h"
#include "Resource/World/TerrainResource.h"
#include "UI/Dialogs/AccountLimitedOperation.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"
#include "UI/CashShop/UICashShopWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Guild/UIGuild_Storage_Log.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Text/UITagTextViewer.h"
#include "UI/Macro/UICaptchaPreviewWnd.h"
#include "UI/Macro/UICaptchaRegisterWnd.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Items/UILapineUpgradeBoxWnd.h"
#include "UI/Macro/UIMacroBlackListCheckWnd.h"
#include "UI/Macro/UIMacroDetectorWnd.h"
#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Status/UIStatusWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Rodex/UIRodexContentsWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Math/AffineMatrix.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/UITextViewer.h"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <xtimec.h>
#include "Resource/MSGSTRINGID.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Shop/UInCash_CallWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Models/ModelAnimation.h"
#include "Contents/Camera/Camera.h"
#include "UI/Rodex/UIRodexInboxWnd.h"
#include "Network/Packets/PacketId.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "Contents/Effects/Particles/EmitterEffect.h"
#include "Client/Application/Launcher.h"
#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"
#include "Contents/Skills/ClientSkills.h"

template void std::vector<std::pair<unsigned int, unsigned int>>::_Buy_raw(const std::size_t);

// INLINED
template <>
constexpr void std::vector<std::pair<unsigned int, unsigned int>, std::allocator<std::pair<unsigned int, unsigned int>>>::_Clear_and_reserve_geometric(const size_type _Newsize) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  if (_Newsize > max_size()) {
    _Xlength();
  }

  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }

  const auto _Newvec = _Getal().allocate(_Newcapacity);
  _Myfirst = _Newvec;
  _Mylast = _Newvec;
  _Myend = _Newvec + _Newcapacity;
}


template <>
template <>
// OFFSET: 0x00D00FF0
// FUNCTION: fn_21522
constexpr void std::vector<std::pair<unsigned int,unsigned int>,std::allocator<std::pair<unsigned int,unsigned int> > >::_Assign_range<std::pair<unsigned int,unsigned int> *>(std::pair<unsigned int,unsigned int> * _First, std::pair<unsigned int,unsigned int> * _Last, std::forward_iterator_tag) {
  const auto _Newsize = _Convert_size<size_type>(static_cast<size_t>(std::distance(_First, _Last)));
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  _My_data._Orphan_all();
  if constexpr (std::conjunction_v<std::bool_constant<std::_Ptr_copy_cat<std::pair<unsigned int,unsigned int> *, std::pair<unsigned int,unsigned int>*>::_Trivially_copyable>,
                    std::_Uses_default_construct<_Alty, std::pair<unsigned int,unsigned int>*, decltype(*_First)>,
                    std::_Uses_default_destroy<_Alty, std::pair<unsigned int,unsigned int>*>>) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
    }

    _Mylast = std::_Refancy<pointer>(std::_Copy_memmove(_First, _Last, std::_Unfancy(_Myfirst)));
    return;
  }
  auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  if (_Newsize > _Oldsize) {
    const auto _Oldcapacity = static_cast<size_type>(_Myend - _Myfirst);
    if (_Newsize > _Oldcapacity) {
      _Clear_and_reserve_geometric(_Newsize);
      _Oldsize = 0;
    }

    std::pair<unsigned int,unsigned int> * const _Mid = std::next(_First, static_cast<difference_type>(_Oldsize));
    std::_Copy_unchecked(_First, _Mid, _Myfirst);
    _Mylast = _Ucopy(_Mid, _Last, _Mylast);
  } else {
    const pointer _Newlast = _Myfirst + _Newsize;
    std::_Copy_unchecked(_First, _Last, _Myfirst);
    _Destroy(_Newlast, _Mylast);
    _Mylast = _Newlast;
  }
}

template <>
template <>
// OFFSET: 0x00D01410
// FUNCTION: fn_21526
inline auto std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::_Emplace<char const *, int>(const _Nodeptr _Where, char const *&& _Val0, int&& _Val1) -> _Nodeptr {
  size_type& _Mysize = _Mypair._Myval2._Mysize;
  if (_Mysize == max_size()) {
    std::_Xlength_error("list too long");
  }

  std::_List_node_emplace_op2<_Alnode> _Op{_Getal(), std::forward<char const *>(_Val0), std::forward<int>(_Val1)};
  ++_Mysize;
  return _Op._Transfer_before(_Where);
}

template <>
template <>
// OFFSET: 0x00D539A0
// FUNCTION: fn_21925
constexpr auto std::vector<PartyRosterEntry,std::allocator<PartyRosterEntry> >::_Emplace_reallocate<PartyRosterEntry const &>(const pointer _Whereptr, PartyRosterEntry const & _Val) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<PartyRosterEntry const &>(_Val));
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
// OFFSET: 0x00D03950
// FUNCTION: fn_21544
inline decltype(auto) std::list<BroadcastBalloonLine,std::allocator<BroadcastBalloonLine> >::emplace_back<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &, int const &>(std::basic_string<char,std::char_traits<char>,std::allocator<char> > & _Val0, int const & _Val1) {
  reference _Result = _Emplace(_Mypair._Myval2._Myhead, std::forward<std::basic_string<char,std::char_traits<char>,std::allocator<char> > &>(_Val0), std::forward<int const &>(_Val1))->_Myval;

  return _Result;
}

extern template void std::_Hash_vec<std::allocator<std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<unsigned int>>, std::_Iterator_base0>>>::_Assign_grow(const std::size_t, const std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<unsigned int>>, std::_Iterator_base0>);
