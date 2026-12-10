#ifndef RAGNAROK_SOURCE_CONTENTS_MODELS_MODELNODE_H
#define RAGNAROK_SOURCE_CONTENTS_MODELS_MODELNODE_H

#include "Contents/Models/ModelAnimation.h"
#include "Contents/Models/ModelRendering.h"

#include <array>

enum ModelShade : int {
  MODEL_SHADE_UNLIT = 0,
  MODEL_SHADE_FLAT = 1,
  MODEL_SHADE_SMOOTH = 2,
};

class C3dActor;

struct ModelTextureTransform {
  // INLINED
  ModelTextureTransform() {
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 1.0f;
    values[3] = 1.0f;
    values[4] = 0.0f;
  }
  /* 0000 */ float values[5];
};

class ModelTextureTransformTrack : public std::map<int, ModelTextureTransform> {
public:
  // OFFSET: 0x00AB62A0
  // FUNCTION: fn_48622
  ~ModelTextureTransformTrack() = default;
};

class C3dNode {
public:
  C3dNode();
  virtual ~C3dNode();
  C3dNode(const C3dNode&) = delete;
  C3dNode& operator=(const C3dNode&) = delete;

  virtual void Initialize(const ModelNode& resource);
  virtual void Animate(double frame);
  virtual void Draw(const float* matrix, unsigned char reversed, bool clip, unsigned char commandMode);
  C3dNode* Find(const char* name);
  void OverrideColors();
  void Prepare(const float* matrix, const float* direction, const float* diffuse, const float* ambient, int shade);
  void SampleGroundColors(const class CRenderer* renderer, const float* matrix, const class GroundGeometry& ground);
  void AccumulateBounds(float* bounds, const matrix& parent);

  /* 0004 */ std::string name;
  /* 001C */ C3dActor* model;
  /* 0020 */ C3dNode* parent;
  /* 0024 */ std::list<C3dNode*> children;
  /* 002C */ ModelMesh* mesh;
  /* 0030 */ matrix transform;
  /* 0060 */ std::vector<CTexture*> textures;
  /* 006C */ float alpha;
  /* 0070 */ std::vector<ModelFaceState> faceState;
  /* 007C */ std::vector<int> faceValues;
  /* 0088 */ unsigned char overrideColors;
};

class C3dNodeV1 : public C3dNode {
public:
  __declspec(noinline) C3dNodeV1();
  ~C3dNodeV1() override;
  void Initialize(const ModelNode& resource) override;
  void Animate(double frame) override;
  void Draw(const float* matrix, unsigned char reversed, bool clip, unsigned char commandMode) override;

  /* 008C */ LegacyScaleTrack scaleKeys;
  /* 0098 */ LegacyRotationTrack rotationKeys;
  /* 00A4 */ LegacyPositionTrack positionKeys;
};

class C3dNodeV2 : public C3dNode {
public:
  __declspec(noinline) C3dNodeV2();
  ~C3dNodeV2() override;
  void Initialize(const ModelNode& resource) override;
  void Animate(double frame) override;
  void Draw(const float* matrix, unsigned char reversed, bool clip, unsigned char commandMode) override;

  /* 008C */ matrix resourceTransform;
  /* 00BC */ matrix localTransform;
  /* 00EC */ ModelScaleTrack scaleKeys;
  /* 00F8 */ ModelRotationTrack rotationKeys;
  /* 0104 */ ModelPositionTrack positionKeys;
  /* 0110 */ std::map<int, ModelTextureChannels> textureKeys;
  /* 0118 */ ModelTextureTransformTrack textureTransforms;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(C3dNode) == 140);
static_assert(sizeof(C3dNodeV1) == 176);
static_assert(sizeof(C3dNodeV2) == 288);
static_assert(sizeof(ModelTextureTransform) == 20);
static_assert(offsetof(C3dNode, mesh) == 0x2C);
static_assert(offsetof(C3dNode, transform) == 0x30);
static_assert(offsetof(C3dNode, faceState) == 0x70);
static_assert(offsetof(C3dNodeV1, scaleKeys) == 0x8C);
static_assert(offsetof(C3dNodeV2, resourceTransform) == 0x8C);
static_assert(offsetof(C3dNodeV2, textureTransforms) == 0x118);
#endif

#endif
