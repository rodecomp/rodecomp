#ifndef RAGNAROK_SOURCE_RESOURCE_MODELS_MODELRESOURCE_H
#define RAGNAROK_SOURCE_RESOURCE_MODELS_MODELRESOURCE_H

#include "Resource/Models/ModelMesh.h"
#include "Resource/Resource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/Vector3d.h"

#include <cstring>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <string>

class ResourceBytes;
class TextureCache;
struct ResourceByteReader;
class CFile;
class C3dModelRes;
struct ModelTextureTransform;

struct ModelPositionKey {
  // INLINED
  ModelPositionKey() {}
  ModelPositionKey(int frame, float x, float y, float z);

  void Lerp(float amount, const ModelPositionKey& a, const ModelPositionKey& b);

  /* 0000 */ int frame;
  /* 0004 */ float x;
  /* 0008 */ float y;
  /* 000C */ float z;
};

struct ModelScaleKey {
  ModelScaleKey& operator=(const ModelScaleKey& other) {
    std::memcpy(this, &other, sizeof(*this));
    return *this;
  }

  void Interpolate(float amount, const ModelScaleKey& first, const ModelScaleKey& second, int spins);
  /* 0000 */ int frame;
  /* 0004 */ float scaleX;
  /* 0008 */ float scaleY;
  /* 000C */ float scaleZ;
  /* 0010 */ float x;
  /* 0014 */ float y;
  /* 0018 */ float z;
  /* 001C */ float w;
};

struct ModelQuaternionKey {
  /* 0000 */ int frame;
  /* 0004 */ float x;
  /* 0008 */ float y;
  /* 000C */ float z;
  /* 0010 */ float w;

  ModelQuaternionKey();
};

static_assert(sizeof(ModelQuaternionKey) == 20);
struct ModelRotationKey {
  // INLINED
  ModelRotationKey() {}
  // OFFSET: 0x0053FB00
  // FUNCTION: fn_52386
  ModelRotationKey(int frame, float x, float y, float z, float w) : frame(frame), x(x), y(y), z(z), w(w) {}
  ModelRotationKey& operator=(const ModelQuaternionKey& key) {
    std::memcpy(this, &key, sizeof(*this));
    return *this;
  }

  void Lerp(float amount, const ModelRotationKey& a, const ModelRotationKey& b);
  void Slerp(float amount, ModelRotationKey& a, ModelRotationKey& b, int spins);
  void Interpolate(float amount, const ModelRotationKey& first, const ModelRotationKey& second, int spins);
  /* 0000 */ int frame;
  /* 0004 */ float x;
  /* 0008 */ float y;
  /* 000C */ float z;
  /* 0010 */ float w;
};

struct ModelTextureKey {
  ModelTextureKey& operator=(const ModelTextureKey& other) {
    std::memcpy(this, &other, sizeof(*this));
    return *this;
  }
  /* 0000 */ int frame;
  /* 0004 */ float value;
};

class CFile;

template <>
// OFFSET: 0x00755BA0
// FUNCTION: fn_49423
inline std::map<int, std::vector<ModelTextureKey>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

struct ModelTextureChannels {
  ~ModelTextureChannels();
  void Sample(float frame, ModelTextureTransform& output);
  void Read(CFile& file);
  void Write(CFile& file);
  void Add(int channel, int frame, float value);
  void Clear();

  /* 0000 */ std::map<int, std::vector<ModelTextureKey>> channels;
};

// OFFSET: 0x00756CF0
// FUNCTION: fn_49187
inline ModelTextureChannels::~ModelTextureChannels() {
}

class LegacyPositionTrack : public std::vector<ModelPositionKey> {
public:
  using std::vector<ModelPositionKey>::operator=;
  // OFFSET: 0x00756B60
  // FUNCTION: fn_48923
  ~LegacyPositionTrack() = default;
  LegacyPositionTrack() = default;
  LegacyPositionTrack(const LegacyPositionTrack&) = default;
  LegacyPositionTrack(LegacyPositionTrack&&) = default;
  LegacyPositionTrack& operator=(const LegacyPositionTrack&) = default;
  LegacyPositionTrack& operator=(LegacyPositionTrack&&) = default;
  void Add(int frame, float x, float y, float z);
  void Read(CFile& file);
  void Clear();
  void Sample(int frame, matrix& output) const;
};

class LegacyRotationTrack : public std::vector<ModelRotationKey> {
public:
  using std::vector<ModelRotationKey>::operator=;
  void Add(int frame, float x, float y, float z, float angle);
  void Read(CFile& file);
  void Clear();
  void Sample(int frame, matrix& output) const;
};

class ModelScaleTrack : public std::vector<ModelRotationKey> {
public:
  using std::vector<ModelRotationKey>::operator=;
  void Read(CFile& file);
  void Write(CFile& file);
  void Sample(float frame, matrix& output) const;
};

