#pragma once

#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/CashEmotion/UICashEmotionPiece.h"

#include <fmt/core.h>
#include <string>
#include <vector>
#include "Contents/Skin/SkinMgr.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Window/UIEnums.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Skills/SkillId.h"
#include "Network/Connection/Connection.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/CashEmotion/UICashEmotionSprBtn.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Dialogs/UINormalMB.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Schedule/EmotionSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "Contents/CashEmotion/CashEmotionActions.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/SkillInfo.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Emotion/UIEmotionWnd.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <format>
#include <list>
#include <map>
#include <new>
#include <utility>

template std::string fmt::format<int&, int&, int&, int&, int&>(
  fmt::format_string<int&, int&, int&, int&, int&>, int&, int&, int&, int&, int&
);
template std::string fmt::format<int&>(fmt::format_string<int&>, int&);
template std::vector<CashEmotionEntry>::~vector();
template void std::vector<CashEmotionEntry>::_Tidy() noexcept;

// OFFSET: 0x007C3E80
// FUNCTION: fn_09348
template <>
constexpr std::vector<UICashEmotionPiece *, std::allocator<UICashEmotionPiece *>>::~vector() noexcept {
  this->_Tidy();
}

