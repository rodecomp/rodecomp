#ifndef RAGNAROK_SOURCE_CONTENTS_ACTORS_RENDEROBJECT_H
#define RAGNAROK_SOURCE_CONTENTS_ACTORS_RENDEROBJECT_H

#include "Contents/Actors/GameObject.h"
#include "Contents/Actors/RenderObjectState.h"
#include "Utility/Math/Vector3d.h"

#include <windows.h>
#include <timeapi.h>

#include <cstddef>

struct SpriteColor;
struct SpriteFrameCell;
struct SpriteQuad;
struct SpriteRleImage;
struct tagRECT;

struct RenderBounds {
  /* 0000 */ float left;
  /* 0004 */ float top;
  /* 0008 */ float right;
  /* 000C */ float bottom;
  /* 0010 */ float offset;

  void Set(float left, float top, float right, float bottom, float offset);
  void Include(const float* box);
};

class CRenderObject : public CGameObject {
public:
  CRenderObject();
  ~CRenderObject() override;
  void Reset();
  bool OnProcess() override;
  void SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) override;
  void Render(int argument) override;

  virtual void SetRenderInfo(const float* bounds, float x, float y);

  virtual void SetTlvert(float x, float y);
  virtual void SetAction(unsigned animation, int motion, int repeat);
  virtual void ProcessMotion();
  virtual bool PrepareSprite(
    int layer, int index, float distanceScale, const SpriteFrameCell& cell, float x, float y, const float* position, float scale,
    float* bottomRhw, float* topRhw, const SpriteRleImage* image, SpriteQuad* quad, tagRECT* box, std::uint32_t* color, int offsetX, int offsetY,
    bool behind
  );
  virtual void RenderBlur(
    const SpriteFrameCell* cell, const tagRECT* box, float shiftX, float bottomRhw, float topRhw, const std::uint32_t* palette,
    const SpriteRleImage* image, float scale, short hover
  );
  virtual void RenderAura(
    SpriteQuad* quad, const SpriteFrameCell* cell, const tagRECT* box, float shiftX, float bottomRhw, float topRhw,
    const std::uint32_t* palette, const SpriteRleImage* image, int blend, short hover
  );
  virtual void ApplySpriteJitter(SpriteQuad* quad, const tagRECT* box, float shiftX, int first, int second);
  // INLINED
  virtual std::uint32_t GetStateFlags() {
    return 0;
  }
  bool EffectVisible() const;
  float Heading(float x, float z, float targetX, float targetZ);
  void Face(float x, float z);
  float CalcDist(float x, float z) const;
  float CalcDist(float x, float y, float z) const;
  bool GetTargetPos(std::uint32_t targetAid, vector3d& targetPos) const;
  vector3d GetVelocityTo(vector3d to, float speed) const;
  void UpdateTlvertex(const float* matrix);
  __declspec(noinline) void SetAnimationSpeed(float speed);
  void SetActionSpeed(float speed);
  float GetMotionActionSpeed(unsigned animation) const;
  float GetScaledActionSpeed(unsigned animation, float scale) const;
  CSprRes* GetSequenceSpriteOverride(int type, int layer);
  CActRes* GetSequenceActionOverride(int type, int layer);
  void DrawSprite(int argument, bool seasonal, float offset);
  void DrawShadow(int argument, float scale);
  void DrawQuad(const SpriteQuad& quad, const std::uint32_t* palette, int blend, float offsetX, float offsetY, int depthOffset);
  void DrawFlippedQuad(SpriteQuad& quad, const std::uint32_t* palette, int blend, float x, float y, int depthOffset);
  void DrawStatusOverlays(SpriteQuad quad, const std::uint32_t* palette);
  void DrawTintedQuad(SpriteQuad& quad, short red, short green, short blue, const std::uint32_t* palette);
  void SendValueMessage(int value, CGameObject* target);
  void SetActionName(const char* name);
  void SetSpriteName(const char* name);
  void SetColor(int alpha, int red, int green, int blue);
  void ModifyArgb(int alpha, int red, int green, int blue);
  void SetSequenceDeadline(std::uint32_t duration);
  __declspec(noinline) void SetSequenceInterval(unsigned char interval);
  CSprRes* GetSprite();
  // OFFSET: 0x00CAD9A0
  // FUNCTION: fn_21056
  float GetElapsedFrames() {
    return static_cast<float>(static_cast<double>(timeGetTime() - this->render.motionStartTime) / 24.0);
  }
  void SetAnimationSequence(
    int animation0, int frame0, int animation1, int frame1, int animation2, int frame2, int animation3, int frame3, int animation4, int frame4,
    int timed, std::uint32_t duration, int loop
  );
  int HoverHeight();
  void ScaleByPulse(float& scale) const;
  void ApplySpinAngle(float& angle) const;
  void ApplyStretch(float& top, float& bottom, float& left, float& right) const;
  void UpdateDirectionalAnimation();
  void ConvertPaletteToGray(class CPaletteRes* palette);
  void ScaleByFadePulse(float& scale) const;
  __declspec(noinline) void DrawPulseOutline(
    const SpriteFrameCell& cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
    const std::uint32_t* palette, const SpriteRleImage* image, std::uint32_t color
  );
  void DrawSpriteEffects(
    SpriteQuad* quad, const SpriteFrameCell* cell, const tagRECT* box, float offset, float bottomRhw, float topRhw,
    const std::uint32_t* palette, const SpriteRleImage* image, int* blend, std::uint32_t color
  );
  void ApplySwing(int mode, int& x, int& y, int& outX, int& outY) const;
  void SetInstantValue(int key, std::int64_t value);
  int GetInstant(int key) const;
  const char* GetActName();
  const char* GetSpriteName();
  __declspec(noinline) CActRes* GetActRes();
  void SetFrameSequence(
    int animation, int firstFrame, int lastFrame, int finishAnimation, int finishFrame, int timed, std::uint32_t duration, int loop
  );
  void PlayFrameSounds();

  /* 0010 */ RenderPlacement placement;
  /* 001C */ std::string objectName;
  /* 0034 */ RenderObjectState render;
  /* 0118 */ CInstantVar instant;
  /* 0124 */ std::uint32_t blendFlags;
  /* 0128 */ RenderHover hover;
};

extern int g_pickInvert;
extern int g_pickModifierKey;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RenderBounds) == 0x14);
static_assert(sizeof(CRenderObject) == 0x138);
static_assert(offsetof(CRenderObject, render) == 0x0034);
#endif

#endif
