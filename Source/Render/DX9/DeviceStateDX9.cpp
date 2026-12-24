#include "Render/DX9/DeviceOwnerDX9.h"

#include <cstdio>
#include <cstring>

namespace {
  constexpr HRESULT noDevice = static_cast<HRESULT>(0x8200000Eu);
}

// OFFSET: 0x00550AF0
// FUNCTION: fn_01991
DeviceStateDX9::DeviceStateDX9() : device(nullptr), fvf(0) {
  std::memset(&this->render, 0, sizeof(this->render) + sizeof(this->textureStage) + sizeof(this->sampler) + sizeof(this->textures));
}

// OFFSET: 0x00551500
// FUNCTION: fn_01997
void DeviceStateDX9::Initialize(IDirect3DDevice9* value) {
  this->device = value;
  value->GetFVF(&this->fvf);
  for (int state = 0; state < D3DRS_BLENDOPALPHA + 1; ++state) {
    DWORD result;
    if (SUCCEEDED(this->device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(state), &result))) {
      this->render[state] = result;
    }
  }

  constexpr int stageCount = static_cast<int>(sizeof(this->textureStage) / sizeof(this->textureStage[0]));
  for (int stage = 0; stage < stageCount; ++stage) {
    for (int state = 0; state < D3DTSS_CONSTANT + 1; ++state) {
      DWORD result;
      if (SUCCEEDED(this->device->GetTextureStageState(stage, static_cast<D3DTEXTURESTAGESTATETYPE>(state), &result))) {
        this->textureStage[stage][state] = result;
      }
    }

    for (int state = 0; state < D3DSAMP_DMAPOFFSET + 1; ++state) {
      DWORD result;
      if (SUCCEEDED(this->device->GetSamplerState(stage, static_cast<D3DSAMPLERSTATETYPE>(state), &result))) {
        this->sampler[stage][state] = result;
      }
    }
  }
}

// OFFSET: 0x00550C00
// FUNCTION: fn_01993
void DeviceStateDX9::Begin() {
  constexpr int textureStageCount = static_cast<int>(sizeof(this->textures) / sizeof(this->textures[0]));
  for (int stage = 0; stage < textureStageCount; ++stage) {
    this->textures[stage] = nullptr;
    this->device->SetTexture(stage, nullptr);
  }
}

namespace {
  // INLINED
  const char* DXGetErrorString(HRESULT hr) {
    switch (hr) {
    case D3D_OK:
      return "D3D_OK";
    case D3DERR_WRONGTEXTUREFORMAT:
      return "D3DERR_WRONGTEXTUREFORMAT";
    case D3DERR_UNSUPPORTEDCOLOROPERATION:
      return "D3DERR_UNSUPPORTEDCOLOROPERATION";
    case D3DERR_UNSUPPORTEDCOLORARG:
      return "D3DERR_UNSUPPORTEDCOLORARG";
    case D3DERR_UNSUPPORTEDALPHAOPERATION:
      return "D3DERR_UNSUPPORTEDALPHAOPERATION";
    case D3DERR_UNSUPPORTEDALPHAARG:
      return "D3DERR_UNSUPPORTEDALPHAARG";
    case D3DERR_TOOMANYOPERATIONS:
      return "D3DERR_TOOMANYOPERATIONS";
    case D3DERR_CONFLICTINGTEXTUREFILTER:
      return "D3DERR_CONFLICTINGTEXTUREFILTER";
    case D3DERR_UNSUPPORTEDFACTORVALUE:
      return "D3DERR_UNSUPPORTEDFACTORVALUE";
    case D3DERR_CONFLICTINGRENDERSTATE:
      return "D3DERR_CONFLICTINGRENDERSTATE";
    case D3DERR_UNSUPPORTEDTEXTUREFILTER:
      return "D3DERR_UNSUPPORTEDTEXTUREFILTER";
    case D3DERR_CONFLICTINGTEXTUREPALETTE:
      return "D3DERR_CONFLICTINGTEXTUREPALETTE";
    case D3DERR_DRIVERINTERNALERROR:
      return "D3DERR_DRIVERINTERNALERROR";
    case D3DERR_NOTFOUND:
      return "D3DERR_NOTFOUND";
    case D3DERR_MOREDATA:
      return "D3DERR_MOREDATA";
    case D3DERR_DEVICELOST:
      return "D3DERR_DEVICELOST";
    case D3DERR_DEVICENOTRESET:
      return "D3DERR_DEVICENOTRESET";
    case D3DERR_NOTAVAILABLE:
      return "D3DERR_NOTAVAILABLE";
    case D3DERR_OUTOFVIDEOMEMORY:
      return "D3DERR_OUTOFVIDEOMEMORY";
    case D3DERR_INVALIDDEVICE:
      return "D3DERR_INVALIDDEVICE";
    case D3DERR_INVALIDCALL:
      return "D3DERR_INVALIDCALL";
    case D3DERR_DRIVERINVALIDCALL:
      return "D3DERR_DRIVERINVALIDCALL";
    case D3DERR_WASSTILLDRAWING:
      return "D3DERR_WASSTILLDRAWING";
    case D3DOK_NOAUTOGEN:
      return "D3DOK_NOAUTOGEN";
    case D3DERR_DEVICEREMOVED:
      return "D3DERR_DEVICEREMOVED";
    case S_NOT_RESIDENT:
      return "S_NOT_RESIDENT";
    case S_RESIDENT_IN_SHARED_MEMORY:
      return "S_RESIDENT_IN_SHARED_MEMORY";
    case S_PRESENT_MODE_CHANGED:
      return "S_PRESENT_MODE_CHANGED";
    case S_PRESENT_OCCLUDED:
      return "S_PRESENT_OCCLUDED";
    case D3DERR_DEVICEHUNG:
      return "D3DERR_DEVICEHUNG";
    case D3DERR_UNSUPPORTEDOVERLAY:
      return "D3DERR_UNSUPPORTEDOVERLAY";
    case D3DERR_UNSUPPORTEDOVERLAYFORMAT:
      return "D3DERR_UNSUPPORTEDOVERLAYFORMAT";
    case D3DERR_CANNOTPROTECTCONTENT:
      return "D3DERR_CANNOTPROTECTCONTENT";
    case D3DERR_UNSUPPORTEDCRYPTO:
      return "D3DERR_UNSUPPORTEDCRYPTO";
    case D3DERR_PRESENT_STATISTICS_DISJOINT:
      return "D3DERR_PRESENT_STATISTICS_DISJOINT";
    default:
      return "Unknown error.";
    }
  }
}

