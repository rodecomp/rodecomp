#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Effects/Core/EffectPrimId.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Actors/RenderObjectState.h"
#include "Render/Primitives/RenderQueues.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotion.h"
#include "Contents/Effects/Primitives/EffectPrimitiveMotionHelpers.h"
#include "Contents/Effects/Core/RagEffectState.h"
#include "Render/Renderer.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Primitives/TextureQuad.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ClientAngles.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/World/World.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Render/Textures/TextureCache.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Client/Replay/Replay.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include "UI/Gauges/UIPcGage.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"

#include <windows.h>
#include <timeapi.h>

// GLOBAL: gl_28552
float g_zeroValue = 0.0f;

// GLOBAL: gl_24499
int g_overrideColor = 0;

// GLOBAL: gl_28556
float g_ribbonNegativeTwelve = -12.0f;

// GLOBAL: gl_28557
float g_attackMotionTimeMultiplier = 24.0f;

// GLOBAL: gl_25975
float g_effectIconRadius = 4.0f;

// GLOBAL: gl_25989
float g_heightSpeedSign = -1.0f;

// GLOBAL: gl_25990
float g_fullCircleAngle = 360.0f;

// GLOBAL: gl_25987
float g_masterReachDistance = 3.0f;

struct MatrixElements {
  /* 0000 */ float v11;
  /* 0004 */ float v12;
  /* 0008 */ float v13;
  /* 000C */ float v21;
  /* 0010 */ float v22;
  /* 0014 */ float v23;
  /* 0018 */ float v31;
  /* 001C */ float v32;
  /* 0020 */ float v33;
  /* 0024 */ float v41;
  /* 0028 */ float v42;
  /* 002C */ float v43;
};

union SphereMatrix {
  /* 0000 */ matrix transform;
  /* 0000 */ MatrixElements elements;
};

// INLINED
static __forceinline void ZeroVector(vector3d& v) {
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 0.0f;
}

// INLINED
static __forceinline void TransformPrimitiveVertex(const float* matrix, const vector3d& in, vector3d& out) {
  out.x = in.z * matrix[6] + (in.y * matrix[3] + in.x * matrix[0]) + matrix[9];
  out.y = in.z * matrix[7] + (in.y * matrix[4] + in.x * matrix[1]) + matrix[10];
  out.z = in.z * matrix[8] + (in.y * matrix[5] + in.x * matrix[2]) + matrix[11];
}

// INLINED
static void SetVector(vector3d& v, float x, float y, float z) {
  v.x = x;
  v.y = y;
  v.z = z;
}

// INLINED
static vector3d Sum(const vector3d& left, const vector3d& right) {
  return vector3d{left.x + right.x, left.y + right.y, left.z + right.z};
}

// INLINED
static __forceinline void MatrixMult(vector3d& result, const vector3d& v, const float* m) {
  result.x = v.x * m[0] + v.y * m[3] + v.z * m[6] + m[9];
  result.y = v.x * m[1] + v.y * m[4] + v.z * m[7] + m[10];
  result.z = v.x * m[2] + v.y * m[5] + v.z * m[8] + m[11];
}

// INLINED
static RenderVertex ProjectedVertex(const matrix& wtm, const vector3d& vec) {
  RagEffectFaceVertex vertex;
  g_renderer->Project(&vec.x, wtm.values, reinterpret_cast<RenderVertex&>(vertex));
  return reinterpret_cast<RenderVertex&>(vertex);
}

// OFFSET: 0x00BCD960
// FUNCTION: fn_19865
void CEffectPrim::DrawEffectPrimitive15(matrix& wtm) {
  ZeroVector3d vert[4];
  ZeroVector3d tvert[4];

  const float width = this->state.widthSize;
  const float height = this->state.heightSize;
  const float left = -width;
  vert[0].Set(0.0f, -height, width);
  vert[1].Set(0.0f, -height, left);
  vert[2].Set(0.0f, height, width);
  vert[3].Set(0.0f, height, left);

  if ((this->state.pattern & 0x80u) != 0) {
    vert[0].Set(0.0f, -height * 2.0f, width);
    vert[1].Set(0.0f, -height * 2.0f, left);
    vert[2].Set(0.0f, 0.0f, width);
    vert[3].Set(0.0f, 0.0f, left);
  } else {
    vert[0].Set(0.0f, -height, width);
    vert[1].Set(0.0f, -height, left);
    vert[2].Set(0.0f, height, width);
    vert[3].Set(0.0f, height, left);
  }

  if ((this->state.pattern & 8u) != 0) {
    vert[2].y = 0.0f;
    vert[3].y = 0.0f;
  }

  const float* matrix = this->state.rotTransform.values;
  TransformPrimitiveVertex(matrix, vert[0], tvert[0]);
  TransformPrimitiveVertex(matrix, vert[1], tvert[1]);
  TransformPrimitiveVertex(matrix, vert[2], tvert[2]);
  TransformPrimitiveVertex(matrix, vert[3], tvert[3]);

  this->state.triangles[0].vertices[0] = ProjectedVertex(wtm, this->placement.position + tvert[0]);
  this->state.triangles[0].vertices[0].diffuse = this->state.argb;
  this->state.triangles[0].vertices[0].u = 0.0f;
  this->state.triangles[0].vertices[0].v = this->state.v1;

  this->state.triangles[0].vertices[1] = ProjectedVertex(wtm, this->placement.position + tvert[1]);
  this->state.triangles[0].vertices[1].diffuse = this->state.argb;
  this->state.triangles[0].vertices[1].u = 1.0f;
  this->state.triangles[0].vertices[1].v = this->state.v1;

  this->state.triangles[0].vertices[2] = ProjectedVertex(wtm, this->placement.position + tvert[2]);
  this->state.triangles[0].vertices[2].diffuse = this->state.argb;
  this->state.triangles[0].vertices[2].u = 0.0f;
  this->state.triangles[0].vertices[2].v = this->state.v2;

  this->state.triangles[0].texture = this->state.textures[this->render.curMotion];

  this->state.triangles[1].vertices[0] = ProjectedVertex(wtm, this->placement.position + tvert[3]);
  this->state.triangles[1].vertices[0].diffuse = this->state.argb;
  this->state.triangles[1].vertices[0].u = 1.0f;
  this->state.triangles[1].vertices[0].v = this->state.v2;

  this->state.triangles[1].vertices[1] = ProjectedVertex(wtm, this->placement.position + tvert[2]);
  this->state.triangles[1].vertices[1].diffuse = this->state.argb;
  this->state.triangles[1].vertices[1].u = 0.0f;
  this->state.triangles[1].vertices[1].v = this->state.v2;

  this->state.triangles[1].vertices[2] = ProjectedVertex(wtm, this->placement.position + tvert[1]);
  this->state.triangles[1].vertices[2].diffuse = this->state.argb;
  this->state.triangles[1].vertices[2].u = 1.0f;
  this->state.triangles[1].vertices[2].v = this->state.v1;
  this->state.triangles[1].texture = this->state.textures[this->render.curMotion];

  for (int index = 0; index < 2; ++index) {
    RenderTriangle& triangle = this->state.triangles[index];

    if (triangle.Visible()) {
      g_renderer->SubmitTriangle(triangle, this->state.renderFlag);
    }
  }
}

// OFFSET: 0x00BC6420
// FUNCTION: fn_48870
void CEffectPrim::Render2DFlash() {
  const float cs1 = ClientCosine(static_cast<int>(this->state.longitude - this->state.arcAngle));
  const float sn1 = ClientSine(static_cast<int>(this->state.longitude - this->state.arcAngle));
  const float cs2 = ClientCosine(static_cast<int>(this->state.longitude + this->state.arcAngle));
  const float sn2 = ClientSine(static_cast<int>(this->state.longitude + this->state.arcAngle));
  this->state.triangles[0].vertices[0].x = this->placement.position.x;
  this->state.triangles[0].vertices[0].y = this->placement.position.y;
  this->state.triangles[0].vertices[0].z = 0.000001f;
  this->state.triangles[0].vertices[0].rhw = 0.999999f;
  this->state.triangles[0].vertices[0].diffuse = this->state.argb;
  this->state.triangles[0].vertices[0].u = 0.5f;
  this->state.triangles[0].vertices[0].v = 0.0f;
  this->state.triangles[0].vertices[1].x = this->placement.position.x + this->state.heightSize * cs1;
  this->state.triangles[0].vertices[1].y = this->placement.position.y - this->state.heightSize * sn1;
  this->state.triangles[0].vertices[1].z = 0.000001f;
  this->state.triangles[0].vertices[1].rhw = 0.999999f;
  this->state.triangles[0].vertices[1].diffuse = this->state.argb;
  this->state.triangles[0].vertices[1].u = 1.0f;
  this->state.triangles[0].vertices[1].v = 1.0f;
  this->state.triangles[0].vertices[2].x = this->placement.position.x + this->state.heightSize * cs2;
  this->state.triangles[0].vertices[2].y = this->placement.position.y - this->state.heightSize * sn2;
  this->state.triangles[0].vertices[2].z = 0.000001f;
  this->state.triangles[0].vertices[2].rhw = 0.999999f;
  this->state.triangles[0].vertices[2].diffuse = this->state.argb;
  this->state.triangles[0].vertices[2].u = 0.0f;
  this->state.triangles[0].vertices[2].v = 1.0f;
  this->state.triangles[0].texture = this->state.textures[0];
  g_renderer->SubmitTriangle(this->state.triangles[0], 1);
}

// OFFSET: 0x00BCB300
// FUNCTION: fn_48871
void CEffectPrim::Render3DFlash(matrix& wtm) {
  const float cs1 = ClientCosine(static_cast<int>(this->state.longitude - this->state.arcAngle));
  const float sn1 = ClientSine(static_cast<int>(this->state.longitude - this->state.arcAngle));
  const float cs2 = ClientCosine(static_cast<int>(this->state.longitude + this->state.arcAngle));
  const float sn2 = ClientSine(static_cast<int>(this->state.longitude + this->state.arcAngle));
  this->state.triangles[0].vertices[0].x = this->placement.position.x;
  this->state.triangles[0].vertices[0].y = this->placement.position.y;
  this->state.triangles[0].vertices[0].z = 0.000001f;
  this->state.triangles[0].vertices[0].rhw = 0.999999f;
  this->state.triangles[0].vertices[0].diffuse = this->state.argb;
  this->state.triangles[0].vertices[0].u = 0.5f;
  this->state.triangles[0].vertices[0].v = 0.0f;
  this->state.triangles[0].vertices[1].x = this->placement.position.x + this->state.heightSize * cs1;
  this->state.triangles[0].vertices[1].y = this->placement.position.y - this->state.heightSize * sn1;
  this->state.triangles[0].vertices[1].z = 0.000001f;
  this->state.triangles[0].vertices[1].rhw = 0.999999f;
  this->state.triangles[0].vertices[1].diffuse = this->state.argb;
  this->state.triangles[0].vertices[1].u = 1.0f;
  this->state.triangles[0].vertices[1].v = 1.0f;
  this->state.triangles[0].vertices[2].x = this->placement.position.x + this->state.heightSize * cs2;
  this->state.triangles[0].vertices[2].y = this->placement.position.y - this->state.heightSize * sn2;
  this->state.triangles[0].vertices[2].z = 0.000001f;
  this->state.triangles[0].vertices[2].rhw = 0.999999f;
  this->state.triangles[0].vertices[2].diffuse = this->state.argb;
  this->state.triangles[0].vertices[2].u = 0.0f;
  this->state.triangles[0].vertices[2].v = 1.0f;
  this->state.triangles[0].texture = this->state.textures[0];
  g_renderer->SubmitTriangle(this->state.triangles[0], 1);
}

// OFFSET: 0x00BCB4B0
// FUNCTION: fn_48872
void CEffectPrim::Render3DLine(matrix& wtm) {
  vector3d position = this->placement.position;
  const RagEffectFaceVertex top = TransformVert(wtm, position);
  position.y -= 10.0f;
  const RagEffectFaceVertex bottom = TransformVert(wtm, position);
  this->state.triangles[0].vertices[0].x = top.x;
  this->state.triangles[0].vertices[2].x = bottom.x;
  this->state.triangles[0].vertices[2].y = bottom.y;
  this->state.triangles[0].vertices[0].y = top.y;
  this->state.triangles[0].vertices[0].z = top.z;
  this->state.triangles[0].vertices[0].rhw = 0.999999f;
  this->state.triangles[0].vertices[0].diffuse = 0x9CFFFFFFu;
  this->state.triangles[0].vertices[0].u = 0.0f;
  this->state.triangles[0].vertices[0].v = 0.0f;
  this->state.triangles[0].vertices[1].x = top.x + 1.0f;
  this->state.triangles[0].vertices[1].y = top.y;
  this->state.triangles[0].vertices[1].z = top.z;
  this->state.triangles[0].vertices[1].rhw = 0.999999f;
  this->state.triangles[0].vertices[1].diffuse = 0x9BFFFFFFu;
  this->state.triangles[0].vertices[1].u = 0.0f;
  this->state.triangles[0].vertices[1].v = 0.0f;
  this->state.triangles[0].vertices[2].z = bottom.z;
  this->state.triangles[0].vertices[2].rhw = 0.999999f;
  this->state.triangles[0].vertices[2].diffuse = 0x9BFFFFFFu;
  this->state.triangles[0].vertices[2].u = 0.0f;
  this->state.triangles[0].vertices[2].v = 0.0f;
  this->state.triangles[0].texture = nullptr;
  g_renderer->SubmitTriangle(this->state.triangles[0], 5);
}

// OFFSET: 0x00BCE110
// FUNCTION: fn_48873
void CEffectPrim::Render3DTextureNoMaster(matrix& wtm) {
  float x;
  float y;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, wtm.values, &x, &y, &reciprocalDepth);
  const float scale = g_renderer->ScaleDistance(reciprocalDepth);
  const float width = this->state.widthSize * scale;
  const float height = this->state.heightSize * scale;
  this->state.triangles[0].vertices[0].x = x;
  this->state.triangles[0].vertices[0].y = y;
  this->state.triangles[0].vertices[0].z = 0.8f;
  this->state.triangles[0].vertices[0].diffuse = this->state.argb;
  this->state.triangles[0].vertices[0].u = 0.0f;
  this->state.triangles[0].vertices[0].v = 0.0f;
  this->state.triangles[0].vertices[0].rhw = 1.0f;
  this->state.triangles[0].vertices[1].x = x + width;
  this->state.triangles[0].vertices[1].y = y;
  this->state.triangles[0].vertices[1].z = 0.8f;
  this->state.triangles[0].vertices[1].diffuse = this->state.argb;
  this->state.triangles[0].vertices[1].u = 1.0f;
  this->state.triangles[0].vertices[1].v = 0.0f;
  this->state.triangles[0].vertices[1].rhw = 1.0f;
  this->state.triangles[0].vertices[2].x = x;
  this->state.triangles[0].vertices[2].y = y - height;
  this->state.triangles[0].vertices[2].z = 0.8f;
  this->state.triangles[0].vertices[2].diffuse = this->state.argb;
  this->state.triangles[0].vertices[2].u = 0.0f;
  this->state.triangles[0].vertices[2].v = 1.0f;
  this->state.triangles[0].vertices[2].rhw = 1.0f;
  this->state.triangles[0].texture = this->state.textures[this->render.curMotion];
  this->state.triangles[1].vertices[0].x = x + width;
  this->state.triangles[1].vertices[0].y = y;
  this->state.triangles[1].vertices[0].z = 0.8f;
  this->state.triangles[1].vertices[0].diffuse = this->state.argb;
  this->state.triangles[1].vertices[0].u = 1.0f;
  this->state.triangles[1].vertices[0].v = 0.0f;
  this->state.triangles[1].vertices[0].rhw = 1.0f;
  this->state.triangles[1].vertices[1].x = x;
  this->state.triangles[1].vertices[1].y = y - height;
  this->state.triangles[1].vertices[1].z = 0.8f;
  this->state.triangles[1].vertices[1].diffuse = this->state.argb;
  this->state.triangles[1].vertices[1].u = 0.0f;
  this->state.triangles[1].vertices[1].v = 1.0f;
  this->state.triangles[1].vertices[1].rhw = 1.0f;
  this->state.triangles[1].vertices[2].x = x + width;
  this->state.triangles[1].vertices[2].y = y - height;
  this->state.triangles[1].vertices[2].z = 0.8f;
  this->state.triangles[1].vertices[2].diffuse = this->state.argb;
  this->state.triangles[1].vertices[2].u = 1.0f;
  this->state.triangles[1].vertices[2].v = 1.0f;
  this->state.triangles[1].vertices[2].rhw = 1.0f;
  this->state.triangles[1].texture = this->state.textures[this->render.curMotion];
  g_renderer->SubmitTriangle(this->state.triangles[0], this->state.renderFlag);
  g_renderer->SubmitTriangle(this->state.triangles[1], this->state.renderFlag);
}

// OFFSET: 0x00BD3B50
// FUNCTION: fn_48874
void CEffectPrim::RenderBobbing(matrix& wtm) {
  vector3d prevB{};
  vector3d curB{};
  vector3d curT{};
  vector3d prevT{};
  int rpCnt = 0;
  for (int ec = 0; ec < 4; ++ec) {
    EffectPrimitiveSlot& slot = this->state.slots[ec];
    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }
    const float radius = slot.maxHeight;
    const vector3d& vecNow = slot.vecTNow;
    const vector3d& vecPre = slot.vecTPre;
    for (int i = 0; i <= 10; ++i) {
      curB.y = vecNow.y;
      std::int16_t angle = static_cast<std::int16_t>(this->state.slots[ec].rotStart + 36 * i);
      if (angle >= 360) {
        angle -= 360;
      }
      const float cosAngle = g_cosTable[angle];
      const float outerRadius = radius * 4.0f;
      curB.x = outerRadius * cosAngle + vecNow.x;
      const float outerZ = (radius * 4.0f) * g_sinTable[angle];
      curB.z = outerZ + vecNow.z;
      curT.y = vecPre.y;
      curT.x = radius * cosAngle + vecPre.x;
      const float innerZ = radius * g_sinTable[angle];
      curT.z = innerZ + vecPre.z;
      if (i != 0) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, prevB, curB, curT, prevT, wtm, 0, 0, 1, 230, 255, 230, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
      prevB = curB;
      prevT = curT;
    }
  }
}

// OFFSET: 0x00BE1680
// FUNCTION: fn_48875
void CEffectPrim::RenderColoredFlash(matrix& wtm) {
  int rpCnt = 0;
  EffectPrimitiveSlot& slot = this->state.slots[0];
  if (slot.life == 1 && slot.alphaB > 0) {
    const short alpha = slot.alphaB;
    const unsigned char red = static_cast<unsigned char>(this->state.argb);
    const unsigned char green = static_cast<unsigned char>(this->state.argb >> 8);
    const unsigned char blue = static_cast<unsigned char>(this->state.argb >> 16);
    ZeroVector3d corners[4];
    constexpr int cornerCount = sizeof(corners) / sizeof(corners[0]);
    for (int i = 0; i < cornerCount; ++i) {
      corners[i].y = -10.0f;
    }
    corners[0].x = -200.0f;
    corners[0].z = -200.0f;
    corners[1].x = 200.0f;
    corners[1].z = -200.0f;
    corners[2].x = 200.0f;
    corners[2].z = 200.0f;
    corners[3].x = -200.0f;
    corners[3].z = 200.0f;
    this->Tei_TowardScreen(corners[0], corners[1], corners[2], corners[3], slot.alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, alpha, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BCE350
// FUNCTION: fn_19866
void CEffectPrim::Render(int argument) {
  matrix& wtm = *reinterpret_cast<matrix*>(argument);
  if (!g_session.IsEffectRenderEnabled() || !this->IsPartyVisible()) {
    return;
  }

  switch (this->state.count) {
    case PP_2DTEXTURE:
    case PP_2DTEXTUREORBIT:
      this->Render2DPrimitive();
      break;
    case PP_2DQUAD:
      this->Render2DDiamond();
      break;
    case PP_2DFLASH:
      this->Render2DFlash();
      break;
    case PP_2DCIRCLE:
      this->Render2DCircle();
      break;
    case PP_3DPARTICLE:
    case PP_3DPARTICLEGRAVITY:
    case PP_3DPARTICLEORBIT:
    case PP_3DPARTICLESPLINE:
    case PP_3DPARTICLE_NOMASTER:
    case PP_SAKURA:
    case PP_CHIMTO:
    case PP_BOTTOMSPR:
    case PP_GHOST:
    case PP_SUPERANGEL:
    case PP_KOUENKA:
      this->RenderSegmentSprites2(wtm);
      break;
    case PP_3D_SLOT_PARTICLE:
      this->RenderSegmentSprites(wtm);
      break;
    case PP_WANDERING_SLOTS:
      this->RenderSegmentSpriteTrail(wtm);
      break;
    case PP_SEGMENT_SPRITE_GLOW:
      this->RenderSegmentSpriteGlow(wtm);
      break;
    case PP_GROUND_SPRITE:
      this->RenderGroundSprite(wtm);
      break;
    case PP_3DQUADHORN:
    case PP_3DQUADHORN2:
      this->RenderPyramid(wtm);
      break;
    case PP_3DTEXTURE:
      this->DrawEffectPrimitive15(wtm);
      break;
    case PP_3DTEXTURE_NOMASTER:
      this->Render3DTextureNoMaster(wtm);
      break;
    case PP_3DCROSSTEXTURE:
      this->RenderCrossPlanes(wtm);
      break;
    case PP_3DCIRCLE:
      this->RenderRecordRings(wtm);
      break;
    case PP_3DCYLINDER:
      this->RenderArcBand(wtm);
      break;
    case PP_HALFSPHERE:
      this->RenderHalfSphere(wtm);
      break;
    case PP_DRIFTING_RINGS:
      this->RenderTrailingArc(wtm);
      break;
    case PP_GROUND_ARC_STEP:
      this->RenderGroundArcStep(wtm);
      break;
    case PP_WAVE_HEIGHTS:
      this->RenderGroundArcGlow(wtm);
      break;
    case PP_GROUND_ARC:
      this->RenderGroundArc(wtm);
      break;
    case PP_WAVE_HEIGHTS_SLOW:
      this->RenderGroundArc2(wtm);
      break;
    case PP_HEIGHT_RAMP:
      this->RenderArcWalls(wtm);
      break;
    case PP_SMA2:
      this->RenderSMA2(wtm);
      break;
    case PP_MAGNUM2:
      this->RenderMagnum2(wtm);
      break;
    case PP_GUARD:
      this->RenderSphereCage(wtm);
      break;
    case PP_ATTACKENERGY:
      this->RenderCone(wtm);
      break;
    case PP_ATTACKENERGY2:
      this->RenderAttackEnergy2(wtm);
      break;
    case PP_SAINTWING:
      this->RenderSaintWing(wtm);
      break;
    case PP_SPHEREWIND:
    case PP_SPHEREWIND2:
      this->RenderSphereWind(wtm);
      break;
    case PP_COLORPAPER:
      this->RenderColorPaper(wtm);
      break;
    case PP_WIND:
      this->RenderRiseArc(wtm);
      break;
    case PP_MAPMAGICZONE:
    case PP_3DAURA:
    case PP_LANDPROTECTOR:
    case PP_FOOT:
    case PP_GROUNDSHAKE:
    case PP_TWIN_SPIN:
      this->RenderSizedSquare(wtm);
      break;
    case PP_TEXTURE_SPIN:
      this->RenderGroundSquare(wtm);
      break;
    case PP_GROUND_SQUARE_BLEND:
      this->RenderGroundSquareBlend(wtm);
      break;
    case PP_HERMODE:
      this->RenderHermode(wtm);
      break;
    case PP_ASURACASTING:
    case PP_RISING_FAN:
      this->RenderHaloLayers(wtm);
      break;
    case PP_RISING_FAN2:
      this->RenderRipple(wtm);
      break;
    case PP_HITLINE:
      this->RenderHitLine(wtm);
      break;
    case PP_HITLINE3:
      this->RenderHitLine3(wtm);
      break;
    case PP_STORMKICK:
      this->RenderStackedRings(wtm);
      break;
    case PP_ELECTRIC:
      this->RenderLightningArc(wtm);
      break;
    case PP_TRAIL_SHIFT:
      this->RenderJitterSweeps(wtm);
      break;
    case PP_ELECTRIC2:
      this->RenderLightningTube(wtm);
      break;
    case PP_MAPPARTICLE:
      this->RenderGroundBubbles(wtm);
      break;
    case PP_3DAURA_2:
    case PP_FALLING_PETALS:
      this->RenderGroundFog(wtm);
      break;
    case PP_FALLING_PETALS2:
      this->RenderHoverSquares(wtm);
      break;
    case PP_DRIFTING_SQUARES:
      this->RenderFacingQuads(wtm);
      break;
    case PP_SOULPARTICLE:
    case PP_3DAURA_3:
      this->RenderSoulParticle(wtm);
      break;
    case PP_WANDERING_FLAMES:
    case PP_WANDERING_FLAMES2:
      this->RenderTwinGlowSquares(wtm);
      break;
    case PP_ORBIT_FADE:
      this->RenderGlowSquare(wtm);
      break;
    case PP_SOULLINK:
      this->RenderSoulLink(wtm);
      break;
    case PP_SPIRAL_FADE:
      this->RenderLaunchEffects(wtm);
      break;
    case PP_PEONGUP:
      this->RenderPeongUp(wtm);
      break;
    case PP_PEONG:
      this->RenderPeong(wtm);
      break;
    case PP_GUMGANG: {
      this->RenderOrbitIcons(wtm, 1.0f, 100, 100, 255);
      break;
    }
    case PP_DOUBLEGUMGANG:
      this->RenderDoubleGumGang(wtm);
      break;
    case PP_3DCASTING:
    case PP_3DCASTING_2:
    case PP_3DCASTING_3:
    case PP_GI_1:
    case PP_GI_2:
    case PP_MAPPILLAR:
    case PP_GI_5:
    case PP_TELEPORTATION2:
    case PP_HEAL:
    case PP_PORTAL:
    case PP_3DCASTING_4:
    case PP_3DCASTING_5:
    case PP_FLOWERCAST:
    case PP_GI_EXPLOSION:
    case PP_ACIDDEMON:
    case PP_BREATHING_WAVE:
      this->Render3DCasting(wtm);
      break;
    case PP_GI_4:
    case PP_HEAL_LOW:
    case PP_GROUND_RING:
      this->Render3DCasting_LowPolygon(wtm);
      break;
    case PP_GI_3:
      this->Render3DCasting2(wtm);
      break;
    case PP_GRANDCROSS2:
      this->RenderGrandCross2(wtm);
      break;
    case PP_SLASH1:
      this->RenderSlash1(wtm);
      break;
    case PP_RECT_UP:
      this->RenderRectUp(wtm);
      break;
    case PP_RECT_UP2:
      this->RenderRectUp2(wtm);
      break;
    case PP_COLOR_PANEL:
      this->RenderColorPanel(wtm);
      break;
    case PP_INTIMIDATE:
      this->RenderOrbitSquare(wtm);
      break;
    case PP_TEIHIT1:
      this->RenderRotatedPlate(wtm);
      break;
    case PP_SOULBREAKER:
    case PP_SOULBREAKER2:
      this->RenderFloorSquare(wtm);
      break;
    case PP_STIN:
    case PP_STIN2:
    case PP_STIN4:
      this->RenderFloorSquare2(wtm);
      break;
    case PP_STIN5:
      this->RenderRotatedRing(wtm);
      break;
    case PP_SMA:
      this->RenderSMA3(wtm);
      break;
    case PP_AIRTEXTURE:
      this->RenderRing(wtm);
      break;
    case PP_CHOOKGI:
      this->RenderLayeredGlow(wtm);
      break;
    case PP_DRIFTING_SPARKS:
      this->RenderPillarSquares(wtm);
      break;
    case PP_TWIN_FACING_SQUARES:
      this->RenderTwinFacingSquares(wtm);
      break;
    case PP_CLOUD:
    case PP_SHIELDBOOMERANG:
    case PP_TEIHIT2:
    case PP_BOTTOM:
    case PP_BOTTOMOUT:
    case PP_THROWITEM:
    case PP_FIRSTAID:
    case PP_PARTICLE_UP:
    case PP_PRESSURE:
    case PP_TANJI2:
    case PP_SHIELDBOOMERANG3:
    case PP_TWILIGHT:
    case PP_BUBBLE_DROP:
      this->RenderFieldPanel(wtm);
      break;
    case PP_HOVER_FOLLOW:
      this->RenderJitterQuads(wtm);
      break;
    case PP_RANDOM_SPIN:
      this->RenderSpinSquares(wtm);
      break;
    case PP_EFFECTTEXTURE:
    case PP_EFFECTTEXTURE2:
    case PP_EFFECTTEXTURE_ANI:
    case PP_FRAME_FADE:
      this->RenderTeiFacingSlots(wtm);
      break;
    case PP_GLOW_FOLLOW:
      this->RenderPolygonFrames(wtm);
      break;
    case PP_RISE_FOLLOW:
      this->RenderTaperedQuad(wtm);
      break;
    case PP_ANIMATED_FLASH:
      this->RenderSpiralBlades(wtm);
      break;
    case PP_BLADE_TRAIL:
      this->RenderBladeTrail(wtm);
      break;
    case PP_CHEMICALPROTECTION:
      this->RenderChemical(wtm);
      break;
    case PP_BASH3D:
      this->RenderFanBeam(wtm);
      break;
    case PP_SPIRAL_COLLAPSE:
      this->RenderBladeQuads(wtm);
      break;
    case PP_FAN_SLICE:
      this->RenderFanSlice(wtm);
      break;
    case PP_FAN_WEDGE:
      this->RenderFanWedge(wtm);
      break;
    case PP_FRAME_SCROLL:
      this->RenderFanTrail(wtm);
      break;
    case PP_CURVED_FAN_TRAIL:
      this->RenderCurvedFanTrail(wtm);
      break;
    case PP_FOLDING_RIBBON:
      this->RenderFoldingRibbon(wtm);
      break;
    case PP_CHEMICAL2:
      this->RenderFloorRect(wtm);
      break;
    case PP_CHEMICAL3:
      this->RenderGroundBar(wtm);
      break;
    case PP_BLADE_FINS:
      this->RenderBladeFins(wtm);
      break;
    case PP_GROUNDSAMPLE:
      this->RenderMagicTarget(wtm);
      break;
    case PP_CALLZONE:
      this->RenderHalfSphere2(wtm);
      break;
    case PP_BLIND:
      this->RenderBlind(wtm);
      break;
    case PP_POISON:
      this->RenderGrid(wtm);
      break;
    case PP_COLORED_FLASH:
      this->RenderColoredFlash(wtm);
      break;
    case PP_POKJUK:
      this->RenderTrailSquares(wtm);
      break;
    case PP_LINELINK:
      this->RenderTube(wtm);
      break;
    case PP_TRIPLEATTACK:
      this->RenderPentaRing(wtm);
      break;
    case PP_FOREST:
      this->RenderPentagon(wtm);
      break;
    case PP_BOBBING:
      this->RenderBobbing(wtm);
      break;
    case PP_WATERFALL:
      this->RenderScrollColumn(wtm);
      break;
    case PP_WATERFALL_PANELS:
      this->RenderStandingPanels(wtm);
      break;
    case PP_RAINBOW:
      this->RenderRainbow(wtm);
      break;
    case PP_LIGHTSPHERE:
      this->RenderBeam(wtm);
      break;
    case PP_BOTTOM2:
      this->RenderColorPlane(wtm);
      break;
    case PP_3DSPLINE:
    case PP_3DSPIRAL:
      this->RenderRecordQuads(wtm);
      break;
    case PP_3DSPHERE:
      this->RenderSphere(wtm);
      break;
    case PP_3DFLASH:
      this->Render3DFlash(wtm);
      break;
    case PP_3DLINE:
      this->Render3DLine(wtm);
      break;
    case PP_GLOW_DISC:
      this->RenderGlowDisc(wtm);
      break;
  }
}

// OFFSET: 0x00BE4210
// FUNCTION: fn_19923
__declspec(safebuffers) void CEffectPrim::RenderTeiRect(
  int* rpCnt, short alpha, vector3d vec1, vector3d vec2, vector3d vec3, vector3d vec4, matrix& wtm, short pw, char tn, char f1, unsigned char r,
  unsigned char g, unsigned char b, float ty1, float ty2, float tx, float tx2, char extra
) {
  const CRagEffect& master = *this->state.master;
  const int blend = pw != 0 ? 6 : 2;
  const int red = master.colorChannels[0] != -1 ? static_cast<unsigned char>(master.colorChannels[0]) : r;
  const int green = master.colorChannels[1] != -1 ? static_cast<unsigned char>(master.colorChannels[1]) : g;
  const int blue = master.colorChannels[2] != -1 ? static_cast<unsigned char>(master.colorChannels[2]) : b;
  int destBlend = master.colorChannels[3];
  if (destBlend == -1) {
    destBlend = blend;
  }

  if (*rpCnt >= 510) {
    return;
  }

  const std::uint32_t color = static_cast<std::uint32_t>(((((alpha << 8) + static_cast<unsigned char>(red)) << 8) + static_cast<unsigned char>(green)) << 8) +
                              static_cast<unsigned char>(blue);

  if (f1 == 0) {
    const vector3d& position = this->placement.position;
    vec1 += position;
    vec2 += position;
    vec3 += position;
    vec4 += position;
  }

  if (10 == pw) {
    this->state.triangles[*rpCnt].sourceBlend = 2;
    this->state.triangles[*rpCnt].destinationBlend = 1;
  } else if (99 == pw) {
    this->state.triangles[*rpCnt].sourceBlend = 5;
    this->state.triangles[*rpCnt].destinationBlend = 6;
  } else {
    this->state.triangles[*rpCnt].sourceBlend = 5;
    this->state.triangles[*rpCnt].destinationBlend = destBlend;
  }
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = tx;
  this->state.triangles[*rpCnt].vertices[0].v = ty2;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec2);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = tx2;
  this->state.triangles[*rpCnt].vertices[1].v = ty2;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = tx2;
  this->state.triangles[*rpCnt].vertices[2].v = ty1;
  this->state.triangles[*rpCnt].texture = this->state.textures[tn];

  if (extra == 1) {
    for (int index = 0; index < 3; ++index) {
      this->state.triangles[*rpCnt].vertices[index].z = 1e-09f;
      this->state.triangles[*rpCnt].vertices[index].rhw = 1.0f;
    }
  } else if (extra == 2) {
    for (int index = 0; index < 3; ++index) {
      this->state.triangles[*rpCnt].vertices[index].rhw += 0.000045f;
      this->state.triangles[*rpCnt].vertices[index].z = RhwToDepth(this->state.triangles[*rpCnt].vertices[index].rhw);
    }
  } else if (extra == 3) {
    RagEffectFaceVertex vertex = TransformVert(wtm, this->placement.position);
    const float width = std::fabs(this->state.triangles[*rpCnt].vertices[0].x - this->state.triangles[*rpCnt].vertices[1].x) * g_depthAverageHalf;
    this->state.triangles[*rpCnt].vertices[0].x = vertex.x + width;
    this->state.triangles[*rpCnt].vertices[1].x = vertex.x - width;
    this->state.triangles[*rpCnt].vertices[2].x = vertex.x - width;

    for (int index = 0; index < 3; ++index) {
      this->state.triangles[*rpCnt].vertices[index].y += static_cast<float>(-30 * g_renderer->viewport.height / 480) * this->render.distanceScale;
    }

    for (int index = 0; index < 3; ++index) {
      this->state.triangles[*rpCnt].vertices[index].z = 1e-09f;
      this->state.triangles[*rpCnt].vertices[index].rhw = 1.0f;
    }
  }

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }

  if (10 == pw) {
    this->state.triangles[*rpCnt].sourceBlend = 2;
    this->state.triangles[*rpCnt].destinationBlend = 1;
  } else if (99 == pw) {
    this->state.triangles[*rpCnt].sourceBlend = 5;
    this->state.triangles[*rpCnt].destinationBlend = 6;
  } else {
    this->state.triangles[*rpCnt].sourceBlend = 5;
    this->state.triangles[*rpCnt].destinationBlend = destBlend;
  }
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec4);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = tx;
  this->state.triangles[*rpCnt].vertices[0].v = ty1;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = tx2;
  this->state.triangles[*rpCnt].vertices[1].v = ty1;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = tx;
  this->state.triangles[*rpCnt].vertices[2].v = ty2;
  this->state.triangles[*rpCnt].texture = this->state.textures[tn];

  if (extra == 1) {
    for (int index = 0; index < 3; ++index) {
      this->state.triangles[*rpCnt].vertices[index].z = 1e-09f;
      this->state.triangles[*rpCnt].vertices[index].rhw = 1.0f;
    }
  } else if (extra == 2) {
    for (int index = 0; index < 3; ++index) {
      this->state.triangles[*rpCnt].vertices[index].rhw += 0.000045f;
      this->state.triangles[*rpCnt].vertices[index].z = RhwToDepth(this->state.triangles[*rpCnt].vertices[index].rhw);
    }
  } else if (extra == 3) {
    RagEffectFaceVertex vertex = TransformVert(wtm, this->placement.position);
    const float width = std::fabs(this->state.triangles[*rpCnt].vertices[0].x - this->state.triangles[*rpCnt].vertices[1].x) * g_depthAverageHalf;
    this->state.triangles[*rpCnt].vertices[0].x = vertex.x + width;
    this->state.triangles[*rpCnt].vertices[1].x = vertex.x - width;
    this->state.triangles[*rpCnt].vertices[2].x = vertex.x + width;

    for (int index = 0; index < 3; ++index) {
      RenderTriangle& triangle = this->state.triangles[*rpCnt];
      triangle.vertices[index].y += static_cast<float>(-30 * g_renderer->viewport.height / 480) * this->render.distanceScale;
    }

    for (int index = 0; index < 3; ++index) {
      this->state.triangles[*rpCnt].vertices[index].z = 1e-09f;
      this->state.triangles[*rpCnt].vertices[index].rhw = 1.0f;
    }
  }

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }
}

