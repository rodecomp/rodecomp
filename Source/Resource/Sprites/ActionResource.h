#ifndef RAGNAROK_SOURCE_RESOURCE_SPRITES_ACTIONRESOURCE_H
#define RAGNAROK_SOURCE_RESOURCE_SPRITES_ACTIONRESOURCE_H

#include "Render/Textures/SpritePixels.h"
#include "Resource/Resource.h"

#include <cstddef>
#include <string>
#include <vector>
#include <windows.h>

class ResourceBytes;
class ResourceMgr;

struct ActionAnchor {
  /* 0000 */ std::int32_t x;
  /* 0004 */ std::int32_t y;
  /* 0008 */ std::int32_t attachmentId;
};

struct ActionFrame {
  /* 0000 */ RECT range1;
  /* 0010 */ RECT range2;
  /* 0020 */ std::vector<SpriteFrameCell> cells;
  /* 002C */ int cellCount;
  /* 0030 */ int sound;
  /* 0034 */ std::vector<ActionAnchor> anchors;
  /* 0040 */ int anchorCount;

  // OFFSET: 0x00746150
  // FUNCTION: fn_07769
  ActionFrame() noexcept = default;
  void InitializeCells(unsigned cellCount);
  const SpriteFrameCell& Cell(unsigned index) const;
  // INLINED
  unsigned CellCount() const {
    return this->cells.size();
  }
};

struct ActionAnimation {
  /* 0000 */ std::vector<ActionFrame> frames;

  const ActionFrame& Frame(unsigned frame) const;
};

class CActRes : public CRes {
public:
  CActRes();
  CActRes(const char* extension, const char* prefix);
  ~CActRes() override;
  CActRes* Create() override;
  bool Load(const char* name) override;
  void Unload() override;
  void InitializeAnimations(unsigned animationCount);
  void ReCalcClipXY(SpriteFrameCell* cell, int width, int height, int doubleWidth, int doubleHeight);
  const ActionAnimation& Animation(unsigned index) const;
  const ActionFrame& Frame(unsigned animation, unsigned frame) const;
  unsigned FrameCount(unsigned animation) const;
  // INLINED
  unsigned AnimationCount() const {
    return this->animations.size();
  }
  float Speed(unsigned index) const;
  const char* Sound(unsigned index) const;
  /* 0110 */ std::vector<ActionAnimation> animations;
  /* 011C */ int maximumCells;
  /* 0120 */ std::vector<std::string> sounds;
  /* 012C */ std::vector<float> speeds;
};

static_assert(sizeof(ActionAnchor) == 12);
#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ActionFrame) == 68);
static_assert(sizeof(ActionAnimation) == 12);
static_assert(sizeof(CActRes) == 312);
static_assert(offsetof(ActionAnchor, y) == 0x0004);
static_assert(offsetof(ActionAnchor, attachmentId) == 0x0008);
static_assert(offsetof(ActionFrame, cells) == 0x0020);
static_assert(offsetof(ActionFrame, cellCount) == 0x002C);
static_assert(offsetof(ActionFrame, sound) == 0x0030);
static_assert(offsetof(ActionFrame, anchors) == 0x0034);
static_assert(offsetof(ActionFrame, anchorCount) == 0x0040);
static_assert(offsetof(CActRes, animations) == 0x0110);
static_assert(offsetof(CActRes, maximumCells) == 0x011C);
static_assert(offsetof(CActRes, sounds) == 0x0120);
static_assert(offsetof(CActRes, speeds) == 0x012C);
#endif

#endif
