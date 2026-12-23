#include "Render/DX9/DeviceOwnerDX9.h"
#include "Render/DX9/RendererDX9.h"
#include "UI/Window/UIWindowMgr.h"

#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x00567F30
// FUNCTION: fn_52360
void CRendererDX9::UpdateFPS() {
  ++this->frames;
  const unsigned now = timeGetTime();
  const unsigned elapsed = now - this->lastTick;

  if (elapsed >= 1000) {
    const unsigned count = this->frames;
    this->frames = 0;
    this->lastTick = now;
    this->fps = static_cast<float>(count) / (static_cast<float>(elapsed) / 1000.0f);
  }
}

// OFFSET: 0x00565B70
// FUNCTION: fn_02223
void CRendererDX9::Present(bool option) {
  ++this->frame;
  this->UpdateFPS();

  static constexpr char source[] = "C:\\repositories\\RagnarokClient\\RagnarokClient\\3dLib\\RendererDX9.cpp";
  g_renderDiagnostic.line = 161;
  g_renderDiagnostic.file = source;
  this->device->Present(option);
  g_renderDiagnostic.line = 164;
  g_renderDiagnostic.file = source;
}
