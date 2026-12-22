#include "Contents/Models/ModelActor.h"

#include <cstring>
#include <windows.h>

namespace {
  // INLINED
  float Radians(float degrees) {
    return (degrees / 180.0f) * 3.141592f;
  }
}

// OFFSET: 0x00AB59A0
// FUNCTION: fn_17461
C3dActor::C3dActor()
    : position{0.0f, 0.0f, 0.0f}, rotation{0.0f, 0.0f, 0.0f}, scale{0.0f, 0.0f, 0.0f}, offset{0.0f, 0.0f, 0.0f}, dirty(1), oriented{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}, minimum{0.0f, 0.0f, 0.0f}, maximum{0.0f, 0.0f, 0.0f}, enabled(1), renderFrame(0), occlusionEnabled(0),
      occluded(0), alpha(255), commandMode(0), color(0xFFFFFFFFu), playback(MODEL_PLAYBACK_LOOP), speed(0), shade(MODEL_SHADE_UNLIT) {
  this->scale.x = 1.0f;
  this->scale.y = 1.0f;
  this->scale.z = 1.0f;
}

// OFFSET: 0x00AB6420
// FUNCTION: fn_17470
C3dActor::~C3dActor() {
  for (auto it = this->volumes.begin(); it != this->volumes.end(); ++it) {
    delete *it;
    *it = nullptr;
  }

  this->volumes.clear();
}

// OFFSET: 0x00AB5BB0
// FUNCTION: fn_17462
C3dActorV1::C3dActorV1() : root(nullptr), frame(0), animationLength(0), lastTick(0) {
}

// OFFSET: 0x00AB6520
// FUNCTION: fn_47496
C3dActorV1::~C3dActorV1() {
  if (this->root) {
    delete this->root;
    this->root = nullptr;
  }
}

// OFFSET: 0x00AB5C30
// FUNCTION: fn_17463
C3dActorV2::C3dActorV2() : framesPerSecond(0), duration(0), startTick(GetTickCount()) {
}

// OFFSET: 0x00AB6590
// FUNCTION: fn_52355
C3dActorV2::~C3dActorV2() {
  for (auto it = this->roots.begin(); it != this->roots.end(); ++it) {
    delete *it;
    *it = nullptr;
  }

  this->roots.clear();
}

// OFFSET: 0x00AB6E80
// FUNCTION: fn_17478
void C3dActor::Assign(const C3dModelRes&) {
}

// OFFSET: 0x00AB6E90
// FUNCTION: fn_17479
void C3dActorV1::Assign(const C3dModelRes& resource) {
  this->shade = resource.shade;
  this->animationLength = static_cast<const C3dModelResV1&>(resource).animationLength;
  this->root = new C3dNodeV1;
  this->root->model = this;
  this->root->Initialize(*resource.nodes.front());
  this->Animate(0);
  this->UpdateBounds();
}

// OFFSET: 0x00AB6F50
// FUNCTION: fn_17480
void C3dActorV2::Assign(const C3dModelRes& resource) {
  const auto& modern = static_cast<const C3dModelResV2&>(resource);
  this->shade = resource.shade;
  this->framesPerSecond = modern.framesPerSecond;
  this->duration = static_cast<float>(1000 * modern.animationLength) * (1.0f / modern.framesPerSecond);

  auto* roots = &this->roots;
  resource.ForEachRootName([&resource, roots, this](const std::string& name) {
    ModelNode* source = resource.FindNode(name.c_str());
    auto* root = new C3dNodeV2;
    root->model = this;
    root->Initialize(*source);
    roots->push_back(root);
  });

  this->Animate(0);
  this->UpdateBounds();
}

// OFFSET: 0x00ABB890
// FUNCTION: fn_17516
void C3dActor::UpdateMatrix() {
  this->transform.MakeTranslate(this->offset.x, this->offset.y, this->offset.z);
  this->transform.AppendScale(this->scale.x, this->scale.y, this->scale.z);
  this->transform.AppendYRotation(Radians(this->rotation.y));
  this->transform.AppendXRotation(Radians(this->rotation.x));
  this->transform.AppendZRotation(Radians(this->rotation.z));
  this->transform.AppendTranslate(&this->position.x);
  this->inverseTransform.MakeInverse(this->transform);
  this->dirty = 0;
}

// OFFSET: 0x00ABB970
// FUNCTION: fn_17517
void C3dActorV2::UpdateMatrix() {
  std::memcpy(this->transform.values, g_identityMatrix, sizeof(g_identityMatrix));
  this->transform.values[4] = -1.0f;
  this->transform.AppendScale(this->scale.x, this->scale.y, this->scale.z);
  this->transform.AppendYRotation(Radians(this->rotation.y));
  this->transform.AppendXRotation(Radians(this->rotation.x));
  this->transform.AppendZRotation(Radians(this->rotation.z));
  this->transform.AppendTranslate(&this->position.x);
  this->inverseTransform.MakeInverse(this->transform);
  this->dirty = 0;
}

// OFFSET: 0x00AB9650
// FUNCTION: fn_17511
void C3dActor::UpdateBounds() {
}

