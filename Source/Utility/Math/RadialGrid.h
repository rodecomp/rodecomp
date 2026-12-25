#ifndef RAGNAROK_SOURCE_UTILITY_MATH_RADIALGRID_H
#define RAGNAROK_SOURCE_UTILITY_MATH_RADIALGRID_H

#include "Render/Projection/ScreenGeometry.h"

#include <utility>
#include <vector>

std::vector<ScreenPoint> GenerateRadialGrid(const ScreenPoint& center, int radius);
std::vector<ScreenPoint> GenerateDiamondGrid(const ScreenPoint& center, int radius);
std::vector<std::pair<int, int>> GenerateCircleCells(int centerX, int centerY, int radius);

#endif
