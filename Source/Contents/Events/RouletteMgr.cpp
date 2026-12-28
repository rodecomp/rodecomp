#include "Resource/Json/JsonCppLoader.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Events/RouletteMgr.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "UI/Window/UIWindowMgr.h"

#include <cstring>
#include <new>
#include <utility>
#include <windows.h>
#include <timeapi.h>

// GLOBAL: gl_24688
CRoulletteMgr* g_rouletteMgr = nullptr;

// OFFSET: 0x0080A310
// FUNCTION: fn_10070
CRoulletteMgr::CRoulletteMgr()
    : m_currentQuad(RouletteQuadTag<0>()), m_startQuad(RouletteQuadTag<1>()), m_targetQuad(RouletteQuadTag<2>()) {
  this->m_valid = 0;
  RouletteVertex* current = this->m_currentQuad.vertices;
  std::memset(current, 0, sizeof(RouletteVertex) * 6);
  RouletteVertex* start = this->m_startQuad.vertices;
  std::memset(start, 0, sizeof(RouletteVertex) * 6);
  RouletteVertex* target = this->m_targetQuad.vertices;
  std::memset(target, 0, sizeof(RouletteVertex) * 6);
  this->m_serial = 0;
  this->m_frame = 0;
  this->m_cycle = 0;
  this->m_spinning = 0;
  this->m_stage = 0;
  this->resetState = 0;
  this->m_lastTick = 0;
  this->m_interval = 0;
  this->m_index = 0;
  this->m_additionItemId = 0;
  this->m_goldPoint = 0;
  this->m_silverPoint = 0;
  this->m_bronzePoint = 0;
  this->m_resultShown = 0;
  this->m_bonus = 0;
  this->m_resultItem.Reset();
  this->m_additionItem.Reset();
  this->m_valid = 1;
}

// OFFSET: 0x0080A7E0
// FUNCTION: fn_46715
CRoulletteMgr::~CRoulletteMgr() = default;

// OFFSET: 0x0080A980
// FUNCTION: fn_10072
void CRoulletteMgr::AddItem(RouletteSlot slot) {
  ITEM_INFO item;
  item.SetItemId(slot.itemId);
  item.quantity = slot.count;
  item.identified = 1;
  this->m_items.insert(std::make_pair(slot, item));
}

// OFFSET: 0x0080ABA0
// FUNCTION: fn_10073
void CRoulletteMgr::Reset() {
  std::memset(&this->m_currentQuad, 0, sizeof(RouletteQuad) * 3);
  this->m_frame = 0;
  this->m_cycle = 0;
  this->m_stage = 0;
  this->resetState = 0;
  this->m_lastTick = 0;
  this->m_interval = 0;
  this->m_spinning = 0;
}

// OFFSET: 0x0080ABF0
// FUNCTION: fn_10074
bool CRoulletteMgr::Create() {
  if (g_rouletteMgr == nullptr) {
    g_rouletteMgr = new (std::nothrow) CRoulletteMgr;
    if (g_rouletteMgr != nullptr) {
      if (g_rouletteMgr->m_valid == 0) {
        delete g_rouletteMgr;
        g_rouletteMgr = nullptr;
        return false;
      }

      return true;
    }
  }

  return false;
}

// OFFSET: 0x0080ACA0
// FUNCTION: fn_10075
void CRoulletteMgr::Destroy() {
  if (g_rouletteMgr != nullptr) {
    delete g_rouletteMgr;
    g_rouletteMgr = nullptr;
  }
}

// OFFSET: 0x0080ACC0
// FUNCTION: fn_10076
void CRoulletteMgr::Draw() {
  RenderCommand* command = g_renderer->AcquireCommand();
  command->texture = g_texMgr.Default();
  command->vertices = this->m_currentQuad.vertices;
  command->vertexCount = 6;
  g_renderer->Submit(command, RSF_ALPHA | RSF_NO_DEPTH);

  this->Update();
}

// OFFSET: 0x0080B1D0
// FUNCTION: fn_10078
void CRoulletteMgr::SetAdditionItem(int itemId) {
  if (itemId == -1) {
    this->m_additionItem.Reset();
    return;
  }

  this->m_additionItemId = itemId;
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    if (itemId == it->first.itemId) {
      this->m_additionItem = it->second;
      return;
    }
  }
}

