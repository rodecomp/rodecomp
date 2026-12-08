#include "Contents/Models/ModelAnimation.h"
#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"

#include <vector>

struct ModelVectorKey {
  /* 0000 */ int frame;
  /* 0004 */ float value[4];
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
};

struct ModelQuaternionKeys : std::vector<ModelQuaternionKey> {
  void operator=(const ModelQuaternionKeys& other);
  void Add(int frame, float x, float y, float z, float angle);
};

struct ModelScaleKeysV2 : std::vector<ModelVectorKey> {
  ModelScaleKeysV2& operator=(const ModelScaleKeysV2& other);
};

// OFFSET: 0x0053FB40
// FUNCTION: fn_01711
ModelQuaternionKey::ModelQuaternionKey() : frame(0), rotation{0.0f, 0.0f, 0.0f, 1.0f} {
}

// OFFSET: 0x0053FF20
// FUNCTION: fn_01715
__declspec(safebuffers) void LegacyPositionTrack::Add(int frame, float x, float y, float z) {
  ModelPositionKey key;
  key.frame = frame;
  key.position[0] = x;
  key.position[1] = y;
  key.position[2] = z;
  this->push_back(key);
}

// OFFSET: 0x0053FFE0
// FUNCTION: fn_01716
__declspec(safebuffers) void LegacyRotationTrack::Add(int frame, float x, float y, float z, float angle) {
  angle *= 0.5f;
  const float sine = ClientSin(angle);
  ModelRotationKey key;
  key.frame = frame;
  key.rotation[0] = sine * x;
  key.rotation[1] = sine * y;
  key.rotation[2] = sine * z;
  key.rotation[3] = ClientCos(angle);
  this->push_back(std::move(key));
}

// OFFSET: 0x00540080
// FUNCTION: fn_48679
__declspec(safebuffers) void ModelQuaternionKeys::Add(int frame, float x, float y, float z, float angle) {
  angle *= 0.5f;
  const float sine = ClientSin(angle);
  ModelQuaternionKey key;
  key.frame = frame;
  key.rotation[0] = sine * x;
  key.rotation[1] = sine * y;
  key.rotation[2] = sine * z;
  key.rotation[3] = ClientCos(angle);
  this->push_back(std::move(key));
}

// OFFSET: 0x00540120
// FUNCTION: fn_01717
__declspec(safebuffers) void LegacyScaleTrack::Add(int frame, float scaleX, float scaleY, float scaleZ, float x, float y, float z, float angle) {
  angle *= 0.5f;
  const float sine = ClientSin(angle);
  ModelScaleKey key;
  key.frame = frame;
  key.scale[0] = scaleX;
  key.scale[1] = scaleY;
  key.scale[2] = scaleZ;
  key.rotation[0] = sine * x;
  key.rotation[1] = sine * y;
  key.rotation[2] = sine * z;
  key.rotation[3] = ClientCos(angle);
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
