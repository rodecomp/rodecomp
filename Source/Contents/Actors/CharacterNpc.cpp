#include "Contents/Actors/Npc.h"
#include "Contents/Actors/ActorEntry.h"
#include "Contents/Actors/ActorEnums.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/CharacterRender.h"
#include "Render/DX9/RendererDX9.h"
#include "Contents/Actors/GameActor.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Renderer.h"
#include "Script/LuaScript.h"
#include <cstdint>
#include <cstring>
#include <list>

// OFFSET: 0x005A1280
// FUNCTION: fn_03042
void CGameActor::SetSex(int value) {
  this->SetSexBit(value);
}

// OFFSET: 0x005A1290
// FUNCTION: fn_03043
int CGameActor::GetBodyCostume() {
  return 0;
}

// OFFSET: 0x005A12A0
// FUNCTION: fn_03044
std::uint32_t CGameActor::GetStateFlags() {
  return this->stateFlags;
}

// OFFSET: 0x005A12B0
// FUNCTION: fn_03045
int CGameActor::GetGdid() {
  return this->guildId;
}

// OFFSET: 0x005A12C0
// FUNCTION: fn_03046
float* CGameActor::GetExtent(float* extent) const {
  extent[0] = 0.0f;
  extent[1] = 0.0f;
  return extent;
}

// OFFSET: 0x005A12E0
// FUNCTION: fn_03047
bool CGameActor::IsArrowEffectSuppressed() {
  return false;
}

// OFFSET: 0x005A12F0
// FUNCTION: fn_03048
int CGameActor::GetNpcLocationRadius() {
  int radius = 0;
  g_session.m_hotkeyScript->Call("GetNpcLocationRadius", "d>d", this->GetEffectiveJob(-1), &radius);
  return radius;
}

// OFFSET: 0x005A13B0
// FUNCTION: fn_03049
int CGameActor::GetMadogearType() {
  return MADOGEAR_TYPE_NONE;
}

// OFFSET: 0x005A13C0
// FUNCTION: fn_03050
int CGameActor::GetGid() {
  return 0;
}

// OFFSET: 0x005A13D0
// FUNCTION: fn_03051
std::int64_t CGameActor::GetWeapon() {
  return -1;
}

// OFFSET: 0x005A1930
// FUNCTION: fn_45454
void CGameActor::SetBodyCostume(int, int) {
}

// OFFSET: 0x005A1960
// FUNCTION: fn_03054
void CGameActor::SetGdid(int value) {
  this->guildId = value;
}

// OFFSET: 0x005A1990
// FUNCTION: fn_03057
void CGameActor::SetHonor(int) {
}

// OFFSET: 0x005A19B0
// FUNCTION: fn_03059
void CGameActor::SetArrowEffectSuppressed(bool) {
}

// OFFSET: 0x005A19C0
// FUNCTION: fn_03060
void CGameActor::SetMadogearType(int) {
}

// OFFSET: 0x005A19D0
// FUNCTION: fn_03061
void CGameActor::SetPropensityInfo(int, int) {
}

// OFFSET: 0x005A19E0
// FUNCTION: fn_03062
void CGameActor::SetRiding(bool value) {
  this->isRiding = value;
}

// OFFSET: 0x005A1A40
// FUNCTION: fn_03068
void CGameActor::RefreshAccessory3() {
}

// OFFSET: 0x005A1A70
// FUNCTION: fn_03071
void CGameActor::SetSprRobe(int, int) {
}

// OFFSET: 0x005A1A80
// FUNCTION: fn_03072
void CGameActor::SetSprShield(int) {
}

// OFFSET: 0x005A1AA0
// FUNCTION: fn_03074
void CGameActor::SetSprWeapon2(std::int64_t) {
}

// OFFSET: 0x005A1A30
// FUNCTION: fn_03067
void CGameActor::SetSprActFull(int, int, int, std::int64_t, int, int, int, int, int, int) {
}

// OFFSET: 0x005A1A20
// FUNCTION: fn_03066
void CGameActor::SetSprAct2(int, int, int, std::int64_t, int, int, int, int, int, int) {
}

