#ifndef RAGNAROK_SOURCE_CONTENTS_MODELS_MODELACTOR_H
#define RAGNAROK_SOURCE_CONTENTS_MODELS_MODELACTOR_H

#include "Contents/Models/ModelNode.h"
#include "Contents/Models/ModelSpatial.h"
#include "Utility/Math/Vector3d.h"

enum ModelPlayback : int {
  MODEL_PLAYBACK_ONCE = 1,
  MODEL_PLAYBACK_LOOP = 2,
};

class C3dActor {
public:
  C3dActor();
  virtual ~C3dActor();
  C3dActor(const C3dActor&) = delete;
  C3dActor& operator=(const C3dActor&) = delete;

  virtual void Assign(const C3dModelRes& resource);
  virtual void UpdateMatrix();
  virtual void UpdateBounds();
  virtual void Prepare(const float* direction, const float* diffuse, const float* ambient);
  virtual void Animate(double frame);
  virtual void Update();
  virtual void Draw(const float* matrix, bool clip);
  virtual C3dNode* Find(const char* name);
  virtual void MarkOccluded(const float* ray);
  virtual void SetSpeed(float speed);
  void CopyVolumes(const std::list<ModelVolume*>& source);
  void Fade();
  void DrawBounds(const float* matrix);

  // INLINED
  vector3d GetPosition() const {
    return this->position;
  }

  // INLINED
  void SetPosition(const vector3d& value) {
    this->position = value;
    this->dirty = 1;
  }

  // INLINED
  void SetRotation(const vector3d& value) {
    this->rotation = value;
    this->dirty = 1;
  }

  // INLINED
  void SetScale(const vector3d& value) {
    this->scale = value;
    this->dirty = 1;
  }

  /* 0004 */ vector3d position;
  /* 0010 */ vector3d rotation;
  /* 001C */ vector3d scale;
  /* 0028 */ vector3d offset;
  /* 0034 */ matrix transform;
  /* 0064 */ matrix inverseTransform;
  /* 0094 */ unsigned char dirty;
  /* 0095 */ unsigned char padding_0095[3];
  /* 0098 */ OrientedBounds oriented;
  /* 00D4 */ BoundsCorner corners[8];
  /* 0134 */ float minimum[3];
  /* 0140 */ float maximum[3];
  /* 014C */ unsigned char enabled;
  /* 014D */ unsigned char padding_014D[3];
  /* 0150 */ unsigned renderFrame;
  /* 0154 */ unsigned char occlusionEnabled;
  /* 0155 */ unsigned char occluded;
  /* 0156 */ unsigned char alpha;
  /* 0157 */ unsigned char commandMode;
  /* 0158 */ std::uint32_t color;
  /* 015C */ std::list<ModelVolume*> volumes;
  /* 0164 */ int playback;
  /* 0168 */ float speed;
  /* 016C */ int shade;

protected:
  template <bool Modern>
  void FinishBounds(const BoundingBox& bounds);
  bool Reversed() const;
};

class C3dActorV1 : public C3dActor {
public:
  C3dActorV1();
  ~C3dActorV1() override;
  void Assign(const C3dModelRes& resource) override;
  void UpdateBounds() override;
  void Prepare(const float* direction, const float* diffuse, const float* ambient) override;
  void Animate(double frame) override;
  void Update() override;
  void Draw(const float* matrix, bool clip) override;
  C3dNode* Find(const char* name) override;

  /* 0170 */ C3dNodeV1* root;
  /* 0174 */ int frame;
  /* 0178 */ int animationLength;
  /* 017C */ unsigned lastTick;
};

class C3dActorV2 : public C3dActor {
public:
  C3dActorV2();
  ~C3dActorV2() override;
  void Assign(const C3dModelRes& resource) override;
  void UpdateMatrix() override;
  void UpdateBounds() override;
  void Prepare(const float* direction, const float* diffuse, const float* ambient) override;
  void Animate(double frame) override;
  void Update() override;
  void Draw(const float* matrix, bool clip) override;
  C3dNode* Find(const char* name) override;
  void SetSpeed(float speed) override;

  /* 0170 */ std::list<C3dNodeV2*> roots;
  /* 0178 */ float framesPerSecond;
  /* 017C */ unsigned char padding_017C[4];
  /* 0180 */ double duration;
  /* 0188 */ unsigned startTick;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(C3dActor) == 368);
static_assert(sizeof(C3dActorV1) == 384);
static_assert(sizeof(C3dActorV2) == 400);
#endif

#endif