// OFFSET: 0x00BE3B50
// FUNCTION: fn_51477
__declspec(safebuffers) void CEffectPrim::RenderTeiStrip(
  int* rpCnt, int texPart, short alphaB, short alphaT, vector3d vec1, vector3d vec2, vector3d vec3, vector3d vec4, matrix& wtm, char tn
) {
  if (*rpCnt >= 510) {
    return;
  }

  int alpha = alphaB;
  int blend = 2;
  int red = 255;
  int green = 255;
  int blue = 255;
  float textureU = 1.0f;

  switch (static_cast<int>(this->state.size)) {
  case TEI_RECT_WHITE_ALPHA_BLEND:
    blend = 6;
    break;
  case TEI_RECT_PALE_RED:
    red = 255;
    green = 175;
    blue = 175;
    break;
  case TEI_RECT_PALE_BLUE_ALPHA_BLEND:
    red = 195;
    green = 195;
    blue = 255;
    blend = 6;
    break;
  case TEI_RECT_FAINT_WHITE_ALPHA_BLEND:
    alpha = 80;
    blend = 6;
    break;
  case TEI_RECT_SOFT_BLUE:
    red = 100;
    green = 100;
    blue = 255;
    break;
  case TEI_RECT_SOFT_RED:
    red = 255;
    green = 100;
    blue = 100;
    break;
  case TEI_RECT_SOFT_GREEN:
    red = 100;
    green = 255;
    blue = 100;
    break;
  case TEI_RECT_PALE_YELLOW:
    red = 255;
    green = 255;
    blue = 170;
    break;
  case TEI_RECT_MUTED_GREEN:
    red = 140;
    green = 210;
    blue = 140;
    break;
  case TEI_RECT_ROSE_PINK:
    red = 255;
    green = 89;
    blue = 182;
    break;
  case TEI_RECT_LAVENDER_BLUE:
    red = 170;
    green = 170;
    blue = 255;
    break;
  case TEI_RECT_DARK_GRAY_ALPHA_BLEND:
    red = 50;
    green = 50;
    blue = 50;
    blend = 6;
    break;
  case TEI_RECT_MAGENTA_ALPHA_BLEND:
    red = 255;
    green = 50;
    blue = 255;
    blend = 6;
    break;
  case TEI_RECT_BLUE_ALPHA_BLEND:
    red = 120;
    green = 120;
    blue = 255;
    blend = 6;
    break;
  case TEI_RECT_BRIGHT_GREEN:
    red = 10;
    green = 255;
    blue = 10;
    break;
  case TEI_RECT_LIME_GREEN:
    red = 20;
    green = 255;
    blue = 20;
    break;
  case TEI_RECT_ICE_WHITE_CROPPED:
    red = 250;
    green = 250;
    blue = 255;
    textureU = 0.9f;
    blend = 6;
    break;
  default:
    break;
  }

  const std::uint32_t color = (((((alpha << 8) + red) << 8) + green) << 8) + blue;
  float top = static_cast<float>(texPart) / 21.0f;
  if (texPart == 0) {
    top = 0.0f;
  }
  const float bottom = static_cast<float>(texPart + 1) / 21.0f;

  const vector3d& position = this->placement.position;
  vec1 += position;
  vec2 += position;
  vec3 += position;
  vec4 += position;

  this->state.triangles[*rpCnt].sourceBlend = 5;
  this->state.triangles[*rpCnt].destinationBlend = blend;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = textureU;
  this->state.triangles[*rpCnt].vertices[0].v = top;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec2);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = textureU;
  this->state.triangles[*rpCnt].vertices[1].v = bottom;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = 0.0f;
  this->state.triangles[*rpCnt].vertices[2].v = bottom;
  this->state.triangles[*rpCnt].texture = this->state.textures[tn];

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }

  this->state.triangles[*rpCnt].sourceBlend = 5;
  this->state.triangles[*rpCnt].destinationBlend = blend;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec4);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = 0.0f;
  this->state.triangles[*rpCnt].vertices[0].v = top;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = 0.0f;
  this->state.triangles[*rpCnt].vertices[1].v = bottom;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = textureU;
  this->state.triangles[*rpCnt].vertices[2].v = top;
  this->state.triangles[*rpCnt].texture = this->state.textures[tn];

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }
}

// OFFSET: 0x00BE4C60
// FUNCTION: fn_19924
__declspec(safebuffers) void CEffectPrim::RenderTeiRect(
  int* rpCnt, int texPart, short alphaB, short alphaT, vector3d vec1, vector3d vec2, vector3d vec3, vector3d vec4, matrix& wtm, char pw
) {
  if (*rpCnt >= 510) {
    return;
  }

  int blend = 2;
  unsigned char red = 255;
  unsigned char green = 255;
  unsigned char blue = 255;
  int alpha = alphaB;
  float textureV = g_projectionDepthNumerator;

  switch (static_cast<int>(this->state.size)) {
  case TEI_RECT_WHITE_ALPHA_BLEND:
    blend = 6;
    break;
  case TEI_RECT_PALE_RED:
    red = 255;
    green = 175;
    blue = 175;
    break;
  case TEI_RECT_PALE_BLUE_ALPHA_BLEND:
    red = 195;
    green = 195;
    blue = 255;
    blend = 6;
    break;
  case TEI_RECT_FAINT_WHITE_ALPHA_BLEND:
    alpha = 80;
    blend = 6;
    break;
  case TEI_RECT_SOFT_BLUE:
    red = 100;
    green = 100;
    blue = 255;
    break;
  case TEI_RECT_SOFT_RED:
    red = 255;
    green = 100;
    blue = 100;
    break;
  case TEI_RECT_SOFT_GREEN:
    red = 100;
    green = 255;
    blue = 100;
    break;
  case TEI_RECT_PALE_YELLOW:
    red = 255;
    green = 255;
    blue = 170;
    break;
  case TEI_RECT_MUTED_GREEN:
    red = 140;
    green = 210;
    blue = 140;
    break;
  case TEI_RECT_ROSE_PINK:
    red = 255;
    green = 89;
    blue = 182;
    break;
  case TEI_RECT_LAVENDER_BLUE:
    red = 170;
    green = 170;
    blue = 255;
    break;
  case TEI_RECT_DARK_GRAY_ALPHA_BLEND:
    red = 50;
    green = 50;
    blue = 50;
    blend = 6;
    break;
  case TEI_RECT_MAGENTA_ALPHA_BLEND:
    red = 255;
    green = 50;
    blue = 255;
    blend = 6;
    break;
  case TEI_RECT_BLUE_ALPHA_BLEND:
    red = 120;
    green = 120;
    blue = 255;
    blend = 6;
    break;
  case TEI_RECT_BRIGHT_GREEN:
    red = 10;
    green = 255;
    blue = 10;
    break;
  case TEI_RECT_LIME_GREEN:
    red = 20;
    green = 255;
    blue = 20;
    break;
  case TEI_RECT_BLUE:
    red = 0;
    green = 0;
    blue = 255;
    break;
  case TEI_RECT_RED:
    red = 255;
    green = 0;
    blue = 0;
    break;
  case TEI_RECT_GREEN:
    red = 0;
    green = 255;
    blue = 0;
    break;
  case TEI_RECT_YELLOW:
    red = 255;
    green = 255;
    blue = 0;
    break;
  case TEI_RECT_MAGENTA:
    red = 255;
    green = 0;
    blue = 255;
    break;
  case TEI_RECT_CYAN:
    red = 0;
    green = 255;
    blue = 255;
    break;
  case TEI_RECT_STEEL_BLUE_ALPHA_BLEND:
    red = 41;
    green = 94;
    blue = 188;
    blend = 6;
    break;
  case TEI_RECT_DARK_BLUE:
    red = 10;
    green = 66;
    blue = 114;
    break;
  case TEI_RECT_CERULEAN:
    red = 35;
    green = 146;
    blue = 185;
    break;
  case TEI_RECT_LIGHT_BLUE:
    red = 164;
    green = 205;
    blue = 254;
    break;
  case TEI_RECT_SKY_BLUE:
    red = 84;
    green = 169;
    blue = 205;
    break;
  case TEI_RECT_BLUE_VIOLET:
    red = 108;
    green = 26;
    blue = 255;
    break;
  case TEI_RECT_YELLOW_GREEN:
    red = 177;
    green = 255;
    blue = 58;
    break;
  case TEI_RECT_DEEP_VIOLET:
    red = 85;
    green = 30;
    blue = 185;
    break;
  case TEI_RECT_PEACH:
    red = 244;
    green = 187;
    blue = 124;
    break;
  case TEI_RECT_BLACK_ALPHA_BLEND:
    red = green = blue = 0;
    blend = 6;
    break;
  case TEI_RECT_VIVID_BLUE:
    red = 70;
    green = 70;
    blue = 255;
    break;
  case TEI_RECT_DEEP_BLUE:
    red = 30;
    green = 30;
    blue = 255;
    break;
  case TEI_RECT_CHARCOAL_ALPHA_BLEND:
    red = 43;
    green = 40;
    blue = 46;
    blend = 6;
    break;
  case TEI_RECT_SEA_GREEN_ALPHA_BLEND:
    red = 125;
    green = 182;
    blue = 160;
    blend = 6;
    break;
  case TEI_RECT_BRICK_RED_ALPHA_BLEND:
    red = 180;
    green = 55;
    blue = 30;
    blend = 6;
    break;
  case TEI_RECT_AZURE:
    red = 65;
    green = 141;
    blue = 231;
    break;
  case TEI_RECT_RUST_RED:
    red = 164;
    green = 47;
    blue = 29;
    break;
  case TEI_RECT_DARK_GOLD:
    red = 172;
    green = 154;
    blue = 56;
    break;
  case TEI_RECT_MAROON:
    red = 80;
    green = 20;
    blue = 20;
    break;
  case TEI_RECT_COPPER:
    red = 200;
    green = 130;
    blue = 84;
    break;
  case TEI_RECT_AMBER:
    red = 255;
    green = 198;
    blue = 91;
    break;
  case TEI_RECT_ICE_WHITE_CROPPED:
    red = 250;
    green = 250;
    blue = 255;
    textureV = 0.9f;
    blend = 6;
    break;
  default:
    break;
  }

  const CRagEffect& master = *this->state.master;
  const int finalRed = master.colorChannels[0] != -1 ? static_cast<unsigned char>(master.colorChannels[0]) : red;
  const int finalGreen = master.colorChannels[1] != -1 ? static_cast<unsigned char>(master.colorChannels[1]) : green;
  const int finalBlue = master.colorChannels[2] != -1 ? static_cast<unsigned char>(master.colorChannels[2]) : blue;
  const int destBlend = master.colorChannels[3] != -1 ? master.colorChannels[3] : blend;
  const std::uint32_t color =
    (((((static_cast<std::uint32_t>(alpha) << 8) + static_cast<unsigned char>(finalRed)) << 8) + static_cast<unsigned char>(finalGreen)) << 8) +
    static_cast<unsigned char>(finalBlue);

  float right;
  float left;
  if (texPart >= 100) {
    if (texPart == 100) {
      left = 0.35f;
      right = 0.45f;
    } else if (texPart == 101) {
      left = 0.45f;
      right = 0.55f;
    } else {
      left = 0.55f;
      right = 0.65f;
    }
  } else {
    left = static_cast<float>(texPart) / 21.0f;
    if (texPart == 0) {
      left = 0.0f;
    }
    right = static_cast<float>(texPart + 1) / 21.0f;
  }

  const vector3d& position = this->placement.position;
  vec1 += position;
  vec2 += position;
  vec3 += position;
  vec4 += position;

  this->state.triangles[*rpCnt].sourceBlend = 5;
  this->state.triangles[*rpCnt].destinationBlend = destBlend;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = left;
  this->state.triangles[*rpCnt].vertices[0].v = textureV;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec2);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = right;
  this->state.triangles[*rpCnt].vertices[1].v = textureV;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = right;
  this->state.triangles[*rpCnt].vertices[2].v = 0.0f;
  this->state.triangles[*rpCnt].texture = this->state.textures[pw];

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }

  this->state.triangles[*rpCnt].sourceBlend = 5;
  this->state.triangles[*rpCnt].destinationBlend = destBlend;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec4);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = left;
  this->state.triangles[*rpCnt].vertices[0].v = 0.0f;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = right;
  this->state.triangles[*rpCnt].vertices[1].v = 0.0f;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = left;
  this->state.triangles[*rpCnt].vertices[2].v = textureV;
  this->state.triangles[*rpCnt].texture = this->state.textures[pw];

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }
}

// OFFSET: 0x00BE5640
// FUNCTION: fn_19925
__declspec(safebuffers) void CEffectPrim::RenderTeiRect(
  int* rpCnt, int texPart, short alphaB, short alphaT, vector3d vec1, vector3d vec2, vector3d vec3, vector3d vec4, matrix& wtm, char pw, unsigned char r,
  unsigned char g, unsigned char b
) {
  const CRagEffect& master = *this->state.master;
  const int blend = pw != 0 ? 6 : 2;
  const int red = master.colorChannels[0] != -1 ? static_cast<unsigned char>(master.colorChannels[0]) : r;
  const int green = master.colorChannels[1] != -1 ? static_cast<unsigned char>(master.colorChannels[1]) : g;
  const int blue = master.colorChannels[2] != -1 ? static_cast<unsigned char>(master.colorChannels[2]) : b;
  const int destBlend = master.colorChannels[3] == -1 ? blend : master.colorChannels[3];

  if (*rpCnt >= 510) {
    return;
  }

  const std::uint32_t color =
    (((((static_cast<std::uint32_t>(alphaB) << 8) + static_cast<unsigned char>(red)) << 8) + static_cast<unsigned char>(green)) << 8) +
    static_cast<unsigned char>(blue);
  float top = static_cast<float>(texPart) / 21.0f;
  if (texPart == 0) {
    top = 0.0f;
  }
  const float bottom = static_cast<float>(texPart + 1) / 21.0f;

  const vector3d& position = this->placement.position;
  vec1 += position;
  vec2 += position;
  vec3 += position;
  vec4 += position;

  this->state.triangles[*rpCnt].sourceBlend = 5;
  this->state.triangles[*rpCnt].destinationBlend = destBlend;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = 1.0f;
  this->state.triangles[*rpCnt].vertices[0].v = top;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec2);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = 1.0f;
  this->state.triangles[*rpCnt].vertices[1].v = bottom;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = 0.0f;
  this->state.triangles[*rpCnt].vertices[2].v = bottom;
  this->state.triangles[*rpCnt].texture = this->state.textures[0];

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }

  this->state.triangles[*rpCnt].sourceBlend = 5;
  this->state.triangles[*rpCnt].destinationBlend = destBlend;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[0]) = TransformVert(wtm, vec4);
  this->state.triangles[*rpCnt].vertices[0].diffuse = color;
  this->state.triangles[*rpCnt].vertices[0].u = 0.0f;
  this->state.triangles[*rpCnt].vertices[0].v = top;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[1]) = TransformVert(wtm, vec3);
  this->state.triangles[*rpCnt].vertices[1].diffuse = color;
  this->state.triangles[*rpCnt].vertices[1].u = 0.0f;
  this->state.triangles[*rpCnt].vertices[1].v = bottom;
  reinterpret_cast<RagEffectFaceVertex&>(this->state.triangles[*rpCnt].vertices[2]) = TransformVert(wtm, vec1);
  this->state.triangles[*rpCnt].vertices[2].diffuse = color;
  this->state.triangles[*rpCnt].vertices[2].u = 1.0f;
  this->state.triangles[*rpCnt].vertices[2].v = top;
  this->state.triangles[*rpCnt].texture = this->state.textures[0];

  if (this->state.triangles[*rpCnt].Visible()) {
    g_renderer->SubmitTriangle(this->state.triangles[*rpCnt], this->state.renderFlag);
    ++*rpCnt;
  }
}

// OFFSET: 0x00BE5BB0
// FUNCTION: fn_19926
void CEffectPrim::RenderPentaRing(matrix& wtm) {
  vector3d vec1;
  ZeroVector(vec1);
  vector3d vec3;
  ZeroVector(vec3);
  vector3d vec2;
  ZeroVector(vec2);
  vector3d vec4;
  ZeroVector(vec4);
  int rpCnt = 0;
  float radius;
  short angle;
  int alpha;
  int i;
  int j;
  float rx;
  float rz;
  float ry;
  float tx;
  int ec;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      angle = this->state.slots[ec].rotStart;
      angle += 90;
      angle %= 360;

      for (j = 0; j < 2; j++) {
        for (i = 0; i <= 5; i++) {
          if (j == 0) {
            radius = this->state.slots[ec].maxHeight;
          } else if (j == 1) {
            if (this->state.slots[ec].height[4] == 3) {
              radius = this->state.slots[ec].maxHeight * 2;
            } else {
              radius = this->state.slots[ec].maxHeight + 0.25f;
            }
          }

          rx = radius * g_cosTable[i * 72];
          ry = radius * g_sinTable[i * 72];

          tx = rx;

          rx = tx * g_cosTable[angle];
          rz = tx * g_sinTable[angle];

          vec2 = this->state.slots[ec].vecBNow;
          vec2.x += rx;
          vec2.y += ry - this->state.slots[ec].height[0];
          vec2.z += rz;

          vec4 = this->state.slots[ec].vecTNow;
          vec4.x += rx;
          vec4.y += ry - this->state.slots[ec].height[0];
          vec4.z += rz;

          if (i > 0) {
            if (j == 0) {
              alpha = this->state.slots[ec].alphaB;
              if (this->state.slots[ec].height[4] == 2) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 1, 0, 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (this->state.slots[ec].height[4] == 3) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 1, 0, 1, 255, 89, 182, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (this->state.slots[ec].height[4] == 4) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 1, 0, 1, 55, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
              } else if (this->state.slots[ec].height[4] == 5) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 1, 0, 1, 55, 55, 55, 0.0f, 1.0f, 0.0f, 1.0f, 1);
              } else {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 1, 0, 1, 255, 255, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              }
            } else if (j == 1) {
              alpha = this->state.slots[ec].alphaB;
              if (this->state.slots[ec].height[4] == 2) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (this->state.slots[ec].height[4] == 3) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 255, 89, 182, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (this->state.slots[ec].height[4] == 4) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 55, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
              } else if (this->state.slots[ec].height[4] == 5) {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 55, 55, 55, 0.0f, 1.0f, 0.0f, 1.0f, 1);
              } else {
                this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 255, 255, 200, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              }
            }
          }

          vec1 = vec2;
          vec3 = vec4;
        }
      }
    }
  }
}

// OFFSET: 0x00BE60C0
// FUNCTION: fn_19927
void CEffectPrim::RenderScrollColumn(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int alpha;
  int ec;
  int i;
  int turn;
  int speed;
  int addtn;
  int tn;
  float scroll;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      speed = this->state.slots[ec].maxHeight;

      if (speed == 0) {
        scroll = 40;
        turn = 0;
        speed = 1;
      } else {
        turn = this->state.slots[ec].process % (speed * 3);
        scroll = this->state.slots[ec].process % speed;
        scroll *= 40;
        scroll /= speed;
      }

      if (this->state.slots[ec].flag1[1] == 1) {
        scroll = 40 - scroll;
      } else if (this->state.slots[ec].flag1[1] == 10) {
        scroll = 40 - scroll;
      }

      for (i = 0; i < 5; i++) {
        if (speed == 1 && i > 0) {
          break;
        }

        vec1.x = -this->state.slots[ec].distance * 0.5f;
        vec1.y = -this->state.slots[ec].height[i] + scroll;
        vec1.z = this->state.slots[ec].vecBNow.z;

        vec2.x = -this->state.slots[ec].distance * 0.5f;
        vec2.y = -this->state.slots[ec].height[i + 1] + scroll;
        vec2.z = this->state.slots[ec].vecBNow.z;

        vec3.x = this->state.slots[ec].distance * 0.5f;
        vec3.y = -this->state.slots[ec].height[i + 1] + scroll;
        vec3.z = this->state.slots[ec].vecBNow.z;

        vec4.x = this->state.slots[ec].distance * 0.5f;
        vec4.y = -this->state.slots[ec].height[i] + scroll;
        vec4.z = this->state.slots[ec].vecBNow.z;

        if (this->state.slots[ec].flag1[2] > 10) {
          vec1.y = vec1.y * 10.0f / this->state.slots[ec].flag1[2];
          vec2.y = vec2.y * 10.0f / this->state.slots[ec].flag1[2];
          vec3.y = vec3.y * 10.0f / this->state.slots[ec].flag1[2];
          vec4.y = vec4.y * 10.0f / this->state.slots[ec].flag1[2];
        }

        if (this->state.slots[ec].flag1[0] == 1) {
          float temp;
          temp = vec1.x;
          vec1.x = vec1.z;
          vec1.z = temp;

          temp = vec2.x;
          vec2.x = vec2.z;
          vec2.z = temp;

          temp = vec4.x;
          vec4.x = vec4.z;
          vec4.z = temp;

          temp = vec3.x;
          vec3.x = vec3.z;
          vec3.z = temp;
        }

        alpha = this->state.slots[ec].alphaB;

        tn = i % 3;

        addtn = turn;
        addtn /= speed;

        if (this->state.slots[ec].flag1[1] == 1 || this->state.slots[ec].flag1[1] == 10) {
          tn -= addtn;
          while (tn < 0)
            tn += 3;
        } else {
          tn += addtn;
          if (tn > 2)
            tn -= 3;
        }

        if (i == 0) {
          float h, Ty1;
          Ty1 = (scroll * 0.025f);

          h = vec1.y - vec2.y;
          vec1.y -= (h * Ty1);
          vec4.y = vec1.y;

          if (this->state.slots[ec].flag1[1] == 1)
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 0, tn, 0, 55, 55, 255, Ty1, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].flag1[1] == 10)
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 0, tn, 0, 255, 55, 255, Ty1, 1.0f, 0.0f, 1.0f, 0);
          else
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 1, tn, 0, 255, 255, 255, Ty1, 1.0f, 0.0f, 1.0f, 0);
        } else if (i == 4) {
          float h, Ty2;
          Ty2 = (scroll * 0.025f);

          h = vec1.y - vec2.y;
          vec2.y += (h * (1.0f - Ty2));
          vec3.y = vec2.y;
          if (this->state.slots[ec].flag1[1] == 1)
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 0, tn, 0, 55, 55, 255, 0.0f, Ty2, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].flag1[1] == 10)
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 0, tn, 0, 255, 55, 255, 0.0f, Ty2, 0.0f, 1.0f, 0);
          else
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 1, tn, 0, 255, 255, 255, 0.0f, Ty2, 0.0f, 1.0f, 0);
        } else {
          if (this->state.slots[ec].flag1[1] == 1)
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 0, tn, 0, 55, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].flag1[1] == 10)
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 0, tn, 0, 255, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else
            this->RenderTeiRect(&rpCnt, alpha, vec2, vec3, vec4, vec1, wtm, 1, tn, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
      }
    }
  }
}

// OFFSET: 0x00BE65A0
// FUNCTION: fn_19928
void CEffectPrim::RenderRiseArc(matrix& wtm) {
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const int step = this->state.slots[ec].fullDisplayAngle / 21;
    int i = 0;
    for (int offset = 0; offset < this->state.slots[ec].fullDisplayAngle; offset += step) {
      int angle = this->state.slots[ec].rotStart + offset;
      angle %= 360;
      if (this->state.slots[ec].fullDisplayAngle == 360 && i == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cosine = g_cosTable[angle];
      const float sine = g_sinTable[angle];
      this->state.slots[ec].vecBNow.x = cosine * this->state.slots[ec].distance;
      this->state.slots[ec].vecBNow.z = sine * this->state.slots[ec].distance;
      this->state.slots[ec].vecBNow.y = -this->state.slots[ec].maxHeight;

      const float riseX = g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[i];
      const float riseY = g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[i];
      this->state.slots[ec].vecTNow.x = this->state.slots[ec].vecBNow.x + cosine * riseX;
      this->state.slots[ec].vecTNow.z = this->state.slots[ec].vecBNow.z + sine * riseX;
      this->state.slots[ec].vecTNow.y = -(riseY + this->state.slots[ec].maxHeight);

      if (i > 0) {
        this->RenderTeiRect(&rpCnt, i - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0);
      }

      ++i;
      if (i >= 21) {
        i = 20;
      }
      this->state.slots[ec].vecBPre = this->state.slots[ec].vecBNow;
      this->state.slots[ec].vecTPre = this->state.slots[ec].vecTNow;
    }
  }
}

// OFFSET: 0x00BE67E0
// FUNCTION: fn_19929
__declspec(safebuffers) void CEffectPrim::RenderFacingQuads(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  vector3d vec5;
  vector3d vec6;
  vector3d vec7;
  vector3d vec8;
  int rpCnt = 0;
  int count;
  int angle;
  float rx;
  int ec;

  angle = 45;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (ec = 0; ec < slotCount; ec++) {
    if (this->state.slots[ec].life == 1) {
      rx = this->state.slots[ec].distance;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec1.x = cs1 * rx;
      vec1.z = sn1 * rx;
      vec1.y = 0;

      cs1 = g_cosTable[angle + 90];
      sn1 = g_sinTable[angle + 90];
      vec2.x = cs1 * rx;
      vec2.z = sn1 * rx;
      vec2.y = 0;

      cs1 = g_cosTable[angle + 180];
      sn1 = g_sinTable[angle + 180];
      vec3.x = cs1 * rx;
      vec3.z = sn1 * rx;
      vec3.y = 0;

      cs1 = g_cosTable[angle + 270];
      sn1 = g_sinTable[angle + 270];
      vec4.x = cs1 * rx;
      vec4.z = sn1 * rx;
      vec4.y = 0;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      vec5 = vec1;
      vec6 = vec2;
      vec7 = vec3;
      vec8 = vec4;

      vec1 = vec5 + this->state.slots[ec].vecBPre;
      vec2 = vec6 + this->state.slots[ec].vecBPre;
      vec3 = vec7 + this->state.slots[ec].vecBPre;
      vec4 = vec8 + this->state.slots[ec].vecBPre;

      count = this->state.slots[ec].flag1[11] * 2;
      if (count < 0)
        count = 0;
      if (this->state.slots[ec].flag1[5] == FACING_QUAD_PINK_RED)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_YELLOW)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_WHITE)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);

      vec1 = vec5 + this->state.slots[ec].vecBNow;
      vec2 = vec6 + this->state.slots[ec].vecBNow;
      vec3 = vec7 + this->state.slots[ec].vecBNow;
      vec4 = vec8 + this->state.slots[ec].vecBNow;

      count = this->state.slots[ec].flag1[12] * 2;
      if (count < 0)
        count = 0;
      if (this->state.slots[ec].flag1[5] == FACING_QUAD_PINK_RED)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_YELLOW)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_WHITE)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);

      vec1 = vec5 + this->state.slots[ec].vecTPre;
      vec2 = vec6 + this->state.slots[ec].vecTPre;
      vec3 = vec7 + this->state.slots[ec].vecTPre;
      vec4 = vec8 + this->state.slots[ec].vecTPre;

      count = this->state.slots[ec].flag1[13] * 2;
      if (count < 0)
        count = 0;
      if (this->state.slots[ec].flag1[5] == FACING_QUAD_PINK_RED)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_YELLOW)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_WHITE)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);

      vec1 = vec5 + this->state.slots[ec].vecTNow;
      vec2 = vec6 + this->state.slots[ec].vecTNow;
      vec3 = vec7 + this->state.slots[ec].vecTNow;
      vec4 = vec8 + this->state.slots[ec].vecTNow;

      count = this->state.slots[ec].flag1[14] * 2;
      if (count < 0)
        count = 0;
      if (this->state.slots[ec].flag1[5] == FACING_QUAD_PINK_RED)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_YELLOW)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[5] == FACING_QUAD_WHITE)
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else
        this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BD2AB0
// FUNCTION: fn_19875
void CEffectPrim::RenderHalfSphere2(matrix& wtm) {
  float cs1;
  float sn1;
  int rpCnt = 0;
  int order;
  int count;
  int countY;
  int angle;
  int basicAngle;
  int yAngle;
  float rx;
  float ry;
  float rz;
  int ec;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1) {
      basicAngle = this->state.slots[ec].fullDisplayAngle;
      basicAngle /= 10;

      yAngle = 360;
      yAngle /= 10;

      order = 0;

      for (countY = 0; countY < 360; countY += yAngle) {
        for (count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
          angle = count + this->state.slots[ec].rotStart;
          angle %= 360;

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          this->state.slots[ec].vecBNow.x = cs1 * this->state.slots[ec].distance;
          this->state.slots[ec].vecBNow.z = sn1 * this->state.slots[ec].distance;
          this->state.slots[ec].vecBNow.y = -0;

          rx = g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];
          ry = g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];

          rz = sn1 * rx;
          rx = cs1 * rx;

          this->state.slots[ec].vecTNow.x = this->state.slots[ec].vecBNow.x + rx;
          this->state.slots[ec].vecTNow.z = this->state.slots[ec].vecBNow.z + rz;
          this->state.slots[ec].vecTNow.y = -(ry);

          if (order > 0) {
            this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0);
          }

          order++;
          if (order >= 21) {
            order = 20;
          }

          this->state.slots[ec].vecBPre = this->state.slots[ec].vecBNow;
          this->state.slots[ec].vecTPre = this->state.slots[ec].vecTNow;
        }
      }
    }
  }
}

// OFFSET: 0x00BDAC40
// FUNCTION: fn_19894
void CEffectPrim::RenderHalfSphere(matrix& wtm) {
  float cs1;
  float sn1;
  float cs2;
  float sn2;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int angle;
  int basicAngle;
  const int basicAngle2 = 18;
  float dist;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1) {
      basicAngle = this->state.slots[ec].fullDisplayAngle;
      basicAngle /= 10;

      for (int angle2 = 0; angle2 < 180; angle2 += basicAngle2) {
        for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
          angle = count + this->state.slots[ec].rotStart;
          if (angle >= 360) {
            angle -= 360;
          }

          if (this->state.slots[ec].fullDisplayAngle == 360) {
            if (count == this->state.slots[ec].fullDisplayAngle) {
              angle = this->state.slots[ec].rotStart;
            }
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          cs2 = g_cosTable[angle2];
          sn2 = g_sinTable[angle2];

          dist = this->state.slots[ec].distance;

          vec2.y = cs2 * dist;
          dist = sn2 * dist;

          vec2.x = cs1 * dist;
          vec2.z = sn1 * dist;
          vec2.y -= this->state.slots[ec].maxHeight;

          vec2.x += this->state.slots[ec].vecTNow.x;
          vec2.z += this->state.slots[ec].vecTNow.z;

          cs2 = g_cosTable[angle2 + basicAngle2];
          sn2 = g_sinTable[angle2 + basicAngle2];

          dist = this->state.slots[ec].distance;

          vec4.y = cs2 * dist;
          dist = sn2 * dist;

          vec4.x = cs1 * dist;
          vec4.z = sn1 * dist;
          vec4.y -= this->state.slots[ec].maxHeight;

          vec4.x += this->state.slots[ec].vecTNow.x;
          vec4.z += this->state.slots[ec].vecTNow.z;

          if (count > 0) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 1, 0, 0, 250, 250, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          }

          vec1 = vec2;
          vec3 = vec4;
        }
      }
    }
  }
}

// OFFSET: 0x00BDAEF0
// FUNCTION: fn_19895
void CEffectPrim::RenderHermode(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1) {
      continue;
    }

    const float rx = slot.distance * 0.1f * (g_sinTable[slot.riseAngle] + 1.0f);
    int angle = slot.rotStart;
    float cs = g_cosTable[angle];
    float sn = g_sinTable[angle];
    const float heightOffset = sn * 2.0f;
    const double radius = slot.distance * 0.8 + rx;

    slot.vecBPre.x = static_cast<float>(cs * radius);
    slot.vecBPre.z = static_cast<float>(sn * radius);
    slot.vecBPre.y = slot.height[0] + heightOffset;
    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }
    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    slot.vecBNow.x = static_cast<float>(cs * radius);
    slot.vecBNow.z = static_cast<float>(sn * radius);
    slot.vecBNow.y = slot.height[0] + heightOffset;
    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }
    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    slot.vecTNow.x = static_cast<float>(cs * radius);
    slot.vecTNow.z = static_cast<float>(sn * radius);
    slot.vecTNow.y = slot.height[0] + heightOffset;
    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }
    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    slot.vecTPre.x = static_cast<float>(cs * radius);
    slot.vecTPre.z = static_cast<float>(sn * radius);
    slot.vecTPre.y = slot.height[0] + heightOffset;

    vec1 = slot.vecBPre;
    vec1.y -= slot.distance;
    vec2 = slot.vecBNow;
    vec2.y -= slot.distance;
    vec3 = slot.vecTPre;
    vec3.y -= slot.distance;
    vec4 = slot.vecTNow;
    vec4.y -= slot.distance;

    this->RenderTeiRect(&rpCnt, slot.alphaB, slot.vecBPre, slot.vecBNow, slot.vecTNow, slot.vecTPre, wtm, 0, 0, 0, static_cast<unsigned char>(slot.flag1[0]), static_cast<unsigned char>(slot.flag1[0]), 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, slot.alphaB, slot.vecBPre, slot.vecBNow, vec2, vec1, wtm, 0, 0, 0, static_cast<unsigned char>(slot.flag1[0]), static_cast<unsigned char>(slot.flag1[0]), 220, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, slot.alphaB, slot.vecBNow, slot.vecTNow, vec4, vec2, wtm, 0, 0, 0, static_cast<unsigned char>(slot.flag1[0]), static_cast<unsigned char>(slot.flag1[0]), 190, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, slot.alphaB, slot.vecTNow, slot.vecTPre, vec3, vec4, wtm, 0, 0, 0, static_cast<unsigned char>(slot.flag1[0]), static_cast<unsigned char>(slot.flag1[0]), 130, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, slot.alphaB, slot.vecTPre, slot.vecBPre, vec1, vec3, wtm, 0, 0, 0, static_cast<unsigned char>(slot.flag1[0]), static_cast<unsigned char>(slot.flag1[0]), 160, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec4, vec3, wtm, 0, 0, 0, static_cast<unsigned char>(slot.flag1[0]), static_cast<unsigned char>(slot.flag1[0]), 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BDB530
// FUNCTION: fn_19896
void CEffectPrim::RenderHitLine3(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {

    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0 || this->state.slots[ec].process <= 0) {
      continue;
    }

    for (int j = 0; static_cast<float>(j) < this->state.slots[ec].vecTNow.y; ++j) {
      const float height1 = this->state.slots[ec].height[j];
      float speed = 0.0f;

      if (height1 > 0.0f) {
        speed += height1 / 90.0f * this->state.slots[ec].distance;
      }

      vector3d vecA;
      vecA.y = -this->state.slots[ec].distance * g_sinTable[static_cast<std::int16_t>(height1)] * this->state.slots[ec].vecTNow.x;
      vecA.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
      vecA.z = speed * g_sinTable[this->state.slots[ec].riseAngle];

      const float height2 = this->state.slots[ec].height[j + 1];
      speed = 0.0f;

      if (height2 > 0.0f) {
        speed += height2 / 90.0f * this->state.slots[ec].distance;
      }

      vector3d vecB;
      vecB.y = -this->state.slots[ec].distance * g_sinTable[static_cast<std::int16_t>(height2)] * this->state.slots[ec].vecTNow.x;
      vecB.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
      vecB.z = speed * g_sinTable[this->state.slots[ec].riseAngle];

      std::int16_t angle;
      {
        const float y = vecA.z - vecB.z;
        const float x = vecA.x - vecB.x;
        const float length = SquareRoot(x * x + y * y);
        const float normalY = y / length;
        const float normalX = x / length;
        std::int16_t index = 0;

        for (; index <= 180; ++index) {
          if (normalX >= g_cosTable[index]) {
            break;
          }
        }

        if (index <= 180) {
          if (normalY >= 0.0f) {
            angle = index;
          } else {
            angle = 360 - index;
          }
        } else {
          angle = 180;
        }
      }
      vecA += this->state.slots[ec].vecBNow;
      vecB += this->state.slots[ec].vecBNow;
      angle += 90;

      if (angle >= 360) {
        angle -= 360;
      }

      for (int i = 0; i <= 3; ++i) {
        const float radius = this->state.slots[ec].maxHeight;
        const float tx = radius * g_cosTable[i * 120];
        const float ry = radius * g_sinTable[i * 120] - 5.0f;
        vec2.Set(vecA.x + (tx * g_cosTable[angle]), vecA.y + ry, vecA.z + (tx * g_sinTable[angle]));
        vec4.Set(vecB.x + (tx * g_cosTable[angle]), vecB.y + ry, vecB.z + (tx * g_sinTable[angle]));

        if (i > 0) {
          const int alpha = this->state.slots[ec].alphaB - j * 10;

          if (alpha > 0) {
            if (this->state.slots[ec].alphaT == 0) {
              this->RenderTeiRect(&rpCnt, alpha, vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 255, 200, 150 - (5 - j) * 30, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            } else if (this->state.slots[ec].alphaT == 1) {
              this->RenderTeiRect(&rpCnt, alpha, vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 120 - (5 - j) * 22, 120 - (5 - j) * 22, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            } else if (this->state.slots[ec].alphaT == 2) {
              this->RenderTeiRect(&rpCnt, alpha, vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 255, 200, 150 - (3 - j) * 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            } else if (this->state.slots[ec].alphaT >= 3) {
              const int grey = 255 - (5 - j) * 30;
              this->RenderTeiRect(&rpCnt, alpha, vec2, vec4, vec3, vec1, wtm, 0, 0, 1, grey, grey, grey, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            }
          }
        }

        vec1 = vec2;
        vec3 = vec4;
      }

      if (this->state.slots[ec].alphaT >= 3) {
        for (int i = 0; i <= 3; ++i) {
          const float radius = this->state.slots[ec].maxHeight * g_effectIconRadius;
          const float tx = radius * g_cosTable[i * 120];
          const float ry = radius * g_sinTable[i * 120] - 5.0f;
          vec2.Set(vecA.x + (tx * g_cosTable[angle]), vecA.y + ry, vecA.z + (tx * g_sinTable[angle]));
          vec4.Set(vecB.x + (tx * g_cosTable[angle]), vecB.y + ry, vecB.z + (tx * g_sinTable[angle]));

          if (i > 0) {
            const int alpha = static_cast<int>((this->state.slots[ec].alphaB - j * 10) * 0.5f);

            if (alpha > 0 && this->state.slots[ec].alphaT == 3) {
              this->RenderTeiRect(&rpCnt, alpha, vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            }
          }

          vec1 = vec2;
          vec3 = vec4;
        }
      }
    }
  }
}

// OFFSET: 0x00BDBC50
// FUNCTION: fn_19897
void CEffectPrim::RenderHitLine(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec3;
  ZeroVector3d vec2;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {

    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0 || this->state.slots[ec].process <= 0) {
      continue;
    }

    for (int j = 0; j < 20; ++j) {
      float speed = 0.0f;
      float radius = 1.0f;

      for (int i = 0; i < this->state.slots[ec].flag1[j]; ++i) {
        speed += this->state.slots[ec].distance * 2.0f * radius;
        radius *= 0.7f;
      }

      if (this->state.slots[ec].height[j] > 0.0f) {
        float extra = this->state.slots[ec].height[j] / 90.0f;
        extra *= this->state.slots[ec].distance * radius;
        speed += extra;
      }

      vector3d vecA;
      vecA.y = -this->state.slots[ec].distance * g_sinTable[static_cast<std::int16_t>(this->state.slots[ec].height[j])] * 1.5f;

      radius = 1.0f;

      for (int i = 0; i < this->state.slots[ec].flag1[j]; ++i) {
        radius *= 0.7f;
      }
      vecA.y *= radius;

      vecA.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
      vecA.z = speed * g_sinTable[this->state.slots[ec].riseAngle];

      speed = 0.0f;
      radius = 1.0f;

      for (int i = 0; i < this->state.slots[ec].flag1[j + 1]; ++i) {
        speed += this->state.slots[ec].distance * 2.0f * radius;
        radius *= 0.7f;
      }

      if (this->state.slots[ec].height[j + 1] > 0.0f) {
        float extra = this->state.slots[ec].height[j + 1] / 90.0f;
        extra *= this->state.slots[ec].distance * radius;
        speed += extra;
      }

      vector3d vecB;
      vecB.y = -this->state.slots[ec].distance * g_sinTable[static_cast<std::int16_t>(this->state.slots[ec].height[j + 1])] * 1.5f;

      radius = 1.0f;

      for (int i = 0; i < this->state.slots[ec].flag1[j + 1]; ++i) {
        radius *= 0.7f;
      }

      vecB.y *= radius;
      vecB.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
      vecB.z = speed * g_sinTable[this->state.slots[ec].riseAngle];

      const auto bearing = [](float x, float y) -> std::int16_t {
        const float length = SquareRoot(x * x + y * y);
        const float normalY = y / length;
        const float normalX = x / length;
        std::int16_t index = 0;

        for (; index <= 180; ++index) {
          if (normalX >= g_cosTable[index]) {
            return normalY >= 0.0f ? index : static_cast<std::int16_t>(360 - index);
          }
        }

        return 180;
      };
      std::int16_t angle = bearing(vecA.x - vecB.x, vecA.z - vecB.z);
      vecA += this->state.slots[ec].vecBNow;
      vecB += this->state.slots[ec].vecBNow;
      angle = static_cast<std::int16_t>((angle + 90) % 360);

      for (int i = 0; i <= 3; ++i) {
        radius = this->state.slots[ec].maxHeight;
        const float ry = radius * g_sinTable[i * 120];
        const float tx = radius * g_cosTable[i * 120];
        const float rx = tx * g_cosTable[angle];
        const float rz = tx * g_sinTable[angle];
        vec2.Set(vecA.x + rx, vecA.y + ry, vecA.z + rz);
        vec4.Set(vecB.x + rx, vecB.y + ry, vecB.z + rz);

        if (i > 0) {
          const int alpha = this->state.slots[ec].alphaB - j * 5;

          if (alpha > 0) {
            if (this->state.slots[ec].alphaT == 2) {
              this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 255, 200 - (20 - j) * 7, 200 - (20 - j) * 7, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            } else if (this->state.slots[ec].alphaT == 8) {
              this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 150 - (20 - j) * 7, 150 - (20 - j) * 7, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            } else {
              this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 255, 200, 150 - (20 - j) * 7, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            }
          }
        }

        vec1 = vec2;
        vec3 = vec4;
      }
    }
  }
}

// OFFSET: 0x00BDD980
// FUNCTION: fn_19902
void CEffectPrim::RenderMagnum2(matrix& wtm) {
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (rpCnt >= 256 || this->state.slots[ec].life != 1) {
      continue;
    }

    const int step = this->state.slots[ec].fullDisplayAngle / 20;
    int order = 0;

    for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += step) {
      int angle = this->state.slots[ec].rotStart + count;

      if (angle >= 360) {
        angle -= 360;
      }

      if (this->state.slots[ec].fullDisplayAngle == 360 && order == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cs1 = g_cosTable[angle];
      const float sn1 = g_sinTable[angle];
      this->state.slots[ec].vecBNow.x = cs1 * this->state.slots[ec].distance;
      this->state.slots[ec].vecBNow.y = -3.0f;
      this->state.slots[ec].vecBNow.z = sn1 * this->state.slots[ec].distance;

      const float rx = g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].maxHeight;
      const float ry = g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].maxHeight;
      this->state.slots[ec].vecTNow.x = cs1 * rx + this->state.slots[ec].vecBNow.x;
      this->state.slots[ec].vecTNow.y = -(ry + 3.0f);
      this->state.slots[ec].vecTNow.z = sn1 * rx + this->state.slots[ec].vecBNow.z;

      if (order > 0 && this->state.slots[ec].alphaB > 0) {
        this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0);
      }

      ++order;

      if (order >= 21) {
        order = 20;
      }

      this->state.slots[ec].vecBPre = this->state.slots[ec].vecBNow;
      this->state.slots[ec].vecTPre = this->state.slots[ec].vecTNow;
    }
  }
}

