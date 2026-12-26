#include "Render/DX7/RenderSystemDX7.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/World/World.h"
#include "Render/Drawing/BlendColor.h"
#include "Render/DX7/DeviceOwnerDX7.h"
#include "Render/DX7/QueuedDrawingDX7.h"
#include "Render/Primitives/LightmappedPrimitive.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/DX7/RendererDX7.h"
#include "Render/Primitives/TextureQuad.h"
#include "Security/ThemidaMgr.h"
#include "UI/Window/UIWindowMgr.h"

#include <algorithm>
#include <bit>
#include <cstdint>

struct LightmappedPrimitiveTextureLess {
  // INLINED
  bool operator()(const LightmappedPrimitive* left, const LightmappedPrimitive* right) const {
    if (left->texture == right->texture) {
      return left->lightmap < right->lightmap;
    }

    return left->texture < right->texture;
  }
};

// OFFSET: 0x0055A360
// FUNCTION: fn_02079
void CRenderer::ClearFrame() {
  g_effectMgr->ClearRetired();
  this->ClearQueues();
  this->commands.Rewind();
  this->primitives.Rewind();
  this->lightmapped.Rewind();
  this->vertices.Rewind();
}

// OFFSET: 0x0055EC10
// FUNCTION: fn_02114
void CRendererDX7::SetLighting(const float* direction, const float* diffuse, const float* ambient) {
  D3DLIGHT7 light{};
  light.dltType = D3DLIGHT_DIRECTIONAL;
  light.dvDirection.x = -direction[0];
  light.dvDirection.y = -direction[1];
  light.dvDirection.z = -direction[2];
  light.dcvDiffuse.r = diffuse[0];
  light.dcvDiffuse.g = diffuse[1];
  light.dcvDiffuse.b = diffuse[2];
  light.dcvDiffuse.a = 255.0f;
  light.dcvAmbient.r = ambient[0];
  light.dcvAmbient.g = ambient[1];
  light.dcvAmbient.a = 255.0f;
  light.dcvAmbient.b = ambient[2];
  this->device->SetLight(0, &light);
  this->device->LightEnable(0, TRUE);
}

// OFFSET: 0x0055A210
// FUNCTION: fn_02077
void CRendererDX7::ClearDepth(int clearColor) {
  if (clearColor) {
    if (g_deviceOwnerDX7) {
      constexpr DWORD opaqueBlack = 0xFF000000u;
      g_deviceOwnerDX7->Clear(opaqueBlack);
    }
  } else if (g_deviceOwnerDX7) {
    g_deviceOwnerDX7->ClearDepth();
  }
}

// OFFSET: 0x0055A240
// FUNCTION: fn_02078
void CRendererDX7::ClearWorld() {
  if (this->fog.enabled != 0 && g_modeMgr.GetGameMode()->scene->backgroundFog == 1) {
    const unsigned color = this->BlendColor(this->clearColor, g_worldOverlayColor);
    if (g_deviceOwnerDX7) {
      g_deviceOwnerDX7->Clear(color);
    }
  } else if (g_deviceOwnerDX7) {
    g_deviceOwnerDX7->Clear(this->clearColor);
  }
}

// OFFSET: 0x0055ACB0
// FUNCTION: fn_02082
void CRendererDX7::DrawPrimitive(RenderCommand* primitive) {
  if (primitive->vertexCount <= 0) {
    return;
  }

  const auto type = static_cast<D3DPRIMITIVETYPE>(primitive->primitiveType);
  if (primitive->indexCount > 0) {
    this->device->DrawIndexedPrimitive(
      type, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, primitive->vertices, primitive->vertexCount, primitive->indices,
      primitive->indexCount, 0
    );
  } else {
    this->device->DrawPrimitive(type, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, primitive->vertices, primitive->vertexCount, 0);
  }
}

// OFFSET: 0x0055AD00
// FUNCTION: fn_02083
void CRendererDX7::DrawLightmappedPrimitive(LightmappedPrimitive* primitive) {
  if (primitive->vertexCount <= 0) {
    return;
  }

  const auto type = static_cast<D3DPRIMITIVETYPE>(primitive->primitiveType);
  if (primitive->indexCount > 0) {
    this->device->DrawIndexedPrimitive(
      type, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2, primitive->vertices, primitive->vertexCount, primitive->indices,
      primitive->indexCount, 0
    );
  } else {
    this->device->DrawPrimitive(type, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2, primitive->vertices, primitive->vertexCount, 0);
  }
}