// OFFSET: 0x005A19F0
// FUNCTION: fn_03063
void CGameActor::SetSprAccessory2(int) {
}

// OFFSET: 0x005A1A00
// FUNCTION: fn_03064
void CGameActor::SetSprAccessory3(int) {
}

// OFFSET: 0x005A1980
// FUNCTION: fn_03056
void CGameActor::SetHeadPaletteName() {
}

// OFFSET: 0x005A1970
// FUNCTION: fn_03055
void CGameActor::SetHeadPalette(int) {
}

// OFFSET: 0x005A1A50
// FUNCTION: fn_03069
void CNpc::SetSprHead(int) {
}

// OFFSET: 0x005A1A10
// FUNCTION: fn_03065
void CNpc::SetSprAccessory(int) {
}

// OFFSET: 0x005A1AB0
// FUNCTION: fn_03075
void CNpc::SetSprWeapon(std::int64_t) {
}

// OFFSET: 0x005A19A0
// FUNCTION: fn_03058
void CNpc::SetImfFileName() {
}

// OFFSET: 0x005A1A60
// FUNCTION: fn_03070
void CCharacterNpc::SetSprJob(int) {
}

// OFFSET: 0x005A13E0
// FUNCTION: fn_03052
void CCharacterNpc::Render(int) {
  if (this->render.visible == 0 || this->render.enabled == 0) {
    return;
  }

  this->characterRender->actionIndex = this->render.previousAnimation;
  this->characterRender->frameIndex = this->render.curMotion;

  char useBounds = 0;
  std::list<CharacterRenderDrawItem> drawList =
    this->characterRender->BuildDrawList(this->render.trackBounds, &useBounds);

  CCharacterRender* characterRender = this->characterRender;
  const RenderBounds bounds = characterRender->renderBounds;
  const float tlvertY = characterRender->screenY;
  const float tlvertX = characterRender->screenX;
  if (useBounds == 1) {
    this->SetRenderInfo(&bounds.left, tlvertX, tlvertY);
  } else {
    this->SetTlvert(tlvertX, tlvertY);
  }

  for (std::list<CharacterRenderDrawItem>::iterator it = drawList.begin(); it != drawList.end(); ++it) {
    static_cast<CRendererDX9*>(g_renderer)->Submit(it->command, it->flags);
  }
}

// INLINED
static CCharacterRender* NpcCharacterRender(CCharacterNpc* self) {
  return self->characterRender;
}