// OFFSET: 0x00BD8870
// FUNCTION: fn_19889
__declspec(safebuffers) void CEffectPrim::RenderRipple(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int angle;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    for (int ring = 10; ring >= 1; --ring) {
      const char kind = this->state.slots[ec].flag1[4];
      angle = 45;
      float rx;
      if (kind == RIPPLE_TIGHT_RAISED_LAYERS) {
        rx = this->state.slots[ec].distance + (10 - ring);
      } else {
        rx = this->state.slots[ec].distance + ((10 - ring) * 3);
      }
      float cs = g_cosTable[angle];
      float sn = g_sinTable[angle];
      this->state.slots[ec].vecBPre.x = cs * rx;
      this->state.slots[ec].vecBPre.z = sn * rx;
      this->state.slots[ec].vecBPre.y = 0.0f;

      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      cs = g_cosTable[angle];
      sn = g_sinTable[angle];
      this->state.slots[ec].vecBNow.x = cs * rx;
      this->state.slots[ec].vecBNow.z = sn * rx;
      this->state.slots[ec].vecBNow.y = 0.0f;

      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      cs = g_cosTable[angle];
      sn = g_sinTable[angle];
      this->state.slots[ec].vecTNow.x = cs * rx;
      this->state.slots[ec].vecTNow.z = sn * rx;
      this->state.slots[ec].vecTNow.y = 0.0f;

      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      cs = g_cosTable[angle];
      sn = g_sinTable[angle];
      this->state.slots[ec].vecTPre.x = cs * rx;
      this->state.slots[ec].vecTPre.z = sn * rx;
      this->state.slots[ec].vecTPre.y = 0.0f;

      vec1 = this->state.slots[ec].vecBPre;
      vec2 = this->state.slots[ec].vecBNow;
      vec3 = this->state.slots[ec].vecTNow;
      vec4 = this->state.slots[ec].vecTPre;
      vec1.x += this->state.slots[ec].height[0];
      vec2.x += this->state.slots[ec].height[0];
      vec3.x += this->state.slots[ec].height[0];
      vec4.x += this->state.slots[ec].height[0];
      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      if (kind == RIPPLE_TIGHT_RAISED_LAYERS) {
        vec1.y -= 40.0f;
        vec2.y -= 40.0f;
        vec3.y -= 40.0f;
        vec4.y -= 40.0f;
      } else {
        vec1.y -= 30.0f;
        vec2.y -= 30.0f;
        vec3.y -= 30.0f;
        vec4.y -= 30.0f;
      }

      const int alpha = static_cast<int>(this->state.slots[ec].height[ring]);
      if (alpha > 0) {
        if (ring == 10) {
          this->RenderTeiRect(
            &rpCnt, static_cast<short>(alpha), vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 0, 55, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
          );
        } else {
          this->RenderTeiRect(
            &rpCnt, static_cast<short>(alpha), vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 0, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0
          );
        }
      }
    }
  }
}

// OFFSET: 0x00BDE720
// FUNCTION: fn_19905
void CEffectPrim::RenderPeongUp(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1) {
      continue;
    }

    const float rx = slot.distance;
    SetVector(vec1, g_cosTable[45] * rx, 0.0f, g_sinTable[45] * rx);
    SetVector(vec2, g_cosTable[135] * rx, 0.0f, g_sinTable[135] * rx);
    SetVector(vec3, g_cosTable[225] * rx, 0.0f, g_sinTable[225] * rx);
    SetVector(vec4, g_cosTable[315] * rx, 0.0f, g_sinTable[315] * rx);
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    const vector3d& base = slot.vecBPre;
    vec1 = {vec1.x + base.x, vec1.y + base.y, vec1.z + base.z};
    vec2 = {vec2.x + base.x, vec2.y + base.y, vec2.z + base.z};
    vec3 = {vec3.x + base.x, vec3.y + base.y, vec3.z + base.z};
    vec4 = {vec4.x + base.x, vec4.y + base.y, vec4.z + base.z};

    if (vec1.y <= 0.0f) {
      if (slot.flag1[0] == 2) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 105, 105, 225, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == 3) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 55, 55, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }
  }
}

// OFFSET: 0x00BDEA00
// FUNCTION: fn_19906
__declspec(safebuffers) void CEffectPrim::RenderGrid(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {

    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    for (int x = -150; x < 150; x += 30) {
      for (int z = -90; z < 90; z += 30) {
        vec1.x = this->state.slots[ec].maxHeight + static_cast<float>(x);
        vec1.y = -10.0f;
        vec1.z = this->state.slots[ec].maxHeight + static_cast<float>(z);
        vec2.x = this->state.slots[ec].distance + static_cast<float>(x) + this->state.slots[ec].maxHeight;
        vec2.y = -10.0f;
        vec2.z = vec1.z;
        vec3.x = vec2.x;
        vec3.y = -10.0f;
        vec3.z = this->state.slots[ec].distance + static_cast<float>(z) + this->state.slots[ec].maxHeight;
        vec4.x = vec1.x;
        vec4.y = -10.0f;
        vec4.z = vec3.z;
        this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

        const char color = this->state.slots[ec].flag1[10];
        if (color == 0) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else if (color == 1) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else if (color == 3) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
      }
    }
  }
}

// OFFSET: 0x00BCFC00
// FUNCTION: fn_19867
void CEffectPrim::RenderRing(matrix& wtm) {
  float cs1;
  float sn1;
  ZeroVector3d vec[4];
  int rpCnt = 0;
  float rx;
  float rx2;
  int ec;
  int angle;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (ec = 0; ec < slotCount; ec++) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      rx = this->state.slots[ec].distance;

      angle = 0;

      constexpr int cornerCount = sizeof(vec) / sizeof(vec[0]);
      for (int i = 0; i < cornerCount; i++) {
        angle += 90;
        if (angle >= 360) {
          angle -= 360;
        }

        cs1 = g_cosTable[angle];
        sn1 = g_sinTable[angle];

        vec[i].x = (cs1 * rx);
        vec[i].y = (sn1 * rx);
        vec[i].z = 0;

        cs1 = g_cosTable[this->state.slots[ec].riseAngle];
        sn1 = g_sinTable[this->state.slots[ec].riseAngle];

        rx2 = vec[i].x;

        vec[i].x = (cs1 * rx2);
        vec[i].z = (sn1 * rx2);

        vec[i] += this->state.slots[ec].vecBNow;
      }

      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec[0], vec[1], vec[2], vec[3], wtm, 0, 0, 1, 60, 60, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BD85F0
// FUNCTION: fn_19888
void CEffectPrim::RenderPentagon(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  vector3d top{};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    top = this->state.slots[ec].vecTPre;
    for (int layer = 0; layer < 1; ++layer) {
      const float radius = this->state.slots[ec].maxHeight;

      for (int point = 0; point <= 5; ++point) {
        short angle = static_cast<short>(this->state.slots[ec].rotStart + point * 72);
        if (angle >= 360) {
          angle -= 360;
        }

        const float dx = radius * g_cosTable[angle];
        const float dz = radius * g_sinTable[angle];
        vec2 = this->state.slots[ec].vecTNow;
        vec2.x += dx;
        vec2.z += dz;
        vec4.x = top.x + dx;
        vec4.y = top.y;
        vec4.z = top.z + dz;

        if (point != 0) {
          const short alpha = this->state.slots[ec].alphaB;
          if (this->state.slots[ec].flag1[0] == 13) {
            this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else {
            this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 230, 255, 230, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          }
        }

        vec1 = vec2;
        vec3 = vec4;
      }
    }
  }
}

// OFFSET: 0x00BE0990
// FUNCTION: fn_19912
__declspec(safebuffers) void CEffectPrim::RenderSMA3(matrix&) {
  const EffectPrimitiveSlot& slot = this->state.slots[0];
  if (slot.life != 1) {
    return;
  }

  if (slot.flag1[0] == 0) {
    if (slot.process % 8 == 0) {
      CGameMode* gameMode = g_modeMgr.GetGameMode();
      CRagEffect* effect = gameMode->scene->player->LaunchEffect(EF_SMA2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = slot.vecBNow;
        float extra[3];
        extra[2] = 0.0f;
        extra[0] = static_cast<float>(slot.process);
        if (slot.process % 16 == 0) {
          extra[1] = 0.0f;
        } else {
          extra[1] = 1.0f;
        }
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), reinterpret_cast<int>(extra), 0);
      }
    }
  } else if (slot.flag1[0] == 1) {
    CGameMode* gameMode = g_modeMgr.GetGameMode();
    CRagEffect* effect = gameMode->scene->player->LaunchEffect(EF_SMA3, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
    if (effect) {
      vector3d position = slot.vecBNow;
      effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
    }
  } else if (slot.flag1[0] == 99) {
    if (slot.process % 8 == 0) {
      CGameMode* gameMode = g_modeMgr.GetGameMode();
      CRagEffect* effect = gameMode->scene->player->LaunchEffect(EF_SMA_BLACK2, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);
      if (effect) {
        vector3d position = slot.vecBNow;
        float extra[3];
        extra[2] = 0.0f;
        extra[0] = static_cast<float>(slot.process);
        if (slot.process % 16 == 0) {
          extra[1] = 0.0f;
        } else {
          extra[1] = 1.0f;
        }
        effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), reinterpret_cast<int>(extra), 0);
      }
    }
  }
}
// OFFSET: 0x00BDD0D0
// FUNCTION: fn_19900
void CEffectPrim::RenderBeam(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    const float length = this->state.slots[ec].distance * g_sinTable[this->state.slots[ec].fullDisplayAngle] + this->state.slots[ec].distance;
    const float reach = length * g_cosTable[this->state.slots[ec].riseAngle];
    vec2.Set(
      reach * g_cosTable[this->state.slots[ec].rotStart], length * g_sinTable[this->state.slots[ec].riseAngle] - this->state.slots[ec].height[3],
      reach * g_sinTable[this->state.slots[ec].rotStart]
    );
    vec3 = vec2;

    vec1.Set(0.5f, -this->state.slots[ec].height[3], 0.0f);
    vec4.Set(-0.5f, -this->state.slots[ec].height[3], 0.0f);
    this->RenderTeiRect(
      &rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, static_cast<unsigned char>(this->state.slots[ec].height[0]),
      static_cast<unsigned char>(this->state.slots[ec].height[1]), static_cast<unsigned char>(this->state.slots[ec].height[2]), 0.0f, 1.0f, 0.0f, 1.0f, 0
    );
    vec1.Set(0.0f, -this->state.slots[ec].height[3], 0.5f);
    vec4.Set(0.0f, -this->state.slots[ec].height[3], -0.5f);
    this->RenderTeiRect(
      &rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, static_cast<unsigned char>(this->state.slots[ec].height[0]),
      static_cast<unsigned char>(this->state.slots[ec].height[1]), static_cast<unsigned char>(this->state.slots[ec].height[2]), 0.0f, 1.0f, 0.0f, 1.0f, 0
    );
  }
}

// OFFSET: 0x00BD0A20
// FUNCTION: fn_19870
void CEffectPrim::RenderCone(matrix& wtm) {
  float cs1;
  float sn1;
  float cs2;
  float sn2;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int ec;
  float dist;
  int order;
  int count;
  int angle;
  int basicAngle;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      basicAngle = this->state.slots[ec].fullDisplayAngle;
      basicAngle /= 20;

      {
        order = 0;
        for (count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
          angle = count + this->state.slots[ec].riseAngle;
          if (angle >= 360) {
            angle -= 360;
          }

          if (this->state.slots[ec].fullDisplayAngle == 360) {
            if (count == this->state.slots[ec].fullDisplayAngle) {
              angle = this->state.slots[ec].riseAngle;
            }
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          cs2 = g_cosTable[this->state.slots[ec].rotStart];
          sn2 = g_sinTable[this->state.slots[ec].rotStart];

          dist = this->state.slots[ec].distance;

          vec2.y = cs1 * dist;
          dist = sn1 * dist;

          vec2.x = cs2 * dist;
          vec2.z = sn2 * dist;
          vec2.y -= this->state.slots[ec].maxHeight;

          dist = this->state.slots[ec].distance + (this->state.slots[ec].height[0] * this->state.slots[ec].distance * 0.1f);

          vec4.y = cs1 * dist;
          dist = sn1 * dist;

          vec4.x = cs2 * dist;
          vec4.z = sn2 * dist;
          vec4.y -= (this->state.slots[ec].maxHeight);

          vec2.x += this->state.slots[ec].vecTNow.x;
          vec2.z += this->state.slots[ec].vecTNow.z;

          vec4.x += this->state.slots[ec].vecTNow.x * -this->state.slots[ec].height[0];
          vec4.z += this->state.slots[ec].vecTNow.z * -this->state.slots[ec].height[0];

          if (count > 0) {
            this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 0);
          }

          order++;
          if (order > 20) {
            order = 20;
          }

          vec3 = vec4;
          vec1 = vec2;
        }
      }
    }
  }
}

// OFFSET: 0x00BDE460
// FUNCTION: fn_19904
__declspec(safebuffers) void CEffectPrim::RenderPeong(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1) {
      continue;
    }

    const float rx = slot.distance;
    vec1.Set(g_cosTable[45] * rx, 0.0f, g_sinTable[45] * rx);
    vec2.Set(g_cosTable[135] * rx, 0.0f, g_sinTable[135] * rx);
    vec3.Set(g_cosTable[225] * rx, 0.0f, g_sinTable[225] * rx);
    vec4.Set(g_cosTable[315] * rx, 0.0f, g_sinTable[315] * rx);
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    const vector3d& base = slot.vecBPre;
    vec1 = {vec1.x + base.x, vec1.y + base.y, vec1.z + base.z};
    vec2 = {vec2.x + base.x, vec2.y + base.y, vec2.z + base.z};
    vec3 = {vec3.x + base.x, vec3.y + base.y, vec3.z + base.z};
    vec4 = {vec4.x + base.x, vec4.y + base.y, vec4.z + base.z};
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BD2CF0
// FUNCTION: fn_19876
void CEffectPrim::RenderFloorRect(matrix& wtm) {
  vector3d vec1{}, vec2{}, vec3{}, vec4{};
  vector3d edgeOffset{}, baseOffset{};
  int rpCnt = 0;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    int angle = this->state.slots[ec].riseAngle - 90;
    if (angle < 0) {
      angle += 360;
    }

    float cs = g_cosTable[angle];
    float sn = g_sinTable[angle];
    baseOffset.x = cs * this->state.slots[ec].height[0];
    baseOffset.z = sn * this->state.slots[ec].height[0];
    baseOffset.y = 0.0f;

    angle = this->state.slots[ec].riseAngle - 90;
    if (angle < 0) {
      angle += 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    edgeOffset.x = cs * this->state.slots[ec].maxHeight;
    edgeOffset.z = sn * this->state.slots[ec].maxHeight;
    edgeOffset.y = 0.0f;
    edgeOffset += baseOffset;

    angle = this->state.slots[ec].riseAngle;
    if (angle < 0) {
      angle += 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    vec4.x = cs * this->state.slots[ec].distance;
    vec4.z = sn * this->state.slots[ec].distance;
    vec4.y = 0.0f;
    vec4 += edgeOffset;

    angle = this->state.slots[ec].riseAngle - 180;
    if (angle < 0) {
      angle += 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    vec3.x = cs * this->state.slots[ec].distance;
    vec3.z = sn * this->state.slots[ec].distance;
    vec3.y = 0.0f;
    vec3 += edgeOffset;

    angle = this->state.slots[ec].riseAngle + 90;
    if (angle >= 360) {
      angle -= 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    edgeOffset.x = cs * this->state.slots[ec].maxHeight;
    edgeOffset.z = sn * this->state.slots[ec].maxHeight;
    edgeOffset.y = 0.0f;
    edgeOffset += baseOffset;

    angle = this->state.slots[ec].riseAngle;
    if (angle < 0) {
      angle += 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    vec1.x = cs * this->state.slots[ec].distance;
    vec1.z = sn * this->state.slots[ec].distance;
    vec1.y = 0.0f;
    vec1 += edgeOffset;

    angle = this->state.slots[ec].riseAngle - 180;
    if (angle < 0) {
      angle += 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    vec2.y = 0.0f;
    vec2.x = cs * this->state.slots[ec].distance;
    vec2.z = sn * this->state.slots[ec].distance;
    vec2 += edgeOffset;

    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BE0B40
// FUNCTION: fn_19913
void CEffectPrim::RenderRotatedRing(matrix& wtm) {
  ZeroVector3d corners[4];
  int rpCnt = 0;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    const float dist = this->state.slots[ec].distance;
    int angle = this->state.slots[ec].riseAngle;
    constexpr int cornerCount = sizeof(corners) / sizeof(corners[0]);
    for (int index = 0; index < cornerCount; ++index) {
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      const float cs = g_cosTable[angle];
      const float sn = g_sinTable[angle];
      corners[index].x = g_cosTable[this->state.slots[ec].rotStart] * (cs * dist);
      corners[index].y = sn * dist;
      corners[index].z = g_sinTable[this->state.slots[ec].rotStart] * (cs * dist);
      corners[index] += this->state.slots[ec].vecBNow;
    }

    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, corners[0], corners[1], corners[2], corners[3], wtm, 0, 0, 1, 80, 255, 80, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BE1A80
// FUNCTION: fn_19917
void CEffectPrim::RenderFloorSquare(matrix& wtm) {
  ZeroVector3d corners[4];
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    const float dist = slot.distance;
    int angle = slot.rotStart - 45;
    for (int index = 0; index < 4; ++index) {
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      const float cs = g_cosTable[angle];
      const float sn = g_sinTable[angle];
      corners[index].x = cs * dist;
      corners[index].z = sn * dist;
      corners[index].y = 0.0f;
      corners[index] += slot.vecBNow;
    }

    if (slot.flag1[1] == 1) {
      const char frame = slot.process > 0 ? static_cast<char>(slot.process / 6 % 4) : 0;
      this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, frame, 1, 205, 205, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (slot.flag1[1] == 2) {
      this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, 0, 1, 0, 255, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else {
      this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, 0, 1, 200, 200, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BE0E30
// FUNCTION: fn_19914
void CEffectPrim::RenderFloorSquare2(matrix& wtm) {
  ZeroVector3d corners[4];
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    const float dist = slot.distance;
    int angle = slot.riseAngle;
    for (int index = 0; index < 4; ++index) {
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      const float cs = g_cosTable[angle];
      const float sn = g_sinTable[angle];
      corners[index].x = cs * dist;
      corners[index].z = sn * dist;
      corners[index].y = 0.0f;
      corners[index] += slot.vecBNow;
    }

    if (slot.flag1[3] == 0) {
      this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 0, 0, 1, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (slot.flag1[3] == 1) {
      this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 0, 0, 1, 80, 255, 80, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (slot.flag1[3] == 2) {
      this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, 0, 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (slot.flag1[3] == 3) {
      this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, 0, 1, 70, 70, 70, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BD1CB0
// FUNCTION: fn_19873
void CEffectPrim::RenderColorPlane(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    vec1.x = this->state.slots[ec].vecBNow.x;
    vec1.z = this->state.slots[ec].vecBNow.z;
    vec1.y = -this->state.slots[ec].maxHeight;

    vec2.x = this->state.slots[ec].vecBNow.x;
    vec2.z = this->state.slots[ec].vecBNow.z;
    vec2.y = 0.0f;

    vec3.x = this->state.slots[ec].vecBPre.x;
    vec3.z = this->state.slots[ec].vecBPre.z;
    vec3.y = 0.0f;

    vec4.x = this->state.slots[ec].vecBPre.x;
    vec4.z = this->state.slots[ec].vecBPre.z;
    vec4.y = -this->state.slots[ec].maxHeight;
    const float kind = this->state.slots[ec].height[0];

    if (kind == static_cast<float>(COLOR_PLANE_PALE_RED_ALPHA_BLEND)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 1, 0, 0, 255, 155, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (kind == static_cast<float>(COLOR_PLANE_PALE_GREEN_ALPHA_BLEND)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 1, 0, 0, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (kind == static_cast<float>(COLOR_PLANE_YELLOW)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 0, 0, 255, 255, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (kind == static_cast<float>(COLOR_PLANE_PALE_RED_ADDITIVE)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 0, 0, 255, 150, 150, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BE37A0
// FUNCTION: fn_19922
void CEffectPrim::RenderRotatedPlate(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec2{};
  vector3d vec3{};
  vector3d vec4{};
  vector3d vec1{};
  int rpCnt = 0;
  float rx;
  float rz;
  float ry;
  int ec;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      const std::int16_t displayAngle = this->state.slots[ec].fullDisplayAngle;
      rx = (this->state.slots[ec].height[1] * this->state.slots[ec].flag1[1]) + this->state.slots[ec].distance;
      ry = this->state.slots[ec].height[1];
      rz = 0;

      cs1 = g_cosTable[displayAngle];
      sn1 = g_sinTable[displayAngle];

      vec2.x = (cs1 * rx) - (sn1 * ry);
      vec2.y = (sn1 * rx) + (cs1 * ry);

      rx = vec2.x;

      cs1 = g_cosTable[this->state.slots[ec].riseAngle];
      sn1 = g_sinTable[this->state.slots[ec].riseAngle];

      vec2.x = (cs1 * rx) - (sn1 * rz);
      vec2.z = (sn1 * rx) + (cs1 * rz);

      rx = (this->state.slots[ec].height[1] * -this->state.slots[ec].flag1[1]) + this->state.slots[ec].distance;
      ry = this->state.slots[ec].height[1];
      rz = 0;

      cs1 = g_cosTable[displayAngle];
      sn1 = g_sinTable[displayAngle];

      vec3.x = (cs1 * rx) - (sn1 * ry);
      vec3.y = (sn1 * rx) + (cs1 * ry);

      rx = vec3.x;

      cs1 = g_cosTable[this->state.slots[ec].riseAngle];
      sn1 = g_sinTable[this->state.slots[ec].riseAngle];

      vec3.x = (cs1 * rx) - (sn1 * rz);
      vec3.z = (sn1 * rx) + (cs1 * rz);

      rx = (this->state.slots[ec].height[1] * -this->state.slots[ec].flag1[1]) + this->state.slots[ec].distance;
      ry = this->state.slots[ec].height[1] * -1;
      rz = 0;

      cs1 = g_cosTable[displayAngle];
      sn1 = g_sinTable[displayAngle];

      vec4.x = (cs1 * rx) - (sn1 * ry);
      vec4.y = (sn1 * rx) + (cs1 * ry);

      rx = vec4.x;

      cs1 = g_cosTable[this->state.slots[ec].riseAngle];
      sn1 = g_sinTable[this->state.slots[ec].riseAngle];

      vec4.x = (cs1 * rx) - (sn1 * rz);
      vec4.z = (sn1 * rx) + (cs1 * rz);

      rx = (this->state.slots[ec].height[1] * this->state.slots[ec].flag1[1]) + this->state.slots[ec].distance;
      ry = this->state.slots[ec].height[1] * -1;
      rz = 0;

      cs1 = g_cosTable[displayAngle];
      sn1 = g_sinTable[displayAngle];

      vec1.x = (cs1 * rx) - (sn1 * ry);
      vec1.y = (sn1 * rx) + (cs1 * ry);

      rx = vec1.x;

      cs1 = g_cosTable[this->state.slots[ec].riseAngle];
      sn1 = g_sinTable[this->state.slots[ec].riseAngle];

      vec1.x = (cs1 * rx) - (sn1 * rz);
      vec1.z = (sn1 * rx) + (cs1 * rz);

      if (this->state.slots[ec].flag1[0] == 0) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 225, 225, 80, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == 1)
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (this->state.slots[ec].flag1[0] == 2)
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 65, 184, 240, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      else
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 200, 200, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BDEC50
// FUNCTION: fn_19907
__declspec(safebuffers) void CEffectPrim::RenderTrailSquares(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    float shrink = 0.0f;
    unsigned char red;
    unsigned char green;
    unsigned char blue;

    if (slot.flag1[0] == 0) {
      red = 70;
      green = 70;
      blue = 255;
    } else if (slot.flag1[0] == 1) {
      red = 255;
      green = 70;
      blue = 70;
    } else if (slot.flag1[0] == 2) {
      red = 70;
      green = 255;
      blue = 70;
    } else if (slot.flag1[0] == 3) {
      red = 255;
      green = 255;
      blue = 90;
    } else {
      red = 255;
      green = 70;
      blue = 255;
    }

    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    int index = 0;
    do {
      const float radius = slot.maxHeight - shrink;
      const int step = index;
      int angle = slot.rotStart;
      SetVector(vec1, radius * g_cosTable[angle], 0.0f, radius * g_sinTable[angle]);
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      SetVector(vec2, radius * g_cosTable[angle], 0.0f, radius * g_sinTable[angle]);
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      SetVector(vec3, radius * g_cosTable[angle], 0.0f, radius * g_sinTable[angle]);
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      SetVector(vec4, radius * g_cosTable[angle], 0.0f, radius * g_sinTable[angle]);
      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      if (step == 0) {
        vec1 += slot.vecBNow;
        vec2 += slot.vecBNow;
        vec3 += slot.vecBNow;
        vec4 += slot.vecBNow;
      } else if (step == 1) {
        vec1 += slot.vecBPre;
        vec2 += slot.vecBPre;
        vec3 += slot.vecBPre;
        vec4 += slot.vecBPre;
      } else {
        vec1 += slot.vecTPre;
        vec2 += slot.vecTPre;
        vec3 += slot.vecTPre;
        vec4 += slot.vecTPre;
      }
      ++index;
      const int alpha = slot.alphaB / index;

      if (slot.flag1[3] == 0) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 1, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha / 4), vec1, vec2, vec3, vec4, wtm, 0, slot.flag1[3], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }

      if (step == 0) {
        shrink += g_depthAverageHalf;
      } else {
        shrink += 0.25f;
      }
    } while (index < 2);
  }
}

// OFFSET: 0x00BD3D90
// FUNCTION: fn_19879
void CEffectPrim::RenderColorPanel(matrix& wtm) {
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  unsigned char red;
  unsigned char green;
  unsigned char blue;

  for (int ec = 0; ec < 4; ++ec) {

    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0 || this->state.slots[ec].process <= 0) {
      continue;
    }

    const int angle = this->state.slots[ec].rotStart;
    const float size = this->state.slots[ec].height[2];
    const int opposite = angle >= 180 ? angle - 180 : angle + 180;
    float sn = g_sinTable[angle];
    float cs = g_cosTable[angle];
    const float half = size * g_depthAverageHalf;
    this->state.slots[ec].vecBPre.x = half * cs - sn * 0.0f;
    this->state.slots[ec].vecBPre.z = half * sn + cs * 0.0f;
    this->state.slots[ec].vecBPre.y = half - this->state.slots[ec].height[4];
    sn = g_sinTable[opposite];
    cs = g_cosTable[opposite];
    this->state.slots[ec].vecBNow.y = this->state.slots[ec].vecBPre.y;
    this->state.slots[ec].vecBNow.x = half * cs - sn * 0.0f;
    this->state.slots[ec].vecBNow.z = half * sn + cs * 0.0f;
    vec3.z = this->state.slots[ec].vecBNow.z;
    vec4.x = this->state.slots[ec].vecBPre.x;
    vec4.z = this->state.slots[ec].vecBPre.z;
    vec4.y = this->state.slots[ec].vecBPre.y - size;
    vec3.x = this->state.slots[ec].vecBNow.x;
    vec3.y = this->state.slots[ec].vecBNow.y - size;


    const float mode = this->state.slots[ec].height[5];
    const float level = this->state.slots[ec].height[3];
    if (mode == 2.0f) {
      if (level == 0.0f) {
        red = 105;
        blue = 105;
        green = 255;
      } else if (level == 1.0f) {
        red = 5;
        blue = 5;
        green = 255;
      } else if (level == 2.0f) {
        red = 55;
        blue = 55;
        green = 255;
      } else if (level == 3.0f) {
        red = 155;
        blue = 155;
        green = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      }
    } else if (mode == 3.0f) {
      if (level == 0.0f) {
        red = 105;
        green = 105;
        blue = 255;
      } else if (level == 1.0f) {
        red = 5;
        green = 5;
        blue = 255;
      } else if (level == 2.0f) {
        red = 55;
        green = 55;
        blue = 255;
      } else if (level == 3.0f) {
        red = 155;
        green = 155;
        blue = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      }
    } else if (mode == 4.0f) {
      if (level == 0.0f) {
        blue = 105;
        red = 255;
        green = 255;
      } else if (level == 1.0f) {
        blue = 5;
        red = 255;
        green = 255;
      } else if (level == 2.0f) {
        blue = 55;
        red = 255;
        green = 255;
      } else if (level == 3.0f) {
        blue = 155;
        red = 255;
        green = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      }
    } else if (mode == 5.0f) {
      if (level == 0.0f) {
        green = 105;
        blue = 105;
        red = 255;
      } else if (level == 1.0f) {
        green = 5;
        blue = 5;
        red = 255;
      } else if (level == 2.0f) {
        green = 55;
        blue = 55;
        red = 255;
      } else if (level == 3.0f) {
        green = 155;
        blue = 155;
        red = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      }
    } else if (mode == 6.0f) {
      if (level == 0.0f) {
        green = 105;
        red = 255;
        blue = 255;
      } else if (level == 1.0f) {
        green = 5;
        red = 255;
        blue = 255;
      } else if (level == 2.0f) {
        green = 55;
        red = 255;
        blue = 255;
      } else if (level == 3.0f) {
        green = 155;
        red = 255;
        blue = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      }
    } else if (mode == static_cast<float>(COLOR_PANEL_FOREGROUND_CYAN)) {
      if (level == 0.0f) {
        red = 105;
        blue = 255;
        green = 255;
      } else if (level == 1.0f) {
        red = 5;
        blue = 255;
        green = 255;
      } else if (level == 2.0f) {
        red = 55;
        blue = 255;
        green = 255;
      } else if (level == 3.0f) {
        red = 155;
        blue = 255;
        green = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      }
    } else if (mode == static_cast<float>(COLOR_PANEL_FOREGROUND_GRAYSCALE)) {
      if (level == 0.0f) {
        red = 105;
        green = 105;
        blue = 105;
      } else if (level == 1.0f) {
        red = 5;
        green = 5;
        blue = 5;
      } else if (level == 2.0f) {
        red = 55;
        green = 55;
        blue = 55;
      } else if (level == 3.0f) {
        red = 255;
        blue = 255;
        green = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      }
    } else {
      if (level == 0.0f) {
        red = 105;
        green = 105;
        blue = 255;
      } else if (level == 1.0f) {
        red = 5;
        green = 5;
        blue = 255;
      } else if (level == 2.0f) {
        red = 55;
        green = 55;
        blue = 255;
      } else if (level == 3.0f) {
        red = 155;
        green = 155;
        blue = 255;
      }
      if (size > 0.0f) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec3, vec4, wtm, 0, 0, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }
  }
}

// OFFSET: 0x00BDCB70
// FUNCTION: fn_19899
void CEffectPrim::RenderGlowDisc(matrix& wtm) {
  const EffectPrimitiveSlot& slot = this->state.slots[0];

  if (slot.life != 1) {
    return;
  }

  int rpCnt = 0;
  float rx = (static_cast<float>(slot.alphaB) / 255.0f * 0.2f + g_projectionDepthNumerator) * slot.distance
    + slot.distance * g_sinTable[static_cast<int>(slot.height[8])] * 0.05f;
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  vec1.y = 0.0f;
  vec2.y = 0.0f;
  vec3.y = 0.0f;
  vec4.y = 0.0f;
  vec1.x = g_cosTable[45] * rx;
  vec1.z = g_sinTable[45] * rx;
  vec2.x = g_cosTable[135] * rx;
  vec2.z = g_sinTable[135] * rx;
  vec3.x = g_cosTable[225] * rx;
  vec3.z = g_sinTable[225] * rx;
  vec4.x = g_cosTable[315] * rx;
  vec4.z = g_sinTable[315] * rx;
  this->Tei_TowardScreen(vec1, vec2, vec3, vec4, slot.alphaT, this->state.slots[1].alphaT);
  vec1 += slot.vecBNow;
  vec2 += slot.vecBNow;
  vec3 += slot.vecBNow;
  vec4 += slot.vecBNow;
  this->state.renderFlag = RSF_ALPHA | RSF_CUSTOM_BLEND;
  const vector3d offset{0.0f, 0.0f, 0.01f};
  matrix glowTm = wtm;
  glowTm.AppendTranslate(&offset.x);
  this->RenderTeiRect(&rpCnt, slot.alphaB, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), glowTm, 0, 0, 0, 180, 180, 180, 0.0f, 1.0f, 0.0f, 1.0f, 0);

  rx = slot.distance * g_sinTable[static_cast<int>(slot.height[8])] * 0.05f + slot.distance;
  vec1.y = 0.0f;
  vec2.y = 0.0f;
  vec3.y = 0.0f;
  vec4.y = 0.0f;
  vec1.x = g_cosTable[45] * rx;
  vec1.z = g_sinTable[45] * rx;
  vec2.x = g_cosTable[135] * rx;
  vec2.z = g_sinTable[135] * rx;
  vec3.x = g_cosTable[225] * rx;
  vec3.z = g_sinTable[225] * rx;
  vec4.x = g_cosTable[315] * rx;
  vec4.z = g_sinTable[315] * rx;
  this->Tei_TowardScreen(vec1, vec2, vec3, vec4, slot.alphaT, this->state.slots[1].alphaT);
  vec1 += slot.vecBNow;
  vec2 += slot.vecBNow;
  vec3 += slot.vecBNow;
  vec4 += slot.vecBNow;
  this->state.renderFlag = RSF_ALPHA | RSF_DEPTH_SORTED;
  this->RenderTeiRect(&rpCnt, 255, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
}

// OFFSET: 0x00BD8080
// FUNCTION: fn_19887
__declspec(safebuffers) void CEffectPrim::RenderSpiralBlades(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    for (int i = 4; i < 18; ++i) {
      const float step = static_cast<float>(i);
      const float rx = slot.distance * step / 14.0f * static_cast<float>(i + 46) / 50.0f
        + slot.distance * g_sinTable[static_cast<int>(slot.height[8])] * 0.05f;
      const float shape = slot.height[10];
      int angle = slot.fullDisplayAngle;
      vec1.x = rx * g_cosTable[angle];
      vec1.z = rx * g_sinTable[angle];
      vec1.y = 0.0f;

      if (shape == static_cast<float>(TEI_QUAD_SQUARE)) {
        angle -= 90;
        if (angle < 0) {
          angle += 360;
        }
      } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_60_120)) {
        angle -= 60;
        if (angle < 0) {
          angle += 360;
        }
      } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_130_50)) {
        angle -= 130;
        if (angle < 0) {
          angle += 360;
        }
      }
      vec2.x = rx * g_cosTable[angle];
      vec2.z = rx * g_sinTable[angle];
      vec2.y = 0.0f;

      if (shape == static_cast<float>(TEI_QUAD_SQUARE)) {
        angle -= 90;
        if (angle < 0) {
          angle += 360;
        }
      } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_60_120)) {
        angle -= 120;
        if (angle < 0) {
          angle += 360;
        }
      } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_130_50)) {
        angle -= 50;
        if (angle < 0) {
          angle += 360;
        }
      }
      vec3.x = rx * g_cosTable[angle];
      vec3.z = rx * g_sinTable[angle];
      vec3.y = 0.0f;

      if (shape == static_cast<float>(TEI_QUAD_SQUARE)) {
        angle -= 90;
        if (angle < 0) {
          angle += 360;
        }
      } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_60_120)) {
        angle -= 60;
        if (angle < 0) {
          angle += 360;
        }
      } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_130_50)) {
        angle -= 130;
        if (angle < 0) {
          angle += 360;
        }
      }
      vec4.x = rx * g_cosTable[angle];
      vec4.z = rx * g_sinTable[angle];
      vec4.y = 0.0f;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      const vector3d position{this->placement.position.x, this->placement.position.y, this->placement.position.z};
      const float deltaX = slot.vecBNow.x - position.x;
      const float deltaZ = slot.vecBNow.z - position.z;
      float square = deltaX * deltaX;
      square += deltaZ * deltaZ;
      const float along = SquareRoot(square) / 12.0f * step;
      const vector3d base{along * g_cosTable[slot.riseAngle] + position.x, position.y - 12.0f + 0.0f, along * g_sinTable[slot.riseAngle] + position.z};
      const vector3d p1 = Sum(base, vec1);
      const vector3d p2 = Sum(base, vec2);
      const vector3d p3 = Sum(base, vec3);
      const vector3d p4 = Sum(base, vec4);

      switch (this->state.slots[0].flag1[2]) {
      case SPIRAL_BLADE_UNKNOWN_0:
      case SPIRAL_BLADE_UNKNOWN_3:
        this->RenderTeiRect(&rpCnt, slot.alphaB, p1, p2, p3, p4, wtm, 1, static_cast<unsigned char>(slot.flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case SPIRAL_BLADE_TORCH_RED:
        this->RenderTeiRect(
          &rpCnt, slot.alphaB, p2, p1, p4, p3, wtm, 0, static_cast<short>(i + slot.flag1[0]) % this->state.totalTexture, 1, 255, 150, 150, 0.0f, 1.0f, 0.0f, 1.0f, 0
        );
        break;
      }
    }
  }
}

// OFFSET: 0x00BDD370
// FUNCTION: fn_19901
void CEffectPrim::RenderTube(matrix& wtm) {
  ZeroVector3d prevStart;
  ZeroVector3d start;
  ZeroVector3d prevEnd;
  ZeroVector3d finish;
  int rpCnt = 0;

  for (int ec = 0; ec < 1; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];
    if (slot.life == 1 && slot.alphaB > 0) {
      const float deltaZ = slot.vecTNow.z - slot.vecTPre.z;
      const float deltaX = slot.vecTNow.x - slot.vecTPre.x;
      const float length = SquareRoot(deltaX * deltaX + deltaZ * deltaZ);
      const float dirZ = deltaZ / length;
      const float dirX = deltaX / length;
      short heading;
      for (heading = 0; heading <= 180; ++heading) {
        if (dirX >= g_cosTable[heading]) {
          break;
        }
      }
      if (heading <= 180) {
        heading = static_cast<short>(dirZ >= 0.0f ? heading : 360 - heading);
      } else {
        heading = 180;
      }
      short side = static_cast<short>(heading + 90);
      if (side >= 360) {
        side -= 360;
      }

      vector3d end;
      if (slot.process < 15) {
        const float t = g_sinTable[6 * slot.process];
        end = {
          (slot.vecTPre.x - slot.vecTNow.x) * t + slot.vecTNow.x, (slot.vecTPre.y - slot.vecTNow.y) * t + slot.vecTNow.y,
          (slot.vecTPre.z - slot.vecTNow.z) * t + slot.vecTNow.z
        };
      } else {
        end = slot.vecTPre;
      }

      int alpha;
      float radius;

      for (int pass = 0; pass < 2; ++pass) {
        for (int step = 0; step <= 10; ++step) {
          if (pass == 0) {
            radius = slot.maxHeight;
          } else if (pass == 1) {
            radius = slot.maxHeight + slot.maxHeight;
          }

          const int angle = step * 36;
          const float across = radius * g_cosTable[angle];
          const float up = radius * g_sinTable[angle];
          const float offsetX = across * g_cosTable[side];
          const float offsetZ = across * g_sinTable[side];
          start = slot.vecTNow;
          start.x += offsetX;
          start.y += up;
          start.z += offsetZ;
          finish = end;
          finish.x = end.x + offsetX;
          finish.y = end.y + up;
          finish.z += offsetZ;

          if (step > 0) {
            if (pass == 0) {
              alpha = slot.alphaB;
              if (slot.height[4] == 2.0f) {
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 0, 0, 1, 0, 100, 150, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (slot.height[4] == 3.0f) {
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 0, 0, 1, 255, 89, 182, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (slot.height[4] == 4.0f) {
                alpha = slot.alphaB / 2;
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 1, 0, 1, 50, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else {
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 0, 0, 1, 255, 255, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              }
            } else if (pass == 1) {
              if (slot.height[4] == 2.0f) {
                alpha = 2 * slot.alphaB;
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 0, 0, 1, 255, 50, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (slot.height[4] == 3.0f) {
                alpha = 2 * slot.alphaB;
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 0, 0, 1, 255, 89, 182, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else if (slot.height[4] == 4.0f) {
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 1, 0, 1, 50, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              } else {
                alpha = 2 * slot.alphaB;
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), prevStart, start, finish, prevEnd, wtm, 0, 0, 1, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              }
            }
          }

          prevStart = start;
          prevEnd = finish;
        }
      }
    }
  }
}

// OFFSET: 0x00BD4360
// FUNCTION: fn_19880
void CEffectPrim::RenderFieldPanel(matrix& wtm) {
  float cs1;
  float sn1;
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;
  int angle;
  float rx;
  int ec;

  for (ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
    const bool field = g_modeMgr.GetGameMode()->MapName() == "ecl_fild01.rsw";
    if (field && this->state.slots[ec].alphaB > 100) {
      this->state.slots[ec].alphaB = 100;
    }

    angle = this->state.slots[ec].fullDisplayAngle;
    rx = this->state.slots[ec].distance;

    if (this->state.slots[ec].height[8] >= g_fullCircleAngle || this->state.slots[ec].height[8] < 0.0f) {
      this->state.slots[ec].height[8] = 0.0f;
    }

    rx += g_sinTable[static_cast<int>(this->state.slots[ec].height[8])] * this->state.slots[ec].distance * 0.05f;

    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec1.x = cs1 * rx;
    vec1.z = sn1 * rx;
    vec1.y = 0.0f;

    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }

    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec2.x = cs1 * rx;
    vec2.z = sn1 * rx;
    vec2.y = 0.0f;

    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }

    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec3.x = cs1 * rx;
    vec3.z = sn1 * rx;
    vec3.y = 0.0f;

    angle += 90;
    if (angle >= 360) {
      angle -= 360;
    }

    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec4.x = cs1 * rx;
    vec4.z = sn1 * rx;
    vec4.y = 0.0f;

    if (this->state.slots[ec].height[9] == g_projectionDepthOffset) {
      vec1.x += g_effectIconRadius;
      vec2.x += g_effectIconRadius;
      vec3.x += g_effectIconRadius;
      vec4.x += g_effectIconRadius;
    }

    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    vec1 += this->state.slots[ec].vecBNow;
    vec2 += this->state.slots[ec].vecBNow;
    vec3 += this->state.slots[ec].vecBNow;
    vec4 += this->state.slots[ec].vecBNow;

    switch (this->state.slots[0].flag1[2]) {
      case FIELD_PANEL_WHITE_ALPHA_BLEND:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_PALE_BLUE:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 150, 150, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_REVERSED_BLUE:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 130, 130, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_MUTED_YELLOW:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 200, 200, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_REVERSED_WHITE_ALPHA_BLEND:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_REVERSED_WHITE:
      case FIELD_PANEL_ANIMATED_WHITE:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_PALE_GREEN:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 135, 255, 135, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_SELECTED_TINT: {
        const char tint = this->state.slots[0].flag1[3];
        if (tint == FIELD_PANEL_TINT_RED) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 135, 135, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else if (tint == FIELD_PANEL_TINT_ORANGE) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 205, 135, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else if (tint == FIELD_PANEL_TINT_YELLOW) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 135, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else if (tint == FIELD_PANEL_TINT_WHITE_ALPHA_BLEND) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else if (tint == FIELD_PANEL_TINT_BLUE) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 135, 135, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else if (tint == FIELD_PANEL_TINT_WHITE_ADDITIVE) {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        break;
      }
      case FIELD_PANEL_PALE_YELLOW:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 250, 250, 150, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_PALE_MINT:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 220, 250, 220, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_PEACH:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 252, 171, 143, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_SOFT_RED:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 250, 100, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_DARK_RED:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 94, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_PALE_MAGENTA:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 200, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_BLACK:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 0, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_PALE_RED:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 1, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 180, 180, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_HALF_ALPHA_WHITE:
        this->RenderTeiRect(&rpCnt, static_cast<short>(this->state.slots[ec].alphaB / 2), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_INDIGO:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 63, 72, 204, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case FIELD_PANEL_LOWERED_WHITE:
        vec1.y -= 110.0f;
        vec2.y -= 110.0f;
        vec3.y -= 110.0f;
        vec4.y -= 110.0f;
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec3), wtm, 0, static_cast<unsigned char>(this->state.slots[ec].flag1[0]), 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      default:
        break;
    }
    }
  }
}

// OFFSET: 0x00BD4E40
// FUNCTION: fn_19881
__declspec(safebuffers) void CEffectPrim::RenderBladeTrail(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    const vector3d& vecB = slot.vecBNow;
    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    const float rx = slot.distance * g_sinTable[static_cast<int>(slot.height[8])] * 0.05f + slot.distance;
    const float shape = slot.height[10];
    int angle = slot.fullDisplayAngle;
    vec1.x = rx * g_cosTable[angle];
    vec1.z = rx * g_sinTable[angle];
    vec1.y = 0.0f;

    if (shape == static_cast<float>(TEI_QUAD_SQUARE)) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_60_120)) {
      angle -= 60;
      if (angle < 0) {
        angle += 360;
      }
    } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_130_50)) {
      angle -= 130;
      if (angle < 0) {
        angle += 360;
      }
    }
    vec2.x = rx * g_cosTable[angle];
    vec2.z = rx * g_sinTable[angle];
    vec2.y = 0.0f;

    if (shape == static_cast<float>(TEI_QUAD_SQUARE)) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_60_120)) {
      angle -= 120;
      if (angle < 0) {
        angle += 360;
      }
    } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_130_50)) {
      angle -= 50;
      if (angle < 0) {
        angle += 360;
      }
    }
    vec3.x = rx * g_cosTable[angle];
    vec3.z = rx * g_sinTable[angle];
    vec3.y = 0.0f;

    if (shape == static_cast<float>(TEI_QUAD_SQUARE)) {
      angle -= 90;
      if (angle < 0) {
        angle += 360;
      }
    } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_60_120)) {
      angle -= 60;
      if (angle < 0) {
        angle += 360;
      }
    } else if (shape == static_cast<float>(TEI_QUAD_RECTANGLE_130_50)) {
      angle -= 130;
      if (angle < 0) {
        angle += 360;
      }
    }
    vec4.x = rx * g_cosTable[angle];
    vec4.z = rx * g_sinTable[angle];
    vec4.y = 0.0f;

    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

    int trail = 0;

    for (int i = 0; i < 10; i += 2) {
      const vector3d position{this->placement.position.x, this->placement.position.y, this->placement.position.z};
      const float deltaX = vecB.x - position.x;
      const float deltaZ = vecB.z - position.z;
      const float length = SquareRoot(deltaZ * deltaZ + deltaX * deltaX);
      short alpha = slot.alphaB;
      const float along = std::max(
        length / static_cast<float>(this->state.slots[0].flag1[5]) * static_cast<float>(slot.process) - static_cast<float>(i), 0.0f);
      const vector3d base{along * g_cosTable[slot.riseAngle] + position.x, position.y - 12.0f + 0.0f, along * g_sinTable[slot.riseAngle] + position.z};
      const vector3d p1 = Sum(base, vec1);
      const vector3d p2 = Sum(base, vec2);
      const vector3d p3 = Sum(base, vec3);
      const vector3d p4 = Sum(base, vec4);

      if (trail > 0) {
        alpha += 20 * (-5 - trail);
        if (alpha < 0) {
          alpha = 0;
        }
      }

      switch (this->state.slots[0].flag1[2]) {
      case BLADE_TRAIL_BLUE:
        this->RenderTeiRect(&rpCnt, alpha, p2, p1, p4, p3, wtm, 0, static_cast<unsigned char>(slot.flag1[0]), 1, 55, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case BLADE_TRAIL_PALEST_BLUE:
        this->RenderTeiRect(&rpCnt, alpha, p2, p1, p4, p3, wtm, 0, static_cast<unsigned char>(slot.flag1[0]), 1, 105, 105, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case BLADE_TRAIL_SOFT_BLUE:
        this->RenderTeiRect(&rpCnt, alpha, p2, p1, p4, p3, wtm, 0, static_cast<unsigned char>(slot.flag1[0]), 1, 75, 75, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case BLADE_TRAIL_PALE_BLUE:
        this->RenderTeiRect(&rpCnt, alpha, p2, p1, p4, p3, wtm, 0, static_cast<unsigned char>(slot.flag1[0]), 1, 85, 85, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      }

      ++trail;
    }
  }
}

// OFFSET: 0x00BD0CC0
// FUNCTION: fn_19871
void CEffectPrim::RenderFanBeam(matrix& wtm) {
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;

  float cs1;
  float sn1;
  float dist;
  int angle;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    vec3.x = 0.0f;
    vec3.z = 0.0f;
    vec3.y = this->state.slots[ec].height[0];

    vec4.x = 0.0f;
    vec4.z = 0.0f;
    vec4.y = this->state.slots[ec].height[0];

    if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_NARROW_BLUE_AND_YELLOW)) {
      angle = this->state.slots[ec].riseAngle - 1;
    } else {
      angle = this->state.slots[ec].riseAngle - 2;
    }
    if (angle < 0) {
      angle += 360;
    }
    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec1.x = cs1 * this->state.slots[ec].distance;
    vec1.z = sn1 * this->state.slots[ec].distance;
    dist = vec1.x;
    cs1 = g_cosTable[this->state.slots[ec].rotStart];
    sn1 = g_sinTable[this->state.slots[ec].rotStart];
    vec1.x = cs1 * dist;
    vec1.y = sn1 * dist;
    vec1.y += this->state.slots[ec].height[0];

    if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_NARROW_BLUE_AND_YELLOW)) {
      angle = this->state.slots[ec].riseAngle + 1;
    } else {
      angle = this->state.slots[ec].riseAngle + 2;
    }
    if (angle >= 360) {
      angle -= 360;
    }
    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec2.x = cs1 * this->state.slots[ec].distance;
    vec2.z = sn1 * this->state.slots[ec].distance;
    dist = vec2.x;
    cs1 = g_cosTable[this->state.slots[ec].rotStart];
    sn1 = g_sinTable[this->state.slots[ec].rotStart];
    vec2.x = cs1 * dist;
    vec2.y = sn1 * dist;
    vec2.y += this->state.slots[ec].height[0];

    if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_NARROW_BLUE_AND_YELLOW)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_WHITE)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_BLUE_WITH_ALPHA_BLENDED_YELLOW)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_GRAY_WITH_ALPHA_BLENDED_WHITE)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 50, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_FOREGROUND_BLUE)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }

    vec3.x = 0.0f;
    vec3.z = 0.0f;
    vec3.y = this->state.slots[ec].height[0];

    vec4.x = 0.0f;
    vec4.z = 0.0f;
    vec4.y = this->state.slots[ec].height[0];

    if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_NARROW_BLUE_AND_YELLOW)) {
      angle = this->state.slots[ec].riseAngle - 2;
    } else {
      angle = this->state.slots[ec].riseAngle - 5;
    }
    if (angle < 0) {
      angle += 360;
    }
    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec1.x = cs1 * this->state.slots[ec].distance;
    vec1.z = sn1 * this->state.slots[ec].distance;
    dist = vec1.x;
    cs1 = g_cosTable[this->state.slots[ec].rotStart];
    sn1 = g_sinTable[this->state.slots[ec].rotStart];
    vec1.x = cs1 * dist;
    vec1.y = sn1 * dist;
    vec1.y += this->state.slots[ec].height[0];

    if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_NARROW_BLUE_AND_YELLOW)) {
      angle = this->state.slots[ec].riseAngle + 2;
    } else {
      angle = this->state.slots[ec].riseAngle + 5;
    }
    if (angle >= 360) {
      angle -= 360;
    }
    cs1 = g_cosTable[angle];
    sn1 = g_sinTable[angle];
    vec2.x = cs1 * this->state.slots[ec].distance;
    vec2.z = sn1 * this->state.slots[ec].distance;
    dist = vec2.x;
    cs1 = g_cosTable[this->state.slots[ec].rotStart];
    sn1 = g_sinTable[this->state.slots[ec].rotStart];
    vec2.x = cs1 * dist;
    vec2.y = sn1 * dist;
    vec2.y += this->state.slots[ec].height[0];

    if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_NARROW_BLUE_AND_YELLOW)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_WHITE)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_BLUE_WITH_ALPHA_BLENDED_YELLOW)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 250, 250, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_GRAY_WITH_ALPHA_BLENDED_WHITE)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 250, 250, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].height[4] == static_cast<float>(FAN_BEAM_FOREGROUND_BLUE)) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BE34D0
