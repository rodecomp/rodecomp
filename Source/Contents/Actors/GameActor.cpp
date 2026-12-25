#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/MousePointer.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/ProgressPacket.h"
#include "Render/Primitives/RenderQueues.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Actors/GameObject.h"
#include "Contents/Actors/ActorEntry.h"
#include "Contents/Actors/ActorEnums.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Camera/Camera.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/World/World.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Projection/RendererViewport.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/World/TerrainResource.h"
#include "Render/Textures/SpritePixels.h"
#include "Utility/Math/AffineMatrix.h"
#include "Contents/Monster/ChampionMonsterMgr.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/Pc.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Effects/Skills/EnergyOrbEffect.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Effects/Core/MsgEffect.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMgr.h"
#include "Network/Connection/Connection.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Shop/UIMerchantShopTitle.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Contents/Movement/TerrainPathSearch.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Actors/ActorPickNode.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "Contents/Actors/EffectActors.h"
#include "Contents/Effects/Skills/TetraBallEffect.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skills/ClientSkills.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Actors/ActorNameCard.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Utility/Math/ClientAngles.h"
#include "Resource/MSGSTRINGID.h"
#include "Contents/Effects/Skills/PartyMemberEffects.h"
#include "Contents/Effects/Skills/WhirlwindEffect.h"
#include "Client/Application/LaunchInfo.h"
#include <algorithm>
#include "UI/Chat/UINewChatWnd.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <new>
#include <string>
#include <timeapi.h>
#include <utility>
#include <windows.h>


namespace {
  // VTABLE: vt_01828
  class CGameObjectIDGenerator {
  public:
    virtual ~CGameObjectIDGenerator();
    /* 0008 */ std::uint64_t nextIdentity = 0;
  };

  // GLOBAL: gl_25444
  CGameObjectIDGenerator g_gameObjectIdGenerator;
}

// GLOBAL: gl_24538
float g_cotangent = 0.16f;

namespace {
struct PrimitivePoolAccess : RenderPrimitivePool {
  // INLINED
  inline RenderPrimitive* AcquireLocal() {
    if (this->m_commands.end() == this->m_current) {
      this->m_commands.emplace_back();
      this->m_current = this->m_commands.end();
      return &this->m_commands.back();
    }

    RenderPrimitive* command = &*this->m_current;
    ++this->m_current;
    new (command) RenderPrimitive;

    return command;
  }
};
}

// OFFSET: 0x00CA8600
// FUNCTION: fn_20989
CGameObject::CGameObject() : identity(++g_gameObjectIdGenerator.nextIdentity) {
}
// OFFSET: 0x00CA8730
// FUNCTION: fn_20991
CRenderObject::CRenderObject() : placement{{0.0f, 0.0f, 0.0f}} {
  this->render.sprite = nullptr;
  this->render.action = nullptr;
  this->Reset();
}

// OFFSET: 0x00CA8EC0
// FUNCTION: fn_20995
CGameObject::~CGameObject() = default;

// OFFSET: 0x00CA8ED0
// FUNCTION: fn_20996
CGameObjectIDGenerator::~CGameObjectIDGenerator() {
}

// OFFSET: 0x00CA8F90
// FUNCTION: fn_20998
CRenderObject::~CRenderObject() {
  if (this->render.sprite) {
    this->render.sprite->Unlock();
  }

  if (this->render.action) {
    this->render.action->Unlock();
  }
}

// OFFSET: 0x00CAFD20
// FUNCTION: fn_21087
bool CGameObject::OnProcess() {
  return true;
}

// OFFSET: 0x00CBF850
// FUNCTION: fn_21113
void CGameObject::SendMsg(CGameObject*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t) {
}

// OFFSET: 0x00CB20A0
// FUNCTION: fn_21101
void CGameObject::Render(int) {
}

// OFFSET: 0x00CABF10
// FUNCTION: fn_21041
int CGameObject::GetDir(float rot) {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  int longitude = 0;

  if (gameMode) {
    longitude = static_cast<int>(-gameMode->camera->camera.yaw - rot);

    while (longitude < 0) {
      longitude += 360;
    }

    while (longitude >= 360) {
      longitude -= 360;
    }
  }

  return longitude;
}

// OFFSET: 0x00CAB740
// FUNCTION: fn_21029
int CGameObject::Get8Dir2(float rot, int flag) {
  CGameMode* gameMode = g_modeMgr.GetGameMode();

  if (!gameMode) {
    return SPRITE_DIR_DOWN;
  }

  float relative = -gameMode->camera->camera.yaw - rot;

  while (relative < 0.0f) {
    relative += 360.0f;
  }

  while (relative >= 360.0f) {
    relative -= 360.0f;
  }

  if (flag != 0) {
    if (relative < 22.5f || relative > 337.5f) {
      return SPRITE_DIR_DOWN;
    }

    return static_cast<int>((static_cast<double>(relative) + 22.5) / 45.0);
  }

  return static_cast<int>(relative / 45.0f);
}

// OFFSET: 0x00CAB7F0
// FUNCTION: fn_21030
int CGameActor::Get8Dir(float angle) {
  CGameMode* gameMode = g_modeMgr.GetGameMode();

  if (!gameMode) {
    return SPRITE_DIR_DOWN;
  }

  float relative = -gameMode->camera->camera.yaw - angle;

  while (relative < 0.0f) {
    relative += 360.0f;
  }

  while (relative >= 360.0f) {
    relative -= 360.0f;
  }

  if ((g_session.IsPlayerJob(this->GetEffectiveJob(-1)) && (this->render.animation == 0 || this->render.animation == 8 || this->render.animation == 16)) ||
      (this->GetEffectiveJob(-1) > JT_WARPNPC && this->GetEffectiveJob(-1) < JT_MON_BEGIN && this->render.animation == 0) ||
      (g_session.IsHirelingJob(this->GetEffectiveJob(-1)) &&
       (this->render.animation == 0 || this->render.animation == 8 || this->render.animation == 16))) {
    if (relative < 22.5f || relative > 337.5f) {
      return SPRITE_DIR_DOWN;
    }

    return static_cast<int>((static_cast<double>(relative) + 22.5) / 45.0);
  }

  return static_cast<int>(relative / 45.0f);
}

// OFFSET: 0x00CAB920
// FUNCTION: fn_21031
int CGameObject::Get8Dir(float angle) {
  CGameMode* gameMode = g_modeMgr.GetGameMode();

  if (gameMode) {
    float relative = -gameMode->camera->camera.yaw - angle;

    while (relative < 0.0f) {
      relative += 360.0f;
    }

    while (relative >= 360.0f) {
      relative -= 360.0f;
    }

    return static_cast<int>(relative / 45.0f);
  }

  return SPRITE_DIR_DOWN;
}

// OFFSET: 0x00CB20B0
// FUNCTION: fn_21102
void CRenderObject::Render(int argument) {
  if (this->render.visible != 0) {
    this->DrawShadow(argument, this->render.scale);
    this->DrawSprite(argument, false, 0.0f);
  }
}


// OFFSET: 0x00CB20F0
// FUNCTION: fn_21103
void CRenderObject::DrawSprite(int argument, bool seasonal, float offset) {
  const float* matrix = reinterpret_cast<const float*>(argument);
  CActRes* action = this->render.action;
  CSprRes* sprite = this->render.sprite;

  if (g_session.guildLeader == 1 && seasonal == true) {
    SYSTEMTIME time;
    GetLocalTime(&time);
    int job;
    if (time.wDay % 3 == 0) {
      job = JT_TURTLE_GENERAL;
    } else if (time.wDay % 3 == 1) {
      job = JT_DRACULA;
    } else {
      job = JT_DARK_LORD;
    }

    char path[256];
    std::sprintf(path, "몬스터\\%s.act", g_session.GetJobName(job, -1));
    action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
    std::sprintf(path, "몬스터\\%s.spr", g_session.GetJobName(job, -1));
    sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
  }

  const ActionFrame& frame = action->Frame(this->render.previousAnimation, this->render.curMotion);

  const float* origin = &this->placement.position.x;
  vector3d position;
  position.x = origin[0] * matrix[0] + origin[1] * matrix[3] + origin[2] * matrix[6] + matrix[9];
  position.y = origin[0] * matrix[1] + origin[1] * matrix[4] + origin[2] * matrix[7] + matrix[10];
  position.z = origin[0] * matrix[2] + origin[1] * matrix[5] + origin[2] * matrix[8] + matrix[11];

  float x;
  float y;
  float reciprocalDepth;
  g_renderer->ProjectViewport(origin, matrix, &x, &y, &reciprocalDepth);
  float distanceScale = g_renderer->ScaleDistance(reciprocalDepth);

  float extra = offset;
  if (CEffect* effect = g_effectMgr->Find(static_cast<int>(this->render.accountId), EF_CHANGE_SIZE)) {
    extra += effect->scaleParameter;
  }
  if (g_championMonsterMgr->IsChampion(static_cast<int>(this->render.spriteJob))) {
    extra += g_championMonsterMgr->GetValue(static_cast<int>(this->render.spriteJob));
  }
  if (0.0f != extra) {
    distanceScale *= extra;
  }

  this->render.distanceScale = distanceScale / g_heightScale;
  const float scale =
    g_renderer->UiScaleX() * (static_cast<float>(this->render.spriteOffsetX) * this->render.scale) * this->render.distanceScale;

  bool drawn = false;
  RenderBounds bounds;
  bounds.left = static_cast<float>(g_renderer->viewport.width);
  bounds.top = static_cast<float>(g_renderer->viewport.height);
  bounds.right = 0.0f;
  bounds.bottom = 0.0f;
  bounds.offset = reciprocalDepth;
  this->ScaleByPulse(distanceScale);

  for (int index = 0; index < frame.cellCount; ++index) {
    const SpriteFrameCell& cell = frame.Cell(index);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    float bottomRhw;
    float topRhw;
    SpriteQuad quad;
    tagRECT box;
    std::uint32_t color;
    if (!this->PrepareSprite(
          index, index, distanceScale, cell, x, y, &position.x, scale, &bottomRhw, &topRhw, image, &quad, &box, &color, 0, 0, 0
        )) {
      continue;
    }

    drawn = true;
    quad.image = image;
    if (this->render.trackBounds != 0) {
      const float minX = quad.left < quad.right ? quad.left : quad.right;
      const float maxX = quad.left > quad.right ? quad.left : quad.right;
      if (bounds.left > minX) {
        bounds.left = minX;
      }
      if (bounds.top > quad.top) {
        bounds.top = quad.top;
      }
      if (maxX > bounds.right) {
        bounds.right = maxX;
      }
      if (quad.bottom > bounds.bottom) {
        bounds.bottom = quad.bottom;
      }
    }

    const std::uint32_t* palette = sprite->palette;
    if (this->render.bodyPalette != 0) {
      palette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(this->objectName.c_str()))->palette;
    }

    int blend = RSF_ALPHA | RSF_DEPTH_SORTED;
    this->DrawSpriteEffects(&quad, &cell, &box, scale, bottomRhw, topRhw, palette, image, &blend, color);

    if (this->render.spriteJob == JT_MOB_TOMB) {
      quad.bottomRhw = bottomRhw - 0.0000003f;
      quad.topRhw = topRhw - 0.0000003f;
    }

    if (g_session.IsScreenShakeActive()) {
      quad.angle = 180.0f;
      this->DrawQuad(quad, palette, blend, (x - quad.right) + (x - quad.left), (y - quad.bottom) + (y - quad.top), 0);
    } else {
      this->DrawQuad(quad, palette, blend, 0.0f, 0.0f, 0);
    }

    SpriteQuad overlay = quad;
    if ((this->render.flags & 0x100) != 0) {
      bool draw = true;
      if (this->render.effectPhase <= 5) {
        overlay.color = (static_cast<short>(this->render.effectPhase * 50) << 24) + 0xFFFFFF;
      } else if (this->render.effectPhase <= 8) {
        overlay.color = 0xFFFFFFFF;
      } else if (this->render.effectPhase <= 11) {
        overlay.color = (static_cast<short>(895 - this->render.effectPhase * 80) << 24) + 0xFFFFFF;
      } else {
        draw = false;
      }

      if (draw) {
        this->DrawQuad(overlay, palette, 5, 0.0f, 0.0f, 0);
      }
    }

    if ((this->render.flags & 0x4000) != 0) {
      this->DrawTintedQuad(overlay, 5, 5, 255, palette);
    }

    if ((this->render.flags & 0x40000) != 0) {
      this->DrawTintedQuad(overlay, 255, 5, 5, palette);
    }
  }

  if (drawn) {
    this->SetRenderInfo(&bounds.left, x, y);
  } else {
    this->SetTlvert(x, y);
  }

  this->render.flagsResetPending = 1;
}

// OFFSET: 0x00CB2830
// FUNCTION: fn_21104
void CGameActor::RenderMercenary(const float* matrix, int job) {
  const float* origin = &this->placement.position.x;
  vector3d position;
  position.x = origin[0] * matrix[0] + origin[1] * matrix[3] + origin[2] * matrix[6] + matrix[9];
  position.y = origin[0] * matrix[1] + origin[1] * matrix[4] + origin[2] * matrix[7] + matrix[10];
  position.z = origin[0] * matrix[2] + origin[1] * matrix[5] + origin[2] * matrix[8] + matrix[11];

  float x;
  float y;
  float reciprocalDepth;
  g_renderer->ProjectViewport(origin, matrix, &x, &y, &reciprocalDepth);
  const float distanceScale = g_renderer->ScaleDistance(reciprocalDepth);
  this->render.distanceScale = distanceScale / g_heightScale;
  const float scale =
    g_renderer->UiScaleX() * (static_cast<float>(this->render.spriteOffsetX) * this->render.scale) * this->render.distanceScale;

  char path[256];
  char accessory[256];
  const ActionFrame* bodyFrame;
  const ActionFrame* headFrame;
  int headOffsetX;
  int headOffsetY;
  int accessoryOffsetX;
  int accessoryOffsetY;

  for (char layer = 0; layer < 8; ++layer) {
    int offsetX = 0;
    int offsetY = 0;

    if (layer >= 5 && job != JT_MER_ARCHER10 && job != JT_MER_LANCER10 && job != JT_MER_SWORDMAN10) {
      continue;
    }

    CSprRes* sprite;
    CActRes* action;
    const ActionFrame* frame;

    if (layer == 0) {
      sprite = this->render.sprite;
      action = this->render.action;
      frame = &action->Frame(this->render.previousAnimation, this->render.curMotion);
      if (this->render.previousAnimation < 8) {
        frame = &action->Frame(this->render.previousAnimation, 0);
      }
      bodyFrame = frame;
    } else if (layer == 1) {
      if (job >= JT_MER_ARCHER01 && job <= JT_MER_ARCHER10) {
        std::sprintf(path, "인간족\\머리통\\여\\%d_여.act", job % 23 + 1);
        action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
        std::sprintf(path, "인간족\\머리통\\여\\%d_여.spr", job % 23 + 1);
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
      } else {
        std::sprintf(path, "인간족\\머리통\\남\\%d_남.act", job % 23 + 1);
        action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
        std::sprintf(path, "인간족\\머리통\\남\\%d_남.spr", job % 23 + 1);
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
      }

      frame = &action->Frame(this->render.previousAnimation, this->render.curMotion);
      if (this->render.previousAnimation < 8) {
        frame = &action->Frame(this->render.previousAnimation, 0);
      }
      headFrame = frame;

      if (headFrame->anchorCount != 0 && bodyFrame->anchorCount != 0 && headFrame->anchors[0].attachmentId == bodyFrame->anchors[0].attachmentId) {
        headOffsetX = bodyFrame->anchors[0].x - headFrame->anchors[0].x;
        headOffsetY = bodyFrame->anchors[0].y - headFrame->anchors[0].y;
      }
      offsetX = headOffsetX;
      offsetY = headOffsetY;
    } else if (layer == 2) {
      if (job >= JT_MER_ARCHER01 && job <= JT_MER_ARCHER10) {
        std::sprintf(path, "인간족\\용병\\활용병_활.act");
        action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
        std::sprintf(path, "인간족\\용병\\활용병_활.spr");
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
      } else if (job >= JT_MER_LANCER01 && job <= JT_MER_LANCER10) {
        std::sprintf(path, "인간족\\용병\\창용병_창.act");
        action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
        std::sprintf(path, "인간족\\용병\\창용병_창.spr");
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
      } else {
        std::sprintf(path, "인간족\\용병\\검용병_검.act");
        action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
        std::sprintf(path, "인간족\\용병\\검용병_검.spr");
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
      }
      frame = &action->Frame(this->render.previousAnimation, this->render.curMotion);
    } else if (layer == 3) {
      if (job >= JT_MER_ARCHER01 && job <= JT_MER_ARCHER10) {
        continue;
      }

      if (job >= JT_MER_LANCER01 && job <= JT_MER_LANCER10) {
        std::sprintf(path, "인간족\\용병\\창용병_창_검광.act");
        action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
        std::sprintf(path, "인간족\\용병\\창용병_창_검광.spr");
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
      } else {
        std::sprintf(path, "인간족\\용병\\검용병_검_검광.act");
        action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
        std::sprintf(path, "인간족\\용병\\검용병_검_검광.spr");
        sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));
      }
      frame = &action->Frame(this->render.previousAnimation, this->render.curMotion);
    } else if (layer == 4) {
      switch (job) {
      case JT_MER_ARCHER01:
        std::sprintf(accessory, "여\\여_털모자");
        break;
      case JT_MER_ARCHER02:
        std::sprintf(accessory, "여\\여_골든헤드기어");
        break;
      case JT_MER_ARCHER03:
        std::sprintf(accessory, "여\\여_대형금방울");
        break;
      case JT_MER_ARCHER04:
        std::sprintf(accessory, "여\\여_엘리스모자");
        break;
      case JT_MER_ARCHER05:
        std::sprintf(accessory, "여\\여_가부키가면");
        break;
      case JT_MER_ARCHER06:
        std::sprintf(accessory, "여\\여_여왕의투구");
        break;
      case JT_MER_ARCHER07:
        std::sprintf(accessory, "여\\여_지르타스가면");
        break;
      case JT_MER_ARCHER08:
        std::sprintf(accessory, "여\\여_실버티아라");
        break;
      case JT_MER_ARCHER09:
        std::sprintf(accessory, "여\\여_고양이모자");
        break;
      case JT_MER_ARCHER10:
        std::sprintf(accessory, "여\\여_예쁜리본");
        break;
      case JT_MER_LANCER01:
        std::sprintf(accessory, "남\\남_간호모");
        break;
      case JT_MER_LANCER02:
        std::sprintf(accessory, "남\\남_검은눈가리개");
        break;
      case JT_MER_LANCER03:
        std::sprintf(accessory, "남\\남_고블린가면4호");
        break;
      case JT_MER_LANCER04:
        std::sprintf(accessory, "남\\남_양모자");
        break;
      case JT_MER_LANCER05:
        std::sprintf(accessory, "남\\남_귀찮은너구리");
        break;
      case JT_MER_LANCER06:
        std::sprintf(accessory, "남\\남_돈잃은자의마음");
        break;
      case JT_MER_LANCER07:
        std::sprintf(accessory, "남\\남_마리오넷모자");
        break;
      case JT_MER_LANCER08:
        std::sprintf(accessory, "남\\남_라이온마스크");
        break;
      case JT_MER_LANCER09:
        std::sprintf(accessory, "남\\남_클로스헬멧");
        break;
      case JT_MER_LANCER10:
        std::sprintf(accessory, "남\\남_로드카호의뿔");
        break;
      case JT_MER_SWORDMAN01:
        std::sprintf(accessory, "남\\남_반창고");
        break;
      case JT_MER_SWORDMAN02:
        std::sprintf(accessory, "남\\남_분노입");
        break;
      case JT_MER_SWORDMAN03:
        std::sprintf(accessory, "남\\남_코끼리모자");
        break;
      case JT_MER_SWORDMAN04:
        std::sprintf(accessory, "남\\남_야구모자");
        break;
      case JT_MER_SWORDMAN05:
        std::sprintf(accessory, "남\\남_장례건");
        break;
      case JT_MER_SWORDMAN06:
        std::sprintf(accessory, "남\\남_부용");
        break;
      case JT_MER_SWORDMAN07:
        std::sprintf(accessory, "남\\남_타이거마스크");
        break;
      case JT_MER_SWORDMAN08:
        std::sprintf(accessory, "남\\남_초승달투구");
        break;
      case JT_MER_SWORDMAN09:
        std::sprintf(accessory, "남\\남_엔젤링모자");
        break;
      case JT_MER_SWORDMAN10:
        std::sprintf(accessory, "남\\남_태양신의모자");
        break;
      }
    } else if (layer == 5) {
      switch (job) {
      case JT_MER_ARCHER10:
        std::sprintf(accessory, "여\\여_꽃잎");
        break;
      case JT_MER_LANCER10:
        std::sprintf(accessory, "남\\남_토스트");
        break;
      }
    } else if (layer == 6) {
      switch (job) {
      case JT_MER_ARCHER10:
        std::sprintf(accessory, "여\\여_요정의귀");
        break;
      case JT_MER_LANCER10:
      case JT_MER_SWORDMAN10:
        std::sprintf(accessory, "남\\남_요정의귀");
        break;
      }
    } else if (layer == 7) {
      switch (job) {
      case JT_MER_ARCHER10:
        std::sprintf(accessory, "여\\여_미스틱로즈");
        break;
      case JT_MER_LANCER10:
        std::sprintf(accessory, "남\\남_타키우스눈가리개");
        break;
      case JT_MER_SWORDMAN10:
        std::sprintf(accessory, "남\\남_사이클롭스아이");
        break;
      }
    }

    if (layer >= 4) {
      std::sprintf(path, "악세사리\\%s.act", accessory);
      action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path));
      std::sprintf(path, "악세사리\\%s.spr", accessory);
      sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path));

      frame = &action->Frame(this->render.previousAnimation, this->render.curMotion);
      if (this->render.previousAnimation < 8) {
        frame = &action->Frame(this->render.previousAnimation, 0);
      }

      const ActionFrame* current = frame;
      if (current->anchorCount != 0 && headFrame->anchorCount != 0 && current->anchors[0].attachmentId == headFrame->anchors[0].attachmentId) {
        accessoryOffsetX = headFrame->anchors[0].x - current->anchors[0].x;
        accessoryOffsetY = headFrame->anchors[0].y - current->anchors[0].y;
      }
      offsetX = headOffsetX + accessoryOffsetX;
      offsetY = headOffsetY + accessoryOffsetY;
    }

    bool drawn = false;
    float bounds[5];
    bounds[0] = static_cast<float>(g_renderer->viewport.width);
    bounds[1] = static_cast<float>(g_renderer->viewport.height);
    bounds[2] = 0.0f;
    bounds[3] = 0.0f;
    bounds[4] = reciprocalDepth;

    for (int index = 0; index < frame->cellCount; ++index) {
      const SpriteFrameCell& cell = frame->Cell(index);
      if (cell.image == -1) {
        continue;
      }

      const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
      float bottomRhw;
      float topRhw;
      SpriteQuad quad;
      tagRECT box;
      union {
        std::uint32_t color;
        SpriteColor colorChannels;
      };
      if (!this->PrepareSprite(index, index, distanceScale, cell, x, y, &position.x, scale, &bottomRhw, &topRhw, image, &quad, &box, &color, offsetX, offsetY, 0)) {
        continue;
      }

      drawn = true;
      int blend = RSF_ALPHA | RSF_DEPTH_SORTED;
      if (colorChannels.alpha < 0xFF) {
        blend = 1;
      }
      quad.image = image;

      if (layer >= 4) {
        blend = 1;
        const float bias = static_cast<float>(layer - 4) * 0.00004f + 0.0001f;
        quad.bottomRhw += bias;
        quad.topRhw += bias;
      }

      if (this->render.trackBounds != 0) {
        const float minX = quad.left < quad.right ? quad.left : quad.right;
        const float maxX = quad.left > quad.right ? quad.left : quad.right;
        if (bounds[0] > minX) {
          bounds[0] = minX;
        }
        if (bounds[1] > quad.top) {
          bounds[1] = quad.top;
        }
        if (maxX > bounds[2]) {
          bounds[2] = maxX;
        }
        if (quad.bottom > bounds[3]) {
          bounds[3] = quad.bottom;
        }
      }

      const std::uint32_t* palette = sprite->palette;
      if (this->render.bodyPalette != 0) {
        palette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(this->objectName.c_str()))->palette;
      }

      if (layer <= 1) {
        this->DrawPulseOutline(cell, &box, scale, bottomRhw, topRhw, palette, image, color);
      }

      if (g_session.IsScreenShakeActive()) {
        this->DrawFlippedQuad(quad, palette, blend, x, y, 0);
      } else {
        this->DrawQuad(quad, palette, blend, 0.0f, 0.0f, 0);
      }
    }

    if (drawn) {
      this->SetRenderInfo(bounds, x, y);
    } else {
      this->SetTlvert(x, y);
    }
  }

  this->render.flagsResetPending = 1;
}

// INLINED
static float PulsedScale(CRenderObject* object, float scale) {
  object->ScaleByPulse(scale);
  return scale;
}

// OFFSET: 0x00CB35F0
// FUNCTION: fn_21105
void CRenderObject::DrawShadow(int argument, float scale) {
  if (this->render.spriteJob == JT_MOB_TOMB || this->render.shadowVisible == 0 || this->render.shadowScale == 0.0f || scale == 0.0f) {
    return;
  }

  const float* matrix = reinterpret_cast<const float*>(argument);
  const float z = this->placement.position.z;
  const float height = g_modeMgr.GetGameMode()->scene->terrain->Height(this->placement.position.x, this->placement.position.z);
  vector3d position{this->placement.position.x, height, z};
  float depth = height * matrix[5];
  depth += position.x * matrix[2];
  depth += z * matrix[8];
  depth += matrix[11];

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&position.x, matrix, &screenX, &screenY, &reciprocalDepth);
  const float distanceScale = g_renderer->ScaleDistance(reciprocalDepth);

  CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("shadow.spr"));
  CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load("shadow.act"));
  const SpriteFrameCell& cell = action->Frame(0, 0).Cell(0);
  if (cell.image == -1) {
    return;
  }

  const SpriteRleImage* image = sprite->images[cell.imageType][0];
  const float pulse = PulsedScale(this, 1.0f);
  const double factor = distanceScale;
  const double size = pulse * scale * this->render.shadowScale;

  const float top = static_cast<float>(cell.y * factor * cell.scaleY * size + screenY);
  const float bottom = static_cast<float>(((image->doubleHeight + 1) * image->height + cell.y) * factor * cell.scaleY * size + screenY + 1.0);
  const float left = static_cast<float>(cell.x * factor * cell.scaleX * size + screenX);
  const float right = static_cast<float>(((image->doubleWidth + 1) * image->width + cell.x) * factor * cell.scaleX * size + screenX + 1.0);
  if (top >= static_cast<float>(g_renderer->viewport.height) || bottom <= 0.0f || left >= static_cast<float>(g_renderer->viewport.width) || right <= 0.0f) {
    return;
  }

  SpriteQuad quad;
  quad.top = top;
  quad.bottom = bottom;
  quad.left = static_cast<float>(this->render.spriteOffsetX) + left;
  quad.right = static_cast<float>(this->render.spriteOffsetX) + right;
  quad.color = (((((cell.colorChannels.alpha << 8) + cell.colorChannels.red) << 8) + cell.colorChannels.green) << 8) + cell.colorChannels.blue;
  quad.bottomRhw = g_projectionDepthNumerator / (depth - (bottom - screenY) * g_cotangent) + 0.00001f;
  quad.topRhw = g_projectionDepthNumerator / (depth - (top - screenY) * g_cotangent) + 0.00001f;
  quad.angle = static_cast<float>(cell.rotation);
  quad.image = image;

  if (g_session.IsScreenShakeActive()) {
    this->DrawFlippedQuad(quad, sprite->palette, 257, screenX, screenY, 0);
    return;
  }

  this->DrawQuad(quad, sprite->palette, 257, 0.0f, 0.0f, 0);
}

// OFFSET: 0x00CA9E50
// FUNCTION: fn_21013
void CRenderObject::RenderBlur(
  const SpriteFrameCell* cell, const tagRECT* box, float offset, float bottomRhw, float topRhw, const std::uint32_t* palette,
  const SpriteRleImage* image, float scale, short shift
) {
  if ((this->render.flags & 0x1000) == 0) {
    return;
  }

  bottomRhw += 0.1f;
  topRhw += 0.1f;

  SpriteQuad quad;
  for (int direction = 1; direction <= 4; ++direction) {
    const float distance = static_cast<float>(this->render.effectPhase) * scale;
    CGameMode* mode = g_modeMgr.GetGameMode();
    const float spread = 400.0f / mode->camera->camera.desiredDistance * distance;
    short alpha = static_cast<short>((30 - this->render.effectPhase) * 5);
    if (alpha < 0) {
      alpha = 0;
    }

    if (direction == 1) {
      quad.top = static_cast<float>(box->top);
      quad.left = static_cast<float>(box->left) + offset + spread;
      quad.bottom = static_cast<float>(box->bottom);
      quad.right = static_cast<float>(box->right) + offset + spread;
    } else if (direction == 2) {
      quad.top = static_cast<float>(box->top);
      quad.left = static_cast<float>(box->left) + offset - spread;
      quad.bottom = static_cast<float>(box->bottom);
      quad.right = static_cast<float>(box->right) + offset - spread;
    } else if (direction == 3) {
      quad.top = static_cast<float>(box->top) + spread;
      quad.bottom = static_cast<float>(box->bottom) + spread;
      quad.left = static_cast<float>(box->left) + offset;
      quad.right = static_cast<float>(box->right) + offset;
    } else if (direction == 4) {
      quad.top = static_cast<float>(box->top) - spread;
      quad.bottom = static_cast<float>(box->bottom) - spread;
      quad.left = static_cast<float>(box->left) + offset;
      quad.right = static_cast<float>(box->right) + offset;
    }

    quad.image = image;
    quad.color = (alpha << 24) + 0xFFFFFF;
    quad.top -= static_cast<float>(shift);
    quad.bottom -= static_cast<float>(shift);
    quad.bottomRhw = bottomRhw;
    quad.topRhw = topRhw;
    quad.angle = static_cast<float>(cell->rotation + static_cast<int>(this->render.spriteAngle));
    this->DrawQuad(quad, palette, 0x201, 0.0f, 0.0f, 0);
  }
}

// OFFSET: 0x00CB39A0
// FUNCTION: fn_21106
void CRenderObject::DrawQuad(const SpriteQuad& quad, const std::uint32_t* palette, int blend, float offsetX, float offsetY, int depthOffset) {
  SpriteAtlasRecord record{};
  const SpriteRleImage* image = quad.image;
  CTexture* texture = image->surface;
  if (!texture) {
    texture = g_renderer->atlas.Find(image, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, palette, record);
    }
  } else {
    record.u0 = 0.0f;
    record.v0 = 0.0f;
    record.u1 = static_cast<float>(image->surface->ImageWidth()) /
                static_cast<float>(image->surface->TextureWidth());
    record.v1 = static_cast<float>(image->surface->ImageHeight()) /
                static_cast<float>(image->surface->TextureHeight());
  }

  const double rhwBias = depthOffset * 0.0002;
  const float bottomRhw = static_cast<float>(rhwBias + quad.bottomRhw);
  const double depthBias = depthOffset * 0.000001;
  const float topRhw = static_cast<float>(quad.topRhw + rhwBias);
  const float bottomZ = RhwToDepth(static_cast<float>(depthBias + quad.bottomRhw));
  const float topZ = RhwToDepth(static_cast<float>(quad.topRhw + depthBias));

  RenderPrimitive* primitive = static_cast<PrimitivePoolAccess&>(g_renderer->primitives).AcquireLocal();
  RenderVertex* vertices = primitive->vertices;
  primitive->texture = texture;

  if (quad.angle != 0.0f) {
    const float cosine = ClientCosine(static_cast<int>(quad.angle));
    const float sine = ClientSine(static_cast<int>(quad.angle));
    const float halfWidth = (quad.right - quad.left) * 0.5f;
    const float halfHeight = (quad.bottom - quad.top) * 0.5f;
    const float centerX = quad.left + halfWidth + offsetX;
    const float centerY = quad.top + halfHeight + offsetY;

    const float x1cos = -halfWidth * cosine;
    const float x1sin = -halfWidth * sine;
    const float x2cos = halfWidth * cosine;
    const float x2sin = halfWidth * sine;
    const float y1sin = -halfHeight * sine;
    const float y1cos = -halfHeight * cosine;
    const float y2sin = halfHeight * sine;
    const float y2cos = halfHeight * cosine;

    vertices[0].x = centerX + (x1cos - y1sin) + 0.5f;
    vertices[0].y = centerY + (x1sin + y1cos) + 0.5f;
    vertices[1].x = centerX + (x2cos - y1sin) + 0.5f;
    vertices[1].y = centerY + (x2sin + y1cos) + 0.5f;
    vertices[2].x = centerX + (x1cos - y2sin) + 0.5f;
    vertices[2].y = centerY + (x1sin + y2cos) + 0.5f;
    vertices[3].x = centerX + (x2cos - y2sin) + 0.5f;
    vertices[3].y = centerY + (x2sin + y2cos) + 0.5f;
  } else {
    vertices[0].x = quad.left + 0.5f;
    vertices[0].y = quad.top + 0.5f;
    vertices[1].x = quad.right + 0.5f;
    vertices[1].y = quad.top + 0.5f;
    vertices[2].x = quad.left + 0.5f;
    vertices[2].y = quad.bottom + 0.5f;
    vertices[3].x = quad.right + 0.5f;
    vertices[3].y = quad.bottom + 0.5f;
  }

  if (*palette == 0xD77B) {
    record.u1 -= 0.002f;
  }

  vertices[0].rhw = topRhw;
  vertices[0].z = topZ;
  vertices[0].u = record.u0;
  vertices[0].v = record.v0;
  vertices[0].diffuse = quad.color;
  vertices[1].rhw = topRhw;
  vertices[1].z = topZ;
  vertices[1].u = record.u1;
  vertices[1].v = record.v0;
  vertices[1].diffuse = quad.color;
  vertices[2].rhw = bottomRhw;
  vertices[2].z = bottomZ;
  vertices[2].u = record.u0;
  vertices[2].v = record.v1;
  vertices[2].diffuse = quad.color;
  vertices[3].rhw = bottomRhw;
  vertices[3].z = bottomZ;
  vertices[3].u = record.u1;
  vertices[3].v = record.v1;
  vertices[3].diffuse = quad.color;

  primitive->sourceBlend = 5;
  primitive->destinationBlend = blend != 5 ? 6 : 2;
  blend |= this->blendFlags;
  *reinterpret_cast<unsigned char*>(&primitive->depthFlags) = g_renderer->twoPass != 1;
  g_renderer->Submit(primitive, blend);
}

// OFFSET: 0x00CB3F40
// FUNCTION: fn_21107
void CRenderObject::DrawFlippedQuad(SpriteQuad& quad, const std::uint32_t* palette, int blend, float x, float y, int depthOffset) {
  quad.angle = 180.0f;
  this->DrawQuad(quad, palette, blend, (x - quad.right) + (x - quad.left), (y - quad.bottom) + (y - quad.top), depthOffset);
}


// OFFSET: 0x00CB3FA0
// FUNCTION: fn_21108
void CRenderObject::SetActionSpeed(float speed) {
  speed *= this->render.action->Speed(this->render.animation);

  if (g_replayAnimationScaling != 0) {
    speed *= Replay::Instance().AnimationScale();
  }

  if (speed > 0.0f) {
    this->render.speed = speed;
  }
}

// OFFSET: 0x00CB3FF0
// FUNCTION: fn_21109
void CRenderObject::SendValueMessage(int value, CGameObject* target) {
  if (target) {
    target->SendMsg(nullptr, AM_REQ_ATTACK, value, 0, 0, 0, 0, 0);
  }
}

// INLINED
static int ShapeShiftJob(const CGameActor& actor, int shapeShift) {
  switch (shapeShift) {
  case SHAPESHIFT_WEREWOLF:
    return JT_WEREWOLF;
  case SHAPESHIFT_WERERAPTOR:
    return JT_WERERAPTOR;
  default:
    return actor.job;
  }
}

// OFFSET: 0x00CB4070
// FUNCTION: fn_21110
void CGameActor::ApplySavedShapeShift() {
  const int pending = this->savedShapeShift;
  this->shapeShift = pending;
  this->savedShapeShift = SHAPESHIFT_NONE;
  this->render.isLieOnGround = false;
  this->render.trackBounds = 1;
  this->render.isMotionFreezed = false;
  this->render.specialMotionLocked = 0;

  this->SetSprJob(ShapeShiftJob(*this, pending));
  this->SetBodyPaletteName();

  if (this->render.state != ST_DEAD) {
    this->render.state = ST_STAND;
    this->SetState(ST_STAND, 1);
  }
}

// OFFSET: 0x00CB4100
// FUNCTION: fn_21111
void CAbleToMakeEffect::SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t, std::int64_t, std::int64_t, std::int64_t) {
  switch (message) {
    case AM_MASTER_DEAD:
      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
      }

      this->effectList.clear();
      break;

    case AM_MAKE_MAGIC_TARGET:
      if (!this->secondEffect) {
        this->secondEffect = this->LaunchEffect(static_cast<int>(b), vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (!this->secondEffect) {
          return;
        }
      }

      this->secondEffect->SendMsg(nullptr, AM_SET_DURATION, c, 0, 0);
      break;

    case AM_DELETE_MAGIC_TARGET:
      if (this->secondEffect) {
        const auto end = this->effectList.end();
        const auto it = std::find(this->effectList.begin(), end, this->secondEffect);
        if (it != end) {
          (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
          this->effectList.erase(it);
        }

        this->secondEffect = nullptr;
      }
      break;

    case AM_MAKE_BEGIN_SPELL:
      if (!this->firstEffect) {
        this->firstEffect = this->LaunchEffect(static_cast<int>(b), vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (!this->firstEffect) {
          return;
        }
      }

      if (b > 0) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, b, 0, 0, 0, 0, 0);
        this->firstEffect = this->LaunchEffect(static_cast<int>(b), vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (!this->firstEffect) {
          return;
        }
      }

      this->firstEffect->SendMsg(nullptr, AM_SET_DURATION, c, 0, 0);
      break;

    case AM_DELETE_BEGIN_SPELL:
      if (this->firstEffect) {
        const auto end = this->effectList.end();
        const auto it = std::find(this->effectList.begin(), end, this->firstEffect);
        if (it != end) {
          (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
          this->effectList.erase(it);
        }

        this->firstEffect = nullptr;
      }
      break;

    case AM_EFFECT_DEAD:
      if (sender) {
        CRagEffect* const effect = static_cast<CRagEffect*>(sender);
        for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
          if (*it == effect) {
            this->effectList.erase(it);

            if (this->firstEffect == effect) {
              this->firstEffect = nullptr;
            } else if (this->secondEffect == effect) {
              this->secondEffect = nullptr;
            }

            return;
          }
        }
      }
      break;

    case AM_DELETE_EFFECT:
      if (g_effectMgr->HasAllocator(static_cast<int>(b)) && sender) {
        g_effectMgr->Retire(static_cast<CRenderObject*>(sender)->render.accountId, static_cast<int>(b));
        return;
      }

      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        CRagEffect* const effect = *it;
        if (!effect) {
          this->effectList.erase(it);
        } else if (effect->type == b) {
          effect->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
          this->effectList.erase(it);
          return;
        }
      }
      break;

    case AM_DELETE_TAGGED_EFFECT:
      if (g_effectMgr->HasAllocator(static_cast<int>(c)) && sender) {
        g_effectMgr->Retire(static_cast<CRenderObject*>(sender)->render.accountId, static_cast<int>(b), static_cast<int>(c));
        return;
      }

      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        CRagEffect* const effect = *it;
        if (!effect) {
          this->effectList.erase(it);
        } else if (effect->tag == b &&
                   effect->type == c) {
          effect->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
          this->effectList.erase(it);
          return;
        }
      }
      break;

    case AM_EFFECT_LOOP_COUNT:
      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        CRagEffect* const effect = *it;
        if (!effect) {
          this->effectList.erase(it);
        } else if (effect->type == b) {
          effect->SendMsg(this, AM_EFFECT_LOOP_COUNT, b, c, 0);
        }
      }
      break;

    case AM_IS_HAVE_EFFECT: {
      int* effectId = reinterpret_cast<int*>(b);
      if (g_effectMgr->HasAllocator(static_cast<int>(b)) == true && sender) {
        if (g_effectMgr->Has(static_cast<CRenderObject*>(sender)->render.accountId, static_cast<int>(b)) == true) {
          *effectId = -1;
        }
        return;
      }

      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        CRagEffect* const effect = *it;
        if (!effect) {
          this->effectList.erase(it);
        } else if (*effectId == effect->type) {
          *effectId = -1;
          return;
        }
      }
      break;
    }
  }
}

// OFFSET: 0x00CADAC0
// FUNCTION: fn_52255
int CGameActor::TransformSlot(int efst) const {
  switch (efst) {
  case EFST_MONSTER_TRANSFORM:
    return 0;
  case EFST_KYOUGAKU:
    return 1;
  case EFST_ACTIVE_MONSTER_TRANSFORM:
    return 2;
  default:
    return 0;
  }
}

// OFFSET: 0x00CC3E10
// FUNCTION: fn_46351
void CGameActor::BeginVanish() {
  this->render.accountId = INVALID_AID;
  this->auraLevel = 0;
  this->render.shadowVisible = 0;
  this->vanishTime = static_cast<int>(timeGetTime() + 510);
  if (this->vanishTime == 0) {
    this->vanishTime = 1;
  }
}

namespace {
// INLINED
inline int Random(int range) {
  if (range == 0) {
    return 0;
  }

  const int value = rand() % range;
  return value >= 0 ? value : 0;
}
}

// OFFSET: 0x00CADC90
// FUNCTION: fn_21065
bool CSession::IsMonsterClass(int job) {
  if ((job > JT_MON_BEGIN && job < JT_MONSTER_LAST) ||
      (job >= JT_EXTENDED_JOB_NAME_START && job < JT_EXTENDED_JOB_NAME_END)) {
    return true;
  }
  return false;
}

// INLINED
static inline CWorld* GetModeWorld(const CGameMode* mode) {
  return mode->scene;
}

// OFFSET: 0x00CB4800
// FUNCTION: fn_21112
void CGameActor::SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  bool visible = true;
  CEffectMgr* effects;
  if (this->render.accountId != g_session.m_aid) {
    if (IsHiding(this->stateFlags) || IsCloaking(this->stateFlags) || IsInvisible(this->stateFlags)) {
      visible = false;
    }
  }

  switch (message) {
  case AM_EMOTION:
    break;
  case AM_DELETE_PROHIBITEFFECT:
    if (this->statusEffects[10] != 0) {
      g_modeMgr.GetGameMode()->scene->RemoveObject(this->statusEffects[10]);
    }
    break;
  case AM_MSGEFFECT_DEAD: {
    const auto it = std::find(this->msgEffectList.begin(), this->msgEffectList.end(), sender);
    if (it != this->msgEffectList.end()) {
      CGameObject* const effect = *it;
      if (this->statusEffects[1] == effect) {
        this->statusEffects[1] = 0;
      } else if (this->statusEffects[0] == effect) {
        this->statusEffects[0] = 0;
      } else if (this->statusEffects[2] == effect) {
        this->statusEffects[2] = 0;
      } else if (this->statusEffects[3] == effect) {
        this->statusEffects[3] = 0;
      } else if (this->statusEffects[4] == effect) {
        this->statusEffects[4] = 0;
      } else if (this->statusEffects[5] == effect) {
        this->statusEffects[5] = 0;
      } else if (this->statusEffects[6] == effect) {
        this->statusEffects[6] = 0;
      } else if (this->statusEffects[8] == effect) {
        this->statusEffects[8] = 0;
      } else if (this->statusEffects[9] == effect) {
        this->statusEffects[9] = 0;
      } else if (this->statusEffects[7] == effect) {
        this->statusEffects[7] = 0;
      } else if (this->statusEffects[10] == effect) {
        this->statusEffects[10] = 0;
      } else if (this->statusEffects[11] == effect) {
        this->statusEffects[11] = 0;
      } else if (this->statusEffects[12] == effect) {
        this->statusEffects[12] = 0;
      }
      this->msgEffectList.erase(it);
    }
    break;
  }
  case AM_SET_TARGET_AID:
    this->hitTargetAid = static_cast<int>(b);
    break;
  case AM_MAKE_NUMBER: {
    if ((g_session.GetSiegeMode() != 0 || g_session.GetBattleFieldMode() != 0) && g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) == 0) {
      break;
    }
    if (b == -29999) {
      break;
    }
    if (this->render.accountId == g_session.m_aid &&
        (g_session.HasActiveSkillEffect(EFST_ILLUSION) != 0 || g_session.HasActiveSkillEffect(EFST_PYREXIA) != 0)) {
      this->SpawnDamageDigits(reinterpret_cast<int>(sender), std::rand() % 22001 + 10000, static_cast<std::uint32_t>(c), static_cast<int>(d));
    } else {
      this->SpawnDamageDigits(reinterpret_cast<int>(sender), static_cast<int>(b), static_cast<std::uint32_t>(c), static_cast<int>(d));
    }
    break;
  }
  case AM_MVP: {
    CRagEffect* effect = this->LaunchEffect(EF_MVP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect != nullptr) {
      effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0);
    }
    break;
  }
  case AM_MAKE_MISS: {
    if (!g_serviceOptions.Get(TT_MISS_EFFECT_ON_OFF)) {
      break;
    }
    CGameObject* effect = mode->SpawnDamageMsgEffect(&this->placement.position, static_cast<int>(b), this->render.accountId);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    ++this->damageNumberCount;
    break;
  }
  case AM_MAKE_GUARD:
    this->LaunchEffect(EF_GUARD, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case AM_MAKE_LUCKY: {
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_LUCKY_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    break;
  }
  case AM_CASH_EMOTION: {
    if (mode == nullptr) {
      break;
    }
    if (!g_cashEmotionMgr->IsChatProhibitEmotion(static_cast<int>(c))) {
      CGameObject* effect = mode->SpawnCashEmotion(&this->placement.position, static_cast<int>(b), static_cast<int>(c), this->render.accountId);
      if (effect != nullptr) {
        this->msgEffectList.push_back(effect);
        effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
        break;
      }
    } else {
      if (this->statusEffects[10] != 0) {
        break;
      }
      CGameObject** slot = &this->statusEffects[10];
      *slot = mode->SpawnCashEmotion(&this->placement.position, static_cast<int>(b), static_cast<int>(c), this->render.accountId);
      if (*slot != nullptr) {
        this->msgEffectList.push_back(*slot);
        (*slot)->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
        break;
      }
    }
    mode->SendMsg(MM_PLAYER_EMOTION_END, 0, 0, 0, 0);
    break;
  }
  case AM_MAKE_CART: {
    if (IsHiding(this->stateFlags) || IsCloaking(this->stateFlags) || this->statusEffects[1] != 0) {
      break;
    }
    int cartEffectIds[14][2] = {
      {MAKETYPE_CART_EFFECT6, MAKETYPE_CART_EFFECT16},
      {MAKETYPE_CART_EFFECT, MAKETYPE_CART_EFFECT11},
      {MAKETYPE_CART_EFFECT2, MAKETYPE_CART_EFFECT12},
      {MAKETYPE_CART_EFFECT3, MAKETYPE_CART_EFFECT13},
      {MAKETYPE_CART_EFFECT4, MAKETYPE_CART_EFFECT14},
      {MAKETYPE_CART_EFFECT5, MAKETYPE_CART_EFFECT15},
      {MAKETYPE_CART_EFFECT7, MAKETYPE_CART_EFFECT17},
      {MAKETYPE_CART_EFFECT8, MAKETYPE_CART_EFFECT18},
      {MAKETYPE_CART_EFFECT9, MAKETYPE_CART_EFFECT19},
      {MAKETYPE_CART_EFFECT10, MAKETYPE_CART_EFFECT20},
      {MAKETYPE_GIFT_BOX_CART_EFFECT, MAKETYPE_GIFT_BOX_CART_MINI_EFFECT},
      {MAKETYPE_PORING_LOADED_CART_EFFECT, MAKETYPE_PORING_LOADED_CART_MINI_EFFECT},
      {MAKETYPE_PORING_CART_EFFECT, MAKETYPE_PORING_CART_MINI_EFFECT},
      {MAKETYPE_MADO_CART_EFFECT, MAKETYPE_MADO_CART_MINI_EFFECT},
    };
    int row = this->cartType;
    int baby = 0;
    if (g_session.IsSuperNoviceClass(this->GetEffectiveJob(-1))) {
      row = 0;
    }
    if (g_session.IsBabyJob(this->GetEffectiveJob(-1))) {
      baby = 1;
    }
    CGameObject* effect = mode->SpawnMsgEffect(cartEffectIds[row][baby], &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[1] = effect;
    break;
  }
  case AM_DELETE_CART:
  case AM_DELETE_WOLF:
    if (this->statusEffects[1] != 0) {
      this->statusEffects[1]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[1] = 0;
    }
    break;
  case AM_MAKE_BIRD: {
    if (this->statusEffects[0] != 0) {
      break;
    }
    CGameObject* effect;
    switch (this->GetEffectiveJob(-1)) {
    case JT_HUNTER_H:
      effect = mode->SpawnMsgEffect(MAKETYPE_BIRD_EFFECT2, &this->placement.position, this->render.accountId, true);
      break;
    case JT_HUNTER_B:
      effect = mode->SpawnMsgEffect(MAKETYPE_BIRD_EFFECT3, &this->placement.position, this->render.accountId, true);
      break;
    case JT_GANGSI:
      effect = mode->SpawnMsgEffect(MAKETYPE_BIRD_EFFECT4, &this->placement.position, this->render.accountId, true);
      break;
    case JT_DEATHKNIGHT:
      effect = mode->SpawnMsgEffect(MAKETYPE_BIRD_EFFECT5, &this->placement.position, this->render.accountId, true);
      break;
    case JT_COLLECTOR:
      effect = mode->SpawnMsgEffect(MAKETYPE_BIRD_EFFECT6, &this->placement.position, this->render.accountId, true);
      break;
    case JT_RANGER:
    case JT_RANGER_H:
    case JT_RANGER_B:
      effect = mode->SpawnMsgEffect(MAKETYPE_OWL_EFFECT, &this->placement.position, this->render.accountId, true);
      break;
    case JT_WINDHAWK:
    case JT_WOLF_WINDHAWK:
      effect = mode->SpawnMsgEffect(MAKETYPE_WINDHAWK_HAWK_EFFECT, &this->placement.position, this->render.accountId, true);
      break;
    default:
      effect = mode->SpawnMsgEffect(MAKETYPE_BIRD_EFFECT, &this->placement.position, this->render.accountId, true);
      break;
    }
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    static_cast<CMsgEffect*>(effect)->SetAnimationSpeed(6.0f);
    this->statusEffects[0] = effect;
    break;
  }
  case AM_DELETE_BIRD:
    if (this->statusEffects[0] != 0) {
      this->statusEffects[0]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      static_cast<CMsgEffect*>(this->statusEffects[0])->m_visible = false;
      this->statusEffects[0] = 0;
    }
    break;
  case AM_MAKE_WOLF: {
    if (this->statusEffects[1] != 0) {
      break;
    }
    switch (this->GetEffectiveJob(-1)) {
    case JT_RANGER:
    case JT_RANGER_H:
    case JT_WOLF_RANGER:
    case JT_WOLF_RANGER_H:
    {
      CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_WARG_EFFECT, &this->placement.position, this->render.accountId, true);
      this->msgEffectList.push_back(effect);
      effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
      this->statusEffects[1] = effect;
      break;
    }
    case JT_RANGER_B:
    case JT_WOLF_RANGER_B: {
      CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_BABY_WARG_EFFECT, &this->placement.position, this->render.accountId, true);
      this->msgEffectList.push_back(effect);
      effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
      this->statusEffects[1] = effect;
      break;
    }
    case JT_WINDHAWK:
    case JT_WOLF_WINDHAWK: {
      CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_WINDHAWK_WOLF_EFFECT, &this->placement.position, this->render.accountId, true);
      this->msgEffectList.push_back(effect);
      effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
      this->statusEffects[1] = effect;
      break;
    }
    }
    break;
  }
  case AM_MAKE_PKEFFECT: {
    if (this->statusEffects[2] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_PK_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[2] = effect;
    break;
  }
  case AM_DELETE_PKEFFECT:
    if (this->statusEffects[2] != 0) {
      this->statusEffects[2]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[2] = 0;
    }
    break;
  case AM_MAKE_ICEEFFECT: {
    if (this->statusEffects[3] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_ICE_EFFECT, &this->placement.position, this->render.accountId, visible);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[3] = effect;
    break;
  }
  case AM_DELETE_ICEEFFECT:
  case AM_MAKE_FREEZINGEFFECT:
    if (this->statusEffects[3] != 0) {
      this->statusEffects[3]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[3] = 0;
    }
    break;
  case AM_MAKE_CURSE_EFFECT: {
    if (this->statusEffects[4] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_CURSE_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[4] = effect;
    break;
  }
  case AM_DELETE_CURSE_EFFECT:
    if (this->statusEffects[4] != 0) {
      this->statusEffects[4]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[4] = 0;
    }
    break;
  case AM_MAKE_SLEEP_EFFECT: {
    if (this->statusEffects[5] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_SLEEP_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[5] = effect;
    this->SetState(ST_SLEEP, 1);
    break;
  }
  case AM_DELETE_SLEEP_EFFECT:
    if (this->statusEffects[5] != 0) {
      this->statusEffects[5]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[5] = 0;
      this->SetState(this->render.previousState, 1);
    }
    break;
  case AM_MAKE_STUN_EFFECT: {
    if (this->statusEffects[6] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_STUN_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[6] = effect;
    break;
  }
  case AM_DELETE_STUN_EFFECT:
    if (this->statusEffects[6] != 0) {
      this->statusEffects[6]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[6] = 0;
    }
    break;
  case AM_MAKE_BURNING_EFFECT:
    this->LaunchEffect(EF_BURNING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case AM_DELETE_BURNING_EFFECT:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BURNING, 0, 0, 0, 0, 0);
    break;
  case AM_MAKE_SILENCE_EFFECT: {
    if (this->statusEffects[7] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_SILENCE_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[7] = effect;
    break;
  }
  case AM_DELETE_SILENCE_EFFECT:
    if (this->statusEffects[7] != 0) {
      this->statusEffects[7]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[7] = 0;
    }
    break;
  case AM_MAKE_ANGELUS_EFFECT: {
    if (this->statusEffects[8] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_ANGELUS_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[8] = effect;
    break;
  }
  case AM_DELETE_ANGELUS_EFFECT:
    if (this->statusEffects[8] != 0) {
      this->statusEffects[8]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[8] = 0;
    }
    break;
  case AM_MAKE_CRUCIS_EFFECT: {
    if (this->statusEffects[9] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_CRUSIS_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[9] = effect;
    break;
  }
  case AM_DELETE_CRUCIS_EFFECT:
    if (this->statusEffects[9] != 0) {
      this->statusEffects[9]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[9] = 0;
    }
    break;
  case AM_MAKE_SMOKE_FFECT: {
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_SMOKE_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    break;
  }
  case AM_MAKE_ICEBREAKE_FFECT: {
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_ICEBREAK_EFFECT, &this->placement.position, this->render.accountId, visible);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    break;
  }
  case AM_MAKE_CRITICAL_EFFECT: {
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_CRITICAL_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    break;
  }
  case AM_MAKE_BLUE_EFFECT: {
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_BLUE_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    break;
  }
  case AM_USEITEM_EFFECT:
    this->LaunchEffect(EF_EXIT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case AM_WILL_BE_DEAD:
    if (g_session.IsHomunAid(this->render.accountId)) {
      if (g_windowMgr.homunInfoWnd != nullptr) {
        g_windowMgr.CloseWindow(WID_HOMUNINFOWND);
      }
      if (g_windowMgr.homunculusSkillWnd != nullptr) {
        g_windowMgr.CloseWindow(WID_SKILLLISTWND_SKILLTAB_0);
      }
      g_session.ClearHomunStatus();
      g_session.homunAlive = 0;
    }
    if (g_session.IsMercenaryAid(this->render.accountId)) {
      if (g_windowMgr.mercenaryInfoWnd != nullptr) {
        g_windowMgr.CloseWindow(WID_MERINFOWND);
      }
      if (g_windowMgr.mercenarySkillWnd != nullptr) {
        g_windowMgr.CloseWindow(WID_SKILLLISTWND_SKILLTAB_1);
      }
      g_session.ResetMercenaryStats();
      g_session.mercenaryAlive = 0;
      break;
    }
    if (this->willBeAttackedList.size() != 0 && !g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
      this->willBeDead = 1;
      break;
    }
    this->SetState(ST_DEAD, 1);
    break;
  case AM_MAKE_CURSOR_EFFECT: {
    if (this->statusEffects[11] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_CURSOR_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[11] = effect;
    break;
  }
  case AM_DELETE_CURSOR_EFFECT:
    if (this->statusEffects[11] != 0) {
      this->statusEffects[11]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[11] = 0;
    }
    break;
  case AM_MAKE_LASSITUDE_EFFECT: {
    if (this->statusEffects[12] != 0) {
      break;
    }
    CGameObject* effect = mode->SpawnMsgEffect(MAKETYPE_LASSITUDE_EFFECT, &this->placement.position, this->render.accountId, true);
    this->msgEffectList.push_back(effect);
    effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
    this->statusEffects[12] = effect;
    break;
  }
  case AM_DELETE_LASSITUDE_EFFECT:
    if (this->statusEffects[12] != 0) {
      this->statusEffects[12]->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->statusEffects[12] = 0;
    }
    break;
  case AM_DEAD:
    if (this->render.state == ST_DEAD) {
      break;
    }
    this->SetState(ST_DEAD, 1);
    break;
  case AM_ATTACKED_SKILL:
  case AM_ATTACKEDNOMOTION_SKILL: {
    this->render.overrideColor = 0xFFFF0000;
    const int effectId = reinterpret_cast<const ActorDamageMessage*>(b)->effectId;
    if (effectId == EF_TELEKHIT) {
      this->render.overrideColor = 0xFF042BA4;
    } else if (effectId == EF_DARKATTACK) {
      this->render.overrideColor = 0xFF505050;
    }
  }
  case AM_ATTACKED:
  case AM_ATTACKEDNOMOTION:
  case AM_ATTACKED_CRITICAL:
  case AM_ATTACKED_LUCKY:
  case AM_ATTACKED_MANYTIMES:
  case AM_ATTACKED_MANYTIMES2:
  case AM_ATTACKED_MANYTIMES2DASH:
  case AM_ATTACKED_MANYTIMES_CRITICAL: {
    const ActorDamageMessage* damageMessage = reinterpret_cast<const ActorDamageMessage*>(b);
    int damage = damageMessage->damage;
    const std::uint32_t attackerAid = damageMessage->attackerAid;
    const int hitEffect = damageMessage->hitEffect;
    const int skillEffect = damageMessage->effectId;
    const int monsterValue = damageMessage->monsterValue;
    const float motionSpeed = damageMessage->motionSpeed;
    if (damageMessage->cellX != -1 && damageMessage->cellY != -1) {
      mode->CellCenter(damageMessage->cellX, damageMessage->cellY, this->damageDest.x, this->damageDest.z);
    } else {
      this->damageDest.x = this->placement.position.x;
      this->damageDest.z = this->placement.position.z;
    }

    int job = this->GetEffectiveJob(-1);
    std::int64_t weapon = -1;
    CGameActor* attacker;
    if (g_session.m_aid == attackerAid) {
      attacker = mode->scene->player;
    } else {
      attacker = mode->scene->GetGameActorByAID(attackerAid);
    }
    if (attacker != nullptr) {
      job = attacker->GetEffectiveJob(-1);
      weapon = attacker->GetWeapon();
    }

    if (message == AM_ATTACKED_LUCKY) {
      this->SendMsg(nullptr, AM_MAKE_LUCKY, 0, 0, 0, 0, 0, 0);
    } else {
      bool negative = false;
      int amount = damage;
      if (damage < 0) {
        amount = damage;
        if (damage != -29999) {
          amount = -damage;
          negative = true;
        }
      }

      if (amount != 0) {
        if (g_session.m_aid != attackerAid) {
          this->damageNumberCount = 0;
        } else {
          this->lastDamage = amount;
        }

        this->render.started = timeGetTime();
        if (damageMessage->effectId == -2) {
          this->render.isSingleColor = false;
        } else {
          this->render.isSingleColor = true;
          const vector3d& playerPos = mode->scene->player->placement.position;
          if (message == AM_ATTACKED_SKILL || message == AM_ATTACKEDNOMOTION_SKILL) {
            const char* wave = g_session.GetWeaponHitWaveName(-1);
            g_soundMgr->PlayWave(wave, this->placement.position.x - playerPos.x, 0.0f, this->placement.position.z - playerPos.z, 250, 40, 1.0f, 0);
          } else if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
            const char* wave = g_session.GetHitWaveName(this->GetEffectiveJob(-1));
            g_soundMgr->PlayWave(wave, this->placement.position.x - playerPos.x, 0.0f, this->placement.position.z - playerPos.z, 250, 40, 1.0f, 0);
          } else if (attacker != nullptr) {
            switch (attacker->GetEffectiveJob(-1)) {
            case JT_ASSASSIN:
            case JT_ASSASSIN_H:
            case JT_ASSASSIN_B:
            case JT_GUILLOTINE_CROSS:
            case JT_GUILLOTINE_CROSS_H:
            case JT_GUILLOTINE_CROSS_B:
            case JT_SHADOW_CROSS:
            case JT_ABYSS_CHASER: {
              int view = static_cast<int>(weapon);
              if (view > 1000) {
                view = g_session.GetWeaponViewValue(view);
              }
              const char* wave = g_session.GetWeaponHitWaveName(view);
              g_soundMgr->PlayWave(wave, this->placement.position.x - playerPos.x, 0.0f, this->placement.position.z - playerPos.z, 250, 40, 1.0f, 0);
              break;
            }
            case JT_DRUID:
            case JT_DRUID_B:
            case JT_KARNOS:
            case JT_KARNOS_B:
            case JT_ALITEA: {
              int view;
              if (attacker->shapeShift != SHAPESHIFT_NONE) {
                view = -1;
              } else {
                if (weapon > 1000) {
                  weapon = g_session.GetWeaponViewValue(static_cast<int>(weapon));
                }
                view = static_cast<int>(weapon);
              }
              const char* wave = g_session.GetWeaponHitWaveName(view);
              g_soundMgr->PlayWave(wave, this->placement.position.x - playerPos.x, 0.0f, this->placement.position.z - playerPos.z, 250, 40, 1.0f, 0);
              break;
            }
            default: {
              if (weapon > 1000) {
                weapon = g_session.GetWeaponViewValue(static_cast<int>(weapon));
              }
              const char* wave = g_session.GetWeaponHitWaveName(static_cast<int>(weapon));
              g_soundMgr->PlayWave(wave, this->placement.position.x - playerPos.x, 0.0f, this->placement.position.z - playerPos.z, 250, 40, 1.0f, 0);
              break;
            }
            }
          } else {
            if (weapon > 1000) {
              weapon = g_session.GetWeaponViewValue(static_cast<int>(weapon));
            }
            const char* wave = g_session.GetWeaponHitWaveName(static_cast<int>(weapon));
            g_soundMgr->PlayWave(wave, this->placement.position.x - playerPos.x, 0.0f, this->placement.position.z - playerPos.z, 250, 40, 1.0f, 0);
          }
        }

        switch (hitEffect) {
        case EF_NEW_CROSSIMPACT_TARGET: {
          vector3d position = this->placement.position;
          const int offsetX = Random(10);
          const int offsetY = Random(10);
          const int direction = Random(4);
          if (direction == 0) {
            position.x += static_cast<float>(offsetX);
            position.y += static_cast<float>(offsetY);
          } else if (direction == 1) {
            position.x += static_cast<float>(offsetX);
            position.y -= static_cast<float>(offsetY);
          } else if (direction == 2) {
            position.x -= static_cast<float>(offsetX);
            position.y += static_cast<float>(offsetY);
          } else if (direction == 3) {
            position.x -= static_cast<float>(offsetX);
            position.y -= static_cast<float>(offsetY);
          }
          CEffect* effect = g_effectMgr->Spawn(0, EF_NEW_CROSSIMPACT_TARGET, position, 0, -1, 0, 0);
          effect->SetAngle(static_cast<float>(Random(360)));
          break;
        }
        case EF_DEFT_STAB: {
          vector3d distance;
          distance = g_modeMgr.GetGameMode()->scene->player->placement.position;
          distance -= this->placement.position;
          g_soundMgr->PlayWave("effect\\ABC_DEFT_STAB2.wav", distance.x, 0.0f, distance.z, 250, 40, 1.0f, 0);
          break;
        }
        default:
          CEffectMgr* const effectMgr = g_effectMgr;
          if (effectMgr->Spawn(this->render.accountId, hitEffect, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0) == nullptr) {
            CRagEffect* effect = this->LaunchEffect(hitEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
            if (effect != nullptr) {
              effect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
            }
          }
          break;
        }

        if (skillEffect == 122) {
          this->render.angle += 90.0f;
          if (this->render.angle > 360.0f) {
            this->render.angle -= 360.0f;
          }
        } else if (!CSkillActionMgr::GetInstance()->OnSkillDamage(damageMessage->skillId, attacker, this, damageMessage->skillTarget)) {
          CEffectMgr* const effectMgr = g_effectMgr;
          if (effectMgr->Spawn(this->render.accountId, skillEffect, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0) == nullptr) {
            CRagEffect* effect = this->LaunchEffect(skillEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
            if (effect != nullptr) {
              effect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
              if ((skillEffect == 216 || skillEffect == 217) && attacker != nullptr) {
                effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&attacker->placement.position), 0, 0);
              }
            }
          }
        }

        int value = amount;
        int preMessage = 0;
        std::uint32_t color;
        int kind;
        if (negative) {
          kind = MET_JUST_ANIMATE;
          color = 0x72;
        } else if (message == AM_ATTACKED_CRITICAL) {
          preMessage = AM_MAKE_CRITICAL_EFFECT;
          kind = MET_NUMBER_CRITICAL;
          color = 0xFFFFFF00;
        } else if ((this->GetEffectiveJob(-1) >= JT_WARPNPC && this->GetEffectiveJob(-1) < JT_MON_BEGIN) || g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          value = monsterValue;
          if (message == AM_ATTACKED_MANYTIMES2) {
            preMessage = AM_MAKE_BLUE_EFFECT;
            kind = MET_NUMBER_TOTAL;
            color = 0xFFFFFFFF;
          } else {
            color = 0xFFFFFFFF;
            kind = MET_NUMBER_TOTAL;
            if (message == AM_ATTACKED_MANYTIMES2DASH) {
            } else if (message == AM_ATTACKED_MANYTIMES) {
              this->SendMsg(nullptr, AM_MAKE_NUMBER, amount, damageMessage->blueDamage == 0 ? 0xFFFFFFFFu : 0xFF1E90FFu, MET_NUMBER_HALF, 0, 0, 0);
              kind = MET_NUMBER_TOTAL;
              color = 0xFFFFFF00;
            } else if (message == AM_ATTACKED_MANYTIMES_CRITICAL) {
              this->SendMsg(nullptr, AM_MAKE_CRITICAL_EFFECT, 0, 0, 0, 0, 0, 0);
              this->SendMsg(nullptr, AM_MAKE_NUMBER, amount, 0xFFFFFF00u, MET_NUMBER_CRITICAL, 0, 0, 0);
              kind = MET_NUMBER_TOTAL;
              color = 0xFFFFFF00;
            } else {
              value = amount;
              color = 0xFFFFFFFF;
              kind = MET_NUMBER;
            }
          }
        } else {
          kind = MET_NUMBER;
          color = 0xFFFF0000;
        }

        if (damageMessage->blueDamage != 0) {
          color = 0xFF1E90FF;
        }
        if (preMessage != 0) {
          this->SendMsg(nullptr, preMessage, 0, 0, 0, 0, 0, 0);
        }
        this->SendMsg(nullptr, AM_MAKE_NUMBER, value, static_cast<std::uint32_t>(color), kind, 0, 0, 0);

        if (!negative) {
          const auto isPlayer = g_session.IsPlayerJob(this->GetEffectiveJob(-1));
          if (this->render.state != ST_DEAD) {
            if (isPlayer) {
              if (this->render.state != ST_ATTACK && message != AM_ATTACKEDNOMOTION && message != AM_ATTACKEDNOMOTION_SKILL) {
                this->SetState(ST_DAMAGE, 1);
                if (motionSpeed > 1.0f) {
                  this->render.motionFinishThreshold = motionSpeed;
                } else {
                  this->SetAnimationSpeed(motionSpeed * this->render.speed);
                }
              }
            } else if (message != AM_ATTACKEDNOMOTION && message != AM_ATTACKEDNOMOTION_SKILL) {
              if (!g_session.IsMonsterActor(this) || !(motionSpeed < -0.00001f)) {
                this->SetState(ST_DAMAGE, 1);
                if (motionSpeed > 1.0f) {
                  this->render.motionFinishThreshold = motionSpeed;
                } else {
                  this->SetAnimationSpeed(motionSpeed);
                }
              }
            }
          }
        }
      } else if (attacker != nullptr) {
        if ((job >= JT_WARPNPC && job < JT_MON_BEGIN) || g_session.IsMonsterClass(job)) {
          if (this->render.accountId == g_session.m_aid && g_session.HasActiveSkillEffect(EFST_KYRIE)) {
            this->SendMsg(nullptr, AM_MAKE_GUARD, 0, 0, 0, 0, 0, 0);
          } else if (this->render.accountId == g_session.m_aid && g_session.HasActiveSkillEffect(EFST_PARRYING)) {
            this->SendMsg(nullptr, AM_MAKE_GUARD, 0, 0, 0, 0, 0, 0);
          } else {
            attacker->SendMsg(nullptr, AM_MAKE_MISS, static_cast<std::uint32_t>(-1), 0, 0, 0, 0, 0);
          }
        } else {
          attacker->SendMsg(nullptr, AM_MAKE_MISS, 0xFFFF0000u, 0, 0, 0, 0, 0);
        }
      }
    }

    if (this->willBeDead != 0 && this->willBeAttackedList.size() <= 1) {
      this->SendMsg(nullptr, AM_DEAD, 0, 0, 0, 0, 0, 0);
    }
    break;
  }
  case AM_WILL_BE_ATTACK:
    this->SetState(ST_ATTACK, 1);
    this->attackMotion = static_cast<float>(this->GetAttackMotion());
    this->RegisterPos();
    this->render.motionStartTime = timeGetTime();
    this->render.curMotion = 4;
    this->SetAnimationSpeed(1.0f);
    this->render.previousAnimation += this->Get8Dir(this->render.angle);
    if (this->willBeDead != 0 && this->willBeAttackedList.size() <= 1) {
      this->SendMsg(nullptr, AM_DEAD, 0, 0, 0, 0, 0, 0);
    }
    break;
  case AM_WILL_BE_ATTACKED: {
    ActorDamageMessage* damage = reinterpret_cast<ActorDamageMessage*>(b);
    if (c != 0) {
      if (damage->action != AM_ATTACKED_MANYTIMES_CRITICAL) {
        damage->action = AM_ATTACKED_MANYTIMES;
      }
      damage->monsterValue = static_cast<int>(c);
    }
    this->willBeAttackedList.push_back(*damage);
    break;
  }
  case AM_WILL_BE_ATTACKED2: {
    std::list<ActorDamageMessage>& list = this->willBeAttackedList;
    ActorDamageMessage* damage = reinterpret_cast<ActorDamageMessage*>(b);
    if (c != 0) {
      damage->monsterValue = static_cast<int>(c);
      damage->action = AM_ATTACKED_MANYTIMES2;
    }
    list.push_back(*damage);
    break;
  }
  case AM_WILL_BE_ATTACKED2DASH: {
    std::list<ActorDamageMessage>& list = this->willBeAttackedList;
    ActorDamageMessage* damage = reinterpret_cast<ActorDamageMessage*>(b);
    if (c != 0) {
      damage->monsterValue = static_cast<int>(c);
      damage->action = AM_ATTACKED_MANYTIMES2DASH;
    }
    list.push_back(*damage);
    break;
  }
  case AM_SKILL:
    this->ProcessSkillMessage(sender, reinterpret_cast<const ActorSkillInfo*>(b), static_cast<int>(c), static_cast<int>(d));
    break;
  case AM_GROUNDSKILL:
    this->PlayGroundSkillEffect(reinterpret_cast<int>(sender), reinterpret_cast<const int*>(b), static_cast<int>(c), static_cast<int>(d));
    break;
  case AM_ACTION:
    this->ProcessHitMessage(sender, reinterpret_cast<const ActorHitInfo*>(b), static_cast<int>(c), static_cast<int>(d));
    break;
  case AM_ATTR_STATE_CHANGE: {
    const int* states = reinterpret_cast<const int*>(b);
    this->SetStatusStates(states[0], states[1], states[2], true);
    this->pkModeOrPetPerformance = states[3];
    break;
  }
  case AM_STANDENTRY: {
    ActorStandEntry* entry = reinterpret_cast<ActorStandEntry*>(b);
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->ownerAid = entry->gid;
      break;
    }
    mode->CellCenter(entry->cellX, entry->cellY, this->placement.position.x, this->placement.position.z);
    this->placement.position.y =
      GetModeWorld(mode)->terrain->Height(this->placement.position.x, this->placement.position.z);
    this->render.angle = static_cast<float>((entry->direction + 4) * 45);
    this->xSize = entry->xSize;
    this->ySize = entry->ySize;
    this->destinationCellX = entry->cellX;
    this->destCellY = entry->cellY;
    this->headType = entry->head;
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->healthState, false);
    this->SetState(ST_STAND, 1);
    this->SetGuildInfo(entry->guildId, entry->guildVersion);
    break;
  }
  case AM_INITSTANDENTRY: {
    ActorStandEntry* entry = reinterpret_cast<ActorStandEntry*>(b);
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->ownerAid = entry->gid;
      break;
    }
    this->render.accountId = entry->aid;
    entry->job = MountedJob(entry->job, entry->stateFlags);
    this->SetSprAct(entry->job, entry->sex, 0);
    mode->CellCenter(entry->cellX, entry->cellY, this->placement.position.x, this->placement.position.z);
    this->placement.position.y =
      GetModeWorld(mode)->terrain->Height(this->placement.position.x, this->placement.position.z);
    if (this->objectType == NPC_MOB_TYPE) {
      const int job = this->job;
      if ((job >= JT_S_DUMMY_100_SMALL && job <= JT_S_DUMMY_100_DORAMP) || (job >= JT_S_DUMMY_SMALL_R10 && job <= JT_S_DUMMY_LARGE_R30)) {
        entry->direction += 4;
      }
    }
    this->render.angle = static_cast<float>((entry->direction + 4) * 45);
    this->xSize = entry->xSize;
    this->ySize = entry->ySize;
    this->destinationCellX = entry->cellX;
    this->destCellY = entry->cellY;
    this->moveSpeed = entry->speed;
    this->headType = entry->head;
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->healthState, false);
    if (Replay::Instance().state == REPLAY_STATE_PLAYBACK_PAUSED) {
      switch (entry->state) {
      case PCSTATE_DEAD:
        this->SetState(ST_DEAD, 1);
        break;
      case PCSTATE_SIT:
        this->SetState(ST_SIT, 1);
        break;
      default:
        this->SetState(ST_STAND, 1);
        break;
      }
    } else {
      this->SetState(ST_STAND, 1);
    }
    this->pkModeOrPetPerformance = entry->pkMode;
    if (entry->job == JT_GUILD_FLAG || entry->job == JT_EMPELIUM) {
      this->SetGuildInfo(entry->guildId, entry->guildVersion);
    }
    this->SetPropensityInfo(entry->honor, entry->virtue);
    if (c == 1) {
      this->render.color = 0x44FFFFFF;
    } else if (c == 2 && !IsInvisible(entry->stateFlags)) {
      this->LaunchEffect(EF_ENTRY2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }
  case AM_INITMOVEENTRY:
  case AM_INITMOVEENTRY2: {
    ActorMoveEntry* entry = reinterpret_cast<ActorMoveEntry*>(b);
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->ownerAid = entry->gid;
      break;
    }
    this->render.accountId = entry->aid;
    entry->job = MountedJob(entry->job, entry->stateFlags);
    this->headType = entry->head;
    this->SetSprAct(entry->job, entry->sex, 0);
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->healthState, false);
    this->pkModeOrPetPerformance = entry->pkMode;
    this->SetGuildInfo(entry->guildId, entry->guildVersion);
    this->SetPropensityInfo(entry->honor, entry->virtue);
    this->moveSpeed = entry->speed;
    this->routeStartTick = entry->moveStartTick;
    CGameMode* gameMode = g_modeMgr.GetGameMode();
    gameMode->CellCenter(entry->startX, entry->startY, this->placement.position.x, this->placement.position.z);
    this->placement.position.x += static_cast<float>(gameMode->scene->terrain->cellSize) * 0.0625f * static_cast<float>(entry->startSubX - 8);
    this->placement.position.z += static_cast<float>(gameMode->scene->terrain->cellSize) * 0.0625f * static_cast<float>(entry->startSubY - 8);
    this->placement.position.y =
      gameMode->scene->terrain->Height(this->placement.position.x, this->placement.position.z);
    if (this->FindRoute(entry->startX, entry->startY, entry->startSubX, entry->startSubY, entry->destX, entry->destY, entry->speed)) {
      this->destinationCellX = entry->destX;
      this->destCellY = entry->destY;
      this->SetState(ST_MOVE, 1);
      this->pathStartCell = 0;
    } else {
      this->SetState(ST_STAND, 1);
    }
    break;
  }
  case AM_MOVEENTRY:
  case AM_MOVEENTRY2: {
    ActorMoveEntry* entry = reinterpret_cast<ActorMoveEntry*>(b);
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->ownerAid = entry->gid;
      break;
    }
    this->moveSpeed = entry->speed;
    this->routeStartTick = entry->moveStartTick;
    entry->job = MountedJob(entry->job, entry->stateFlags);
    this->headType = entry->head;
    this->SetSprAct(entry->job, entry->sex, 1);
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->healthState, false);
    this->pkModeOrPetPerformance = entry->pkMode;
    this->SetGuildInfo(entry->guildId, entry->guildVersion);
    this->SetPropensityInfo(entry->honor, entry->virtue);
    if (this->FindRoute(entry->startX, entry->startY, entry->startSubX, entry->startSubY, entry->destX, entry->destY, entry->speed)) {
      this->destinationCellX = entry->destX;
      this->destCellY = entry->destY;
      this->SetState(ST_MOVE, 1);
      this->pathStartCell = 0;
    }
    break;
  }
  case AM_MOVE: {
    const int* route = reinterpret_cast<const int*>(b);
    this->routeStartTick = route[0];
    if (this->FindRoute(route[1], route[2], route[3], route[4], route[5], route[6], this->moveSpeed)) {
      this->destinationCellX = route[5];
      this->destCellY = route[6];
      this->SetState(ST_MOVE, 1);
      this->pathStartCell = 0;
    } else {
      this->SetState(ST_STAND, 1);
    }
    break;
  }
  case AM_DELETE_SHOP_TITLE:
    if (this->actorWindows[2] != 0) {
      g_windowMgr.Schedule(this->actorWindows[2]);
      this->actorWindows[2] = 0;
    }
    break;
  case AM_DELETE_CHAT_TITLE:
    if (this->actorWindows[1] != 0) {
      g_windowMgr.Schedule(this->actorWindows[1]);
      this->actorWindows[1] = 0;
    }
    break;
  case AM_MAKE_SHOP_TITLE: {
    if (this->actorWindows[2] == 0) {
      UIMerchantShopTitle* title = new UIMerchantShopTitle(0);
      this->actorWindows[2] = title;
      title->SetSize(140, 34);
      g_windowMgr.AddRenderedFront(this->actorWindows[2]);
    }
    this->actorWindows[2]->SendMsg(nullptr, UM_SETINFO, b, this->render.font, 0, 0);
    this->actorWindows[2]->SendMsg(nullptr, UM_SETNAID, this->render.accountId, 0, 0, 0);
    const int top = this->render.screenY - ScaleByScreenHeight(110);
    this->actorWindows[2]->Move(this->render.screenX - 70, top);
    if (!g_serviceOptions.Get(TT_SHOW_MERCHANT_SHOP_ON_OFF)) {
      this->actorWindows[2]->Show(WINDOW_HIDDEN);
    }
    break;
  }
  case AM_MAKE_CHAT_TITLE: {
    if (this->actorWindows[1] == 0) {
      UIChatRoomTitle* title = new UIChatRoomTitle();
      this->actorWindows[1] = title;
      title->SetSize(140, 34);
      g_windowMgr.AddRenderedFront(this->actorWindows[1]);
    }
    this->actorWindows[1]->SendMsg(nullptr, UM_SETINFO, b, this->render.font, 0, 0);
    const int top = this->render.screenY - ScaleByScreenHeight(110);
    this->actorWindows[1]->Move(this->render.screenX - 70, top);
    break;
  }
  case AM_MAKE_SKILL_RECHARGEGAGE:
    if (this->actorWindows[3] == 0) {
      // GLOBAL: gl_25466
      static float s_rechargeGaugeOffsetY = static_cast<float>(g_renderer->viewport.height * 81 / 480);
      UIRechargeGage* gauge = new UIRechargeGage();
      this->actorWindows[3] = gauge;
      gauge->SetSize(60, 6);
      this->actorWindows[3]->Move(
        this->render.screenX - 30,
        static_cast<int>(static_cast<float>(this->render.screenY) - s_rechargeGaugeOffsetY * this->render.distanceScale)
      );
      g_windowMgr.AddRenderedFront(this->actorWindows[3]);
    }
    this->skillRechargeEndTick = timeGetTime() + static_cast<std::uint32_t>(b);
    this->skillRechargeStartTick = timeGetTime();
    break;
  case AM_DELETE_SKILL_RECHARGEGAGE:
    if (this->actorWindows[3] != 0) {
      g_windowMgr.Schedule(this->actorWindows[3]);
      this->actorWindows[3] = 0;
      if (this->render.accountId == g_session.m_aid) {
        if (g_session.m_progressPending == true) {
          PACKET_CZ_PROGRESS packet;
          packet.packetType = ID_CZ_PROGRESS;
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        }
        g_session.m_progressPending = false;
      }
    }
    break;
  case AM_CHAT: {
    std::string text(reinterpret_cast<const char*>(b));
    UINewChatWnd* const chatWnd = g_windowMgr.chatWnd;
    if (chatWnd != nullptr) {
      std::string raw(reinterpret_cast<const char*>(b));
      text = chatWnd->ConvertChat(raw);
    }
    CTagMgr* parser = g_navigationLinkParser;
    text = parser->DisplayNavigationLink(text);
    const char* message = reinterpret_cast<const char*>(b);
    if (text.size() != 0) {
      message = text.c_str();
    }
    if (std::strlen(message) != 0) {
      this->chatTick = timeGetTime();
      if (this->actorWindows[0] == 0) {
        UITransBalloonText* created = new UITransBalloonText();
        this->actorWindows[0] = created;
        created->SetSize(8, 8);
        g_windowMgr.AddRenderedFront(this->actorWindows[0]);
      }
      if (this->actorWindows[0] != 0) {
        if (this->render.accountId == g_session.m_aid) {
          static_cast<UITransBalloonText*>(this->actorWindows[0])->m_fontMode = static_cast<std::int8_t>(g_session.chatFont);
        } else {
          static_cast<UITransBalloonText*>(this->actorWindows[0])->m_fontMode = this->render.font;
        }
        static_cast<UITransBalloonText*>(this->actorWindows[0])->SetText(message, 35);
        if (c != 0) {
          static_cast<UITransBalloonText*>(this->actorWindows[0])->SetColors(static_cast<std::uint32_t>(c), 0);
        }
        UIWindow* balloon = this->actorWindows[0];
        const int width = balloon->geometry.width;
        this->chatWidth = width;
        this->chatHeight = balloon->geometry.height;
        balloon->Move(this->render.screenX - width / 2, this->render.screenY - ScaleByScreenHeight(110));
      }
    }
    break;
  }
  case AM_STOPMOVE: {
    this->routeStartTick = g_session.GetServerTime();
    int column;
    int row;
    int subColumn;
    int subRow;
    mode->WorldSubcell(this->placement.position.x, this->placement.position.z, column, row, subColumn, subRow);
    const int destX = static_cast<int>(b);
    const int destY = static_cast<int>(c);
    bool found;
    if (static_cast<int>(d) == 0) {
      if (this->isAsuraAttack != 0) {
        found = this->FindRoute(column, row, subColumn, subRow, destX, destY, 55);
      } else {
        found = this->FindRoute(column, row, subColumn, subRow, destX, destY, 2);
      }
    } else {
      found = this->FindRoute(column, row, subColumn, subRow, destX, destY, static_cast<int>(d));
    }
    bool lying = false;
    if (e == 0) {
      lying = true;
    }
    this->destinationCellX = destX;
    this->destCellY = destY;
    if (found) {
      CGameMode* gameMode = g_modeMgr.GetGameMode();
      gameMode->CellCenter(destX, destY, this->placement.position.x, this->placement.position.z);
      this->placement.position.y =
        gameMode->scene->terrain->Height(this->placement.position.x, this->placement.position.z);
      this->UnRegisterPos();
      if (lying == true) {
        this->damageDest.x = this->placement.position.x;
        this->damageDest.z = this->placement.position.z;
      }
      this->SetState(ST_MOVE, lying);
      this->pathStartCell = 0;
      if (static_cast<int>(d) == 0) {
        this->isNeverAnimation = 1;
      } else {
        this->isNeverAnimation = 0;
        this->render.isMotionFreezed = true;
      }
    } else {
      if (g_session.moveHomunEnemy != 0) {
        g_session.homunEnemyX = 0;
        g_session.homunEnemyY = 0;
        g_session.moveHomunEnemy = 0;
      }
      if (g_session.moveMercenaryEnemy != 0) {
        g_session.mercenaryEnemyX = 0;
        g_session.mercenaryEnemyY = 0;
        g_session.moveMercenaryEnemy = 0;
      }
      this->SetState(ST_STAND, lying);
    }
    break;
  }
  case AM_CORRECT_POS:
    this->destinationCellX = static_cast<int>(b);
    this->destCellY = static_cast<int>(c);
    mode->CellCenter(static_cast<int>(b), static_cast<int>(c), this->placement.position.x, this->placement.position.z);
    break;
  case AM_RESURRECTION:
    this->render.state = ST_STAND;
    this->render.isLieOnGround = false;
    this->render.trackBounds = 1;
    g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
    this->SetState(ST_STAND, 1);
    break;
  case AM_OUTOFSIGHT:
    this->BeginVanish();
    break;
  case AM_MAKE_LEVEL99_EFFECT: {
    this->hasLevelAura = 1;
    const unsigned char showFirst = g_serviceOptions.Get(TT_FULL_AURA_ON_OFF);
    if (g_session.m_maxBaseLevel == this->auraLevel) {
      break;
    }
    if (IsInvisible(this->stateFlags) || IsHiding(this->stateFlags) || IsCloaking(this->stateFlags)) {
      break;
    }
    if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
      break;
    }
    if (this->GetEffectiveJob(-1) >= JT_TREASURE_BOX1 && this->GetEffectiveJob(-1) <= JT_TREASURE_BOX40) {
      break;
    }
    if (this->GetEffectiveJob(-1) >= JT_TREASURE_BOX41 && this->GetEffectiveJob(-1) <= JT_TREASURE_BOX_I) {
      break;
    }
    if (this->GetEffectiveJob(-1) == JT_G_TREASURE_BOX) {
      break;
    }
    this->auraLevel = g_session.m_maxBaseLevel;
    int first = EF_LEVEL99;
    int second = EF_LEVEL99_ORB1;
    if (g_session.m_default99LvAura > 0) {
      first = g_session.m_default99LvAura;
    }
    if (g_session.m_default99LvAuraSub > 0) {
      second = g_session.m_default99LvAuraSub;
    }
    if (g_session.IsBabyJob(this->GetEffectiveJob(-1))) {
      if (g_session.m_baby99LvAura > 0) {
        first = g_session.m_baby99LvAura;
      }
      if (g_session.m_baby99LvAuraSub > 0) {
        second = g_session.m_baby99LvAuraSub;
      }
    } else if (this->GetEffectiveJob(-1) > JT_2004_JOB_BEGIN || g_session.IsSuperNoviceJob(this->GetEffectiveJob(-1))) {
      if (g_session.m_secondHigh99LvAura > 0) {
        first = g_session.m_secondHigh99LvAura;
      }
      if (g_session.m_secondHigh99LvAuraSub > 0) {
        second = g_session.m_secondHigh99LvAuraSub;
      }
    } else if (g_session.IsMercenaryJob(this->GetEffectiveJob(-1))) {
      if (g_session.m_homun99LvAura > 0) {
        first = g_session.m_homun99LvAura;
      }
      if (g_session.m_homun99LvAuraSub > 0) {
        second = g_session.m_homun99LvAuraSub;
      }
    } else if (this->GetEffectiveJob(-1) >= JT_SHECIL) {
      break;
    }
    if (showFirst != 0) {
      effects = g_effectMgr;
      if (effects->Spawn(this->render.accountId, first, this->placement.position, 0, -1, 0, 0) == nullptr) {
        this->LaunchEffect(first, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
    effects = g_effectMgr;
    if (effects->Spawn(this->render.accountId, second, this->placement.position, 0, -1, 0, 0) == nullptr) {
      this->LaunchEffect(second, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }
  case AM_MAKE_LEVEL160_EFFECT:
  case AM_MAKE_LEVEL150_EFFECT: {
    this->hasLevelAura = 1;
    const unsigned char showFirst = g_serviceOptions.Get(TT_FULL_AURA_ON_OFF);
    if (g_session.m_maxBaseLevel == this->auraLevel) {
      break;
    }
    if (IsInvisible(this->stateFlags) || IsHiding(this->stateFlags) || IsCloaking(this->stateFlags)) {
      break;
    }
    this->auraLevel = g_session.m_maxBaseLevel;
    int first = EF_LEVEL160;
    int second = EF_LEVEL160_SUB;
    if (g_session.IsMercenaryJob(this->GetEffectiveJob(-1))) {
      first = EF_LEVEL150;
      second = EF_LEVEL150_SUB;
      if (g_session.m_homunMaxLvAura > 0) {
        first = g_session.m_homunMaxLvAura;
      }
      if (g_session.m_homunMaxLvAuraSub > 0) {
        second = g_session.m_homunMaxLvAuraSub;
      }
    } else if (message == AM_MAKE_LEVEL150_EFFECT) {
      first = EF_LEVEL150;
      second = EF_LEVEL150_SUB;
      if (g_session.m_default150LvAura > 0) {
        first = g_session.m_default150LvAura;
      }
      if (g_session.m_default150LvAuraSub > 0) {
        second = g_session.m_default150LvAuraSub;
      }
    } else {
      if (message == AM_MAKE_LEVEL160_EFFECT) {
        if (g_session.m_default160LvAura > 0) {
          first = g_session.m_default160LvAura;
        }
        if (g_session.m_default160LvAuraSub > 0) {
          second = g_session.m_default160LvAuraSub;
        }
      }
    }
    if (showFirst != 0) {
      effects = g_effectMgr;
      if (effects->Spawn(this->render.accountId, first, this->placement.position, 0, -1, 0, 0) == nullptr) {
        this->LaunchEffect(first, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
    effects = g_effectMgr;
    if (effects->Spawn(this->render.accountId, second, this->placement.position, 0, -1, 0, 0) == nullptr) {
      this->LaunchEffect(second, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }
  case AM_MAKE_LEVEL185_EFFECT: {
    this->hasLevelAura = 1;
    const unsigned char showFirst = g_serviceOptions.Get(TT_FULL_AURA_ON_OFF);
    if (g_session.m_maxBaseLevel == this->auraLevel) {
      break;
    }
    if (IsInvisible(this->stateFlags) || IsHiding(this->stateFlags) || IsCloaking(this->stateFlags)) {
      break;
    }
    this->auraLevel = g_session.m_maxBaseLevel;
    int first = EF_LEVEL185;
    int second = EF_LEVEL185_SUB;
    if (g_session.m_default185LvAura > 0) {
      first = g_session.m_default185LvAura;
    }
    if (g_session.m_default185LvAuraSub > 0) {
      second = g_session.m_default185LvAuraSub;
    }
    if (showFirst != 0) {
      effects = g_effectMgr;
      if (effects->Spawn(this->render.accountId, first, this->placement.position, 0, -1, 0, 0) == nullptr) {
        this->LaunchEffect(first, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
    effects = g_effectMgr;
    if (effects->Spawn(this->render.accountId, second, this->placement.position, 0, -1, 0, 0) == nullptr) {
      this->LaunchEffect(second, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }
  case AM_MAKE_LEVEL4TH_EFFECT: {
    this->hasLevelAura = 1;
    const unsigned char showFirst = g_serviceOptions.Get(TT_FULL_AURA_ON_OFF);
    if (g_session.m_maxBaseLevel == this->auraLevel) {
      break;
    }
    if (IsInvisible(this->stateFlags) == true || IsHiding(this->stateFlags) == true || IsCloaking(this->stateFlags) == true) {
      break;
    }
    this->auraLevel = g_session.m_maxBaseLevel;
    const int first = g_session.m_maxLevelEffect4th;
    const int second = g_session.m_maxLevelEffect4thSub;
    if (showFirst != 0) {
      effects = g_effectMgr;
      if (effects->Spawn(this->render.accountId, first, this->placement.position, 0, -1, 0, 0) == nullptr) {
        this->LaunchEffect(first, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
    effects = g_effectMgr;
    if (effects->Spawn(this->render.accountId, second, this->placement.position, 0, -1, 0, 0) == nullptr) {
      this->LaunchEffect(second, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  }
  case AM_STATUS_CHANGE: {
    const bool on = c != 0;
    switch (b) {
    case EFST_PROVOKE:
    case EFST_ENDURE:
    case EFST_CONCENTRATION:
    case EFST_HIDING:
    case EFST_CLOAKING:
    case EFST_ENCHANTPOISON:
    case EFST_POISONREACT:
    case EFST_QUAGMIRE:
    case EFST_ANGELUS:
    case EFST_BLESSING:
    case EFST_CRUCIS:
    case EFST_INC_AGI:
    case EFST_DEC_AGI:
    case EFST_SLOWPOISON:
    case EFST_IMPOSITIO:
    case EFST_SUFFRAGIUM:
    case EFST_ASPERSIO:
    case EFST_BENEDICTIO:
    case EFST_KYRIE:
    case EFST_MAGNIFICAT:
    case EFST_GLORIA:
    case EFST_LEXAETERNA:
    case EFST_ADRENALINE:
    case EFST_WEAPONPERFECT:
    case EFST_MAXIMIZE:
    case EFST_RIDING:
    case EFST_FALCON:
    case EFST_SHOUT:
    case EFST_BROKENARMOR:
    case EFST_BROKENWEAPON:
    case EFST_WEAPONPROPERTY:
    case EFST_ADRENALINE2:
    case EFST_PLUSATTACKPOWER:
    case EFST_PLUSMAGICPOWER:
    case EFST_CRYSTAL:
    case EFST_ATKER_ASPD:
    case EFST_ATKER_MOVESPEED:
    case EFST_ANGEL_PROTECT:
    case EFST_ELECTRICSHOCKER:
    case EFST_WUGRIDER:
    case EFST_ADORAMUS:
    case EFST_ACARAJE:
    case EFST_WATER_SCREEN:
      break;
    case EFST_TWOHANDQUICKEN:
    case EFST_ONEHANDQUICKEN: {
      while (this->HasId(EF_MAKEBLUR)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAKEBLUR, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_MAKEBLUR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (effect) {
          effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR, EF_TWOHANDQUICKEN, 0);
        }
      }
      break;
    }
    case EFST_SPEARQUICKEN: {
      while (this->HasId(EF_MAKEBLUR)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAKEBLUR, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_MAKEBLUR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (effect) {
          effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR, EF_SPEARQUICKEN, 0);
        }
      }
      break;
    }
    case EFST_NJ_BUNSINJYUTSU:
      while (this->HasId(EF_BUNSINJYUTSU)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BUNSINJYUTSU, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_BUNSINJYUTSU, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_DEVIL1: {
      if (this->render.accountId != g_session.m_aid) {
        break;
      }
      if (static_cast<int>(d) >= 2 && static_cast<int>(d) <= 11) {
        const int effectId = static_cast<int>(d) + 0x1D9;
        if (!this->HasId(effectId)) {
          this->LaunchEffect(EF_BLACKDEVIL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
          g_soundMgr->PlayWave("effect\\_blind.wav", 0.0f, -100.0f, 0.0f, 250, 40, 1.0f, 0);
        }
        for (int i = 0; i < 10; ++i) {
          if (this->HasId(EF_DEVIL1 + i) == true) {
            this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_DEVIL1 + i, 0, 0, 0, 0, 0);
          }
        }
        this->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_STATUS_STATE, 0, 0, 0, 0, 0);
      CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
      if (player) {
        player->skillEffect = this->LaunchEffect(EF_STATUS_STATE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_PROPERTYUNDEAD:
      if (c == 0) {
        if (this->HasId(EF_UNDEADBODY)) {
          vector3d position{0.0f, 0.0f, 0.0f};
          do {
            this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_UNDEADBODY, 0, 0, 0, 0, 0);
            this->LaunchEffect(EF_UNDEADBODY_DEL, position, 0.0f);
          } while (this->HasId(EF_UNDEADBODY));
        }
      } else if (!this->HasId(EF_UNDEADBODY)) {
        this->LaunchEffect(EF_UNDEADBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_SKE:
      if (this->render.accountId == g_session.m_aid) {
        if (c != 0) {
          g_weatherEffect.StartDarken();
        } else {
          g_weatherEffect.StopDarken();
        }
      }
      break;
    case EFST_SMA_READY:
      if (c != 0) {
        this->LaunchEffect(EF_SMA_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_EXPLOSIONSPIRITS: {
      while (this->HasId(EF_GUMGANG)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GUMGANG, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_GUMGANG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      while (this->HasId(EF_MAKEBLUR)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAKEBLUR, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_MAKEBLUR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (effect) {
          effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR_RESET, EF_OVERTHRUST, 0);
        }
      }
      break;
    }
    case EFST_STEELBODY:
    case EFST_DBARRIER: {
      while (this->HasId(EF_STEELBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_STEELBODY, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_SU_STOOP, 0, 0, 0, 0, 0);
      }
      if (this->render.accountId != g_session.m_gid && !g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
        if (c == 0) {
          break;
        }
      } else {
        CPc* pc = static_cast<CPc*>(this);
        if (c != 0) {
          pc->virtue |= 0x10;
        } else {
          pc->virtue ^= 0x10;
        }
        if ((pc->virtue & 0x10) == 0 && (pc->appearanceFlags & 0x10) == 0) {
          break;
        }
      }
      this->LaunchEffect(EF_STEELBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->LaunchEffect(EF_SU_STOOP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    }
    case EFST_SG_SUN_WARM:
    case EFST_SG_MOON_WARM:
    case EFST_SG_STAR_WARM:
      while (this->HasId(EF_DOUBLEGUMGANG)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_DOUBLEGUMGANG, 0, 0, 0, 0, 0);
      }
      while (this->HasId(EF_REDLIGHTBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_REDLIGHTBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_DOUBLEGUMGANG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        this->LaunchEffect(EF_REDLIGHTBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_DAURA:
      while (this->HasId(EF_DOUBLEGUMGANG)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_DOUBLEGUMGANG, 0, 0, 0, 0, 0);
      }
      while (this->HasId(EF_REDLIGHTBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_REDLIGHTBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_DOUBLEGUMGANG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        this->LaunchEffect(EF_REDLIGHTBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_KAITE:
      while (this->HasId(EF_REFLECTBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_REFLECTBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_REFLECTBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_AURABLADE:
      while (this->HasId(EF_AURABLADE)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_AURABLADE, 0, 0, 0, 0, 0);
      }
      while (this->HasId(EF_AURABLADE2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_AURABLADE2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_AURABLADE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        this->LaunchEffect(EF_AURABLADE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_STOP:
      while (this->HasId(EF_NPC_STOP)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NPC_STOP, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_MOON: {
      while (this->HasId(EF_SPHEREWIND2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_SPHEREWIND2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_SPHEREWIND2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_MARIONETTE_MASTER: {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LINELINK3, 0, 0, 0, 0, 0);
      while (this->HasId(EF_PINKBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PINKBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_PINKBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_MARIONETTE: {
      while (this->HasId(EF_PINKBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PINKBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_PINKBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_LKCONCENTRATION: {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LKCONCENTRATION, 0, 0, 0, 0, 0);
      if (c != 0) {
        this->LaunchEffect(EF_LKCONCENTRATION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_BERSERK: {
      while (this->HasId(EF_REDBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_REDBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_REDBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_RG_CCONFINE_M:
    case EFST_RG_CCONFINE_S: {
      while (this->HasId(EF_NPC_STOP2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NPC_STOP2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_NPC_STOP2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_WZ_SIGHTBLASTER: {
      while (this->HasId(EF_SIGHT2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_SIGHT2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_SIGHT2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_POWERUP: {
      while (this->HasId(EF_GUMGANGNPC)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GUMGANGNPC, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_GUMGANGNPC, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_RUN: {
      if (this->HasId(EF_RUN)) {
        this->LaunchEffect(EF_STOPRUN, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_RUN, 0, 0, 0, 0, 0);
      break;
    }
    case EFST_TING: {
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave("effect\\T_벽튕김.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0);
      this->LaunchEffect(EF_QUAKEBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (this->HasId(EF_RUN)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_RUN, 0, 0, 0, 0, 0);
      }
      break;
    }
    case EFST_MAGICPOWER: {
      while (this->HasId(EF_LIGHTBLADE)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LIGHTBLADE, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_LIGHTBLADE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_OVERTHRUST:
    case EFST_OVERTHRUSTMAX: {
      while (this->HasId(EF_MAKEBLUR)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAKEBLUR, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_MAKEBLUR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (effect) {
          effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR, EF_OVERTHRUST, 0);
        }
      }
      break;
    }
    case EFST_ENERGYCOAT: {
      while (this->HasId(EF_MAKEBLUR)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAKEBLUR, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_MAKEBLUR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (effect) {
          effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR, EF_ENERGYCOAT, 0);
        }
      }
      break;
    }
    case EFST_TRICKDEAD:
      if (c != 0) {
        this->isTrickDead = 1;
        if (this->GetMonsterTransformJob() > 0) {
          this->SetAction(MONSTER_SPRITE_ACTION_DEAD, 4, MT_ONETIME);
        } else {
          this->SetAction(this->WeaponActionBase(ST_DEAD), 4, MT_ONETIME);
        }
        this->render.isMotionFreezed = true;
      } else {
        this->isTrickDead = 0;
        this->render.state = ST_STAND;
        this->render.isLieOnGround = false;
        this->render.trackBounds = 1;
        this->SetState(ST_STAND, 1);
        this->render.isMotionFreezed = false;
      }
      break;
    case EFST_ILLUSION:
      if (this->render.accountId == g_session.m_aid) {
        if (c != 0) {
          g_screenShakeDuration = 10000;
          g_screenShakeMode = SCREEN_SHAKE_ILLUSION;
          CGameMode* gameMode = g_modeMgr.GetGameMode();
          if (gameMode) {
            gameMode->camera->SetUp(vector3d{0.0f, -1.0f, 0.0f});
          }
        } else {
          g_screenShakeDuration = 0;
          CGameMode* gameMode = g_modeMgr.GetGameMode();
          if (gameMode) {
            gameMode->camera->SetUp(vector3d{0.0f, 1.0f, 0.0f});
          }
        }
      }
      break;
    case EFST_RICHMANKIM: {
      if (this->HasId(EF_CIRCLEPOWER4) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER4, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_WHISTLE:
    case EFST_HUMMING:
    case EFST_INTOABYSS: {
      if (this->HasId(EF_CIRCLEPOWER3) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER3, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_RINGNIBELUNGEN:
    case EFST_SIEGFRIED: {
      if (this->HasId(EF_CIRCLEPOWER7) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER7, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_APPLEIDUN: {
      if (this->HasId(EF_CIRCLEPOWER2) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER2, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_ETERNALCHAOS:
    case EFST_ROKISWEIL: {
      if (this->HasId(EF_ENERVATION7) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_ENERVATION7, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_ENERVATION7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_ASSASSINCROSS:
    case EFST_SERVICEFORYOU: {
      if (this->HasId(EF_CIRCLEPOWER6) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER6, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER6, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_FORTUNEKISS:
    case EFST_DRUMBATTLEFIELD: {
      if (this->HasId(EF_CIRCLEPOWER5) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER5, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_DONTFORGETME: {
      if (this->HasId(EF_DECAGILITY) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_DECAGILITY, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_DECAGILITY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_POEMBRAGI: {
      if (this->HasId(EF_CIRCLEPOWER8) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER8, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER8, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_DA_CONTRACT: {
      while (this->HasId(EF_M04)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_M04, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_M04, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    }
    case EFST_DUPLELIGHT: {
      while (this->HasId(EF_CHOOKGI_N)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_N, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_CHOOKGI_N, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        vector3d scale{0.0f, 0.0f, 0.0f};
        scale.x = 2.0f;
        if (effect) {
          effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&scale), 0, 0);
        }
      }
      break;
    }
    case EFST_ORATIO:
      while (this->HasId(EF_ORATIO)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_ORATIO, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_ORATIO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_BLOOD_SUCKER:
      while (this->HasId(EF_REDBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_REDBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_REDBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_BANDING:
      if (c != 0) {
        if (!this->HasId(EF_PRIMECHARGE3)) {
          this->LaunchEffect(EF_PRIMECHARGE3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        }
      }
      break;
    case EFST_CURSEDCIRCLE_ATKER:
    case EFST_CURSEDCIRCLE_TARGET: {
      unsigned char shade;
      bool frozen;
      if (c != 0) {
        shade = 0x40;
        frozen = true;
      } else {
        shade = 0xFF;
        frozen = false;
      }
      this->render.isMotionFreezed = frozen;
      this->render.colorLocked = frozen;
      this->render.colorChannels.red = shade;
      this->render.colorChannels.green = shade;
      this->render.colorChannels.blue = shade;
      break;
    }
    case EFST_STRIKING:
      if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
        while (this->HasId(EF_MAKEHALLU2)) {
          this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAKEHALLU2, 0, 0, 0, 0, 0);
        }
        if (c != 0) {
          CRagEffect* effect = this->LaunchEffect(EF_MAKEHALLU2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
          if (effect) {
            effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR, EF_MAKEHALLU2, 0);
          }
        }
      }
      break;
    case EFST_VENOMIMPRESS:
      while (this->HasId(EF_VENOMIMPRESS)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_VENOMIMPRESS, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_VENOMIMPRESS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_FROSTMISTY:
      while (this->HasId(EF_FROSTMISTY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_FROSTMISTY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_FROSTMISTY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_COLD:
      while (this->HasId(EF_COLDSTATUS)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_COLDSTATUS, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_COLDSTATUS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_SUMMON1:
      this->SetTetraBall(0, static_cast<int>(c), static_cast<int>(d));
      break;
    case EFST_SUMMON2:
      this->SetTetraBall(1, static_cast<int>(c), static_cast<int>(d));
      break;
    case EFST_SUMMON3:
      this->SetTetraBall(2, static_cast<int>(c), static_cast<int>(d));
      break;
    case EFST_SUMMON4:
      this->SetTetraBall(3, static_cast<int>(c), static_cast<int>(d));
      break;
    case EFST_SUMMON5:
      this->SetTetraBall(4, static_cast<int>(c), static_cast<int>(d));
      break;
    case EFST_ROLLINGCUTTER:
      if (c == 1) {
        if (d <= 10 && d > 0) {
          for (int i = 0; i < 10; ++i) {
            g_effectMgr->Retire(this->render.accountId, EF_NEW_ROLLINGCUTTER_COUNT_01 + i);
            g_effectMgr->Retire(this->render.accountId, EF_MINEFFECT_ROLLINGCUTTER_01 + i);
          }
          if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
            g_effectMgr->Spawn(this->render.accountId, static_cast<int>(d) + 0x5BA, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
          } else {
            g_effectMgr->Spawn(this->render.accountId, static_cast<int>(d) + 0x513, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
          }
        }
      } else {
        for (int i = 0; i < 10; ++i) {
          g_effectMgr->Retire(this->render.accountId, EF_NEW_ROLLINGCUTTER_COUNT_01 + i);
          g_effectMgr->Retire(this->render.accountId, EF_MINEFFECT_ROLLINGCUTTER_01 + i);
        }
      }
      break;
    case EFST_SIREN:
      if (c == 1) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_HEARTASURA, 0, 0, 0, 0, 0);
        this->LaunchEffect(EF_HEARTASURA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_HEARTASURA, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_SONG_OF_MANA:
      if (c == 1) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER3, 0, 0, 0, 0, 0);
        this->LaunchEffect(EF_CIRCLEPOWER3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_DANCE_WITH_WUG:
      if (c == 1) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER4, 0, 0, 0, 0, 0);
        this->LaunchEffect(EF_CIRCLEPOWER4, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_LERADS_DEW:
      if (c == 1) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER5, 0, 0, 0, 0, 0);
        this->LaunchEffect(EF_CIRCLEPOWER5, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_DEEP_SLEEP:
      if (c == 1) {
        this->SendMsg(nullptr, AM_MAKE_SLEEP_EFFECT, 0, 0, 0, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_SLEEP_EFFECT, 0, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_NETHERWORLD:
      while (this->HasId(EF_NPC_STOP)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NPC_STOP, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_NPC_STOP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_CAMOUFLAGE:
      while (this->HasId(EF_CLOAKING2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CLOAKING2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_CLOAKING2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      if (this->hpGaugeWindow) {
        if (c != 0) {
          this->hpGaugeWindow->SetMode(0);
        } else {
          this->hpGaugeWindow->SetMode(1);
        }
      }
      break;
    case EFST_MANHOLE:
      while (this->HasId(EF_MANHOLE)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MANHOLE, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        g_soundMgr->PlayWave("effect\\manhole.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
        if (!g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          this->LaunchEffect(EF_MANHOLE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        }
      }
      return;
    case EFST_SHADOWFORM:
      while (this->HasId(EF_CLOAKING3)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CLOAKING3, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LINELINK4, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_CLOAKING3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_STEALTHFIELD:
      while (this->HasId(EF_CLOAKING2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CLOAKING2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_CLOAKING2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_WUGDASH:
      while (this->HasId(EF_BUNSINJYUTSU2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BUNSINJYUTSU2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_BUNSINJYUTSU2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_DA_BLACK:
      if (this->render.accountId == g_session.m_aid) {
        g_screenShakeDuration = 1;
        g_screenShakeMode = SCREEN_SHAKE_DARKNESS;
      }
      break;
    case EFST_MER_FLEE: {
      const int text = reinterpret_cast<int>("FLEE UP!");
      this->SendMsg(nullptr, AM_CHAT, text, 0, 0, 0, 0, 0);
      this->LaunchEffect(EF_AGIUP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    }
    case EFST_MER_ATK: {
      const int text = reinterpret_cast<int>("ATK UP!");
      this->SendMsg(nullptr, AM_CHAT, text, 0, 0, 0, 0, 0);
      this->LaunchEffect(EF_AGIUP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    }
    case EFST_MER_HIT: {
      const int text = reinterpret_cast<int>("DEX UP!");
      this->SendMsg(nullptr, AM_CHAT, text, 0, 0, 0, 0, 0);
      this->LaunchEffect(EF_AGIUP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    }
    case EFST_MER_HP: {
      const int text = reinterpret_cast<int>("HP UP!");
      this->SendMsg(nullptr, AM_CHAT, text, 0, 0, 0, 0, 0);
      this->LaunchEffect(EF_AGIUP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    }
    case EFST_MER_SP: {
      const int text = reinterpret_cast<int>("SP UP!");
      this->SendMsg(nullptr, AM_CHAT, text, 0, 0, 0, 0, 0);
      this->LaunchEffect(EF_AGIUP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      break;
    }
    case EFST_UNLIMITED_HUMMING_VOICE:
      if (this->HasId(EF_CIRCLEPOWER3) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER3, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_CIRCLEPOWER3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_MELODYOFSINK:
      if (this->HasId(EF_LEXDIVINA) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEXDIVINA, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_LEXDIVINA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_BEYOND_OF_WARCRY:
      if (this->HasId(EF_STASIS) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_STASIS, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_STASIS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_SATURDAY_NIGHT_FEVER:
      if (this->HasId(EF_ENERVATION7) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_ENERVATION7, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        this->LaunchEffect(EF_ENERVATION7, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_PAIN_KILLER:
    case EFST_LIGHT_OF_REGENE:
    case EFST_OVERED_BOOST:
    case EFST_STYLE_CHANGE:
    case EFST_MAGMA_FLOW:
    case EFST_PYROCLASTIC:
    case EFST_VOLCANIC_ASH:
    case EFST_OVERLAPEXPUP:
    case EFST_EQUIPPED_DIVINE_ARMOR:
    case EFST_EQUIPPED_HOLY_ARMOR:
      break;
    case EFST_EQUIPED_FLOOR:
      g_effectMgr->SpawnLevel99(this, on, static_cast<int>(d));
      break;
    case EFST_GRANITIC_ARMOR:
      while (this->HasId(EF_GRAYBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GRAYBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_GRAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_ALL_RIDING: {
      if (this->render.state == ST_R_DODGE) {
        this->SetState(ST_STAND, 1);
      }
      int job;
      if (c > 0) {
        this->SetRiding(1);
        job = this->GetEffectiveJob(-1);
      } else {
        this->SetRiding(0);
        job = g_session.BaseJob(this->GetEffectiveJob(-1));
      }
      this->SetActorJob(job);
      this->SetBodyPalette(this->render.bodyPalette);
      this->SetSprRobe(0, 1);
      break;
    }
    case EFST_MONSTER_TRANSFORM:
    case EFST_KYOUGAKU:
    case EFST_ACTIVE_MONSTER_TRANSFORM: {
      if (c != 0) {
        this->SetTransformJob(static_cast<int>(d), this->TransformSlot(static_cast<int>(b)));
      } else {
        this->SetTransformJob(-1, this->TransformSlot(static_cast<int>(b)));
        if (this->render.state == ST_DEAD) {
          this->SetAction(this->WeaponActionBase(ST_DEAD), 4, MT_ONETIME);
        }
      }
      break;
    }
    case EFST_KO_JYUMONJIKIRI:
      g_effectMgr->Retire(this->render.accountId, EF_RED_CROSS);
      if (c != 0 && g_effectMgr->HasAllocator(EF_RED_CROSS)) {
        g_effectMgr->Spawn(this->render.accountId, EF_RED_CROSS, this->placement.position, 0, -1, 0, 0);
      }
      break;
    case EFST_KYOMU:
      while (this->HasId(EF_GRAYBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GRAYBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_GRAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_KAGEMUSYA:
      while (this->HasId(EF_KAGEMUSYA)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_KAGEMUSYA, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_KAGEMUSYA, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_MEIKYOUSISUI:
      while (this->HasId(EF_SPHEREWIND2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_SPHEREWIND2, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        CRagEffect* effect = this->LaunchEffect(EF_SPHEREWIND2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        if (effect) {
          effect->colorChannels[0] = 180;
          effect->colorChannels[1] = 180;
          effect->colorChannels[2] = -1;
        }
      }
      break;
    case EFST_ZANGETSU:
      while (this->HasId(EF_BLUELIGHTBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BLUELIGHTBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_BLUELIGHTBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_GENSOU:
      g_effectMgr->Retire(this->render.accountId, EF_OB_GENSOU);
      if (c != 0 && g_effectMgr->HasAllocator(EF_OB_GENSOU)) {
        effects = g_effectMgr;
        CEffect* orb = effects->Spawn(this->render.accountId, EF_OB_GENSOU, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (orb) {
          static_cast<CEnergyOrbEffect*>(orb)->SetCount(10);
        }
      }
      while (this->HasId(EF_GRAYBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GRAYBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_GRAYBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_AKAITSUKI:
      while (this->HasId(EF_REDLIGHTBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_REDLIGHTBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_REDLIGHTBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_SHOW_HP:
      this->hasHp = c != 0;
      break;
    case EFST_HAT_EFFECT:
      this->SetStackedEffect(EF_HAT_EFFECT, c > 0);
      break;
    case EFST_MOONSTAR:
      this->SetStackedEffect(EF_MOONSTAR, c > 0);
      break;
    case EFST_DECORATION_OF_MUSIC:
      this->SetStackedEffect(EF_MUSIC_HAT, c > 0);
      break;
    case EFST_STRANGELIGHTS:
      this->SetStackedEffect(EF_STRANGELIGHTS, c > 0);
      break;
    case EFST_SUPER_STAR:
      this->SetStackedEffect(EF_SUPER_STAR, c > 0);
      break;
    case EFST_ON_PUSH_CART:
      if (c != 0) {
        if (static_cast<std::int64_t>(this->cartType) == d) {
          break;
        }
        this->cartType = static_cast<int>(d);
        if (IsHiding(this->stateFlags) || IsCloaking(this->stateFlags) || IsInvisible(this->stateFlags)) {
          break;
        }
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      } else {
        this->cartType = 0;
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_FLOWER_LEAF:
      if (c != 0) {
        g_effectMgr->Spawn(this->render.accountId, EF_CHERRYBLOSSOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_CHERRYBLOSSOM);
      }
      break;
    case EFST_RAY_OF_PROTECTION:
      while (this->HasId(EF_ALL_RAY_OF_PROTECTION)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_ALL_RAY_OF_PROTECTION, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_ALL_RAY_OF_PROTECTION, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_CLAN_INFO:
      this->isClanMember = e != 0;
      this->clanId = static_cast<int>(e);
      break;
    case EFST_HANDICAPSTATE_ICEEXPLO:
      if (c != 0) {
        this->SendMsg(nullptr, AM_CHANGE_COLOR, 50, 150, 255, 0, 0, 0);
      }
      break;
    case EFST_MAXPAIN:
      while (this->HasId(EF_YELLOBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_YELLOBODY, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_YELLOBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_DARKCROW:
      while (this->HasId(EF_GC_DARKCROW)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GC_DARKCROW, 0, 0, 0, 0, 0);
      }
      if (on) {
        this->LaunchEffect(EF_GC_DARKCROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        this->LaunchEffect(EF_GC_DARKCROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        this->LaunchEffect(EF_GC_DARKCROW, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_TELEKINESIS_INTENSE:
      while (this->HasId(EF_WL_TELEKINESIS_INTENSE)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_WL_TELEKINESIS_INTENSE, 0, 0, 0, 0, 0);
      }
      if (on) {
        this->LaunchEffect(EF_WL_TELEKINESIS_INTENSE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_ILLUSIONDOPING:
      while (this->HasId(EF_GN_ILLUSIONDOPING)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_GN_ILLUSIONDOPING, 0, 0, 0, 0, 0);
      }
      if (on) {
        this->LaunchEffect(EF_GN_ILLUSIONDOPING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_WIDEWEB:
      while (this->HasId(EF_BOTTOM_SPIDER)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BOTTOM_SPIDER, 0, 0, 0, 0, 0);
      }
      if (on) {
        this->LaunchEffect(EF_BOTTOM_SPIDER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_BURNT:
      while (this->HasId(EF_NPC_BURNT)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NPC_BURNT, 0, 0, 0, 0, 0);
      }
      if (on) {
        this->LaunchEffect(EF_NPC_BURNT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_CHILL:
      while (this->HasId(EF_NPC_CHILL)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NPC_CHILL, 0, 0, 0, 0, 0);
      }
      if (on) {
        this->LaunchEffect(EF_NPC_CHILL, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_OFFERTORIUM:
      while (this->HasId(EF_AB_OFFERTORIUM_RING)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_AB_OFFERTORIUM_RING, 0, 0, 0, 0, 0);
      }
      if (on) {
        this->LaunchEffect(EF_AB_OFFERTORIUM_RING, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_C_MARKER:
      this->SendMsg(this, AM_DELETE_EFFECT, EF_C_MAKER_1, 0, 0, 0, 0, 0);
      if (on) {
        auto marker = g_session.miniMapEffectMarkers.find(static_cast<int>(this->render.accountId));
        if (marker == g_session.miniMapEffectMarkers.end() && g_effectMgr->HasAllocator(EF_C_MAKER)) {
          g_effectMgr->Spawn(this->render.accountId, EF_C_MAKER, this->placement.position, 0, -1, 0, 0);
        }
        if (g_effectMgr->HasAllocator(EF_C_MAKER_1)) {
          g_effectMgr->Spawn(this->render.accountId, EF_C_MAKER_1, this->placement.position, 0, -1, 0, 0);
        }
      }
      break;
    case EFST_ANTI_M_BLAST:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_RL_ANTI_MATERIAL_BLAST, this->placement.position, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_RL_ANTI_MATERIAL_BLAST);
      }
      break;
    case EFST_E_QD_SHOT_READY:
      g_effectMgr->Spawn(0, EF_QD_SHOT, this->placement.position, 0, -1, 0, 0);
      break;
    case EFST_H_MINE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_H_MINE, this->placement.position, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_H_MINE);
      }
      break;
    case EFST_H_MINE_SPLASH:
      if (on) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_C_MAKER, 0, 0, 0, 0, 0);
        g_effectMgr->Spawn(0, EF_RL_EXPLOSION, this->placement.position, 0, -1, 0, 0);
      }
      break;
    case EFST_FLOWERSMOKE:
      this->SetStackedEffect(EF_FLOWERSMOKE, c > 0);
      break;
    case EFST_HALLUCINATIONWALK:
    case EFST_NPC_HALLUCINATIONWALK: {
      while (this->HasId(EF_MAKEHALLU)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAKEHALLU, 0, 0, 0, 0, 0);
      }
      if (c == 0) {
        break;
      }
      CRagEffect* effect = this->LaunchEffect(EF_MAKEHALLU, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (!effect) {
        break;
      }
      effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR, EF_MAKEHALLU, 0);
      return;
    }
    case EFST_SOULLINK:
    case EFST_SOULSHADOW:
    case EFST_SOULFAIRY:
    case EFST_SOULFALCON:
    case EFST_SOULGOLEM:
      if (this->render.accountId == g_session.m_aid) {
        if (c != 0) {
          g_weatherEffect.StartDarken();
          return;
        }
        g_weatherEffect.StopDarken();
      } else if (c != 0) {
        break;
      }
      while (this->HasId(EF_ASURABODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_ASURABODY, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_HAPPINESS_STAR:
      this->SetStackedEffect(EF_HAPPINESSSTAR, c > 0);
      break;
    case EFST_FSTONE:
      this->SetStackedEffect(EF_FSTONE, c > 0);
      break;
    case EFST_QSCARABA:
      this->SetStackedEffect(EF_QSCARABA, c > 0);
      break;
    case EFST_LJOSALFAR:
      this->SetStackedEffect(EF_LJOSALFAR, c > 0);
      break;
    case EFST_MAPLE_FALLS:
      this->SetStackedEffect(EF_MAPLE_FALLS, c > 0);
      break;
    case EFST_DRESS_UP:
      if (g_session.m_aid == this->render.accountId) {
        g_session.dressUpState = static_cast<int>(d);
      }
      this->mountedState = static_cast<int>(d);
      this->SetSprJob(this->GetEffectiveJob(-1));
      this->SetImfFileName();
      this->SetHeadPaletteName();
      this->SetBodyPaletteName();
      break;
    case EFST_MARKING_USE_CHANGEMONSTER:
      if (c != 0) {
        g_effectMgr->Spawn(this->render.accountId, EF_MARKING_USE_CHANGEMONSTER, this->placement.position, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_MARKING_USE_CHANGEMONSTER);
      }
      break;
    case EFST_MAGICAL_FEATHER:
      this->SetStackedEffect(EF_MAGICAL_FEATHER, c > 0);
      break;
    case EFST_MERMAID_LONGING:
      this->SetStackedEffect(EF_MERMAID_LONGING, c > 0);
      break;
    case EFST_TIME_ACCESSORY:
      this->SetStackedEffect(EF_TIME_ACCESSORY, c > 0);
      break;
    case EFST_HEAD_EQUIPMENT_EFFECT:
      this->SetStackedEffect(static_cast<int>(d) + EF_HAT_EFFECT_BASE, c > 0);
      break;
    case EFST_SPRITEMABLE:
      g_effectMgr->Retire(this->render.accountId, EF_SPRITEMABLE);
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_SPRITEMABLE, this->placement.position, 0, -1, 0, 0);
      }
      break;
    case EFST_SUHIDE:
      if (on == true) {
        this->SetState(ST_SU_HIDE, 1);
        this->render.isMotionFreezed = true;
        this->render.specialMotionLocked = 1;
      } else {
        this->render.state = ST_STAND;
        this->render.isLieOnGround = false;
        this->render.trackBounds = 1;
        this->SetState(ST_STAND, 1);
        this->render.isMotionFreezed = false;
        this->render.specialMotionLocked = 0;
      }
      break;
    case EFST_SU_STOOP:
      if (on == true) {
        this->SetState(ST_SU_STOOP, 1);
      } else if (this->render.specialMotionLocked == 0) {
        this->SetState(ST_STAND, 1);
      }
      break;
    case EFST_TUNAPARTY:
      if (on == true) {
        effects = g_effectMgr;
        if (!effects->Has(this->render.accountId, EF_TUNAPARTY)) {
          g_effectMgr->Spawn(this->render.accountId, EF_TUNAPARTY, this->placement.position, 0, -1, 0, 0);
        }
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_TUNAPARTY);
      }
      break;
    case EFST_SV_ROOTTWIST:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_SU_SV_ROOTTWIST, this->placement.position, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_SU_SV_ROOTTWIST);
      }
      break;
    case EFST_BITESCAR:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_BITE_SCAR, this->placement.position, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_BITE_SCAR);
      }
      break;
    case EFST_SOULATTACK:
      if (g_session.IsDoramJob(this->GetEffectiveJob(-1))) {
        static_cast<CPc*>(this)->alternateDoramAppearance[0] = on;
      }
      break;
    case EFST_IMMUNE_PROPERTY_NOTHING:
    case EFST_IMMUNE_PROPERTY_WATER:
    case EFST_IMMUNE_PROPERTY_GROUND:
    case EFST_IMMUNE_PROPERTY_FIRE:
    case EFST_IMMUNE_PROPERTY_WIND:
    case EFST_IMMUNE_PROPERTY_POISON:
    case EFST_IMMUNE_PROPERTY_SAINT:
    case EFST_IMMUNE_PROPERTY_DARKNESS:
    case EFST_IMMUNE_PROPERTY_TELEKINESIS:
    case EFST_IMMUNE_PROPERTY_UNDEAD: {
      const int effectId = static_cast<int>(b) + 0x87;
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effects = g_effectMgr;
        if (effects->Has(this->render.accountId, effectId) == true) {
          g_effectMgr->Retire(this->render.accountId, effectId);
        }
      }
      break;
    }
    case EFST_GRAVITYCONTROL: {
      if (g_effectMgr->Has(this->render.accountId, EF_GRAVITY_CONTROL) == true) {
        g_effectMgr->Retire(this->render.accountId, EF_GRAVITY_CONTROL);
      }
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_GRAVITY_CONTROL, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        const vector3d& player =
          static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
        g_soundMgr->PlayWave(
          "effect\\t_캐스팅.wav", this->placement.position.x - player.x, 0.0f,
          this->placement.position.z - player.z, 250, 40, 1.0f, 0
        );
      }
      break;
    }
    case EFST_SUNSTANCE:
      if (g_effectMgr->Has(this->render.accountId, EF_SUN_STANCE) == true) {
        g_effectMgr->Retire(this->render.accountId, EF_SUN_STANCE);
      }
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_SUN_STANCE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case EFST_LUNARSTANCE:
      if (g_effectMgr->Has(this->render.accountId, EF_LUNAR_STANCE) == true) {
        g_effectMgr->Retire(this->render.accountId, EF_LUNAR_STANCE);
      }
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_LUNAR_STANCE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case EFST_STARSTANCE:
      if (g_effectMgr->Has(this->render.accountId, EF_STAR_STANCE) == true) {
        g_effectMgr->Retire(this->render.accountId, EF_STAR_STANCE);
      }
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_STAR_STANCE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case EFST_UNIVERSESTANCE:
      if (g_effectMgr->Has(this->render.accountId, EF_UNIVERSE_STANCE) == true) {
        g_effectMgr->Retire(this->render.accountId, EF_UNIVERSE_STANCE);
      }
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_UNIVERSE_STANCE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case EFST_FLASHKICK:
      if (g_effectMgr->Has(this->render.accountId, EF_FLASH_KICK) == true) {
        g_effectMgr->Retire(this->render.accountId, EF_FLASH_KICK);
      }
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_FLASH_KICK, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case EFST_SOULUNITY: {
      if (g_effectMgr->Has(this->render.accountId, EF_SOUL_UNITY) == true) {
        g_effectMgr->Retire(this->render.accountId, EF_SOUL_UNITY);
      }
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_SOUL_UNITY, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        const vector3d& player =
          static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
        g_soundMgr->PlayWave(
          "effect\\t_바람방출.wav", this->placement.position.x - player.x, 0.0f,
          this->placement.position.z - player.z, 250, 40, 1.0f, 0
        );
      }
      break;
    }
    case EFST_ASSUMPTIO:
    case EFST_ASSUMPTIO2:
    case EFST_ASSUMPTIO_BUFF:
      while (this->HasId(EF_ASSUMPTIO)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_ASSUMPTIO, 0, 0, 0, 0, 0);
      }
      if (c != 0) {
        this->LaunchEffect(EF_ASSUMPTIO, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_SOULCURSE:
      if (c == 1) {
        effects = g_effectMgr;
        if (effects->Find(this->render.accountId, EF_QSCARABA_VISUAL)) {
          break;
        }
        g_effectMgr->Spawn(this->render.accountId, EF_QSCARABA_VISUAL, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        g_soundMgr->PlayWave("effect\\s포이즌버스터.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      } else {
        CEffect* const effect = g_effectMgr->Find(this->render.accountId, EF_QSCARABA_VISUAL);
        if (effect) {
          g_effectMgr->Retire(effect, 1);
        }
      }
      break;
    case EFST_SOUND_OF_DESTRUCTION: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (!actor) {
        break;
      }
      g_effectMgr->Retire(actor->render.accountId, EF_NEW_SOUNDOFDESTRUCTION_TARGET);
      if (on == true) {
        g_effectMgr->Spawn(actor->render.accountId, EF_NEW_SOUNDOFDESTRUCTION_TARGET, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    }
    case EFST_EARTHSHAKER: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (actor->HasId(EF_EARTHSHAKER_BODY) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_EARTHSHAKER_BODY, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        actor->LaunchEffect(EF_EARTHSHAKER_BODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_MAGIC_POISON: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (actor->HasId(EF_PINKBODY) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PINKBODY, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        actor->LaunchEffect(EF_PINKBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_MISTY_FROST: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (actor->HasId(EF_NEW_GRANDCROSS) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_NEW_GRANDCROSS, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        actor->LaunchEffect(EF_NEW_GRANDCROSS, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_PRISON: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (actor->HasId(EF_WHITEIMPRISON_STATE) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_WHITEIMPRISON_STATE, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        actor->LaunchEffect(EF_WHITEIMPRISON_STATE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_MADOGEAR_TYPE: {
      CGameActor* target;
      if (this->render.accountId != g_session.m_aid) {
        target = mode->scene->GetGameActorByAID(this->render.accountId);
      } else {
        target = this;
      }
      if (!target) {
        break;
      }
      if (c == 1) {
        if (d == MADOGEAR_TYPE_ARMOR) {
          target->SetMadogearType(MADOGEAR_TYPE_ARMOR);
          if (this->render.accountId == g_session.m_aid) {
            g_session.madogearType = MADOGEAR_TYPE_ARMOR;
          }
        } else {
          target->SetMadogearType(MADOGEAR_TYPE_GEAR);
          if (this->render.accountId == g_session.m_aid) {
            g_session.madogearType = MADOGEAR_TYPE_GEAR;
          }
        }
        target->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
      } else {
        target->SetMadogearType(MADOGEAR_TYPE_NONE);
        if (this->render.accountId == g_session.m_aid) {
          g_session.madogearType = MADOGEAR_TYPE_NONE;
        }
        target->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
      }
      break;
    }
    case EFST_RELIEVE_DAMAGE: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (!actor) {
        break;
      }
      g_effectMgr->Retire(actor->render.accountId, EF_TETRA_VORTEX_CORE_REUSE);
      if (on == true) {
        g_effectMgr->Spawn(actor->render.accountId, EF_TETRA_VORTEX_CORE_REUSE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    }
    case EFST_LOCKON_LASER: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (!actor) {
        break;
      }
      if (actor->HasId(EF_MAGIC_CIRCLE_1) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_MAGIC_CIRCLE_1, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        actor->LaunchEffect(EF_MAGIC_CIRCLE_1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_HELLS_PLANT_ARMOR: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (!actor) {
        break;
      }
      if (actor->HasId(EF_POK_MAGIC) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_POK_MAGIC, 0, 0, 0, 0, 0);
      }
      if (on == true) {
        actor->LaunchEffect(EF_POK_MAGIC, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    }
    case EFST_HANDICAPSTATE_DEEPBLIND: {
      if (this->render.accountId != g_session.m_aid) {
        break;
      }
      if (c == 1) {
        if (!this->HasId(EF_BLIND)) {
          this->LaunchEffect(EF_BLIND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        }
        g_overrideColor = 1;
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_STATUS_STATE, 0, 0, 0, 0, 0);
        CPlayer* const player = g_modeMgr.GetGameMode()->scene->player;
        if (player) {
          player->skillEffect = this->LaunchEffect(EF_STATUS_STATE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        }
      } else {
        if (this->HasId(EF_BLIND) == true) {
          this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BLIND, 0, 0, 0, 0, 0);
        }
        g_overrideColor = 0;
      }
      this->SetInstantValue(0x10, on);
      break;
    }
    case EFST_HANDICAPSTATE_DEEPSILENCE:
      if (c == 1) {
        this->SendMsg(nullptr, AM_MAKE_DEEPSILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_DEEPSILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_HANDICAPSTATE_SWOONING:
      if (c == 1) {
        this->SendMsg(nullptr, AM_MAKE_DEEPSILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
        g_effectMgr->Retire(this->render.accountId, EF_STATE_SWOONING);
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_SWOONING, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_DEEPSILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
        g_effectMgr->Retire(this->render.accountId, EF_STATE_SWOONING);
      }
      break;
    case EFST_HANDICAPSTATE_LASSITUDE:
      if (c == 1) {
        this->SendMsg(nullptr, AM_MAKE_LASSITUDE_EFFECT, 0, 0, 0, 0, 0, 0);
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_LASSITUDE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_LASSITUDE_EFFECT, 0, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_HANDICAPSTATE_FROSTBITE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_FROSTBITE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effects = g_effectMgr;
        if (effects->Has(this->render.accountId, EF_STATE_FROSTBITE)) {
          g_effectMgr->Retire(this->render.accountId, EF_STATE_FROSTBITE);
          g_effectMgr->Spawn(this->render.accountId, EF_STATE_FROSTBITE_FINISH, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        }
      }
      if (this->render.accountId == g_session.m_aid) {
        if (on == true) {
          g_effectMgr->Spawn(this->render.accountId, EF_FROSTBITE_SCREEN, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        } else {
          g_effectMgr->Retire(this->render.accountId, EF_FROSTBITE_SCREEN);
        }
      }
      break;
    case EFST_HANDICAPSTATE_LIGHTNINGSTRIKE:
      if (on == true) {
        g_effectMgr->Retire(this->render.accountId, EF_STATE_LIGHTNINGSTRIKE);
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_LIGHTNINGSTRIKE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_STATE_LIGHTNINGSTRIKE);
      }
      break;
    case EFST_HANDICAPSTATE_CRYSTALLIZATION:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_CRYSTALLIZATION, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_STATE_CRYSTALLIZATION);
      }
      break;
    case EFST_HANDICAPSTATE_HOLYFLAME:
      if (on == true) {
        this->SendMsg(nullptr, AM_CHANGE_COLOR, 0xFF, 0, 0, 0, 0, 0);
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_HOLYFLAME, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_RETURN_COLOR, 0, 0, 0, 0, 0, 0);
      }
      this->SetInstantValue(0xC, on);
      break;
    case EFST_HANDICAPSTATE_CONFLAGRATION:
      if (on == true) {
        this->SendMsg(nullptr, AM_CHANGE_COLOR, 0xFF, 0, 0, 0, 0, 0);
        g_effectMgr->Retire(this->render.accountId, EF_STATE_CONFLAGRATION);
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_CONFLAGRATION, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_RETURN_COLOR, 0, 0, 0, 0, 0, 0);
        g_effectMgr->Retire(this->render.accountId, EF_STATE_CONFLAGRATION);
      }
      this->SetInstantValue(0xD, on);
      break;
    case EFST_HANDICAPSTATE_MISFORTUNE:
      if (on == true) {
        this->SendMsg(nullptr, AM_MAKE_MISFORTUNE_EFFECT, 0, 0, 0, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_MISFORTUNE_EFFECT, 0, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_HANDICAPSTATE_DEADLYPOISON:
      if (on == true) {
        this->SendMsg(nullptr, AM_CHANGE_COLOR, 0xAA, 0, 0xAA, 0, 0, 0);
        g_effectMgr->Spawn(this->render.accountId, EF_STATE_DEADLYPOISON, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_RETURN_COLOR, 0, 0, 0, 0, 0, 0);
        g_effectMgr->Retire(this->render.accountId, EF_STATE_DEADLYPOISON);
      }
      this->SetInstantValue(0xE, on);
      break;
    case EFST_HANDICAPSTATE_DEPRESSION:
      if (on == true) {
        this->SendMsg(nullptr, AM_CHANGE_COLOR, 0, 0, 0xFF, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_RETURN_COLOR, 0, 0, 0, 0, 0, 0);
      }
      this->SetInstantValue(0xF, on);
      break;
    case EFST_DRAGONIC_AURA: {
      CGameActor* actor = this;
      if (actor->render.accountId != g_session.m_aid) {
        actor = mode->scene->GetGameActorByAID(actor->render.accountId);
      }
      if (!actor) {
        break;
      }
      g_effectMgr->Retire(actor->render.accountId, EF_DRAGONIC_AURA_BUFF);
      g_effectMgr->Retire(actor->render.accountId, EF_DRAGONIC_AURA_BUFF_BOTTOM);
      if (on == true) {
        g_effectMgr->Spawn(actor->render.accountId, EF_DRAGONIC_AURA_BUFF, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        g_effectMgr->Spawn(actor->render.accountId, EF_DRAGONIC_AURA_BUFF_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    }
    case EFST_FIRST_BRAND: {
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_FIRST_BRAND_START, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effects = g_effectMgr;
        CEffect* const second = effects->Spawn(this->render.accountId, EF_FIRST_BRAND, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effects = g_effectMgr;
        CEffect* const third = effects->Spawn(this->render.accountId, EF_FIRST_BRAND_AURA, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (second) {
          second->SetDelay(1000);
        }
        if (third) {
          third->SetDelay(1000);
        }
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_FIRST_BRAND);
        g_effectMgr->Retire(this->render.accountId, EF_FIRST_BRAND_AURA);
      }
      break;
    }
    case EFST_SECOND_BRAND: {
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_SECOND_FAITH_START, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effects = g_effectMgr;
        CEffect* const second = effects->Spawn(this->render.accountId, EF_SECOND_FAITH, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        effects = g_effectMgr;
        CEffect* const third = effects->Spawn(this->render.accountId, EF_SECOND_FAITH_AURA, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        if (second) {
          second->SetDelay(1000);
        }
        if (third) {
          third->SetDelay(1000);
        }
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_SECOND_FAITH_START);
        g_effectMgr->Retire(this->render.accountId, EF_SECOND_FAITH);
        g_effectMgr->Retire(this->render.accountId, EF_SECOND_FAITH_AURA);
      }
      break;
    }
    case EFST_HOLY_OIL:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_OLEUM_SANCTUM_LOOP, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_OLEUM_SANCTUM_LOOP);
      }
      break;
    case EFST_MEDIALE:
      if (on == true) {
        if (!g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) && !g_effectMgr->Find(this->render.accountId, EF_MEDIALE_VOTUM_LOOP)) {
          g_effectMgr->Spawn(this->render.accountId, EF_MEDIALE_VOTUM_LOOP, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        }
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_MEDIALE_VOTUM_LOOP);
      }
      break;
    case EFST_DEADLY_DEFEASANCE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_DEADLY_PROJECTION, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effects = g_effectMgr;
        if (CEffect* const effect = effects->Find(this->render.accountId, EF_DEADLY_PROJECTION)) {
          g_effectMgr->Retire(effect, 1);
        }
      }
      break;
    case EFST_CLIMAX:
      g_effectMgr->Retire(this->render.accountId, EF_CLIMAX);
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_CLIMAX, this->placement.position, 0, static_cast<int>(d), 0, 0);
      }
      break;
    case EFST_FIRST_FAITH_POWER:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_FIRST_FAITH_POWER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_FIRST_FAITH_POWER);
      }
      break;
    case EFST_SECOND_JUDGE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_JUDGE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        g_effectMgr->Spawn(this->render.accountId, EF_JUDGE_AURA, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_JUDGE);
        g_effectMgr->Retire(this->render.accountId, EF_JUDGE_AURA);
      }
      break;
    case EFST_THIRD_EXOR_FLAME:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_THIRD_EXOR_FLAME, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        g_effectMgr->Spawn(this->render.accountId, EF_THIRD_EXOR_FLAME_AURA, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_THIRD_EXOR_FLAME);
        g_effectMgr->Retire(this->render.accountId, EF_THIRD_EXOR_FLAME_AURA);
      }
      break;
    case EFST_ABYSS_SLAYER:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_ABYSS_SLAYER, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_ABYSS_SLAYER);
      }
      break;
    case EFST_D_MACHINE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_NEW_D_MACHINE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        this->LaunchEffect(EF_STATUS_RES_UP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else {
        effects = g_effectMgr;
        if (CEffect* const effect = effects->Find(this->render.accountId, EF_NEW_D_MACHINE)) {
          g_effectMgr->Retire(effect, 1);
        }
      }
      break;
    case EFST_A_MACHINE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_A_MACHINE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_A_MACHINE);
      }
      break;
    case EFST_COMPETENTIA:
      if (on == true) {
        effects = g_effectMgr;
        if (!effects->Find(this->render.accountId, EF_COMPETENTIA_LOOP_BOTTOM)) {
          g_effectMgr->Spawn(this->render.accountId, EF_COMPETENTIA_LOOP_BOTTOM, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        }
        if (!g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF) && !g_effectMgr->Find(this->render.accountId, EF_COMPETENTIA_LOOP)) {
          g_effectMgr->Spawn(this->render.accountId, EF_COMPETENTIA_LOOP, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        }
        this->LaunchEffect(EF_STATUS_PATK_SMATK_UP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else {
        if (CEffect* const effect = g_effectMgr->Find(this->render.accountId, EF_COMPETENTIA_LOOP_BOTTOM)) {
          g_effectMgr->Retire(effect, 1);
        }
        if (!g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
          if (CEffect* const effect = g_effectMgr->Find(this->render.accountId, EF_COMPETENTIA_LOOP)) {
            g_effectMgr->Retire(effect, 1);
          }
        }
      }
      break;
    case EFST_CLIMAX_CRYIMP:
      if (on == true) {
        effects = g_effectMgr;
        if (!effects->Find(this->render.accountId, EF_CRYSTAL_IMPACT_BUFF)) {
          g_effectMgr->Spawn(this->render.accountId, EF_CRYSTAL_IMPACT_BUFF, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
        }
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_CRYSTAL_IMPACT_BUFF);
      }
      break;
    case EFST_SOUNDBLEND:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_SOUND_BLEND, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effects = g_effectMgr;
        if (CEffect* const effect = effects->Find(this->render.accountId, EF_SOUND_BLEND)) {
          g_effectMgr->Retire(effect, 1);
        }
      }
      break;
    case EFST_WINDSIGN:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_WIND_SIGN_LOOP, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_WIND_SIGN_LOOP);
      }
      break;
    case EFST_E_SLASH_COUNT:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_ETERNAL_SLASH_COUNT, this->placement.position, 0, static_cast<int>(d), 0, 0);
        return;
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_ETERNAL_SLASH_COUNT);
      }
      break;
    case EFST_ELEMENTAL_VEIL:
      if (on == true) {
        this->LaunchEffect(EF_CLOAKING2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else if (this->HasId(EF_CLOAKING2) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CLOAKING2, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_BO_HELL_DUSTY:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_HELLTREE_DUSTY, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case EFST_CLOUD_POISON:
      if (on == true) {
        this->LaunchEffect(EF_CLOUD_POISON_BODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else if (this->HasId(EF_CLOUD_POISON_BODY) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CLOUD_POISON_BODY, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_SPORE_EXPLOSION_DEBUFF:
      if (on == true) {
        this->LaunchEffect(EF_SPORE_EXPLOSION_DEBUFF_BODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      } else if (this->HasId(EF_SPORE_EXPLOSION_DEBUFF_BODY) == true) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_SPORE_EXPLOSION_DEBUFF_BODY, 0, 0, 0, 0, 0);
      }
      break;
    case EFST_FIRM_FAITH:
    case EFST_MUSICAL_INTERLUDE:
      if (on == true) {
        this->LaunchEffect(EF_STATUS_RES_UP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    case EFST_POWERFUL_FAITH:
      if (on == true) {
        this->LaunchEffect(EF_STATUS_PATK_UP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_SPELL_ENCHANTING:
      if (on == true) {
        this->LaunchEffect(EF_STATUS_SMATK_UP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_PRE_ACIES:
      if (on == true) {
        this->LaunchEffect(EF_STATUS_CRATE_UP, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      return;
    case EFST_KILLING_AURA:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_NPC_KILLING_AURA, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        g_effectMgr->Retire(this->render.accountId, EF_NPC_KILLING_AURA);
        g_effectMgr->Spawn(this->render.accountId, EF_NPC_KILLING_AURA_END, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      }
      break;
    case EFST_CURSE_R_CUBE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_NPC_CURSE_OF_RED_CUBE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effects = g_effectMgr;
        if (CEffect* const effect = effects->Find(this->render.accountId, EF_NPC_CURSE_OF_RED_CUBE)) {
          static_cast<CCurseOfCubeEffect*>(effect)->Restart();
        }
      }
      break;
    case EFST_CURSE_B_CUBE:
      if (on == true) {
        g_effectMgr->Spawn(this->render.accountId, EF_NPC_CURSE_OF_BLUE_CUBE, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0);
      } else {
        effects = g_effectMgr;
        if (CEffect* const effect = effects->Find(this->render.accountId, EF_NPC_CURSE_OF_BLUE_CUBE)) {
          static_cast<CCurseOfCubeEffect*>(effect)->Restart();
        }
      }
      break;
    case EFST_BLOCK:
      if (on == true) {
        g_windowMgr.EnsureWindow(WID_DEBUFFREMOVEWND);
      } else {
        g_windowMgr.CloseWindow(WID_DEBUFFREMOVEWND);
      }
      break;
    default: {
      if (on == true) {
        CSkillActionMgr::GetInstance()->OnEfstBegin(static_cast<int>(b), static_cast<int>(d), static_cast<int>(e), static_cast<int>(g), this, f != 0);
      } else {
        CSkillActionMgr::GetInstance()->OnEfstEnd(static_cast<int>(b), static_cast<int>(d), static_cast<int>(e), static_cast<int>(g), this);
      }
      break;
    }
    }
    break;
  }
  case AM_CHANGE_COLOR: {
    this->render.colorLocked = 1;
    ActorTintColor& saved = this->render.savedTintChannels;
    if (saved.alpha == 0 && saved.red == 0 && saved.green == 0 && saved.blue == 0) {
      const SpriteColor& argb = this->render.colorChannels;
      saved.alpha = argb.alpha;
      saved.red = argb.red;
      saved.green = argb.green;
      saved.blue = argb.blue;
    }
    ActorTintColor& target = this->render.targetTintChannels;
    target.alpha = 0xFF;
    target.red = static_cast<unsigned char>(b);
    target.green = static_cast<unsigned char>(c);
    target.blue = static_cast<unsigned char>(d);
    const std::int64_t red = b;
    const std::int64_t green = c;
    const std::uint32_t blue = static_cast<std::uint32_t>(d);
    this->render.color = static_cast<std::uint32_t>(red << 16 | green << 8 | blue | 0xFF000000);
    break;
  }
  case AM_RETURN_COLOR:
    this->render.savedTintColor = 0;
    this->render.colorLocked = 0;
    break;
  case AM_DELETE_BUYING_SHOP_TITLE:
    if (this->actorWindows[4] == 0) {
      break;
    }
    g_windowMgr.Schedule(this->actorWindows[4]);
    this->actorWindows[4] = 0;
    break;
  case AM_MAKE_BUYING_SHOP_TITLE: {
    if (this->actorWindows[4] == 0) {
      UIMerchantShopTitle* const title = new UIMerchantShopTitle(1);
      this->actorWindows[4] = title;
      title->SetSize(140, 34);
      g_windowMgr.AddRenderedFront(this->actorWindows[4]);
    }
    this->actorWindows[4]->SendMsg(nullptr, UM_SETINFO, b, this->render.font, 0, 0);
    this->actorWindows[4]->SendMsg(nullptr, UM_SETNAID, this->render.accountId, 0, 0, 0);
    const int top = this->render.screenY - ScaleByScreenHeight(110);
    this->actorWindows[4]->Move(this->render.screenX - 70, top);
    if (g_serviceOptions.Get(TT_SHOW_MERCHANT_SHOP_ON_OFF)) {
      break;
    }
    this->actorWindows[4]->Show(WINDOW_HIDDEN);
    break;
  }
  case AM_FASTMOVE: {
    const int cellX = static_cast<int>(b);
    const int cellY = static_cast<int>(c);
    if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
      if (CRagEffect* effect = this->LaunchEffect(EF_MAKEBLUR, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
        effect->SendMsg(nullptr, AM_SETCOUNT, SETCOUNT_EFFECT_COLOR, EF_FASTMOVE, 100);
      }
      if (CEffect* fallenAngel = g_effectMgr->Find(this->render.accountId, EF_FALLEN_ANGEL)) {
        vector3d position{0.0f, 0.0f, 0.0f};
        CGameMode* const gameMode = g_modeMgr.GetGameMode();
        gameMode->CellCenter(cellX, cellY, position.x, position.z);
        position.y = this->placement.position.y;
        static_cast<CFallenAngelEffect*>(fallenAngel)->SetPosition(position);
      }
    }
    this->SendMsg(nullptr, AM_STOPMOVE, cellX, cellY, 15, 0, 0, 0);
    this->SetAction(this->render.animation, 6, MT_ONETIME);
    this->render.curMotion = 7;
    this->render.isMotionFreezed = true;
    break;
  }
  case AM_UPDATE_MONSTER_GAGE: {
    if ((static_cast<int>(b) == -1 && static_cast<int>(b >> 32) == -1) ||
        (static_cast<int>(c) == -1 && static_cast<int>(c >> 32) == -1)) {
      if (this->hpGaugeWindow == nullptr) {
        break;
      }
      g_windowMgr.Schedule(this->hpGaugeWindow);
      this->hpGaugeWindow = nullptr;
      break;
    }
    if (d == 1 && this->hpGaugeWindow != nullptr) {
      g_windowMgr.Schedule(this->hpGaugeWindow);
      this->hpGaugeWindow = nullptr;
    }
    if (this->hpGaugeWindow == nullptr) {
      UIMonsterGage* const gage = new UIMonsterGage();
      this->hpGaugeWindow = gage;
      gage->SetSize(60, 5);
      g_windowMgr.AddRenderedFront(this->hpGaugeWindow);
    }
    this->hpGaugeWindow->SetValues(static_cast<int>(b), static_cast<int>(c));
    const int screenOffset = ScaleByScreenHeight(12);
    const int top = static_cast<int>(screenOffset * this->render.distanceScale + this->render.screenY);
    UIMonsterGage* const gage = this->hpGaugeWindow;
    const int left = this->render.screenX - gage->geometry.width / 2;
    gage->Move(left, top);
    break;
  }
  case AM_MAKE_MISFORTUNE_EFFECT:
    if (this->firstFollowerEffect == nullptr) {
      CGameObject* follower = mode->SpawnMsgEffect(MAKETYPE_MISFORTUNE_EFFECT, &this->placement.position, this->render.accountId, true);
      this->msgEffectList.push_back(follower);
      follower->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
      this->firstFollowerEffect = follower;
    }
    break;
  case AM_DELETE_MISFORTUNE_EFFECT:
    if (this->firstFollowerEffect != nullptr) {
      this->firstFollowerEffect->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->firstFollowerEffect = nullptr;
    }
    break;
  case AM_MAKE_DEEPSILENCE_EFFECT:
    if (this->secondFollowerEffect == nullptr) {
      CGameObject* follower = mode->SpawnMsgEffect(MAKETYPE_SILENCE_EFFECT, &this->placement.position, this->render.accountId, true);
      this->msgEffectList.push_back(follower);
      follower->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
      this->secondFollowerEffect = follower;
    }
    break;
  case AM_DELETE_DEEPSILENCE_EFFECT:
    if (this->secondFollowerEffect != nullptr) {
      this->secondFollowerEffect->SendMsg(nullptr, AM_DISAPPEAR, 0, 0, 0, 0, 0, 0);
      this->secondFollowerEffect = nullptr;
    }
    break;
  default:
    this->CAbleToMakeEffect::SendMsg(sender, message, b, c, d, e, 0, 0);
    break;
  }
}

// OFFSET: 0x00CA8F40
// FUNCTION: fn_49357
// OFFSET: 0x00CA92D0
// FUNCTION: fn_21004
CMousePointer::~CMousePointer() {
}

// GLOBAL: gl_25173
int g_playerPoisoned;

// OFFSET: 0x004A60A0
// FUNCTION: fn_48934
// GLOBAL: gl_25144
CActorPickNode g_actorPickNode;

// GLOBAL: gl_25186
int g_pickModifierKey;

// GLOBAL: gl_25187
int g_pickInvert;

// OFFSET: 0x00CAB610
// FUNCTION: fn_21028
bool CGameActor::FindRoute(int startX, int startY, int fractionX, int fractionY, int destX, int destY, int speed) {
  float scaledSpeed = 0.0f;
  MovementRouteInterpolation& route = this->route;
  bool found;
  if (g_replayAnimationScaling != 0) {
    scaledSpeed = Replay::Instance().DelayScale() * static_cast<float>(speed);
    found = g_pathFinder.FindPath(this->routeStartTick, startX, startY, fractionX, fractionY, destX, destY, static_cast<int>(scaledSpeed), route, this->objectType);
  } else {
    found = g_pathFinder.FindPath(this->routeStartTick, startX, startY, fractionX, fractionY, destX, destY, speed, route, this->objectType);
  }

  if (found) {
    std::uint32_t endTick;
    route.EndTick(&endTick);
    const std::uint32_t now = g_session.GetServerTime();
    if (endTick <= now) {
      const int retrySpeed = g_replayAnimationScaling != 0 ? static_cast<int>(scaledSpeed) * 10 / 13 : speed * 10 / 13;
      this->routeStartTick = now;
      found = g_pathFinder.FindPath(now, startX, startY, fractionX, fractionY, destX, destY, retrySpeed, route, this->objectType);
    }
  }

  return found;
}

// OFFSET: 0x00CACF20
// FUNCTION: fn_21049
std::uint32_t ResolveSkillId(std::uint32_t id) {
  if (g_session.GetPlayerSkillMode() != 1 || (id != AT_PRIMAL_CLAW && id != AT_FERAL_CLAW)) {
    return id;
  }

  if (g_session.HasSkillEffect(EFST_ALPHA_CLAW_READY)) {
    const std::optional<CSkillInfo*> skill = g_session.m_skillBundle.FindIndexed(AT_ALPHA_CLAW);
    if (skill && (*skill)->IsValid()) {
      return AT_ALPHA_CLAW;
    }
  }

  if (g_session.HasSkillEffect(EFST_FERAL_CLAW_READY)) {
    const std::optional<CSkillInfo*> skill = g_session.m_skillBundle.FindIndexed(AT_FERAL_CLAW);
    if (skill && (*skill)->IsValid()) {
      return AT_FERAL_CLAW;
    }
  }

  return id;
}

// OFFSET: 0x00CAFDC0
// FUNCTION: fn_21089
bool CRenderObject::OnProcess() {
  return false;
}

// OFFSET: 0x00CB0AD0
// FUNCTION: fn_21096
void CRenderObject::PlayFrameSounds() {
  int lastMotion = this->render.lastSoundMotion;
  if (lastMotion != this->render.curMotion || this->render.lastSoundAnimation != this->render.animation) {
    if (this->render.lastSoundAnimation != this->render.animation) {
      this->render.lastSoundMotion = 0;
      lastMotion = 0;
    }
    CActRes* action = this->render.action;
    if (lastMotion < this->render.curMotion) {
      for (int motion = lastMotion + 1; motion <= this->render.curMotion; ++motion) {
        const int soundIndex = action->Frame(this->render.previousAnimation, motion).sound;
        if (-1 != soundIndex) {
          std::string sound = action->Sound(soundIndex);
          if (std::string::npos != sound.find(".wav", 0)) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            CWorld* world = mode->scene;
            const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
            CSoundMgr* soundMgr = g_soundMgr;
            soundMgr->PlayWave(
              sound.c_str(), this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
            );
          }
        }
      }
    } else if (this->render.curMotion < lastMotion) {
      const int count = action->FrameCount(this->render.previousAnimation);
      lastMotion = this->render.lastSoundMotion;
      if (lastMotion >= count) {
        lastMotion = count - 1;
        this->render.lastSoundMotion = lastMotion;
      }
      for (int motion = lastMotion + 1; motion < count; ++motion) {
        const int soundIndex = action->Frame(this->render.previousAnimation, motion).sound;
        if (-1 != soundIndex) {
          std::string sound = action->Sound(soundIndex);
          if (std::string::npos != sound.find(".wav", 0)) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            CWorld* world = mode->scene;
            const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
            CSoundMgr* soundMgr = g_soundMgr;
            soundMgr->PlayWave(
              sound.c_str(), this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
            );
          }
        }
      }
      for (int motion = 0; motion <= this->render.curMotion; ++motion) {
        const int soundIndex = action->Frame(this->render.previousAnimation, motion).sound;
        if (-1 != soundIndex) {
          std::string sound = action->Sound(soundIndex);
          if (std::string::npos != sound.find(".wav")) {
            CGameMode* mode = g_modeMgr.GetGameMode();
            CWorld* world = mode->scene;
            const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
            CSoundMgr* soundMgr = g_soundMgr;
            soundMgr->PlayWave(
              sound.c_str(), this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
            );
          }
        }
      }
    }
  }
  this->render.lastSoundMotion = this->render.curMotion;
  this->render.lastSoundAnimation = this->render.animation;
}

// OFFSET: 0x00CBF920
// FUNCTION: fn_21115
void CRenderObject::SendMsg(CGameObject*, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t, std::int64_t) {
}

// OFFSET: 0x00CBF930
// FUNCTION: fn_21116
void CRenderObject::SetActionName(const char* name) {
  if (this->render.action) {
    this->render.action->Unlock();
  }

  this->render.action = static_cast<CActRes*>(ResourceMgr::Instance().Load(name));

  if (this->render.action) {
    this->render.action->Lock();
  }
}

// OFFSET: 0x00CC2D40
// FUNCTION: fn_21144
void CRenderObject::SetRenderInfo(const float*, float, float) {
}

// OFFSET: 0x00CC2DA0
// FUNCTION: fn_21146
void CGameActor::SetSexBit(int value) {
  this->sex = value & 1;
}

// OFFSET: 0x00CC2E00
// FUNCTION: fn_21151
void CRenderObject::SetSpriteName(const char* name) {
  if (this->render.sprite) {
    this->render.sprite->Unlock();
  }

  this->render.sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(name));

  if (this->render.sprite) {
    this->render.sprite->Lock();
  }
}

// OFFSET: 0x00CC3DC0
// FUNCTION: fn_21154
void CRenderObject::SetTlvert(float x, float y) {
  this->render.screenX = static_cast<int>(x);
  this->render.screenY = static_cast<int>(y);
}

// OFFSET: 0x00CACEA0
// FUNCTION: fn_46350
float CRenderObject::GetScaledActionSpeed(unsigned animation, float scale) const {
  if (this->render.action == nullptr) {
    return 1.0f;
  }
  if (scale <= 0.0f) {
    return 1.0f;
  }
  const float speed = this->render.action->Speed(animation);
  return (std::max)(speed, 1.0f) * scale;
}

// OFFSET: 0x00CACE40
// FUNCTION: fn_46349
float CRenderObject::GetMotionActionSpeed(unsigned animation) const {
  return this->GetScaledActionSpeed(animation, this->render.motionSpeedScale);
}

// OFFSET: 0x00CBFAE0
// FUNCTION: fn_21118
void CRenderObject::SetAction(int animation, int, int repeat) {
  this->SetAnimationSpeed(this->render.action->Speed(animation));
  if (this->render.speed < 1.0f) {
    this->SetAnimationSpeed(1.0f);
  }
  this->SetAnimationSpeed(this->render.speed * this->render.motionSpeedScale);

  this->render.animation = animation;
  this->render.previousAnimation = animation;
  this->render.curMotion = 0;
  this->render.motionType = repeat;
  this->render.isMotionFinished = 0;
  this->render.motionFinishThreshold = 1.0f;
  this->render.motionSpeedScale = 1.0f;
  this->render.frameSequenceActive = 0;
  this->render.animationSequenceActive = 0;
  this->render.timedSequenceActive = 0;
}

// OFFSET: 0x00CBFC00
// FUNCTION: fn_21119
void CRenderObject::SetColor(int alpha, int red, int green, int blue) {
  SpriteColor& channels = this->render.colorChannels;
  if (alpha != -1) {
    channels.alpha = static_cast<unsigned char>(alpha);
  }
  if (red != -1) {
    channels.red = static_cast<unsigned char>(red);
  }
  if (green != -1) {
    channels.green = static_cast<unsigned char>(green);
  }
  if (blue != -1) {
    channels.blue = static_cast<unsigned char>(blue);
  }
}

// OFFSET: 0x00CAF050
// FUNCTION: fn_21078
void CRenderObject::ModifyArgb(int alpha, int red, int green, int blue) {
  if (this->render.colorLocked == 0) {
    int newAlpha = this->render.colorChannels.alpha + alpha;
    int newRed = this->render.colorChannels.red + red;
    int newGreen = this->render.colorChannels.green + green;
    int newBlue = this->render.colorChannels.blue + blue;
    this->render.colorChannels.alpha = static_cast<unsigned char>(std::min(std::max(newAlpha, 0), 255));
    this->render.colorChannels.red = static_cast<unsigned char>(std::min(std::max(newRed, 0), 255));
    this->render.colorChannels.green = static_cast<unsigned char>(std::min(std::max(newGreen, 0), 255));
    this->render.colorChannels.blue = static_cast<unsigned char>(std::min(std::max(newBlue, 0), 255));
  }
}

// OFFSET: 0x00CC1C20
// FUNCTION: fn_21125
void CGameActor::SetClanInfo(unsigned char member, int clan) {
  this->isClanMember = member;
  this->clanId = clan;
}

// OFFSET: 0x00CC1D20
// FUNCTION: fn_21127
void CGameActor::RaiseTransformPriority(int value) {
  if (value <= 0 || this->transformPriority < value) {
    this->transformPriority = value;
  }
}

// OFFSET: 0x00CC1E70
// FUNCTION: fn_21130
void CRenderObject::SetSequenceDeadline(std::uint32_t duration) {
  this->render.sequenceDeadline = timeGetTime() + duration;
}

// OFFSET: 0x00CC1E90
// FUNCTION: fn_21131
void CRenderObject::SetSequenceInterval(unsigned char interval) {
  this->render.sequenceInterval = interval;
}

// OFFSET: 0x00CC1EA0
// FUNCTION: fn_21132
void CRenderObject::SetAnimationSequence(
  int animation0, int frame0, int animation1, int frame1, int animation2, int frame2, int animation3, int frame3, int animation4, int frame4,
  int timed, std::uint32_t duration, int loop
) {
  this->render.sequenceAnimations[0] = animation0;
  this->render.sequenceFrames[0] = frame0;
  this->render.sequenceAnimations[1] = animation1;
  this->render.sequenceFrames[1] = frame1;
  this->render.sequenceAnimations[2] = animation2;
  this->render.sequenceFrames[2] = frame2;
  this->render.sequenceAnimations[3] = animation3;
  this->render.sequenceFrames[3] = frame3;
  this->render.sequenceAnimations[4] = animation4;
  this->render.sequenceFrames[4] = frame4;
  this->render.sequenceAnimation = animation0;
  this->render.sequenceFrame = frame0;
  this->render.sequenceIndex = 0;
  this->render.sequenceLast = 4;
  this->render.sequenceLoop = loop;
  this->render.sequenceTimed = timed;
  this->render.sequenceFinished = 0;
  this->render.animationSequenceActive = 1;
  this->render.frameSequenceActive = 0;
  this->render.timedSequenceActive = 0;
  this->render.sequenceDeadline = timed != 0 ? timeGetTime() + duration : 0;
  this->render.sequenceTick = 1;
}

// OFFSET: 0x00CC1FA0
// FUNCTION: fn_21133
void CRenderObject::SetFrameSequence(
  int animation, int firstFrame, int lastFrame, int finishAnimation, int finishFrame, int timed, std::uint32_t duration, int loop
) {
  this->render.sequenceAnimation = animation;
  this->render.sequenceFrame = firstFrame;
  this->render.sequenceIndex = firstFrame;
  this->render.sequenceLast = lastFrame;
  this->render.sequenceFinishAnimation = finishAnimation;
  this->render.sequenceFinishFrame = finishFrame;
  this->render.sequenceLoop = loop;
  this->render.sequenceTimed = timed;
  this->render.sequenceFinished = 0;
  this->render.frameSequenceActive = 1;
  this->render.timedSequenceActive = 0;
  this->render.animationSequenceActive = 0;
  this->render.sequenceDeadline = timed != 0 ? timeGetTime() + duration : 0;
  this->render.sequenceTick = 1;
}

// OFFSET: 0x00CC2050
// FUNCTION: fn_21134
void CGameActor::SetGroupMemberVisible(int value) {
  this->isGroupMemberVisible = value;
}

// OFFSET: 0x00CC26F0
// FUNCTION: fn_50918
void CGameActor::GetGroundLighting(float& red, float& green, float& blue) {
  if (g_serviceOptions.Get(TT_LIGHTMAP_ON_OFF)) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    C3dGround15* ground = mode->scene->ground;
    if (ground->IsNewVer()) {
      int column;
      int row;
      mode->WorldCell(this->placement.position.x, this->placement.position.z, column, row);
      ground->Lighting(column, row, red, green, blue);
    }
  }
}

// OFFSET: 0x00CC2780
// FUNCTION: fn_21140
void CRenderObject::SetAnimationSpeed(float speed) {
  if (g_replayAnimationScaling != 0) {
    const float scaled = speed * Replay::Instance().AnimationScale();
    if (scaled > 0.0f) {
      this->render.speed = scaled;
    }
  } else if (speed > 0.0f) {
    this->render.speed = speed;
  }
}

// OFFSET: 0x00CC2810
// FUNCTION: fn_21142
void CGameActor::SetPkModeOrPetPerformance(int value) {
  this->pkModeOrPetPerformance = value;
}

// OFFSET: 0x00CBF970
// FUNCTION: fn_21117
void CGameActor::SetAction(int animation, int motion, int repeat) {
  if (this->objectType == NPC_PET_TYPE) {
    if (!this->render.action || static_cast<int>(this->render.action->animations.size()) <= animation) {
      return;
    }
  }

  CRenderObject::SetAction(animation, motion, repeat);
  this->isNeverAnimation = 0;
  this->attackMotion = -1.0f;
}

// OFFSET: 0x00CC15F0
// FUNCTION: fn_21121
int CRenderObject::HoverHeight() {
  short height;
  char warm;

  this->render.hoverAngle += 2;
  if (this->render.hoverAngle >= 360) {
    this->render.hoverAngle -= 360;
  }

  warm = 0;
  if ((this->render.flags & 0x40000) == 0x40000) {
    warm = 1;
  }

  if (this->render.state == ST_STAND || this->render.state == ST_MOVE || warm == 1) {
    if (this->render.hoverHeight < 20) {
      if (this->render.hoverAngle % 30 == 0) {
        ++this->render.hoverHeight;
      }
    } else if (this->render.hoverHeight > 20) {
      if (this->render.hoverAngle % 30 == 0) {
        --this->render.hoverHeight;
      }
    }
  } else if (this->render.state == ST_SIT) {
    if (this->render.hoverHeight < 100) {
      if (this->render.hoverAngle % 30 == 0) {
        ++this->render.hoverHeight;
      }
    } else if (this->render.hoverHeight > 100) {
      if (this->render.hoverAngle % 30 == 0) {
        --this->render.hoverHeight;
      }
    }
  } else if (this->render.hoverHeight > 0) {
    --this->render.hoverHeight;
  }

  height = this->render.hoverHeight;
  height += g_sinTable[this->render.hoverAngle] * g_effectIconRadius;
  const unsigned short scaled = static_cast<short>(height * (400.0f / g_modeMgr.GetGameMode()->camera->camera.desiredDistance));
  return static_cast<short>(scaled) < 0 ? 0 : scaled;
}

// OFFSET: 0x00CC1740
// FUNCTION: fn_21122
void CRenderObject::DrawStatusOverlays(SpriteQuad quad, const std::uint32_t* palette) {
  if ((this->render.flags & 0x100) != 0) {
    bool draw = true;
    if (this->render.effectPhase <= 5) {
      quad.color = (static_cast<short>(this->render.effectPhase * 50) << 24) + 0xFFFFFF;
    } else if (this->render.effectPhase <= 8) {
      quad.color = 0xFFFFFFFF;
    } else if (this->render.effectPhase <= 11) {
      quad.color = (static_cast<short>(895 - this->render.effectPhase * 80) << 24) + 0xFFFFFF;
    } else {
      draw = false;
    }

    if (draw) {
      this->DrawQuad(quad, palette, 5, 0.0f, 0.0f, 0);
    }
  }

  if ((this->render.flags & 0x4000) != 0) {
    this->DrawTintedQuad(quad, 5, 5, 255, palette);
  }

  if ((this->render.flags & 0x40000) != 0) {
    this->DrawTintedQuad(quad, 255, 5, 5, palette);
  }
}

// OFFSET: 0x00CAB150
// FUNCTION: fn_51329
void CGameActor::CloseActorTitleWindow() {
  if (this->actorTitleWindow) {
    g_windowMgr.Schedule(this->actorTitleWindow);
    this->actorTitleWindow = nullptr;
  }
}

// OFFSET: 0x00CAF030
// FUNCTION: fn_51330
void CGameActor::OpenWordDisplay() {
  g_modeMgr.GetGameMode()->OpenWordDisplay(this);
}

// OFFSET: 0x00CAFDD0
// FUNCTION: fn_51331
void CRenderObject::ConvertPaletteToGray(CPaletteRes* palette) {
  constexpr int paletteEntryCount = sizeof(palette->palette) / sizeof(palette->palette[0]);
  std::uint8_t gray[paletteEntryCount * 4];
  for (int index = 0; index < paletteEntryCount; ++index) {
    const int source = palette->palette[index];
    const int color = ((source & 0x1F) << 3) + ((source & 0x3E0) << 6) + ((source & 0x7C00) << 9) - 0x01000000;
    gray[index * 4 + 3] = static_cast<std::uint8_t>(color >> 24);
    const std::uint8_t value = static_cast<std::uint8_t>(((color >> 16) % 256 + (color >> 8) % 256 + color % 256) / 3);
    gray[index * 4] = value;
    gray[index * 4 + 1] = value;
    gray[index * 4 + 2] = value;
  }

  ConvertSpritePalette(palette->palette, gray, paletteEntryCount);
}

// OFFSET: 0x00CAFEC0
// FUNCTION: fn_51332
void CRenderObject::UpdateDirectionalAnimation() {
  this->render.previousAnimation = this->render.animation + this->Get8Dir(this->render.angle);
}

// OFFSET: 0x00CC1580
// FUNCTION: fn_51333
void CRenderObject::ApplySpinAngle(float& angle) const {
  if ((this->render.flags & 0x40) != 0) {
    const short phase = this->render.effectPhase;
    if (phase <= 36) {
      angle = 180.0f - g_sinTable[90 + phase * 5] * 180.0f;
      if (angle >= 360.0f) {
        angle -= 360.0f;
      }
    } else {
      angle = 0.0f;
    }
  }
}

// OFFSET: 0x00CC1AE0
// FUNCTION: fn_51334
void CRenderObject::ApplyStretch(float& top, float& bottom, float&, float&) const {
  if ((this->render.flags & 0x80) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 0.0f;
    if (phase <= 18) {
      factor = g_sinTable[phase * 5] * 0.3f;
    } else if (phase <= 20) {
      factor = 0.3f;
    } else if (phase <= 23) {
      factor = static_cast<float>(23 - phase) * 0.1f;
    }
    factor *= bottom - top;
    top -= factor;
    bottom -= factor;
  }

  if ((this->render.flags & 0x20) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 1.0f;
    if (phase <= 3) {
      factor = (100.0f - static_cast<float>(phase) * 20.0f) * 0.01f;
    } else if (phase <= 33) {
      int remainder = std::rand() % 6;
      if (remainder < 0) {
        remainder = 0;
      }
      factor = 0.4f - static_cast<float>(remainder) * 0.01f;
    }
    top += (bottom - top) * (1.0f - factor);
  }
}

// OFFSET: 0x00CC1810
// FUNCTION: fn_21123
void CRenderObject::ScaleByPulse(float& scale) const {
  if ((this->render.flags & 0x10) != 0) {
    const unsigned phase = this->render.shrinkPhase * 4u + 90u;
    const unsigned index = phase >= 90u ? phase : 90u;
    if (index < 270) {
      scale = ((g_sinTable[index] + 1.0f) * 0.25f + 0.5f) * scale;
    } else {
      scale = scale * 0.5f;
    }
  }

  if ((this->render.flags & 0x400) != 0) {
    const unsigned phase = this->render.growPhase * 4u + 90u;
    const unsigned index = phase >= 90u ? phase : 90u;
    if (index < 270) {
      scale = (1.5f - (g_sinTable[index] + 1.0f) * 0.25f) * scale;
    } else {
      scale = scale * 1.5f;
    }
  }
}

enum SequenceSpriteOverrideType : int {
  SEQUENCE_SPRITE_OVERRIDE_HEADGEAR_CYCLE = 15,
};

// OFFSET: 0x00CC1490
// FUNCTION: fn_51130
CActRes* CRenderObject::GetSequenceActionOverride(int type, int layer) {
  if (layer == SPRITE_LAYER_BODY) {
    if (this->render.sequenceMode == ACTOR_SEQUENCE_CYCLE_BODY_SPRITES) {
      if (++this->render.sequenceReset > 20) {
        ++this->render.sequenceSpriteIndex;
        this->render.sequenceReset = 0;
        if (this->render.sequenceSpriteIndex > 2) {
          this->render.sequenceSpriteIndex = 0;
        }
      }
      if (this->render.sequenceSpriteIndex == 1) {
        return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.act"));
      }
      if (this->render.sequenceSpriteIndex == 2) {
        return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\로그_남.act"));
      }
    } else if (this->render.sequenceMode == ACTOR_SEQUENCE_REVERSE) {
      return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.act"));
    }
  }
  if (type == SEQUENCE_SPRITE_OVERRIDE_HEADGEAR_CYCLE && layer == SPRITE_LAYER_HEAD_TOP) {
    ++this->render.runStartTick;
    if (this->render.runStartTick >= 40) {
      this->render.runStartTick = 0;
    }
    if (this->render.runStartTick < 20) {
      return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_천사의머리띠.act"));
    }
    return static_cast<CActRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_악마의머리띠.act"));
  }
  return nullptr;
}

// OFFSET: 0x00CC1A00
// FUNCTION: fn_46352
CSprRes* CRenderObject::GetSequenceSpriteOverride(int type, int layer) {
  if (layer == SPRITE_LAYER_BODY) {
    if (this->render.sequenceMode == ACTOR_SEQUENCE_CYCLE_BODY_SPRITES) {
      if (++this->render.sequenceReset > 20) {
        ++this->render.sequenceSpriteIndex;
        this->render.sequenceReset = 0;
        if (this->render.sequenceSpriteIndex > 2) {
          this->render.sequenceSpriteIndex = 0;
        }
      }
      if (this->render.sequenceSpriteIndex == 1) {
        return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.spr"));
      }
      if (this->render.sequenceSpriteIndex == 2) {
        return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\로그_남.spr"));
      }
    } else if (this->render.sequenceMode == ACTOR_SEQUENCE_REVERSE) {
      return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\인간족\\몸통\\남\\몽크_남.spr"));
    }
  }
  if (type == SEQUENCE_SPRITE_OVERRIDE_HEADGEAR_CYCLE && layer == SPRITE_LAYER_HEAD_TOP) {
    if (this->render.runStartTick < 20) {
      return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_천사의머리띠.spr"));
    }
    if (this->render.runStartTick < 40) {
      return static_cast<CSprRes*>(ResourceMgr::Instance().Load("sprite\\악세사리\\남\\남_악마의머리띠.spr"));
    }
  }
  return nullptr;
}

// OFFSET: 0x00CC18F0
// FUNCTION: fn_21124
void CRenderObject::ApplySwing(int mode, int& x, int& y, int& outX, int& outY) const {
  if ((this->render.flags & 0x40) == 0) {
    return;
  }

  const int swing = static_cast<int>(180.0f - g_sinTable[this->render.effectPhase * 5 + 90] * 180.0f);
  const int angle = swing >= 360 ? swing - 360 : swing;
  if (mode == 1) {
    x = static_cast<int>(g_sinTable[angle] * 40.0f + x);
    y = static_cast<int>(y - (g_cosTable[angle] * 40.0f - 40.0f));
    outX = x;
    outY = y;
  } else if (mode >= 2) {
    x = static_cast<int>(g_sinTable[angle] * 10.0f + x);
    y = static_cast<int>(y - (g_cosTable[angle] * 10.0f - 10.0f));
  }
}

// OFFSET: 0x00CC1C40
// FUNCTION: fn_21126
void CRenderObject::DrawTintedQuad(SpriteQuad& quad, short red, short green, short blue, const std::uint32_t* palette) {
  const unsigned char phase = this->render.tintPhase;
  if (phase <= 10) {
    quad.color = (((((phase * 15) << 8) + red) << 8) + green << 8) + blue;
  } else if (phase <= 20) {
    quad.color = ((((0xA0 << 8) + red) << 8) + green << 8) + blue;
  } else if (phase <= 50) {
    const short alpha = static_cast<short>((51 - phase) * 5);
    quad.color = ((((alpha << 8) + red) << 8) + green << 8) + blue;
  }

  if (this->render.tintPhase <= 50) {
    this->DrawQuad(quad, palette, 5, 0.0f, 0.0f, 0);
    this->DrawQuad(quad, palette, 5, 0.0f, 0.0f, 0);
  }
}

// OFFSET: 0x00CC2240
// FUNCTION: fn_21138
void CRenderObject::SetInstantValue(int key, std::int64_t value) {
  this->instant.Values()[static_cast<int>(key)] = value;
}

// OFFSET: 0x00CC2060
// FUNCTION: fn_21135
void CGameActor::SetGuildInfo(int guildId, int version) {
  if (guildId <= 0) {
    return;
  }

  this->guildId = guildId;
  if (this->GetEffectiveJob(-1) != JT_GUILD_SKILL_FLAG) {
    if (this->GetEffectiveJob(-1) != JT_GUILD_FLAG && version <= 0) {
      return;
    }
    if (!g_session.IsNpcJob(this->GetEffectiveJob(-1)) && !g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) &&
        !g_session.IsGuardianJob(this->GetEffectiveJob(-1)) && this->GetEffectiveJob(-1) != JT_GUILD_FLAG &&
        this->GetEffectiveJob(-1) != JT_EMPELIUM) {
      return;
    }
  }

  g_guildMgr->SetEmblemVersion(guildId, version);
}

// OFFSET: 0x00CC21F0
// FUNCTION: fn_21136
void CGameActor::SetImfFileName() {
}

// OFFSET: 0x00CC27C0
// FUNCTION: fn_21141
void CGameActor::SetMsg2AI(const AiMessage* value, int index) {
  if (index == 0) {
    this->homunMsg = *value;
  } else if (index == 1) {
    this->merMsg = *value;
  }
}

// OFFSET: 0x00CC2820
// FUNCTION: fn_21143
void CGameActor::SetRenderInfo(const float* bounds, float x, float y) {
  if (this->render.trackBounds != 0) {
    // GLOBAL: gl_25185
    static int s_minPickSize = static_cast<int>(g_renderer->UiScaleX() * 40.0f);

    float depth = 0.0f;
    if ((g_pickModifierKey == 0 && g_pickInvert != 0) || (g_pickModifierKey != 0 && g_pickInvert == 0)) {
      if (g_session.GetSiegeMode() != 0) {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = g_session.IsLocalPlayerAid(this->GetGdid()) != 0 ? 400.0f : 100.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 100.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 200.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      } else {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = 400.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 100.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 200.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      }
    } else {
      if (g_session.GetSiegeMode() != 0) {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = g_session.IsLocalPlayerAid(this->GetGdid()) != 0 ? 100.0f : 400.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 200.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 400.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      } else {
        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          depth = 100.0f;
        } else if (g_session.IsNpcJob(this->GetEffectiveJob(-1)) == true) {
          depth = 200.0f;
        } else if (g_session.IsMonsterClass(this->GetEffectiveJob(-1))) {
          depth = this->objectType == NPC_PET_TYPE ? 50.0f : 400.0f;
        } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1)) != 0) {
          depth = 200.0f;
        }
      }
    }

    switch (this->objectType) {
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      depth = 50.0f;
      break;
    }

    if (this->modelReady != true) {
      if (bounds[0] == static_cast<float>(g_renderer->viewport.width) && bounds[1] == static_cast<float>(g_renderer->viewport.height) &&
          bounds[2] == 0.0f && bounds[3] == 0.0f) {
        return;
      }

      ActorPickInfo* info = new ActorPickInfo;
      info->corners[0].x = bounds[0] < bounds[2] ? bounds[0] : bounds[2];
      info->corners[0].y = bounds[1];
      info->corners[0].z = depth + bounds[4];
      info->corners[1].x = bounds[0] > bounds[2] ? bounds[0] : bounds[2];
      info->corners[1].y = bounds[3];
      info->corners[1].z = depth + bounds[4];
      info->accountId = this->render.accountId;
      info->job = this->GetEffectiveJob(-1);
      info->pkMode = this->pkModeOrPetPerformance;
      if (this->objectType == NPC_PET_TYPE) {
        info->kind = ACTOR_PICK_PET;
      } else if (g_session.IsCompanionJob(this->GetEffectiveJob(-1))) {
        info->kind = ACTOR_PICK_COMPANION;
      } else {
        info->kind = ACTOR_PICK_CHARACTER;
      }
      switch (this->objectType) {
      case NPC_MERSOL_TYPE:
      case NPC_ELEMENTAL_TYPE:
      case NPC_ABR_TYPE:
      case NPC_BIONIC_TYPE:
        info->kind = ACTOR_PICK_COMPANION;
        break;
      }

      const int width = static_cast<int>(info->corners[1].x - info->corners[0].x);
      if (width < s_minPickSize) {
        const float grow = static_cast<float>((s_minPickSize - width) / 2);
        info->corners[1].x += grow;
        info->corners[0].x -= grow;
      }
      const int height = static_cast<int>(info->corners[1].y - info->corners[0].y);
      if (height < s_minPickSize) {
        const float grow = static_cast<float>((s_minPickSize - height) / 2);
        info->corners[1].y += grow;
        info->corners[0].y -= grow;
      }
      g_actorPickNode.AddPickInfo(info);
    }
  }
  this->SetTlvert(x, y);
}

// OFFSET: 0x00CC2D50
// FUNCTION: fn_21145
void CGameActor::SetResMsg2AI(const AiMessage* value, int index) {
  if (index == 0) {
    this->homunResMsg = *value;
  } else if (index == 1) {
    this->merResMsg = *value;
  }
}

// OFFSET: 0x00CC2DC0
// FUNCTION: fn_21147
void CGameActor::SetSprAccessory(int) {
}

// OFFSET: 0x00CC2DD0
// FUNCTION: fn_21148
void CGameActor::SetSprAct(int, int, int) {
}

// OFFSET: 0x00CC2DE0
// FUNCTION: fn_21149
void CGameActor::SetSprHead(int) {
}

// OFFSET: 0x00CC2DF0
// FUNCTION: fn_21150
void CGameActor::SetSprJob(int) {
}

// OFFSET: 0x00CC2E40
// FUNCTION: fn_21152
void CGameActor::SetSprWeapon(std::int64_t) {
}

// OFFSET: 0x00CC2E50
// FUNCTION: fn_21153
void CGameActor::SetState(int state, bool resetPosition) {
  g_session.m_homunActionState = ST_STAND;
  g_session.m_mercenaryActionState = ST_STAND;

  if (this->render.state == ST_DEAD || this->isTrickDead != 0 || state == -1) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (this->render.state == ST_DAMAGE && resetPosition == true) {
    this->placement.position.x = this->damageDest.x;
    this->placement.position.z = this->damageDest.z;
    this->placement.position.y = mode->scene->terrain->Height(this->damageDest.x, this->damageDest.z);
  }

  const std::uint32_t aid = this->render.accountId;
  bool isPlayer;
  if (g_session.m_aid != aid && this->GetGdid() >= 1 && g_session.IsPlayerJobId(this->GetEffectiveJob(-1))) {
    isPlayer = true;
  } else {
    isPlayer = false;
  }

  if (state != this->render.state && this->render.state == ST_MOVE && isPlayer) {
    CellFloatPos pos;
    pos.x = this->placement.position.x;
    pos.z = this->placement.position.z;
    mode->scene->AddPcPos(aid, pos);
  }

  int action;
  if (this->GetMonsterTransformJob() > 0) {
    action = this->ActionBase(state);
  } else {
    action = this->WeaponActionBase(state);
  }

  switch (state) {
  case ST_AUTOCOUNTER:
    if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1))) {
      if (g_session.IsJobWeaponAllowed(this->GetEffectiveJob(-1), this->sex, this->GetWeapon())) {
        this->SetAction(action, 4, MT_ONETIME);
      } else {
        this->SetAction(action, 4, MT_ONETIME);
      }
      this->render.isMotionFreezed = true;
    } else {
      this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
      this->render.isMotionFreezed = true;
    }
    break;
  case ST_DAMAGE: {
    if (this->render.frameSequenceActive != 0 || this->render.animationSequenceActive != 0 || this->render.timedSequenceActive != 0) {
      return;
    }

    CRenderObject* target;
    if (this->hitTargetAid == g_session.m_aid) {
      target = mode->scene->player;
    } else {
      target = mode->scene->GetGameActorByAID(this->hitTargetAid);
    }
    if (target) {
      target->SendMsg(nullptr, AM_DELETE_MAGIC_TARGET, 0, 0, 0, 0, 0, 0);
    }
    this->SetAction(action, 5, MT_ONETIME);
    switch (this->GetEffectiveJob(-1)) {
    case JT_ICEWALL:
    case JT_WALLOFTHORN:
      break;
    default:
      this->RegisterPos();
      break;
    }
    break;
  }
  case ST_SKILL:
    if (this->render.state == ST_SIT) {
      return;
    }
  case ST_ATTACK:
  case ST_ATTACK2:
    if (this->shapeShift == SHAPESHIFT_WEREWOLF) {
      this->SetAction(action, 3, MT_STATIC);
    } else if (this->shapeShift == SHAPESHIFT_WERERAPTOR) {
      this->SetAction(action, 3, MT_ONETIME);
    } else {
      this->SetAction(action, 3, MT_ONETIME);
    }
    if (this->render.state != ST_ATTACK2 && this->render.state != ST_ATTACK) {
      CRenderObject* target;
      bool faceTarget = false;
      if (this->hitTargetAid == g_session.m_aid) {
        target = mode->scene->player;
        if (this->render.accountId != this->hitTargetAid) {
          faceTarget = true;
        }
      } else {
        target = mode->scene->GetGameActorByAID(this->hitTargetAid);
        if (target) {
          faceTarget = true;
        }
      }
      if (faceTarget) {
        this->Face(target->placement.position.x, target->placement.position.z);
      }
    }
    if (this->GetEffectiveJob(-1) == JT_ARCHER_GUARDIAN) {
      this->LaunchAttackProjectile(this->hitTargetAid, 28.0f);
    }
    this->attackMotion = static_cast<float>(this->GetAttackMotion());
    this->RegisterPos();
    break;
  case ST_DEAD:
    this->render.frameSequenceActive = 0;
    this->render.animationSequenceActive = 0;
    this->render.timedSequenceActive = 0;
    this->render.isMotionFreezed = false;
    if (this->bodyState == BODYSTATE_FREEZING) {
      this->SendMsg(nullptr, AM_DELETE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
      this->SendMsg(nullptr, AM_MAKE_ICEBREAKE_FFECT, 0, 0, 0, 0, 0, 0);
    }
    this->render.isLieOnGround = true;
    this->render.isMotionFinished = false;
    this->render.isMotionFreezed = false;
    this->SetAction(action, 4, MT_ONETIME);
    break;
  case ST_STAND:
    this->SetAction(action, 4, MT_LOOP);
    if (!IsObfuscatedMessage(this->render.accountId)) {
      this->render.isMotionFinished = true;
    }
    this->RegisterPos();
    break;
  case ST_MOVE:
    if (this->isAsuraAttack == 0) {
      this->SetAction(action, 6, MT_LOOP);
    }
    this->UnRegisterPos();
    break;
  case ST_PICKUP:
    this->isCounter = 0;
    this->render.isMotionFreezed = false;
  case ST_ATTACKWAIT:
    this->SetAction(action, 6, MT_ONETIME);
    break;
  case ST_THROW:
    this->SetAction(action, 3, MT_ONETIME);
    this->RegisterPos();
    break;
  case ST_DANCE:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 3, 0, 0, 1, 99999999, 1);
    break;
  case ST_SING:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 3, action, 1, 1, 99999999, 1);
    break;
  case ST_READYSHOT:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 3000, 0);
    break;
  case ST_THROW2:
    this->render.sequenceInterval = 10;
    this->SetAnimationSequence(action, 0, action, 1, action, 2, action, 3, action, 4, 1, 1000, 0);
    break;
  case ST_READYJUMP:
    if (g_session.IsDoramJob(this->GetEffectiveJob(-1)) == true) {
      this->render.sequenceInterval = 10;
      this->SetAnimationSequence(action, 0, action, 0, action, 0, action, 1, action, 1, 1, 3000, 0);
    } else {
      this->render.sequenceInterval = 10;
      this->SetAnimationSequence(action, 0, action, 0, action, 0, action, 1, action, 1, 1, 3000, 0);
      while (this->HasId(EF_LANDBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LANDBODY, 0, 0, 0, 0, 0);
      }
      while (this->HasId(EF_JUMPBODY)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_JUMPBODY, 0, 0, 0, 0, 0);
      }
      this->LaunchEffect(EF_JUMPBODY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      this->LaunchEffect(EF_PEONG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }
    break;
  case ST_LANDJUMP:
    this->render.sequenceInterval = 10;
    this->SetAnimationSequence(action, 1, action, 1, action, 1, action, 1, 8, 5, 1, 3000, 0);
    break;
  case ST_R_STORM:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_A_STORM:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 1, action, 1, 1, 2000, 0);
    break;
  case ST_R_DOWN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 2, 2, action, 2, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_SG_DOWN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 2, 2, action, 2, 1, 1000, 0);
    break;
  case ST_A_DOWN:
    this->render.sequenceInterval = 5;
    this->SetAnimationSequence(SPRITE_ACTION_ATTACK, 3, SPRITE_ACTION_ATTACK, 5, SPRITE_ACTION_ATTACK, 7, SPRITE_ACTION_ATTACK, 8, SPRITE_ACTION_ATTACK, 2, 1, 500, 0);
    break;
  case ST_R_TURN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 3, 3, action, 3, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_SG_TURN:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 3, 3, action, 3, 1, 1000, 0);
    break;
  case ST_A_TURN:
    this->render.sequenceInterval = 5;
    this->SetAnimationSequence(action, 4, action, 5, action, 6, action, 7, action, 2, 1, 500, 0);
    break;
  case ST_R_COUNTER:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 4, 4, action, 4, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_A_COUNTER: {
    this->render.sequenceInterval = 4;
    int frame0;
    int frame1;
    int frame2;
    int frame3;
    int frame4;
    if (this->GetEffectiveJob(-1) != JT_LINKER && this->GetEffectiveJob(-1) != JT_LINKER_B && this->GetEffectiveJob(-1) != JT_SOUL_REAPER &&
        this->GetEffectiveJob(-1) != JT_SOUL_REAPER_B) {
      frame0 = 2;
      frame1 = 3;
      frame2 = 4;
      frame3 = 4;
      frame4 = 4;
    } else {
      frame0 = 4;
      frame1 = 5;
      frame2 = 6;
      frame3 = 7;
      frame4 = 2;
    }
    this->SetAnimationSequence(action, frame0, action, frame1, action, frame2, action, frame3, action, frame4, 1, 500, 0);
    break;
  }
  case ST_R_DODGE:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 1, 1, action, 1, 1, 2000, 0);
    this->LaunchEffect(EF_TAE_READY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_A_JUMPKICK:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 3000, 0);
    break;
  case ST_NINJASKILL2:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 2, 5, action, 5, 1, 1000, 0);
    break;
  case ST_UNKNOWN_55:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 2, 4, action, 4, 1, 500, 0);
    break;
  case ST_UNKNOWN_56:
    this->render.isMotionFinished = false;
  case ST_NINJASKILL1:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 1, action, 1, 1, 500, 0);
    break;
  case ST_UNKNOWN_57:
    this->render.isMotionFinished = false;
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 500, 0);
    break;
  case ST_NINJAREADY: {
    this->render.sequenceInterval = 10;
    int random = rand() % 2;
    random = random >= 0 ? random : 0;
    const int frame = random != 0 ? 3 : 2;
    this->SetFrameSequence(action, frame, frame, action, frame, 1, 500, 0);
    break;
  }
  case ST_GUNSKILL1: {
    this->render.sequenceInterval = 6;
    int random = rand() % 2;
    random = random >= 0 ? random : 0;
    if (random == 0) {
      this->SetFrameSequence(action, 0, 3, action, 3, 1, 1000, 0);
    } else {
      this->SetAnimationSequence(action, 3, action, 2, action, 1, action, 0, action, 0, 1, 1000, 0);
    }
    break;
  }
  case ST_GUNSKILL3:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 2, action, 2, 1, 500, 0);
    break;
  case ST_GUNREADY: {
    this->render.sequenceInterval = 10;
    int random = rand() % 2;
    random = random >= 0 ? random : 0;
    const int frame = random != 0 ? 2 : 1;
    this->SetFrameSequence(action, frame, frame, action, frame, 1, 500, 0);
    break;
  }
  case ST_GUNREADY2:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 500, 0);
    break;
  case ST_MADOSKILL:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 500, 0);
    break;
  case ST_MADOSKILL2:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 4, 4, action, 4, 1, 500, 0);
    break;
  case ST_AB_SPECIAL:
  case ST_UNKNOWN_52:
  case ST_UNKNOWN_53:
  case ST_UNKNOWN_54:
  case ST_UNKNOWN_58:
  case ST_UNKNOWN_59:
    this->SetAction(action, 3, MT_ONETIME);
    break;
  case ST_RL_FALLEN_ANGEL:
    this->render.sequenceInterval = 20;
    this->SetAnimationSequence(action, 0, action, 0, action, 0, action, 1, action, 1, 1, 3000, 0);
    while (this->HasId(EF_LANDBODY)) {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LANDBODY, 0, 0, 0, 0, 0);
    }
    while (this->HasId(EF_JUMPBODY1)) {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_JUMPBODY1, 0, 0, 0, 0, 0);
    }
    this->LaunchEffect(EF_JUMPBODY1, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    this->LaunchEffect(EF_PEONG, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    break;
  case ST_SU_STOOP:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 3, action, 3, 1, 9999999, 1);
    break;
  case ST_GUNSKILL2:
  case ST_SU_HIDE:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 4, 5, action, 5, 1, 500, 0);
    break;
  case ST_SU_SCRATCH:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 7, action, 7, 1, 1000, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_SU_BEGIN_SKILL:
    this->render.sequenceInterval = 10;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 9999999, 0);
    break;
  case ST_SJ_FLASHKICK:
    this->render.sequenceInterval = 4;
    this->SetAnimationSequence(action, 2, action, 3, action, 4, action, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_62:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_63:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_64:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_65:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_60:
  case ST_UNKNOWN_61:
  case ST_UNKNOWN_66:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 0, action, 0, 1, 500, 0);
    break;
  case ST_UNKNOWN_67:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 5, action, 5, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_68:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 5, action, 5, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_69:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 8, action, 8, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_70:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_76:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_71:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 4, 8, action, 8, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_72:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 4, action, 4, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_73:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 3, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_77:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 3, 7, action, 7, 1, 500, 0);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_75:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 2, 5, action, 5, 1, 500, 1);
    this->render.isMotionFinished = false;
    break;
  case ST_UNKNOWN_78:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 4, action, 4, 1, 500, 1);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_79:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 1, 8, action, 4, 1, 500, 1);
    this->render.isMotionFinished = false;
    this->attackMotion = 6.0f;
    break;
  case ST_UNKNOWN_80:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 0, 5, action, 5, 1, 500, 1);
    this->render.isMotionFinished = false;
    break;
  case ST_NATURE_PROTECTION:
    this->render.sequenceInterval = 6;
    this->SetFrameSequence(action, 5, 5, action, 5, 1, 9999999, 0);
    break;
  }

  this->UpdateDirectionalAnimation();
  const int previous = this->render.state;
  if (previous == ST_STAND || previous == ST_SIT) {
    this->render.previousState = previous;
  }
  this->render.state = state;
  if (state == ST_SKILL || state == ST_SU_SCRATCH) {
    this->render.state = ST_SKILL;
  }
  this->render.motionStartTime = timeGetTime();
}

// OFFSET: 0x00CAA1F0
// FUNCTION: fn_21015
void CRenderObject::ApplySpriteJitter(SpriteQuad* quad, const tagRECT* input, float offset, int spread, int base) {
  if ((this->render.flags & 0x2000) == 0) {
    return;
  }

  float jitter[4];
  for (int index = 0; index < 4; ++index) {
    int value;
    if (spread == 0) {
      value = 0;
    } else {
      const int roll = rand() % spread;
      value = roll >= 0 ? roll : 0;
    }

    CGameMode* mode = g_modeMgr.GetGameMode();
    jitter[index] = 400.0f / mode->camera->camera.desiredDistance * static_cast<float>(value - base);
  }

  quad->top = static_cast<float>(input->top) + jitter[0];
  quad->bottom = static_cast<float>(input->bottom) + jitter[1];
  quad->left = static_cast<float>(input->left) + offset + jitter[2];
  quad->right = static_cast<float>(input->right) + offset + jitter[3];
}

// OFFSET: 0x00CAA2E0
// FUNCTION: fn_21016
void CRenderObject::RenderAura(
  SpriteQuad* quad, const SpriteFrameCell* cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
  const std::uint32_t* palette, const SpriteRleImage* image, int blend, short shift
) {
  if ((this->render.flags & 0x200) == 0) {
    return;
  }

  const unsigned char phaseTick = ++this->render.trailPhase;
  if (phaseTick >= 200) {
    this->render.trailPhase = phaseTick - 200;
  }

  for (int step = 5; step < 25; step += 5) {
    float phase = static_cast<float>(this->render.trailPhase) * 0.1f + static_cast<float>(step);
    if (phase >= 20.0f) {
      phase -= 20.0f;
    }

    const std::uint16_t alpha = static_cast<std::uint16_t>(100.0f - phase * g_fireflyModeFive);
    CGameMode* mode = g_modeMgr.GetGameMode();
    const float spread = 400.0f / mode->camera->camera.desiredDistance * phase;

    SpriteQuad trail;
    trail.top = static_cast<float>(box->top) - spread - static_cast<float>(shift);
    trail.bottom = static_cast<float>(box->bottom) + spread - static_cast<float>(shift);
    float left = static_cast<float>(box->left) + offset;
    float right = static_cast<float>(box->right) + offset;
    if (left > right) {
      left += spread;
      right -= spread;
    } else {
      left -= spread;
      right += spread;
    }
    trail.left = left;
    trail.right = right;
    trail.image = image;
    trail.color = (static_cast<short>(alpha) << 24) + 0xFFFFFF;
    trail.bottomRhw = bottomRhw - spread * 0.000005f - 0.00001f;
    trail.topRhw = topRhw - spread * 0.000005f - 0.00001f;
    trail.angle = static_cast<float>(static_cast<int>(this->render.spriteAngle) + cell->rotation);
    if (blend != 5) {
      this->DrawQuad(trail, palette, blend, 0.0f, 0.0f, 0);
    }
  }

  quad->color = 0x96FFFFFF;
}

// OFFSET: 0x00CAA0A0
// FUNCTION: fn_21014
void CRenderObject::DrawPulseOutline(
  const SpriteFrameCell& cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
  const std::uint32_t* palette, const SpriteRleImage* image, std::uint32_t color
) {
  if ((this->render.flags & 8) == 0) {
    return;
  }

  unsigned char& phase = this->render.wavePhase;
  ++phase;
  if (phase > 180) {
    phase = 0;
  }

  const float pulse = g_sinTable[phase] * 1.5f + 5.0f;
  CGameMode* mode = g_modeMgr.GetGameMode();
  const float spread = 400.0f / mode->camera->camera.desiredDistance * pulse;

  SpriteQuad outline;
  outline.top = static_cast<float>(box->top) - spread;
  outline.bottom = static_cast<float>(box->bottom) + spread;
  float left = static_cast<float>(box->left) + offset;
  float right = static_cast<float>(box->right) + offset;
  if (left > right) {
    left += spread;
    right -= spread;
  } else {
    left -= spread;
    right += spread;
  }
  outline.right = right;
  outline.left = left;
  outline.bottomRhw = bottomRhw - 0.00005f;
  outline.topRhw = topRhw - 0.00005f;
  outline.image = image;
  outline.color = color;
  outline.angle = static_cast<float>(cell.rotation + static_cast<int>(this->render.spriteAngle));
  this->DrawQuad(outline, palette, 5, 0.0f, 0.0f, 0);
}

// OFFSET: 0x00CAB180
// FUNCTION: fn_21025
void CRenderObject::DrawSpriteEffects(
  SpriteQuad* quad, const SpriteFrameCell* cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
  const std::uint32_t* palette, const SpriteRleImage* image, int* blend, std::uint32_t color
) {
  for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
    if (effect.id == EFST_CLAIRVOYANCE) {
      if (!this->render.visible || !this->render.enabled) {
        return;
      }
      break;
    }
  }

  const auto* channels = reinterpret_cast<const SpriteColor*>(&color);
  if (channels->alpha < 0xFF) {
    *blend = 1;
  }
  if ((this->render.flags & 1) != 0) {
    *blend = 5;
  }

  this->DrawPulseOutline(*cell, box, offset, bottomRhw, topRhw, palette, image, color);

  if ((this->render.flags & 0x800) != 0) {
    SpriteQuad shadow;
    short alpha;
    for (int step = 1; step <= 10; ++step) {
      if (this->render.effectPhase <= 130) {
        alpha = this->render.effectPhase - 50;
        alpha -= step * 5;
      } else {
        alpha = 145 - this->render.effectPhase;
        alpha += (10 - step) * 10;
      }
      if (alpha > 200) {
        alpha = 200;
      }
      if (alpha < 0) {
        alpha = 0;
      }

      float spread = static_cast<float>(step * 3);
      spread *= 400.0f / g_modeMgr.GetGameMode()->camera->camera.desiredDistance;
      shadow.top = static_cast<float>(box->top) - spread;
      shadow.bottom = static_cast<float>(box->bottom) + spread;
      shadow.left = static_cast<float>(box->left) + offset;
      shadow.right = static_cast<float>(box->right) + offset;
      if (shadow.left > shadow.right) {
        shadow.left += spread;
        shadow.right -= spread;
      } else {
        shadow.left -= spread;
        shadow.right += spread;
      }
      shadow.bottomRhw = bottomRhw + spread * 0.000005f + 0.00001f;
      shadow.topRhw = topRhw + spread * 0.000005f + 0.00001f;
      shadow.image = image;
      shadow.color = (alpha << 24) + 0xFFFFFF;
      shadow.angle = static_cast<float>(cell->rotation + static_cast<int>(this->render.spriteAngle));
      this->DrawQuad(shadow, palette, 5, 0.0f, 0.0f, 0);
    }
  }

  if ((this->render.flags & 0x80002) != 0) {
    SpriteQuad glow;
    for (int distance = 1; distance <= 2; ++distance) {
      const unsigned char alpha = this->render.outlineAlpha;
      float spread = static_cast<float>(distance);
      spread *= 400.0f / g_modeMgr.GetGameMode()->camera->camera.desiredDistance;
      glow.top = static_cast<float>(box->top) - spread;
      glow.bottom = static_cast<float>(box->bottom) + spread;
      glow.left = static_cast<float>(box->left) + offset;
      glow.right = static_cast<float>(box->right) + offset;
      if (glow.left > glow.right) {
        glow.left += spread;
        glow.right -= spread;
      } else {
        glow.left -= spread;
        glow.right += spread;
      }
      glow.bottomRhw = bottomRhw + spread * 0.000005f + 0.00001f;
      glow.topRhw = topRhw + spread * 0.000005f + 0.00001f;
      glow.image = image;
      if ((this->render.flags & 2) != 0) {
        glow.color = (alpha << 24) + 0x3737FF;
      } else {
        glow.color = (alpha << 24) + 0x059B05;
      }
      glow.angle = static_cast<float>(cell->rotation + static_cast<int>(this->render.spriteAngle));
      this->DrawQuad(glow, palette, 5, 0.0f, 0.0f, 0);
    }
  }

  this->RenderBlur(cell, box, offset, bottomRhw, topRhw, palette, image, static_cast<float>(box->bottom - box->top) * 0.05f, 0);
  this->RenderAura(quad, cell, box, offset, bottomRhw, topRhw, palette, image, *blend, 0);
  this->ApplySpriteJitter(quad, box, offset, 21, 10);

  if ((this->render.flags & 0x100000) != 0) {
    short angle = static_cast<short>(cell->rotation) + static_cast<short>(this->render.spriteAngle) + 60;
    if (angle >= 360) {
      angle -= 360;
    }
    quad->angle = static_cast<float>(angle);
  }
  if ((this->render.flags & 2) != 0) {
    quad->color = 0x643737FF;
  }
}

// OFFSET: 0x00CAFEE0
// FUNCTION: fn_21090
void CGameActor::ProcessBodyState() {
  switch (this->bodyState) {
  case BODYSTATE_FREEZING:
  case BODYSTATE_STONECURSE:
    this->render.isMotionFreezed = true;
    break;
  }
}

// OFFSET: 0x00CABD40
// FUNCTION: fn_21037
int CGameActor::GetAttackMotion() {
  CActRes* action = this->render.action;
  const int count = action->FrameCount(this->render.previousAnimation);

  for (int frame = 0; frame < count; ++frame) {
    const int sound = action->Frame(this->render.previousAnimation, frame).sound;
    if (sound == -1) {
      continue;
    }

    const char* soundName = action->Sound(sound);
    if (std::strcmp(soundName, "atk") == 0) {
      return frame;
    }
  }

  return count - (count != 1 ? 2 : 1);
}

// OFFSET: 0x00CACEF0
// FUNCTION: fn_21048
AiMessage* CGameActor::GetMsg2AI(int index) {
  if (index == 0) {
    return &this->homunMsg;
  }
  if (index == 1) {
    return &this->merMsg;
  }
  return nullptr;
}

// OFFSET: 0x00CAD480
// FUNCTION: fn_21052
AiMessage* CGameActor::GetResMsg2AI(int index) {
  if (index == 0) {
    return &this->homunResMsg;
  }
  if (index == 1) {
    return &this->merResMsg;
  }
  return nullptr;
}

// OFFSET: 0x00CADB70
// FUNCTION: fn_21061
bool CGameActor::HasShapeShift() {
  return this->shapeShift != SHAPESHIFT_NONE;
}

// OFFSET: 0x00CADBE0
// FUNCTION: fn_21062
bool CAbleToMakeEffect::HasId(int id) const {
  for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
    if (*it && (*it)->type == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00CAE500
// FUNCTION: fn_21074
void CGameActor::MakeCorpse() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const float angle = this->render.angle;
  const int motion = this->render.curMotion;
  const int animation = this->render.animation;
  const char* sprite = !this->render.sprite ? nullptr : this->render.sprite->GetName();
  const char* action = !this->render.action ? nullptr : this->render.action->GetName();
  const float x = this->placement.position.x;
  const float y = this->placement.position.y;
  const float z = this->placement.position.z;
  CCorpse* corpse = mode->SpawnCorpse(x, y, z, action, sprite, animation, motion, angle);

  if (corpse) {
    if (static_cast<int>(this->render.spriteJob) > 0) {
      corpse->render.spriteJob = this->render.spriteJob;
    }

    if (CEffect* effect = g_effectMgr->Find(static_cast<int>(this->render.accountId), EF_CHANGE_SIZE)) {
      corpse->spriteOffset = effect->scaleParameter;
    }
  }
}

// OFFSET: 0x00CAE640
// FUNCTION: fn_21076
void CGameActor::ShowPartyMemberEffect(std::uint32_t accountId) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode->scene->isPKZone == 0 && mode->scene->isEventPVPMode == 0) {
    return;
  }

  for (int index = 0; index < g_session.PartyCount(); ++index) {
    MessengerMember member = g_session.PartyAt(index);
    if (member.accountId == accountId) {
      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        if (*it && (*it)->type == EF_PARTY) {
          return;
        }
      }

      this->LaunchEffect(EF_PARTY, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      return;
    }
  }
}

// OFFSET: 0x00CAE790
// FUNCTION: fn_21077
void CGameActor::LaunchAttackProjectile(int target, float scale) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  switch (this->GetEffectiveJob(-1)) {
  case JT_ARCHER_SKELETON:
  case JT_ORC_ARCHER:
  case JT_GARGOYLE:
  case JT_GOBLIN_ARCHER:
  case JT_RAYDRIC_ARCHER:
  case JT_KOBOLD_ARCHER:
  case JT_ARCHER_GUARDIAN:
  case JT_LIVE_PEACH_TREE:
  case JT_EVIL_CLOUD_HERMIT:
  case JT_G_ARCHER_SKELETON:
  case JT_G_RAYDRIC_ARCHER:
  case JT_G_KOBOLD_ARCHER:
  case JT_G_ORC_ARCHER:
  case JT_STONE_SHOOTER:
  case JT_WOOTAN_SHOOTER:
  case JT_PARASITE:
  case JT_G_EVIL_CLOUD_HERMIT:
  case JT_G_LIVE_PEACH_TREE:
  case JT_G_PARASITE:
  case JT_POTON_CANON:
  case JT_POTON_CANON_1:
  case JT_POTON_CANON_2:
  case JT_POTON_CANON_3:
  case JT_LADY_TANEE:
  case JT_RAGGED_ZOMBIE:
  case JT_PHYLLA:
  case JT_PETAL:
  case JT_MG_CORRUPTION_ROOT:
  case JT_E_MD_NYAILO:
  case JT_MER_ARCHER01:
  case JT_MER_ARCHER02:
  case JT_MER_ARCHER03:
  case JT_MER_ARCHER04:
  case JT_MER_ARCHER05:
  case JT_MER_ARCHER06:
  case JT_MER_ARCHER07:
  case JT_MER_ARCHER08:
  case JT_MER_ARCHER09:
  case JT_MER_ARCHER10:
  case JT_ILL_STONE_SHOOTER:
  case JT_ILL_WOOTAN_SHOOTER:
  case JT_G_ILL_WOOTAN_SHOOTER:
  case JT_RAYDRIC_ARCHER_H:
  case JT_MD_C_CORRUPTION_ROOT:
  case JT_MD_C_RAYDRIC_ARCHER:
  case JT_MD_C_RAY_ARCHER_G:
  case JT_SUMMON_HELLTREE:
  case JT_EP19_LIMACINA:
  case JT_G_EP19_LIMACINA:
  case JT_EP20_MELIBE_ICESLUG:
  case JT_EP20_RGAN_WARLOCK:
  case JT_G_EP20_RGAN_WARLOCK: {
    mode->SpawnArrowEffect(&this->placement.position, target, scale, this->GetEffectiveJob(-1));
    return;
  }
  case JT_MANDRAGORA:
  case JT_HYDRA:
  case JT_THA_ODIUM:
  case JT_G_THA_ODIUM:
  case JT_DROSERA:
  case JT_MAVKA:
  case JT_G_MAVKA:
  case JT_ENTWEIHEN:
  case JT_G_ENTWEIHEN_R:
  case JT_G_ENTWEIHEN_H:
  case JT_G_ENTWEIHEN_M:
  case JT_G_ENTWEIHEN_S:
  case JT_NEPENTHES:
  case JT_JP_ABYSS_BOSS_1:
  case JT_JP_E_MONSTER_73:
  case JT_AB_MOB_137:
  case JT_SUMMON_CREEPER:
  case JT_DEDSERA:
  case JT_EP21_YORTUS_B:
  case JT_EP21_B_YORTUS_B:
  case JT_MEDJED:
  case JT_CP_MEDJED:
  case JT_HEKA:
  case JT_CP_HEKA:
  case JT_GUIDE_OF_DEAD:
  case JT_E_SMART_ANDRE:
  case JT_EP21_YORTUS_B_H:
  case JT_EP21_B_YORTUS_B_H:
  case JT_CH1_FIRE_FLOWER:
  case JT_CH1_SHADIEST:
  case JT_CP_CH1_SHADIEST: {
    mode->SpawnMandraAttack(target, this->GetEffectiveJob(-1), 0.0f);
    return;
  }
  case JT_DISGUISER:
  case JT_G_DISGUISER:
  case JT_MD_PRI_RIGEL_AC:
  case JT_MD_PRI_RIGEL_ACS:
  case JT_SPIRIT_B_FLAME_M:
  case JT_SPIRIT_B_FLAME_L:
  case JT_SPIRIT_B_FLAME_SL:
  case JT_SPIRIT_I_WATER_S:
  case JT_SPIRIT_C_FLAME_L:
  case JT_SPIRIT_C_FLAME_SL:
  case JT_SPIRIT_H_WATER_S:
  case JT_SPIRIT_H_WATER_L:
  case JT_SPIRIT_H_WATER_SL:
  case JT_SPIRIT_R_FLAME_L:
  case JT_SPIRIT_R_FLAME_SL:
  case JT_SPIRIT_C_WATER_S:
  case JT_SPIRIT_C_WATER_L:
  case JT_SPIRIT_C_WATER_SL:
  case JT_VR_MD_DREGG1:
  case JT_VR_MD_DREGG2:
  case JT_BIO_ICE_GARGOYLE:
  case JT_EP21_YORKER_B:
  case JT_EP21_YOSTER_D:
  case JT_EP21_YOSTER_E:
  case JT_EP21_YORMI_B:
  case JT_EP21_YORDOS_A:
  case JT_EP21_YOSCOPUS_B:
  case JT_G_EP21_YORDOS_A:
  case JT_VIOLEN:
  case JT_CP_VIOLEN:
  case JT_EP21_YORDOS_A_H:
  case JT_EP21_YORMI_B_H:
  case JT_EP21_YOSCOPUS_B_H:
  case JT_CH1_SHADOW_JAILER:
  case JT_CH1_SCABIOSA:
  case JT_CH1_LOBELIA:
  case JT_CH1_RA:
  case JT_CH1_MI:
  case JT_CH1_RA_1:
  case JT_CH1_MI_1:
    mode->LaunchBulletSpriteEffect(&this->placement.position, target, scale, this->GetEffectiveJob(-1));
    return;
  default:
    return;
  }
}

// OFFSET: 0x00CABEB0
// FUNCTION: fn_21040
int CGameActor::GetMonsterTransformJob() {
  if (this->monsterTransformJob != -1) {
    return this->monsterTransformJob;
  }

  int result = -1;
  if (this->render.accountId == g_session.m_aid) {
    result = g_session.GetPairValue();
  } else {
    if (this->transformJobs[0] != -1) {
      result = this->transformJobs[0];
    }
    if (this->transformJobs[1] != -1) {
      result = this->transformJobs[1];
    }
    if (this->transformJobs[2] != -1) {
      result = this->transformJobs[2];
    }
  }
  return result;
}

// OFFSET: 0x00CABFA0
// FUNCTION: fn_21042
int CGameActor::GetEffectiveJob(int job) {
  if (job == -1) {
    job = this->job;
  }

  if (IsWeddingDress(this->GetStateFlags())) {
    return JT_MARRIED;
  }

  if (!IsStarUnion(this->GetStateFlags())) {
    if (IsXmasDress(this->GetStateFlags())) {
      return JT_SANTA;
    }
    if (IsSummerDress(this->GetStateFlags())) {
      return JT_SUMMER;
    }
    if (IsHanbokDress(this->GetStateFlags())) {
      return JT_HANBOK;
    }
    if (IsOktoberfestDress(this->GetStateFlags())) {
      return JT_OKTOBERFEST;
    }
    if (this->mountedState == 1) {
      return JT_SUMMER2;
    }
  }

  if (IsRidingPeco(this->GetStateFlags())) {
    switch (job) {
      case JT_KNIGHT:
        return JT_CHICKEN;
      case JT_CRUSADER:
        return JT_CHICKEN2;
      case JT_KNIGHT_H:
        return JT_CHICKEN_H;
      case JT_CRUSADER_H:
        return JT_CHICKEN2_H;
      case JT_KNIGHT_B:
        return JT_CHICKEN_B;
      case JT_CRUSADER_B:
        return JT_CHICKEN2_B;
      case JT_ROYAL_GUARD:
        return JT_ROYAL_CHICKEN;
      case JT_ROYAL_GUARD_H:
        return JT_ROYAL_CHICKEN_H;
      case JT_ROYAL_GUARD_B:
        return JT_ROYAL_CHICKEN_B;
      case JT_IMPERIAL_GUARD:
        return JT_IMPERIAL_GUARD_CHICKEN;
    }
  }

  if (IsRidingGreenDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN_H;
      case JT_RUNE_KNIGHT_B:
        return JT_RUNE_CHICKEN_B;
      case JT_DRAGON_KNIGHT:
        return JT_DRAGON_KNIGHT_CHICKEN;
    }
  } else if (IsRidingBrownDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN2;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN2_H;
    }
  } else if (IsRidingGrayDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN3;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN3_H;
    }
  } else if (IsRidingBlueDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN4;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN4_H;
    }
  } else if (IsRidingRedDragon(this->GetStateFlags())) {
    switch (job) {
      case JT_RUNE_KNIGHT:
        return JT_RUNE_CHICKEN5;
      case JT_RUNE_KNIGHT_H:
        return JT_RUNE_CHICKEN5_H;
    }
  }

  if (IsRidingWarg(this->GetStateFlags())) {
    switch (job) {
      case JT_RANGER:
        return JT_WOLF_RANGER;
      case JT_RANGER_H:
        return JT_WOLF_RANGER_H;
      case JT_RANGER_B:
        return JT_WOLF_RANGER_B;
      case JT_WINDHAWK:
        return JT_WOLF_WINDHAWK;
    }
  }

  if (this->GetMadogearType() != MADOGEAR_TYPE_NONE) {
    switch (job) {
      case JT_MECHANIC:
        return JT_MADOGEAR;
      case JT_MECHANIC_H:
        return JT_MADOGEAR_H;
      case JT_MECHANIC_B:
        return JT_MADOGEAR_B;
      case JT_MEISTER:
        return JT_MEISTER_MADOGEAR;
    }
  }

  if (IsStarUnion(this->GetStateFlags())) {
    switch (job) {
      case JT_STAR:
        return JT_STAR2;
      case JT_STAR_B:
        return JT_STAR2_B;
      case JT_STAR_EMPEROR:
        return JT_STAR2_EMPEROR;
      case JT_STAR_EMPEROR_B:
        return JT_STAR2_EMPEROR_B;
      case JT_SKY_EMPEROR:
        return JT_SKY_EMPEROR2;
    }
  }

  return job;
}

// OFFSET: 0x00CAC760
// FUNCTION: fn_21044
int CGameActor::GetShapeShiftJob() const {
  switch (this->shapeShift) {
  case SHAPESHIFT_WEREWOLF:
    return 0x1104;
  case SHAPESHIFT_WERERAPTOR:
    return 0x1105;
  default:
    return this->job;
  }
}

// OFFSET: 0x00CC1D40
// FUNCTION: fn_21128
void CGameActor::SetTransformJob(int value, int slot) {
  this->transformPriority = 0;
  if (this->render.accountId == g_session.m_aid) {
    g_session.SetPairValue(value, slot);
  } else if (slot == 0) {
    this->transformJobs[0] = value;
  } else if (slot == 1) {
    this->transformJobs[1] = value;
  } else if (slot == 2) {
    this->transformJobs[2] = value;
  }

  if (value > 0) {
    this->SetSprJob(value);
    this->SetState(this->render.state, 1);
    return;
  }

  int job;
  if (g_session.IsCostumeJob(this->GetEffectiveJob(-1)) == true || this->shapeShift == SHAPESHIFT_NONE) {
    job = this->GetEffectiveJob(-1);
  } else {
    job = this->GetShapeShiftJob();
  }

  this->SetBodyPaletteName();
  this->SetSprJob(job);
  this->SetState(this->render.state, 1);
}

// OFFSET: 0x00CC46D0
// FUNCTION: fn_21166
void CGameActor::SetTetraBall(int index, int on, int value) {
  CTetraBallEffect* ball = nullptr;
  if (on == 1) {
    if (value == 0 || this->tetraBalls[index] == value) {
      return;
    }

    for (int id = EF_TETRA_VORTEX_BALL_1; id <= EF_TETRA_VORTEX_BALL_4; ++id) {
      ball = dynamic_cast<CTetraBallEffect*>(g_effectMgr->Find(this->render.accountId, id));
      if (ball != nullptr) {
        break;
      }
    }

    const int ballType = value & 3;
    if (ballType == TETRA_BALL_FIRE) {
      if (ball == nullptr) {
        CEffectMgr* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_1, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(EF_TETRA_VORTEX_BALL_1, index);
      }
    } else if (ballType == TETRA_BALL_WIND) {
      if (ball == nullptr) {
        CEffectMgr* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_3, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(EF_TETRA_VORTEX_BALL_3, index);
      }
    } else if (ballType == TETRA_BALL_WATER) {
      if (ball == nullptr) {
        CEffectMgr* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_2, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(EF_TETRA_VORTEX_BALL_2, index);
      }
    } else if (ballType == TETRA_BALL_EARTH) {
      if (ball == nullptr) {
        CEffectMgr* effects = g_effectMgr;
        CTetraBallEffect* spawned = dynamic_cast<CTetraBallEffect*>(effects->Spawn(this->render.accountId, EF_TETRA_VORTEX_BALL_4, ZeroVector3d(), 0, -1, 0, 0));
        if (spawned != nullptr) {
          spawned->MoveFirstTo(index);
        }
      } else {
        ball->AddBall(EF_TETRA_VORTEX_BALL_4, index);
      }
    }

    this->tetraBalls[index] = value;
    return;
  }

  for (int id = EF_TETRA_VORTEX_BALL_1; id <= EF_TETRA_VORTEX_BALL_4; ++id) {
    ball = dynamic_cast<CTetraBallEffect*>(g_effectMgr->Find(this->render.accountId, id));
    if (ball != nullptr) {
      if (ball->ActiveCount() > 1) {
        ball->RemoveBall(index);
      } else {
        g_effectMgr->Retire(ball, 1);
      }
      break;
    }
  }

  this->tetraBalls[index] = 0;
}

// OFFSET: 0x00CC40C0
// FUNCTION: fn_21157
void CGameActor::SetShapeShift(int value) {
  this->shapeShift = value;
}

// OFFSET: 0x00CC41E0
// FUNCTION: fn_21159
void CGameActor::UnRegisterPos() {
  g_modeMgr.GetGameMode()->SendMsg(MM_DELETEREGISTERPOS, this->render.accountId, 0, 0, 0);
}

// OFFSET: 0x00CC1E30
// FUNCTION: fn_21129
void CGameActor::SetMonsterTransformJob(int value) {
  this->transformPriority = 0;
  this->monsterTransformJob = value;
  if (value > 0) {
    this->SetSprJob(value);
  } else {
    this->SetSprJob(this->GetEffectiveJob(-1));
  }
  this->SetState(this->render.state, 1);
}

// OFFSET: 0x00CABDE0
// FUNCTION: fn_21038
void CRenderObject::ScaleByFadePulse(float& scale) const {
  if (0 != (this->render.flags & 0x10)) {
    int index = this->render.shrinkPhase * 4 + 90;
    if (index > 270) {
      scale = scale * g_depthAverageHalf;
    } else {
      if (index < 90) {
        index = 90;
      }
      scale = ((g_sinTable[index] + 1.0f) * 0.25f + g_depthAverageHalf) * scale;
    }
  }
}

// OFFSET: 0x00CC4270
// FUNCTION: fn_21161
void CRenderObject::UpdateTlvertex(const float* matrix) {
  float x;
  float y;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, matrix, &x, &y, &reciprocalDepth);
  this->SetTlvert(x, y);
}

// OFFSET: 0x00CABE60
// FUNCTION: fn_21039
int CGameActor::ActionBase(int state) {
  int base = MONSTER_SPRITE_ACTION_ATTACK;
  switch (state) {
  case ST_STAND:
    base = MONSTER_SPRITE_ACTION_STAND;
    break;
  case ST_MOVE:
    base = MONSTER_SPRITE_ACTION_MOVE;
    break;
  case ST_DAMAGE:
    base = MONSTER_SPRITE_ACTION_DAMAGE;
    break;
  case ST_DEAD:
    base = MONSTER_SPRITE_ACTION_DEAD;
    break;
  }

  return base;
}

// OFFSET: 0x00CAC730
// FUNCTION: fn_21043
int ShapeShiftJob(int form, int job) {
  switch (form) {
  case SHAPESHIFT_WEREWOLF:
    return JT_WEREWOLF;
  case SHAPESHIFT_WERERAPTOR:
    return JT_WERERAPTOR;
  default:
    return job;
  }
}

// OFFSET: 0x00CAC790
// FUNCTION: fn_21045
static std::string ShapeShiftName(int form, int job) {
  switch (form) {
  case SHAPESHIFT_WEREWOLF:
    switch (job) {
    case JT_KARNOS:
    case JT_KARNOS_B: {
      return OBFUSCATE_KEY("WEREWOLF2", 0xA5FD29D7AB6DC59FULL).Text();
    }
    case JT_ALITEA: {
      return OBFUSCATE_KEY("WEREWOLF3", 0xD97D5DBDBB2F2709ULL).Text();
    }
    default: {
      return OBFUSCATE_KEY("WEREWOLF", 0xED796785D1DF137FULL).Text();
    }
    }
  case SHAPESHIFT_WERERAPTOR:
    switch (job) {
    case JT_KARNOS:
    case JT_KARNOS_B: {
      return OBFUSCATE_KEY("WERERAPTOR2", 0x83EFBFBB37EDBDBDULL).Text();
    }
    case JT_ALITEA: {
      return OBFUSCATE_KEY("WERERAPTOR3", 0xBF2B4B31397FF5A7ULL).Text();
    }
    default: {
      return OBFUSCATE_KEY("WERERAPTOR", 0xDD3913D5D7F97BE1ULL).Text();
    }
    }
  default:
    return "";
  }
}

// OFFSET: 0x00CACD00
// FUNCTION: fn_21046
std::string CGameActor::GetShapeShiftName() {
  return ShapeShiftName(this->shapeShift, this->job);
}

// OFFSET: 0x00CACD70
// FUNCTION: fn_21047
int CGameActor::MountType() {
  switch (this->GetEffectiveJob(-1)) {
  case JT_CHICKEN:
  case JT_CHICKEN2:
  case JT_CHICKEN_H:
  case JT_CHICKEN2_H:
  case JT_CHICKEN_B:
  case JT_CHICKEN2_B:
    return 3;
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN_H:
  case JT_ROYAL_CHICKEN:
  case JT_ROYAL_CHICKEN_H:
  case JT_WOLF_RANGER:
  case JT_WOLF_RANGER_H:
  case JT_MADOGEAR:
  case JT_MADOGEAR_H:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5:
  case JT_RUNE_CHICKEN5_H:
  case JT_RUNE_CHICKEN_B:
  case JT_ROYAL_CHICKEN_B:
  case JT_WOLF_RANGER_B:
  case JT_MADOGEAR_B:
  case JT_WOLF_WINDHAWK:
  case JT_MEISTER_MADOGEAR:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    return 5;
  default:
    return 0;
  }
}

// OFFSET: 0x00CC2200
// FUNCTION: fn_21137
void RenderBounds::Set(float left, float top, float right, float bottom, float offset) {
  this->left = left;
  this->right = right;
  this->top = top;
  this->bottom = bottom;
  this->offset = offset;
}

// OFFSET: 0x00CC4210
// FUNCTION: fn_21160
void RenderBounds::Include(const float* box) {
  enum BoxIndex : int { topIndex, firstXIndex, bottomIndex, secondXIndex };
  const float minX = box[firstXIndex] < box[secondXIndex] ? box[firstXIndex] : box[secondXIndex];
  const float maxX = box[firstXIndex] > box[secondXIndex] ? box[firstXIndex] : box[secondXIndex];
  if (this->left > minX) {
    this->left = minX;
  }
  if (this->top > box[topIndex]) {
    this->top = box[topIndex];
  }
  if (maxX > this->right) {
    this->right = maxX;
  }
  if (box[bottomIndex] > this->bottom) {
    this->bottom = box[bottomIndex];
  }
}

// OFFSET: 0x00CA9E20
// FUNCTION: fn_21012
bool CGameActor::IsShapeShifted() {
  if (g_session.IsCostumeJob(this->GetEffectiveJob(-1)) == true) {
    return false;
  }
  return this->shapeShift != SHAPESHIFT_NONE;
}

// OFFSET: 0x00CAA870
// FUNCTION: fn_21018
bool CGameActor::ApplyEffectState(int effectId, bool on) {
  if (effectId < EF_HAT_EFFECT_BASE) {
    this->SetEffectState(effectId, on);
    return false;
  }

  int type = HAT_EFFECT_TYPE_EFFECT_STATE;
  g_session.m_hotkeyScript->Call("GetEffectType", "d>d", effectId - EF_HAT_EFFECT_BASE, &type);
  switch (type) {
  case HAT_EFFECT_TYPE_EFFECT_STATE:
    this->SetEffectState(effectId, on);
    break;
  case HAT_EFFECT_TYPE_HAT:
    this->SetHatEffect(effectId, on);
    break;
  case HAT_EFFECT_TYPE_PAIR:
    this->SetEffectState(effectId, on);
    this->SetHatEffect(effectId, on);
    break;
  case HAT_EFFECT_TYPE_FOOTPRINT_PNG:
    this->SetEffectInstance(EF_FOOTPRINT, effectId - EF_HAT_EFFECT_BASE, on);
    break;
  case HAT_EFFECT_TYPE_FOOTPRINT_STR:
    this->SetEffectInstance(EF_FOOTPRINT_STR, effectId - EF_HAT_EFFECT_BASE, on);
    break;
  }
  return false;
}

// OFFSET: 0x00CAA9B0
// FUNCTION: fn_21019
void CGameActor::SetHatEffect(int effectId, bool on) {
  int hatEffect = 0;
  g_session.m_hotkeyScript->Call("GetHatEffectID", "d>d", effectId - EF_HAT_EFFECT_BASE, &hatEffect);
  if (hatEffect <= 0) {
    return;
  }

  const std::int64_t value = hatEffect;
  this->SendMsg(this, AM_DELETE_EFFECT, value, 0, 0, 0, 0, 0);

  CPc* pc;
  if (hatEffect == EF_STEELBODY && g_session.IsPlayerJob(this->GetEffectiveJob(-1)) && (pc = dynamic_cast<CPc*>(this)) != nullptr) {
    if (on) {
      pc->appearanceFlags = pc->appearanceFlags | 0x10;
    } else {
      pc->appearanceFlags = pc->appearanceFlags ^ 0x10;
    }
    if ((pc->virtue & 0x10) == 0 && (pc->appearanceFlags & 0x10) == 0) {
      return;
    }
  } else if (!on) {
    return;
  }

  CEffect* effect = g_effectMgr->Spawn(this->render.accountId, hatEffect, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
  if (effect) {
    effect->headAttached = 1;
  } else if (CRagEffect* ragEffect = this->LaunchEffect(hatEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
    ragEffect->visibilityFlags = 1;
  }
}

// OFFSET: 0x00CAABA0
// FUNCTION: fn_21020
void CGameActor::SetEffectState(int effectId, bool on) {
  if (on) {
    CEffect* effect = g_effectMgr->Spawn(this->render.accountId, effectId, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0);
    if (effect) {
      effect->headAttached = 1;
    }
  } else {
    g_effectMgr->Retire(this->render.accountId, effectId);
  }
}

// OFFSET: 0x00CAAC10
// FUNCTION: fn_21021
void CGameActor::SetEffectInstance(int effectId, int instance, bool on) {
  if (on) {
    g_effectMgr->Spawn(this->render.accountId, effectId, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, instance);
  } else {
    g_effectMgr->Retire(this->render.accountId, instance, effectId);
  }
}

// OFFSET: 0x00CAAC80
// FUNCTION: fn_21022
void CGameActor::ResetJobEffects() {
  this->auraLevel = 0;
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL99, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL99_ORB1, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL99_ORB2, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL150, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL150_SUB, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL160, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL160_SUB, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL185, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_LEVEL185_SUB, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CIRCLEPOWER, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BEGINSPELL_150, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_5, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_6, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_4, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_4, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_2, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_3, 0, 0, 0, 0, 0);
  this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_LEVEL99_3, 0, 0, 0, 0, 0);

  const std::int64_t first = g_session.m_maxLevelEffect4th;
  this->SendMsg(this, AM_DELETE_EFFECT, first, 0, 0, 0, 0, 0);
  const std::int64_t second = g_session.m_maxLevelEffect4thSub;
  this->SendMsg(this, AM_DELETE_EFFECT, second, 0, 0, 0, 0, 0);
}

// OFFSET: 0x00CAB020
// FUNCTION: fn_21024
void CGameActor::ClearStatusEffectInstance(CGameObject* value) {
  if (this->statusEffects[1] == value) {
    this->statusEffects[1] = 0;
  } else if (this->statusEffects[0] == value) {
    this->statusEffects[0] = 0;
  } else if (this->statusEffects[2] == value) {
    this->statusEffects[2] = 0;
  } else if (this->statusEffects[3] == value) {
    this->statusEffects[3] = 0;
  } else if (this->statusEffects[4] == value) {
    this->statusEffects[4] = 0;
  } else if (this->statusEffects[5] == value) {
    this->statusEffects[5] = 0;
  } else if (this->statusEffects[6] == value) {
    this->statusEffects[6] = 0;
  } else if (this->statusEffects[8] == value) {
    this->statusEffects[8] = 0;
  } else if (this->statusEffects[9] == value) {
    this->statusEffects[9] = 0;
  } else if (this->statusEffects[7] == value) {
    this->statusEffects[7] = 0;
  } else if (this->statusEffects[10] == value) {
    this->statusEffects[10] = 0;
  } else if (this->statusEffects[11] == value) {
    this->statusEffects[11] = 0;
  } else if (this->statusEffects[12] == value) {
    this->statusEffects[12] = 0;
  }
}

// OFFSET: 0x00CAB990
// FUNCTION: fn_21032
const char* CRenderObject::GetActName() {
  if (!this->render.action) {
    return nullptr;
  }

  return this->render.action->GetName();
}

// OFFSET: 0x00CAB9B0
// FUNCTION: fn_21033
CActRes* CRenderObject::GetActRes() {
  return this->render.action;
}

// OFFSET: 0x00CAB9C0
// FUNCTION: fn_21034
int CGameActor::WeaponActionBase(int weaponType) {
  int base = SPRITE_ACTION_STAND;
  switch (weaponType) {
  case ST_AUTOCOUNTER:
    base = g_session.IsJobWeaponAllowed(this->GetEffectiveJob(-1), this->sex, this->GetWeapon()) ? SPRITE_ACTION_ATTACK2 : SPRITE_ACTION_ATTACK;
    break;
  case ST_A_COUNTER:
    switch (this->GetEffectiveJob(-1)) {
    case JT_LINKER:
    case JT_LINKER_B:
    case JT_SOUL_REAPER:
    case JT_SOUL_REAPER_B:
    case JT_SOUL_ASCETIC:
      base = SPRITE_ACTION_ATTACK2;
      break;
    default:
      base = SPRITE_ACTION_THROW;
      break;
    }
    break;
  case ST_ATTACK2:
  case ST_READYSHOT:
  case ST_A_TURN:
  case ST_SU_SCRATCH:
  case ST_UNKNOWN_53:
  case ST_UNKNOWN_54:
  case ST_UNKNOWN_59:
  case ST_UNKNOWN_70:
  case ST_UNKNOWN_73:
  case ST_UNKNOWN_76:
  case ST_UNKNOWN_77:
    base = SPRITE_ACTION_ATTACK2;
    break;
  case ST_THROW:
  case ST_READYJUMP:
  case ST_THROW2:
  case ST_GUNSKILL3:
  case ST_GUNREADY2:
  case ST_SU_BEGIN_SKILL:
  case ST_SJ_FLASHKICK:
  case ST_UNKNOWN_58:
    base = SPRITE_ACTION_THROW;
    break;
  case ST_DAMAGE:
    base = SPRITE_ACTION_DAMAGE;
    break;
  case ST_ATTACK:
  case ST_MADOSKILL:
  case ST_MADOSKILL2:
  case ST_UNKNOWN_52:
  case ST_UNKNOWN_60:
  case ST_UNKNOWN_62:
  case ST_UNKNOWN_63:
  case ST_UNKNOWN_69:
  case ST_UNKNOWN_71:
  case ST_UNKNOWN_72:
  case ST_UNKNOWN_78:
  case ST_UNKNOWN_79:
    base = SPRITE_ACTION_ATTACK;
    break;
  case ST_DEAD:
    base = SPRITE_ACTION_DEAD;
    break;
  case ST_STAND:
    base = SPRITE_ACTION_STAND;
    break;
  case ST_MOVE:
    base = SPRITE_ACTION_MOVE;
    break;
  case ST_PICKUP:
  case ST_LANDJUMP:
  case ST_R_DODGE:
    base = SPRITE_ACTION_PICKUP;
    break;
  case ST_ATTACKWAIT:
    base = SPRITE_ACTION_ATTACKWAIT;
    break;
  case ST_DANCE:
  case ST_SING:
  case ST_R_STORM:
  case ST_R_DOWN:
  case ST_R_TURN:
  case ST_R_COUNTER:
  case ST_A_JUMPKICK:
  case ST_A_STORM:
  case ST_SG_DOWN:
  case ST_SG_TURN:
  case ST_NINJASKILL1:
  case ST_NINJASKILL2:
  case ST_NINJAREADY:
  case ST_GUNSKILL1:
  case ST_GUNSKILL2:
  case ST_GUNREADY:
  case ST_AB_SPECIAL:
  case ST_SU_STOOP:
  case ST_SU_HIDE:
  case ST_UNKNOWN_55:
  case ST_UNKNOWN_56:
  case ST_UNKNOWN_57:
  case ST_UNKNOWN_61:
  case ST_UNKNOWN_64:
  case ST_UNKNOWN_65:
  case ST_UNKNOWN_66:
  case ST_UNKNOWN_67:
  case ST_UNKNOWN_68:
  case ST_UNKNOWN_80:
  case ST_NATURE_PROTECTION:
    base = SPRITE_ACTION_SKILL;
    break;
  case ST_UNKNOWN_74:
  case ST_UNKNOWN_75:
    base = SPRITE_ACTION_UNKNOWN_104;
    break;
  }
  return base;
}

// OFFSET: 0x00CABC80
// FUNCTION: fn_21035
int CGameActor::MountHeightOffset() {
  int offset = 0;
  if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) || g_session.IsNpcJob(this->GetEffectiveJob(-1)) ||
      this->render.accountId == g_session.m_aid) {
    if (g_session.IsBabyJob(this->GetEffectiveJob(-1))) {
      return !this->isRiding ? -20 : 10;
    }

    if (g_session.IsDoramJob(this->GetEffectiveJob(-1))) {
      return !this->isRiding ? -30 : -40;
    }

    if (this->isRiding) {
      offset = 30;
    }
  }
  return offset;
}

// OFFSET: 0x00CABD30
// FUNCTION: fn_21036
int CGameActor::GetShapeShift() {
  return this->shapeShift;
}

// OFFSET: 0x00CC3E50
// FUNCTION: fn_21156
void CGameActor::SetCharm(int type, int count) {
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_WATER, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_GROUND, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_FIRE, 0, 0, 0, 0, 0);
  this->SendMsg(this, AM_DELETE_EFFECT, EF_CHOOKGI_WIND, 0, 0, 0, 0, 0);
  if (count <= 0 || IsHiding(this->GetStateFlags()) || IsCloaking(this->GetStateFlags())) {
    return;
  }

  this->charmType = type;
  this->charmCount = count;
  if (g_effectMgr->HasAllocator(EF_CHOOKGI)) {
    CEffect* effect;
    if (type == ACTOR_CHARM_WATER) {
      CEffectMgr* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_WATER, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_EARTH) {
      CEffectMgr* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_GROUND, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_FIRE) {
      CEffectMgr* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_FIRE, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_WIND) {
      CEffectMgr* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI_WIND, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else if (type == ACTOR_CHARM_SPIRIT_SPHERE) {
      CEffectMgr* effects = g_effectMgr;
      effect = effects->Spawn(
        this->render.accountId, EF_CHOOKGI, vector3d(this->placement.position), 0, -1, 0, 0
      );
    } else {
      return;
    }

    if (effect != nullptr) {
      static_cast<CEnergyOrbEffect*>(effect)->SetCount(count);
    }
  } else {
    CRagEffect* effect;
    if (type == ACTOR_CHARM_WATER) {
      effect = this->LaunchEffect(EF_CHOOKGI_WATER, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else if (type == ACTOR_CHARM_EARTH) {
      effect = this->LaunchEffect(EF_CHOOKGI_GROUND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else if (type == ACTOR_CHARM_FIRE) {
      effect = this->LaunchEffect(EF_CHOOKGI_FIRE, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else if (type == ACTOR_CHARM_WIND) {
      effect = this->LaunchEffect(EF_CHOOKGI_WIND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    } else {
      effect = this->LaunchEffect(EF_CHOOKGI, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    }

    vector3d position{static_cast<float>(count), 0.0f, 0.0f};
    if (effect != nullptr) {
      effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
    }
  }
}

// OFFSET: 0x00CAA4D0
// FUNCTION: fn_21017
void CGameActor::UpdateMaxLevelAura() {
  if (g_serviceOptions.Get(TT_HIDE_AURA_ON_OFF) != 0) {
    return;
  }

  if (g_session.IsTreeGroupTwo(this->GetEffectiveJob(-1))) {
    if (g_session.m_maxLevel == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL185_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  if (g_session.IsTreeGroupThree(this->GetEffectiveJob(-1)) == true) {
    if (g_session.m_maxBaseLevel4th == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL4TH_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  if (g_session.IsSuperNovice2Job(this->GetEffectiveJob(-1))) {
    if (g_session.m_maxBaseLevelExtend2 == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL160_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  if (g_session.IsExpandedJob(this->GetEffectiveJob(-1))) {
    if (g_session.m_maxBaseLevelUpperJob == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL160_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  }

  bool isMaxLevel = false;
  if (g_session.IsMercenaryJob(this->GetEffectiveJob(-1))) {
    const int level = static_cast<std::int16_t>(this->characterLevel);
    if (g_session.m_maxBaseLevelHomun == level) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL150_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    if (g_session.m_maxBaseLevel == level && g_session.IsNewMercenaryJob(this->GetEffectiveJob(-1)) == 0) {
      isMaxLevel = true;
    }
  } else if (g_session.IsDoramJob(this->GetEffectiveJob(-1)) == true) {
    if (g_session.m_maxBaseLevelDoram == static_cast<std::int16_t>(this->characterLevel)) {
      this->SendMsg(nullptr, AM_MAKE_LEVEL160_EFFECT, 0, 0, 0, 0, 0, 0);
      return;
    }
    this->hasLevelAura = 0;
    return;
  } else if (g_session.m_maxBaseLevel == static_cast<std::int16_t>(this->characterLevel)) {
    isMaxLevel = true;
  }

  if (isMaxLevel) {
    this->SendMsg(nullptr, AM_MAKE_LEVEL99_EFFECT, 0, 0, 0, 0, 0, 0);
    return;
  }
  this->hasLevelAura = 0;
}

// OFFSET: 0x00CC2340
// FUNCTION: fn_21139
void CGameActor::SetActorJob(int job) {
  this->job = job;
  switch (job) {
  case JT_CHICKEN_H:
    this->job = JT_KNIGHT_H;
    break;
  case JT_CHICKEN:
    this->job = JT_KNIGHT;
    break;
  case JT_CHICKEN2:
    this->job = JT_CRUSADER;
    break;
  case JT_WOLF_WINDHAWK:
    this->job = JT_WINDHAWK;
    break;
  case JT_CHICKEN_B:
    this->job = JT_KNIGHT_B;
    break;
  case JT_CHICKEN2_H:
    this->job = JT_CRUSADER_H;
    break;
  case JT_CHICKEN2_B:
    this->job = JT_CRUSADER_B;
    break;
  case JT_STAR2:
    this->job = JT_STAR;
    break;
  case JT_ROYAL_CHICKEN:
    this->job = JT_ROYAL_GUARD;
    break;
  case JT_ROYAL_CHICKEN_H:
    this->job = JT_ROYAL_GUARD_H;
    break;
  case JT_ROYAL_CHICKEN_B:
    this->job = JT_ROYAL_GUARD_B;
    break;
  case JT_RUNE_CHICKEN_B:
    this->job = JT_RUNE_KNIGHT_B;
    break;
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN5:
    this->job = JT_RUNE_KNIGHT;
    break;
  case JT_RUNE_CHICKEN_H:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5_H:
    this->job = JT_RUNE_KNIGHT_H;
    break;
  case JT_WOLF_RANGER:
    this->job = JT_RANGER;
    break;
  case JT_WOLF_RANGER_H:
    this->job = JT_RANGER_H;
    break;
  case JT_WOLF_RANGER_B:
    this->job = JT_RANGER_B;
    break;
  case JT_MADOGEAR:
    this->job = JT_MECHANIC;
    break;
  case JT_MADOGEAR_H:
    this->job = JT_MECHANIC_H;
    break;
  case JT_MADOGEAR_B:
    this->job = JT_MECHANIC_B;
    break;
  case JT_STAR2_B:
    this->job = JT_STAR_B;
    break;
  case JT_STAR2_EMPEROR_B:
    this->job = JT_STAR_EMPEROR_B;
    break;
  case JT_MEISTER_MADOGEAR:
    this->job = JT_MEISTER;
    break;
  case JT_DRAGON_KNIGHT_CHICKEN:
    this->job = JT_DRAGON_KNIGHT;
    break;
  case JT_IMPERIAL_GUARD_CHICKEN:
    this->job = JT_IMPERIAL_GUARD;
    break;
  case JT_SKY_EMPEROR2:
    this->job = JT_SKY_EMPEROR;
    break;
  }

  int slotJob;
  if (g_session.IsCostumeJob(this->GetEffectiveJob(-1)) == true || this->shapeShift == SHAPESHIFT_NONE) {
    slotJob = this->GetEffectiveJob(-1);
  } else {
    switch (this->shapeShift) {
    case SHAPESHIFT_WEREWOLF:
      slotJob = 0x1104;
      break;
    case SHAPESHIFT_WERERAPTOR:
      slotJob = 0x1105;
      break;
    default:
      slotJob = this->job;
      break;
    }
  }

  this->SetSprJob(slotJob);
  this->ResetJobEffects();
  this->UpdateMaxLevelAura();
}

// OFFSET: 0x00CAAFD0
// FUNCTION: fn_21023
void CGameActor::ClearSiegeNameWindow() {
  if (g_session.GetSiegeMode() != 0 && this->sceneNameWindow != nullptr) {
    g_modeMgr.GetGameMode()->RemoveNotificationWindow(this->sceneNameWindow);
    g_windowMgr.Schedule(this->sceneNameWindow);
    this->sceneNameWindow = nullptr;
  }
}

// OFFSET: 0x00CAE5E0
// FUNCTION: fn_21075
void CGameActor::RefreshGuildEmblemWindow() {
  if (g_session.GetSiegeMode() == 0) {
    return;
  }
  if (g_session.m_aid == this->render.accountId) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CGuildMgr* guildMgr = g_guildMgr;
  mode->ShowGuildEmblem(this, this->GetGdid(), guildMgr->GetEmblemVersion(static_cast<std::uint32_t>(this->GetGdid())));
}

// OFFSET: 0x00CC4640
// FUNCTION: fn_21165
void CGameActor::NotifyCellMove(const float* x, const float* z) {
  if (this->GetGdid() < 1) {
    return;
  }

  if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) == 0) {
    return;
  }

  CWorld* world = g_modeMgr.GetGameMode()->scene;
  if (this->render.accountId == g_session.m_aid) {
    world->PlayerMove(*x, *z);
  } else {
    CellFloatPos pos;
    pos.x = *x;
    pos.z = *z;
    world->PcApproachToPlayer(this->render.accountId, pos);
  }
}

// OFFSET: 0x00CC2120
// FUNCTION: fn_46354
void CGameActor::RefreshBodyPaletteName() {
  const int costume = this->GetMadogearType();
  const int costumeJob = this->GetBodyCostume();
  this->objectName = static_cast<const std::string&>(g_session.GetBodyPalName(
    this->GetEffectiveJob(-1), this->sex, this->render.bodyPalette, costumeJob, costume, 0
  ));
}

// OFFSET: 0x00CC40D0
// FUNCTION: fn_21158
void CGameActor::ApplyNatureProtection() {
  if (this->shapeShift == SHAPESHIFT_NATURE_PROTECTION) {
    return;
  }

  this->savedShapeShift = this->shapeShift;
  this->SetState(ST_NATURE_PROTECTION, 1);
  this->render.isMotionFreezed = true;
  this->render.specialMotionLocked = 1;
  this->shapeShift = SHAPESHIFT_NATURE_PROTECTION;
  this->SetSprJob(this->job);
  this->RefreshBodyPaletteName();
}

// OFFSET: 0x00CBFC40
// FUNCTION: fn_21120
void CGameActor::SetStatusStates(int bodyState, std::uint32_t stateFlags, int healthState, bool notify) {
  const int previousBodyState = this->bodyState;
  const std::uint32_t previousFlags = this->stateFlags;
  this->bodyState = bodyState;
  this->stateFlags = stateFlags;
  this->healthState = healthState;
  CWorld* world = g_modeMgr.GetGameMode()->scene;
  SpriteColor& color = this->render.colorChannels;

  if (IsSightActiveChanged(this->stateFlags, previousFlags) && IsSightActive(this->stateFlags) && world && world->player) {
    const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
    g_soundMgr->PlayWave(
      "effect\\EF_Sight.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
    );
  }

  if (IsRuwachActiveChanged(this->stateFlags, previousFlags) && IsRuwachActive(this->stateFlags) && world && world->player) {
    const vector3d& player = static_cast<const CRenderObject*>(world->player)->placement.position;
    g_soundMgr->PlayWave(
      "effect\\EF_Sight.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
    );
  }

  if (IsHidingChanged(this->stateFlags, previousFlags)) {
    this->ResetJobEffects();
    if (this->GetEffectiveJob(-1) == JT_WARPNPC) {
      this->SendMsg(this, AM_DELETE_EFFECT, EF_WARPZONE2, 0, 0, 0, 0, 0);
    }

    if (IsHiding(this->stateFlags)) {
      if (notify) {
        this->SendMsg(nullptr, AM_MAKE_SMOKE_FFECT, 0, 0, 0, 0, 0, 0);
        if (this->GetEffectiveJob(-1) != JT_NINJA && this->GetEffectiveJob(-1) != JT_NINJA_B) {
          this->LaunchEffect(EF_BASH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
        }
      }

      this->render.enabled = 0;
      if (this->render.accountId != g_session.m_aid && g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) == 0) {
        this->render.shadowVisible = 0;
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_TOPRANK, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_REMOVEGAGE, 0, 0, 0, 0, 0, 0);
      }
      if (this->cartType > 0) {
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      if (!g_session.IsGuildMemberAccount(this->render.accountId)) {
        this->ClearSiegeNameWindow();
      }
      this->CloseActorTitleWindow();
    } else {
      if (notify) {
        this->SendMsg(nullptr, AM_MAKE_SMOKE_FFECT, 0, 0, 0, 0, 0, 0);
        g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      }

      this->render.enabled = 1;
      if (this->render.accountId != g_session.m_aid) {
        this->render.shadowVisible = 1;
      }
      if (this->cartType > 0) {
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      this->RefreshGuildEmblemWindow();
      if (this->hasLevelAura != 0) {
        this->UpdateMaxLevelAura();
      }
      if (this->GetEffectiveJob(-1) == JT_WARPNPC) {
        this->LaunchEffect(EF_WARPZONE2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  }

  if (IsCloakingChanged(this->stateFlags, previousFlags)) {
    this->ResetJobEffects();
    if (IsCloaking(this->stateFlags)) {
      this->render.visible = 0;
      this->render.enabled = 0;
      if (this->render.accountId != g_session.m_aid && g_session.IsAdminSubMode(ADMIN_SUBMODE_PRIVILEGED) == 0) {
        this->render.shadowVisible = 0;
        this->SendMsg(nullptr, AM_REMOVEGAGE, 0, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_TOPRANK, 0, 0, 0, 0, 0);
      }
      if (this->cartType > 0) {
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      if (!g_session.IsGuildMemberAccount(this->render.accountId)) {
        this->ClearSiegeNameWindow();
      }
      this->CloseActorTitleWindow();
    } else {
      this->render.visible = 1;
      this->render.enabled = 1;
      if (this->render.accountId != g_session.m_aid) {
        this->render.shadowVisible = 1;
      }
      if (this->cartType > 0) {
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      this->RefreshGuildEmblemWindow();
      if (this->hasLevelAura != 0) {
        this->UpdateMaxLevelAura();
      }
    }
  }

  if (!IsHiding(this->stateFlags) && !IsCloaking(this->stateFlags) && !IsInvisible(this->stateFlags)) {
    if (HasFalconChanged(this->stateFlags, previousFlags)) {
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
    }
    if (HasWargChanged(this->stateFlags, previousFlags)) {
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      } else {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
    }
  }

  if (IsRidingGreenDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingGreenDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingBrownDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingBrownDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingGrayDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingGrayDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingBlueDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingBlueDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingRedDragonChanged(this->stateFlags, previousFlags)) {
    if (IsRidingRedDragon(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingWargChanged(this->stateFlags, previousFlags)) {
    if (IsRidingWarg(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsRidingPecoChanged(this->stateFlags, previousFlags)) {
    if (IsRidingPeco(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }
  if (IsStarUnionChanged(this->stateFlags, previousFlags)) {
    if (IsStarUnion(this->stateFlags)) {
      this->SendMsg(nullptr, AM_MAKE_CHICKEN, 0, 0, 0, 0, 0, 0);
    } else {
      this->SendMsg(nullptr, AM_DELETE_CHICKEN, 0, 0, 0, 0, 0, 0);
    }
  }

  if (IsInvisibleChanged(this->stateFlags, previousFlags)) {
    this->ResetJobEffects();
    if (IsInvisible(this->stateFlags)) {
      const int admin = g_session.IsAdminSubMode(ADMIN_SUBMODE_SEE_INVISIBLE);
      this->render.shadowVisible = 0;
      if (admin != 0) {
        this->render.visible = 1;
      } else {
        this->render.visible = 0;
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_TOPRANK, 0, 0, 0, 0, 0);
        if (this->msgEffectList.size() != 0) {
          for (auto it = this->msgEffectList.begin(); it != this->msgEffectList.end(); ++it) {
            if (this->render.accountId == g_session.m_aid) {
              static_cast<CMsgEffect*>(*it)->m_visible = true;
            } else {
              static_cast<CMsgEffect*>(*it)->m_visible = false;
            }
          }
        }
      }
      if (this->cartType > 0) {
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_DELETE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      if (!g_session.IsGuildMemberAccount(this->render.accountId)) {
        this->ClearSiegeNameWindow();
      }
      this->CloseActorTitleWindow();
    } else {
      this->render.visible = 1;
      this->render.shadowVisible = 1;
      if (!this->render.enabled && this->render.accountId != g_session.m_aid) {
        this->render.shadowVisible = 0;
      }
      if (this->msgEffectList.size() != 0) {
        for (auto it = this->msgEffectList.begin(); it != this->msgEffectList.end(); ++it) {
          static_cast<CMsgEffect*>(*it)->m_visible = true;
        }
      }
      if (this->cartType > 0) {
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      }
      if (HasFalcon(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_BIRD, 0, 0, 0, 0, 0, 0);
      }
      if (HasWarg(this->stateFlags)) {
        this->SendMsg(nullptr, AM_MAKE_WOLF, 0, 0, 0, 0, 0, 0);
      }
      this->RefreshGuildEmblemWindow();
      if (this->hasLevelAura != 0) {
        this->UpdateMaxLevelAura();
      }
    }
  }

  CChampionMonsterMgr* championMonsters = g_championMonsterMgr;
  const std::uint32_t accountId = this->render.accountId;
  const int job = this->GetEffectiveJob(-1);
  championMonsters->ApplyEffects(job, this, static_cast<int>(accountId));

  if (previousBodyState != this->bodyState) {
    switch (previousBodyState) {
    case OPT1_FREEZE: {
      this->SendMsg(nullptr, AM_DELETE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
      this->SendMsg(nullptr, AM_MAKE_ICEBREAKE_FFECT, 0, 0, 0, 0, 0, 0);
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_frozen_explosion.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      this->render.isMotionFinished = true;
      this->render.isMotionFreezed = false;
      this->render.colorLocked = 0;
      color.green = 0xFF;
      color.red = 0xFF;
      color.blue = 0xFF;
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    }
    case OPT1_STONE: {
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_stone_explosion.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    }
    case OPT1_STUN:
      this->SendMsg(nullptr, AM_DELETE_STUN_EFFECT, 0, 0, 0, 0, 0, 0);
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    case OPT1_SLEEP:
      this->SendMsg(nullptr, AM_DELETE_SLEEP_EFFECT, 0, 0, 0, 0, 0, 0);
      g_modeMgr.GetGameMode()->waitingUseItemAck = 0;
      break;
    case OPT1_BURNING:
      this->SendMsg(nullptr, AM_DELETE_BURNING_EFFECT, 0, 0, 0, 0, 0, 0);
      break;
    case OPT1_IMPRISON:
      while (this->HasId(EF_BOTTOM_BASILICA2)) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BOTTOM_BASILICA2, 0, 0, 0, 0, 0);
      }
      break;
    default:
      break;
    }

    switch (this->bodyState) {
    case OPT1_FREEZE:
      this->SendMsg(nullptr, AM_MAKE_ICEEFFECT, 0, 0, 0, 0, 0, 0);
      this->render.isMotionFinished = true;
      this->render.isMotionFreezed = true;
      this->render.colorLocked = 1;
      color.green = 0x80;
      color.red = 0x00;
      color.blue = 0xFF;
      if (notify) {
        const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
        g_soundMgr->PlayWave(
          "_stonecurse.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
        );
      }
      break;
    case OPT1_STONE:
      this->render.isMotionFinished = true;
      this->render.isMotionFreezed = true;
      this->render.colorLocked = 1;
      color.green = 0x40;
      color.red = 0x40;
      color.blue = 0x40;
      break;
    case OPT1_STONEWAIT:
      this->render.colorLocked = 1;
      color.green = 0x80;
      color.red = 0x80;
      color.blue = 0x80;
      break;
    case OPT1_STUN:
      this->SendMsg(nullptr, AM_MAKE_STUN_EFFECT, 0, 0, 0, 0, 0, 0);
      if (notify) {
        const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
        g_soundMgr->PlayWave(
          "_stun.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
        );
      }
      break;
    case OPT1_BURNING:
      this->SendMsg(nullptr, AM_MAKE_BURNING_EFFECT, 0, 0, 0, 0, 0, 0);
      break;
    case OPT1_SLEEP:
      this->SendMsg(nullptr, AM_MAKE_SLEEP_EFFECT, 0, 0, 0, 0, 0, 0);
      break;
    case OPT1_IMPRISON:
      if (!this->HasId(EF_BOTTOM_BASILICA2)) {
        this->LaunchEffect(EF_BOTTOM_BASILICA2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
      break;
    default:
      break;
    }
  }

  if (this->healthState & OPT2_DPOISON) {
    if (this->render.accountId == g_session.m_aid) {
      g_playerPoisoned = 1;
    }
    this->render.colorLocked = 1;
    color.green = 0x32;
    color.red = 0xFF;
    color.blue = 0xFF;
    if (notify) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      const vector3d& player = static_cast<const CRenderObject*>(mode->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_poison.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      if (this->render.accountId == g_session.m_aid && !mode->scene->player->HasId(EF_POISON)) {
        this->LaunchEffect(EF_POISON, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  } else if (this->healthState & OPT2_POISON) {
    if (this->render.accountId == g_session.m_aid) {
      g_playerPoisoned = 1;
    }
    if (!this->HasId(EF_BLACKBODY)) {
      this->render.colorLocked = 1;
      color.green = 0x80;
      color.red = 0xFF;
      color.blue = 0xFF;
    }
    if (notify) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      const vector3d& player = static_cast<const CRenderObject*>(mode->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_poison.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      if (this->render.accountId == g_session.m_aid && !mode->scene->player->HasId(EF_POISON)) {
        this->LaunchEffect(EF_POISON, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  } else if (this->render.accountId == g_session.m_aid) {
    if (g_playerPoisoned == 1) {
      this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_POISON, 0, 0, 0, 0, 0);
    }
    g_playerPoisoned = 0;
  }

  if (this->healthState & OPT2_CURSE) {
    this->SendMsg(nullptr, AM_MAKE_CURSE_EFFECT, 0, 0, 0, 0, 0, 0);
    this->render.colorLocked = 1;
    color.green = 0x32;
    color.red = 0xC8;
    color.blue = 0x32;
    if (notify) {
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_curse.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
    }
  } else {
    this->SendMsg(nullptr, AM_DELETE_CURSE_EFFECT, 0, 0, 0, 0, 0, 0);
  }

  if (this->healthState & OPT2_SILENCE) {
    if (notify) {
      const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_silence.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
    }
    this->SendMsg(nullptr, AM_MAKE_SILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
  } else {
    this->SendMsg(nullptr, AM_DELETE_SILENCE_EFFECT, 0, 0, 0, 0, 0, 0);
  }

  if (this->healthState & OPT2_ANGELUS) {
    this->SendMsg(nullptr, AM_MAKE_ANGELUS_EFFECT, 0, 0, 0, 0, 0, 0);
  } else {
    this->SendMsg(nullptr, AM_DELETE_ANGELUS_EFFECT, 0, 0, 0, 0, 0, 0);
  }

  if ((this->healthState & OPT2_CONFUSION) && notify) {
    const vector3d& player = static_cast<const CRenderObject*>(g_modeMgr.GetGameMode()->scene->player)->placement.position;
    g_soundMgr->PlayWave(
      "_confusion.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
    );
  }

  if (this->healthState & OPT2_BLIND) {
    if (this->render.accountId == g_session.m_aid) {
      g_overrideColor = 1;
    }
    if (notify) {
      CGameMode* mode = g_modeMgr.GetGameMode();
      const vector3d& player = static_cast<const CRenderObject*>(mode->scene->player)->placement.position;
      g_soundMgr->PlayWave(
        "_blind.wav", this->placement.position.x - player.x, 0.0f, this->placement.position.z - player.z, 250, 40, 1.0f, 0
      );
      if (this->render.accountId == g_session.m_aid && !mode->scene->player->HasId(EF_BLIND)) {
        this->LaunchEffect(EF_BLIND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      }
    }
  } else if (this->render.accountId == g_session.m_aid) {
    if (static_cast<int>(this->instant.Get(16)) == 0) {
      if (g_overrideColor == 1) {
        this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_BLIND, 0, 0, 0, 0, 0);
      }
      g_overrideColor = 0;
    }
  }

  if (this->bodyState == OPT1_NONE) {
    this->render.isMotionFreezed = false;
  }

  if ((this->healthState & (OPT2_DPOISON | OPT2_POISON | OPT2_CURSE)) == 0 && this->bodyState != OPT1_FREEZE && this->bodyState != OPT1_STONE && this->bodyState != OPT1_STONEWAIT &&
      this->GetInstant(3) != 1 && this->GetInstant(12) != 1 &&
      this->GetInstant(13) != 1 && this->GetInstant(14) != 1 &&
      this->GetInstant(15) != 1) {
    this->render.colorLocked = 0;
    color.green = 0xFF;
    color.red = 0xFF;
    color.blue = 0xFF;
  }

  if (this->render.accountId == g_session.m_aid && g_statusRefreshSuppressed == 0) {
    g_modeMgr.GetGameMode()->scene->player->ReapplySkillEffects();
  }
}

// OFFSET: 0x00CAF8F0
// FUNCTION: fn_51381
void CMousePointer::Initialize() {
  this->m_remainingFrames = 0;
  this->render.flatDepth = 1;
  this->render.visible = 0;
  this->render.motionStartTime = timeGetTime();

  if (this->render.sprite) {
    this->render.sprite->Unlock();
  }
  this->render.sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load("cursors.spr"));
  if (this->render.sprite) {
    this->render.sprite->Lock();
  }

  if (this->render.action) {
    this->render.action->Unlock();
  }
  this->render.action = static_cast<CActRes*>(ResourceMgr::Instance().Load("cursors.act"));
  if (this->render.action) {
    this->render.action->Lock();
  }

  static_cast<CRenderObject*>(this)->SetAction(CURSOR_ACTION_WORLD_POINTER, 2, MT_LOOP);
}

// OFFSET: 0x00CA8630
// FUNCTION: fn_20990
CMousePointer::CMousePointer() {
  this->Initialize();
}

// OFFSET: 0x00CAF990
// FUNCTION: fn_21086
void CRenderObject::Reset() {
  this->placement.position.x = 0;
  this->placement.position.y = 0;
  this->placement.position.z = 0;
  this->render.animation = 0;
  this->render.previousAnimation = 0;
  this->render.lastSoundAnimation = 0;
  this->render.curMotion = 0;
  this->render.lastSoundMotion = 0;
  this->render.angle = 0;
  this->render.scale = 1;
  this->render.shadowScale = 1;
  this->render.motionType = 0;
  this->render.speed = 1;
  this->render.state = ST_STAND;
  this->render.visible = 1;
  this->render.enabled = 1;
  this->render.color = 0xFFFFFFFFu;
  this->render.flatDepth = 0;
  this->render.shadowVisible = 0;
  this->render.trackBounds = 0;
  this->render.isMotionFinished = 0;
  this->render.isMotionFreezed = 0;
  this->render.spriteOffsetX = 0;
  this->render.spriteAngle = 0;
  this->render.started = timeGetTime();
  this->render.isSingleColor = 0;
  this->render.isLieOnGround = 0;
  this->render.colorLocked = 0;
  this->render.overrideColor = 0xFFFF0000u;
  this->render.depthLayer = 0;
  this->render.bodyPalette = 0;
  this->render.distanceScale = 1;
  this->render.motionFinishThreshold = 1;
  this->render.motionSpeedScale = 1;
  this->render.isCharacter = 0;

  char spriteName[128];
  char actionName[128];
  std::sprintf(spriteName, "NPC\\%s.spr", g_session.GetJobName(46, -1));
  std::sprintf(actionName, "NPC\\%s.act", g_session.GetJobName(46, -1));

  if (this->render.sprite) {
    this->render.sprite->Unlock();
  }

  this->render.sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(spriteName));

  if (this->render.sprite) {
    this->render.sprite->Lock();
  }

  if (this->render.action) {
    this->render.action->Unlock();
  }

  this->render.action = static_cast<CActRes*>(ResourceMgr::Instance().Load(actionName));

  if (this->render.action) {
    this->render.action->Lock();
  }

  this->render.savedTintChannels.alpha = 0;
  this->render.savedTintChannels.red = 0;
  this->render.savedTintChannels.green = 0;
  this->render.savedTintChannels.blue = 0;
  this->render.frameSequenceActive = 0;
  this->render.animationSequenceActive = 0;
  this->render.timedSequenceActive = 0;
  this->render.sequenceInterval = 10;
  this->render.flagsResetPending = 1;
  this->render.blinkSkipped = 0;
  this->render.wavePhase = 0;
  this->render.trailPhase = 0;
  this->render.flags = 0;
  this->render.shrinkPhase = 0;
  this->render.growPhase = 0;
  this->render.outlineAlpha = 0;
  this->render.effectPhase = 0;
  this->render.tintPhase = 0;
  this->render.hoverAngle = 0;
  this->render.hoverHeight = 0;
  this->render.font = 0;
  this->render.sequenceMode = ACTOR_SEQUENCE_NONE;
  this->render.sequenceSpriteIndex = 0;
  this->render.sequenceReset = 0;
  this->render.accountId = 0;
  this->render.specialMotionLocked = 0;
  this->render.useGroundLighting = 1;
  this->instant.Clear();
  this->blendFlags = 0;
  this->hover.offset = 0;
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(tagRECT) == 0x10);
static_assert(offsetof(tagRECT, left) == 0x0);
static_assert(offsetof(tagRECT, top) == 0x4);
static_assert(offsetof(tagRECT, right) == 0x8);
static_assert(offsetof(tagRECT, bottom) == 0xC);
#endif

// OFFSET: 0x00CA93D0
// FUNCTION: fn_51765
void CGameActor::AddMoveDistance(const vector3d& previous, int unused) {
  const float deltaX = this->placement.position.x - previous.x;
  const float deltaZ = this->placement.position.z - previous.z;
  this->dist += SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
}

// OFFSET: 0x00CA9430
// FUNCTION: fn_51767
void CGameActor::AdjustDummyDirection(int& direction) {
  if (this->objectType == NPC_MOB_TYPE) {
    const int job = this->job;
    if ((job >= JT_S_DUMMY_100_SMALL && job <= JT_S_DUMMY_100_DORAMP) || (job >= JT_S_DUMMY_SMALL_R10 && job <= JT_S_DUMMY_LARGE_R30)) {
      direction += 4;
    }
  }
}

// OFFSET: 0x00CA9470
// FUNCTION: fn_52440
vector3d CRenderObject::GetVelocityTo(vector3d to, float speed) const {
  const float scale = speed / this->CalcDist(to.x, to.y, to.z);
  return vector3d{
    (to.x - this->placement.position.x) * scale, (to.y - this->placement.position.y) * scale, (to.z - this->placement.position.z) * scale};
}

// OFFSET: 0x00CA9530
// FUNCTION: fn_51769
void CGameActor::SetAccel(float value) {
  this->accel.x = ClientSine(static_cast<int>(this->render.angle)) * value;
  this->accel.z = ClientCosine(static_cast<int>(this->render.angle)) * -value;
}

// OFFSET: 0x00CA9580
// FUNCTION: fn_21007
float CRenderObject::Heading(float x, float z, float targetX, float targetZ) {
  const float deltaX = targetX - x;
  const float deltaZ = targetZ - z;
  float angle = (static_cast<float>(std::atan2(static_cast<double>(deltaX), static_cast<double>(-deltaZ))) / 3.141592f) * 180.0f;
  if (angle >= 360.0f) {
    angle -= 360.0f;
  }

  if (angle < 0.0f) {
    angle += 360.0f;
  }

  return angle;
}

// OFFSET: 0x00CA9610
// FUNCTION: fn_21008
void CRenderObject::Face(float x, float z) {
  const float deltaX = x - this->placement.position.x;
  const float deltaZ = z - this->placement.position.z;
  if (0.0f != deltaX || 0.0f != deltaZ) {
    float angle = (static_cast<float>(std::atan2(static_cast<double>(deltaX), static_cast<double>(-deltaZ))) / 3.141592f) * 180.0f;
    this->render.angle = angle;
    if (angle >= 360.0f) {
      angle -= 360.0f;
      this->render.angle = angle;
    }

    if (angle < 0.0f) {
      this->render.angle = angle + 360.0f;
    }
  }
}

// OFFSET: 0x00CA96C0
// FUNCTION: fn_21009
float CRenderObject::CalcDist(float x, float z) const {
  const float deltaX = x - this->placement.position.x;
  const float deltaZ = z - this->placement.position.z;
  return SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
}

// OFFSET: 0x00CA9700
// FUNCTION: fn_21010
float CRenderObject::CalcDist(float x, float y, float z) const {
  const float deltaX = x - this->placement.position.x;
  const float deltaZ = z - this->placement.position.z;
  const float deltaY = y - this->placement.position.y;
  const float horizontal = SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
  return SquareRoot(horizontal * horizontal + deltaY * deltaY);
}

// INLINED
static void GroundLightAt(const vector3d& position, float& red, float& green, float& blue) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  C3dGround15* ground = mode->scene->ground;
  if (ground->IsNewVer()) {
    int column;
    int row;
    mode->WorldCell(position.x, position.z, column, row);
    ground->Lighting(column, row, red, green, blue);
  }
}

// OFFSET: 0x00CA9770
// FUNCTION: fn_21011
bool CRenderObject::PrepareSprite(
  int unused, int layer, float scale, const SpriteFrameCell& cell, float x, float y, const float* position, float shift, float* bottomDepth,
  float* topDepth, const SpriteRleImage* image, SpriteQuad* quad, tagRECT* bounds, std::uint32_t* color, int offsetX, int offsetY, bool behind
) {
  const float depthBias = this->render.distanceScale * g_cameraScaleX;
  const float scaleY = scale * cell.scaleY * this->render.scale;
  const float scaleX = scale * cell.scaleX * this->render.scale;
  float top = static_cast<float>(static_cast<double>(cell.y + offsetY) * scaleY + y);
  float bottom = static_cast<float>(
    static_cast<double>((image->doubleHeight + 1) * image->height + cell.y + offsetY) * scaleY + y + 1.0
  );
  float left;
  float right;

  if (cell.mirrored & 1) {
    left = static_cast<float>(static_cast<double>((image->doubleWidth + 1) * image->width + cell.x + offsetX) * scaleX + x);
    right = static_cast<float>(static_cast<double>(offsetX + cell.x) * scaleX + x + 1.0);
    if (top >= static_cast<float>(g_renderer->viewport.height) || bottom <= 0.0f || right >= static_cast<float>(g_renderer->viewport.width) ||
        left <= 0.0f) {
      return false;
    }
  } else {
    left = static_cast<float>(static_cast<double>(cell.x + offsetX) * scaleX + x);
    right = static_cast<float>(static_cast<double>((image->doubleWidth + 1) * image->width + cell.x + offsetX) * scaleX + x + 1.0);
    if (top >= static_cast<float>(g_renderer->viewport.height) || bottom <= 0.0f || left >= static_cast<float>(g_renderer->viewport.width) ||
        right <= 0.0f) {
      return false;
    }
  }

  if ((this->render.flags & 0x80) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 0.0f;
    if (phase <= 18) {
      factor = g_sinTable[phase * 5] * 0.3f;
    } else if (phase <= 20) {
      factor = 0.3f;
    } else if (phase <= 23) {
      factor = static_cast<float>(23 - phase) * 0.1f;
    }
    factor *= bottom - top;
    top -= factor;
    bottom -= factor;
  }

  if ((this->render.flags & 0x20) != 0) {
    const short phase = this->render.effectPhase;
    float factor = 1.0f;
    if (phase <= 3) {
      factor = (100.0f - static_cast<float>(phase) * 20.0f) * 0.01f;
    } else if (phase <= 33) {
      int remainder = std::rand() % 6;
      if (remainder < 0) {
        remainder = 0;
      }
      factor = 0.4f - static_cast<float>(remainder) * 0.01f;
    }
    top += (bottom - top) * (1.0f - factor);
  }

  if (this->render.flatDepth != 0) {
    *bottomDepth = (static_cast<float>(unused) * g_cameraScaleY + 0.1f - g_cameraScaleY * 20.0f) +
                   static_cast<float>(this->render.depthLayer) * g_cameraScaleY;
    *topDepth = (static_cast<float>(unused) * g_cameraScaleY + 0.1f - g_cameraScaleY * 20.0f) +
                static_cast<float>(this->render.depthLayer) * g_cameraScaleY;
  } else {
    const float height = bottom - y;
    const float rise = top - y;
    if (this->render.isLieOnGround) {
      *bottomDepth = 1.0f / (position[2] - height * g_cotangent) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
      *topDepth = 1.0f / (position[2] - rise * g_cotangent) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
    } else if (behind) {
      *bottomDepth = 1.0f / (height * 0.06f + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
      *topDepth = 1.0f / (rise * 0.06f + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
    } else {
      *bottomDepth = 1.0f / (height * g_tangent + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
      *topDepth = 1.0f / (rise * g_tangent + position[2]) + static_cast<float>(this->render.depthLayer + 3 + layer) * g_cameraScaleY + depthBias;
    }
  }

  quad->left = left + shift;
  quad->top = top;
  quad->bottom = bottom;
  quad->right = right + shift;
  quad->bottomRhw = *bottomDepth;
  quad->topRhw = *topDepth;
  quad->angle = static_cast<float>(cell.rotation + this->render.spriteAngle);
  bounds->left = static_cast<int>(left);
  bounds->top = static_cast<int>(top);
  bounds->right = static_cast<int>(right);
  bounds->bottom = static_cast<int>(bottom);

  float lightRed = 1.0f;
  float lightGreen = 1.0f;
  float lightBlue = 1.0f;
  if (this->render.useGroundLighting == 1 && g_serviceOptions.Get(TT_LIGHTMAP_ON_OFF)) {
    GroundLightAt(this->placement.position, lightRed, lightGreen, lightBlue);
  }

  const float alpha = static_cast<float>(this->render.colorChannels.alpha);
  const float red = static_cast<float>(this->render.colorChannels.red) * lightRed;
  const float green = static_cast<float>(this->render.colorChannels.green) * lightGreen;
  const float blue = static_cast<float>(this->render.colorChannels.blue) * lightBlue;
  if (this->render.isSingleColor && this->render.overrideColor != 0xFFFF0000) {
    *color = this->render.overrideColor;
  } else {
    SpriteColor* channels = reinterpret_cast<SpriteColor*>(color);
    channels->alpha = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.alpha) * alpha) / 255.0f);
    channels->red = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.red) * red) / 255.0f);
    channels->green = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.green) * green) / 255.0f);
    channels->blue = static_cast<std::uint8_t>((static_cast<float>(cell.colorChannels.blue) * blue) / 255.0f);
  }
  quad->color = *color;

  if ((this->render.flags & 0x40) != 0) {
    const short phase = this->render.effectPhase;
    if (phase <= 36) {
      float angle = 180.0f - g_sinTable[90 + phase * 5] * 180.0f;
      quad->angle = angle;
      if (angle >= 360.0f) {
        quad->angle = angle - 360.0f;
        return true;
      }
    } else {
      quad->angle = 0.0f;
    }
  }

  return true;
}

// OFFSET: 0x00CAD9E0
// FUNCTION: fn_21057
bool CRenderObject::GetTargetPos(std::uint32_t targetAid, vector3d& targetPos) const {
  const CGameMode* mode = g_modeMgr.GetGameMode();
  bool found = true;

  if (targetAid == g_session.m_aid) {
    const vector3d& playerPos = mode->scene->player->placement.position;
    targetPos = playerPos;
  } else if (const CRenderObject* actor = mode->scene->GetGameActorByAID(targetAid)) {
    targetPos = actor->placement.position;
  } else {
    found = false;
    const vector3d& playerPos = mode->scene->player->placement.position;
    const vector3d& position = this->placement.position;
    const vector3d delta = {playerPos.x - position.x, playerPos.y - position.y, playerPos.z - position.z};
    targetPos = vector3d{position.x - delta.x, position.y - delta.y, position.z - delta.z};
  }

  return found;
}

// OFFSET: 0x00CAFD30
// FUNCTION: fn_21088
bool CMousePointer::OnProcess() {
  const float frame = this->GetElapsedFrames();
  this->render.previousAnimation = this->render.animation;
  this->render.curMotion = static_cast<int>(frame / this->render.speed) % this->render.action->FrameCount(this->render.animation);
  if (this->m_remainingFrames != 0) {
    if (--this->m_remainingFrames == 0) {
      this->render.visible = 0;
    }
  }
  return true;
}

// OFFSET: 0x00CBF860
// FUNCTION: fn_21114
void CMousePointer::SendMsg(CGameObject*, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t, std::int64_t, std::int64_t, std::int64_t) {
  if (message != 1) {
    if (message == 2) {
      if (b != 0) {
        this->m_remainingFrames = static_cast<int>(b);
      } else {
        this->render.visible = 0;
      }
    }
  } else {
    const float* const position = reinterpret_cast<const float*>(b);
    this->placement.position.x = position[0];
    this->placement.position.z = position[1];
    CGameMode* mode = g_modeMgr.GetGameMode();
    this->placement.position.y = mode->scene->terrain->Height(this->placement.position.x, this->placement.position.z);
    this->render.visible = 1;
    this->m_remainingFrames = 0;
    if (c != 0) {
      this->render.color = 0xFFFF0000;
    } else {
      this->render.color = 0xFFFFFFFF;
    }
  }
}

// OFFSET: 0x00CA8C40
// FUNCTION: fn_20993
CAbleToMakeEffect::~CAbleToMakeEffect() {
  if (!this->effectList.empty()) {
    for (std::list<CRagEffect*>::iterator it = this->effectList.begin(); it != this->effectList.end(); ++it) {
      if (*it) {
        CRagEffect* effect = *it;
        effect->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
      }
    }
    this->effectList.erase(this->effectList.begin(), this->effectList.end());
  }
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
}

// OFFSET: 0x00CAF170
// FUNCTION: fn_51884
void CAbleToMakeEffect::ReleaseEffects() {
  if (!this->effectList.empty()) {
    for (std::list<CRagEffect*>::iterator it = this->effectList.begin(); it != this->effectList.end(); ++it) {
      if (*it) {
        (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0);
      }
    }
    this->effectList.erase(this->effectList.begin(), this->effectList.end());
  }
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
}

// OFFSET: 0x00CAFC60
// FUNCTION: fn_51968
void CAbleToMakeEffect::ResetEffect(int id, bool launch, short red, short green, short blue, int destinationBlend) {
  while (this->HasId(id)) {
    this->SendMsg(nullptr, AM_DELETE_EFFECT, id, 0, 0, 0, 0, 0);
  }

  if (launch) {
    CEffectMgr* effects = g_effectMgr;
    CEffect* effect = effects->Spawn(this->render.accountId, id, vector3d(this->placement.position), 0, -1, 0, 0);
    if (effect) {
      effect->SetColor(red, green, blue);
      effect->SetDestinationBlend(destinationBlend);
    }
  }
}

// OFFSET: 0x00CAF4B0
// FUNCTION: fn_21083
void CAbleToMakeEffect::ResetEffectState() {
  this->launchEffectId = -1;
  this->launchSkillLevel = 0;
  this->effectLaunched = 0;
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
  this->hover.translucentOther[0] = 0;
}

// OFFSET: 0x00CADC40
// FUNCTION: fn_21064
bool CAbleToMakeEffect::Contains(const CRagEffect* effect) const {
  if (this->effectList.size() != 0) {
    for (const CRagEffect* current : this->effectList) {
      if (current == effect) {
        return true;
      }
    }
  }

  return false;
}

// OFFSET: 0x00CADC20
// FUNCTION: fn_21063
bool CRenderObject::EffectVisible() const {
  return this->render.visible != 0 && this->render.enabled != 0;
}

// OFFSET: 0x00CB4030
// FUNCTION: fn_51991
CRagEffect* CAbleToMakeEffect::FindEffect(int id) const {
  for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
    if (*it && (*it)->type == id) {
      return *it;
    }
  }

  return nullptr;
}

namespace {
  // INLINED
  void RecordLaunch(int effectId) {
    std::uint32_t recent[32];
    recent[0] = effectId;
    std::memcpy(recent + 1, g_launchInfo, 31);
    std::memcpy(g_launchInfo, recent, 8 * sizeof(recent[0]));
  }
}

// OFFSET: 0x00CAA740
// FUNCTION: fn_49053
CRagEffect* CAbleToMakeEffect::CreateEffect(int effectId) {
  switch (effectId) {
  case EF_ROLLINGCAST:
    return new CRollingCutterRagEffect();
  case EF_KR_CHOP_CHOP_WHIRLWIND:
    return new CWhirlwindEffect();
  default:
    return new CRagEffect();
  }
}

// OFFSET: 0x00CADD60
// FUNCTION: fn_21069
CRagEffect* CAbleToMakeEffect::LaunchEffect(int effectId, vector3d deltaPos, float rotation) {
  if (effectId == EF_POISONREACT2) {
    this->effectLaunched = 1;
  } else if (effectId < 0) {
    return nullptr;
  } else if (effectId > kEffectIdLimit) {
    return nullptr;
  }

  RecordLaunch(effectId);

  CRagEffect* effect = this->CreateEffect(effectId);
  if (!effect) {
    return nullptr;
  }

  bool force = false;
  g_session.m_hotkeyScript->Call("IsForceRenderEffect", "d>b", effectId, &force);
  effect->forceRender = force;

  const int degrees = static_cast<int>(rotation);
  const float sine = ClientSine(degrees);
  const float cosine = ClientCosine(degrees);
  const float x = deltaPos.x * cosine - deltaPos.z * sine;
  const float z = deltaPos.z * cosine + deltaPos.x * sine;
  deltaPos.x = x;
  deltaPos.z = z;

  if (effectId == EF_MAKEBLUR && this->render.isCharacter == 0) {
    return nullptr;
  }

  if (!this) {
    return nullptr;
  }

  effect->Init(this, effectId, deltaPos);
  CGameMode* mode = g_modeMgr.GetGameMode();
  mode->scene->objects.push_back(effect);
  this->effectList.push_back(effect);
  return effect;
}

// OFFSET: 0x00CAE0F0
// FUNCTION: fn_21070
CRagEffect* CAbleToMakeEffect::LaunchEffect(int effectId, int duration) {
  CRagEffect* effect = this->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  if (effect) {
    effect->SendMsg(nullptr, AM_SET_DURATION, duration, 0, 0);
  }

  return effect;
}

// OFFSET: 0x00CAE160
// FUNCTION: fn_21071
CRagEffect* CAbleToMakeEffect::LaunchTaggedEffect(int effectId, std::uint32_t tag) {
  CRagEffect* effect = this->LaunchEffect(effectId, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
  if (effect) {
    effect->tag = tag;
  }

  return effect;
}

// OFFSET: 0x00CB1930
// FUNCTION: fn_21099
void CGameActor::ProcessDamageMessages() {
  for (auto it = this->willBeAttackedList.begin(); it != this->willBeAttackedList.end();) {
    if (timeGetTime() >= it->time) {
      ActorDamageMessage& message = *it;
      if (message.damage > 0) {
        char partyNotice[500];
        char notice[500];
        notice[0] = '\0';
        partyNotice[0] = '\0';
        const std::uint32_t targetAid = message.targetAid;
        const std::uint32_t attackerAid = message.attackerAid;

        std::string targetName = g_modeMgr.GetGameMode()->ActorName(targetAid);
        std::string attackerName = g_modeMgr.GetGameMode()->ActorName(attackerAid);

        std::size_t position = targetName.find('#');
        if (position != std::string::npos) {
          targetName.resize(position);
        }

        position = attackerName.find('#');
        if (position != std::string::npos) {
          attackerName.resize(position);
        }

        if (targetName.empty()) {
          const CActorNameCard& card = g_modeMgr.GetGameMode()->LookupNameCard(targetAid);
          targetName.assign(card.displayName.empty() ? std::string(LookupMessage(MSI_WHO_IS)) : card.displayName);
        }

        if (attackerName.empty()) {
          const CActorNameCard& card = g_modeMgr.GetGameMode()->LookupNameCard(attackerAid);
          attackerName.assign(card.displayName.empty() ? std::string(LookupMessage(MSI_WHO_IS)) : card.displayName);
        }

        if (g_session.IsPlayerJob(this->GetEffectiveJob(-1))) {
          if (g_session.m_aid == targetAid) {
            std::sprintf(notice, LookupMessage(MSI_I_RECEIVED_DAMAGE), attackerName.c_str(), message.damage);
          } else if (g_session.IsPartyMember(targetAid, true)) {
            std::sprintf(partyNotice, LookupMessage(MSI_PARTY_RECEIVED_DAMAGE), targetName.c_str(), attackerName.c_str(), message.damage);
          }
        } else {
          if (g_session.m_aid == attackerAid) {
            std::sprintf(notice, LookupMessage(MSI_I_GAVE_DAMAGE), targetName.c_str(), message.damage);
          } else if (g_session.IsPartyMember(attackerAid, true)) {
            std::sprintf(partyNotice, LookupMessage(MSI_PARTY_GAVE_DAMAGE), attackerName.c_str(), targetName.c_str(), message.damage);
          }
        }

        if (std::strlen(notice) != 0) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(notice), 0xFFFF, CHAT_MESSAGE_COMBAT, 0, 0);
        }

        if (std::strlen(partyNotice) != 0) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(partyNotice), 0xC8C8FF, CHAT_MESSAGE_PARTY_COMBAT, 0, 0);
        }
      }

      this->SendMsg(nullptr, message.action, reinterpret_cast<int>(&message.targetAid), 0, 0, 0, 0, 0);
      it = this->willBeAttackedList.erase(it);
    } else {
      ++it;
    }
  }
}

// OFFSET: 0x00CB2040
// FUNCTION: fn_21100
void CGameActor::RegisterPos() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  int column;
  int row;
  mode->WorldCell(this->placement.position.x, this->placement.position.z, column, row);
  mode->SendMsg(MM_ADDREGISTERPOS, this->render.accountId, column, row, 0);
}

// OFFSET: 0x00CB0500
// FUNCTION: fn_21094
void CRenderObject::ProcessMotion() {
  const int direction = this->Get8Dir(this->render.angle);
  this->render.previousAnimation = this->render.animation + direction;
  g_modeMgr.GetGameMode();
  const float frame = this->GetElapsedFrames();
  CActRes* action = this->render.action;
  if (this->render.state == ST_AB_SPECIAL) {
    action = static_cast<CActRes*>(ResourceMgr::Instance().Load("인간족\\몸통\\여\\아크비숍_여2.Act"));
  }
  if (action == nullptr) {
    return;
  }

  if (this->render.animationSequenceActive != 0) {
    this->render.sequenceAnimation = this->render.sequenceAnimations[this->render.sequenceIndex];
    this->render.sequenceFrame = this->render.sequenceFrames[this->render.sequenceIndex];
    if (this->render.sequenceFinished != 0) {
      this->render.animation = this->render.sequenceAnimations[4];
      this->render.previousAnimation = this->render.sequenceAnimations[4] + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrames[4];
      if (this->render.sequenceDeadline <= 0) {
        this->render.animationSequenceActive = 0;
        this->render.motionType = MT_ONETIME;
      }
    } else {
      this->render.animation = this->render.sequenceAnimation;
      this->render.previousAnimation = this->render.sequenceAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrame;
    }
    if (this->render.sequenceTimed == 0) {
      return;
    }
    if (timeGetTime() >= this->render.sequenceDeadline) {
      this->render.animationSequenceActive = 0;
      this->render.sequenceDeadline = 0;
      this->render.motionType = MT_ONETIME;
      this->render.isMotionFinished = true;
    }
    if (this->render.sequenceFinished == 0 && this->render.sequenceTick % this->render.sequenceInterval == 0) {
      ++this->render.sequenceIndex;
    }
    if (this->render.sequenceIndex > this->render.sequenceLast) {
      if (this->render.sequenceLoop != 0) {

        ++this->render.sequenceTick;
        this->render.sequenceIndex = 0;
        return;
      } else {
        this->render.sequenceIndex = this->render.sequenceLast;
        this->render.sequenceFinished = 1;
      }
    }
    ++this->render.sequenceTick;
  } else if (this->render.timedSequenceActive != 0) {
    if (this->render.sequenceFinished != 0) {
      this->render.animation = this->render.sequenceFinishAnimation;
      this->render.previousAnimation = this->render.sequenceFinishAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFinishFrame;
      if (this->render.sequenceDeadline <= 0) {
        this->render.frameSequenceActive = 0;
        this->render.motionType = MT_ONETIME;
      }
    } else {
      this->render.animation = this->render.sequenceAnimation;
      this->render.previousAnimation = this->render.sequenceAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrame;
    }
    if (this->render.sequenceTimed == 0) {
      return;
    }
    if (timeGetTime() >= this->render.sequenceDeadline) {
      this->render.frameSequenceActive = 0;
      this->render.sequenceDeadline = 0;
      this->render.motionType = MT_ONETIME;
      this->render.isMotionFinished = true;
    }
    if (this->render.sequenceFinished == 0) {
      if (this->render.sequenceMode == ACTOR_SEQUENCE_REVERSE) {
        this->render.sequenceFrame =
          static_cast<unsigned char>(~static_cast<int>(frame * -2.0f / this->render.speed) - this->render.sequenceLast);
      } else {
        this->render.sequenceFrame = static_cast<unsigned char>((frame + frame) / this->render.speed);
      }
    }
    if (this->render.sequenceFrame > this->render.sequenceLast) {
      if (this->render.sequenceMode == ACTOR_SEQUENCE_PLAY_THEN_REVERSE) {
        ++this->render.sequenceTick;
        this->render.sequenceMode = ACTOR_SEQUENCE_REVERSE;
        this->render.sequenceFrame = 0;
        return;
      }
      this->render.sequenceMode = ACTOR_SEQUENCE_NONE;
      this->render.sequenceFrame = this->render.sequenceLast;
      this->render.sequenceFinished = 1;
    }
    ++this->render.sequenceTick;
  } else if (this->render.frameSequenceActive != 0) {
    if (this->render.sequenceFinished != 0) {
      this->render.animation = this->render.sequenceFinishAnimation;
      this->render.previousAnimation = this->render.sequenceFinishAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFinishFrame;
      if (this->render.sequenceDeadline <= 0) {
        this->render.frameSequenceActive = 0;
        this->render.motionType = MT_ONETIME;
      }
    } else {
      this->render.animation = this->render.sequenceAnimation;
      this->render.previousAnimation = this->render.sequenceAnimation + this->Get8Dir(this->render.angle);
      this->render.curMotion = this->render.sequenceFrame;
    }
    if (this->render.sequenceTimed == 0) {
      return;
    }
    if (timeGetTime() >= this->render.sequenceDeadline) {
      this->render.frameSequenceActive = 0;
      this->render.sequenceDeadline = 0;
      this->render.motionType = MT_ONETIME;
      this->render.isMotionFinished = true;
    }
    if (this->render.sequenceFinished == 0 && this->render.sequenceTick % this->render.sequenceInterval == 0) {
      if (this->render.sequenceLoop != 0 && this->render.sequenceFinishAnimation == 0 && this->render.sequenceFinishFrame != 0) {
        --this->render.sequenceFrame;
        this->render.sequenceFinishFrame = 0;
      } else {
        ++this->render.sequenceFrame;
      }
    }
    if (this->render.sequenceFrame > this->render.sequenceLast) {
      if (this->render.sequenceLoop != 0) {
        if (this->render.sequenceFinishAnimation == 0) {
          this->render.sequenceFrame = this->render.sequenceIndex + 1;
          this->render.sequenceFinishFrame = 1;
          ++this->render.sequenceTick;
          return;
        } else {
          this->render.sequenceFrame = this->render.sequenceIndex;
        }
      } else {
        this->render.sequenceFinished = 1;
        this->render.sequenceFrame = this->render.sequenceLast;
      }
    }
    ++this->render.sequenceTick;
  } else {
    if (this->render.isMotionFinished || this->render.isMotionFreezed) {
      const int last = action->FrameCount(this->render.previousAnimation) - 1;
      if (this->render.curMotion > last) {
        this->render.curMotion = last;
      }
      return;
    }

    int count;
    int motion;
    float progress;
    switch (this->render.motionType) {
      case MT_LOOP:
        this->render.curMotion =
          static_cast<int>(frame / this->render.speed) % action->FrameCount(this->render.previousAnimation);
        return;
      case MT_ONETIME:
        count = action->FrameCount(this->render.previousAnimation);
        progress = frame / this->render.speed;
        motion = static_cast<int>(progress);
        break;
      case MT_STATIC: {
        if (this->render.state != ST_ATTACK) {
          return;
        }
        count = action->FrameCount(this->render.previousAnimation);
        float elapsed = frame;
        motion = static_cast<int>(frame / this->render.speed);
        if (motion == 2 || motion == 3) {
          elapsed = this->render.speed * g_effectIconRadius;
          motion = 4;
        }
        progress = elapsed / this->render.speed;
        break;
      }
      default:
        return;
    }

    this->render.curMotion = motion % count;
    progress /= static_cast<float>(count);
    if (progress >= g_projectionDepthNumerator) {
      this->render.curMotion = count - 1;
      if (progress >= this->render.motionFinishThreshold) {
        this->render.isMotionFinished = true;
      }
    }
  }
}

// OFFSET: 0x00CB0FD0
// FUNCTION: fn_21097
bool CGameActor::ProcessState() {
  if (this->freezeEndTick > 0 && timeGetTime() > this->freezeEndTick) {
    this->render.isMotionFreezed = false;
    this->freezeEndTick = 0;
  }

  if (this->vanishTime > 0) {
    if (timeGetTime() > this->vanishTime) {
      return false;
    }
    const unsigned int alpha = (this->vanishTime - timeGetTime()) >> 1;
    this->render.colorChannels.alpha = alpha > 255 ? 255 : static_cast<unsigned char>(alpha);
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  CWorld* world = mode->scene;
  const std::uint32_t serverTime = g_session.GetServerTime();
  int moved = 0;

  switch (this->render.state) {
  case ST_AUTOCOUNTER:
    if (this->isCounter == 0) {
      this->isCounter = 1;
      if (g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) != 0) {
        if (g_session.IsJobWeaponAllowed(this->GetEffectiveJob(-1), this->sex, this->GetWeapon())) {
          this->SetAction(SPRITE_ACTION_ATTACK2, 4, MT_ONETIME);
        } else {
          this->SetAction(SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
        }
      } else {
        this->SetAction(MONSTER_SPRITE_ACTION_ATTACK, 4, MT_ONETIME);
      }
      this->render.isMotionFreezed = true;
    }
    if (timeGetTime() >= this->skillRechargeEndTick) {
      this->isCounter = 0;
      this->render.isMotionFreezed = false;
      this->SetState(ST_STAND, 1);
      this->SendMsg(nullptr, AM_DELETE_SKILL_RECHARGEGAGE, 0, 0, 0, 0, 0, 0);
    }
    this->ProcessMotion();
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_STAND:
    if (this->render.motionType == MT_ONETIME && this->render.isMotionFinished) {
      this->SetState(ST_STAND, 1);
    } else if (this->objectType == NPC_PET_TYPE && this->render.accountId == g_session.petGid && this->petEmotionStartTick > 0 &&
               timeGetTime() > this->petEmotionStartTick + 3000) {
      if (rand() % 100 < 25) {
        const int hungry = g_session.GetPetHungryState(g_session.petHunger);
        const int friendly = g_session.GetPetFriendlyState(g_session.m_petFriendly);
        const int action = g_session.GetPetActionNumber(hungry, friendly, 4);
        const int emotion = g_session.GetPetEmotionNumber(g_session.petJob, 4, hungry);
        mode->SendMsg(MM_PET_ACT, emotion, 0, 0, 0);
        mode->SendMsg(MM_PET_ACT, action, 0, 0, 0);
      }
      this->petEmotionStartTick = 0;
    }
    this->ProcessMotion();
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_MOVE:
    if (this->route.Empty()) {
      break;
    } else {
      const vector3d old = this->placement.position;
      const int previousIndex = this->pathStartCell;
      std::uint32_t nextTick;
      float cellX;
      float cellY;
      this->pathStartCell = this->route.NextPoint(serverTime, &nextTick, &cellX, &cellY);
      float destX;
      float destZ;
      mode->CellCenter(static_cast<int>(cellX), static_cast<int>(cellY), destX, destZ);
      int dtNext = static_cast<int>(nextTick) - static_cast<int>(this->lastServerTime);
      int dtNow = static_cast<int>(serverTime) - static_cast<int>(this->lastServerTime);
      if (dtNext < 0) {
        dtNext = 0;
      }
      if (dtNow < 0) {
        dtNow = 0;
      }
      if (dtNext > 0 && dtNow > 0) {
        moved = 1;
        const float ratio = static_cast<float>(dtNow) / static_cast<float>(dtNext);
        this->placement.position.x = (destX - old.x) * ratio + old.x;
        this->placement.position.z = (destZ - old.z) * ratio + old.z;
      }
      if (this->isNeverAnimation == 0) {
        float angle;
        if (old.x == this->placement.position.x && old.z == this->placement.position.z) {
          angle = this->render.angle;
        } else {
          angle = (static_cast<float>(std::atan2(static_cast<double>(this->placement.position.x - old.x),
                                                 static_cast<double>(-(this->placement.position.z - old.z)))) /
                   3.141592f) *
                  g_angleDivisor;
          if (angle >= 360.0f) {
            angle -= 360.0f;
          }
          if (angle < 0.0f) {
            angle += 360.0f;
          }
          this->render.angle = angle;
        }
        this->render.previousAnimation = this->Get8Dir(angle) + this->render.animation;
      }
      float squared = (this->placement.position.x - old.x) * (this->placement.position.x - old.x);
      squared += (this->placement.position.z - old.z) * (this->placement.position.z - old.z);
      this->dist += SquareRoot(squared);
      if (this->isNeverAnimation == 0) {
        this->ProcessMotionWithDist();
      }
      if (this->pathStartCell != -1 || serverTime < nextTick) {
        if (previousIndex != this->pathStartCell) {
          std::int32_t pointX = 0;
          std::int32_t pointY = 0;
          if (this->route.Point(previousIndex, &pointX, &pointY)) {
            float notifyX = 0.0f;
            float notifyZ = 0.0f;
            mode->CellCenter(pointX, pointY, notifyX, notifyZ);
            this->NotifyCellMove(&notifyX, &notifyZ);
          }
        }
        break;
      }
      this->placement.position.x = destX;
      this->placement.position.z = destZ;
      this->NotifyCellMove(&this->placement.position.x, &this->placement.position.z);
      this->SetState(ST_STAND, 1);
      this->isNeverAnimation = 0;
      this->render.isMotionFreezed = false;
      if (this->isAsuraAttack != 0) {
        this->isAsuraAttack = 0;
        this->SetFrameSequence(0x60, 2, 2, 0x60, 2, 1, 3000, 0);
      }
      mode->SetFollowTicks(0, 0);
      moved = 1;
      break;
    }

  case ST_ATTACK:
  case ST_ATTACK2:
  case ST_THROW:
  case ST_UNKNOWN_52:
  case ST_UNKNOWN_53:
  case ST_UNKNOWN_54:
  case ST_UNKNOWN_56:
  case ST_UNKNOWN_57:
  case ST_UNKNOWN_58:
  case ST_UNKNOWN_59:
    this->ProcessMotion();
    if (this->render.isMotionFinished) {
      this->SetState(ST_STAND, 1);
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_BEGIN_SKILL:
    this->isCounter = 0;
    this->ProcessMotion();
    {
      const int frames = static_cast<int>(this->GetElapsedFrames());
      if (this->hitTargetAid != 0) {
        if (frames % 34 == 0) {
          CRenderObject* target = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(this->hitTargetAid);
          if (target != nullptr) {
            this->Face(target->placement.position.x, target->placement.position.z);
          }
        }
      }
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_PICKUP:
  case ST_SKILL:
  case ST_AB_SPECIAL:
    this->isCounter = 0;
    this->ProcessMotion();
    if (this->render.isMotionFinished) {
      this->SetState(ST_STAND, 1);
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_DAMAGE:
    this->isCounter = 0;
    this->ProcessMotion();
    {
      const vector3d old = this->placement.position;
      const float deltaX = this->damageDest.x - this->placement.position.x;
      const float deltaZ = this->damageDest.z - this->placement.position.z;
      const unsigned int remaining = this->render.motionStartTime - timeGetTime() + 200;
      const unsigned int elapsed = timeGetTime() - this->lastProcessStateTime;
      if (remaining != 0) {
        moved = 1;
        this->placement.position.x = deltaX * static_cast<float>(elapsed) / static_cast<float>(remaining) + old.x;
        this->placement.position.z = deltaZ * static_cast<float>(elapsed) / static_cast<float>(remaining) + old.z;
      }
      if (this->render.isMotionFinished) {
        this->placement.position.x = this->damageDest.x;
        this->placement.position.z = this->damageDest.z;
        moved = 1;
        this->SetState(ST_STAND, 1);
      }
    }
    break;

  case ST_DEAD:
    this->render.frameSequenceActive = 0;
    this->render.animationSequenceActive = 0;
    this->render.timedSequenceActive = 0;
    this->render.isMotionFreezed = false;
    this->isCounter = 0;
    this->ProcessMotion();
    if (this->render.isMotionFinished && this->willBeAttackedList.size() == 0) {
      mode->SendMsg(MM_DELETEREGISTERPOS, static_cast<int>(this->render.accountId), 0, 0, 0);
      const int job = this->GetEffectiveJob(-1);
      if ((job > JT_MAX_BASIC && job < JT_MON_BEGIN) || g_session.IsMonsterClass(job) || this->objectType == NPC_MERSOL_TYPE ||
          g_session.IsCompanionJob(job)) {
        this->MakeCorpse();
        return false;
      }
    }
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  case ST_SLEEP:
  case ST_DANCE:
  case ST_SING:
  case ST_READYSHOT:
  case ST_READYJUMP:
  case ST_LANDJUMP:
  case ST_R_STORM:
  case ST_R_DOWN:
  case ST_R_TURN:
  case ST_R_COUNTER:
  case ST_R_DODGE:
  case ST_A_COUNTER:
  case ST_A_JUMPKICK:
  case ST_THROW2:
  case ST_A_STORM:
  case ST_A_DOWN:
  case ST_A_TURN:
  case ST_SG_DOWN:
  case ST_SG_TURN:
  case ST_NINJASKILL1:
  case ST_NINJASKILL2:
  case ST_NINJAREADY:
  case ST_GUNSKILL1:
  case ST_GUNSKILL2:
  case ST_GUNSKILL3:
  case ST_GUNREADY:
  case ST_GUNREADY2:
  case ST_MADOSKILL:
  case ST_MADOSKILL2:
  case ST_SU_STOOP:
  case ST_SU_HIDE:
  case ST_SU_SCRATCH:
  case ST_SU_BEGIN_SKILL:
  case ST_SJ_FLASHKICK:
  case ST_UNKNOWN_55:
    this->isCounter = 0;
    this->ProcessMotion();
    this->lastProcessStateTime = timeGetTime();
    this->lastServerTime = serverTime;
    return true;

  default:
    break;
  }

  this->lastProcessStateTime = timeGetTime();
  this->lastServerTime = serverTime;
  if (moved != 0) {
    this->placement.position.y = world->terrain->Height(this->placement.position.x, this->placement.position.z);
    const vector3d& delta = this->positionDelta;
    this->placement.position += delta;
  }
  return true;
}

// OFFSET: 0x00CA82E0
// FUNCTION: fn_20987
CAbleToMakeEffect::CAbleToMakeEffect() {
  this->launchEffectId = -1;
  this->launchSkillLevel = 0;
  this->effectLaunched = 0;
  this->firstEffect = nullptr;
  this->secondEffect = nullptr;
  this->hover.translucentOther[0] = 0;
}

// OFFSET: 0x00CA83A0
// FUNCTION: fn_20988
CGameActor::CGameActor()
    : accel{0.0f, 0.0f, 0.0f}, damageNumberCount(0), lastDamage(0), homunMsg(), homunResMsg(), merMsg(), merResMsg(),
      positionDelta{0.0f, 0.0f, 0.0f}, shapeShift(0), savedShapeShift(0) {
  this->ResetState();
}

// OFFSET: 0x00CAF4F0
// FUNCTION: fn_21084
void CGameActor::ResetState() {
  this->statusEffects[11] = 0;
  this->statusEffects[2] = 0;
  this->statusEffects[3] = 0;
  this->statusEffects[1] = 0;
  this->statusEffects[0] = 0;
  this->statusEffects[6] = 0;
  this->statusEffects[4] = 0;
  this->statusEffects[5] = 0;
  this->statusEffects[9] = 0;
  this->statusEffects[7] = 0;
  this->statusEffects[8] = 0;
  this->statusEffects[10] = 0;
  this->statusEffects[12] = 0;
  this->placement.position = vector3d{0.0f, 0.0f, 0.0f};
  this->render.angle = 0.0f;
  this->render.animation = 0;
  this->render.previousAnimation = 0;
  this->render.curMotion = 0;
  this->render.state = ST_STAND;
  this->render.motionType = 0;
  this->render.speed = 1.0f;
  this->render.shadowVisible = 1;
  this->accel = vector3d{0.0f, 0.0f, 0.0f};
  this->dist = 0;
  this->render.accountId = INVALID_AID;
  this->lastServerTime = g_session.GetServerTime();
  this->lastProcessStateTime = timeGetTime();
  this->render.screenX = 0;
  this->render.screenY = 0;
  for (int i = 0; i < 4; ++i) {
    this->actorWindows[i] = 0;
  }
  this->chatWidth = 0;
  this->nameWidth = 0;
  this->render.isMotionFinished = false;
  this->hitTargetAid = 0;
  this->attackMotion = -1.0f;
  this->pathStartCell = -1;
  this->render.trackBounds = 1;
  this->render.motionStartTime = timeGetTime();
  this->petEmotionStartTick = 0;
  this->skillRechargeEndTick = timeGetTime() - 5000;
  this->skillRechargeStartTick = timeGetTime() - 10000;
  this->effectLaunchCnt = 3600;
  this->render.color = 0xFFFFFFFF;
  this->render.visible = 1;
  this->render.flatDepth = 0;
  this->willBeDead = 0;
  this->bodyState = OPT1_NONE;
  this->stateFlags = 0;
  this->SetRiding(false);
  this->healthState = OPT2_NONE;
  this->pkModeOrPetPerformance = 0;
  this->vanishTime = 0;
  this->auraLevel = 0;
  this->hasLevelAura = 0;
  this->characterLevel = 0;
  this->isCounter = 0;
  this->isTrickDead = 0;
  this->isPlayHitWave = 0;
  std::memset(this->hitWaveName, 0, sizeof(this->hitWaveName));
  this->guildId = 0;
  this->freezeEndTick = 0;
  this->actorType = GRANNY_ACTOR_DEFAULT;
  this->sceneNameWindow = nullptr;
  this->actorTitleWindow = nullptr;
  this->isNeverAnimation = 0;
  this->isAsuraAttack = 0;
  this->isBladeStop = 0;
  this->homunAI = nullptr;
  this->merAI = nullptr;
  this->objectType = PACKET_OBJECT_UNKNOWN_4;
  this->actorWindows[4] = 0;
  for (int index = 0; index < 3; ++index) {
    this->transformJobs[index] = -1;
  }
  this->monsterTransformJob = -1;
  this->transformPriority = 0;
  this->charmType = 0;
  this->charmCount = 0;
  for (int index = 0; index < 5; ++index) {
    this->tetraBalls[index] = 0;
  }
  this->destinationCellX = 0;
  this->hasHp = 0;
  this->cartType = 0;
  this->hpGaugeWindow = nullptr;
  this->isBoss = 0;
  this->isClanMember = 0;
  this->clanId = 0;
  this->mountedState = 0;
  this->storedActorEntry = 0;
  this->modelReady = false;
  this->ownerAid = 0;
  this->firstFollowerEffect = nullptr;
  this->secondFollowerEffect = nullptr;

  this->maximumValue = 0;
}

// OFFSET: 0x00CAFF00
// FUNCTION: fn_21091
void CGameActor::UpdateGaugePositions() {
  // GLOBAL: gl_24991
  static float s_gaugeOffsetY = static_cast<float>(ScaleByScreenHeight(81));

  if (this->actorWindows[0] != 0) {
    if (timeGetTime() < this->chatTick + 5000) {
      int x = this->render.screenX - this->chatWidth / 2;
      int y = static_cast<int>(
        static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - static_cast<float>(this->chatHeight)
      );
      if (x < -3) {
        x = -3;
      }
      if (x > g_renderer->viewport.width - this->actorWindows[0]->geometry.width + 3) {
        x = g_renderer->viewport.width - this->actorWindows[0]->geometry.width + 3;
      }
      if (y < -3) {
        y = -3;
      }
      if (y > g_renderer->viewport.height - this->actorWindows[0]->geometry.height + 3) {
        y = g_renderer->viewport.height - this->actorWindows[0]->geometry.height + 3;
      }
      this->actorWindows[0]->Move(x, y);
    } else {
      g_windowMgr.Schedule(this->actorWindows[0]);
      this->actorWindows[0] = 0;
    }
  }

  if (this->actorWindows[1] != 0) {
    this->actorWindows[1]->Move(
      this->render.screenX - 70,
      static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - 17.0f)
    );
  }

  if (this->actorWindows[2] != 0) {
    this->actorWindows[2]->Move(
      this->render.screenX - 70,
      static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - 17.0f - 17.0f)
    );
  }

  if (this->actorWindows[3] != 0) {
    if (timeGetTime() > this->skillRechargeEndTick) {
      this->SendMsg(nullptr, AM_DELETE_SKILL_RECHARGEGAGE, 0, 0, 0, 0, 0, 0);
      if (this->render.state == ST_BEGIN_SKILL) {
        this->SetState(ST_STAND, 1);
      }
    } else {
      this->actorWindows[3]->Move(
        this->render.screenX - 30,
        static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale)
      );
      const std::int64_t total = this->skillRechargeEndTick - this->skillRechargeStartTick;
      std::int64_t elapsed = timeGetTime() - this->skillRechargeStartTick;
      if (elapsed > total) {
        elapsed = total;
      }
      static_cast<UIRechargeGage*>(this->actorWindows[3])->SetValues(static_cast<int>(elapsed), static_cast<int>(total));
    }
  }

  if (this->actorWindows[4] != 0) {
    this->actorWindows[4]->Move(
      this->render.screenX - 70,
      static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale - 17.0f - 17.0f)
    );
  }
}

// OFFSET: 0x00CA8D70
// FUNCTION: fn_20994
CGameActor::~CGameActor() {
  this->ReleaseAttachments();
}

// OFFSET: 0x00CAF260
// FUNCTION: fn_21079
void CGameActor::ReleaseAttachments() {
  if (this->homunAI && this->homunAI->state) {
    this->homunAI->Shutdown();
    delete this->homunAI;
    this->homunAI = nullptr;
  }

  if (this->merAI && this->merAI->state) {
    this->merAI->Shutdown();
    delete this->merAI;
    this->merAI = nullptr;
  }

  if (this->actorWindows[0]) {
    g_windowMgr.Schedule(this->actorWindows[0]);
    this->actorWindows[0] = 0;
  }

  if (this->actorWindows[1]) {
    g_windowMgr.Schedule(this->actorWindows[1]);
    this->actorWindows[1] = 0;
  }

  if (this->actorWindows[2]) {
    g_windowMgr.Schedule(this->actorWindows[2]);
    this->actorWindows[2] = 0;
  }

  if (this->actorWindows[3]) {
    g_windowMgr.Schedule(this->actorWindows[3]);
    this->actorWindows[3] = 0;
  }

  if (this->actorWindows[4]) {
    g_windowMgr.Schedule(this->actorWindows[4]);
    this->actorWindows[4] = 0;
  }

  if (this->hpGaugeWindow) {
    g_windowMgr.Schedule(this->hpGaugeWindow);
    this->hpGaugeWindow = nullptr;
  }

  for (std::list<CGameObject*>::iterator it = this->msgEffectList.begin(); it != this->msgEffectList.end(); ++it) {
    (*it)->SendMsg(nullptr, AM_MSGMASTER_DEAD, 0, 0, 0, 0, 0, 0);
  }
  this->msgEffectList.erase(this->msgEffectList.begin(), this->msgEffectList.end());

  if (g_session.GetSiegeMode() && this->sceneNameWindow) {
    g_modeMgr.GetGameMode()->RemoveNotificationWindow(this->sceneNameWindow);
    g_windowMgr.Schedule(this->sceneNameWindow);
    this->sceneNameWindow = nullptr;
  }

  if (this->actorTitleWindow) {
    g_windowMgr.Schedule(this->actorTitleWindow);
    this->actorTitleWindow = nullptr;
  }
}

// OFFSET: 0x00CB0220
// FUNCTION: fn_21092
void CGameActor::UpdateStateEffects() {
  if (g_updateTick > 0 && this->render.flagsResetPending == 1) {
    this->render.flags = 0;
    this->render.flagsResetPending = 0;
  }

  if (StateFlagsClear(this->stateFlags)) {
    this->effectLaunchCnt = 36000;
    return;
  }

  const std::uint64_t now = timeGetTime();
  if (IsSightActive(this->stateFlags) && this->effectLaunchCnt >= static_cast<unsigned>(EffectLifetime(EF_SIGHT))) {
    this->effectLaunchCnt = 0;
    CRagEffect* effect = this->LaunchEffect(EF_SIGHT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, static_cast<std::int64_t>((now >> 4) % 10 + 1), 0, 0);
    }
  }

  if (IsRuwachActive(this->stateFlags) && this->effectLaunchCnt >= static_cast<unsigned>(EffectLifetime(EF_RUWACH))) {
    this->effectLaunchCnt = 0;
    CRagEffect* effect = this->LaunchEffect(EF_RUWACH, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      effect->SendMsg(nullptr, AM_SETCOUNT, static_cast<std::int64_t>((now >> 4) % 10 + 1), 0, 0);
    }
  }

  ++this->effectLaunchCnt;
}

// OFFSET: 0x00CB03E0
// FUNCTION: fn_21093
void CGameActor::UpdateHpGauge() {
  if (this->hpGaugeWindow == nullptr) {
    return;
  }

  if (g_serviceOptions.Get(TT_MONSTERHP_ON_OFF) && this->hpGaugeWindow->displayMode != 0 &&
      !IsHiding(this->stateFlags) && !IsCloaking(this->stateFlags) && !IsInvisible(this->stateFlags) &&
      g_windowMgr.windowVisibilityState != WINDOW_VISIBILITY_HIDDEN) {
    this->hpGaugeWindow->Show(WINDOW_VISIBLE);
    if (this->render.state == ST_DEAD && this->hpGaugeWindow->current != 0) {
      this->hpGaugeWindow->SetValues(0, this->hpGaugeWindow->maximum);
    }
    const int y = static_cast<int>(static_cast<float>(ScaleByScreenHeight(12)) * this->render.distanceScale + static_cast<float>(this->render.screenY));
    this->hpGaugeWindow->Move(
      this->render.screenX - this->hpGaugeWindow->geometry.width / 2, y);
    this->hpGaugeWindow->Invalidate();
    return;
  }

  this->hpGaugeWindow->Show(WINDOW_HIDDEN);
}

// OFFSET: 0x00CB0A90
// FUNCTION: fn_21095
void CGameActor::ProcessMotionWithDist() {
  const int frames = this->render.action->FrameCount(this->render.previousAnimation);
  this->render.curMotion = static_cast<int>(this->dist * 0.37f * 4.0f / this->render.speed) % frames;
}

// OFFSET: 0x00CB18E0
// FUNCTION: fn_21098
bool CGameActor::UpdateFadeOut() {
  if (this->vanishTime > 0) {
    if (timeGetTime() > this->vanishTime) {
      return false;
    }

    const std::uint32_t remaining = (this->vanishTime - timeGetTime()) / 2;
    this->render.colorChannels.alpha = static_cast<unsigned char>(remaining > 0xFF ? 0xFF : remaining);
  }

  return true;
}

// OFFSET: 0x00CACFE0
// FUNCTION: fn_21050
int CGameActor::MountedJob(int job, std::uint32_t flags) {
  if (job == JT_RUNE_KNIGHT) {
    if (IsRidingGreenDragon(flags)) {
      return JT_RUNE_CHICKEN;
    }
    if (IsRidingBrownDragon(flags)) {
      return JT_RUNE_CHICKEN2;
    }
    if (IsRidingGrayDragon(flags)) {
      return JT_RUNE_CHICKEN3;
    }
    if (IsRidingBlueDragon(flags)) {
      return JT_RUNE_CHICKEN4;
    }
    if (IsRidingRedDragon(flags)) {
      return JT_RUNE_CHICKEN5;
    }
  } else if (job == JT_RUNE_KNIGHT_H) {
    if (IsRidingGreenDragon(flags)) {
      return JT_RUNE_CHICKEN_H;
    }
    if (IsRidingBrownDragon(flags)) {
      return JT_RUNE_CHICKEN2_H;
    }
    if (IsRidingGrayDragon(flags)) {
      return JT_RUNE_CHICKEN3_H;
    }
    if (IsRidingBlueDragon(flags)) {
      return JT_RUNE_CHICKEN4_H;
    }
    if (IsRidingRedDragon(flags)) {
      return JT_RUNE_CHICKEN5_H;
    }
  } else if (job == JT_RUNE_KNIGHT_B) {
    if (IsRidingGreenDragon(flags)) {
      return JT_RUNE_CHICKEN_B;
    }
  } else if (job == JT_RANGER) {
    if (IsRidingWarg(flags)) {
      return JT_WOLF_RANGER;
    }
  } else if (job == JT_RANGER_H) {
    if (IsRidingWarg(flags)) {
      return JT_WOLF_RANGER_H;
    }
  } else if (job == JT_RANGER_B) {
    if (IsRidingWarg(flags)) {
      return JT_WOLF_RANGER_B;
    }
  } else if (job == JT_MECHANIC) {
    if (IsRidingMadogear(flags)) {
      return JT_MADOGEAR;
    }
  } else if (job == JT_MECHANIC_H) {
    if (IsRidingMadogear(flags)) {
      return JT_MADOGEAR_H;
    }
  } else if (job == JT_MECHANIC_B) {
    if (IsRidingMadogear(flags)) {
      return JT_MADOGEAR_B;
    }
  } else if (job == JT_KNIGHT) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN;
    }
  } else if (job == JT_CRUSADER) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN2;
    }
  } else if (job == JT_KNIGHT_H) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN_H;
    }
  } else if (job == JT_KNIGHT_B) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN_B;
    }
  } else if (job == JT_CRUSADER_H) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN2_H;
    }
  } else if (job == JT_CRUSADER_B) {
    if (IsRidingPeco(flags)) {
      return JT_CHICKEN2_B;
    }
  } else if (job == JT_ROYAL_GUARD) {
    if (IsRidingPeco(flags)) {
      return JT_ROYAL_CHICKEN;
    }
  } else if (job == JT_ROYAL_GUARD_H) {
    if (IsRidingPeco(flags)) {
      return JT_ROYAL_CHICKEN_H;
    }
  } else if (job == JT_ROYAL_GUARD_B) {
    if (IsRidingPeco(flags)) {
      return JT_ROYAL_CHICKEN_B;
    }
  } else if (job == JT_STAR) {
    if (IsStarUnion(flags)) {
      return JT_STAR2;
    }
  } else if (job == JT_STAR_B) {
    if (IsStarUnion(flags)) {
      return JT_STAR2_B;
    }
  } else if (job == JT_WINDHAWK) {
    if (IsRidingWarg(flags) == true) {
      return JT_WOLF_WINDHAWK;
    }
  } else if (job == JT_MEISTER) {
    if (IsRidingMadogear(flags) == true) {
      return JT_MEISTER_MADOGEAR;
    }
  } else if (job == JT_DRAGON_KNIGHT) {
    if (IsRidingGreenDragon(flags) == true) {
      return JT_DRAGON_KNIGHT_CHICKEN;
    }
  } else if (job == JT_IMPERIAL_GUARD) {
    if (IsRidingPeco(flags) == true) {
      return JT_IMPERIAL_GUARD_CHICKEN;
    }
  } else if (job == JT_SKY_EMPEROR) {
    if (IsStarUnion(flags)) {
      return JT_SKY_EMPEROR2;
    }
  }
  return job;
}

// OFFSET: 0x00CADB80
// FUNCTION: fn_46347
bool CGameActor::IsFalconAttackSkill(int skillId) {
  switch (skillId) {
  case HT_BLITZBEAT:
  case SN_FALCONASSAULT:
  case WH_HAWKRUSH:
  case WH_HAWKBOOMERANG:
  case WH_WILD_WALK:
    return true;
  }
  return false;
}

// OFFSET: 0x00CADBC0
// FUNCTION: fn_52438
int CGameActor::IsPetrifyAttackSkill(int skillId) {
  return skillId == NPC_PETRIFYATTACK;
}

// OFFSET: 0x00CADD40
// FUNCTION: fn_46348
bool CGameActor::IsWugAttackSkill(int skillId) {
  switch (skillId) {
  case RA_WUGSTRIKE:
  case RA_WUGBITE:
    return true;
  }
  return false;
}

// OFFSET: 0x00CAD420
// FUNCTION: fn_21051
CGameObject* CGameActor::GetEffectCounter(int effectId) {
  if (this->IsFalconAttackSkill(effectId)) {
    return this->statusEffects[0];
  }
  if (this->IsWugAttackSkill(effectId)) {
    return this->statusEffects[1];
  }
  return nullptr;
}

// OFFSET: 0x00CAD4B0
// FUNCTION: fn_21053
float CGameActor::GetNameOffset() {
  float scale = 1.0f;
  if (0 != (this->render.flags & 0x10)) {
    int index = this->render.shrinkPhase * 4 + 90;
    if (index > 270) {
      scale = 0.5f;
    } else {
      if (index < 90) {
        index = 90;
      }
      scale = (g_sinTable[index] + g_projectionDepthNumerator) * 0.25f + g_depthAverageHalf;
    }
  }

  switch (this->GetEffectiveJob(-1)) {
  case JT_CHICKEN:
  case JT_CHICKEN2:
  case JT_CHICKEN_H:
  case JT_CHICKEN2_H:
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN_H:
  case JT_ROYAL_CHICKEN:
  case JT_ROYAL_CHICKEN_H:
  case JT_WOLF_RANGER:
  case JT_WOLF_RANGER_H:
  case JT_MADOGEAR:
  case JT_MADOGEAR_H:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5:
  case JT_RUNE_CHICKEN5_H:
  case JT_WOLF_WINDHAWK:
  case JT_MEISTER_MADOGEAR:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    return scale * 6.0f;
  case JT_CHICKEN_B:
  case JT_CHICKEN2_B:
  case JT_RUNE_CHICKEN_B:
  case JT_ROYAL_CHICKEN_B:
  case JT_WOLF_RANGER_B:
  case JT_MADOGEAR_B:
    return scale * 4.0f;
  default:
    break;
  }

  if (!g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) && !g_session.IsNpcJob(this->GetEffectiveJob(-1)) &&
      this->render.accountId != g_session.m_aid) {
    return 0.0f;
  }

  if (g_session.IsBabyJob(this->GetEffectiveJob(-1))) {
    if (this->isRiding) {
      return g_effectIconRadius;
    }
    return -1.0f;
  }

  if (g_session.IsDoramJob(this->GetEffectiveJob(-1))) {
    if (this->isRiding) {
      return scale * -3.0f;
    }
    return scale * -2.0f;
  }

  if (!this->isRiding) {
    return 0.0f;
  }

  CPc* pc = dynamic_cast<CPc*>(this);
  if (!pc) {
    return scale * 6.0f;
  }

  switch (static_cast<unsigned int>(pc->appearanceJob)) {
  case JT_GUNSLINGER:
  case JT_REBELLION:
  case JT_NIGHT_WATCH:
    return 0.0f;
  case JT_NOVICE:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_SUPERNOVICE2:
  case JT_HYPER_NOVICE:
  case JT_DRUID:
  case JT_KARNOS:
  case JT_ALITEA:
    return scale + scale;
  default:
    return scale * 6.0f;
  }
}

// OFFSET: 0x00CAD780
// FUNCTION: fn_21054
float CGameActor::GetNameHeight() {
  switch (this->GetEffectiveJob(-1)) {
  case JT_CHICKEN:
  case JT_CHICKEN2:
  case JT_CHICKEN_H:
  case JT_CHICKEN2_H:
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN_H:
  case JT_ROYAL_CHICKEN:
  case JT_ROYAL_CHICKEN_H:
  case JT_WOLF_RANGER:
  case JT_WOLF_RANGER_H:
  case JT_MADOGEAR:
  case JT_MADOGEAR_H:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5:
  case JT_RUNE_CHICKEN5_H:
  case JT_WOLF_WINDHAWK:
  case JT_MEISTER_MADOGEAR:
  case JT_DRAGON_KNIGHT_CHICKEN:
  case JT_IMPERIAL_GUARD_CHICKEN:
    return 23.0f;
  case JT_CHICKEN_B:
  case JT_CHICKEN2_B:
  case JT_RUNE_CHICKEN_B:
  case JT_ROYAL_CHICKEN_B:
  case JT_WOLF_RANGER_B:
  case JT_MADOGEAR_B:
    return 19.0f;
  default:
    break;
  }

  if (!g_session.IsPlayerJobId(this->GetEffectiveJob(-1)) && !g_session.IsNpcJob(this->GetEffectiveJob(-1)) &&
      this->render.accountId != g_session.m_aid) {
    return 18.0f;
  }

  if (g_session.IsDoramJob(this->GetEffectiveJob(-1)) || !this->isRiding) {
    return 18.0f;
  }

  CPc* pc = dynamic_cast<CPc*>(this);
  if (!pc) {
    return 23.0f;
  }

  switch (static_cast<unsigned int>(pc->appearanceJob)) {
  case JT_GUNSLINGER:
  case JT_REBELLION:
  case JT_NIGHT_WATCH:
    return 18.0f;
  case JT_NOVICE:
  case JT_SUPERNOVICE:
  case JT_NOVICE_H:
  case JT_SUPERNOVICE2:
  case JT_HYPER_NOVICE:
  case JT_DRUID:
  case JT_KARNOS:
  case JT_ALITEA:
    return 19.0f;
  default:
    return 23.0f;
  }
}

// OFFSET: 0x00CAD990
// FUNCTION: fn_21055
CSprRes* CRenderObject::GetSprite() {
  return this->render.sprite;
}

// OFFSET: 0x00CADAF0
// FUNCTION: fn_21058
int CGameActor::GetGaugeCurrent() {
  if (this->hpGaugeWindow == nullptr) {
    return -1;
  }
  return this->hpGaugeWindow->current;
}

// OFFSET: 0x00CADB10
// FUNCTION: fn_21059
int CGameActor::GetGaugeMaximum() {
  if (this->hpGaugeWindow == nullptr) {
    return -1;
  }
  return this->hpGaugeWindow->maximum;
}

// OFFSET: 0x00CADB30
// FUNCTION: fn_21060
void CGameActor::ResetTransformJobs() {
  for (int i = 0; i < 3; ++i) {
    this->transformJobs[i] = -1;
  }
  this->monsterTransformJob = -1;
  this->transformPriority = 0;
}

// OFFSET: 0x00CADC80
// FUNCTION: fn_46345
int CGameActor::IsBladeStopped() const {
  return this->isBladeStop != 0;
}

// OFFSET: 0x00CADCC0
// FUNCTION: fn_21066
bool CGameActor::HasPendingDamage() {
  return this->willBeAttackedList.size() > 0;
}

// OFFSET: 0x00CADCD0
// FUNCTION: fn_46346
bool CGameActor::IsInDeathState() const {
  return this->render.state == ST_DEAD || this->willBeDead == 1 || this->isTrickDead == 1;
}

// OFFSET: 0x00CADCF0
// FUNCTION: fn_21067
bool CGameActor::UpdateMaximumValue(std::int64_t value) {
  bool result = false;
  if (this->maximumValue < value) {
    result = true;
  }
  this->maximumValue = value;
  return result;
}

// OFFSET: 0x00CADD30
// FUNCTION: fn_21068
int CGameActor::IsPlayerClass(int job) {
  return g_session.IsPlayerJob(job);
}

// OFFSET: 0x00CAE1B0
// FUNCTION: fn_21072
void CGameActor::SetStackedEffect(int effectId, bool on) {
  if (on) {
    for (const int id : this->exclusiveEffects) {
      this->ApplyEffectState(id, false);
    }
    this->exclusiveEffects.insert(effectId);
    for (const int id : this->exclusiveEffects) {
      this->ApplyEffectState(id, true);
    }
  } else {
    this->exclusiveEffects.erase(effectId);
    this->ApplyEffectState(effectId, false);
  }
}

// OFFSET: 0x00CAE3B0
// FUNCTION: fn_21073
void CGameActor::CreateHallucinationPc(
  int job, int sex, int head, const vector3d* position, int alpha, int weapon, int shield, int bodyPalette
) {
  CPc* pc = new (std::nothrow) CPc;
  if (pc == nullptr) {
    return;
  }

  pc->sex = sex & 1;
  pc->SetActorJob(job);
  pc->SetSprHead(head);
  pc->SetImfFileName();
  pc->SetBodyPalette(weapon);
  pc->SetHeadPalette(shield);
  pc->SetBodyCostume(bodyPalette, 0);

  CHalluPC* hallu = new CHalluPC(pc);
  hallu->placement.position.x = position->x;
  hallu->placement.position.y = position->y;
  hallu->placement.position.z = position->z;
  SpriteColor& argb = hallu->render.colorChannels;
  if (alpha != -1) {
    argb.alpha = static_cast<unsigned char>(alpha);
  }
  argb.green = 0xFF;
  argb.red = 0xFF;
  argb.blue = 0xFF;

  CWorld* world = g_modeMgr.GetGameMode()->scene;
  world->objects.push_back(hallu);
  delete pc;
}

// OFFSET: 0x00AA20D0
// FUNCTION: fn_17210
bool CGameActor::HasActiveMercenaryAI() {
  return this->merAI && this->merAI->state;
}

// OFFSET: 0x00CAD970
// FUNCTION: fn_51989
const char* CRenderObject::GetSpriteName() {
  if (!this->render.sprite) {
    return nullptr;
  }

  return this->render.sprite->GetName();
}

// OFFSET: 0x00CC4C50
// FUNCTION: fn_51990
void CGameActor::ClearTetraBalls(int effectId) {
  switch (effectId) {
  case EF_TETRA_FIRE:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_FIRE, 0, 0, 0, 0, 0);
    break;
  case EF_TETRA_WATER:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_WATER, 0, 0, 0, 0, 0);
    break;
  case EF_TETRA_WIND:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_WIND, 0, 0, 0, 0, 0);
    break;
  case EF_TETRA_GROUND:
    this->SendMsg(nullptr, AM_DELETE_EFFECT, EF_CHOOKGI_GROUND, 0, 0, 0, 0, 0);
    break;
  }

  for (int i = 0; i < 5; ++i) {
    this->tetraBalls[i] = 0;
  }
  this->destinationCellX = 0;
}