// OFFSET: 0x00550C40
// FUNCTION: fn_48515
HRESULT DXTrace(const char* file, DWORD line, HRESULT hr, const char* message) {
  char text[1024];
  _snprintf_s(text, _TRUNCATE, "%s(%d): ", file, line);
  OutputDebugStringA(text);
  OutputDebugStringA(message);
  if (hr) {
    _snprintf_s(text, _TRUNCATE, " hr=%s (0x%08x)\n", DXGetErrorString(hr), hr);
    OutputDebugStringA(text);
  }

  OutputDebugStringA("\n");
  return hr;
}

// OFFSET: 0x00550F50
// FUNCTION: fn_01994
void DeviceStateDX9::End() {
  this->textures[0] = nullptr;
  this->textures[1] = nullptr;
}

// OFFSET: 0x00551430
// FUNCTION: fn_51700
HRESULT DeviceStateDX9::GetFVF(DWORD* value) const {
  if (!value) {
    return D3DERR_INVALIDCALL;
  }

  *value = this->fvf;
  return D3D_OK;
}

// OFFSET: 0x00551450
// FUNCTION: fn_51701
HRESULT DeviceStateDX9::GetRenderState(D3DRENDERSTATETYPE state, DWORD* value) const {
  if (!value) {
    return D3DERR_INVALIDCALL;
  }

  *value = this->render[state];
  return D3D_OK;
}

// OFFSET: 0x00551480
// FUNCTION: fn_51702
HRESULT DeviceStateDX9::GetSamplerState(UINT stage, D3DSAMPLERSTATETYPE state, DWORD* value) const {
  constexpr UINT samplerStageCount = static_cast<UINT>(sizeof(this->sampler) / sizeof(this->sampler[0]));
  if (!value || stage >= samplerStageCount) {
    return D3DERR_INVALIDCALL;
  }

  *value = this->sampler[stage][state];
  return D3D_OK;
}

// OFFSET: 0x005514C0
// FUNCTION: fn_51704
HRESULT DeviceStateDX9::GetTextureStageState(UINT stage, D3DTEXTURESTAGESTATETYPE state, DWORD* value) const {
  constexpr UINT textureStageCount = static_cast<UINT>(sizeof(this->textureStage) / sizeof(this->textureStage[0]));
  if (!value || stage >= textureStageCount) {
    return D3DERR_INVALIDCALL;
  }

  *value = this->textureStage[stage][state];
  return D3D_OK;
}

// OFFSET: 0x005515D0
// FUNCTION: fn_51699
void DeviceStateDX9::Refresh() {
  this->device->GetFVF(&this->fvf);
  for (int state = 0; state < D3DRS_BLENDOPALPHA + 1; ++state) {
    DWORD result;
    if (SUCCEEDED(this->device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(state), &result))) {
      this->render[state] = result;
    }
  }

  constexpr int stageCount = static_cast<int>(sizeof(this->textureStage) / sizeof(this->textureStage[0]));
  for (int stage = 0; stage < stageCount; ++stage) {
    for (int state = 0; state < D3DTSS_CONSTANT + 1; ++state) {
      DWORD result;
      if (SUCCEEDED(this->device->GetTextureStageState(stage, static_cast<D3DTEXTURESTAGESTATETYPE>(state), &result))) {
        this->textureStage[stage][state] = result;
      }
    }

    for (int state = 0; state < D3DSAMP_DMAPOFFSET + 1; ++state) {
      DWORD result;
      if (SUCCEEDED(this->device->GetSamplerState(stage, static_cast<D3DSAMPLERSTATETYPE>(state), &result))) {
        this->sampler[stage][state] = result;
      }
    }
  }
}