// FUNCTION: fn_50927
void CEffectPrim::RenderFlatRect(int* rpCnt, short alpha, float x, float z, float y, float width, float depth, matrix& wtm, char tn, unsigned char red, unsigned char green, unsigned char blue) {
  ZeroVector3d corners[4];
  constexpr int cornerCount = sizeof(corners) / sizeof(corners[0]);
  for (int i = 0; i < cornerCount; ++i) {
    corners[i].y = y;
  }
  corners[0].x = x;
  corners[0].z = z;
  corners[1].x = x + width;
  corners[1].z = z;
  corners[2].x = x + width;
  corners[2].z = z + depth;
  corners[3].x = x;
  corners[3].z = z + depth;
  this->Tei_TowardScreen(corners[0], corners[1], corners[2], corners[3], this->state.slots[0].alphaT, this->state.slots[1].alphaT);
  this->RenderTeiRect(rpCnt, alpha, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, tn, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
}

// OFFSET: 0x00BE3640
// FUNCTION: fn_50928
void CEffectPrim::RenderFlatRectAtZero(int* rpCnt, short alpha, float x, float z, float width, float depth, matrix& wtm, char tn, unsigned char red, unsigned char green, unsigned char blue) {
  ZeroVector3d corners[4];
  constexpr int cornerCount = sizeof(corners) / sizeof(corners[0]);
  for (int i = 0; i < cornerCount; ++i) {
    corners[i].y = 0.0f;
  }
  corners[0].x = x;
  corners[0].z = z;
  corners[1].x = x + width;
  corners[1].z = z;
  corners[2].x = x + width;
  corners[2].z = z - depth;
  corners[3].x = x;
  corners[3].z = z - depth;
  this->Tei_TowardScreen(corners[0], corners[1], corners[2], corners[3], this->state.slots[0].alphaT, this->state.slots[1].alphaT);
  this->RenderTeiRect(rpCnt, alpha, static_cast<vector3d&>(corners[0]), static_cast<vector3d&>(corners[1]), static_cast<vector3d&>(corners[2]), static_cast<vector3d&>(corners[3]), wtm, 1, tn, 0, red, green, blue, 0.0f, 1.0f, 0.0f, 1.0f, 0);
}

// OFFSET: 0x00BE2DB0
// FUNCTION: fn_19921
void CEffectPrim::RenderStackedRings(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1 || slot.alphaB <= 0) {
      continue;
    }

    float y = -slot.height[0];
    float radius = slot.maxHeight;

    for (int i = 0; i < slot.flag1[0]; ++i) {
      if (i > 0) {
        y += slot.height[1];
        radius -= (2.2f - static_cast<float>(i) * 0.2f) * slot.distance;
      }

      short angle = static_cast<short>(slot.rotStart + 45 * i);
      while (angle >= 360) {
        angle -= 360;
      }
      vec1.Set(radius * g_cosTable[angle], y - 1.0f, radius * g_sinTable[angle]);
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      vec2.Set(radius * g_cosTable[angle], y - 1.0f, radius * g_sinTable[angle]);
      const short next = static_cast<short>(angle + 90);
      angle = next >= 360 ? static_cast<short>(next - 360) : next;
      vec3.Set(radius * g_cosTable[angle], y, radius * g_sinTable[angle]);
      angle += 90;
      if (angle >= 360) {
        angle -= 360;
      }
      vec4.Set(radius * g_cosTable[angle], y, radius * g_sinTable[angle]);

      switch (slot.flag1[4]) {
      case STACKED_RING_BLUE_ADDITIVE:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_GOLD:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 164, 136, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_GREEN:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_BLUE_ALPHA_BLEND:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 130, 130, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_RED:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_NEAR_BLACK:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 5, 5, 5, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_WHITE:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_MAGENTA:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 125, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_FAINT_PALE_BLUE:
        this->RenderTeiRect(&rpCnt, static_cast<short>(slot.alphaB / 10), vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 225, 225, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_PALE_BLUE_ADDITIVE:
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 125, 125, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case STACKED_RING_RED_WITH_WHITE_GLOW:
        this->RenderTeiRect(&rpCnt, static_cast<short>(slot.alphaB / 3), vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 55, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      default:
        break;
      }
    }
  }
}

// OFFSET: 0x00BD71B0
// FUNCTION: fn_19885
void CEffectPrim::RenderLightningTube(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  ZeroVector3d vecA;
  ZeroVector3d vecB;
  int rpCnt = 0;
  float radius;
  short angle;
  int alpha;
  float rx;
  float rz;
  float ry;
  float heightR[21];
  float distXR[21];
  float distZR[21];
  float tx;
  int ec;
  int i;
  int j;
  float speed;

  for (ec = 0; ec < 4; ++ec) {
    for (i = 0; i < this->state.slots[ec].vecTNow.y; ++i) {
      heightR[i] = SafeRandom(11) * 0.1f - 0.5f;
      distXR[i] = SafeRandom(11) * 0.1f - 0.5f;
      distZR[i] = SafeRandom(11) * 0.1f - 0.5f;
    }

    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0 && this->state.slots[ec].process > 0) {
      for (j = 0; j < this->state.slots[ec].vecTNow.y; ++j) {
        speed = 0.0f;
        if (j > 0) {
          rx = static_cast<float>(j);
          rx /= 5.0f;
          rx *= this->state.slots[ec].distance;
          speed += rx;
        }

        angle = static_cast<short>(this->state.slots[ec].height[j]);
        vecA.y = -15 * g_sinTable[angle] * this->state.slots[ec].vecTNow.x;
        vecA.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
        vecA.z = speed * g_sinTable[this->state.slots[ec].riseAngle];
        vecA.y += heightR[j] - 8.0f;
        vecA.x += distXR[j];
        vecA.z += distZR[j];

        speed = 0.0f;
        if (j + 1 > 0) {
          rx = static_cast<float>(j + 1);
          rx /= 5.0f;
          rx *= this->state.slots[ec].distance;
          speed += rx;
        }

        angle = static_cast<short>(this->state.slots[ec].height[j + 1]);
        vecB.y = -15 * g_sinTable[angle] * this->state.slots[ec].vecTNow.x;
        vecB.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
        vecB.z = speed * g_sinTable[this->state.slots[ec].riseAngle];
        vecB.y += heightR[j + 1] - 8.0f;
        vecB.x += distXR[j + 1];
        vecB.z += distZR[j + 1];

        this->Get_Angle(vecA.x - vecB.x, vecA.z - vecB.z, &angle);

        vecA += this->state.slots[ec].vecBNow;
        vecB += this->state.slots[ec].vecBNow;

        angle += 90;
        if (angle >= 360) {
          angle -= 360;
        }

        if (j > 0 && j < 19) {
          for (i = 0; i <= 3; ++i) {
            radius = this->state.slots[ec].maxHeight;
            rx = radius * g_cosTable[i * 120];
            ry = radius * g_sinTable[i * 120];
            tx = rx;
            rx = tx * g_cosTable[angle];
            rz = tx * g_sinTable[angle];

            vec2 = {rx, ry, rz};
            vec2 += vecA;

            vec4 = vecB;
            vec4.x += rx;
            vec4.y += ry;
            vec4.z += rz;

            if (i > 0) {
              if (j < 10) {
                alpha = this->state.slots[ec].alphaB - (9 - j) * 15;
              } else {
                alpha = this->state.slots[ec].alphaB - (j - 10) * 15;
              }
              if (alpha > 0) {
                this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec2, vec4, vec3, vec1, wtm, 0, 0, 1, SafeRandom(121), SafeRandom(121), 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
              }
            }

            vec1 = vec2;
            vec3 = vec4;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BDC3E0
// FUNCTION: fn_19898
__declspec(safebuffers) void CEffectPrim::RenderOrbitSquare(matrix& wtm) {
  float    cs1, sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int      rpCnt = 0;
  int Angle,AngleXZ;
  float Rx,Rz,Ry;
  vector3d vecM = {0.0f, 0.0f, 0.0f};
  int ec;

  for (ec=0 ; ec<4 ; ec++)
  {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0)
    {

      Rx=this->state.slots[ec].distance;
      Ry=0;
      Rz=0;

      cs1 = g_cosTable[this->state.slots[ec].fullDisplayAngle];
      sn1 = g_sinTable[this->state.slots[ec].fullDisplayAngle];

      vecM.x=(cs1*Rx) - (sn1*Ry);
      vecM.y=(sn1*Rx) + (cs1*Ry);

      Rx=vecM.x;

      cs1 = g_cosTable[this->state.slots[ec].riseAngle];
      sn1 = g_sinTable[this->state.slots[ec].riseAngle];

      vecM.x=(cs1*Rx) - (sn1*Rz);
      vecM.z=(sn1*Rx) + (cs1*Rz);

      AngleXZ = int(this->state.slots[ec].height[2]);
      Angle = this->state.slots[ec].rotStart;

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      Rx=cs1*this->state.slots[ec].height[1];

      vec1.y=sn1*this->state.slots[ec].height[1];

      Rz=0;

      cs1 = g_cosTable[AngleXZ];
      sn1 = g_sinTable[AngleXZ];

      vec1.x=(cs1*Rx) - (sn1*Rz);
      vec1.z=(sn1*Rx) + (cs1*Rz);

      Angle+=90;
      if (Angle>=360)
        Angle-=360;

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      Rx=cs1*this->state.slots[ec].height[1];

      vec2.y=sn1*this->state.slots[ec].height[1];

      Rz=0;

      cs1 = g_cosTable[AngleXZ];
      sn1 = g_sinTable[AngleXZ];

      vec2.x=(cs1*Rx) - (sn1*Rz);
      vec2.z=(sn1*Rx) + (cs1*Rz);

      Angle+=90;
      if (Angle>=360)
        Angle-=360;

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      Rx=cs1*this->state.slots[ec].height[1];

      vec3.y=sn1*this->state.slots[ec].height[1];

      Rz=0;

      cs1 = g_cosTable[AngleXZ];
      sn1 = g_sinTable[AngleXZ];

      vec3.x=(cs1*Rx) - (sn1*Rz);
      vec3.z=(sn1*Rx) + (cs1*Rz);

      Angle+=90;
      if (Angle>=360)
        Angle-=360;

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      Rx=cs1*this->state.slots[ec].height[1];

      vec4.y=sn1*this->state.slots[ec].height[1];

      Rz=0;

      cs1 = g_cosTable[AngleXZ];
      sn1 = g_sinTable[AngleXZ];

      vec4.x=(cs1*Rx) - (sn1*Rz);
      vec4.z=(sn1*Rx) + (cs1*Rz);

      const short alpha = this->state.slots[ec].alphaB;
      const char kind = this->state.slots[ec].flag1[0];
      const auto setFacingCorners = [](int angle, float radius, vector3d& first, vector3d& second, vector3d& third, vector3d& fourth) {
        const auto setCorner = [radius](vector3d& corner, int cornerAngle) {
          corner.x = g_cosTable[cornerAngle] * radius;
          corner.z = g_sinTable[cornerAngle] * radius;
        };

        const auto advance = [](int& a) {
          a += 90;
          if (a >= 360) {
            a -= 360;
          }
        };
        setCorner(first, angle);

        advance(angle);
        setCorner(second, angle);

        advance(angle);
        setCorner(third, angle);

        advance(angle);
        setCorner(fourth, angle);
      };

      if (kind == ORBIT_SQUARE_FACING_PALE_RED) {
        vec4.y = vec3.y = vec2.y = vec1.y = 0.0f;
        setFacingCorners(this->state.slots[ec].rotStart, this->state.slots[ec].height[1], vec1, vec2, vec3, vec4);
        this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
      }
      if (kind == ORBIT_SQUARE_FACING_BLUE || kind == ORBIT_SQUARE_FACING_GRAY) {
        vec4.y = vec3.y = vec2.y = vec1.y = 0.0f;
        setFacingCorners(this->state.slots[ec].rotStart, this->state.slots[ec].height[1], vec1, vec2, vec3, vec4);
        this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
      }

      vec1+=vecM;
      vec2+=vecM;
      vec3+=vecM;
      vec4+=vecM;

      vec1+=this->state.slots[ec].vecBNow;
      vec2+=this->state.slots[ec].vecBNow;
      vec3+=this->state.slots[ec].vecBNow;
      vec4+=this->state.slots[ec].vecBNow;

      if (kind == 0)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 100, 150, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (kind == 1)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 250, 250, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (kind == 2)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 250, 100, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (kind == 3)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (kind == 4)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 255, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (kind == 5)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 50, 255, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (kind == 6)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 250, 100, 100, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      else if (kind == 7)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
      else if (kind == 8)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      else if (kind == 9)
        this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 0, 0, 1, 70, 70, 70, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BD2FC0
// FUNCTION: fn_19877
void CEffectPrim::RenderGroundBar(matrix& wtm) {
  vector3d vec1{}, vec2{}, vec3{}, vec4{};
  vector3d edgeOffset{}, baseOffset{};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    int angle = this->state.slots[ec].riseAngle - 90;
    if (angle < 0) {
      angle += 360;
    }

    float cs = g_cosTable[angle];
    float sn = g_sinTable[angle];
    baseOffset.x = cs * this->state.slots[ec].height[0];
    baseOffset.z = sn * this->state.slots[ec].height[0];
    baseOffset.y = 0.0f;

    angle = this->state.slots[ec].riseAngle - 90;
    if (angle < 0) {
      angle += 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    edgeOffset.x = cs * this->state.slots[ec].maxHeight;
    edgeOffset.z = sn * this->state.slots[ec].maxHeight;
    edgeOffset.y = -6.0f;
    edgeOffset += baseOffset;

    float reach;
    float length = this->state.slots[ec].height[1];
    if (length < 100.0f) {
      angle = this->state.slots[ec].riseAngle - 180;
      if (angle < 0) {
        angle += 360;
      }

      cs = g_cosTable[angle];
      sn = g_sinTable[angle];
      reach = this->state.slots[ec].distance - length;
    } else {
      angle = this->state.slots[ec].riseAngle;
      cs = g_cosTable[angle];
      sn = g_sinTable[angle];
      reach = length - this->state.slots[ec].distance;
    }

    vec3.x = cs * reach;
    vec3.z = sn * reach;
    vec3.y = 0.0f;
    vec2 = vec3;
    vec3 += edgeOffset;

    length = this->state.slots[ec].height[1] + this->state.slots[ec].height[2];
    if (length < 100.0f) {
      angle = this->state.slots[ec].riseAngle - 180;
      if (angle < 0) {
        angle += 360;
      }

      cs = g_cosTable[angle];
      sn = g_sinTable[angle];
      reach = this->state.slots[ec].distance - length;
    } else {
      angle = this->state.slots[ec].riseAngle;
      cs = g_cosTable[angle];
      sn = g_sinTable[angle];
      reach = length - this->state.slots[ec].distance;
    }

    vec4.x = cs * reach;
    vec4.z = sn * reach;
    vec4.y = 0.0f;
    vec1 = vec4;
    vec4 += edgeOffset;

    angle = this->state.slots[ec].riseAngle + 90;
    if (angle >= 360) {
      angle -= 360;
    }

    cs = g_cosTable[angle];
    sn = g_sinTable[angle];
    edgeOffset.x = cs * this->state.slots[ec].maxHeight;
    edgeOffset.z = sn * this->state.slots[ec].maxHeight;
    edgeOffset.y = -6.0f;
    edgeOffset += baseOffset;

    vec2 += edgeOffset;
    vec1 += edgeOffset;

    if (this->state.slots[ec].flag1[0] == 0) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 225, 225, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 1) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 205, 205, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 2) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 185, 185, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 10) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 225, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 11) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 205, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 12) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 185, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 20) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 225, 255, 225, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 21) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 205, 255, 205, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 22) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 185, 255, 185, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 30) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 105, 105, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 31) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 65, 65, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 32) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 25, 25, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 33) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 103, 33, 177, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 34) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 66, 1, 104, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 35) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 178, 136, 236, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 36) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 241, 225, 178, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 37) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 202, 77, 65, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 38) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 148, 79, 73, 0.0f, 1.0f, 0.0f, 1.0f, 1);
    } else if (this->state.slots[ec].flag1[0] == 125) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 126) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 215, 215, 215, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    } else if (this->state.slots[ec].flag1[0] == 127) {
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 185, 185, 185, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BAE4B0
// FUNCTION: fn_19766
void CEffectPrim::Get_Angle(float x, float y, std::int16_t* angle) {
  const float length = SquareRoot(x * x + y * y);
  const float normalY = y / length;
  const float normalX = x / length;

  for (std::int16_t index = 0; index <= 180; ++index) {
    if (normalX >= g_cosTable[index]) {
      if (normalY >= 0.0f) {
        *angle = index;
      } else {
        *angle = 360 - index;
      }
      return;
    }
  }

  *angle = 180;
}

// OFFSET: 0x00BD7910
// FUNCTION: fn_19886
void CEffectPrim::RenderLightningArc(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  ZeroVector3d vecA;
  ZeroVector3d vecB;
  int rpCnt = 0;
  float radius;
  short angle;
  int alpha;
  float rx;
  float rz;
  float ry;
  float heightR[21];
  float distXR[21];
  float distZR[21];
  float tx;
  int ec;
  int i;
  int j;
  float speed;

  for (ec = 0; ec < 4; ++ec) {
    for (i = 0; i < this->state.slots[ec].vecTNow.y; ++i) {
      heightR[i] = SafeRandom(7) * 0.1f - 0.3f;
      distXR[i] = SafeRandom(7) * 0.1f - 0.3f;
      distZR[i] = SafeRandom(7) * 0.1f - 0.3f;
    }

    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0 && this->state.slots[ec].process > 0) {
      for (j = 0; j < this->state.slots[ec].vecTNow.y; ++j) {
        speed = 0.0f;
        if (this->state.slots[ec].height[j] > 0.0f) {
          rx = this->state.slots[ec].height[j] / 90.0f;
          rx *= this->state.slots[ec].distance;
          speed += rx;
        }

        angle = static_cast<short>(this->state.slots[ec].height[j]);
        vecA.y = -this->state.slots[ec].distance * g_sinTable[angle] * this->state.slots[ec].vecTNow.x;
        vecA.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
        vecA.z = speed * g_sinTable[this->state.slots[ec].riseAngle];
        vecA.y += heightR[j] - 2.0f;
        vecA.x += distXR[j];
        vecA.z += distZR[j];

        speed = 0.0f;
        if (this->state.slots[ec].height[j + 1] > 0.0f) {
          rx = this->state.slots[ec].height[j + 1] / 90.0f;
          rx *= this->state.slots[ec].distance;
          speed += rx;
        }

        angle = static_cast<short>(this->state.slots[ec].height[j + 1]);
        vecB.y = -this->state.slots[ec].distance * g_sinTable[angle] * this->state.slots[ec].vecTNow.x;
        vecB.x = speed * g_cosTable[this->state.slots[ec].riseAngle];
        vecB.z = speed * g_sinTable[this->state.slots[ec].riseAngle];
        vecB.y += heightR[j + 1] - 2.0f;
        vecB.x += distXR[j + 1];
        vecB.z += distZR[j + 1];

        this->Get_Angle(vecA.x - vecB.x, vecA.z - vecB.z, &angle);

        vecA += this->state.slots[ec].vecBNow;
        vecB += this->state.slots[ec].vecBNow;

        angle += 90;
        if (angle >= 360) {
          angle -= 360;
        }

        if (j > 0 && j < 19) {
          for (i = 0; i <= 3; ++i) {
            radius = this->state.slots[ec].maxHeight;
            rx = radius * g_cosTable[i * 120];
            ry = radius * g_sinTable[i * 120];
            tx = rx;
            rx = tx * g_cosTable[angle];
            rz = tx * g_sinTable[angle];

            vec2 = vecA;
            vec2.x += rx;
            vec2.y += ry;
            vec2.z += rz;

            vec4 = vecB;
            vec4.x += rx;
            vec4.y += ry;
            vec4.z += rz;

            if (i > 0) {
              alpha = this->state.slots[ec].alphaB - j * 5;
              if (alpha > 0) {
                if (this->state.slots[ec].fullDisplayAngle == 3) {
                  this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 200 + SafeRandom(50), SafeRandom(100), 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
                } else {
                  this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec2, vec4, vec3, vec1, wtm, 0, 0, 1, 120 - (20 - j) * 6, 120 - (20 - j) * 6, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
                }
              }
            }

            vec1 = vec2;
            vec3 = vec4;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BCFE80
// FUNCTION: fn_19868
__declspec(safebuffers) void CEffectPrim::RenderHaloLayers(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  float Rx;
  int ec;
  int Alpha;
  int Angle;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1) {
      for (int i = 10; i >= 1; i--) {
        if (this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
          Angle = 35;
        } else {
          Angle = 45;
        }

        const int step = 10 - i;
        if (this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_RAISED) {
          Rx = this->state.slots[ec].distance + step;
        } else if (this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_RAISED_QUICK_FADE) {
          Rx = this->state.slots[ec].distance + step;
        } else if (this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_WHITE_WITH_BLUE_GLOW) {
          Rx = this->state.slots[ec].distance + step;
        } else {
          Rx = this->state.slots[ec].distance + step * 3;
        }

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];
        this->state.slots[ec].vecBPre.x = cs1 * Rx;
        this->state.slots[ec].vecBPre.z = sn1 * Rx;
        this->state.slots[ec].vecBPre.y = 0;

        if (this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
          Angle += 110;
        } else {
          Angle += 90;
        }
        if (Angle >= 360) {
          Angle -= 360;
        }

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];
        this->state.slots[ec].vecBNow.x = cs1 * Rx;
        this->state.slots[ec].vecBNow.z = sn1 * Rx;
        this->state.slots[ec].vecBNow.y = 0;

        if (this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
          Angle += 70;
        } else {
          Angle += 90;
        }
        if (Angle >= 360) {
          Angle -= 360;
        }

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];
        this->state.slots[ec].vecTNow.x = cs1 * Rx;
        this->state.slots[ec].vecTNow.z = sn1 * Rx;
        this->state.slots[ec].vecTNow.y = 0;

        if (this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
          Angle += 110;
        } else {
          Angle += 90;
        }
        if (Angle >= 360) {
          Angle -= 360;
        }

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];
        this->state.slots[ec].vecTPre.x = cs1 * Rx;
        this->state.slots[ec].vecTPre.z = sn1 * Rx;
        this->state.slots[ec].vecTPre.y = 0;

        vec1 = this->state.slots[ec].vecBPre;
        vec2 = this->state.slots[ec].vecBNow;
        vec3 = this->state.slots[ec].vecTNow;
        vec4 = this->state.slots[ec].vecTPre;

        const float offsetX = this->state.slots[ec].height[0];
        vec1.x += offsetX;
        vec2.x += offsetX;
        vec3.x += offsetX;
        vec4.x += offsetX;

        this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

        if (this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_RAISED || this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_RAISED_QUICK_FADE || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
          vec1.y -= 40.0f;
          vec2.y -= 40.0f;
          vec3.y -= 40.0f;
          vec4.y -= 40.0f;
        } else {
          vec1.y -= 30.0f;
          vec2.y -= 30.0f;
          vec3.y -= 30.0f;
          vec4.y -= 30.0f;
        }

        Alpha = this->state.slots[ec].height[i];
        if (Alpha > 0) {
          if (this->state.slots[ec].flag1[4] == HALO_LAYER_BLACK_ALPHA_BLEND) {
            this->RenderTeiRect(&rpCnt, Alpha, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 0, 0, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[4] == HALO_LAYER_DARK_GRAY_WITH_OUTER_PASS) {
            if (i == 10) {
              this->RenderTeiRect(&rpCnt, Alpha / 2, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 0, 10, 10, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            }
            this->RenderTeiRect(&rpCnt, Alpha, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 0, 10, 10, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_WHITE_WITH_BLUE_GLOW) {
            this->RenderTeiRect(&rpCnt, Alpha, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
            this->RenderTeiRect(&rpCnt, Alpha, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else {
            this->RenderTeiRect(&rpCnt, Alpha, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          }
        }

        if (this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_BLUE_GLOW || this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
          this->state.slots[ec].vecBPre *= 1.1f;
          this->state.slots[ec].vecBNow *= 1.1f;
          this->state.slots[ec].vecTPre *= 1.1f;
          this->state.slots[ec].vecTNow *= 1.1f;

          vec1 = this->state.slots[ec].vecBPre;
          vec2 = this->state.slots[ec].vecBNow;
          vec3 = this->state.slots[ec].vecTNow;
          vec4 = this->state.slots[ec].vecTPre;

          const float glowOffsetX = this->state.slots[ec].height[0];
          vec1.x += glowOffsetX;
          vec2.x += glowOffsetX;
          vec3.x += glowOffsetX;
          vec4.x += glowOffsetX;

          this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

          if (this->state.slots[ec].flag1[4] == HALO_LAYER_TIGHT_WHITE_WITH_BLUE_GLOW) {
            vec1.y -= 30.0f;
            vec2.y -= 30.0f;
            vec3.y -= 30.0f;
            vec4.y -= 30.0f;
          } else {
            vec1.y -= 40.0f;
            vec2.y -= 40.0f;
            vec3.y -= 40.0f;
            vec4.y -= 40.0f;
          }

          Alpha = this->state.slots[ec].height[i];
          if (Alpha > 0) {
            if (this->state.slots[ec].flag1[4] == HALO_LAYER_WIDE_WHITE_WITH_RED_GLOW) {
              this->RenderTeiRect(&rpCnt, Alpha, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 0, 255, 5, 5, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            } else {
              this->RenderTeiRect(&rpCnt, Alpha, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 0, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
            }
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BDDBC0
// FUNCTION: fn_19903
__declspec(safebuffers) void CEffectPrim::RenderGroundBubbles(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  vector3d vec5 = {0.0f, 0.0f, 0.0f};
  vector3d vec6 = {0.0f, 0.0f, 0.0f};
  vector3d vec7 = {0.0f, 0.0f, 0.0f};
  vector3d vec8 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int count;
  int angle;
  float rx;
  int ec;

  angle = 45;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1) {
      rx = this->state.slots[ec].distance;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec1.x = cs1 * rx;
      vec1.z = sn1 * rx;
      vec1.y = 0;

      cs1 = g_cosTable[angle + 90];
      sn1 = g_sinTable[angle + 90];
      vec2.x = cs1 * rx;
      vec2.z = sn1 * rx;
      vec2.y = 0;

      cs1 = g_cosTable[angle + 180];
      sn1 = g_sinTable[angle + 180];
      vec3.x = cs1 * rx;
      vec3.z = sn1 * rx;
      vec3.y = 0;

      cs1 = g_cosTable[angle + 270];
      sn1 = g_sinTable[angle + 270];
      vec4.x = cs1 * rx;
      vec4.z = sn1 * rx;
      vec4.y = 0;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      vec5 = vec1;
      vec6 = vec2;
      vec7 = vec3;
      vec8 = vec4;

      vec1 = vec5 + this->state.slots[ec].vecBPre;
      vec2 = vec6 + this->state.slots[ec].vecBPre;
      vec3 = vec7 + this->state.slots[ec].vecBPre;
      vec4 = vec8 + this->state.slots[ec].vecBPre;

      {
        if (this->state.slots[ec].flag1[1] == 2)
          count = 150;
        else
          count = 130;

        if (vec1.y < -1)
          count = 130 + ((vec1.y + 1) * 4);
      }

      if (count < 0)
        count = 0;
      if (vec1.y <= 0) {
        if (this->state.slots[ec].flag1[1] == 2)
          this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        else
          this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }

      {
        vec1 = vec5 + this->state.slots[ec].vecBNow;
        vec2 = vec6 + this->state.slots[ec].vecBNow;
        vec3 = vec7 + this->state.slots[ec].vecBNow;
        vec4 = vec8 + this->state.slots[ec].vecBNow;

        {
          if (this->state.slots[ec].flag1[1] == 2)
            count = 150;
          else
            count = 130;
          if (vec1.y < -1)
            count = 130 + ((vec1.y + 1) * 4);
        }

        if (count < 0)
          count = 0;
        if (vec1.y <= 0) {
          if (this->state.slots[ec].flag1[1] == 2)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }

        vec1 = vec5 + this->state.slots[ec].vecTPre;
        vec2 = vec6 + this->state.slots[ec].vecTPre;
        vec3 = vec7 + this->state.slots[ec].vecTPre;
        vec4 = vec8 + this->state.slots[ec].vecTPre;

        {
          if (this->state.slots[ec].flag1[1] == 2)
            count = 150;
          else
            count = 130;
          if (vec1.y < -1)
            count = 130 + ((vec1.y + 1) * 4);
        }

        if (count < 0)
          count = 0;
        if (vec1.y <= 0) {
          if (this->state.slots[ec].flag1[1] == 2)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }

        vec1 = vec5 + this->state.slots[ec].vecTNow;
        vec2 = vec6 + this->state.slots[ec].vecTNow;
        vec3 = vec7 + this->state.slots[ec].vecTNow;
        vec4 = vec8 + this->state.slots[ec].vecTNow;

        {
          if (this->state.slots[ec].flag1[1] == 2)
            count = 150;
          else
            count = 130;
          if (vec1.y < -1)
            count = 130 + ((vec1.y + 1) * 4);
        }

        if (count < 0)
          count = 0;
        if (vec1.y <= 0) {
          if (this->state.slots[ec].flag1[1] == 2)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
      }
    }
  }
}

// OFFSET: 0x00BAE540
// FUNCTION: fn_51924
void CEffectPrim::GuardPoint(int Rx, int Ry, float sn2, float cs2, float sn1, float cs1, vector3d& vecA, vector3d& vecM) {
  float Rz;

  vecA.y = Ry * sn2;
  vecA.z = Ry * cs2;
  vecA.x = static_cast<float>(Rx);

  Rx = static_cast<int>(vecA.x);
  Rz = vecA.z;

  vecA.x = Rx * cs1 - Rz * sn1;
  vecA.z = Rx * sn1 + Rz * cs1;

  vecA += vecM;
}

// OFFSET: 0x00BD95A0
// FUNCTION: fn_19892
void CEffectPrim::RenderSphereCage(matrix& wtm) {
  float cs1;
  float sn1;
  float cs2;
  float sn2;
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  vector3d vecM;
  int rpCnt = 0;
  int add;
  int add2;
  int angle;
  int angle2;
  float rx;
  float rz;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1) {
      for (int count2 = 0; count2 < 3; ++count2) {
        for (int count = 0; count < 5; ++count) {
          add = count * 45 - 90;
          add2 = count2 * 45 - 45;

          this->state.slots[ec].distance = (count2 - 1) * 1.0f;

          if (this->state.slots[ec].distance < 0.0f) {
            this->state.slots[ec].distance *= -1.0f;
          }

          this->state.slots[ec].distance = 1.5f - this->state.slots[ec].distance + 1.5f;

          angle2 = add2;
          if (angle2 >= 360) {
            angle2 -= 360;
          }
          if (angle2 < 0) {
            angle2 += 360;
          }

          sn2 = g_sinTable[angle2];
          cs2 = g_cosTable[angle2];

          rx = this->state.slots[ec].maxHeight;

          vecM.y = rx * sn2;
          rz = rx * cs2;

          angle = this->state.slots[ec].rotStart + add;
          if (angle >= 360) {
            angle -= 360;
          }
          if (angle < 0) {
            angle += 360;
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          rx = rz;

          vecM.x = rx * cs1;
          vecM.z = rx * sn1;

          vecM.y += -(this->state.slots[ec].maxHeight + 2.0f);

          angle2 = 90 + add2;
          if (angle2 >= 360) {
            angle2 -= 360;
          }
          if (angle2 < 0) {
            angle2 += 360;
          }

          cs2 = g_cosTable[angle2];
          sn2 = g_sinTable[angle2];

          angle = this->state.slots[ec].rotStart + add - 90;
          if (angle >= 360) {
            angle -= 360;
          }
          if (angle < 0) {
            angle += 360;
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          GuardPoint(static_cast<int>(this->state.slots[ec].distance), static_cast<int>(this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec1, vecM);
          GuardPoint(static_cast<int>(-this->state.slots[ec].distance), static_cast<int>(this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec2, vecM);
          GuardPoint(static_cast<int>(-this->state.slots[ec].distance), static_cast<int>(-this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec3, vecM);
          GuardPoint(static_cast<int>(this->state.slots[ec].distance), static_cast<int>(-this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec4, vecM);

          if (this->state.slots[ec].flag1[0] == 3) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 100, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 2) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 155, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 4) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 150, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 5) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 100, 100, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 205, 255, 205, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          }

          angle2 = add2;
          if (angle2 >= 360) {
            angle2 -= 360;
          }
          if (angle2 < 0) {
            angle2 += 360;
          }

          cs2 = g_cosTable[angle2];
          sn2 = g_sinTable[angle2];

          rx = this->state.slots[ec].maxHeight + 0.2f;

          vecM.y = rx * sn2;
          rz = rx * cs2;

          angle = this->state.slots[ec].rotStart + add;
          if (angle >= 360) {
            angle -= 360;
          }
          if (angle < 0) {
            angle += 360;
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          rx = rz;

          vecM.x = rx * cs1;
          vecM.z = rx * sn1;

          vecM.y += -this->state.slots[ec].maxHeight;

          angle2 = 90 + add2;
          if (angle2 >= 360) {
            angle2 -= 360;
          }
          if (angle2 < 0) {
            angle2 += 360;
          }

          cs2 = g_cosTable[angle2];
          sn2 = g_sinTable[angle2];

          angle = this->state.slots[ec].rotStart + add - 90;
          if (angle >= 360) {
            angle -= 360;
          }
          if (angle < 0) {
            angle += 360;
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          GuardPoint(static_cast<int>(this->state.slots[ec].distance), static_cast<int>(this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec1, vecM);
          GuardPoint(static_cast<int>(-this->state.slots[ec].distance), static_cast<int>(this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec2, vecM);
          GuardPoint(static_cast<int>(-this->state.slots[ec].distance), static_cast<int>(-this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec3, vecM);
          GuardPoint(static_cast<int>(this->state.slots[ec].distance), static_cast<int>(-this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec4, vecM);

          if (this->state.slots[ec].flag1[0] == 3) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 100, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 2) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 155, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 4) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 150, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 5) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 100, 100, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          }

          angle2 = add2;
          if (angle2 >= 360) {
            angle2 -= 360;
          }
          if (angle2 < 0) {
            angle2 += 360;
          }

          cs2 = g_cosTable[angle2];
          sn2 = g_sinTable[angle2];

          rx = this->state.slots[ec].maxHeight + 0.4f + this->state.slots[ec].height[0];

          vecM.y = rx * sn2;
          rz = rx * cs2;

          angle = this->state.slots[ec].rotStart + add;
          if (angle >= 360) {
            angle -= 360;
          }
          if (angle < 0) {
            angle += 360;
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          rx = rz;

          vecM.x = rx * cs1;
          vecM.z = rx * sn1;

          vecM.y += -this->state.slots[ec].maxHeight;

          angle2 = 90 + add2;
          if (angle2 >= 360) {
            angle2 -= 360;
          }
          if (angle2 < 0) {
            angle2 += 360;
          }

          cs2 = g_cosTable[angle2];
          sn2 = g_sinTable[angle2];

          angle = this->state.slots[ec].rotStart + add - 90;
          if (angle >= 360) {
            angle -= 360;
          }
          if (angle < 0) {
            angle += 360;
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          GuardPoint(static_cast<int>(this->state.slots[ec].distance), static_cast<int>(this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec1, vecM);
          GuardPoint(static_cast<int>(-this->state.slots[ec].distance), static_cast<int>(this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec2, vecM);
          GuardPoint(static_cast<int>(-this->state.slots[ec].distance), static_cast<int>(-this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec3, vecM);
          GuardPoint(static_cast<int>(this->state.slots[ec].distance), static_cast<int>(-this->state.slots[ec].distance), sn2, cs2, sn1, cs1, vec4, vecM);

          if (this->state.slots[ec].flag1[0] == 3) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, 255, 100, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 2) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, 255, 155, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 4) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, 255, 150, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else if (this->state.slots[ec].flag1[0] == 5) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 100, 100, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          } else {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, 225, 255, 225, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BD1F40
// FUNCTION: fn_19874
void CEffectPrim::RenderLayeredGlow(matrix& wtm) {
  vector3d vec1;
  vector3d vec2;
  vector3d vec3;
  vector3d vec4;
  int rpCnt = 0;
  float rx;
  const int angle = 0;

  const int ec = 0;
  if (this->state.slots[ec].life != 1) {
    return;
  }
  if (this->state.slots[ec].alphaB <= 0) {
    return;
  }
  {
      if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_TWO_EXTRA_GLOWS) {
        rx = this->state.slots[ec].distance * g_masterReachDistance;
        rx += g_sinTable[static_cast<int>(this->state.slots[ec].height[8])] * this->state.slots[ec].distance * 0.05f;

        vec1.x = g_cosTable[angle] * rx;
        vec1.z = g_sinTable[angle] * rx;
        vec1.y = 0.0f;
        vec2.x = g_cosTable[angle + 90] * rx;
        vec2.z = g_sinTable[angle + 90] * rx;
        vec2.y = 0.0f;
        vec3.x = g_cosTable[angle + 180] * rx;
        vec3.z = g_sinTable[angle + 180] * rx;
        vec3.y = 0.0f;
        vec4.x = g_cosTable[angle + 270] * rx;
        vec4.z = g_sinTable[angle + 270] * rx;
        vec4.y = 0.0f;

        this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

        vec1 += this->state.slots[ec].vecBNow;
        vec2 += this->state.slots[ec].vecBNow;
        vec3 += this->state.slots[ec].vecBNow;
        vec4 += this->state.slots[ec].vecBNow;

        this->RenderTeiRect(&rpCnt, static_cast<short>(this->state.slots[ec].alphaB / 2), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

        rx = this->state.slots[ec].distance * 1.7f;
        rx += g_sinTable[static_cast<int>(this->state.slots[ec].height[8])] * this->state.slots[ec].distance * 0.05f;

        vec1.x = g_cosTable[angle] * rx;
        vec1.z = g_sinTable[angle] * rx;
        vec1.y = 0.0f;
        vec2.x = g_cosTable[angle + 90] * rx;
        vec2.z = g_sinTable[angle + 90] * rx;
        vec2.y = 0.0f;
        vec3.x = g_cosTable[angle + 180] * rx;
        vec3.z = g_sinTable[angle + 180] * rx;
        vec3.y = 0.0f;
        vec4.x = g_cosTable[angle + 270] * rx;
        vec4.z = g_sinTable[angle + 270] * rx;
        vec4.y = 0.0f;

        this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

        vec1 += this->state.slots[ec].vecBNow;
        vec2 += this->state.slots[ec].vecBNow;
        vec3 += this->state.slots[ec].vecBNow;
        vec4 += this->state.slots[ec].vecBNow;

        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW) {
        rx = this->state.slots[ec].distance * 1.3f;
        rx += g_sinTable[static_cast<int>(this->state.slots[ec].height[8])] * this->state.slots[ec].distance * 0.05f;

        vec1.x = g_cosTable[angle] * rx;
        vec1.z = g_sinTable[angle] * rx;
        vec1.y = 0.0f;
        vec2.x = g_cosTable[angle + 90] * rx;
        vec2.z = g_sinTable[angle + 90] * rx;
        vec2.y = 0.0f;
        vec3.x = g_cosTable[angle + 180] * rx;
        vec3.z = g_sinTable[angle + 180] * rx;
        vec3.y = 0.0f;
        vec4.x = g_cosTable[angle + 270] * rx;
        vec4.z = g_sinTable[angle + 270] * rx;
        vec4.y = 0.0f;

        this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

        vec1 += this->state.slots[ec].vecBNow;
        vec2 += this->state.slots[ec].vecBNow;
        vec3 += this->state.slots[ec].vecBNow;
        vec4 += this->state.slots[ec].vecBNow;

        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }

      rx = this->state.slots[ec].distance;
      rx += g_sinTable[static_cast<int>(this->state.slots[ec].height[8])] * this->state.slots[ec].distance * 0.05f;

      vec1.x = g_cosTable[angle] * rx;
      vec1.z = g_sinTable[angle] * rx;
      vec1.y = 0.0f;
      vec2.x = g_cosTable[angle + 90] * rx;
      vec2.z = g_sinTable[angle + 90] * rx;
      vec2.y = 0.0f;
      vec3.x = g_cosTable[angle + 180] * rx;
      vec3.z = g_sinTable[angle + 180] * rx;
      vec3.y = 0.0f;
      vec4.x = g_cosTable[angle + 270] * rx;
      vec4.z = g_sinTable[angle + 270] * rx;
      vec4.y = 0.0f;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      vec1 += this->state.slots[ec].vecBNow;
      vec2 += this->state.slots[ec].vecBNow;
      vec3 += this->state.slots[ec].vecBNow;
      vec4 += this->state.slots[ec].vecBNow;

      short pw = 10;
      if (this->state.isChangeProcessed == DRIFTING_ORB_DISPERSING) {
        pw = 0;
      }

      if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_BROWN_GLOW) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 68, 42, 30, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_FIRE) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, pw, 0, 0, 255, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_LIGHTNING) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, pw, 0, 0, 200, 200, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_WATER) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, pw, 0, 0, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_STONE) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, pw, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 40, 40, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (this->state.slots[ec].flag1[0] == DRIFTING_ORB_STYLE_TWO_EXTRA_GLOWS) {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 40, 40, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 0, 0, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }

      auto& slot = this->state.slots[ec];
      rx = slot.distance * g_depthAverageHalf;
      rx += g_sinTable[static_cast<int>(slot.height[8])] * slot.distance * 0.05f;

      vec1.x = g_cosTable[angle] * rx;
      vec1.z = g_sinTable[angle] * rx;
      vec1.y = 0.0f;
      vec2.x = g_cosTable[angle + 90] * rx;
      vec2.z = g_sinTable[angle + 90] * rx;
      vec2.y = 0.0f;
      vec3.x = g_cosTable[angle + 180] * rx;
      vec3.z = g_sinTable[angle + 180] * rx;
      vec3.y = 0.0f;
      vec4.x = g_cosTable[angle + 270] * rx;
      vec4.z = g_sinTable[angle + 270] * rx;
      vec4.y = 0.0f;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      vec1 += slot.vecBNow;
      vec2 += slot.vecBNow;
      vec3 += slot.vecBNow;
      vec4 += slot.vecBNow;

      if (slot.flag1[0] == DRIFTING_ORB_STYLE_BROWN_GLOW) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == DRIFTING_ORB_STYLE_FIRE) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == DRIFTING_ORB_STYLE_LIGHTNING) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 200, 200, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == DRIFTING_ORB_STYLE_WATER) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 50, 50, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == DRIFTING_ORB_STYLE_STONE) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 100, 150, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == DRIFTING_ORB_STYLE_ONE_EXTRA_GLOW) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 150, 150, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == DRIFTING_ORB_STYLE_TWO_EXTRA_GLOWS) {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
  }
}

// OFFSET: 0x00BD9FC0
// FUNCTION: fn_19893
__declspec(safebuffers) void CEffectPrim::RenderOrbitIcons(matrix& wtm, float scale, unsigned char red, unsigned char green, unsigned char blue) {
  float cs1;
  float sn1;
  vector3d vec1;
  vec1.x = 0.0f;
  vec1.y = 0.0f;
  vec1.z = 0.0f;
  vector3d vec2;
  vec2.x = 0.0f;
  vec2.y = 0.0f;
  vec2.z = 0.0f;
  vector3d vec3;
  vec3.x = 0.0f;
  vec3.y = 0.0f;
  vec3.z = 0.0f;
  vector3d vec4;
  vec4.x = 0.0f;
  vec4.y = 0.0f;
  vec4.z = 0.0f;
  vector3d vec5;
  vector3d vec6;
  vector3d vec7;
  vector3d vec8;
  int rpCnt = 0;
  int count;
  int angle;
  float rx;
  int ec;

  angle = 0;

  for (ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1) {
      if (this->state.slots[ec].flag1[4] == 1) {
        red = 255;
        green = 20;
        blue = 20;
      }

      rx = this->state.slots[ec].distance * scale;

      float length;
      length = 4.0f;

      this->state.slots[ec].vecBPre.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[3])] * length;
      this->state.slots[ec].vecBPre.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[3])] * length;
      this->state.slots[ec].vecBNow.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[7])] * length;
      this->state.slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[7])] * length;
      this->state.slots[ec].vecTPre.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[11])] * length;
      this->state.slots[ec].vecTPre.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[11])] * length;
      this->state.slots[ec].vecTNow.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[15])] * length;
      this->state.slots[ec].vecTNow.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[15])] * length;

      angle = 45;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec1.x = cs1 * rx;
      vec1.z = sn1 * rx;
      vec1.y = 0.0f;

      angle += 90;
      if (angle >= 360)
        angle -= 360;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec2.x = cs1 * rx;
      vec2.z = sn1 * rx;
      vec2.y = 0.0f;

      angle += 90;
      if (angle >= 360)
        angle -= 360;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec3.x = cs1 * rx;
      vec3.z = sn1 * rx;
      vec3.y = 0.0f;

      angle += 90;
      if (angle >= 360)
        angle -= 360;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec4.x = cs1 * rx;
      vec4.z = sn1 * rx;
      vec4.y = 0.0f;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      vec5 = vec1;
      vec6 = vec2;
      vec7 = vec3;
      vec8 = vec4;
      int dif;

      dif = static_cast<int>(this->state.slots[ec].height[3] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[2] == 0.0f || this->state.slots[ec].height[2] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecBPre;
        vec2 = vec6 + this->state.slots[ec].vecBPre;
        vec3 = vec7 + this->state.slots[ec].vecBPre;
        vec4 = vec8 + this->state.slots[ec].vecBPre;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecBPre;
        vec2 = vec5 + this->state.slots[ec].vecBPre;
        vec3 = vec8 + this->state.slots[ec].vecBPre;
        vec4 = vec7 + this->state.slots[ec].vecBPre;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(static_cast<int>(this->state.slots[ec].height[1])), vec1, vec2, vec3, vec4, wtm, 0, static_cast<char>(this->state.slots[ec].height[2]), 0, red, green, blue,
        0.0f, 1.0f, 0.0f, 1.0f, 2
      );
      dif = static_cast<int>(this->state.slots[ec].height[7] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[6] == 0.0f || this->state.slots[ec].height[6] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecBNow;
        vec2 = vec6 + this->state.slots[ec].vecBNow;
        vec3 = vec7 + this->state.slots[ec].vecBNow;
        vec4 = vec8 + this->state.slots[ec].vecBNow;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecBNow;
        vec2 = vec5 + this->state.slots[ec].vecBNow;
        vec3 = vec8 + this->state.slots[ec].vecBNow;
        vec4 = vec7 + this->state.slots[ec].vecBNow;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(static_cast<int>(this->state.slots[ec].height[5])), vec1, vec2, vec3, vec4, wtm, 0, static_cast<char>(this->state.slots[ec].height[6]), 0, red, green, blue,
        0.0f, 1.0f, 0.0f, 1.0f, 2
      );
      dif = static_cast<int>(this->state.slots[ec].height[11] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[10] == 0.0f || this->state.slots[ec].height[10] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecTPre;
        vec2 = vec6 + this->state.slots[ec].vecTPre;
        vec3 = vec7 + this->state.slots[ec].vecTPre;
        vec4 = vec8 + this->state.slots[ec].vecTPre;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecTPre;
        vec2 = vec5 + this->state.slots[ec].vecTPre;
        vec3 = vec8 + this->state.slots[ec].vecTPre;
        vec4 = vec7 + this->state.slots[ec].vecTPre;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(static_cast<int>(this->state.slots[ec].height[9])), vec1, vec2, vec3, vec4, wtm, 0, static_cast<char>(this->state.slots[ec].height[10]), 0, red, green, blue,
        0.0f, 1.0f, 0.0f, 1.0f, 2
      );
      dif = static_cast<int>(this->state.slots[ec].height[15] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[14] == 0.0f || this->state.slots[ec].height[14] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecTNow;
        vec2 = vec6 + this->state.slots[ec].vecTNow;
        vec3 = vec7 + this->state.slots[ec].vecTNow;
        vec4 = vec8 + this->state.slots[ec].vecTNow;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecTNow;
        vec2 = vec5 + this->state.slots[ec].vecTNow;
        vec3 = vec8 + this->state.slots[ec].vecTNow;
        vec4 = vec7 + this->state.slots[ec].vecTNow;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(static_cast<int>(this->state.slots[ec].height[13])), vec1, vec2, vec3, vec4, wtm, 0, static_cast<char>(this->state.slots[ec].height[14]), 0, red, green, blue,
        0.0f, 1.0f, 0.0f, 1.0f, 2
      );
    }
  }
}