// OFFSET: 0x0055AD50
// FUNCTION: fn_02084
void CRendererDX7::DrawAuxiliaryPrimitive(LightmappedCommand* primitive) {
  if (primitive->vertexCount <= 0) {
    return;
  }

  const auto type = static_cast<D3DPRIMITIVETYPE>(primitive->primitiveType);
  if (primitive->indexCount > 0) {
    this->device->DrawIndexedPrimitive(
      type, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2, primitive->vertices, primitive->vertexCount, primitive->indices,
      primitive->indexCount, 0
    );
  } else {
    this->device->DrawPrimitive(type, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2, primitive->vertices, primitive->vertexCount, 0);
  }
}

// OFFSET: 0x0055AFA0
// FUNCTION: fn_02086
unsigned int DeviceOwnerDX7Handle::PackColor(int red, int green, int blue) const {
  const DeviceOwnerDX7* owner = this->owner;
  if (owner) {
    return static_cast<std::uint16_t>(
      (static_cast<std::uint16_t>(blue >> owner->blue.expansion) << owner->blue.shift) +
      (static_cast<std::uint16_t>(green >> owner->green.expansion) << owner->green.shift) +
      (static_cast<std::uint16_t>(red >> owner->red.expansion) << owner->red.shift)
    );
  }

  return 0;
}

// OFFSET: 0x0055B670
// FUNCTION: fn_48989
void CRendererDX7::DrawHighAlphaRefQueue() {
  std::sort(this->highAlphaRefQueue.begin(), this->highAlphaRefQueue.end());
  for (auto it = this->highAlphaRefQueue.begin(); it != this->highAlphaRefQueue.end(); ++it) {
    RenderCommand* command = it->second;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055BB50
// FUNCTION: fn_48990
void CRendererDX7::DrawNoDepthCustomBlendQueue() {
  for (auto it = this->noDepthCustomBlendQueue.begin(); it != this->noDepthCustomBlendQueue.end(); ++it) {
    if (RenderCommand* command = it->second) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      this->SetTextureMode(command->textureMode);
      if (it->first >= 0.99f) {
        this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
        this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
      } else {
        this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, command->sourceBlend);
        this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, command->destinationBlend);
      }

      command->Draw(this->device);
    }
  }

  this->SetTextureMode(TEXTURE_MODE_MODULATE_COLOR_AND_ALPHA);
}

// OFFSET: 0x0055C110
// FUNCTION: fn_45496
void CRendererDX7::DrawTopmostQueue() {
  std::sort(this->topmostAlphaQueue.begin(), this->topmostAlphaQueue.end());
  for (auto it = this->topmostAlphaQueue.begin(); it != this->topmostAlphaQueue.end(); ++it) {
    RenderCommand* command = it->second;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055C1B0
// FUNCTION: fn_45497
void CRendererDX7::DrawTopmostCustomBlendQueue() {
  for (auto it = this->topmostCustomBlendQueue.begin(); it != this->topmostCustomBlendQueue.end(); ++it) {
    if (RenderCommand* command = *it) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      this->SetTextureMode(command->textureMode);
      this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, command->sourceBlend);
      this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, command->destinationBlend);
      command->Draw(this->device);
    }
  }

  this->SetTextureMode(TEXTURE_MODE_MODULATE_COLOR_AND_ALPHA);
}