// OFFSET: 0x005517E0
// FUNCTION: fn_01999
HRESULT DeviceStateDX9::SetFVF(DWORD value) {
  if (!this->device) {
    return noDevice;
  }

  if (value == this->fvf) {
    return D3D_OK;
  }

  HRESULT result = this->device->SetFVF(value);
  if (SUCCEEDED(result)) {
    this->fvf = value;
  }

  return result;
}

// OFFSET: 0x00551820
// FUNCTION: fn_02000
HRESULT DeviceStateDX9::SetRenderState(D3DRENDERSTATETYPE state, DWORD value) {
  if (!this->device) {
    return noDevice;
  }

  if (this->render[state] == value) {
    return D3D_OK;
  }

  HRESULT result = this->device->SetRenderState(state, value);
  if (SUCCEEDED(result)) {
    this->render[state] = value;
  }

  return result;
}

// OFFSET: 0x00551870
// FUNCTION: fn_02001
HRESULT DeviceStateDX9::SetSamplerState(UINT stage, D3DSAMPLERSTATETYPE state, DWORD value) {
  if (!this->device) {
    return noDevice;
  }

  constexpr UINT samplerStageCount = static_cast<UINT>(sizeof(this->sampler) / sizeof(this->sampler[0]));
  if (stage >= samplerStageCount) {
    return D3DERR_INVALIDCALL;
  }

  if (this->sampler[stage][state] == value) {
    return D3D_OK;
  }

  HRESULT result = this->device->SetSamplerState(stage, state, value);
  if (SUCCEEDED(result)) {
    this->sampler[stage][state] = value;
  }

  return result;
}

// OFFSET: 0x005518E0
// FUNCTION: fn_02002
HRESULT DeviceStateDX9::SetTexture(UINT stage, IDirect3DBaseTexture9* texture) {
  if (!this->device) {
    return noDevice;
  }

  constexpr UINT textureStageCount = static_cast<UINT>(sizeof(this->textures) / sizeof(this->textures[0]));
  if (stage >= textureStageCount) {
    return D3DERR_INVALIDCALL;
  }

  if (this->textures[stage] == texture) {
    return D3D_OK;
  }

  HRESULT result = this->device->SetTexture(stage, texture);
  if (SUCCEEDED(result)) {
    this->textures[stage] = texture;
  }

  return result;
}

// OFFSET: 0x00551940
// FUNCTION: fn_02003
HRESULT DeviceStateDX9::SetTextureStageState(UINT stage, D3DTEXTURESTAGESTATETYPE state, DWORD value) {
  if (!this->device) {
    return noDevice;
  }

  constexpr UINT textureStageCount = static_cast<UINT>(sizeof(this->textureStage) / sizeof(this->textureStage[0]));
  if (stage >= textureStageCount) {
    return D3DERR_INVALIDCALL;
  }

  if (this->textureStage[stage][state] == value) {
    return D3D_OK;
  }

  HRESULT result = this->device->SetTextureStageState(stage, state, value);
  if (SUCCEEDED(result)) {
    this->textureStage[stage][state] = value;
  }

  return result;
}

// OFFSET: 0x00550B20
// FUNCTION: fn_01992
void ScopedDeviceStateDX9::Save() {
  memcpy_s(this->m_render, sizeof(this->m_render), this->m_state->render, sizeof(this->m_render));
  memcpy_s(this->m_textureStage, sizeof(this->m_textureStage), this->m_state->textureStage, sizeof(this->m_textureStage));
  memcpy_s(this->m_sampler, sizeof(this->m_sampler), this->m_state->sampler, sizeof(this->m_sampler));
}

// OFFSET: 0x005516A0
// FUNCTION: fn_01998
void ScopedDeviceStateDX9::Restore() {
  for (int state = 0; state < D3DRS_BLENDOPALPHA + 1; ++state) {
    if (this->m_render[state] != this->m_state->render[state]) {
      this->m_state->SetRenderState(static_cast<D3DRENDERSTATETYPE>(state), this->m_render[state]);
    }
  }

  constexpr int stageCount = sizeof(this->m_textureStage) / sizeof(this->m_textureStage[0]);
  for (int stage = 0; stage < stageCount; ++stage) {
    for (int state = 0; state < D3DTSS_CONSTANT + 1; ++state) {
      const DWORD saved = this->m_textureStage[stage][state];
      if (saved != this->m_state->textureStage[stage][state]) {
        this->m_state->SetTextureStageState(stage, static_cast<D3DTEXTURESTAGESTATETYPE>(state), saved);
      }
    }

    for (int state = 0; state < D3DSAMP_DMAPOFFSET + 1; ++state) {
      if (this->m_sampler[stage][state] != this->m_state->sampler[stage][state]) {
        this->m_state->SetSamplerState(stage, static_cast<D3DSAMPLERSTATETYPE>(state), this->m_sampler[stage][state]);
      }
    }
  }
}