// OFFSET: 0x00BDF0A0
// FUNCTION: fn_19908
void CEffectPrim::RenderRainbow(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int basicAngle;
  int angle;
  int order;
  float cs1;
  float sn1;
  float cs2;
  float sn2;
  float dist;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      basicAngle = this->state.slots[ec].fullDisplayAngle;
      basicAngle /= 20;

      for (int rcolor = 0; rcolor < 7; ++rcolor) {
        order = 0;
        for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
          angle = count + this->state.slots[ec].rotStart;
          if (angle >= 360) {
            angle -= 360;
          }

          cs1 = g_cosTable[angle];
          sn1 = g_sinTable[angle];

          vec1.x = static_cast<float>(cs1 * this->state.slots[ec].distance * (1.0 - rcolor * 0.05f));
          vec1.y = static_cast<float>(sn1 * this->state.slots[ec].distance * (1.0 - rcolor * 0.05f) * 2);
          vec1.z = 0.0f;

          vec4.x = static_cast<float>(cs1 * this->state.slots[ec].distance * (1.0 - (rcolor + 1) * 0.05f));
          vec4.y = static_cast<float>(sn1 * this->state.slots[ec].distance * (1.0 - (rcolor + 1) * 0.05f) * 2);
          vec4.z = 0.0f;

          cs1 = g_cosTable[this->state.slots[ec].riseAngle];
          sn1 = g_sinTable[this->state.slots[ec].riseAngle];
          dist = vec1.x;

          vec1.x = cs1 * dist;
          vec1.z = sn1 * dist;

          dist = vec4.x;

          vec4.x = cs1 * dist;
          vec4.z = sn1 * dist;

          angle = count + this->state.slots[ec].rotStart + basicAngle;
          if (angle >= 360) {
            angle -= 360;
          }

          cs2 = g_cosTable[angle];
          sn2 = g_sinTable[angle];

          vec2.x = static_cast<float>(cs2 * this->state.slots[ec].distance * (1.0 - rcolor * 0.05f));
          vec2.y = static_cast<float>(sn2 * this->state.slots[ec].distance * (1.0 - rcolor * 0.05f) * 2);
          vec2.z = 0.0f;

          vec3.x = static_cast<float>(cs2 * this->state.slots[ec].distance * (1.0 - (rcolor + 1) * 0.05f));
          vec3.y = static_cast<float>(sn2 * this->state.slots[ec].distance * (1.0 - (rcolor + 1) * 0.05f) * 2);
          vec3.z = 0.0f;

          cs1 = g_cosTable[this->state.slots[ec].riseAngle];
          sn1 = g_sinTable[this->state.slots[ec].riseAngle];
          dist = vec2.x;

          vec2.x = cs1 * dist;
          vec2.z = sn1 * dist;

          dist = vec3.x;

          vec3.z = sn1 * dist;
          vec3.x = cs1 * dist;

          if (rcolor == 0) {
            this->RenderTeiRect(&rpCnt, order, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 255, 0, 0);
          } else if (rcolor == 1) {
            this->RenderTeiRect(&rpCnt, order, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 255, 126, 0);
          } else if (rcolor == 2) {
            this->RenderTeiRect(&rpCnt, order, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 255, 255, 0);
          } else if (rcolor == 3) {
            this->RenderTeiRect(&rpCnt, order, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 0, 255, 0);
          } else if (rcolor == 4) {
            this->RenderTeiRect(&rpCnt, order, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 0, 0, 255);
          } else if (rcolor == 5) {
            this->RenderTeiRect(&rpCnt, order, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 115, 50, 200);
          } else if (rcolor == 6) {
            this->RenderTeiRect(&rpCnt, order, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec2, vec3, vec4, vec1, wtm, 0, 255, 0, 255);
          }

          order++;
          if (order >= 21) {
            order = 20;
          }
        }
      }
    }
  }
}

// OFFSET: 0x00BDF440
// FUNCTION: fn_19909
void CEffectPrim::RenderRectUp2(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;
  int ec;
  unsigned char r;
  unsigned char g;
  unsigned char b;
  unsigned char p;

  p = 0;

  for (ec = 0; ec < 2; ec++) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      if (this->state.slots[ec].height[4] < static_cast<float>(FADING_COLUMN_TIMED_BLUE)) {
        r = 200;
        g = 250;
        b = 200;
      } else {
        r = 100;
        g = 100;
        b = 250;
      }

      this->state.slots[ec].vecBPre.x = this->state.slots[ec].height[0];
      this->state.slots[ec].vecBPre.z = this->state.slots[ec].height[1];
      this->state.slots[ec].vecBPre.y = -1.0f;

      this->state.slots[ec].vecBNow.x = this->state.slots[ec].height[0];
      this->state.slots[ec].vecBNow.z = -this->state.slots[ec].height[1];
      this->state.slots[ec].vecBNow.y = -1.0f;

      this->state.slots[ec].vecTNow.x = -this->state.slots[ec].height[0];
      this->state.slots[ec].vecTNow.z = -this->state.slots[ec].height[1];
      this->state.slots[ec].vecTNow.y = -1.0f;

      this->state.slots[ec].vecTPre.x = -this->state.slots[ec].height[0];
      this->state.slots[ec].vecTPre.z = this->state.slots[ec].height[1];
      this->state.slots[ec].vecTPre.y = -1.0f;

      vec1 = this->state.slots[ec].vecBPre;
      vec1.y -= this->state.slots[ec].height[2];

      vec2 = this->state.slots[ec].vecBNow;
      vec2.y -= this->state.slots[ec].height[2];

      vec3 = this->state.slots[ec].vecTPre;
      vec3.y -= this->state.slots[ec].height[2];

      vec4 = this->state.slots[ec].vecTNow;
      vec4.y -= this->state.slots[ec].height[2];

      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f,
        1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec2), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f,
        1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f,
        1.0f, 0
      );
      this->RenderTeiRect(
        &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTPre, this->state.slots[ec].vecBPre, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec3), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f,
        1.0f, 0
      );
    }
  }

  for (ec = 2; ec < 4; ec++) {
    float left;
    left = 0;
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      if (this->state.slots[ec].height[4] < 10.0f) {
        r = 150;
        g = 250;
        b = 150;
      } else {
        r = 50;
        g = 50;
        b = 250;
      }

      this->state.slots[ec].vecBPre.x = this->state.slots[ec].height[0];
      this->state.slots[ec].vecBPre.z = this->state.slots[ec].height[1];
      this->state.slots[ec].vecBPre.y = -1.0f;

      this->state.slots[ec].vecBNow.x = this->state.slots[ec].height[0];
      this->state.slots[ec].vecBNow.z = -this->state.slots[ec].height[1];
      this->state.slots[ec].vecBNow.y = -1.0f;

      this->state.slots[ec].vecTNow.x = -this->state.slots[ec].height[0];
      this->state.slots[ec].vecTNow.z = -this->state.slots[ec].height[1];
      this->state.slots[ec].vecTNow.y = -1.0f;

      this->state.slots[ec].vecTPre.x = -this->state.slots[ec].height[0];
      this->state.slots[ec].vecTPre.z = this->state.slots[ec].height[1];
      this->state.slots[ec].vecTPre.y = -1.0f;

      if (this->state.slots[ec].distance < (this->state.slots[ec].height[0] * 2)) {
        this->state.slots[ec].vecBPre.z = this->state.slots[ec].height[1] - this->state.slots[ec].distance;
        this->state.slots[ec].vecBNow.z = this->state.slots[ec].vecBPre.z - this->state.slots[ec].height[3];
        if (this->state.slots[ec].vecBNow.z < -this->state.slots[ec].height[1]) {
          left = -this->state.slots[ec].height[1] - this->state.slots[ec].vecBNow.z;
          this->state.slots[ec].vecBNow.z = -this->state.slots[ec].height[1];

          this->state.slots[ec].vecTNow.x = this->state.slots[ec].vecBNow.x - left;
        }
      } else if (this->state.slots[ec].distance < (this->state.slots[ec].height[0] * 4)) {
        this->state.slots[ec].vecBNow.x = this->state.slots[ec].height[0] - (this->state.slots[ec].distance - (this->state.slots[ec].height[0] * 2));
        this->state.slots[ec].vecTNow.x = this->state.slots[ec].vecBNow.x - this->state.slots[ec].height[3];
        if (this->state.slots[ec].vecTNow.x < -this->state.slots[ec].height[0]) {
          left = -this->state.slots[ec].height[0] - this->state.slots[ec].vecTNow.x;
          this->state.slots[ec].vecTNow.x = -this->state.slots[ec].height[0];

          this->state.slots[ec].vecTPre.z = this->state.slots[ec].vecTNow.z + left;
        }
      } else if (this->state.slots[ec].distance < (this->state.slots[ec].height[0] * 6)) {
        this->state.slots[ec].vecTNow.z = -this->state.slots[ec].height[1] + (this->state.slots[ec].distance - (this->state.slots[ec].height[0] * 4));
        this->state.slots[ec].vecTPre.z = this->state.slots[ec].vecTNow.z + this->state.slots[ec].height[3];
        if (this->state.slots[ec].vecTPre.z > this->state.slots[ec].height[1]) {
          left = this->state.slots[ec].vecTPre.z - this->state.slots[ec].height[1];
          this->state.slots[ec].vecTPre.z = this->state.slots[ec].height[1];

          this->state.slots[ec].vecBPre.x = this->state.slots[ec].vecTPre.x + left;
        }
      } else {
        this->state.slots[ec].vecTPre.x = -this->state.slots[ec].height[0] + (this->state.slots[ec].distance - (this->state.slots[ec].height[0] * 6));
        this->state.slots[ec].vecBPre.x = this->state.slots[ec].vecTPre.x + this->state.slots[ec].height[3];
        if (this->state.slots[ec].vecBPre.x > this->state.slots[ec].height[0]) {
          left = this->state.slots[ec].vecBPre.x - this->state.slots[ec].height[0];
          this->state.slots[ec].vecBPre.x = this->state.slots[ec].height[0];

          this->state.slots[ec].vecBNow.z = this->state.slots[ec].vecBPre.z - left;
        }
      }

      vec1 = this->state.slots[ec].vecBPre;
      vec1.y -= this->state.slots[ec].height[2];

      vec2 = this->state.slots[ec].vecBNow;
      vec2.y -= this->state.slots[ec].height[2];

      vec3 = this->state.slots[ec].vecTPre;
      vec3.y -= this->state.slots[ec].height[2];

      vec4 = this->state.slots[ec].vecTNow;
      vec4.y -= this->state.slots[ec].height[2];

      if (this->state.slots[ec].distance < (this->state.slots[ec].height[0] * 2)) {
        this->RenderTeiRect(
          &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
          0.0f, 1.0f, 0
        );
        if (left > 0)
          this->RenderTeiRect(
            &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec2), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
            0.0f, 1.0f, 0
          );
      } else if (this->state.slots[ec].distance < (this->state.slots[ec].height[0] * 4)) {
        this->RenderTeiRect(
          &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, static_cast<vector3d&>(vec4), static_cast<vector3d&>(vec2), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
          0.0f, 1.0f, 0
        );
        if (left > 0)
          this->RenderTeiRect(
            &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
            0.0f, 1.0f, 0
          );
      } else if (this->state.slots[ec].distance < (this->state.slots[ec].height[0] * 6)) {
        this->RenderTeiRect(
          &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
          0.0f, 1.0f, 0
        );
        if (left > 0)
          this->RenderTeiRect(
            &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTPre, this->state.slots[ec].vecBPre, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec3), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
            0.0f, 1.0f, 0
          );
      } else {
        this->RenderTeiRect(
          &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTPre, this->state.slots[ec].vecBPre, static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec3), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
          0.0f, 1.0f, 0
        );
        if (left > 0)
          this->RenderTeiRect(
            &rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec1), wtm, p, 0, 0, r, g, b, 0.0f, 1.0f,
            0.0f, 1.0f, 0
          );
      }
    }
  }
}

