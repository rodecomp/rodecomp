#pragma once

#include "Contents/Jobs/JobId.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Skill/UINewSkillListWnd.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Jobs/JobNames.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/AutomaticSkills.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Render/Renderer.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Window/UIResizer.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Client/Mode/CMode.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Resource/MSGSTRINGID.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <windows.h>
#include <timeapi.h>

template __declspec(noinline) std::_Tree_find_result<std::map<int, std::int64_t>::_Mybase::_Nodeptr> std::map<int, std::int64_t>::_Mybase::_Find_lower_bound<int>(const int&) const;

template <>
// OFFSET: 0x009B41B0
// FUNCTION: fn_13828
inline void std::list<NewSkillListValue,std::allocator<NewSkillListValue> >::clear() noexcept {
  auto& _My_data = _Mypair._Myval2;
  _My_data._Orphan_non_end();
  _Node::_Free_non_head(_Getal(), _My_data._Myhead);
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
}

template <>
template <>
// OFFSET: 0x009AE180
// FUNCTION: fn_13795
inline auto std::list<NewSkillListValue,std::allocator<NewSkillListValue> >::_Emplace<NewSkillListValue>(const _Nodeptr _Where, NewSkillListValue&& _Val0) -> _Nodeptr {
  size_type& _Mysize = _Mypair._Myval2._Mysize;
  if (_Mysize == max_size()) {
    std::_Xlength_error("list too long");
  }

  std::_List_node_emplace_op2<_Alnode> _Op{_Getal(), std::forward<NewSkillListValue>(_Val0)};
  ++_Mysize;
  return _Op._Transfer_before(_Where);
}

template <>
// OFFSET: 0x009AE230
// FUNCTION: fn_13796
inline std::list<CSkillInfo,std::allocator<CSkillInfo> >::list() : _Mypair(std::_Zero_then_variadic_args_t{}) {
  _Alloc_sentinel_and_proxy();
}
