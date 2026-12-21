#include "Contents/Actors/MousePointer.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include <new>
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Network/Packets/PacketId.h"
#include "Render/Primitives/RenderQueues.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Actors/GameObject.h"
#include "Contents/Actors/ActorEnums.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Actors/GameActor.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Camera/Camera.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/World/World.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Render/DeviceContext/DCSurface.h"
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
#include "Utility/Math/ScalarConversion.h"
#include "Contents/Monster/ChampionMonsterMgr.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/Pc.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/Effect.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Effects/Skills/EnergyOrbEffect.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Effects/Core/MsgEffect.h"
#include "Contents/Jobs/JobNames.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMaker.h"
#include "Contents/Sound/SoundMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Shop/UIMerchantShopTitle.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Buttons/UIBalloonOpenBtn.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <list>
#include <string>
#include <utility>
#include <windows.h>
#include <timeapi.h>

#include "Linkage/Source/Contents/Effects/Primitives/EffectPrim.cpp.h"

namespace {
  // VTABLE: vt_01828
  class CGameObjectIDGenerator {
  public:
    virtual ~CGameObjectIDGenerator();
  };

  // GLOBAL: gl_25444
  CGameObjectIDGenerator g_gameObjectIdGenerator;
}

// STATIC: 0x0135EF80
// GLOBAL: gl_21923
std::uint64_t CGameObject::s_nextIdentity = 0;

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
CGameObject::CGameObject() : identity(++s_nextIdentity) {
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

// OFFSET: 0x00CA8EE0
// FUNCTION: fn_20997
CInstantVar::~CInstantVar() = default;
// OFFSET: 0x00CA8F90
// FUNCTION: fn_20998
__declspec(noinline) CRenderObject::~CRenderObject() {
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
    g_renderer->UiScaleX() * (static_cast<float>(static_cast<int>(this->render.spriteOffsetX)) * this->render.scale) * this->render.distanceScale;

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
    g_renderer->UiScaleX() * (static_cast<float>(static_cast<int>(this->render.spriteOffsetX)) * this->render.scale) * this->render.distanceScale;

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
  quad.left = static_cast<float>(static_cast<int>(this->render.spriteOffsetX)) + left;
  quad.right = static_cast<float>(static_cast<int>(this->render.spriteOffsetX)) + right;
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
  CTexture* texture = static_cast<CTexture*>(const_cast<void*>(image->surface));
  if (!texture) {
    texture = g_renderer->atlas.Find(image, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, palette, record);
    }
  } else {
    record.u0 = 0.0f;
    record.v0 = 0.0f;
    record.u1 = static_cast<float>(static_cast<const CTexture*>(image->surface)->ImageWidth()) /
                static_cast<float>(static_cast<const CTexture*>(image->surface)->TextureWidth());
    record.v1 = static_cast<float>(static_cast<const CTexture*>(image->surface)->ImageHeight()) /
                static_cast<float>(static_cast<const CTexture*>(image->surface)->TextureHeight());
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
void EffectActor::SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t, std::int64_t, std::int64_t, std::int64_t) {
  switch (message) {
    case AM_MASTER_DEAD:
      for (auto it = this->effectList.begin(); it != this->effectList.end(); ++it) {
        (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0, 0, 0, 0);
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

      this->secondEffect->SendMsg(nullptr, AM_SET_DURATION, 0, c, 0, 0, 0, 0);
      break;

    case AM_DELETE_MAGIC_TARGET:
      if (this->secondEffect) {
        const auto end = this->effectList.end();
        const auto it = std::find(this->effectList.begin(), end, this->secondEffect);
        if (it != end) {
          (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0, 0, 0, 0);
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

      this->firstEffect->SendMsg(nullptr, AM_SET_DURATION, 0, c, 0, 0, 0, 0);
      break;

    case AM_DELETE_BEGIN_SPELL:
      if (this->firstEffect) {
        const auto end = this->effectList.end();
        const auto it = std::find(this->effectList.begin(), end, this->firstEffect);
        if (it != end) {
          (*it)->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0, 0, 0, 0);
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
        } else if (effect->state.type == b) {
          effect->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0, 0, 0, 0);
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
        } else if (static_cast<int>(effect->scene.tag) == b &&
                   effect->state.type == c) {
          effect->SendMsg(this, AM_MASTER_DEAD, 0, 0, 0, 0, 0, 0);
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
        } else if (effect->state.type == b) {
          effect->SendMsg(this, AM_EFFECT_LOOP_COUNT, 0, b, static_cast<int>(c), static_cast<int>(c >> 32), 0, 0);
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
        } else if (*effectId == effect->state.type) {
          *effectId = -1;
          return;
        }
      }
      break;
    }
  }
}

namespace {
// INLINED
int TransformSlot(int efst) {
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

struct PcStandEntry {
  /* 0000 */ std::uint32_t aid;
  /* 0004 */ int job;
  /* 0008 */ int sex;
  /* 000C */ int cellX;
  /* 0010 */ int cellY;
  /* 0014 */ int direction;
  /* 0018 */ int speed;
  /* 001C */ int xSize;
  /* 0020 */ int ySize;
  /* 0024 */ int head;
  /* 0028 */ int weapon;
  /* 002C */ int secondaryWeapon;
  /* 0030 */ int accessory;
  /* 0034 */ int state;
  /* 0038 */ int bodyState;
  /* 003C */ int effectState;
  /* 0040 */ std::uint32_t stateFlags;
  /* 0044 */ int healthState;
  /* 0048 */ int shield;
  /* 004C */ int accessory2;
  /* 0050 */ int accessory3;
  /* 0054 */ int headPalette;
  /* 0058 */ int bodyPalette;
  /* 005C */ int headDir;
  /* 0060 */ int guildId;
  /* 0064 */ int guildVersion;
  /* 0068 */ int honor;
  /* 006C */ int virtue;
  /* 0070 */ int robe;
  /* 0074 */ int pkState;
  /* 0078 */ int bodyStyle;
};

struct PcMoveEntry {
  /* 0000 */ std::uint32_t aid;
  /* 0004 */ int job;
  /* 0008 */ int sex;
  /* 000C */ std::uint32_t moveStartTick;
  /* 0010 */ int startX;
  /* 0014 */ int startY;
  /* 0018 */ int startSubX;
  /* 001C */ int startSubY;
  /* 0020 */ int destX;
  /* 0024 */ int destY;
  /* 0028 */ int speed;
  /* 002C */ int head;
  /* 0030 */ int weapon;
  /* 0034 */ int secondaryWeapon;
  /* 0038 */ int accessory;
  /* 003C */ int bodyState;
  /* 0040 */ int effectState;
  /* 0044 */ std::uint32_t stateFlags;
  /* 0048 */ int healthState;
  /* 004C */ int shield;
  /* 0050 */ int accessory2;
  /* 0054 */ int accessory3;
  /* 0058 */ int headPalette;
  /* 005C */ int bodyPalette;
  /* 0060 */ int headDir;
  /* 0064 */ int guildId;
  /* 0068 */ int guildVersion;
  /* 006C */ int honor;
  /* 0070 */ int virtue;
  /* 0074 */ int robe;
  /* 0078 */ int pkState;
  /* 007C */ int bodyStyle;
};

struct ProgressPacket {
  /* 0000 */ std::int16_t packetType;
};
}

// OFFSET: 0x00CC3E10
// FUNCTION: fn_46351
__forceinline void CGameActor::BeginVanish() {
  this->render.accountId = INVALID_AID;
  this->levelAuraType = 0;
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
      static_cast<unsigned int>(job - JT_EXTENDED_JOB_NAME_START) <= JT_EXTENDED_JOB_NAME_END - JT_EXTENDED_JOB_NAME_START - 1u) {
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
  EffectLists* effects;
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
    this->hitTargetAid = static_cast<std::uint32_t>(b);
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
      effect->SendMsg(this, AM_SET_MASTER_POINTER, 0, 0, 0, 0, 0, 0);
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
    int row = this->maxHp;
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
    const int effectId = reinterpret_cast<const ActorDamageMessage*>(static_cast<std::intptr_t>(b))->effectId;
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
    const ActorDamageMessage* damageMessage = reinterpret_cast<const ActorDamageMessage*>(static_cast<std::intptr_t>(b));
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
          EffectLists* const effectMgr = g_effectMgr;
          if (effectMgr->Spawn(this->render.accountId, hitEffect, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0) == nullptr) {
            CRagEffect* effect = this->LaunchEffect(hitEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
            if (effect != nullptr) {
              effect->SendMsg(nullptr, AM_SETCOUNT, 0, 1, 0, 0, 0, 0);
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
          EffectLists* const effectMgr = g_effectMgr;
          if (effectMgr->Spawn(this->render.accountId, skillEffect, vector3d{0.0f, 0.0f, 0.0f}, 0, -1, 0, 0) == nullptr) {
            CRagEffect* effect = this->LaunchEffect(skillEffect, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
            if (effect != nullptr) {
              effect->SendMsg(nullptr, AM_SETCOUNT, 0, 1, 0, 0, 0, 0);
              if ((skillEffect == 216 || skillEffect == 217) && attacker != nullptr) {
                effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&attacker->placement.position), 0, 0, 0, 0);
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
    ActorDamageMessage* damage = reinterpret_cast<ActorDamageMessage*>(static_cast<std::intptr_t>(b));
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
    ActorDamageMessage* damage = reinterpret_cast<ActorDamageMessage*>(static_cast<std::intptr_t>(b));
    if (c != 0) {
      damage->monsterValue = static_cast<int>(c);
      damage->action = AM_ATTACKED_MANYTIMES2;
    }
    list.push_back(*damage);
    break;
  }
  case AM_WILL_BE_ATTACKED2DASH: {
    std::list<ActorDamageMessage>& list = this->willBeAttackedList;
    ActorDamageMessage* damage = reinterpret_cast<ActorDamageMessage*>(static_cast<std::intptr_t>(b));
    if (c != 0) {
      damage->monsterValue = static_cast<int>(c);
      damage->action = AM_ATTACKED_MANYTIMES2DASH;
    }
    list.push_back(*damage);
    break;
  }
  case AM_SKILL:
    this->ProcessSkillMessage(sender, reinterpret_cast<const ActorSkillInfo*>(static_cast<std::intptr_t>(b)), static_cast<int>(c), static_cast<int>(d));
    break;
  case AM_GROUNDSKILL:
    this->PlayGroundSkillEffect(reinterpret_cast<int>(sender), reinterpret_cast<const int*>(static_cast<std::intptr_t>(b)), static_cast<int>(c), static_cast<int>(d));
    break;
  case AM_ACTION:
    this->ProcessHitMessage(sender, reinterpret_cast<const ActorHitInfo*>(static_cast<std::intptr_t>(b)), static_cast<int>(c), static_cast<int>(d));
    break;
  case AM_ATTR_STATE_CHANGE: {
    const int* states = reinterpret_cast<const int*>(static_cast<std::intptr_t>(b));
    this->SetStatusStates(states[0], states[1], states[2], true);
    this->healthState = states[3];
    break;
  }
  case AM_STANDENTRY: {
    PcStandEntry* entry = reinterpret_cast<PcStandEntry*>(static_cast<std::intptr_t>(b));
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->emblemVersion = entry->pkState;
      break;
    }
    mode->CellCenter(entry->cellX, entry->cellY, this->placement.position.x, this->placement.position.z);
    this->placement.position.y =
      GetModeWorld(mode)->terrain->Height(this->placement.position.x, this->placement.position.z);
    this->render.angle = static_cast<float>((entry->direction + 4) * 45);
    this->xSize = entry->xSize;
    this->ySize = entry->ySize;
    this->movementState[5] = entry->cellX;
    this->destCellY = entry->cellY;
    this->headType = entry->head;
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->effectState, false);
    this->SetState(ST_STAND, 1);
    this->SetGuildInfo(entry->guildId, entry->guildVersion);
    break;
  }
  case AM_INITSTANDENTRY: {
    PcStandEntry* entry = reinterpret_cast<PcStandEntry*>(static_cast<std::intptr_t>(b));
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->emblemVersion = entry->pkState;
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
    this->movementState[5] = entry->cellX;
    this->destCellY = entry->cellY;
    this->moveSpeed = entry->speed;
    this->headType = entry->head;
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->effectState, false);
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
    this->healthState = entry->healthState;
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
    PcMoveEntry* entry = reinterpret_cast<PcMoveEntry*>(static_cast<std::intptr_t>(b));
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->emblemVersion = entry->pkState;
      break;
    }
    this->render.accountId = entry->aid;
    entry->job = MountedJob(entry->job, entry->stateFlags);
    this->headType = entry->head;
    this->SetSprAct(entry->job, entry->sex, 0);
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->effectState, false);
    this->healthState = entry->healthState;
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
      this->movementState[5] = entry->destX;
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
    PcMoveEntry* entry = reinterpret_cast<PcMoveEntry*>(static_cast<std::intptr_t>(b));
    switch (this->objectType) {
    case NPC_HO_TYPE:
    case NPC_MERSOL_TYPE:
    case NPC_ELEMENTAL_TYPE:
    case NPC_ABR_TYPE:
    case NPC_BIONIC_TYPE:
      this->emblemVersion = entry->pkState;
      break;
    }
    this->moveSpeed = entry->speed;
    this->routeStartTick = entry->moveStartTick;
    entry->job = MountedJob(entry->job, entry->stateFlags);
    this->headType = entry->head;
    this->SetSprAct(entry->job, entry->sex, 1);
    this->SetStatusStates(entry->bodyState, entry->stateFlags, entry->effectState, false);
    this->healthState = entry->healthState;
    this->SetGuildInfo(entry->guildId, entry->guildVersion);
    this->SetPropensityInfo(entry->honor, entry->virtue);
    if (this->FindRoute(entry->startX, entry->startY, entry->startSubX, entry->startSubY, entry->destX, entry->destY, entry->speed)) {
      this->movementState[5] = entry->destX;
      this->destCellY = entry->destY;
      this->SetState(ST_MOVE, 1);
      this->pathStartCell = 0;
    }
    break;
  }
  case AM_MOVE: {
    const int* route = reinterpret_cast<const int*>(static_cast<std::intptr_t>(b));
    this->routeStartTick = route[0];
    if (this->FindRoute(route[1], route[2], route[3], route[4], route[5], route[6], this->moveSpeed)) {
      this->movementState[5] = route[5];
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
    this->actorWindows[2]->SendMsg(nullptr, UM_SETINFO, b, static_cast<std::int16_t>(this->render.fontSequenceState), 0, 0);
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
    this->actorWindows[1]->SendMsg(nullptr, UM_SETINFO, b, static_cast<std::int16_t>(this->render.fontSequenceState), 0, 0);
    const int top = this->render.screenY - ScaleByScreenHeight(110);
    this->actorWindows[1]->Move(this->render.screenX - 70, top);
    break;
  }
  case AM_MAKE_SKILL_RECHARGEGAGE:
    if (this->actorWindows[3] == 0) {
      // GLOBAL: gl_25466
      static float s_gaugeOffsetY = static_cast<float>(g_renderer->viewport.height * 81 / 480);
      UIRechargeGage* gauge = new UIRechargeGage();
      this->actorWindows[3] = gauge;
      gauge->SetSize(60, 6);
      this->actorWindows[3]->Move(
        this->render.screenX - 30,
        static_cast<int>(static_cast<float>(this->render.screenY) - s_gaugeOffsetY * this->render.distanceScale)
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
        if (g_session.m_playerMessage82Pending == true) {
          ProgressPacket packet;
          packet.packetType = ID_CZ_PROGRESS;
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        }
        g_session.m_playerMessage82Pending = false;
      }
    }
    break;
  case AM_CHAT: {
    std::string text(reinterpret_cast<const char*>(static_cast<std::intptr_t>(b)));
    UINewChatWnd* const chatWnd = g_windowMgr.chatWnd;
    if (chatWnd != nullptr) {
      std::string raw(reinterpret_cast<const char*>(static_cast<std::intptr_t>(b)));
      text = chatWnd->ConvertChat(raw);
    }
    NavigationLinkParser* parser = g_navigationLinkParser;
    text = parser->DisplayNavigationLink(text);
    const char* message = reinterpret_cast<const char*>(static_cast<std::intptr_t>(b));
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
          static_cast<UITransBalloonText*>(this->actorWindows[0])->m_fontMode = static_cast<std::uint16_t>(this->render.fontSequenceState);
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
    this->movementState[5] = destX;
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
    this->movementState[5] = static_cast<int>(b);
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
    if (g_session.m_maxBaseLevel == static_cast<signed char>(this->levelAuraType)) {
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
    this->levelAuraType = static_cast<unsigned char>(g_session.m_maxBaseLevel);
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
    if (g_session.m_maxBaseLevel == static_cast<signed char>(this->levelAuraType)) {
      break;
    }
    if (IsInvisible(this->stateFlags) || IsHiding(this->stateFlags) || IsCloaking(this->stateFlags)) {
      break;
    }
    this->levelAuraType = static_cast<unsigned char>(g_session.m_maxBaseLevel);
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
    if (g_session.m_maxBaseLevel == static_cast<signed char>(this->levelAuraType)) {
      break;
    }
    if (IsInvisible(this->stateFlags) || IsHiding(this->stateFlags) || IsCloaking(this->stateFlags)) {
      break;
    }
    this->levelAuraType = static_cast<unsigned char>(g_session.m_maxBaseLevel);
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
    if (g_session.m_maxBaseLevel == static_cast<signed char>(this->levelAuraType)) {
      break;
    }
    if (IsInvisible(this->stateFlags) == true || IsHiding(this->stateFlags) == true || IsCloaking(this->stateFlags) == true) {
      break;
    }
    this->levelAuraType = static_cast<unsigned char>(g_session.m_maxBaseLevel);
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
          effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR, EF_TWOHANDQUICKEN, 0, 0, 0);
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
          effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR, EF_SPEARQUICKEN, 0, 0, 0);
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
          effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR_RESET, EF_OVERTHRUST, 0, 0, 0);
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
          effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR, EF_OVERTHRUST, 0, 0, 0);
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
          effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR, EF_ENERGYCOAT, 0, 0, 0);
        }
      }
      break;
    }
    case EFST_TRICKDEAD:
      if (c != 0) {
        this->isTrickDead = 1;
        if (this->GetMonsterTransformJob() > 0) {
          this->SetAction(MONSTER_SPRITE_ACTION_DEAD, 4, 1);
        } else {
          this->SetAction(this->WeaponActionBase(3), 4, 1);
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
          effect->SendMsg(nullptr, AM_SETPOS, 0, reinterpret_cast<int>(&scale), 0, 0, 0, 0);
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
            effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR, EF_MAKEHALLU2, 0, 0, 0);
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
        this->SetTransformJob(static_cast<int>(d), TransformSlot(static_cast<int>(b)));
      } else {
        this->SetTransformJob(-1, TransformSlot(static_cast<int>(b)));
        if (this->render.state == ST_DEAD) {
          this->SetAction(this->WeaponActionBase(3), 4, 1);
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
          effect->scene.colorChannels[0] = 180;
          effect->scene.colorChannels[1] = 180;
          effect->scene.colorChannels[2] = -1;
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
        if (static_cast<std::int64_t>(this->maxHp) == d) {
          break;
        }
        this->maxHp = static_cast<int>(d);
        if (IsHiding(this->stateFlags) || IsCloaking(this->stateFlags) || IsInvisible(this->stateFlags)) {
          break;
        }
        this->SendMsg(nullptr, AM_DELETE_CART, 0, 0, 0, 0, 0, 0);
        this->SendMsg(nullptr, AM_MAKE_CART, 0, 0, 0, 0, 0, 0);
      } else {
        this->maxHp = 0;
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
      this->hasSp = e != 0;
      this->spGaugeValue = static_cast<int>(e);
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
      effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR, EF_MAKEHALLU, 0, 0, 0);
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
        g_session.playerAppearanceState = static_cast<int>(d);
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
    this->actorWindows[4]->SendMsg(nullptr, UM_SETINFO, b, static_cast<std::int16_t>(this->render.fontSequenceState), 0, 0);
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
        effect->SendMsg(nullptr, AM_SETCOUNT, 0, SETCOUNT_EFFECT_COLOR, EF_FASTMOVE, 0, 100, 0);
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
    this->SetAction(this->render.animation, 6, 1);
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
    this->EffectActor::SendMsg(sender, message, b, c, d, e, 0, 0);
    break;
  }
}

// OFFSET: 0x00CA8F40
// FUNCTION: fn_49357
// OFFSET: 0x00CA92D0
// FUNCTION: fn_21004
CMousePointer::~CMousePointer() {
}