// OFFSET: 0x00BE0010
// FUNCTION: fn_19910
void CEffectPrim::RenderRectUp(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec1{};
  vector3d vec2{};
  vector3d vec3{};
  vector3d vec4{};
  int rpCnt = 0;
  int angle;
  float rx;
  float rz;
  int ec;
  unsigned char r;
  unsigned char g;
  unsigned char b;
  bool p;

  for (ec = 0; ec < 4; ec++) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      angle = this->state.slots[ec].rotStart;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];

      rx = this->state.slots[ec].height[0];
      rz = this->state.slots[ec].height[1];

      this->state.slots[ec].vecBPre.x = (cs1 * rx) - (sn1 * rz);
      this->state.slots[ec].vecBPre.z = (sn1 * rx) + (cs1 * rz);
      this->state.slots[ec].vecBPre.y = -1.0f;

      rx = this->state.slots[ec].height[0];
      rz = -this->state.slots[ec].height[1];

      this->state.slots[ec].vecBNow.x = (cs1 * rx) - (sn1 * rz);
      this->state.slots[ec].vecBNow.z = (sn1 * rx) + (cs1 * rz);
      this->state.slots[ec].vecBNow.y = -1.0f;

      rx = -this->state.slots[ec].height[0];
      rz = -this->state.slots[ec].height[1];

      this->state.slots[ec].vecTNow.x = (cs1 * rx) - (sn1 * rz);
      this->state.slots[ec].vecTNow.z = (sn1 * rx) + (cs1 * rz);
      this->state.slots[ec].vecTNow.y = -1.0f;

      rx = -this->state.slots[ec].height[0];
      rz = this->state.slots[ec].height[1];

      this->state.slots[ec].vecTPre.x = (cs1 * rx) - (sn1 * rz);
      this->state.slots[ec].vecTPre.z = (sn1 * rx) + (cs1 * rz);
      this->state.slots[ec].vecTPre.y = -1.0f;

      vec1 = this->state.slots[ec].vecBPre;
      vec1.y -= this->state.slots[ec].height[2];

      vec2 = this->state.slots[ec].vecBNow;
      vec2.y -= this->state.slots[ec].height[2];

      vec3 = this->state.slots[ec].vecTPre;
      vec3.y -= this->state.slots[ec].height[2];

      vec4 = this->state.slots[ec].vecTNow;
      vec4.y -= this->state.slots[ec].height[2];

      if (this->state.slots[ec].height[3] == static_cast<float>(PULSE_RING_WHITE_ADDITIVE)) {
        r = 255;
        g = 255;
        b = 255;
        p = false;
      } else if (this->state.slots[ec].height[3] == static_cast<float>(PULSE_RING_PALE_GREEN_ALPHA_BLEND)) {
        r = 235;
        g = 255;
        b = 235;
        p = true;
      } else if (this->state.slots[ec].height[3] == static_cast<float>(PULSE_RING_CROSS_BRACED_GRAY_ALPHA_BLEND)) {
        r = 80;
        g = 80;
        b = 80;
        p = true;
      } else if (this->state.slots[ec].height[3] == static_cast<float>(PULSE_RING_OSCILLATING_BLUE_CHANNEL)) {
        r = 255;
        g = 255;
        b = static_cast<unsigned char>(this->state.slots[ec].height[4] + 0.0f + this->state.slots[ec].height[5]);
        p = true;
      }

      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec2, vec1, wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, vec4, vec2, wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, vec3, vec4, wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTPre, this->state.slots[ec].vecBPre, vec1, vec3, wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

      if (this->state.slots[ec].height[3] == static_cast<float>(PULSE_RING_CROSS_BRACED_GRAY_ALPHA_BLEND)) {
        int alpha;
        alpha = this->state.slots[ec].alphaB * 2;
        if (alpha > 255) {
          alpha = 255;
        }
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), this->state.slots[ec].vecBPre, this->state.slots[ec].vecTNow, vec4, vec1, wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), this->state.slots[ec].vecBNow, this->state.slots[ec].vecTPre, vec3, vec2, wtm, p, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }
  }
}

// OFFSET: 0x00BE0680
// FUNCTION: fn_19911
void CEffectPrim::RenderSMA2(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int order;
  int angle;
  int basicAngle;
  float rx;
  float ry;
  float rz;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1) {
      basicAngle = this->state.slots[ec].fullDisplayAngle;
      basicAngle /= 20;

      order = 0;

      for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
        angle = count + this->state.slots[ec].rotStart;
        angle %= 360;

        if (this->state.slots[ec].fullDisplayAngle == 360) {
          if (order == 20) {
            angle = this->state.slots[ec].rotStart;
          }
        }

        cs1 = g_cosTable[angle];
        sn1 = g_sinTable[angle];

        vec2.x = cs1 * this->state.slots[ec].distance;
        vec2.z = sn1 * this->state.slots[ec].distance;
        vec2.y = 0.0f;

        rx = g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];
        ry = g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];

        rz = sn1 * rx;
        rx = cs1 * rx;

        vec4.x = vec2.x + rx;
        vec4.z = vec2.z + rz;
        vec4.y = -ry;

        vec2 += this->state.deltaPos;
        vec4 += this->state.deltaPos;
        if (order > 0) {
          float tx1;
          float tx2;

          tx1 = static_cast<float>(order - 1);
          tx1 /= 21.0f;

          tx2 = static_cast<float>(order);
          tx2 /= 21.0f;

          if (99 == this->state.slots[ec].alphaT) {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 99, 0, 1, 70, 70, 70, 0.0f, 1.0f, tx1, tx2, 0);
          } else {
            this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 0, 0, 1, 90, 90, 255, 0.0f, 1.0f, tx1, tx2, 0);
          }
        }

        order++;
        if (order >= 21) {
          order = 20;
        }

        vec1 = vec2;
        vec3 = vec4;
      }
    }
  }
}

// OFFSET: 0x00BE1150
// FUNCTION: fn_19915
void CEffectPrim::RenderSaintWing(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    for (int i = 0; i < 10; ++i) {
      float rx = this->state.slots[ec].distance;
      int angle = this->state.slots[ec].rotStart - 65;
      if (angle >= 360) {
        angle -= 360;
      }
      if (angle < 0) {
        angle += 360;
      }

      float cs1 = g_cosTable[angle];
      float sn1 = g_sinTable[angle];
      vec1.x = rx * cs1;
      vec1.z = rx * sn1;
      vec1.y = this->state.slots[ec].height[0];

      int angle2 = this->state.slots[ec].rotStart + 65;
      if (angle2 >= 360) {
        angle2 -= 360;
      }
      if (angle2 < 0) {
        angle2 += 360;
      }

      const float cs2 = g_cosTable[angle2];
      const float sn2 = g_sinTable[angle2];
      vec4.x = rx * cs2;
      vec4.z = rx * sn2;
      vec4.y = this->state.slots[ec].height[0];

      float rz;
      if (i < 5) {
        rz = this->state.slots[ec].maxHeight;
      } else {
        rz = this->state.slots[ec].maxHeight + (0.5f * g_sinTable[this->state.slots[ec].riseAngle] + 0.5f);
      }

      angle = this->state.slots[ec].rotStart;
      if (angle >= 360) {
        angle -= 360;
      }
      if (angle < 0) {
        angle += 360;
      }

      sn1 = g_sinTable[angle];
      cs1 = g_cosTable[angle];

      int add;
      if (i < 5) {
        add = (i - i % 5) * 9 + i % 5 * 3 + this->state.slots[ec].fullDisplayAngle;
      } else {
        add = (i - i % 5) * 9 + i % 5 * 3;
      }
      rx = g_cosTable[add] * rz;
      const float ry = g_sinTable[add] * rz;

      this->state.slots[ec].vecBNow.z = sn1 * rx;
      this->state.slots[ec].vecBNow.x = cs1 * rx;

      SetVector(vec2, vec1.x + this->state.slots[ec].vecBNow.x, vec1.y - ry, vec1.z + this->state.slots[ec].vecBNow.z);
      SetVector(vec3, vec4.x + this->state.slots[ec].vecBNow.x, vec4.y - ry, vec4.z + this->state.slots[ec].vecBNow.z);

      if (ec == 1) {
        int alpha = this->state.slots[ec].alphaB;
        if (i % 5 < 4) {
          for (int b = 3; b >= i % 5; --b) {
            alpha = static_cast<int>(alpha * 0.7f);
          }

          this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 105, 105, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, 205, 205, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
      } else if (ec == 0) {
        int alpha = this->state.slots[ec].alphaB;
        if (i % 5 < 4) {
          for (int b = 3; b >= i % 5; --b) {
            alpha = static_cast<int>(alpha * 0.7f);
          }

          this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec4, vec3, vec2, vec1, wtm, 0, 0, 0, 105, 105, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        } else {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec4, vec3, vec2, vec1, wtm, 1, 0, 0, 205, 205, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
      }
    }
  }
}

// OFFSET: 0x00BE1820
// FUNCTION: fn_19916
void CEffectPrim::RenderSlash1(matrix& wtm) {
  float cs1;
  float sn1;
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;
  int alpha;
  int angle;
  float rx;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1 && this->state.slots[ec].alphaB > 0) {
      for (int i = 0; i <= 2; ++i) {
        angle = this->state.slots[ec].rotStart - 1 + i;
        if (angle < 0) {
          angle += 360;
        } else if (angle >= 360) {
          angle -= 360;
        }

        cs1 = g_cosTable[angle];
        sn1 = g_sinTable[angle];

        rx = this->state.slots[ec].height[0];

        vec1.Set(cs1 * rx, -0.0f, sn1 * rx);

        vec2 = vec1;
        if (i == 1) {
          vec2.y -= this->state.slots[ec].maxHeight * 0.2f;
        } else {
          vec2.y -= this->state.slots[ec].maxHeight * 0.1f;
        }

        rx = this->state.slots[ec].height[0] + this->state.slots[ec].distance;

        vec3.Set(cs1 * rx, -0.0f, sn1 * rx);

        vec4 = vec3;
        if (i == 1) {
          vec4.y -= this->state.slots[ec].maxHeight;
        } else {
          vec4.y -= this->state.slots[ec].maxHeight * 0.4f;
        }

        if (i == 1) {
          alpha = this->state.slots[ec].alphaB;
        } else {
          alpha = this->state.slots[ec].alphaB / 3;
        }

        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec3, vec4, vec2, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }
  }
}

// OFFSET: 0x00BE1D70
// FUNCTION: fn_19918
__declspec(safebuffers) void CEffectPrim::RenderSoulLink(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {

    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const float rx = this->state.slots[ec].distance;
    vec1.Set(g_cosTable[45] * rx, 0.0f, g_sinTable[45] * rx);
    vec2.Set(g_cosTable[135] * rx, 0.0f, g_sinTable[135] * rx);
    vec3.Set(g_cosTable[225] * rx, 0.0f, g_sinTable[225] * rx);
    vec4.Set(g_cosTable[315] * rx, 0.0f, g_sinTable[315] * rx);
    const std::int16_t rot0 = this->state.slots[0].alphaT;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, rot0, this->state.slots[1].alphaT);

    const vector3d& pre = this->state.slots[ec].vecBPre;
    const vector3d vecA{pre.x * g_cosTable[rot0], pre.y, pre.x * g_sinTable[rot0]};
    vec1 = {vec1.x + vecA.x, vec1.y + vecA.y, vec1.z + vecA.z};
    vec2 = {vec2.x + vecA.x, vec2.y + vecA.y, vec2.z + vecA.z};
    vec3 = {vec3.x + vecA.x, vec3.y + vecA.y, vec3.z + vecA.z};
    vec4 = {vec4.x + vecA.x, vec4.y + vecA.y, vec4.z + vecA.z};
    const int alpha = static_cast<int>(this->state.slots[ec].height[13]);

    if (vec1.y <= 0.0f) {
      if (this->state.slots[ec].process < 180) {
        if (static_cast<float>(g_session.m_aid) == this->state.slots[ec].height[10]) {
          CRagEffect* effect = g_modeMgr.GetGameMode()->scene->player->LaunchEffect(EF_SOULLIGHT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);

          if (effect) {
            vector3d position = vecA;
            effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
          }
        } else if (auto* actor = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(static_cast<std::uint32_t>(this->state.slots[ec].height[10]))) {
          CRagEffect* effect = actor->LaunchEffect(EF_SOULLIGHT, vector3d{0.0f, 0.0f, 0.0f}, 0.0f);

          if (effect) {
            vector3d position = vecA;
            effect->SendMsg(nullptr, AM_SETPOS, reinterpret_cast<int>(&position), 0, 0);
          }
        }
      }

      this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 125, 125, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BE2190
// FUNCTION: fn_19919
__declspec(safebuffers) void CEffectPrim::RenderSoulParticle(matrix& wtm) {
  float    cs1, sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  vector3d vec5 = {0.0f, 0.0f, 0.0f};
  vector3d vec6 = {0.0f, 0.0f, 0.0f};
  vector3d vec7 = {0.0f, 0.0f, 0.0f};
  vector3d vec8 = {0.0f, 0.0f, 0.0f};
  int      rpCnt = 0;
  int count;
  int Angle;
  float Rx;
  int ec;

  Angle = 45;

  for (ec=0 ; ec<4 ; ec++)
  {
    if (this->state.slots[ec].life == 1)
    {
      Rx=this->state.slots[ec].distance;

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      vec1.x=cs1*Rx;
      vec1.z=sn1*Rx;
      vec1.y=0;

      cs1 = g_cosTable[Angle+90];
      sn1 = g_sinTable[Angle+90];
      vec2.x=cs1*Rx;
      vec2.z=sn1*Rx;
      vec2.y=0;

      cs1 = g_cosTable[Angle+180];
      sn1 = g_sinTable[Angle+180];
      vec3.x=cs1*Rx;
      vec3.z=sn1*Rx;
      vec3.y=0;

      cs1 = g_cosTable[Angle+270];
      sn1 = g_sinTable[Angle+270];
      vec4.x=cs1*Rx;
      vec4.z=sn1*Rx;
      vec4.y=0;

      this->Tei_TowardScreen(vec1,vec2,vec3,vec4,this->state.slots[0].alphaT,this->state.slots[1].alphaT);

      vec5=vec1;
      vec6=vec2;
      vec7=vec3;
      vec8=vec4;

      vec1=vec5+this->state.slots[ec].vecBPre;
      vec2=vec6+this->state.slots[ec].vecBPre;
      vec3=vec7+this->state.slots[ec].vecBPre;
      vec4=vec8+this->state.slots[ec].vecBPre;

      count=this->state.slots[ec].height[12];

      if (count<0)
        count=0;
      if (vec1.y<=0)
      {
        if (this->state.slots[ec].height[15]==0)
          this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        else if (this->state.slots[ec].height[15]==1)
          this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 200, 200, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        else if (this->state.slots[ec].height[15]==2)
          this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 160, 160, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        else if (this->state.slots[ec].height[15]==3)
          this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 120, 120, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        else if (this->state.slots[ec].height[15]==4)
          this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 40, 40, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }

      {
        vec1=vec5+this->state.slots[ec].vecBNow;
        vec2=vec6+this->state.slots[ec].vecBNow;
        vec3=vec7+this->state.slots[ec].vecBNow;
        vec4=vec8+this->state.slots[ec].vecBNow;

        count=this->state.slots[ec].height[13];

        if (count<0)
          count=0;
        if (vec1.y<=0)
        {
          if (this->state.slots[ec].height[15]==0)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==1)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 200, 200, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==2)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 160, 160, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==3)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 120, 120, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==4)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 10, 10, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }

        vec1=vec5+this->state.slots[ec].vecTPre;
        vec2=vec6+this->state.slots[ec].vecTPre;
        vec3=vec7+this->state.slots[ec].vecTPre;
        vec4=vec8+this->state.slots[ec].vecTPre;

        count=this->state.slots[ec].height[14];

        if (count<0)
          count=0;
        if (vec1.y<=0)
        {
          if ( this->state.slots[ec].height[15] == 0 )
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==1)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 200, 200, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==2)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 160, 160, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==3)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 120, 120, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          else if (this->state.slots[ec].height[15]==4)
            this->RenderTeiRect(&rpCnt, count, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 70, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

        }
      }
    }
  }
}

// OFFSET: 0x00BE2B10
// FUNCTION: fn_19920
void CEffectPrim::RenderSphereWind(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec3;
  ZeroVector3d vec2;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {

    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const int step = this->state.slots[ec].fullDisplayAngle / 20;
    int order = 0;

    for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += step) {
      int angle = this->state.slots[ec].rotStart + count;

      if (angle >= 360) {
        angle -= 360;
      } else if (angle < 0) {
        angle += 360;
      }

      if (this->state.slots[ec].fullDisplayAngle == 360 && order == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cs1 = g_cosTable[angle];
      const float sn1 = g_sinTable[angle];
      vector3d vecM;
      vecM.x = cs1 * (g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].distance);
      vecM.z = sn1 * this->state.slots[ec].distance;
      vecM.y = cs1 * (g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].distance);
      const vector3d vecA{-(this->state.slots[ec].maxHeight * g_sinTable[this->state.slots[ec].riseAngle]), this->state.slots[ec].maxHeight * g_cosTable[this->state.slots[ec].riseAngle], 0.0f};
      vec2.x = vecM.x + vecA.x;
      vec2.z = vecM.z + vecA.z;
      vec2.y = vecM.y + vecA.y + this->state.slots[ec].height[0];
      vec4.x = vecM.x - vecA.x;
      vec4.z = vecM.z - vecA.z;
      vec4.y = vecM.y - vecA.y + this->state.slots[ec].height[0];

      if (order > 0) {
        this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 0);
      }

      ++order;

      if (order >= 21) {
        order = 20;
      }

      vec1 = vec2;
      vec3 = vec4;
    }
  }
}

// OFFSET: 0x00BC60E0
// FUNCTION: fn_19850
void CEffectPrim::Render2DCircle() {
  float uInc = 0.0f;
  int rpCnt = 0;
  const float innerSize = this->state.radius - this->state.size;
  const float temp = 360.0f - this->state.arcAngle;

  for (float i = 0.0f; i <= temp; i += this->state.arcAngle) {
    const float cs1 = g_cosTable[static_cast<int>(i)];
    const float sn1 = g_sinTable[static_cast<int>(i)];
    const float cs2 = g_cosTable[static_cast<int>(i + this->state.arcAngle)];
    const float sn2 = g_sinTable[static_cast<int>(i + this->state.arcAngle)];

    this->state.triangles[rpCnt].vertices[0].x = this->placement.position.x + innerSize * cs1;
    this->state.triangles[rpCnt].vertices[0].y = this->placement.position.y - innerSize * sn1;
    this->state.triangles[rpCnt].vertices[0].z = 0.000001f;
    this->state.triangles[rpCnt].vertices[0].rhw = 0.999999f;
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = uInc;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;
    this->state.triangles[rpCnt].vertices[1].x = this->placement.position.x + this->state.radius * cs2;
    this->state.triangles[rpCnt].vertices[1].y = this->placement.position.y - this->state.radius * sn2;
    this->state.triangles[rpCnt].vertices[1].z = 0.000001f;
    this->state.triangles[rpCnt].vertices[1].rhw = 0.999999f;
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = uInc + 0.25f;
    this->state.triangles[rpCnt].vertices[1].v = 0.0f;
    this->state.triangles[rpCnt].vertices[2].x = this->placement.position.x + this->state.radius * cs1;
    this->state.triangles[rpCnt].vertices[2].y = this->placement.position.y - this->state.radius * sn1;
    this->state.triangles[rpCnt].vertices[2].z = 0.000001f;
    this->state.triangles[rpCnt].vertices[2].rhw = 0.999999f;
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[2].u = uInc;
    this->state.triangles[rpCnt].vertices[2].v = 0.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[0];
    g_renderer->SubmitTriangle(this->state.triangles[rpCnt], 1);
    ++rpCnt;

    this->state.triangles[rpCnt].vertices[0].x = this->placement.position.x + innerSize * cs1;
    this->state.triangles[rpCnt].vertices[0].y = this->placement.position.y - innerSize * sn1;
    this->state.triangles[rpCnt].vertices[0].z = 0.000001f;
    this->state.triangles[rpCnt].vertices[0].rhw = 0.999999f;
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = uInc;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;
    this->state.triangles[rpCnt].vertices[1].x = this->placement.position.x + innerSize * cs2;
    this->state.triangles[rpCnt].vertices[1].y = this->placement.position.y - innerSize * sn2;
    this->state.triangles[rpCnt].vertices[1].z = 0.000001f;
    this->state.triangles[rpCnt].vertices[1].rhw = 0.999999f;
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = uInc + 0.25f;
    this->state.triangles[rpCnt].vertices[1].v = 1.0f;
    this->state.triangles[rpCnt].vertices[2].x = this->placement.position.x + this->state.radius * cs2;
    this->state.triangles[rpCnt].vertices[2].y = this->placement.position.y - this->state.radius * sn2;
    this->state.triangles[rpCnt].vertices[2].z = 0.000001f;
    this->state.triangles[rpCnt].vertices[2].rhw = 0.999999f;
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[2].u = uInc + 0.25f;
    this->state.triangles[rpCnt].vertices[2].v = 0.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[0];
    g_renderer->SubmitTriangle(this->state.triangles[rpCnt], 1);
    ++rpCnt;

    uInc += 0.25f;
    if (uInc >= 1.0f) {
      uInc = 0.0f;
    }
  }
}

// OFFSET: 0x00BC65D0
// FUNCTION: fn_19851
void CEffectPrim::Render2DDiamond() {
  const float sn = ClientSine(static_cast<int>(this->state.roll));
  const float cs = ClientCosine(static_cast<int>(this->state.roll));
  const float halfHeight = this->state.heightSize * 0.5f;
  const float halfWidth = this->state.widthSize * 0.5f;
  const float notch = halfHeight / 1.2f;

  this->state.triangles[0].vertices[0].x = -halfWidth;
  this->state.triangles[0].vertices[0].y = notch - halfHeight;
  this->state.triangles[0].vertices[0].z = 0.000001f;
  this->state.triangles[0].vertices[0].rhw = 0.999999f;
  this->state.triangles[0].vertices[0].diffuse = this->state.argb;
  this->state.triangles[0].vertices[0].u = 0.0f;
  this->state.triangles[0].vertices[0].v = 0.5f;
  this->state.triangles[0].vertices[1].x = 0.0f;
  this->state.triangles[0].vertices[1].z = 0.000001f;
  this->state.triangles[0].vertices[1].y = halfHeight;
  this->state.triangles[0].vertices[1].rhw = 0.999999f;
  this->state.triangles[0].vertices[1].diffuse = 0xFFFFFFFFu;
  this->state.triangles[0].vertices[1].u = 0.5f;
  this->state.triangles[0].vertices[1].v = 1.0f;
  this->state.triangles[0].vertices[2].x = 0.0f;
  this->state.triangles[0].vertices[2].y = -halfHeight;
  this->state.triangles[0].vertices[2].z = 0.000001f;
  this->state.triangles[0].vertices[2].rhw = 0.999999f;
  this->state.triangles[0].vertices[2].diffuse = this->state.argb;
  this->state.triangles[0].vertices[2].u = 0.5f;
  this->state.triangles[0].vertices[2].v = 0.0f;
  this->state.triangles[0].texture = this->state.textures[this->render.curMotion];
  for (int i = 0; i < 3; ++i) {
    const float x = this->state.triangles[0].vertices[i].x;
    const float y = this->state.triangles[0].vertices[i].y;
    this->state.triangles[0].vertices[i].x = x * cs - y * sn + this->placement.position.x;
    this->state.triangles[0].vertices[i].y = y * cs + x * sn + this->placement.position.y;
  }
  g_renderer->SubmitTriangle(this->state.triangles[0], 1);

  this->state.triangles[1].vertices[0].x = halfWidth;
  this->state.triangles[1].vertices[0].y = halfHeight - notch;
  this->state.triangles[1].vertices[0].z = 0.000001f;
  this->state.triangles[1].vertices[0].rhw = 0.999999f;
  this->state.triangles[1].vertices[0].diffuse = this->state.argb;
  this->state.triangles[1].vertices[0].u = 1.0f;
  this->state.triangles[1].vertices[0].v = 0.5f;
  this->state.triangles[1].vertices[1].x = 0.0f;
  this->state.triangles[1].vertices[1].y = halfHeight;
  this->state.triangles[1].vertices[1].z = 0.000001f;
  this->state.triangles[1].vertices[1].rhw = 0.999999f;
  this->state.triangles[1].vertices[1].diffuse = 0xFFFFFFFFu;
  this->state.triangles[1].vertices[1].u = 0.5f;
  this->state.triangles[1].vertices[1].v = 1.0f;
  this->state.triangles[1].vertices[2].x = 0.0f;
  this->state.triangles[1].vertices[2].y = -halfHeight;
  this->state.triangles[1].vertices[2].z = 0.000001f;
  this->state.triangles[1].vertices[2].rhw = 0.999999f;
  this->state.triangles[1].vertices[2].diffuse = this->state.argb;
  this->state.triangles[1].vertices[2].u = 0.5f;
  this->state.triangles[1].vertices[2].v = 0.0f;
  this->state.triangles[1].texture = this->state.textures[this->render.curMotion];
  for (int i = 0; i < 3; ++i) {
    const float x = this->state.triangles[1].vertices[i].x;
    const float y = this->state.triangles[1].vertices[i].y;
    this->state.triangles[1].vertices[i].x = x * cs - y * sn + this->placement.position.x;
    this->state.triangles[1].vertices[i].y = y * cs + x * sn + this->placement.position.y;
  }
  g_renderer->SubmitTriangle(this->state.triangles[1], 1);
}

// OFFSET: 0x00BCC960
// FUNCTION: fn_19863
__declspec(safebuffers) void CEffectPrim::RenderRecordQuads(matrix& wtm) {
  int rpCnt = 0;

  for (int index = 0; index < this->state.numSegment; ++index) {
    const EffectPrimitiveRecord& record = this->state.records[index];
    RenderVertex projected{0, 0, 0, 0, 0, 0xFF000000u, 0, 0};

    g_renderer->Project(&record.corners[0].x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[0] = projected;
    this->state.triangles[rpCnt].vertices[0].diffuse = record.color;
    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    this->state.triangles[rpCnt].vertices[0].u = 0.0f;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;
    g_renderer->Project(&record.corners[1].x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[1] = projected;
    this->state.triangles[rpCnt].vertices[1].diffuse = record.color;
    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    this->state.triangles[rpCnt].vertices[1].u = 1.0f;
    this->state.triangles[rpCnt].vertices[1].v = 1.0f;
    g_renderer->Project(&record.corners[2].x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[2] = projected;
    this->state.triangles[rpCnt].vertices[2].diffuse = record.color;
    this->state.triangles[rpCnt].vertices[2].u = 0.0f;
    this->state.triangles[rpCnt].vertices[2].v = 0.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[0];
    if (this->state.triangles[rpCnt].Visible()) {
      g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
    }

    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    g_renderer->Project(&record.corners[3].x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[0] = projected;
    this->state.triangles[rpCnt].vertices[0].diffuse = record.color;
    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    this->state.triangles[rpCnt].vertices[0].u = 1.0f;
    this->state.triangles[rpCnt].vertices[0].v = 0.0f;
    g_renderer->Project(&record.corners[2].x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[1] = projected;
    this->state.triangles[rpCnt].vertices[1].diffuse = record.color;
    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    this->state.triangles[rpCnt].vertices[1].u = 0.0f;
    this->state.triangles[rpCnt].vertices[1].v = 0.0f;
    g_renderer->Project(&record.corners[1].x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[2] = projected;
    this->state.triangles[rpCnt].vertices[2].diffuse = record.color;
    this->state.triangles[rpCnt].vertices[2].u = 1.0f;
    this->state.triangles[rpCnt].vertices[2].v = 1.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[0];
    if (this->state.triangles[rpCnt].Visible()) {
      g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
    }
  }
}

// OFFSET: 0x00BC97E0
// FUNCTION: fn_19858
__declspec(safebuffers) void CEffectPrim::RenderRecordRings(matrix& wtm) {
  float innerSize;
  float temp;
  float i;
  float uInc = 0.0f;
  int rpCnt = 0;
  float cs1;
  float sn1;
  float cs2;
  float sn2;
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;

  temp = g_fullCircleAngle - this->state.arcAngle;

  for (int j = 0; j < this->state.numSegment; ++j) {
    i = 0.0f;
    innerSize = this->state.records[j].radius - this->state.size;

    for (; i <= temp; i += this->state.arcAngle) {
      cs1 = g_cosTable[static_cast<int>(i)];
      sn1 = g_sinTable[static_cast<int>(i)];
      cs2 = g_cosTable[static_cast<int>(i + this->state.arcAngle)];
      sn2 = g_sinTable[static_cast<int>(i + this->state.arcAngle)];

      MatrixMult(vec1, vector3d{innerSize * cs1, innerSize * sn1, 0.0f}, this->state.transform.values);
      MatrixMult(vec2, vector3d{innerSize * cs2, innerSize * sn2, 0.0f}, this->state.transform.values);
      MatrixMult(vec3, vector3d{this->state.records[j].radius * cs1, this->state.records[j].radius * sn1, 0.0f}, this->state.transform.values);
      MatrixMult(vec4, vector3d{this->state.records[j].radius * cs2, this->state.records[j].radius * sn2, 0.0f}, this->state.transform.values);
      vec1 += this->state.records[j].position;
      vec2 += this->state.records[j].position;
      vec3 += this->state.records[j].position;
      vec4 += this->state.records[j].position;

      RenderVertex projected{0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
      g_renderer->Project(&vec1.x, wtm.values, projected);
      this->state.triangles[rpCnt].vertices[0] = projected;
      this->state.triangles[rpCnt].vertices[0].diffuse = this->state.records[j].color;
      this->state.triangles[rpCnt].vertices[0].u = uInc;
      this->state.triangles[rpCnt].vertices[0].v = 1.0f;

      projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
      g_renderer->Project(&vec2.x, wtm.values, projected);
      this->state.triangles[rpCnt].vertices[1] = projected;
      this->state.triangles[rpCnt].vertices[1].diffuse = this->state.records[j].color;
      this->state.triangles[rpCnt].vertices[1].u = uInc + 0.25f;
      this->state.triangles[rpCnt].vertices[1].v = 1.0f;

      projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
      g_renderer->Project(&vec3.x, wtm.values, projected);
      this->state.triangles[rpCnt].vertices[2] = projected;
      this->state.triangles[rpCnt].vertices[2].diffuse = this->state.records[j].color;
      this->state.triangles[rpCnt].vertices[2].u = uInc;
      this->state.triangles[rpCnt].vertices[2].v = 0.0f;
      this->state.triangles[rpCnt].texture = this->state.textures[0];

      if (this->state.triangles[rpCnt].Visible()) {
        g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], this->state.renderFlag);
      }

      projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
      g_renderer->Project(&vec4.x, wtm.values, projected);
      this->state.triangles[rpCnt].vertices[0] = projected;
      this->state.triangles[rpCnt].vertices[0].diffuse = this->state.records[j].color;
      this->state.triangles[rpCnt].vertices[0].u = uInc + 0.25f;
      this->state.triangles[rpCnt].vertices[0].v = 0.0f;

      projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
      g_renderer->Project(&vec3.x, wtm.values, projected);
      this->state.triangles[rpCnt].vertices[1] = projected;
      this->state.triangles[rpCnt].vertices[1].diffuse = this->state.records[j].color;
      this->state.triangles[rpCnt].vertices[1].u = uInc;
      this->state.triangles[rpCnt].vertices[1].v = 0.0f;

      projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
      g_renderer->Project(&vec2.x, wtm.values, projected);
      this->state.triangles[rpCnt].vertices[2] = projected;
      this->state.triangles[rpCnt].vertices[2].diffuse = this->state.records[j].color;
      this->state.triangles[rpCnt].vertices[2].u = uInc + 0.25f;
      this->state.triangles[rpCnt].vertices[2].v = 1.0f;
      this->state.triangles[rpCnt].texture = this->state.textures[0];

      if (this->state.triangles[rpCnt].Visible()) {
        g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], this->state.renderFlag);
      }

      uInc += 0.25f;
      if (uInc >= 1.0f) {
        uInc = 0.0f;
      }
    }
  }
}

// OFFSET: 0x00BC6E60
// FUNCTION: fn_19853
void CEffectPrim::RenderSizedSquare(matrix& wtm)
{
  float    cs1, sn1;
  int      rpCnt = 0;
  int Angle;
  float Rx;
  int ec;

  for (ec=0 ; ec<4 ; ec++)
  {
    if (this->state.slots[ec].life == 1)
    {
        if (this->state.size == SIZED_SQUARE_DOUBLE_WHITE || this->state.size >= SIZED_SQUARE_WHITE_ALPHA_BLEND)
          Angle = this->state.slots[ec].rotStart;
        else if (this->state.size == SIZED_SQUARE_CONDITIONAL_ROTATION && this->state.slots[ec].height[4] == LAND_PROTECTOR_FAST_SPIN)
          Angle = this->state.slots[ec].rotStart;
        else if (this->state.size == SIZED_SQUARE_ROTATING_WHITE)
          Angle = this->state.slots[ec].rotStart;
        else if (this->state.size != SIZED_SQUARE_ROTATING_WHITE_ALPHA_BLEND)
          Angle=ec*23;
        else
          Angle = this->state.slots[ec].rotStart;

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];

        Rx=this->state.slots[ec].distance*0.1f*(g_sinTable[this->state.slots[ec].riseAngle]+1);

        this->state.slots[ec].vecBPre.x=cs1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecBPre.z=sn1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecBPre.y=this->state.slots[ec].height[0];

        Angle+=90;
        if (Angle>=360)
          Angle-=360;

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];
        this->state.slots[ec].vecBNow.x=cs1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecBNow.z=sn1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecBNow.y=this->state.slots[ec].height[0];

        Angle+=90;
        if (Angle>=360)
          Angle-=360;

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];
        this->state.slots[ec].vecTNow.x=cs1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecTNow.z=sn1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecTNow.y=this->state.slots[ec].height[0];

        Angle+=90;
        if (Angle>=360)
          Angle-=360;

        cs1 = g_cosTable[Angle];
        sn1 = g_sinTable[Angle];
        this->state.slots[ec].vecTPre.x=cs1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecTPre.z=sn1*( this->state.slots[ec].distance*0.8 + Rx );
        this->state.slots[ec].vecTPre.y=this->state.slots[ec].height[0];

        if (this->state.size == SIZED_SQUARE_DOUBLE_RED)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 255, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 255, 0, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_CYAN)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 255, 255, 0, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_ROTATING_BLUE)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 55, 55, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_ROTATING_SOFT_GREEN)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 105, 225, 105, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_DOUBLE_WHITE)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_WHITE_ALPHA_BLEND)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_FOREGROUND_BLUE)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 1);
        }
        else if (this->state.size == SIZED_SQUARE_FOREGROUND_RED)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 155, 5, 5, 0.0f, 1.0f, 0.0f, 1.0f, 1);
        }
        else if (this->state.size == SIZED_SQUARE_GREEN)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 35, 255, 35, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_PALE_BLUE)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 105, 105, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size == SIZED_SQUARE_BLUE)
        {
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 35, 35, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        }
        else if (this->state.size != SIZED_SQUARE_ROTATING_WHITE_ALPHA_BLEND)
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        else
          this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BCAAC0
