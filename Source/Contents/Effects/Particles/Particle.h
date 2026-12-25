#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_PARTICLES_PARTICLE_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_PARTICLES_PARTICLE_H

#include "Contents/Effects/Core/Effect.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Resource/Effects/EZeffectResource.h"
#include "UI/Window/UIControl.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <cstdint>
#include <string>

enum EZeffectAnimationType : std::uint32_t {
  EZ_ANIMATION_NONE = 0,
  EZ_ANIMATION_FRAME_OFFSET = 1,
  EZ_ANIMATION_FORWARD_CLAMP = 2,
  EZ_ANIMATION_FORWARD_LOOP = 3,
  EZ_ANIMATION_REVERSE_LOOP = 4,
  EZ_ANIMATION_PING_PONG = 5,
};

class CTexture;

struct vector2d {
  vector2d() : x(0), y(0) {
  }

  // INLINED
  vector2d(float x, float y) : x(x), y(y) {
  }

  vector2d& Normalize();

  /* 0000 */ float x;
  /* 0004 */ float y;
};

struct ParticleQuad {
  /* 0000 */ bool billboard;
  /* 0004 */ float top;
  /* 0008 */ float bottom;
  /* 000C */ float left;
  /* 0010 */ float right;
  /* 0014 */ bool unused;
  /* 0015 */ bool depth;
};

struct StarParticleState {
  /* 0000 */ float angles[4];
  /* 0010 */ float lifetime;
  /* 0014 */ float texture;
  /* 0018 */ float baseScale;
  /* 001C */ float phase;
};

class CParticle {
public:
  __declspec(noinline) CParticle(vector3d position, int flags);
  virtual ~CParticle();
  virtual void ReleaseResource() {}

  void Reset();
  void SetQuad(RenderVertex* vertices, float top, float bottom, float left, float right);
  void InitParticleQuad(RenderVertex* vertices);
  void Render(bool billboard, float top, float bottom, float left, float right, bool unused, bool depth);
  void Render(const ParticleQuad& quad);
  void SetColor(short redValue, short greenValue, short blueValue);
  void SetTexture(const char* name);
  void SetTexture(std::string name);
  void SetRenderFlag(unsigned char value);

  /* 0004 */ int effectId;
  /* 0008 */ int groupIndex;
  /* 000C */ int columnIndex;
  /* 0010 */ int rowIndex;
  /* 0014 */ int auxiliaryIndex;
  /* 0018 */ CTexture* texture;
  /* 001C */ int flags;
  /* 0020 */ float scale;
  /* 0024 */ vector3d position;
  /* 0030 */ vector3d motionVelocity = {};
  /* 003C */ short red;
  /* 003E */ short green;
  /* 0040 */ short blue;
  /* 0042 */ unsigned char padding_0042[2];
  /* 0044 */ int alpha;
  /* 0048 */ int effectParameter;
  /* 004C */ int phaseParameter;
  /* 0050 */ int angleParameter;
  union {
    struct {
      /* 0054 */ float animationParameter;
      /* 0058 */ float animationParameters[20];
    };
    /* 0054 */ StarParticleState starState;
    /* 0054 */ float animationValues[21];
  };
  union {
    struct {
      /* 00A8 */ signed char animationState;
      /* 00A9 */ signed char frameIndex;
    };
    /* 00A8 */ signed char animationStates[21];
  };
  /* 00BD */ unsigned char padding_00BD[3];
  /* 00C0 */ float speedParameter;
  /* 00C4 */ float angle;
  /* 00C8 */ int auxiliaryParameter;
  /* 00CC */ float life;
  union {
    /* 00D0 */ vector3d offset = {0.0f, 0.0f, 0.0f};
    struct {
      /* 00D0 */ float offsetX;
      /* 00D4 */ float offsetY;
      /* 00D8 */ float offsetZ;
    };
  };
  /* 00DC */ vector3d origin = {0.0f, 0.0f, 0.0f};
  /* 00E8 */ int elapsedFrames;
  /* 00EC */ int renderOptions;
  /* 00F0 */ RenderPrimitive primitive;
  /* 0198 */ matrix rotation;
  /* 01C8 */ matrix transform;
  /* 01F8 */ RenderTriangleVertex vertices[4];
  /* 0278 */ vector3d corners[4];
  /* 02A8 */ int sourceBlend;
  /* 02AC */ int destinationBlend;
  /* 02B0 */ int poolIndex;
  /* 02B4 */ float depthOffset;
  /* 02B8 */ ParticleSubmit submit;
};