// OFFSET: 0x0055B560
// FUNCTION: fn_51047
void CRendererDX7::DrawNoDepthAlphaQueue() {
  for (auto it = this->noDepthAlphaQueue.begin(); it != this->noDepthAlphaQueue.end(); ++it) {
    RenderCommand* command = it->second;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055B5D0
// FUNCTION: fn_51048
void CRendererDX7::DrawAlphaQueue() {
  std::sort(this->alphaQueue.begin(), this->alphaQueue.end());
  for (auto it = this->alphaQueue.begin(); it != this->alphaQueue.end(); ++it) {
    RenderCommand* command = it->second;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055B800
// FUNCTION: fn_51049
void CRendererDX7::DrawDepthSortedAdditiveQueue() {
  std::sort(this->depthSortedAdditiveQueue.begin(), this->depthSortedAdditiveQueue.end());
  for (auto it = this->depthSortedAdditiveQueue.begin(); it != this->depthSortedAdditiveQueue.end(); ++it) {
    RenderCommand* command = it->second;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055B8A0
// FUNCTION: fn_51050
void CRendererDX7::DrawAdditiveQueue() {
  std::sort(this->additiveQueue.begin(), this->additiveQueue.end());
  for (auto it = this->additiveQueue.begin(); it != this->additiveQueue.end(); ++it) {
    RenderCommand* command = it->second;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055B940
// FUNCTION: fn_51051
void CRendererDX7::DrawNoDepthAdditiveQueue() {
  std::sort(this->noDepthAdditiveQueue.begin(), this->noDepthAdditiveQueue.end());
  for (auto it = this->noDepthAdditiveQueue.begin(); it != this->noDepthAdditiveQueue.end(); ++it) {
    RenderCommand* command = it->second;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055BCD0
// FUNCTION: fn_51052
void CRendererDX7::DrawPostOpaqueQueue() {
  std::sort(this->postOpaqueQueue.begin(), this->postOpaqueQueue.end(), RenderCommandTextureLess());
  for (auto it = this->postOpaqueQueue.begin(); it != this->postOpaqueQueue.end(); ++it) {
    RenderCommand* command = *it;
    this->BindTexture(static_cast<CTextureDX7*>(command->texture));
    command->Draw(this->device);
  }
}

// OFFSET: 0x0055B720
// FUNCTION: fn_51053
void CRendererDX7::DrawCustomBlendQueue() {
  this->device->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  for (auto it = this->customBlendQueue.begin(); it != this->customBlendQueue.end(); ++it) {
    if (RenderCommand* command = *it) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      this->SetTextureMode(command->textureMode);
      this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, command->sourceBlend);
      this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, command->destinationBlend);
      command->Draw(this->device);
    }
  }

  this->SetTextureMode(TEXTURE_MODE_MODULATE_COLOR_AND_ALPHA);
  this->device->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
}

// OFFSET: 0x0055C270
// FUNCTION: fn_45495
void CRendererDX7::FlushRenderList() {
  this->device->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTFP_LINEAR);
  this->ApplyFog();
  this->device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  this->device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
  this->device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
  this->device->SetRenderState(D3DRENDERSTATE_FOGENABLE, this->fog.enabled);
  this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, 207);
  this->device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, TRUE);
  this->device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  this->device->SetRenderState(D3DRENDERSTATE_ZENABLE, D3DZB_TRUE);
  this->device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  this->DrawOpaqueQueues();
  this->device->SetRenderState(D3DRENDERSTATE_AMBIENT, 0xFFFFFFFF);
  this->device->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CW);
  if (g_serviceOptions.Get(TT_LIGHTMAP_ON_OFF)) {
    if (g_multitexture) {
      this->device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
      this->device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATEALPHA_ADDCOLOR);
      std::sort(this->lightmappedFirst.begin(), this->lightmappedFirst.end(), LightmappedPrimitiveTextureLess());

      for (auto it = this->lightmappedFirst.begin(); it != this->lightmappedFirst.end(); ++it) {
        LightmappedPrimitive* command = *it;

        if (command->vertexCount > 0) {
          this->BindTexture(static_cast<CTextureDX7*>(command->texture));
          this->BindLightmap(static_cast<CTextureDX7*>(command->lightmap));
          command->DrawLightmapped(this->device);
        }
      }

      this->device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
      this->device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    } else {
      this->DrawGroundBaseQueue();
      this->device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
      this->device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
      this->device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
      this->device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
      this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, 1);
      this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
      this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_SRCALPHA);
      this->DrawPostOpaqueQueue();

      this->device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
      this->device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
      this->device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
      this->device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
      this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, 207);
    }
  } else {
    this->DrawGroundBaseQueue();
  }

  this->device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
  this->device->SetRenderState(D3DRENDERSTATE_AMBIENT, 0);
  this->device->SetRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
  this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, 1);
  this->device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  this->DrawAuxiliaryQueue();
  DWORD fogEnable = 0;
  DWORD zWrite = 0;
  this->device->GetRenderState(D3DRENDERSTATE_FOGENABLE, &fogEnable);
  this->device->GetRenderState(D3DRENDERSTATE_ZWRITEENABLE, &zWrite);
  this->device->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);
  this->device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  this->DrawTopmostCustomBlendQueue();
  this->device->SetRenderState(D3DRENDERSTATE_FOGENABLE, fogEnable);
  this->device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, zWrite);
  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  this->device->SetRenderState(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  this->DrawTopmostQueue();
  this->device->SetRenderState(D3DRENDERSTATE_ZENABLE, D3DZB_TRUE);
  {
    DWORD depthWrite = 0;
    DWORD alphaTest = 0;
    DWORD alphaReference = 0;
    DWORD alphaFunction = 0;
    this->device->GetRenderState(D3DRENDERSTATE_ZWRITEENABLE, &depthWrite);
    this->device->GetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, &alphaTest);
    this->device->GetRenderState(D3DRENDERSTATE_ALPHAREF, &alphaReference);
    this->device->GetRenderState(D3DRENDERSTATE_ALPHAFUNC, &alphaFunction);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, TRUE);
    this->device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, 159);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    this->DrawDepthSortedQueue();
    this->device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, 159);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, D3DCMP_LESS);
    this->DrawDepthSortedQueue();
    this->device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, depthWrite);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, alphaTest);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, alphaReference);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, alphaFunction);
  }

  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  this->DrawDepthSortedAdditiveQueue();

  this->device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  this->DrawAlphaQueues();
  {
    DWORD reference = 0;
    this->device->GetRenderState(D3DRENDERSTATE_ALPHAREF, &reference);
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, 207);
    this->DrawHighAlphaRefQueue();
    this->device->SetRenderState(D3DRENDERSTATE_ALPHAREF, reference);
  }
  this->device->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);
  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  this->DrawAdditiveQueue();

  this->DrawCustomBlendQueue();
  this->device->SetRenderState(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  this->DrawNoDepthAdditiveQueue();

  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  this->DrawNoDepthAlphaQueue();

  this->DrawNoDepthCustomBlendQueue();
  this->device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  this->device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  this->device->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTFP_NONE);
}

