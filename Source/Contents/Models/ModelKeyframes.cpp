#include "Contents/Models/ModelAnimation.h"
#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"

#include <vector>

struct ModelVectorKey {
  // INLINED
  ModelVectorKey() {}

  /* 0000 */ int frame;
  /* 0004 */ float x;
  /* 0008 */ float y;
  /* 000C */ float z;
  /* 0010 */ float w;
};

static_assert(sizeof(ModelVectorKey) == 20);

template __declspec(noinline) ModelQuaternionKey* std::allocator<ModelQuaternionKey>::allocate(const std::size_t);

template <>
// OFFSET: 0x0053FDA0
// FUNCTION: fn_01713
constexpr auto std::vector<ModelVectorKey,std::allocator<ModelVectorKey> >::operator=(const vector& _Right) -> vector& {
  if (this != std::addressof(_Right)) {
    _Copy_assign(_Right, std::_Choose_pocca<_Alty>{});
  }

  return *this;
}

template <>
// OFFSET: 0x00542160
// FUNCTION: fn_01743
constexpr void std::vector<ModelQuaternionKey,std::allocator<ModelQuaternionKey> >::_Clear_and_reserve_geometric(const size_type _Newsize) {
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;
  pointer& _Myend = _My_data._Myend;

  if (_Newsize > max_size()) {
    _Xlength();
  }

  const size_type _Newcapacity = _Calculate_growth(_Newsize);

  if (_Myfirst) {
    _Destroy(_Myfirst, _Mylast);
    _Getal().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));

    _Myfirst = nullptr;
    _Mylast = nullptr;
    _Myend = nullptr;
  }

  _Buy_raw(_Newcapacity);
}

struct ModelPositionKeysV2 : std::vector<ModelVectorKey> {
  ModelPositionKeysV2& operator=(const ModelPositionKeysV2& other);
  void Add(int frame, float x, float y, float z);
};

struct ModelQuaternionKeys : std::vector<ModelQuaternionKey> {
  void operator=(const ModelQuaternionKeys& other);
  void Add(int frame, float x, float y, float z, float angle);
};

struct ModelScaleKeysV2 : std::vector<ModelVectorKey> {
  ModelScaleKeysV2& operator=(const ModelScaleKeysV2& other);
  void Add(int frame, float x, float y, float z);
};

// OFFSET: 0x0053FB40
// FUNCTION: fn_01711
ModelQuaternionKey::ModelQuaternionKey() : frame(0), x(0.0f), y(0.0f), z(0.0f), w(1.0f) {
}

// OFFSET: 0x0053FB70
// FUNCTION: fn_52165
ModelPositionKey::ModelPositionKey(int frame, float x, float y, float z) : frame(frame), x(x), y(y), z(z) {
}

// OFFSET: 0x0053FF20
// FUNCTION: fn_01715
void LegacyPositionTrack::Add(int frame, float x, float y, float z) {
  ModelPositionKey positionKey;
  positionKey.frame = frame;
  positionKey.x = x;
  positionKey.y = y;
  positionKey.z = z;
  this->push_back(positionKey);
}

// OFFSET: 0x0053FF80
// FUNCTION: fn_52111
void ModelPositionKeysV2::Add(int frame, float x, float y, float z) {
  ModelVectorKey positionKey;
  positionKey.frame = frame;
  positionKey.x = x;
  positionKey.y = y;
  positionKey.z = z;
  this->push_back(std::move(positionKey));
}

// OFFSET: 0x0053FFE0
// FUNCTION: fn_01716
void LegacyRotationTrack::Add(int frame, float x, float y, float z, float angle) {
  const float halfAngle = angle * 0.5f;
  const float sine = ClientSin(halfAngle);
  ModelRotationKey key;
  key.frame = frame;
  key.x = sine * x;
  key.y = sine * y;
  key.z = sine * z;
  key.w = ClientCos(halfAngle);
  this->push_back(std::move(key));
}

// OFFSET: 0x00540080
// FUNCTION: fn_48679
void ModelQuaternionKeys::Add(int frame, float x, float y, float z, float angle) {
  const float halfAngle = angle * 0.5f;
  const float sine = ClientSin(halfAngle);
  ModelQuaternionKey key;
  key.frame = frame;
  key.x = sine * x;
  key.y = sine * y;
  key.z = sine * z;
  key.w = ClientCos(halfAngle);
  this->push_back(std::move(key));
}

// OFFSET: 0x00540120
// FUNCTION: fn_01717
void LegacyScaleTrack::Add(int frame, float scaleX, float scaleY, float scaleZ, float x, float y, float z, float angle) {
  const float halfAngle = angle * 0.5f;
  const float sine = ClientSin(halfAngle);
  ModelScaleKey key;
  key.frame = frame;
  key.scaleX = scaleX;
  key.scaleY = scaleY;
  key.scaleZ = scaleZ;
  key.x = sine * x;
  key.y = sine * y;
  key.z = sine * z;
  key.w = ClientCos(halfAngle);
  this->push_back(key);
}

// OFFSET: 0x005402A0
// FUNCTION: fn_52112
void ModelKeyList3::Add(ModelRotationKey& key) {
  this->emplace_back(key);
}

// OFFSET: 0x005401E0
// FUNCTION: fn_52169
void ModelScaleKeysV2::Add(int frame, float x, float y, float z) {
  ModelVectorKey key;
  key.frame = frame;
  key.x = x;
  key.y = y;
  key.z = z;
  this->push_back(key);
}

// OFFSET: 0x005402D0
// FUNCTION: fn_01718
ModelPositionKeysV2& ModelPositionKeysV2::operator=(const ModelPositionKeysV2& other) {
  return static_cast<ModelPositionKeysV2&>(std::vector<ModelVectorKey>::operator=(other));
}

// OFFSET: 0x005402E0
// FUNCTION: fn_01719
void ModelQuaternionKeys::operator=(const ModelQuaternionKeys& other) {
  this->clear();
  std::vector<ModelQuaternionKey>::operator=(other);
}

// OFFSET: 0x00540360
// FUNCTION: fn_01720
ModelScaleKeysV2& ModelScaleKeysV2::operator=(const ModelScaleKeysV2& other) {
  return static_cast<ModelScaleKeysV2&>(std::vector<ModelVectorKey>::operator=(other));
}
