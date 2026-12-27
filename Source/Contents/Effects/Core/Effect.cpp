#include "Client/Mode/ModeMessage.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Camera/Camera.h"

#include "Client/Session/Session.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Script/LuaScript.h"
#include "Contents/World/World.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/Pc.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Sound/SoundMgr.h"
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

// OFFSET: 0x00B4DAE0
// FUNCTION: fn_18979
CEffect::CEffect(int value)
    : id(value), position{0.0f, 0.0f, 0.0f}, sourcePosition{0.0f, 0.0f, 0.0f}, actor(0), sourceActor(0), frame(0), effectLifetime(60), effectArgument(1),
      outsideRange(0), range(130), effectLevel(-1) {
  this->retained = 0;
  this->forceRender = 0;
  this->headAttached = 0;
  this->instanceId = 0;
}

// OFFSET: 0x00B4DD10
// FUNCTION: fn_18981
CEffect::~CEffect() = default;

// OFFSET: 0x005A2150
// FUNCTION: fn_03087
void CEffect::Close() {}

// OFFSET: 0x00B4DE40
// FUNCTION: fn_18984
void CEffect::AddEvent(int kind, const char* text, int frame, float argument) {
  EffectEvent event;
  event.kind = kind;
  event.text = text ? text : "";
  event.frame = frame;
  event.argument = argument;
  this->events.push_back(event);
}

// OFFSET: 0x00B4DF90
// FUNCTION: fn_18985
bool CEffect::RetireIfInactive() {
  if (!this->IsAlive()) {
    g_effectMgr->Retire(this, 0);
    return true;
  }

  return false;
}

// OFFSET: 0x00B4DFC0
// FUNCTION: fn_52152
void CEffect::RemoveEvents(int kind) {
  auto event = this->events.begin();
  while (this->events.end() != event) {
    if (kind == event->kind) {
      event = this->events.erase(event);
    } else {
      ++event;
    }
  }
}

// OFFSET: 0x00B4E0E0
// FUNCTION: fn_18986
bool CEffect::IsVisible() {
  CRenderObject* actor = FindRenderObject(this->actor);
  if (!actor || actor->render.isCharacter == 0) {
    return true;
  }

  if (this->headAttached == 0) {
    if (this->actor == g_session.m_aid) {
      return true;
    }

    if (g_session.IsPvpMap() && g_session.IsPartyMember(actor->render.accountId, true)) {
      return true;
    }
  }

  return actor->EffectVisible();
}

// OFFSET: 0x00B4E150
// FUNCTION: fn_18987
bool CEffect::IsAlive() {
  if (this->actor != 0 && !FindRenderObject(this->actor)) {
    return false;
  }

  return true;
}

// OFFSET: 0x00B4E170
// FUNCTION: fn_18988
void CEffect::SetEventFrame(int kind, int frame) {
  for (EffectEvent& event : this->events) {
    if (kind == event.kind) {
      event.frame = frame;
      return;
    }
  }
}

// OFFSET: 0x00B4E290
// FUNCTION: fn_18989
void CEffect::UpdateVisibility() {
  if ((g_serviceOptions.Get(TT_EFFECT_ON_OFF) || this->forceRender) && this->IsVisible() && !this->outsideRange) {
    this->Render();
  }
}

// OFFSET: 0x00B4E390
// FUNCTION: fn_18991
void CEffect::SetActor(std::uint32_t aid) {
  this->actor = aid;
}

// OFFSET: 0x00B4E3A0
// FUNCTION: fn_18992
void CEffect::SetSourceActor(std::uint32_t aid) {
  if (CRenderObject* source = FindRenderObject(aid)) {
    this->sourceActor = aid;
    this->sourcePositionVector = source->placement.position;
  }
}

// OFFSET: 0x00B4E1A0
// FUNCTION: fn_50914
void CEffect::ProcessEvents() {
  const vector3d player = g_modeMgr.GetGameMode()->scene->player->placement.position;
  for (auto event = this->events.begin(); this->events.end() != event; ++event) {
    if (this->frame != event->frame) {
      continue;
    }

    switch (event->kind) {
    case EFFECT_EVENT_SOUND:
      if (!event->text.empty()) {
        g_soundMgr->PlayWave(event->text.c_str(), this->positionVector.x - player.x, event->argument,
                             this->positionVector.z - player.z, 250, 40, 1.0f, 0);
      }
      break;
    case EFFECT_EVENT_QUAKE:
      g_modeMgr.GetGameMode()->SendMsg(MM_QUAKE, CAMERA_SHAKE_DEFAULT, 0, 0, 0);
      break;
    }
  }
}

// OFFSET: 0x00B4E3E0
// FUNCTION: fn_18993
void CEffect::Update(std::uint32_t aid) {
  if (CRenderObject* actor = FindRenderObject(aid)) {
    this->positionVector = actor->placement.position;
  }

  this->CheckRange();
  if (this->outsideRange) {
    return;
  }

  this->ProcessEvents();

  this->OnProcess();
  ++this->frame;
}

// OFFSET: 0x00B3C390
// FUNCTION: fn_18808
vector3d PlayerPosition() {
  vector3d position;
  position.z = 0.0f;
  position.x = 0.0f;
  position.y = 0.0f;
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (CPlayer* player = mode->scene->player) {
    position = player->placement.position;
    return position;
  }

  mode = g_modeMgr.GetGameMode();
  mode->CellCenter(g_session.m_playerX, g_session.m_playerY, position.x, position.z);
  mode = g_modeMgr.GetGameMode();
  position.y = mode->scene->terrain->Height(position.x, position.z);
  return position;
}

// OFFSET: 0x00B4E510
// FUNCTION: fn_18994
void CEffect::CheckRange() {
  vector3d player;
  player = PlayerPosition();
  const float x = player.x - this->positionVector.x;
  const float y = player.y - this->positionVector.y;
  const float z = player.z - this->positionVector.z;
  const float distance = SquareRoot(y * y + x * x + z * z);
  this->outsideRange = !(distance < static_cast<float>(this->range));
}

// OFFSET: 0x00B4E630
// FUNCTION: fn_18998
bool CEffect::InRange() {
  vector3d player;
  player = PlayerPosition();
  const float x = player.x - this->positionVector.x;
  const float y = player.y - this->positionVector.y;
  const float z = player.z - this->positionVector.z;
  return SquareRoot(y * y + x * x + z * z) < static_cast<float>(this->range);
}

// OFFSET: 0x00B4E6A0
// FUNCTION: fn_18999
bool CEffect::ActorExists() const {
  if (this->actor != 0 && !FindRenderObject(this->actor)) {
    return false;
  }

  return true;
}

// OFFSET: 0x00B4E6C0
// FUNCTION: fn_19000
bool CEffect::IsFinished() const {
  return this->frame >= this->effectLifetime;
}

// OFFSET: 0x00B249A0
// FUNCTION: fn_18773
void CEffectMgr::ClearRetired() {
  for (auto effect = this->retired.begin(); effect != this->retired.end(); ++effect) {
    (*effect)->Close();
    delete *effect;
  }

  this->retired.clear();
}

// OFFSET: 0x00B3B0A0
// FUNCTION: fn_18795
void ReadEffectScriptV1(std::string name) {
  g_session.m_hotkeyScript->Call("ReadEmitterInfoz_ver_1_0", "s", EmitterInfoKey(name).c_str());
  g_session.m_hotkeyScript->Call("ReadEffectInfoz", "s", EffectFunctionName(name).c_str());
}

