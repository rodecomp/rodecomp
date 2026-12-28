#include "UI/Gauges/UIBarGraph.h"
#include "UI/Lists/TableBox.h"
#include "Contents/Skin/SkinMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Utility/Text/FormatString.h"

#include <cstdio>
#include <string>
#include <windows.h>

// OFFSET: 0x0086C2B0
// FUNCTION: fn_45614
UIBarGraph::UIBarGraph() : UIWindow(0), m_value(0) {
}

// OFFSET: 0x0086C190
// FUNCTION: fn_11022
UIBarGraph2::UIBarGraph2() : UIBarGraph() {
  this->m_vertical = 0;
  this->m_backgroundRed = 0x8E;
  this->m_backgroundGreen = 0x8E;
  this->m_backgroundBlue = 0x8E;
  this->m_fillRed = 0x2A;
  this->m_fillGreen = 0x4B;
  this->m_fillBlue = 0x8F;
}

// OFFSET: 0x0086C240
// FUNCTION: fn_11023
UIBarGraph3::UIBarGraph3() : UIWindow(0), m_current(nullptr), m_maximum(nullptr) {
}

// OFFSET: 0x0086C310
// FUNCTION: fn_11024
UIBarGraphHomun::UIBarGraphHomun() : UIWindow(0) {
}

// OFFSET: 0x0086C390
// FUNCTION: fn_11025
UIBarGraphPlayer::UIBarGraphPlayer() : UIWindow(0) {
}

// OFFSET: 0x0086FFF0
// FUNCTION: fn_45786
UIBarGraph::~UIBarGraph() = default;

// OFFSET: 0x0086FEF0
// FUNCTION: fn_48548
TableBox::~TableBox() = default;

// OFFSET: 0x0086FF40
// FUNCTION: fn_45785
UIBarGraph2::~UIBarGraph2() = default;

// OFFSET: 0x008A4CC0
// FUNCTION: fn_45788
UIBarGraph4::~UIBarGraph4() = default;

// OFFSET: 0x00870040
// FUNCTION: fn_45787
UIBarGraphHomun::~UIBarGraphHomun() = default;

// OFFSET: 0x008700F0
// FUNCTION: fn_11098
UIBarGraphPlayer::~UIBarGraphPlayer() = default;

// OFFSET: 0x0089CDB0
// FUNCTION: fn_11593
void UIBarGraphHomun::SetValues(std::function<std::int64_t()> current, std::function<std::int64_t()> maximum) {
  this->m_current = current;
  this->m_maximum = maximum;
}

// OFFSET: 0x0089CE60
// FUNCTION: fn_11594
void UIBarGraphPlayer::SetValues(std::function<std::int64_t()> current, std::function<std::int64_t()> maximum) {
  this->m_current = current;
  this->m_maximum = maximum;
}
