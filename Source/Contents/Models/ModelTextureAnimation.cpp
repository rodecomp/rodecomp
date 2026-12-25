#include "Contents/Models/ModelAnimation.h"
#include "Contents/Models/ModelNode.h"
#include "File/File.h"

// OFFSET: 0x00540240
// FUNCTION: fn_52173
void ModelTextureChannels::Add(int channel, int frame, float value) {
  std::vector<ModelTextureKey>& keys = this->channels[channel];
  ModelTextureKey key;
  key.frame = static_cast<int>(static_cast<float>(frame));
  key.value = value;
  keys.push_back(key);
}

// OFFSET: 0x00540EA0
// FUNCTION: fn_01727
void ModelTextureChannels::Sample(float frame, ModelTextureTransform& output) {
  float* targets[5];
  targets[0] = &output.values[0];
  for (int i = 0; i < 4; ++i) {
    targets[i + 1] = &output.values[i + 1];
  }

  for (int channel = 0; channel < 5; ++channel) {
    if (this->channels.find(channel) == this->channels.end()) {
      continue;
    }

    std::vector<ModelTextureKey>& keys = this->channels[channel];
    unsigned next = 1;
    if (frame >= static_cast<float>(keys.back().frame)) {
      *targets[channel] = keys.back().value;
    } else {
      const unsigned count = keys.size();
      for (; next < count; ++next) {
        if (frame < static_cast<float>(keys[next].frame)) {
          break;
        }
      }

      const int previous = keys[next - 1].frame;
      const float amount = (frame - static_cast<float>(previous)) / static_cast<float>(keys[next].frame - previous);
      *targets[channel] = (1.0f - amount) * keys[next - 1].value + amount * keys[next].value;
    }
  }
}

// OFFSET: 0x005410D0
// FUNCTION: fn_52175
void LegacyPositionTrack::Read(CFile& file) {
  int count;
  file.Read(&count, sizeof(count));
  for (int i = 0; i < count; ++i) {
    ModelRotationKey input;
    file.Read(&input, sizeof(input));
    ModelPositionKey key;
    key.frame = input.frame;
    key.x = input.x;
    key.y = input.y;
    key.z = input.z;
    this->push_back(key);
  }
}

// OFFSET: 0x00541160
// FUNCTION: fn_01728
void ModelPositionTrack::Read(CFile& file) {
  int serializedKeyCount = 0;
  file.Read(&serializedKeyCount, sizeof(serializedKeyCount));
  for (int i = 0; i < serializedKeyCount; ++i) {
    ModelRotationKey rotationKey;
    file.Read(&rotationKey, sizeof(rotationKey));
    this->push_back(rotationKey);
  }
}

// OFFSET: 0x005411E0
// FUNCTION: fn_01729
void LegacyRotationTrack::Read(CFile& file) {
  int count;
  file.Read(&count, sizeof(count));
  for (int i = 0; i < count; ++i) {
    ModelRotationKey key;
    file.Read(&key, sizeof(key));
    this->push_back(std::move(key));
  }
}

// OFFSET: 0x00541250
// FUNCTION: fn_01730
void ModelRotationTrack::Read(CFile& file) {
  int count = 0;
  file.Read(&count, sizeof(count));
  for (int i = 0; i < count; ++i) {
    ModelRotationKey key{0, 0.0f, 0.0f, 0.0f, 1.0f};
    file.Read(&key, sizeof(key));
    this->emplace_back(key);
  }
}

// OFFSET: 0x005412E0
// FUNCTION: fn_52177
void LegacyScaleTrack::Read(CFile& file) {
  int count;
  file.Read(&count, sizeof(count));
  for (int i = 0; i < count; ++i) {
    ModelScaleKey key;
    file.Read(&key, sizeof(key));
    this->push_back(key);
  }
}

// OFFSET: 0x00541350
// FUNCTION: fn_01731
void ModelScaleTrack::Read(CFile& file) {
  int serializedKeyCount = 0;
  file.Read(&serializedKeyCount, sizeof(serializedKeyCount));
  for (int i = 0; i < serializedKeyCount; ++i) {
    ModelRotationKey rotationKey;
    file.Read(&rotationKey, sizeof(rotationKey));
    this->push_back(rotationKey);
  }
}

// OFFSET: 0x005413D0
// FUNCTION: fn_01732
void ModelTextureChannels::Read(CFile& file) {
  int count = 0;
  file.Read(&count, sizeof(count));
  for (int i = 0; i < count; ++i) {
    int id = 0;
    file.Read(&id, sizeof(id));
    int keyCount = 0;
    file.Read(&keyCount, sizeof(keyCount));
    for (int k = 0; k < keyCount; ++k) {
      ModelTextureKey key;
      file.Read(&key, sizeof(key));
      this->channels[id].push_back(key);
    }
  }
}

// OFFSET: 0x00541580
// FUNCTION: fn_52387
void LegacyPositionTrack::Clear() {
  if (!this->empty()) {
    this->clear();
  }
}

// OFFSET: 0x005415A0
// FUNCTION: fn_52388
void LegacyRotationTrack::Clear() {
  if (!this->empty()) {
    this->clear();
  }
}

// OFFSET: 0x005415C0
// FUNCTION: fn_52389
void LegacyScaleTrack::Clear() {
  if (!this->empty()) {
    this->clear();
  }
}

// OFFSET: 0x005415E0
// FUNCTION: fn_52390
void ModelTextureChannels::Clear() {
  this->channels.clear();
}

// OFFSET: 0x00541610
// FUNCTION: fn_51907
void ModelPositionTrack::Write(CFile& file) {
  int count = static_cast<int>(this->size());
  file.Write(&count, sizeof(count));
  for (unsigned i = 0; i < this->size(); ++i) {
    file.Write(&(*this)[i], sizeof(ModelRotationKey));
  }
}

// OFFSET: 0x005416A0
// FUNCTION: fn_51909
void ModelRotationTrack::Write(CFile& file) {
  int count = static_cast<int>(this->size());
  file.Write(&count, sizeof(count));
  for (unsigned i = 0; i < this->size(); ++i) {
    file.Write(&(*this)[i], sizeof(ModelRotationKey));
  }
}

// OFFSET: 0x00541730
// FUNCTION: fn_51911
void ModelScaleTrack::Write(CFile& file) {
  int count = static_cast<int>(this->size());
  file.Write(&count, sizeof(count));
  for (unsigned i = 0; i < this->size(); ++i) {
    file.Write(&(*this)[i], sizeof(ModelRotationKey));
  }
}

// OFFSET: 0x005417C0
// FUNCTION: fn_51401
void ModelTextureChannels::Write(CFile& file) {
  int channelCount = static_cast<int>(this->channels.size());
  file.Write(&channelCount, sizeof(channelCount));
  for (auto it = this->channels.begin(); it != this->channels.end(); ++it) {
    file.Write(&it->first, sizeof(it->first));
    int keyCount = static_cast<int>(it->second.size());
    file.Write(&keyCount, sizeof(keyCount));
    file.Write(it->second.data(), keyCount * sizeof(ModelTextureKey));
  }
}