// OFFSET: 0x005A1530
// FUNCTION: fn_03053
void CCharacterNpc::SendMsg(
  CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g
) {
  switch (message) {
  case AM_INITSTANDENTRY: {
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    const ActorStandEntry* entry = reinterpret_cast<const ActorStandEntry*>(b);
    this->render.visible = g_session.IsVisibleJob(entry->job);
    this->SetGuildInfo(entry->guildId, entry->guildVersion);
    if (this->characterRender != nullptr) {
      return;
    }
    this->characterRender = new CCharacterRender(0, 0);
    {
      CCharacterRender* render = NpcCharacterRender(this);
      render->position = this->placement.position;
    }
    NpcCharacterRender(this)->job = this->job;
    NpcCharacterRender(this)->appearance[0] = this->sex;
    NpcCharacterRender(this)->appearance[1] = this->headType;
    NpcCharacterRender(this)->appearance[2] = entry->bodyPalette;
    NpcCharacterRender(this)->appearance[3] = entry->headPalette;
    NpcCharacterRender(this)->lowerHeadgear = entry->accessory;
    NpcCharacterRender(this)->upperHeadgear = entry->accessory2;
    NpcCharacterRender(this)->middleHeadgear = entry->accessory3;
    NpcCharacterRender(this)->SetRobe(entry->robe);
    NpcCharacterRender(this)->bodyCostume = entry->bodyCostume;
    return;
  }
  case AM_STANDENTRY:
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    if (this->characterRender == nullptr) {
      return;
    }
    {
      const ActorStandEntry* entry = reinterpret_cast<const ActorStandEntry*>(b);
      {
        CCharacterRender* render = NpcCharacterRender(this);
        render->position = this->placement.position;
      }
      NpcCharacterRender(this)->job = this->job;
      NpcCharacterRender(this)->appearance[0] = this->sex;
      NpcCharacterRender(this)->appearance[1] = this->headType;
      NpcCharacterRender(this)->appearance[2] = entry->bodyPalette;
      NpcCharacterRender(this)->appearance[3] = entry->headPalette;
      NpcCharacterRender(this)->lowerHeadgear = entry->accessory;
      NpcCharacterRender(this)->upperHeadgear = entry->accessory2;
      NpcCharacterRender(this)->middleHeadgear = entry->accessory3;
      NpcCharacterRender(this)->SetRobe(entry->robe);
      NpcCharacterRender(this)->bodyCostume = entry->bodyCostume;
    }
    return;
  case AM_INITMOVEENTRY:
  case AM_INITMOVEENTRY2:
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    if (this->characterRender != nullptr) {
      return;
    }
    this->characterRender = new CCharacterRender(0, 0);
    {
      const ActorMoveEntry* entry = reinterpret_cast<const ActorMoveEntry*>(b);
      {
        CCharacterRender* render = NpcCharacterRender(this);
        render->position = this->placement.position;
      }
      NpcCharacterRender(this)->job = this->job;
      NpcCharacterRender(this)->appearance[0] = this->sex;
      NpcCharacterRender(this)->appearance[1] = this->headType;
      NpcCharacterRender(this)->appearance[2] = entry->bodyPalette;
      NpcCharacterRender(this)->appearance[3] = entry->headPalette;
      NpcCharacterRender(this)->lowerHeadgear = entry->accessory;
      NpcCharacterRender(this)->upperHeadgear = entry->accessory2;
      NpcCharacterRender(this)->middleHeadgear = entry->accessory3;
      NpcCharacterRender(this)->SetRobe(entry->robe);
      NpcCharacterRender(this)->bodyCostume = entry->bodyCostume;
    }
    return;
  case AM_MOVEENTRY:
  case AM_MOVEENTRY2:
    this->CGameActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    if (this->characterRender == nullptr) {
      return;
    }
    {
      const ActorMoveEntry* entry = reinterpret_cast<const ActorMoveEntry*>(b);
      {
        CCharacterRender* render = NpcCharacterRender(this);
        render->position = this->placement.position;
      }
      NpcCharacterRender(this)->job = this->job;
      NpcCharacterRender(this)->appearance[0] = this->sex;
      NpcCharacterRender(this)->appearance[1] = this->headType;
      NpcCharacterRender(this)->appearance[2] = entry->bodyPalette;
      NpcCharacterRender(this)->appearance[3] = entry->headPalette;
      NpcCharacterRender(this)->lowerHeadgear = entry->accessory;
      NpcCharacterRender(this)->upperHeadgear = entry->accessory2;
      NpcCharacterRender(this)->middleHeadgear = entry->accessory3;
      NpcCharacterRender(this)->SetRobe(entry->robe);
      NpcCharacterRender(this)->bodyCostume = entry->bodyCostume;
    }
    return;
  default:
    CNpc::SendMsg(sender, message, b, c, d, e, 0, 0);
    return;
  }
}

// OFFSET: 0x005A10B0
// FUNCTION: fn_03040
CCharacterNpc::CCharacterNpc() : CNpc() {
  this->characterRender = nullptr;
}

// OFFSET: 0x005A1180
// FUNCTION: fn_48489
CCharacterNpc::~CCharacterNpc() {
  if (this->characterRender) {
    delete this->characterRender;
    this->characterRender = nullptr;
  }
}

// OFFSET: 0x005A1950
// FUNCTION: fn_45475
void CGameActor::SetBodyPaletteName() {
}

// OFFSET: 0x005A1940
// FUNCTION: fn_45476
void CGameActor::SetBodyPalette(int) {
}