// OFFSET: 0x00ABBA50
// FUNCTION: fn_17518
void C3dActor::Prepare(const float*, const float*, const float*) {
}

// OFFSET: 0x00ABBA60
// FUNCTION: fn_17519
void C3dActorV1::Prepare(const float* direction, const float* diffuse, const float* ambient) {
  if (this->dirty == 1) {
    this->UpdateMatrix();
  }

  this->root->Prepare(this->transform.values, direction, diffuse, ambient, this->shade);
}

// OFFSET: 0x00ABBAA0
// FUNCTION: fn_17520
void C3dActorV2::Prepare(const float* direction, const float* diffuse, const float* ambient) {
  if (this->dirty == 1) {
    this->UpdateMatrix();
  }

  for (auto it = this->roots.begin(); it != this->roots.end(); ++it) {
    (*it)->Prepare(this->transform.values, direction, diffuse, ambient, this->shade);
  }
}

// OFFSET: 0x00AB9060
// FUNCTION: fn_17503
void C3dActor::Animate(double) {
}

// OFFSET: 0x00AB9070
// FUNCTION: fn_17504
void C3dActorV1::Animate(double frame) {
  this->root->Animate(frame);
  this->dirty = 1;
}

// OFFSET: 0x00AB90A0
// FUNCTION: fn_17505
void C3dActorV2::Animate(double frame) {
  const float selected = static_cast<float>(static_cast<double>(this->framesPerSecond) * frame / 1000.0);

  for (auto it = this->roots.begin(); it != this->roots.end(); ++it) {
    (*it)->Animate(static_cast<double>(selected));
  }

  this->dirty = 1;
}

// OFFSET: 0x00AB9010
// FUNCTION: fn_17501
void C3dActor::SetSpeed(float speed) {
  this->speed = speed;

  if (0.0f != speed) {
    this->speed = speed / 3.0f;
  }
}

// OFFSET: 0x00AB9040
// FUNCTION: fn_17502
void C3dActorV2::SetSpeed(float speed) {
  this->speed = speed;
}

// OFFSET: 0x00AB7850
// FUNCTION: fn_17488
C3dNode* C3dActor::Find(const char*) {
  return nullptr;
}

// OFFSET: 0x00AB7860
// FUNCTION: fn_17489
C3dNode* C3dActorV1::Find(const char* name) {
  return this->root->Find(name);
}

// OFFSET: 0x00AB7870
// FUNCTION: fn_17490
C3dNode* C3dActorV2::Find(const char* name) {
  for (C3dNodeV2* root : this->roots) {
    if (C3dNode* found = root->Find(name)) {
      return found;
    }
  }

  return nullptr;
}

// OFFSET: 0x00AB94D0
// FUNCTION: fn_17510
void C3dActor::CopyVolumes(const std::list<ModelVolume*>& source) {
  for (auto it = source.begin(); it != source.end(); ++it) {
    ModelVolume* volume = new ModelVolume;
    *volume = **it;
    this->volumes.push_back(volume);
  }
}

// INLINED
bool C3dActor::Reversed() const {
  bool result = false;
  if (this->scale.x < 0.0f) {
    result = true;
  }
  result = this->scale.y < 0.0f ? !result : result;

  if (this->scale.z < 0.0f) {
    result = !result;
  }

  return result;
}

// INLINED
void C3dActor::Fade() {
  if (this->occluded == 1) {
    if (this->alpha > 90) {
      this->alpha = static_cast<unsigned char>(this->alpha - 5);
    } else {
      this->occluded = 0;
    }
  } else if (this->alpha < 255) {
    this->alpha = static_cast<unsigned char>(this->alpha + 5);
  }
}

// OFFSET: 0x00AB7920
// FUNCTION: fn_17492
void C3dActor::Update() {
}

// OFFSET: 0x00AB7B40
// FUNCTION: fn_17495
void C3dActor::Draw(const float*, bool) {
}

// OFFSET: 0x00AB7B50
// FUNCTION: fn_17496
void C3dActorV1::Draw(const float* matrix, bool clip) {
  if (this->dirty == 1) {
    this->UpdateMatrix();
  }

  const bool reversed = this->Reversed();
  struct matrix combined;
  combined.Compose(this->transform, *reinterpret_cast<const struct matrix*>(matrix));
  this->root->Draw(combined.values, reversed, clip, this->commandMode);
  if (this->occlusionEnabled == 1) {
    this->root->model->Fade();
  }
}

// OFFSET: 0x00AB7C40
// FUNCTION: fn_17497
void C3dActorV2::Draw(const float* matrix, bool clip) {
  if (this->dirty == 1) {
    this->UpdateMatrix();
  }

  const bool reversed = this->Reversed();
  struct matrix combined;
  combined.Compose(this->transform, *reinterpret_cast<const struct matrix*>(matrix));

  for (auto it = this->roots.begin(); it != this->roots.end(); ++it) {
    (*it)->Draw(combined.values, reversed, clip, this->commandMode);

    if (this->occlusionEnabled == 1) {
      (*it)->model->Fade();
    }
  }
}