class CEZ2STRParticle : public CParticle {
public:
  CEZ2STRParticle(vector3d position, int flags);
  ~CEZ2STRParticle() override;
  void ReleaseResource() override;

  void Clear();
  std::string ResolvePath(const std::string& name);
  matrix& GetScreenRotation(matrix& result);
  bool HasScreenRotation();
  void Open(std::string name);
  void Restart();
  void Load(const std::string& name);
  bool Process(float x, float y, float z);
  void UpdatePosition(float x, float y, float z);
  void DrawBillboards(const matrix& view);
  void DrawScreen(const matrix& view);
  void RenderBillboard(EZeffectClip* clip, EZeffectTransform* transform, const matrix& view, int index);
  void RenderScreen(EZeffectClip* clip, EZeffectTransform* transform, const matrix& view, int index);
  void RenderGround(EZeffectClip* clip, EZeffectTransform* transform, const matrix& view, int index);
  void DrawGround(const matrix& view);
  void Advance(float amount);

  /* 02BC */ CResPtr<CEZeffectRes> m_res;
  /* 02C0 */ EZeffectData* m_data;
  /* 02C4 */ EZeffectTransform m_transforms[128];
  /* 3CC4 */ int m_finishedClips;
  /* 3CC8 */ int m_clipLimit;
  /* 3CCC */ bool m_active[128];
  /* 3D4C */ int m_cursors[128];
  /* 3F4C */ float m_screenX;
  /* 3F50 */ float m_screenY;
  /* 3F54 */ float m_screenZ;
  /* 3F58 */ int m_frame;
  /* 3F5C */ unsigned char m_loop;
  /* 3F5D */ unsigned char m_hold = 0;
  /* 3F60 */ std::string m_name;
  /* 3F78 */ std::string m_texturePrefix;
  /* 3F90 */ int m_endFrame;
  /* 3F94 */ bool m_counting;
  /* 3F98 */ int m_lifeTime;
  /* 3F9C */ int m_repeat;
  /* 3FA0 */ int m_delay;
  /* 3FA4 */ float m_angle;
  /* 3FA8 */ float m_pitch = 0;
  /* 3FAC */ float m_yaw = 0;
  /* 3FB0 */ float m_scale;
  /* 3FB4 */ float m_alpha;
  /* 3FB8 */ int m_windowId;
  /* 3FBC */ bool m_attachToWindow;
  /* 3FBD */ bool m_visible;
  /* 3FC0 */ vector3d m_windowOffset = {0, 0, 0};
  /* 3FCC */ bool m_followActor;
  /* 3FD0 */ std::uint32_t m_actorId;
  /* 3FD4 */ float m_groundHeight = 0;
  /* 3FD8 */ float m_shiftX;
  /* 3FDC */ float m_shiftY;
  /* 3FE0 */ long long m_lift;
  /* 3FE8 */ unsigned char m_flipX;
  /* 3FE9 */ unsigned char m_flipY;
  /* 3FEA */ unsigned char m_repeatFrame = 0;
  /* 3FEB */ unsigned char m_followGround = 0;
  /* 3FEC */ float m_screenShiftX = 0;
  /* 3FF0 */ float m_screenShiftY = 0;
  /* 3FF4 */ int padding_3FF4;
};

