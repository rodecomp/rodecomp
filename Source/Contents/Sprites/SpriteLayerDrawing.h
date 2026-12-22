#ifndef RAGNAROK_SOURCE_CONTENTS_SPRITES_SPRITELAYERDRAWING_H
#define RAGNAROK_SOURCE_CONTENTS_SPRITES_SPRITELAYERDRAWING_H

#include "Contents/Actors/RenderObject.h"
#include "Render/Primitives/SpriteQuad.h"
#include "Utility/Math/Vector3d.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <utility>

enum SpriteBlendVariant : char {
  SPRITE_BLEND_CUSTOM_WEAPON = 1,
  SPRITE_BLEND_BODY_HEAD_HIGH_ALPHA_REF = 2,
};

class CActRes;
class CImfRes;
class CPc;
class CSprRes;
struct ActionFrame;
struct SpriteFrameCell;
struct SpriteRleImage;

struct SpriteLayerResources {
  // INLINED
  SpriteLayerResources() : sprite(nullptr), action(nullptr) {
  }

  // INLINED
  SpriteLayerResources(CSprRes* sprite, CActRes* action) : sprite(sprite), action(action) {
  }

  /* 0000 */ CSprRes* sprite;
  /* 0004 */ CActRes* action;
};

struct SpriteLayerCell {
  /* 0000 */ const SpriteRleImage* image;
  /* 0004 */ const SpriteFrameCell* cell;
  /* 0008 */ int offsetY;
  /* 000C */ int offsetX;
};

struct SpriteLayerQuad {
  /* 0000 */ SpriteQuad quad;
  /* 0030 */ const std::uint32_t* palette;
  /* 0034 */ int blend;
};

class SpriteLayerRenderer {
public:
  // INLINED
  explicit SpriteLayerRenderer(CPc* pc) : pc(pc), position{0.0f, 0.0f, 0.0f}, depthScale(1.0f), depthBias(0.0f) {
  }

  ~SpriteLayerRenderer();

  void Render(const float* matrix, int blendMode, char blendVariant);
  void QueueQuad(int layer, const SpriteQuad* quad, const std::uint32_t* palette, int blend);
  void DrawLayerOutlines(std::uint32_t color);
  void DrawRobe(bool drawOnTop);
  int DrawBodyOutline(int layer);
  SpriteLayerCell ResolveCell(
    int layer, const SpriteFrameCell* cell, int cellIndex, CSprRes* sprite, CActRes* action, const ActionFrame* frame,
    const SpriteRleImage* image, int animation, int frameIndex, bool replaced
  );
  __declspec(noinline) std::pair<int, int> GetItemOffset(int layer);
  __declspec(noinline) const std::uint32_t* GetPalette(int layer, CSprRes* sprite, CActRes* action);
  __declspec(noinline) std::pair<bool, SpriteLayerResources> FindLayer(int layer);
  std::pair<bool, std::string> GetLayerSound(int layer, CActRes* action, int sound);
  void DrawLayer(
    int index, int layer, const ActionFrame* frame, SpriteLayerResources resources, int animation, int frameIndex, bool replaced
  );
  void LoadLayers();
  void PrepareLayers();
  bool ShouldDrawCell(
    int layer, const SpriteFrameCell* cell, int cellIndex, SpriteLayerResources resources, const ActionFrame* frame, int animation, int frameIndex
  ) const;
  bool ShouldDrawLayer(int layer) const;
  int ResolveLayer(int index, bool& headDrawn, bool& swapped) const;
  std::pair<bool, const ActionFrame*> FindSyncedFrame(int layer, CActRes* action) const;
  int GetLayerBlend(int layer, std::uint32_t color) const;
  void DrawQueuedLayers();
  void QueueOutline(int layer, float yOffset, float xOffset, const std::uint32_t* palette, const SpriteQuad& quad, SpriteQuad& outline);
  void IncludeLayerBounds(int layer, const float* box);

  /* 0000 */ float matrix[12];
  /* 0030 */ int blendMode;
  /* 0034 */ char blendVariant;
  /* 0038 */ CPc* pc;
  /* 003C */ vector3d position;
  /* 0048 */ float x;
  /* 004C */ float y;
  /* 0050 */ float rhw;
  /* 0054 */ float distanceScale;
  /* 0058 */ float scale;
  /* 005C */ CImfRes* imf;
  /* 0060 */ int layerShift;
  /* 0064 */ int swingX;
  /* 0068 */ int swingY;
  /* 006C */ bool hideHeadLayer;
  /* 006D */ bool hideAccessories;
  /* 0070 */ std::map<int, SpriteLayerResources> layers;
  /* 0078 */ std::map<int, int> layerViews;
  /* 0080 */ RenderBounds bounds;
  /* 0094 */ bool alternateLayerRendering;
  /* 0098 */ std::map<int, SpriteLayerQuad> quads;
  /* 00A0 */ float depthScale;
  /* 00A4 */ float depthBias;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(SpriteLayerQuad) == 0x38);
static_assert(offsetof(SpriteLayerRenderer, pc) == 0x38);
static_assert(offsetof(SpriteLayerRenderer, layers) == 0x70);
static_assert(offsetof(SpriteLayerRenderer, layerViews) == 0x78);
static_assert(offsetof(SpriteLayerRenderer, bounds) == 0x80);
static_assert(offsetof(SpriteLayerRenderer, quads) == 0x98);
static_assert(sizeof(SpriteLayerRenderer) == 0xA8);
#endif

#endif
