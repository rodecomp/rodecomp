#pragma once

#include "Client/Mode/ModeMessage.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Camera/Camera.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/World/World.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/Pc.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Sound/SoundMgr.h"
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

// OFFSET: 0x00B4DC40
// FUNCTION: fn_18980
template <>
constexpr std::vector<EffectEvent, std::allocator<EffectEvent>>::~vector() noexcept {
  this->_Tidy();
}