float RandomRange(float minimum, float maximum);
vector2d RandomDiscPoint(vector2d center, long long radius);
std::string EmitterKey(std::string effect, std::string emitter);
std::string EmitterInfoKey(std::string effect);
void SubmitParticlePrimitive(RenderCommand* primitive, int flags);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ParticleQuad) == 0x18);
static_assert(offsetof(ParticleQuad, unused) == 0x14);
static_assert(sizeof(StarParticleState) == 0x20);
static_assert(alignof(StarParticleState) == alignof(float));
static_assert(offsetof(StarParticleState, angles) == 0x0);
static_assert(offsetof(StarParticleState, lifetime) == 0x10);
static_assert(offsetof(StarParticleState, texture) == 0x14);
static_assert(offsetof(StarParticleState, baseScale) == 0x18);
static_assert(offsetof(StarParticleState, phase) == 0x1C);
static_assert(sizeof(matrix) == 0x30);
static_assert(alignof(matrix) == alignof(float));
static_assert(offsetof(CParticle, texture) == 0x18);
static_assert(offsetof(CParticle, red) == 0x3C);
static_assert(offsetof(CParticle, alpha) == 0x44);
static_assert(offsetof(CParticle, animationParameter) == 0x54);
static_assert(offsetof(CParticle, animationParameters) == 0x58);
static_assert(offsetof(CParticle, starState) == 0x54);
static_assert(offsetof(CParticle, animationValues) == 0x54);
static_assert(sizeof(CParticle::animationValues) == 0x54);
static_assert(offsetof(CParticle, animationState) == 0xA8);
static_assert(offsetof(CParticle, frameIndex) == 0xA9);
static_assert(offsetof(CParticle, speedParameter) == 0xC0);
static_assert(offsetof(CParticle, life) == 0xCC);
static_assert(offsetof(CParticle, offset) == 0xD0);
static_assert(offsetof(CParticle, offsetX) == 0xD0);
static_assert(offsetof(CParticle, offsetY) == 0xD4);
static_assert(offsetof(CParticle, offsetZ) == 0xD8);
static_assert(offsetof(CParticle, primitive) == 0xF0);
static_assert(offsetof(CParticle, rotation) == 0x198);
static_assert(offsetof(CParticle, transform) == 0x1C8);
static_assert(offsetof(CParticle, vertices) == 0x1F8);
static_assert(offsetof(CParticle, sourceBlend) == 0x2A8);
static_assert(offsetof(CParticle, submit) == 0x2B8);
static_assert(sizeof(CParticle) == 0x2BC);
static_assert(offsetof(CEZ2STRParticle, m_transforms) == 0x2C4);
static_assert(offsetof(CEZ2STRParticle, m_finishedClips) == 0x3CC4);
static_assert(offsetof(CEZ2STRParticle, m_cursors) == 0x3D4C);
static_assert(offsetof(CEZ2STRParticle, m_screenX) == 0x3F4C);
static_assert(offsetof(CEZ2STRParticle, m_name) == 0x3F60);
static_assert(offsetof(CEZ2STRParticle, m_texturePrefix) == 0x3F78);
static_assert(offsetof(CEZ2STRParticle, m_endFrame) == 0x3F90);
static_assert(offsetof(CEZ2STRParticle, m_angle) == 0x3FA4);
static_assert(offsetof(CEZ2STRParticle, m_windowId) == 0x3FB8);
static_assert(offsetof(CEZ2STRParticle, m_actorId) == 0x3FD0);
static_assert(offsetof(CEZ2STRParticle, m_lift) == 0x3FE0);
static_assert(offsetof(CEZ2STRParticle, m_flipX) == 0x3FE8);
static_assert(offsetof(CEZ2STRParticle, m_screenShiftY) == 0x3FF0);
static_assert(sizeof(CEZ2STRParticle) == 0x3FF8);
#endif

#endif