// FUNCTION: fn_19860
__declspec(safebuffers) void CEffectPrim::RenderArcBand(matrix& wtm) {
  float i;
  float temp;
  float cs1;
  float sn1;
  float cs2;
  float sn2;
  vector3d vec1;
  vector3d vec2;
  vector3d vec3;
  vector3d vec4;
  int rpCnt = 0;
  float uInc = 0.0f;

  temp = 360.0f - this->state.arcAngle;

  for (i = 0.0f; i <= temp; i += this->state.arcAngle) {
    cs1 = g_cosTable[static_cast<int>(i)];
    sn1 = g_sinTable[static_cast<int>(i)];
    cs2 = g_cosTable[static_cast<int>(i + this->state.arcAngle)];
    sn2 = g_sinTable[static_cast<int>(i + this->state.arcAngle)];

    MatrixMult(vec1, vector3d{this->state.innerSize * cs1, 0.0f, this->state.innerSize * sn1}, this->state.transform.values);
    MatrixMult(vec2, vector3d{this->state.innerSize * cs2, 0.0f, this->state.innerSize * sn2}, this->state.transform.values);
    MatrixMult(vec3, vector3d{this->state.outerSize * cs1, -this->state.heightSize, this->state.outerSize * sn1}, this->state.transform.values);
    MatrixMult(vec4, vector3d{this->state.outerSize * cs2, -this->state.heightSize, this->state.outerSize * sn2}, this->state.transform.values);
    vec1 += this->placement.position;
    vec2 += this->placement.position;
    vec3 += this->placement.position;
    vec4 += this->placement.position;

    RenderVertex projected{0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    g_renderer->Project(&vec1.x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[0] = projected;
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = uInc;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;

    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    g_renderer->Project(&vec2.x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[2] = projected;
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[2].u = uInc + 0.25f;
    this->state.triangles[rpCnt].vertices[2].v = 1.0f;

    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    g_renderer->Project(&vec3.x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[1] = projected;
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = uInc;
    this->state.triangles[rpCnt].vertices[1].v = 0.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[this->render.curMotion];

    if (this->state.triangles[rpCnt].Visible()) {
      g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
    }

    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    g_renderer->Project(&vec4.x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[2] = projected;
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[2].u = uInc + 0.25f;
    this->state.triangles[rpCnt].vertices[2].v = 0.0f;

    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    g_renderer->Project(&vec3.x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[1] = projected;
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = uInc;
    this->state.triangles[rpCnt].vertices[1].v = 0.0f;

    projected = {0, 0, 0, 0, 0, 0xFF000000u, 0, 0};
    g_renderer->Project(&vec2.x, wtm.values, projected);
    this->state.triangles[rpCnt].vertices[0] = projected;
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = uInc + 0.25f;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[this->render.curMotion];

    if (this->state.triangles[rpCnt].Visible()) {
      g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
    }

    uInc += 0.25f;
    if (uInc >= 1.0f) {
      uInc = 0.0f;
    }
  }
}

// OFFSET: 0x00BCB9F0
// FUNCTION: fn_19862
void CEffectPrim::RenderPyramid(matrix& wtm) {
  ZeroVector3d vec[4][3];
  ZeroVector3d rotVec[4][3];
  int rpCnt = 0;
  float uVal = 0.0f;

  vec[0][0].x = -this->state.size;
  vec[0][0].y = -this->state.size;
  vec[0][0].z = 0;
  vec[0][1].x = 0;
  vec[0][1].y = 0;
  vec[0][1].z = this->state.heightSize;
  vec[0][2].x = this->state.size;
  vec[0][2].y = -this->state.size;
  vec[0][2].z = 0;

  vec[1][0].x = -this->state.size;
  vec[1][0].y = -this->state.size;
  vec[1][0].z = 0;
  vec[1][1].x = 0;
  vec[1][1].y = 0;
  vec[1][1].z = this->state.heightSize;
  vec[1][2].x = -this->state.size;
  vec[1][2].y = this->state.size;
  vec[1][2].z = 0;

  vec[2][0].x = -this->state.size;
  vec[2][0].y = this->state.size;
  vec[2][0].z = 0;
  vec[2][1].x = 0;
  vec[2][1].y = 0;
  vec[2][1].z = this->state.heightSize;
  vec[2][2].x = this->state.size;
  vec[2][2].y = this->state.size;
  vec[2][2].z = 0;

  vec[3][0].x = this->state.size;
  vec[3][0].y = this->state.size;
  vec[3][0].z = 0;
  vec[3][1].x = 0;
  vec[3][1].y = 0;
  vec[3][1].z = this->state.heightSize;
  vec[3][2].x = this->state.size;
  vec[3][2].y = -this->state.size;
  vec[3][2].z = 0;

  if (this->state.slots[0].flag1[0] == 3) {
    this->state.argb = static_cast<std::uint32_t>(((((std::rand() % 11) << 8) + std::rand() % 11) << 8) - 0xD7D701);
  }

  for (int i = 0; i < 4; ++i) {
    MatrixMult(rotVec[i][0], vec[i][0], this->state.rotTransform.values);
    MatrixMult(rotVec[i][1], vec[i][1], this->state.rotTransform.values);
    MatrixMult(rotVec[i][2], vec[i][2], this->state.rotTransform.values);

    this->state.triangles[rpCnt].vertices[0] = ProjectedVertex(wtm, this->placement.position + rotVec[i][0]);
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = uVal;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;

    this->state.triangles[rpCnt].vertices[1] = ProjectedVertex(wtm, this->placement.position + rotVec[i][1]);
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = uVal;
    this->state.triangles[rpCnt].vertices[1].v = 0.0f;

    this->state.triangles[rpCnt].vertices[2] = ProjectedVertex(wtm, this->placement.position + rotVec[i][2]);
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    uVal += 0.2f;
    this->state.triangles[rpCnt].vertices[2].u = uVal;
    this->state.triangles[rpCnt].vertices[2].v = 1.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[0];

    if (this->state.triangles[rpCnt].Visible()) {
      const auto& mode = this->state.slots[0].flag1[0];
      if (mode == 3) {
        this->state.triangles[rpCnt].sourceBlend = 5;
        this->state.triangles[rpCnt].destinationBlend = 2;
        g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 5);
      } else {
        g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
      }
    }
  }
}

// OFFSET: 0x00BCC2F0
// FUNCTION: fn_48570
void CEffectPrim::RenderPyramid2(matrix& wtm) {
  ZeroVector3d vec[4][3];
  ZeroVector3d rotVec[4][3];
  int rpCnt = 0;
  float uVal = 0.0f;

  vec[0][0] = vector3d{-this->state.size, -this->state.size, 0.0f};
  vec[0][1] = vector3d{0.0f, 0.0f, this->state.heightSize};
  vec[0][2] = vector3d{this->state.size, -this->state.size, 0.0f};

  vec[1][0] = vector3d{-this->state.size, -this->state.size, 0.0f};
  vec[1][1] = vector3d{0.0f, 0.0f, this->state.heightSize};
  vec[1][2] = vector3d{-this->state.size, this->state.size, 0.0f};

  vec[2][0] = vector3d{-this->state.size, this->state.size, 0.0f};
  vec[2][1] = vector3d{0.0f, 0.0f, this->state.heightSize};
  vec[2][2] = vector3d{this->state.size, this->state.size, 0.0f};

  vec[3][0] = vector3d{this->state.size, this->state.size, 0.0f};
  vec[3][1] = vector3d{0.0f, 0.0f, this->state.heightSize};
  vec[3][2] = vector3d{this->state.size, -this->state.size, 0.0f};

  for (int i = 0; i < 4; ++i) {
    const float x0 = vec[i][0].x;
    const float y0 = vec[i][0].y;
    SetVector(
      rotVec[i][0],
      x0 * this->state.rotTransform.values[0] + y0 * this->state.rotTransform.values[3] +
        vec[i][0].z * this->state.rotTransform.values[6] + this->state.rotTransform.values[9],
      x0 * this->state.rotTransform.values[1] + y0 * this->state.rotTransform.values[4] +
        vec[i][0].z * this->state.rotTransform.values[7] + this->state.rotTransform.values[10],
      x0 * this->state.rotTransform.values[2] + y0 * this->state.rotTransform.values[5] +
        vec[i][0].z * this->state.rotTransform.values[8] + this->state.rotTransform.values[11]
    );
    const float x1 = vec[i][1].x;
    const float y1 = vec[i][1].y;
    SetVector(
      rotVec[i][1],
      x1 * this->state.rotTransform.values[0] + y1 * this->state.rotTransform.values[3] +
        vec[i][1].z * this->state.rotTransform.values[6] + this->state.rotTransform.values[9],
      x1 * this->state.rotTransform.values[1] + y1 * this->state.rotTransform.values[4] +
        vec[i][1].z * this->state.rotTransform.values[7] + this->state.rotTransform.values[10],
      x1 * this->state.rotTransform.values[2] + y1 * this->state.rotTransform.values[5] +
        vec[i][1].z * this->state.rotTransform.values[8] + this->state.rotTransform.values[11]
    );
    const float x2 = vec[i][2].x;
    const float y2 = vec[i][2].y;
    SetVector(
      rotVec[i][2],
      x2 * this->state.rotTransform.values[0] + y2 * this->state.rotTransform.values[3] +
        vec[i][2].z * this->state.rotTransform.values[6] + this->state.rotTransform.values[9],
      x2 * this->state.rotTransform.values[1] + y2 * this->state.rotTransform.values[4] +
        vec[i][2].z * this->state.rotTransform.values[7] + this->state.rotTransform.values[10],
      x2 * this->state.rotTransform.values[2] + y2 * this->state.rotTransform.values[5] +
        vec[i][2].z * this->state.rotTransform.values[8] + this->state.rotTransform.values[11]
    );

    this->state.triangles[rpCnt].vertices[0] = ProjectedVertex(wtm, this->placement.position + rotVec[i][0]);
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = uVal;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;

    this->state.triangles[rpCnt].vertices[1] = ProjectedVertex(wtm, this->placement.position + rotVec[i][1]);
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = uVal;
    this->state.triangles[rpCnt].vertices[1].v = 0.0f;

    this->state.triangles[rpCnt].vertices[2] = ProjectedVertex(wtm, this->placement.position + rotVec[i][2]);
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    uVal += 0.2f;
    this->state.triangles[rpCnt].vertices[2].u = uVal;
    this->state.triangles[rpCnt].vertices[2].v = 1.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[0];

    if (this->state.triangles[rpCnt].Visible()) {
      g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
    }
  }
}

// OFFSET: 0x00BCA060
// FUNCTION: fn_19859
void CEffectPrim::RenderCrossPlanes(matrix& wtm) {
  ZeroVector3d vec[2][4];
  ZeroVector3d rotVec[4];
  int rpCnt = 0;

  vec[0][0].Set(-this->state.heightSize, 0.0f, this->state.widthSize);
  vec[0][1].Set(-this->state.heightSize, 0.0f, -this->state.widthSize);
  vec[0][2].Set(this->state.heightSize, 0.0f, this->state.widthSize);
  vec[0][3].Set(this->state.heightSize, 0.0f, -this->state.widthSize);
  vec[1][0].Set(0.0f, -this->state.heightSize, this->state.widthSize);
  vec[1][1].Set(0.0f, -this->state.heightSize, -this->state.widthSize);
  vec[1][2].Set(0.0f, this->state.heightSize, this->state.widthSize);
  vec[1][3].Set(0.0f, this->state.heightSize, -this->state.widthSize);

  for (int i = 0; i < 2; ++i) {
    MatrixMult(rotVec[0], vec[i][0], this->state.transform.values);
    MatrixMult(rotVec[1], vec[i][1], this->state.transform.values);
    MatrixMult(rotVec[2], vec[i][2], this->state.transform.values);
    MatrixMult(rotVec[3], vec[i][3], this->state.transform.values);

    this->state.triangles[rpCnt].vertices[0] = ProjectedVertex(wtm, this->placement.position + rotVec[0]);
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = 0.0f;
    this->state.triangles[rpCnt].vertices[0].v = 1.0f;

    this->state.triangles[rpCnt].vertices[1] = ProjectedVertex(wtm, this->placement.position + rotVec[1]);
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = 1.0f;
    this->state.triangles[rpCnt].vertices[1].v = 1.0f;

    this->state.triangles[rpCnt].vertices[2] = ProjectedVertex(wtm, this->placement.position + rotVec[2]);
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[2].u = 0.0f;
    this->state.triangles[rpCnt].vertices[2].v = 0.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[this->render.curMotion];

    if (this->state.triangles[rpCnt].Visible()) {
      g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
    }

    this->state.triangles[rpCnt].vertices[0] = ProjectedVertex(wtm, this->placement.position + rotVec[3]);
    this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[0].u = 1.0f;
    this->state.triangles[rpCnt].vertices[0].v = 0.0f;

    this->state.triangles[rpCnt].vertices[1] = ProjectedVertex(wtm, this->placement.position + rotVec[2]);
    this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[1].u = 0.0f;
    this->state.triangles[rpCnt].vertices[1].v = 0.0f;

    this->state.triangles[rpCnt].vertices[2] = ProjectedVertex(wtm, this->placement.position + rotVec[1]);
    this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
    this->state.triangles[rpCnt].vertices[2].u = 1.0f;
    this->state.triangles[rpCnt].vertices[2].v = 1.0f;
    this->state.triangles[rpCnt].texture = this->state.textures[this->render.curMotion];

    if (this->state.triangles[rpCnt].Visible()) {
      g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
    }
  }
}

// OFFSET: 0x00BC7580
// FUNCTION: fn_19854
__declspec(safebuffers) void CEffectPrim::RenderGroundFog(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];

    if (slot.life != 1) {
      continue;
    }

    vec1.x = slot.distance * g_cosTable[45];
    vec1.y = 0.0f;
    vec1.z = slot.distance * g_sinTable[45];
    vec2.x = slot.distance * g_cosTable[135];
    vec2.y = 0.0f;
    vec2.z = slot.distance * g_sinTable[135];
    vec3.x = slot.distance * g_cosTable[225];
    vec3.y = 0.0f;
    vec3.z = slot.distance * g_sinTable[225];
    vec4.x = slot.distance * g_cosTable[315];
    vec4.y = 0.0f;
    vec4.z = slot.distance * g_sinTable[315];
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    const vector3d corner1{vec1.x, vec1.y, vec1.z};
    const vector3d corner2{vec2.x, vec2.y, vec2.z};
    const vector3d corner3{vec3.x, vec3.y, vec3.z};
    const vector3d corner4{vec4.x, vec4.y, vec4.z};
    int alpha;

    vec1 = Sum(slot.vecBPre, corner1);
    vec2 = Sum(slot.vecBPre, corner2);
    vec3 = Sum(slot.vecBPre, corner3);
    vec4 = Sum(slot.vecBPre, corner4);

    if (slot.flag1[0] <= GROUND_FOG_DOUBLE_BLUE) {
      alpha = 250;
      if (vec1.y < -20.0f) {
        alpha = static_cast<int>((vec1.y + 20.0f) * 25.0f + 250.0f);
      }
    } else if (slot.flag1[0] == GROUND_FOG_RISING_WHITE || slot.flag1[0] == GROUND_FOG_RISING_SCATTERED) {
      alpha = 100;
      if (vec1.y > -10.0f) {
        alpha = static_cast<int>(150.0f - (vec1.y + 10.0f) * 15.0f);
      } else if (vec1.y < -40.0f) {
        alpha = 0;
      }
    } else if (slot.flag1[0] == GROUND_FOG_GRAY_WANDERING_GHOST) {
      alpha = 250;
      if (vec1.y < -40.0f) {
        alpha = static_cast<int>((vec1.y + 40.0f) * 25.0f + 250.0f);
      }
    } else if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      alpha = 255 - 2 * slot.flag1[1];
    } else {
      alpha = 50;
      if (vec1.y < g_effectHoverLowerY) {
        alpha = static_cast<int>((vec1.y + g_effectIconRadius) * 15.0f + g_effectHoverBaseAlpha);
      }
      if (g_effectHoverUpperY < vec1.y) {
        alpha = static_cast<int>(vec1.y * g_effectHoverAlphaScale);
      }
    }

    if (alpha < 0) {
      alpha = 0;
    }

    if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      if (slot.flag1[5] == FACING_QUAD_PINK_RED) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[5] == FACING_QUAD_YELLOW) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    } else if (vec1.y <= 0.0f) {
      if (slot.flag1[0] == GROUND_FOG_DOUBLE_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_DOUBLE_BLUE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_YELLOW_GHOST) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_WHITE || slot.flag1[0] == GROUND_FOG_RISING_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_GRAY_WANDERING_GHOST) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 155, 155, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }

    vec1 = Sum(slot.vecBNow, corner1);
    vec2 = Sum(slot.vecBNow, corner2);
    vec3 = Sum(slot.vecBNow, corner3);
    vec4 = Sum(slot.vecBNow, corner4);

    if (slot.flag1[0] <= GROUND_FOG_DOUBLE_BLUE || slot.flag1[0] == GROUND_FOG_GRAY_WANDERING_GHOST) {
      alpha = 250;
      if (vec1.y < -20.0f) {
        alpha = static_cast<int>((vec1.y + 20.0f) * 25.0f + 250.0f);
      }
    } else if (slot.flag1[0] == GROUND_FOG_RISING_WHITE || slot.flag1[0] == GROUND_FOG_RISING_SCATTERED) {
      alpha = 100;
      if (vec1.y > -10.0f) {
        alpha = static_cast<int>(150.0f - (vec1.y + 10.0f) * 15.0f);
      } else if (vec1.y < -40.0f) {
        alpha = 0;
      }
    } else if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      alpha = 255 - 2 * slot.flag1[2];
    } else {
      alpha = 50;
      if (vec1.y < g_effectHoverLowerY) {
        alpha = static_cast<int>((vec1.y + g_effectIconRadius) * 15.0f + g_effectHoverBaseAlpha);
      }
      if (g_effectHoverUpperY < vec1.y) {
        alpha = static_cast<int>(vec1.y * g_effectHoverAlphaScale);
      }
    }

    if (alpha < 0) {
      alpha = 0;
    }

    if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      if (slot.flag1[5] == FACING_QUAD_PINK_RED) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[5] == FACING_QUAD_YELLOW) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    } else if (vec1.y <= 0.0f) {
      if (slot.flag1[0] == GROUND_FOG_DOUBLE_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_DOUBLE_BLUE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_YELLOW_GHOST) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_WHITE || slot.flag1[0] == GROUND_FOG_RISING_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] != GROUND_FOG_GRAY_WANDERING_GHOST) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }

    vec1 = Sum(slot.vecTPre, corner1);
    vec2 = Sum(slot.vecTPre, corner2);
    vec3 = Sum(slot.vecTPre, corner3);
    vec4 = Sum(slot.vecTPre, corner4);

    if (slot.flag1[0] <= GROUND_FOG_DOUBLE_BLUE || slot.flag1[0] == GROUND_FOG_GRAY_WANDERING_GHOST) {
      alpha = 250;
      if (vec1.y < -20.0f) {
        alpha = static_cast<int>((vec1.y + 20.0f) * 25.0f + 250.0f);
      }
    } else if (slot.flag1[0] == GROUND_FOG_RISING_WHITE || slot.flag1[0] == GROUND_FOG_RISING_SCATTERED) {
      alpha = 100;
      if (vec1.y > -10.0f) {
        alpha = static_cast<int>(150.0f - (vec1.y + 10.0f) * 15.0f);
      } else if (vec1.y < -40.0f) {
        alpha = 0;
      }
    } else if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      alpha = 255 - 2 * slot.flag1[3];
    } else {
      alpha = 50;
      if (vec1.y < g_effectHoverLowerY) {
        alpha = static_cast<int>((vec1.y + g_effectIconRadius) * 15.0f + g_effectHoverBaseAlpha);
      }
      if (g_effectHoverUpperY < vec1.y) {
        alpha = static_cast<int>(vec1.y * g_effectHoverAlphaScale);
      }
    }

    if (alpha < 0) {
      alpha = 0;
    }

    if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      if (slot.flag1[5] == FACING_QUAD_PINK_RED) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[5] == FACING_QUAD_YELLOW) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    } else if (vec1.y <= 0.0f) {
      if (slot.flag1[0] == GROUND_FOG_DOUBLE_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_DOUBLE_BLUE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_YELLOW_GHOST) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_WHITE || slot.flag1[0] == GROUND_FOG_RISING_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_GRAY_WANDERING_GHOST) {
      } else {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }

    vec1 = Sum(slot.vecTNow, corner1);
    vec2 = Sum(slot.vecTNow, corner2);
    vec3 = Sum(slot.vecTNow, corner3);
    vec4 = Sum(slot.vecTNow, corner4);

    if (slot.flag1[0] <= GROUND_FOG_DOUBLE_BLUE || slot.flag1[0] == GROUND_FOG_GRAY_WANDERING_GHOST) {
      alpha = 250;
      if (vec1.y < -20.0f) {
        alpha = static_cast<int>((vec1.y + 20.0f) * 25.0f + 250.0f);
      }
    } else if (slot.flag1[0] == GROUND_FOG_RISING_WHITE || slot.flag1[0] == GROUND_FOG_RISING_SCATTERED) {
      alpha = 100;
      if (vec1.y > -10.0f) {
        alpha = static_cast<int>(150.0f - (vec1.y + 10.0f) * 15.0f);
      } else if (vec1.y < -40.0f) {
        alpha = 0;
      }
    } else if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      alpha = 255 - 2 * slot.flag1[4];
    } else {
      alpha = 50;
      if (vec1.y < g_effectHoverLowerY) {
        alpha = static_cast<int>((vec1.y + g_effectIconRadius) * 15.0f + g_effectHoverBaseAlpha);
      }
      if (g_effectHoverUpperY < vec1.y) {
        alpha = static_cast<int>(vec1.y * g_effectHoverAlphaScale);
      }
    }

    if (alpha < 0) {
      alpha = 0;
    }

    if (slot.flag1[0] == GROUND_FOG_HORIZONTAL_DRIFT) {
      if (slot.flag1[5] == FACING_QUAD_PINK_RED) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 70, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[5] == FACING_QUAD_YELLOW) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 250, 250, 10, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    } else if (vec1.y <= 0.0f) {
      if (slot.flag1[0] == GROUND_FOG_DOUBLE_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_DOUBLE_BLUE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 80, 80, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_YELLOW_GHOST) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 55, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] == GROUND_FOG_WHITE || slot.flag1[0] == GROUND_FOG_RISING_WHITE) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      } else if (slot.flag1[0] != GROUND_FOG_GRAY_WANDERING_GHOST) {
        this->RenderTeiRect(&rpCnt, static_cast<short>(alpha), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 70, 120, 100, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      }
    }
  }
}

// OFFSET: 0x00BC8E00
// FUNCTION: fn_19855
void CEffectPrim::Render3DCasting2(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const int basicAngle = this->state.slots[ec].fullDisplayAngle / 9;
    int order = 0;

    for (int count = 0; count < this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
      int angle = this->state.slots[ec].rotStart + count;
      angle %= 360;
      if (this->state.slots[ec].fullDisplayAngle == 360 && order == 20) {
        angle = this->state.slots[ec].rotStart;
      }

      float cs1 = g_cosTable[angle];
      float sn1 = g_sinTable[angle];
      this->state.slots[ec].vecBNow.x = cs1 * this->state.slots[ec].distance;
      this->state.slots[ec].vecBNow.z = sn1 * this->state.slots[ec].distance;
      this->state.slots[ec].vecBNow.y = 0.0f;

      float rx = g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];
      const float ry = g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];

      if (ec == 2) {
        angle = 90 - angle;
      } else if (ec == 1) {
        angle = 270 - angle;
      } else if (ec == 0) {
        angle = 450 - angle;
      } else {
        angle = 630 - angle;
      }
      if (angle >= 360) {
        angle -= 360;
      }

      sn1 = g_sinTable[angle];
      cs1 = g_cosTable[angle];
      const float rz = sn1 * rx;
      rx = cs1 * rx;

      this->state.slots[ec].vecTNow.x = this->state.slots[ec].vecBNow.x + rx;
      this->state.slots[ec].vecTNow.z = this->state.slots[ec].vecBNow.z + rz;
      this->state.slots[ec].vecTNow.y = -ry;

      vec1 = this->state.slots[ec].vecTNow;
      vec2 = this->state.slots[ec].vecBNow;
      vec1.x += this->state.slots[ec].flag1[0];
      const float offsetZ = this->state.slots[ec].flag1[1];
      vec2.z += offsetZ;
      vec1.z += this->state.slots[ec].flag1[1];
      vec2.x += this->state.slots[ec].flag1[0];

      vec3 = this->state.slots[ec].vecTPre;
      vec3.x += this->state.slots[ec].flag1[0];
      vec3.z += this->state.slots[ec].flag1[1];

      vec4 = this->state.slots[ec].vecBPre;
      vec4.x += this->state.slots[ec].flag1[0];
      vec4.z += offsetZ;

      if (order > 0) {
        this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec4, vec2, vec1, vec3, wtm, 0);
      }

      ++order;
      if (order >= 21) {
        order = 20;
      }

      this->state.slots[ec].vecTPre = this->state.slots[ec].vecTNow;
      this->state.slots[ec].vecBPre = this->state.slots[ec].vecBNow;
    }
  }
}

// OFFSET: 0x00BC91D0
// FUNCTION: fn_19856
void CEffectPrim::Render3DCasting(matrix& wtm) {
  float cs1;
  float sn1;
  ZeroVector3d vec1;
  ZeroVector3d vec3;
  ZeroVector3d vec2;
  ZeroVector3d vec4;
  int rpCnt = 0;
  int order;
  int angle;
  int basicAngle;
  float rx;
  float ry;
  float rz;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life == 1) {
      basicAngle = this->state.slots[ec].fullDisplayAngle;
      basicAngle /= 20;

      order = 0;

      for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
        angle = count + this->state.slots[ec].rotStart;
        angle %= 360;

        if (this->state.slots[ec].fullDisplayAngle == 360) {
          if (order == 20) {
            angle = this->state.slots[ec].rotStart;
          }
        }

        cs1 = g_cosTable[angle];
        sn1 = g_sinTable[angle];

        vec2.x = cs1 * this->state.slots[ec].distance;
        vec2.z = sn1 * this->state.slots[ec].distance;
        if (this->state.slots[ec].maxHeight == 6.001f) {
          vec2.y = -2.0f;
        } else if (this->state.slots[ec].maxHeight == 24.001f) {
          vec2.y = -1.0f;
        } else {
          vec2.y = 0.0f;
        }

        rx = g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];
        ry = g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];

        rz = sn1 * rx;
        rx = cs1 * rx;

        vec4.x = vec2.x + rx;
        vec4.z = vec2.z + rz;
        if (this->state.slots[ec].maxHeight == 6.001f) {
          vec4.y = -(2.0f + ry);
        } else if (this->state.slots[ec].maxHeight == 24.001f) {
          vec4.y = -(1.0f + ry);
        } else {
          vec4.y = -ry;
        }

        if (order > 0) {
          this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 0);
        }

        order++;
        if (order >= 21) {
          order = 20;
        }

        vec1 = vec2;
        vec3 = vec4;
      }
    }
  }
}

// OFFSET: 0x00BC94C0
// FUNCTION: fn_19857
void CEffectPrim::Render3DCasting_LowPolygon(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec3;
  ZeroVector3d vec2;
  ZeroVector3d vec4;
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const int basicAngle = this->state.slots[ec].fullDisplayAngle / 10;
    int order = 0;

    for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
      int angle = this->state.slots[ec].rotStart + count;
      angle %= 360;
      if (this->state.slots[ec].fullDisplayAngle == 360 && order == 10) {
        angle = this->state.slots[ec].rotStart;
      }

      const float cs1 = g_cosTable[angle];
      const float sn1 = g_sinTable[angle];

      vec2.x = cs1 * this->state.slots[ec].distance;
      vec2.z = sn1 * this->state.slots[ec].distance;
      vec2.y = 0.0f;

      float rx = g_cosTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];
      const float ry = g_sinTable[this->state.slots[ec].riseAngle] * this->state.slots[ec].height[order];
      const float rz = sn1 * rx;
      rx = cs1 * rx;

      vec4.x = vec2.x + rx;
      vec4.z = vec2.z + rz;
      vec4.y = -ry;

      if (this->state.slots[ec].vecBNow.y == 1234.5f) {
        const int heart = this->state.slots[2].alphaT;
        const float lx = this->state.slots[ec].vecBNow.x;
        const float lz = this->state.slots[ec].vecBNow.z;
        const float x = g_cosTable[heart] * lx - g_sinTable[heart] * lz;
        const float z = g_sinTable[heart] * lx + g_cosTable[heart] * lz;
        vec2.x += x;
        vec4.x += x;
        vec2.z += z;
        vec4.z += z;
      }

      if (order > 0) {
        this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 0);
      }

      ++order;
      if (order > 10) {
        order = 10;
      }

      vec1 = vec2;
      vec3 = vec4;
    }
  }
}

// OFFSET: 0x00BD0680
// FUNCTION: fn_19869
void CEffectPrim::RenderAttackEnergy2(matrix& wtm) {
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    const int basicAngle = this->state.slots[ec].fullDisplayAngle / 20;
    int order = 0;

    for (int count = 0; count <= this->state.slots[ec].fullDisplayAngle; count += basicAngle) {
      int angle = count + this->state.slots[ec].riseAngle;
      if (360 <= angle) {
        angle -= 360;
      }
      if (this->state.slots[ec].fullDisplayAngle == 360 && count == 360) {
        angle = this->state.slots[ec].riseAngle;
      }

      const float cs1 = g_cosTable[angle];
      const float sn1 = g_sinTable[angle];
      const float cs2 = g_cosTable[this->state.slots[ec].rotStart];
      const float sn2 = g_sinTable[this->state.slots[ec].rotStart];
      const int angle2 = static_cast<int>(this->state.slots[ec].height[1]);
      float cs3 = g_cosTable[angle2];
      float sn3 = g_sinTable[angle2];

      float dist = this->state.slots[ec].distance * sn3;
      vec2.y = cs1 * dist;
      dist = sn1 * dist;
      vec2.x = cs2 * dist;
      vec2.z = sn2 * dist;
      vec2.y -= this->state.slots[ec].maxHeight;
      vec2.x += this->state.slots[ec].vecTNow.x * 3.0f;
      vec2.z += this->state.slots[ec].vecTNow.z * 3.0f;
      vec2.x += this->state.slots[ec].vecTNow.x * cs3 * this->state.slots[ec].maxHeight;
      vec2.z += this->state.slots[ec].vecTNow.z * cs3 * this->state.slots[ec].maxHeight;

      int angle3 = static_cast<int>(this->state.slots[ec].height[1] + 10.0f);
      if (90 < angle3) {
        angle3 = 90;
      }
      cs3 = g_cosTable[angle3];
      sn3 = g_sinTable[angle3];

      dist = this->state.slots[ec].distance * sn3;
      vec4.y = cs1 * dist;
      dist = sn1 * dist;
      vec4.z = sn2 * dist;
      vec4.x = cs2 * dist;
      vec4.y -= this->state.slots[ec].maxHeight;
      vec4.x += this->state.slots[ec].vecTNow.x * 3.0f;
      vec4.z += this->state.slots[ec].vecTNow.z * 3.0f;
      vec4.x += this->state.slots[ec].vecTNow.x * cs3 * this->state.slots[ec].maxHeight;
      vec4.z += this->state.slots[ec].vecTNow.z * cs3 * this->state.slots[ec].maxHeight;

      if (0 < count) {
        this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 0);
        this->RenderTeiRect(&rpCnt, order - 1, this->state.slots[ec].alphaB, this->state.slots[ec].alphaB, vec1, vec2, vec4, vec3, wtm, 0);
      }

      ++order;
      if (20 < order) {
        order = 20;
      }

      vec1 = vec2;
      vec3 = vec4;
    }
  }
}

