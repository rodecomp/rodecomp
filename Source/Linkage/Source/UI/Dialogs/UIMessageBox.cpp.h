#pragma once

#include "UI/Window/FrameTextCache.h"

template <>
// OFFSET: 0x008A47F0
// FUNCTION: fn_11674
std::_Hash_vec<std::allocator<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<std::pair<const FrameTextKey, FrameTextLines>>>>>>::~_Hash_vec() {
  this->_Tidy();
}

template <>
// OFFSET: 0x008A49B0
// FUNCTION: fn_11675
std::list<std::pair<const FrameTextKey, FrameTextLines>>::~list() noexcept {
  this->_Tidy();
}

#include <cstddef>
#include <string>
#include <vector>
#include "Render/DeviceContext/DCSurface.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/FontCache.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/CombatTypes.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Dialogs/UICntWnd.h"
#include "UI/Chat/UIChatRoomWnd.h"
#include "UI/Shop/UIBank_NewWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Client/Session/Session.h"
#include "Utility/Text/GroupedInteger.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Login/UILoginWnd.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Dialogs/UINoticeWnd.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Replay/UIReplayListBox.h"
#include "UI/Replay/UISelectReplayDataWnd.h"
#include "UI/Login/UISelectServerWnd.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Status/UIMerInfoWnd.h"
#include "UI/Dialogs/UIMessageBoxAutoreturn.h"
#include "UI/Monster/UIMonsterInfoWnd.h"
#include "UI/Dialogs/UITalkboxTrapInputWnd.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "UI/Status/UIPetInfoWnd.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Application/Registry.h"
#include "Utility/Cipher/XorBytes.h"
#include "UI/Login/UILoginOTPWnd.h"
#include "UI/Window/InputFocus.h"
#include "UI/Buttons/UIButton.h"
#include "Render/Text/TextContext.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Text/ColoredText.h"
#include "Client/Mode/CMode.h"
#include "UI/CashShop/UIPayConfirmWnd.h"
#include "UI/Replay/UIReplayControlWnd.h"
#include "UI/Login/UIMakeCharWnd.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Replay/Replay.h"
#include "Client/Application/Launcher.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Window/UIResizer.h"
#include "Client/Application/ApplicationWindow.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Gauges/UIBarGraph.h"
#include "Utility/Text/FormatString.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include <cstring>
#include <fmt/core.h>
#include <format>
#include "Client/Mode/CGameMode.h"
#include <cstdio>
#include <cstdlib>
#include <windows.h>
#include <timeapi.h>
#include <shellapi.h>
#include <imm.h>
#include <direct.h>
#include <io.h>
#include "UI/Lists/UIListBox.h"
#include "UI/Lists/UIComboBox.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Items/UIItemWnd.h"
#include "Contents/Sound/SoundMaker.h"
#include "UI/Buttons/UICheckBox.h"
#include "Contents/ClientState.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "UI/Dialogs/UINormalMB.h"
#include "UI/Buttons/UINoneVisibleButton.h"
#include "Contents/Pet/PetEvolutionMgr.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Hotkeys/HotkeyInfo.h"
#include <mbstring.h>
#include "Contents/Actors/Pc.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Resource/MSGSTRINGID.h"

extern template std::vector<std::string>::~vector();
extern template bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) void std::vector<unsigned char>::_Buy_raw(size_type);
template __forceinline std::vector<unsigned char>::vector(const size_type, const unsigned char&, const allocator_type&);
template __forceinline void std::vector<unsigned char>::_Construct_n_copies_of_ty<unsigned char>(const size_type, const unsigned char&);
template __declspec(noinline) std::string::size_type std::string::find(const char* const, const std::string::size_type) const noexcept;
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char*, std::size_t, const char*, std::size_t) noexcept;
template __declspec(noinline) std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const std::string, int>>>, std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const std::string, int>>>, std::_Iterator_base0>::operator++() noexcept;

template <>
// OFFSET: 0x008A5C60
// FUNCTION: fn_11685
inline std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>> const,int>>>,std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>> const,int>>>,std::_Iterator_base0>::operator++() noexcept {
  if (_Ptr->_Right->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }

    _Ptr = _Pnode;
  } else {
    _Ptr = std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>> const,int>>>::_Min(_Ptr->_Right);
  }

  return *this;
}
