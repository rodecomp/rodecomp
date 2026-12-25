#ifndef RAGNAROK_SOURCE_CONTENTS_MODELS_MODELANIMATION_H
#define RAGNAROK_SOURCE_CONTENTS_MODELS_MODELANIMATION_H

#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"

#include <vector>


class LegacyScaleTrack : public std::vector<ModelScaleKey> {
public:
  using std::vector<ModelScaleKey>::operator=;
  void Read(CFile& file);
  void Clear();
  void Add(int frame, float scaleX, float scaleY, float scaleZ, float x, float y, float z, float angle);
  void Sample(int frame, matrix& output) const;
};

#endif