// OFFSET: 0x0080B270
// FUNCTION: fn_10079
void CRoulletteMgr::StartSpin(int x, int y, int originX, int originY) {
  this->SetQuad(x, y, originX, originY);
  for (int i = 0; i < 6; ++i) {
    this->m_startQuad.vertices[i] = this->m_currentQuad.vertices[i];
  }

  for (int i = 0; i < 6; ++i) {
    this->m_targetQuad.vertices[i] = this->m_currentQuad.vertices[i];
    this->m_targetQuad.vertices[i].x = this->m_currentQuad.vertices[i].x - (8 - this->m_stage) * 36.0f;
  }

  this->m_lastTick = timeGetTime();
  this->m_interval = 35;
  this->m_frame = 0;
  this->m_cycle = 0;
  this->m_spinning = 1;
  this->m_resultShown = 0;

  g_windowMgr.roulletteWnd->m_enabled = 0;
  if (g_windowMgr.roulletteWnd) {
    g_windowMgr.roulletteWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x0080B490
// FUNCTION: fn_10080
void CRoulletteMgr::SetQuad(int x, int y, int originX, int originY) {
  if (g_renderer->viewport.width == 800 && g_renderer->viewport.height == 600) {
    y += 3;
    originY += 3;
  }

  RenderVertex* vertices = this->m_currentQuad.vertices;
  const float offsetX = static_cast<float>(originX);
  vertices[0].x = x - 18.0f + offsetX;
  vertices[0].y = y + 18.0f + originY + 17.0f;
  vertices[1].x = x + 18.0f + offsetX;
  vertices[1].y = y + 18.0f + originY + 17.0f;
  vertices[2].x = x + 18.0f + offsetX;
  vertices[2].y = y - 18.0f + originY + 17.0f;
  vertices[3] = vertices[0];
  vertices[4] = vertices[2];
  vertices[5].x = x - 18.0f + offsetX;
  vertices[5].y = y - 18.0f + originY + 17.0f;

  for (int i = 0; i < 6; ++i) {
    vertices[i].z = 0.000001f;
    vertices[i].rhw = 0.999999f;
    vertices[i].u = 0.0f;
    vertices[i].v = 0.0f;
    vertices[i].diffuse = 0x44FFFFFF;
  }
}

// OFFSET: 0x0080B680
// FUNCTION: fn_10081
void CRoulletteMgr::SetResult(unsigned short index, unsigned char shown, unsigned char bonus) {
  this->m_index = index;
  this->m_resultShown = shown;
  this->m_bonus = bonus;

  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it) {
    if (this->m_stage == it->first.row && this->m_index == it->first.column) {
      this->m_resultItem = it->second;
    }
  }
}

// OFFSET: 0x0080B050
// FUNCTION: fn_46716
void CRoulletteMgr::UpdateFinalCycle() {
  if (8 - this->m_stage - this->m_index <= this->m_frame) {
    this->m_resultShown = 1;
    const int originY = static_cast<int>(g_renderer->viewport.height * 0.5 - 240.0);
    const int originX = static_cast<int>(g_renderer->viewport.width * 0.5 - 320.0);
    this->SetQuad((this->m_stage + this->m_index) * 36 + 173, 341 - this->m_stage * 40, originX, originY);
    g_windowMgr.roulletteWnd->m_enabled = 1;
    g_windowMgr.roulletteWnd->Invalidate();
    this->m_spinning = 0;
    return;
  }

  if (this->m_interval > timeGetTime() - this->m_lastTick) {
    return;
  }

  for (int index = 0; index < 6; ++index) {
    if (this->m_currentQuad.vertices[index].x > this->m_targetQuad.vertices[index].x) {
      this->m_currentQuad.vertices[index].x -= 36.0f;
    }
  }

  const DWORD now = timeGetTime();
  ++this->m_frame;
  this->m_lastTick = now;
}

// OFFSET: 0x0080ADC0
// FUNCTION: fn_10077
void CRoulletteMgr::Update() {
  if (this->m_spinning != 1) {
    return;
  }

  if (this->m_cycle > 6) {
    this->UpdateFinalCycle();
    return;
  }

  if (this->m_interval > timeGetTime() - this->m_lastTick) {
    return;
  }

  if (8 - this->m_stage <= this->m_frame) {
    for (int i = 0; i < 6; ++i) {
      this->m_currentQuad.vertices[i] = this->m_startQuad.vertices[i];
    }
    const float interval = static_cast<float>(this->m_interval);
    this->m_interval = static_cast<unsigned long>(interval * 0.34f + interval);
    ++this->m_cycle;
    this->m_frame = 0;
    return;
  }

  for (int index = 0; index < 6; ++index) {
    if (this->m_currentQuad.vertices[index].x > this->m_targetQuad.vertices[index].x) {
      this->m_currentQuad.vertices[index].x -= 36.0f;
    }
  }

  const DWORD now = timeGetTime();
  ++this->m_frame;
  this->m_lastTick = now;
}