// OFFSET: 0x0055BD60
// FUNCTION: fn_51696
void CRendererDX7::DrawLightmappedQueue() {
  std::sort(this->lightmappedFirst.begin(), this->lightmappedFirst.end(), LightmappedPrimitiveTextureLess());

  for (auto it = this->lightmappedFirst.begin(); it != this->lightmappedFirst.end(); ++it) {
    LightmappedPrimitive* command = *it;

    if (command->vertexCount > 0) {
      this->BindTexture(static_cast<CTextureDX7*>(command->texture));
      this->BindLightmap(static_cast<CTextureDX7*>(command->lightmap));
      command->DrawLightmapped(this->device);
    }
  }
}

// OFFSET: 0x0055D080
// FUNCTION: fn_52436
int TextureSizeAt(int index) {
  switch (index) {
  case 0:
    return 32;
  case 1:
    return 64;
  case 2:
    return 128;
  case 3:
    return 256;
  }
  return -1;
}

// OFFSET: 0x0055CFC0
// FUNCTION: fn_02095
std::uint32_t CRenderer::BlendColor(std::uint32_t base, std::uint32_t overlay) {
  SpriteColor color = std::bit_cast<SpriteColor>(base);
  const SpriteColor tint = std::bit_cast<SpriteColor>(overlay);
  const float alpha = static_cast<float>(tint.alpha) / 255.0f;
  const float inverse = 1.0f - alpha;
  color.red = static_cast<std::uint8_t>(color.red * inverse + tint.red * alpha);
  color.green = static_cast<std::uint8_t>(tint.green * alpha + color.green * inverse);
  color.blue = static_cast<std::uint8_t>(color.blue * inverse + tint.blue * alpha);
  return std::bit_cast<std::uint32_t>(color);
}

// OFFSET: 0x0055ADA0
// FUNCTION: fn_02085
// VIRTUALIZED: emulated 0x0278230F
bool CRendererDX7::Draw() {
  this->screenWidth = g_deviceOwnerDX7 ? g_deviceOwnerDX7->width : 0;
  this->screenHeight = g_deviceOwnerDX7 ? g_deviceOwnerDX7->height : 0;

  if (SUCCEEDED(this->device->BeginScene())) {
    if (!CThemidaMgr::IsProtected()) {
      return false;
    }

    // STRING: st_16857
    static constexpr char source[] = "C:\\repositories\\RagnarokClient\\RagnarokClient\\3dlib\\Renderer.cpp";
    g_renderDiagnostic.file = source;
    g_renderDiagnostic.line = 325;
    this->FlushRenderList();
    g_renderDiagnostic.file = source;
    g_renderDiagnostic.line = 327;
    this->ClearFrame();
    g_renderDiagnostic.file = source;
    g_renderDiagnostic.line = 328;
    this->device->EndScene();
    g_renderDiagnostic.file = source;
    g_renderDiagnostic.line = 330;
    return true;
  }

  this->ClearFrame();
  return false;
}