// OFFSET: 0x00BD12D0
// FUNCTION: fn_19872
__declspec(safebuffers) void CEffectPrim::RenderBlind(matrix& wtm) {
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;
  int r = 10;
  int g = 10;
  int b = 10;

  for (int ec = 0; ec < 4; ++ec) {
    const EffectPrimitiveSlot& slot = this->state.slots[ec];
    const short alpha = slot.alphaB;
    if (slot.life != 1 || alpha <= 0) {
      continue;
    }

    if (slot.flag1[0] == 1) {
      r = 30;
      g = 30;
      b = 30;
    }

    const float distance = slot.distance;
    vec1.x = 0.0f;
    vec1.z = 0.0f;
    vec1.y = 0.0f;
    vec2.x = 0.0f;
    vec2.z = distance;
    vec2.y = 0.0f;
    vec3.x = distance;
    vec3.z = distance;
    vec3.y = 0.0f;
    vec4.x = distance;
    vec4.z = 0.0f;
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, alpha, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    vec1.x = 0.0f;
    vec1.z = 0.0f;
    vec1.y = 0.0f;
    vec2.x = 0.0f;
    vec2.z = -slot.distance;
    vec2.y = 0.0f;
    vec3.x = slot.distance;
    vec3.z = -slot.distance;
    vec3.y = 0.0f;
    vec4.x = slot.distance;
    vec4.z = 0.0f;
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    vec1.x = 0.0f;
    vec1.z = 0.0f;
    vec1.y = 0.0f;
    vec2.x = 0.0f;
    vec2.z = slot.distance;
    vec2.y = 0.0f;
    vec3.x = -slot.distance;
    vec3.z = slot.distance;
    vec3.y = 0.0f;
    vec4.x = -slot.distance;
    vec4.z = 0.0f;
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    vec1.x = 0.0f;
    vec1.z = 0.0f;
    vec1.y = 0.0f;
    vec2.x = 0.0f;
    vec2.z = -slot.distance;
    vec2.y = 0.0f;
    vec3.x = -slot.distance;
    vec3.z = -slot.distance;
    vec3.y = 0.0f;
    vec4.x = -slot.distance;
    vec4.z = 0.0f;
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 0, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    vec1.x = slot.distance;
    vec1.z = -slot.distance;
    vec1.y = 0.0f;
    vec2.x = slot.distance + 100.0f;
    vec2.z = -slot.distance;
    vec2.y = 0.0f;
    vec3.x = slot.distance + 100.0f;
    vec3.z = slot.distance + 100.0f;
    vec3.y = 0.0f;
    vec4.x = slot.distance;
    vec4.z = slot.distance + 100.0f;
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    vec1.x = slot.distance;
    vec1.z = slot.distance;
    vec1.y = 0.0f;
    vec2.x = slot.distance;
    vec2.z = slot.distance + 100.0f;
    vec2.y = 0.0f;
    vec3.x = -(slot.distance + 100.0f);
    vec3.z = slot.distance + 100.0f;
    vec3.y = 0.0f;
    vec4.x = -(slot.distance + 100.0f);
    vec4.z = slot.distance;
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    vec1.x = -slot.distance;
    vec1.z = slot.distance;
    vec1.y = 0.0f;
    vec2.x = -(slot.distance + 100.0f);
    vec2.z = slot.distance;
    vec2.y = 0.0f;
    vec3.x = -(slot.distance + 100.0f);
    vec3.z = -(slot.distance + 100.0f);
    vec3.y = 0.0f;
    vec4.x = -slot.distance;
    vec4.z = -(slot.distance + 100.0f);
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    vec1.x = -slot.distance;
    vec1.z = -slot.distance;
    vec1.y = 0.0f;
    vec2.x = -slot.distance;
    vec2.z = -(slot.distance + 100.0f);
    vec2.y = 0.0f;
    vec3.x = slot.distance + 100.0f;
    vec3.z = -(slot.distance + 100.0f);
    vec3.y = 0.0f;
    vec4.x = slot.distance + 100.0f;
    vec4.z = -slot.distance;
    vec4.y = 0.0f;
    this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);
    this->RenderTeiRect(&rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 1, 1, 0, r, g, b, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BD37B0
// FUNCTION: fn_19878
__declspec(safebuffers) void CEffectPrim::RenderChemical(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int rpCnt = 0;
  int angle;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    const short alpha = this->state.slots[ec].alphaB;
    if (alpha > 0) {
      vec4.x = 0.0f;
      vec4.z = 0.0f;
      vec4.y = 0.0f;

      vec1.x = 0.0f;
      vec1.z = 0.0f;
      vec1.y = 0.0f;

      angle = this->state.slots[ec].riseAngle - 3;
      if (angle < 0) {
        angle += 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec2.x = cs1 * this->state.slots[ec].distance;
      vec2.z = sn1 * this->state.slots[ec].distance;
      vec2.y = 0.0f;

      angle = this->state.slots[ec].riseAngle + 3;
      if (angle >= 360) {
        angle -= 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec3.x = cs1 * this->state.slots[ec].distance;
      vec3.z = sn1 * this->state.slots[ec].distance;
      vec3.y = 0.0f;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      angle = static_cast<int>(alpha * g_depthAverageHalf);

      this->RenderTeiRect(&rpCnt, static_cast<short>(angle), vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

      vec4.x = 0.0f;
      vec4.z = 0.0f;
      vec4.y = 0.0f;

      vec1.x = 0.0f;
      vec1.z = 0.0f;
      vec1.y = 0.0f;

      angle = this->state.slots[ec].riseAngle - 5;
      if (angle < 0) {
        angle += 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec2.x = cs1 * this->state.slots[ec].distance;
      vec2.z = sn1 * this->state.slots[ec].distance;
      vec2.y = 0.0f;

      angle = this->state.slots[ec].riseAngle + 5;
      if (angle >= 360) {
        angle -= 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec3.x = cs1 * this->state.slots[ec].distance;
      vec3.z = sn1 * this->state.slots[ec].distance;
      vec3.y = 0.0f;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, 130, 130, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    }
  }
}

// OFFSET: 0x00BD53E0
// FUNCTION: fn_19882
void CEffectPrim::RenderColorPaper(matrix& wtm) {
  float cs1;
  float sn1;
  float cs2;
  float sn2;
  ZeroVector3d vec1;
  ZeroVector3d vec2;
  ZeroVector3d vec3;
  ZeroVector3d vec4;
  int rpCnt = 0;
  int angle;
  float rx;
  float ry;

  constexpr int slotCount = sizeof(this->state.slots) / sizeof(this->state.slots[0]);
  for (int ec = 0; ec < slotCount; ++ec) {
    EffectPrimitiveSlot& slot = this->state.slots[ec];
    if (slot.life == 1) {
      rx = slot.maxHeight;

      cs2 = g_cosTable[slot.riseAngle];
      sn2 = g_sinTable[slot.riseAngle];

      angle = slot.rotStart;
      if (angle >= 360) {
        angle -= 360;
      }
      if (angle < 0) {
        angle += 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];

      vec1.x = rx * cs1;
      vec1.y = rx * sn1;
      vec1.z = 0.0f;

      ry = vec1.y;
      vec1.y = ry * cs2;
      vec1.z = ry * sn2;

      angle = slot.rotStart + 90;
      if (angle >= 360) {
        angle -= 360;
      }
      if (angle < 0) {
        angle += 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];

      vec2.x = rx * cs1;
      vec2.y = rx * sn1;
      vec2.z = 0.0f;

      ry = vec2.y;
      vec2.y = ry * cs2;
      vec2.z = ry * sn2;

      angle = slot.rotStart + 180;
      if (angle >= 360) {
        angle -= 360;
      }
      if (angle < 0) {
        angle += 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];

      vec3.x = rx * cs1;
      vec3.y = rx * sn1;
      vec3.z = 0.0f;

      ry = vec3.y;
      vec3.y = ry * cs2;
      vec3.z = ry * sn2;

      angle = slot.rotStart + 270;
      if (angle >= 360) {
        angle -= 360;
      }
      if (angle < 0) {
        angle += 360;
      }

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];

      vec4.x = rx * cs1;
      vec4.y = rx * sn1;
      vec4.z = 0.0f;

      ry = vec4.y;
      vec4.y = ry * cs2;
      vec4.z = ry * sn2;

      vec3 += slot.vecBNow;
      vec4 += slot.vecBNow;
      vec1 += slot.vecBNow;
      vec2 += slot.vecBNow;

      this->RenderTeiRect(
        &rpCnt, slot.alphaB, vec1, vec2, vec3, vec4, wtm, 0, 0, 0, static_cast<unsigned char>(slot.height[0]),
        static_cast<unsigned char>(slot.height[1]), static_cast<unsigned char>(slot.height[2]), 0.0f, 1.0f, 0.0f, 1.0f, 0
      );
    }
  }
}

// OFFSET: 0x00BD5730
// FUNCTION: fn_19883
__declspec(safebuffers) void CEffectPrim::RenderDoubleGumGang(matrix& wtm) {
  float cs1;
  float sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  ZeroVector3d vec5;
  ZeroVector3d vec6;
  ZeroVector3d vec7;
  ZeroVector3d vec8;
  int rpCnt = 0;
  int count;
  int angle;
  float rx;
  int ec;
  int dif;
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  float rdist;

  angle = 0;

  for (ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1) {
      continue;
    }

    for (int i = 0; i < 3; ++i) {
      if (this->state.slots[ec].flag1[4] == 0) {
        if (i == 0) {
          red = 100;
          green = 100;
          blue = 255;
          rdist = 1.0f;
        } else if (i == 1) {
          red = 0;
          green = 0;
          blue = 120;
          rdist = 1.2f;
        } else if (i == 2) {
          red = 0;
          green = 0;
          blue = 120;
          rdist = 2.0f;
        }
      } else if (this->state.slots[ec].flag1[4] == 1) {
        if (i == 0) {
          red = 90;
          green = 90;
          blue = 80;
          rdist = 1.0f;
        } else if (i == 1) {
          red = 60;
          green = 60;
          blue = 50;
          rdist = 1.2f;
        } else if (i == 2) {
          red = 30;
          green = 30;
          blue = 20;
          rdist = 2.0f;
        }
      } else {
        if (i == 0) {
          red = 255;
          green = 100;
          blue = 100;
          rdist = 1.0f;
        } else if (i == 1) {
          red = 120;
          green = 0;
          blue = 0;
          rdist = 1.2f;
        } else if (i == 2) {
          red = 120;
          green = 0;
          blue = 0;
          rdist = 2.0f;
        }
      }

      rx = this->state.slots[ec].distance * rdist;

      float length;
      length = 4.0f;

      this->state.slots[ec].vecBPre.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[3])] * length;
      this->state.slots[ec].vecBPre.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[3])] * length;
      this->state.slots[ec].vecBNow.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[7])] * length;
      this->state.slots[ec].vecBNow.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[7])] * length;
      this->state.slots[ec].vecTPre.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[11])] * length;
      this->state.slots[ec].vecTPre.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[11])] * length;
      this->state.slots[ec].vecTNow.x = g_cosTable[static_cast<int>(this->state.slots[ec].height[15])] * length;
      this->state.slots[ec].vecTNow.z = g_sinTable[static_cast<int>(this->state.slots[ec].height[15])] * length;

      angle = 45;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec1.x = cs1 * rx;
      vec1.z = sn1 * rx;
      vec1.y = 0;

      angle += 90;
      if (angle >= 360)
        angle -= 360;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec2.x = cs1 * rx;
      vec2.z = sn1 * rx;
      vec2.y = 0;

      angle += 90;
      if (angle >= 360)
        angle -= 360;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec3.x = cs1 * rx;
      vec3.z = sn1 * rx;
      vec3.y = 0;

      angle += 90;
      if (angle >= 360)
        angle -= 360;

      cs1 = g_cosTable[angle];
      sn1 = g_sinTable[angle];
      vec4.x = cs1 * rx;
      vec4.z = sn1 * rx;
      vec4.y = 0;

      this->Tei_TowardScreen(vec1, vec2, vec3, vec4, this->state.slots[0].alphaT, this->state.slots[1].alphaT);

      vec5 = vec1;
      vec6 = vec2;
      vec7 = vec3;
      vec8 = vec4;

      dif = static_cast<int>(this->state.slots[ec].height[3] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[2] == 0.0f || this->state.slots[ec].height[2] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecBPre;
        vec2 = vec6 + this->state.slots[ec].vecBPre;
        vec3 = vec7 + this->state.slots[ec].vecBPre;
        vec4 = vec8 + this->state.slots[ec].vecBPre;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecBPre;
        vec2 = vec5 + this->state.slots[ec].vecBPre;
        vec3 = vec8 + this->state.slots[ec].vecBPre;
        vec4 = vec7 + this->state.slots[ec].vecBPre;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      count = static_cast<int>(this->state.slots[ec].height[1]);
      if (count > this->state.slots[ec].process) {
        count = this->state.slots[ec].process;
      }
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(count), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 0, static_cast<char>(this->state.slots[ec].height[2]), 0, red, green, blue, 0.0f, 1.0f, 0.0f,
        1.0f, 2
      );

      dif = static_cast<int>(this->state.slots[ec].height[7] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[6] == 0.0f || this->state.slots[ec].height[6] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecBNow;
        vec2 = vec6 + this->state.slots[ec].vecBNow;
        vec3 = vec7 + this->state.slots[ec].vecBNow;
        vec4 = vec8 + this->state.slots[ec].vecBNow;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecBNow;
        vec2 = vec5 + this->state.slots[ec].vecBNow;
        vec3 = vec8 + this->state.slots[ec].vecBNow;
        vec4 = vec7 + this->state.slots[ec].vecBNow;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      count = static_cast<int>(this->state.slots[ec].height[5]);
      if (count > this->state.slots[ec].process) {
        count = this->state.slots[ec].process;
      }
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(count), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 0, static_cast<char>(this->state.slots[ec].height[6]), 0, red, green, blue, 0.0f, 1.0f, 0.0f,
        1.0f, 2
      );

      dif = static_cast<int>(this->state.slots[ec].height[11] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[10] == 0.0f || this->state.slots[ec].height[10] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecTPre;
        vec2 = vec6 + this->state.slots[ec].vecTPre;
        vec3 = vec7 + this->state.slots[ec].vecTPre;
        vec4 = vec8 + this->state.slots[ec].vecTPre;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecTPre;
        vec2 = vec5 + this->state.slots[ec].vecTPre;
        vec3 = vec8 + this->state.slots[ec].vecTPre;
        vec4 = vec7 + this->state.slots[ec].vecTPre;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      count = static_cast<int>(this->state.slots[ec].height[9]);
      if (count > this->state.slots[ec].process) {
        count = this->state.slots[ec].process;
      }
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(count), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 0, static_cast<char>(this->state.slots[ec].height[10]), 0, red, green, blue, 0.0f, 1.0f, 0.0f,
        1.0f, 2
      );

      dif = static_cast<int>(this->state.slots[ec].height[15] - this->state.slots[0].alphaT);
      if (this->state.slots[ec].height[14] == 0.0f || this->state.slots[ec].height[14] == 2.0f) {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 0;
        } else {
          dif = 1;
        }
      } else {
        if ((dif < 70 && dif > -80) || dif < -270 || dif > 270) {
          dif = 1;
        } else {
          dif = 0;
        }
      }
      if (dif == 0) {
        vec1 = vec5 + this->state.slots[ec].vecTNow;
        vec2 = vec6 + this->state.slots[ec].vecTNow;
        vec3 = vec7 + this->state.slots[ec].vecTNow;
        vec4 = vec8 + this->state.slots[ec].vecTNow;
      } else {
        vec1 = vec6 + this->state.slots[ec].vecTNow;
        vec2 = vec5 + this->state.slots[ec].vecTNow;
        vec3 = vec8 + this->state.slots[ec].vecTNow;
        vec4 = vec7 + this->state.slots[ec].vecTNow;
      }
      vec1.y -= this->state.slots[ec].height[20];
      vec2.y -= this->state.slots[ec].height[20];
      vec3.y -= this->state.slots[ec].height[20];
      vec4.y -= this->state.slots[ec].height[20];
      count = static_cast<int>(this->state.slots[ec].height[13]);
      if (count > this->state.slots[ec].process) {
        count = this->state.slots[ec].process;
      }
      this->RenderTeiRect(
        &rpCnt, static_cast<short>(count), static_cast<vector3d&>(vec1), static_cast<vector3d&>(vec2), static_cast<vector3d&>(vec3), static_cast<vector3d&>(vec4), wtm, 0, static_cast<char>(this->state.slots[ec].height[14]), 0, red, green, blue, 0.0f, 1.0f, 0.0f,
        1.0f, 2
      );
    }
  }
}

// OFFSET: 0x00BD8B80
// FUNCTION: fn_19890
void CEffectPrim::RenderGrandCross2(matrix& wtm) {
  vector3d vec1{};
  vector3d vec2{};
  vector3d vec3{};
  vector3d vec4{};
  int rpCnt = 0;

  for (int ec = 0; ec < 4; ++ec) {
    if (this->state.slots[ec].life != 1 || this->state.slots[ec].alphaB <= 0) {
      continue;
    }

    const float cs1 = g_cosTable[this->state.slots[ec].rotStart];
    const float sn1 = g_sinTable[this->state.slots[ec].rotStart];
    float rx = this->state.slots[ec].height[0];
    float rz = this->state.slots[ec].height[1];
    this->state.slots[ec].vecBPre.x = cs1 * rx - sn1 * rz;
    this->state.slots[ec].vecBPre.z = sn1 * rx + cs1 * rz;
    this->state.slots[ec].vecBPre.y = -1.0f;

    rx = this->state.slots[ec].height[0];
    rz = -this->state.slots[ec].height[1];
    this->state.slots[ec].vecBNow.x = cs1 * rx - sn1 * rz;
    this->state.slots[ec].vecBNow.z = sn1 * rx + cs1 * rz;
    this->state.slots[ec].vecBNow.y = -1.0f;

    rx = -this->state.slots[ec].height[0];
    rz = -this->state.slots[ec].height[1];
    this->state.slots[ec].vecTNow.x = cs1 * rx - sn1 * rz;
    this->state.slots[ec].vecTNow.z = sn1 * rx + cs1 * rz;
    this->state.slots[ec].vecTNow.y = -1.0f;

    rx = -this->state.slots[ec].height[0];
    rz = this->state.slots[ec].height[1];
    this->state.slots[ec].vecTPre.x = cs1 * rx - sn1 * rz;
    this->state.slots[ec].vecTPre.z = sn1 * rx + cs1 * rz;
    this->state.slots[ec].vecTPre.y = -1.0f;

    vec1 = this->state.slots[ec].vecBPre;
    vec1.y -= this->state.slots[ec].height[2];
    vec2 = this->state.slots[ec].vecBNow;
    vec2.y -= this->state.slots[ec].height[2];
    vec3 = this->state.slots[ec].vecTPre;
    vec3.y -= this->state.slots[ec].height[2];
    vec4 = this->state.slots[ec].vecTNow;
    vec4.y -= this->state.slots[ec].height[2];

    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, vec2, vec1, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, vec4, vec2, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, vec3, vec4, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, this->state.slots[ec].vecTPre, this->state.slots[ec].vecBPre, vec1, vec3, wtm, 1, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);

    const short alpha = static_cast<short>(this->state.slots[ec].alphaB / 2);
    this->RenderTeiRect(&rpCnt, alpha, this->state.slots[ec].vecBPre, this->state.slots[ec].vecBNow, this->state.slots[ec].vecTNow, this->state.slots[ec].vecTPre, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
    this->RenderTeiRect(&rpCnt, alpha, this->state.slots[ec].vecTPre, this->state.slots[ec].vecTNow, this->state.slots[ec].vecBNow, this->state.slots[ec].vecBPre, wtm, 0, 0, 0, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
  }
}

// OFFSET: 0x00BD9180
// FUNCTION: fn_19891
void CEffectPrim::RenderMagicTarget(matrix& wtm) {
  for (int ec = 0; ec < 4; ++ec) {
    const auto& slot = this->state.slots[ec];
    if (slot.life != 1) {
      continue;
    }

    CGameMode* gameMode = g_modeMgr.GetGameMode();
    const GroundGeometry* ground = g_modeMgr.GetGameMode()->scene->ground;
    int column;
    int row;
    gameMode->WorldCell(this->placement.position.x, this->placement.position.z, column, row);
    column -= 3;
    row -= 3;

    const float& maxHeight = slot.maxHeight;
    float uv[8];
    const auto setUV = [](float* point, float u, float v) {
      point[0] = u;
      point[1] = v;
    };
    const float sn = g_sinTable[slot.rotStart];
    const float cs = g_cosTable[slot.rotStart];
    for (int z = 0; z < 7; ++z) {
      for (int x = 0; x < 7; ++x) {
        const int cellX = column + x;
        const int cellZ = row + z;
        const float x0 = static_cast<float>(x) - 3.5f;
        const float z0 = static_cast<float>(z) - 3.5f;
        const float x1 = static_cast<float>(x + 1) - 3.5f;
        const float z1 = static_cast<float>(z + 1) - 3.5f;
        setUV(&uv[0], x0 * cs + z0 * sn, -x0 * sn + z0 * cs);
        setUV(&uv[2], x1 * cs + z0 * sn, -x1 * sn + z0 * cs);
        setUV(&uv[4], x0 * cs + z1 * sn, -x0 * sn + z1 * cs);
        setUV(&uv[6], x1 * cs + z1 * sn, -x1 * sn + z1 * cs);
        for (int corner = 0; corner < 4; ++corner) {
          setUV(&uv[corner * 2], uv[corner * 2] * maxHeight, uv[corner * 2 + 1] * maxHeight);
        }
        setUV(&uv[0], (uv[0] + 3.5f) / 7.0f, (uv[1] + 3.5f) / 7.0f);
        setUV(&uv[2], (uv[2] + 3.5f) / 7.0f, (uv[3] + 3.5f) / 7.0f);
        setUV(&uv[4], (uv[4] + 3.5f) / 7.0f, (uv[5] + 3.5f) / 7.0f);
        setUV(&uv[6], (uv[6] + 3.5f) / 7.0f, (uv[7] + 3.5f) / 7.0f);
        ground->DrawGridDecal(
          wtm.values, cellX, cellZ, 0xAA9999FF, *g_texMgr.Load("effect\\magic_target.tga", 0, false, true, false), uv);

        setUV(&uv[0], x0 * cs + z0 * sn, -x0 * sn + z0 * cs);
        setUV(&uv[2], x1 * cs + z0 * sn, -x1 * sn + z0 * cs);
        setUV(&uv[4], x0 * cs + z1 * sn, -x0 * sn + z1 * cs);
        setUV(&uv[6], x1 * cs + z1 * sn, -x1 * sn + z1 * cs);
        for (int corner = 0; corner < 4; ++corner) {
          setUV(&uv[corner * 2], uv[corner * 2] * (maxHeight + 0.1f), uv[corner * 2 + 1] * (maxHeight + 0.1f));
        }
        setUV(&uv[0], (uv[0] + 3.5f) / 7.0f, (uv[1] + 3.5f) / 7.0f);
        setUV(&uv[2], (uv[2] + 3.5f) / 7.0f, (uv[3] + 3.5f) / 7.0f);
        setUV(&uv[4], (uv[4] + 3.5f) / 7.0f, (uv[5] + 3.5f) / 7.0f);
        setUV(&uv[6], (uv[6] + 3.5f) / 7.0f, (uv[7] + 3.5f) / 7.0f);
        ground->DrawGridDecal(
          wtm.values, cellX, cellZ, 0x559999FF, *g_texMgr.Load("effect\\magic_target.tga", 0, false, true, false), uv);
      }
    }
  }
}

// OFFSET: 0x00BC69A0
// FUNCTION: fn_19852
void CEffectPrim::Render2DPrimitive() {
  if (this->state.slots[0].life == 'b') {
    this->render.curMotion = 0;
  }

  float x;
  float y;
  float x1;
  float y1;
  float rx[4];
  float ry[4];
  float sinDeg;
  float cosDeg;
  sinDeg = ClientSine(static_cast<int>(this->state.roll));
  cosDeg = ClientCosine(static_cast<int>(this->state.roll));

  if ((this->state.pattern & 1u) != 0) {
    x = -this->state.widthSize;
    y = -this->state.heightSize * 2;
    x1 = this->state.widthSize;
    y1 = 0;
  } else {
    x = -this->state.widthSize;
    y = -this->state.heightSize;
    x1 = this->state.widthSize;
    y1 = this->state.heightSize;
  }

  rx[0] = (x * cosDeg) - (y * sinDeg);
  ry[0] = (x * sinDeg) + (y * cosDeg);
  rx[1] = (x1 * cosDeg) - (y * sinDeg);
  ry[1] = (x1 * sinDeg) + (y * cosDeg);
  rx[2] = (x * cosDeg) - (y1 * sinDeg);
  ry[2] = (x * sinDeg) + (y1 * cosDeg);
  rx[3] = (x1 * cosDeg) - (y1 * sinDeg);
  ry[3] = (x1 * sinDeg) + (y1 * cosDeg);

  this->state.triangles[0].vertices[0].x = this->placement.position.x + rx[2] - 0.5f;
  this->state.triangles[0].vertices[0].y = this->placement.position.y + ry[2] - 0.5f;
  this->state.triangles[0].vertices[0].z = 0.000001f;
  this->state.triangles[0].vertices[0].rhw = 0.999999f;
  this->state.triangles[0].vertices[0].diffuse = this->state.argb;
  this->state.triangles[0].vertices[0].u = 0.0f;
  this->state.triangles[0].vertices[0].v = 1.0f;

  this->state.triangles[0].vertices[1].x = this->placement.position.x + rx[0] - 0.5f;
  this->state.triangles[0].vertices[1].y = this->placement.position.y + ry[0] - 0.5f;
  this->state.triangles[0].vertices[1].z = 0.000001f;
  this->state.triangles[0].vertices[1].rhw = 0.999999f;
  this->state.triangles[0].vertices[1].diffuse = this->state.argb;
  this->state.triangles[0].vertices[1].u = 0.0f;
  this->state.triangles[0].vertices[1].v = 0.0f;

  this->state.triangles[0].vertices[2].x = this->placement.position.x + rx[3] - 0.5f;
  this->state.triangles[0].vertices[2].y = this->placement.position.y + ry[3] - 0.5f;
  this->state.triangles[0].vertices[2].z = 0.000001f;
  this->state.triangles[0].vertices[2].rhw = 0.999999f;
  this->state.triangles[0].vertices[2].diffuse = this->state.argb;
  this->state.triangles[0].vertices[2].u = 1.0f;
  this->state.triangles[0].vertices[2].v = 1.0f;
  this->state.triangles[0].texture = this->state.textures[this->render.curMotion];

  g_renderer->SubmitTriangle(this->state.triangles[0], this->state.useRenderFlag[0] ? this->state.renderFlag : 1);

  this->state.triangles[1].vertices[0].x = this->placement.position.x + rx[3] - 0.5f;
  this->state.triangles[1].vertices[0].y = this->placement.position.y + ry[3] - 0.5f;
  this->state.triangles[1].vertices[0].z = 0.000001f;
  this->state.triangles[1].vertices[0].rhw = 0.999999f;
  this->state.triangles[1].vertices[0].diffuse = this->state.argb;
  this->state.triangles[1].vertices[0].u = 1.0f;
  this->state.triangles[1].vertices[0].v = 1.0f;

  this->state.triangles[1].vertices[1].x = this->placement.position.x + rx[0] - 0.5f;
  this->state.triangles[1].vertices[1].y = this->placement.position.y + ry[0] - 0.5f;
  this->state.triangles[1].vertices[1].z = 0.000001f;
  this->state.triangles[1].vertices[1].rhw = 0.999999f;
  this->state.triangles[1].vertices[1].diffuse = this->state.argb;
  this->state.triangles[1].vertices[1].u = 0.0f;
  this->state.triangles[1].vertices[1].v = 0.0f;

  this->state.triangles[1].vertices[2].x = this->placement.position.x + rx[1] - 0.5f;
  this->state.triangles[1].vertices[2].y = this->placement.position.y + ry[1] - 0.5f;
  this->state.triangles[1].vertices[2].z = 0.000001f;
  this->state.triangles[1].vertices[2].rhw = 0.999999f;
  this->state.triangles[1].vertices[2].diffuse = this->state.argb;
  this->state.triangles[1].vertices[2].u = 1.0f;
  this->state.triangles[1].vertices[2].v = 0.0f;
  this->state.triangles[1].texture = this->state.textures[this->render.curMotion];

  g_renderer->SubmitTriangle(this->state.triangles[1], this->state.useRenderFlag[0] ? this->state.renderFlag : 1);

  if (this->state.slots[0].life == 'b') {
    for (auto it = g_activeSkillEffects.begin(); it != g_activeSkillEffects.end(); ++it) {
      const ActiveSkillEffect& effect = *it;
      if (effect.id == static_cast<std::uint32_t>(this->state.slots[0].rotStart)) {
        if ((effect.expiration > timeGetTime() && effect.expiration != 999999 && effect.expiration != 0) ||
            (g_replayAnimationScaling != 0 && effect.expiration > Replay::Instance().elapsed && effect.expiration != 999999 && effect.expiration != 0)) {
          const unsigned id = effect.id;
          auto entry = g_cooldownOwner->m_values.find(id);
          if (entry != g_cooldownOwner->m_values.end()) {
            entry->second.x = static_cast<int>(this->placement.position.x);
            entry->second.y = static_cast<int>(this->placement.position.y);
            g_cooldownOwner->Draw(0, 0, 16, 16, entry->second, 0, 0, 0);
          }
        }
      }
    }
    if (g_overrideColor == 1) {
      g_cooldownOwner->ClearReverseCommands();
    } else {
      g_cooldownOwner->SubmitReverse();
    }
  }
}

// OFFSET: 0x00BCB660
// FUNCTION: fn_19861
void CEffectPrim::RenderSegmentSprites2(matrix& wtm) {
  CSprRes* sprite = this->GetSprite();
  CActRes* action = this->GetActRes();

  for (int seg = 0; seg < this->state.numSegment; ++seg) {
    const vector3d& position = this->state.records[seg].position;
    const float depth = position.y * wtm.values[5] + wtm.values[2] * position.x + wtm.values[8] * position.z + wtm.values[11];
    float screenX;
    float screenY;
    float reciprocalDepth;
    g_renderer->ProjectViewport(&position.x, wtm.values, &screenX, &screenY, &reciprocalDepth);
    float distanceScale = g_renderer->ScaleDistance(reciprocalDepth);
    this->ScaleByMaster(distanceScale);

    const ActionFrame& frame = action->Frame(this->render.previousAnimation, this->render.curMotion);
    for (int index = 0; index < frame.cellCount; ++index) {
      const SpriteFrameCell& cell = frame.Cell(index);
      if (cell.image == -1) {
        continue;
      }

      const EffectPrimitiveRecord& record = this->state.records[seg];
      const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
      const float top = static_cast<float>(cell.y * static_cast<double>(record.scale) * cell.scaleY * distanceScale + screenY);
      const float bottom = static_cast<float>(((image->doubleHeight + 1) * image->height + cell.y) * static_cast<double>(record.scale) * cell.scaleY * distanceScale + screenY);
      if (top >= static_cast<float>(g_renderer->viewport.height) || bottom <= 0.0f) {
        continue;
      }

      float left;
      float right;
      if ((cell.mirrored & 1) != 0) {
        left = static_cast<float>(((image->doubleWidth + 1) * image->width + cell.x) * static_cast<double>(record.scale) * cell.scaleX * distanceScale + screenX);
        right = static_cast<float>(cell.x * static_cast<double>(record.scale) * cell.scaleX * distanceScale + screenX);
        if (right >= static_cast<float>(g_renderer->viewport.width) || left <= 0.0f) {
          continue;
        }
      } else {
        left = static_cast<float>(cell.x * static_cast<double>(record.scale) * cell.scaleX * distanceScale + screenX);
        right = static_cast<float>(((image->doubleWidth + 1) * image->width + cell.x) * static_cast<double>(record.scale) * cell.scaleX * distanceScale + screenX);
        if (left >= static_cast<float>(g_renderer->viewport.width) || right <= 0.0f) {
          continue;
        }
      }

      SpriteQuad quad;
      quad.top = top;
      quad.left = left;
      quad.bottom = bottom;
      quad.right = right;
      quad.image = image;
      quad.bottomRhw = 1.0f / ((bottom - screenY) * g_tangent + depth) + 0.0001f;
      quad.topRhw = 1.0f / ((top - screenY) * g_tangent + depth) + 0.0001f;
      if ((this->state.pattern & 0x200) != 0) {
        quad.color = (cell.colorChannels.alpha << 24) + (cell.colorChannels.red << 16) + (cell.colorChannels.green << 8) + cell.colorChannels.blue;
      } else {
        quad.color = record.color;
      }
      quad.angle = static_cast<float>(cell.rotation) + this->state.roll;
      this->DrawQuad(quad, sprite->palette, this->state.renderFlag, 0.0f, 0.0f, 0);
    }
  }
}

// OFFSET: 0x00BCCD50
// FUNCTION: fn_19864
void CEffectPrim::RenderSphere(matrix& wtm) {
  float i;
  float j;
  float temp;
  float temp1;
  float radian[4];
  SphereMatrix mat1;
  SphereMatrix mat2;
  SphereMatrix mat3;
  SphereMatrix mat4;
  ZeroVector3d vec1;
  vec1.Set(0.0f, 0.0f, 0.0f);
  ZeroVector3d vec2;
  vec2.Set(0.0f, 0.0f, 0.0f);
  ZeroVector3d vec3;
  vec3.Set(0.0f, 0.0f, 0.0f);
  ZeroVector3d vec4;
  vec4.Set(0.0f, 0.0f, 0.0f);
  int rpCnt = 0;
  float incU = g_projectionDepthNumerator / (g_fullCircleAngle / this->state.arcAngle);
  float incV = g_projectionDepthNumerator / (g_angleDivisor / this->state.arcAngle);
  float uVal;
  float vVal = 0.0f;

  temp = g_fullCircleAngle - this->state.arcAngle;
  temp1 = g_cameraYawOffset - this->state.arcAngle;

  for (i = -90.0f; i <= temp1; i += this->state.arcAngle) {
    uVal = 0.0f;

    for (j = 0.0f; j <= temp; j += this->state.arcAngle) {
      radian[0] = GetRadian(static_cast<int>(j + this->state.longitude));
      radian[1] = GetRadian(static_cast<int>(i));
      radian[2] = GetRadian(static_cast<int>(j + this->state.arcAngle + 0.25f + this->state.longitude));
      radian[3] = GetRadian(static_cast<int>(i + this->state.arcAngle));

      mat1.transform.MakeXRotation(radian[1]);
      mat1.transform.AppendYRotation(radian[0]);
      vec1.Set(
        0.0f * mat1.elements.v11 + 0.0f * mat1.elements.v21 + this->state.radius * mat1.elements.v31 + mat1.elements.v41,
        0.0f * mat1.elements.v12 + 0.0f * mat1.elements.v22 + this->state.radius * mat1.elements.v32 + mat1.elements.v42,
        0.0f * mat1.elements.v13 + 0.0f * mat1.elements.v23 + this->state.radius * mat1.elements.v33 + mat1.elements.v43);

      mat2.transform.MakeXRotation(radian[3]);
      mat2.transform.AppendYRotation(radian[0]);
      vec2.Set(
        0.0f * mat2.elements.v11 + 0.0f * mat2.elements.v21 + this->state.radius * mat2.elements.v31 + mat2.elements.v41,
        0.0f * mat2.elements.v12 + 0.0f * mat2.elements.v22 + this->state.radius * mat2.elements.v32 + mat2.elements.v42,
        0.0f * mat2.elements.v13 + 0.0f * mat2.elements.v23 + this->state.radius * mat2.elements.v33 + mat2.elements.v43);

      mat3.transform.MakeXRotation(radian[1]);
      mat3.transform.AppendYRotation(radian[2]);
      vec3.Set(
        0.0f * mat3.elements.v11 + 0.0f * mat3.elements.v21 + this->state.radius * mat3.elements.v31 + mat3.elements.v41,
        0.0f * mat3.elements.v12 + 0.0f * mat3.elements.v22 + this->state.radius * mat3.elements.v32 + mat3.elements.v42,
        0.0f * mat3.elements.v13 + 0.0f * mat3.elements.v23 + this->state.radius * mat3.elements.v33 + mat3.elements.v43);

      mat4.transform.MakeXRotation(radian[3]);
      mat4.transform.AppendYRotation(radian[2]);
      vec4.Set(
        0.0f * mat4.elements.v11 + 0.0f * mat4.elements.v21 + this->state.radius * mat4.elements.v31 + mat4.elements.v41,
        0.0f * mat4.elements.v12 + 0.0f * mat4.elements.v22 + this->state.radius * mat4.elements.v32 + mat4.elements.v42,
        0.0f * mat4.elements.v13 + 0.0f * mat4.elements.v23 + this->state.radius * mat4.elements.v33 + mat4.elements.v43);
      const vector3d& origin = this->placement.position;
      vec1 += origin;
      vec2 += origin;
      vec3 += origin;
      vec4 += origin;

      this->state.triangles[rpCnt].vertices[0] = ProjectedVertex(wtm, vec1);
      this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
      this->state.triangles[rpCnt].vertices[0].u = uVal;
      this->state.triangles[rpCnt].vertices[0].v = vVal;

      this->state.triangles[rpCnt].vertices[1] = ProjectedVertex(wtm, vec2);
      this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
      this->state.triangles[rpCnt].vertices[1].u = uVal;
      this->state.triangles[rpCnt].vertices[1].v = vVal + incV;

      this->state.triangles[rpCnt].vertices[2] = ProjectedVertex(wtm, vec3);
      this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
      this->state.triangles[rpCnt].vertices[2].u = uVal + incU;
      this->state.triangles[rpCnt].vertices[2].v = vVal;
      this->state.triangles[rpCnt].texture = this->state.textures[0];

      if (this->state.triangles[rpCnt].Visible()) {
        g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
      }

      this->state.triangles[rpCnt].vertices[0] = ProjectedVertex(wtm, vec4);
      this->state.triangles[rpCnt].vertices[0].diffuse = this->state.argb;
      this->state.triangles[rpCnt].vertices[0].u = uVal + incU;
      this->state.triangles[rpCnt].vertices[0].v = vVal + incV;

      this->state.triangles[rpCnt].vertices[1] = ProjectedVertex(wtm, vec3);
      this->state.triangles[rpCnt].vertices[1].diffuse = this->state.argb;
      this->state.triangles[rpCnt].vertices[1].u = uVal + incU;
      this->state.triangles[rpCnt].vertices[1].v = vVal;

      this->state.triangles[rpCnt].vertices[2] = ProjectedVertex(wtm, vec2);
      this->state.triangles[rpCnt].vertices[2].diffuse = this->state.argb;
      this->state.triangles[rpCnt].vertices[2].u = uVal;
      this->state.triangles[rpCnt].vertices[2].v = vVal + incV;
      this->state.triangles[rpCnt].texture = this->state.textures[0];

      if (this->state.triangles[rpCnt].Visible()) {
        g_renderer->SubmitTriangle(this->state.triangles[rpCnt++], 1);
      }

      uVal += incU;
    }

    vVal += incV;
  }
}

// OFFSET: 0x00BD6510
// FUNCTION: fn_19884
__declspec(safebuffers) void CEffectPrim::RenderTeiFacingSlots(matrix& wtm) {
  float    cs1, sn1;
  vector3d vec1 = {0.0f, 0.0f, 0.0f};
  vector3d vec2 = {0.0f, 0.0f, 0.0f};
  vector3d vec3 = {0.0f, 0.0f, 0.0f};
  vector3d vec4 = {0.0f, 0.0f, 0.0f};
  int      rpCnt = 0;
  int Angle;
  float Rx;
  int ec;
  int alpha;

  for (ec=0 ; ec<4 ; ec++)
  {
    EffectPrimitiveSlot& slot = this->state.slots[ec];
    if (slot.life == 1)
    {
      alpha = this->state.slots[ec].alphaB;
      if (alpha > 0)
      {
      Angle=this->state.slots[ec].fullDisplayAngle;

      Rx=this->state.slots[ec].distance;
      Rx+=g_sinTable[int(this->state.slots[ec].height[8])]*this->state.slots[ec].distance*0.05f;

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      vec1.x=cs1*Rx;
      vec1.z=sn1*Rx;
      vec1.y=0;

      if (slot.height[10] == 0)
      {
        Angle-=90;
        if (Angle<0)
          Angle+=360;
      }
      else if (slot.height[10] == 1)
      {
        Angle-=60;
        if (Angle<0)
          Angle+=360;
      }
      else if (slot.height[10] == 2)
      {
        Angle-=130;
        if (Angle<0)
          Angle+=360;
      }

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      vec2.x=cs1*Rx;
      vec2.z=sn1*Rx;
      vec2.y=0;

      if (slot.height[10] == 0)
      {
        Angle-=90;
        if (Angle<0)
          Angle+=360;
      }
      else if (slot.height[10] == 1)
      {
        Angle-=120;
        if (Angle<0)
          Angle+=360;
      }
      else if (slot.height[10] == 2)
      {
        Angle-=50;
        if (Angle<0)
          Angle+=360;
      }

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      vec3.x=cs1*Rx;
      vec3.z=sn1*Rx;
      vec3.y=0;

      if (slot.height[10] == 0)
      {
        Angle-=90;
        if (Angle<0)
          Angle+=360;
      }
      else if (slot.height[10] == 1)
      {
        Angle-=60;
        if (Angle<0)
          Angle+=360;
      }
      else if (slot.height[10] == 2)
      {
        Angle-=130;
        if (Angle<0)
          Angle+=360;
      }

      cs1 = g_cosTable[Angle];
      sn1 = g_sinTable[Angle];
      vec4.x=cs1*Rx;
      vec4.z=sn1*Rx;
      vec4.y=0;

      if (this->state.slots[ec].flag1[2] == 3)
      {
        vec1.x+=3.1f;
        vec2.x+=3.1f;
        vec3.x+=3.1f;
        vec4.x+=3.1f;

        vec4.z+=6.0f;
        vec3.z+=6.0f;
        vec2.z+=6.0f;
        vec1.z+=6.0f;
      }
      else if (this->state.slots[ec].flag1[2] >= 17 && this->state.slots[ec].flag1[2] <= 31)
      {
        vec1.z+=6.0f;
        vec2.z+=6.0f;
        vec3.z+=6.0f;
        vec4.z+=6.0f;
      }

      this->Tei_TowardScreen(vec1,vec2,vec3,vec4,this->state.slots[0].alphaT,this->state.slots[1].alphaT);

      vec1.x+=slot.vecBNow.x;
      vec1.y+=slot.vecBNow.y;
      vec1.z+=slot.vecBNow.z;
      vec2.x+=slot.vecBNow.x;
      vec2.y+=slot.vecBNow.y;
      vec2.z+=slot.vecBNow.z;
      vec3.x+=slot.vecBNow.x;
      vec3.y+=slot.vecBNow.y;
      vec3.z+=slot.vecBNow.z;
      vec4+=slot.vecBNow;

      switch (this->state.slots[ec].flag1[2])
      {
      case 0:
      case 3:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec1, vec2, vec3, vec4, wtm, 1, this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case 2:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 130, 130, 250, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      case 4:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      case 5:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 125, 255, 125, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      case 10:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 150, 150, 150, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      case 12:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 50, 50, 50, 0.0f, 1.0f, 0.0f, 1.0f, 0);
      case 15:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 51, 153, 153, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case 16:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 1, this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 3);
        break;
      case 17:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 255, 255, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case 18:
        this->RenderTeiRect(&rpCnt, alpha, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 5, 5, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 155, 155, 255, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case 19:
        this->RenderTeiRect(&rpCnt, alpha, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 5, 255, 5, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 155, 255, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case 20:
        this->RenderTeiRect(&rpCnt, alpha, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 255, 5, 5, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 255, 155, 155, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      case 32:
        this->RenderTeiRect(&rpCnt, this->state.slots[ec].alphaB, vec2, vec1, vec4, vec3, wtm, 0, this->state.slots[ec].flag1[0], 1, 255, 5, 5, 0.0f, 1.0f, 0.0f, 1.0f, 0);
        break;
      }
      }
    }
  }
}

// INLINED
static __forceinline void RotatePairX(vector3d& point, int angle) {
  const float z = point.z;
  const float y = point.y;
  point.z = z * g_cosTable[angle] - y * g_sinTable[angle];
  point.y = y * g_cosTable[angle] + z * g_sinTable[angle];
}

// INLINED
static __forceinline void RotatePairY(vector3d& point, int angle) {
  const float x = point.x;
  const float z = point.z;
  point.x = x * g_cosTable[angle] - z * g_sinTable[angle];
  point.z = z * g_cosTable[angle] + x * g_sinTable[angle];
}

// OFFSET: 0x00BE7320
// FUNCTION: fn_19932
void CEffectPrim::Tei_TowardScreen(vector3d& vec1, vector3d& vec2, vector3d& vec3, vector3d& vec4, short rot0, short rot1) {
  RotatePairX(vec1, rot1);
  RotatePairX(vec2, rot1);
  RotatePairX(vec3, rot1);
  RotatePairX(vec4, rot1);
  RotatePairY(vec1, rot0);
  RotatePairY(vec2, rot0);
  RotatePairY(vec3, rot0);
  RotatePairY(vec4, rot0);
}

// OFFSET: 0x00BE7570
// FUNCTION: fn_19933
RagEffectFaceVertex TransformVert(const matrix& view, const vector3d& position) {
  RagEffectFaceVertex vertex;
  g_renderer->Project(&position.x, view.values, reinterpret_cast<RenderVertex&>(vertex));
  return vertex;
}
