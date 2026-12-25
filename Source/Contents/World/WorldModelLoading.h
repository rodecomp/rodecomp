#ifndef RAGNAROK_SOURCE_CONTENTS_WORLD_WORLDMODELLOADING_H
#define RAGNAROK_SOURCE_CONTENTS_WORLD_WORLDMODELLOADING_H

#include <cstddef>
#include <utility>
#include <vector>
#include <windows.h>
#include "Utility/Math/Vector3d.h"

struct WorldModelRecord;

using DeferredWorldModel = std::pair<float, const WorldModelRecord*>;

extern HANDLE hObject;
extern std::vector<DeferredWorldModel> g_deferredWorldModels;
extern vector3d g_worldLightDirection;
extern vector3d g_worldDiffuse;
extern vector3d g_worldAmbient;
extern vector3d g_worldLoadCenter;

#endif