class ModelPositionTrack : public std::vector<ModelRotationKey> {
public:
  using std::vector<ModelRotationKey>::operator=;
  void Read(CFile& file);
  void Write(CFile& file);
  void Sample(float frame, const matrix& base, matrix& output) const;
};

class ModelRotationTrack : public std::vector<ModelRotationKey> {
public:
  using std::vector<ModelRotationKey>::operator=;
  void Add(ModelRotationKey& key);
  void Read(CFile& file);
  void Write(CFile& file);
  void Sample(float frame, const matrix& base, matrix& output) const;
};

static_assert(sizeof(ModelTextureKey) == 8);
struct ModelVolume {
  /* 0000 */ ZeroVector3d size;
  /* 000C */ ZeroVector3d position;
  /* 0018 */ ZeroVector3d rotation;
  /* 0024 */ ZeroVector3d corners[8];
  /* 0084 */ matrix transform;
  /* 00B4 */ matrix inverseTransform;
  /* 00E4 */ int flag;
};

class ModelNode {
public:
  ModelNode();
  virtual ~ModelNode();
  ModelNode(const ModelNode&) = delete;
  ModelNode& operator=(const ModelNode&) = delete;
  /* 0004 */ std::string name;
  /* 001C */ std::string parentName;
  /* 0034 */ C3dModelRes* model;
  /* 0038 */ ModelNode* parent;
  /* 003C */ std::list<ModelNode*> children;
  /* 0044 */ std::vector<class CTexture*> textures;
  /* 0050 */ ModelMesh* mesh;
  /* 0054 */ unsigned char alpha;
};

class ModelNodeV1 : public ModelNode {
public:
  ModelNodeV1();
  ~ModelNodeV1() override;
  /* 0058 */ float position[3];
  /* 0064 */ float axis[3];
  /* 0070 */ float angle;
  /* 0074 */ float scale[3];
  /* 0080 */ LegacyPositionTrack legacyPositionKeys;
  /* 008C */ LegacyRotationTrack rotationKeys;
};

class ModelNodeV2 : public ModelNode {
public:
  ModelNodeV2();
  ~ModelNodeV2() override;
  /* 0058 */ float transform[12];
  /* 0088 */ ModelScaleTrack scaleKeys;
  /* 0094 */ ModelRotationTrack rotationKeys;
  /* 00A0 */ ModelPositionTrack positionKeys;
  /* 00AC */ std::map<int, ModelTextureChannels> textureKeys;
};

// INLINED
inline ModelNodeV2::ModelNodeV2() = default;
class C3dModelRes : public CRes {
  friend class ModelNode;

public:
  C3dModelRes();
  // OFFSET: 0x007567B0
  // FUNCTION: fn_07995
  ~C3dModelRes() override = default;
  bool Load(const char* name) override;
  void Unload() override;
  ModelNode* FindNode(const char* name) const;
  void ForEachRootName(std::function<void(const std::string&)> callback) const;
  void RegisterMovies(vector3d position) const;
  /* 0110 */ int major;
  /* 0114 */ std::list<ModelNode*> nodes;
  /* 011C */ std::list<std::string> rootNames;
  /* 0124 */ std::map<std::string, ModelMesh*> meshes;
  /* 012C */ std::list<ModelVolume*> volumes;
  /* 0134 */ std::string sourceName;
  /* 014C */ int shade;
  /* 0150 */ unsigned char alpha;
  /* 0154 */ std::list<std::string> movieNames;
};

class C3dModelResV1 : public C3dModelRes {
public:
  C3dModelResV1();
  C3dModelResV1(const char* extension, const char* prefix);
  ~C3dModelResV1() override;
  C3dModelResV1* Create() override;
  bool Load(const char* name) override;
  int animationLength;
};

class C3dModelResV2 : public C3dModelRes {
public:
  C3dModelResV2();
  C3dModelResV2(const char* extension, const char* prefix);
  ~C3dModelResV2() override;
  C3dModelResV2* Create() override;
  bool Load(const char* name) override;
  float framesPerSecond;
  int animationLength;

private:
  void ReadVersion(CFile& input, unsigned minor);
  void ReadVersion1(CFile& input);
  void ReadVersion2(CFile& input);
  void ReadVersion3(CFile& input);
};

static_assert(sizeof(ModelPositionKey) == 16);
static_assert(sizeof(ModelScaleKey) == 32);
static_assert(sizeof(ModelRotationKey) == 20);
static_assert(sizeof(ModelVolume) == 232);
#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ModelNode) == 0x58);
static_assert(sizeof(ModelNodeV1) == 0x98);
static_assert(sizeof(ModelNodeV2) == 0xB4);
#endif

#endif
