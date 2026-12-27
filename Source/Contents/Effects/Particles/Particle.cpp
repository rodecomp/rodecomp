#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Render/Primitives/RenderQueues.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/World/World.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Projection/RendererViewport.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"
#include "Resource/World/TerrainResource.h"
#include "UI/Window/UIWindowMgr.h"

#include <cstdlib>
#include <cstring>
#include <regex>

// INLINED
static inline float ToRadians(float degrees) {
  return (degrees / 180.0f) * 3.141592f;
}

// INLINED
static inline void OffsetParticleDepth(RenderVertex& vertex, float offset) {
  vertex.rhw += offset;
}

// INLINED
static inline std::uint32_t ClipColor(const EZeffectTransform& transform, float alpha) {
  return (((((static_cast<int>(transform.crA * alpha) << 8) + static_cast<unsigned char>(transform.crR)) << 8) + static_cast<unsigned char>(transform.crG))
          << 8) +
         static_cast<unsigned char>(transform.crB);
}

// INLINED
static inline CTexture* ClipTexture(EZeffectClip* clip, const EZeffectTransform& transform, const CEZ2STRParticle& particle) {
  const int frame = static_cast<int>(transform.aniframe);
  if (particle.m_texturePrefix.size() == 0) {
    return clip->Texture(frame < 0 ? 0 : frame);
  }

  return clip->Texture(frame < 0 ? 0 : frame, particle.m_texturePrefix);
}

// OFFSET: 0x00B3C440
// FUNCTION: fn_18809
float RandomRange(float minimum, float maximum) {
  if (minimum == maximum) {
    return minimum;
  }

  const int low = static_cast<int>(minimum * 10.0f);
  const int value = rand();
  const int span = std::abs(-low - static_cast<int>(maximum * -10.0f)) + 1;
  return static_cast<float>(value % span + low) * 0.1f;
}

// OFFSET: 0x00B3C4B0
// FUNCTION: fn_18810
std::string EmitterKey(std::string effect, std::string emitter) {
  std::string key = "_" + effect + "_" + emitter;
  const std::size_t marker = key.find("@");
  if (marker != std::string::npos) {
    key.erase(marker, 1);
  }

  return key;
}

// OFFSET: 0x00B3C6F0
// FUNCTION: fn_18811
std::string EmitterInfoKey(std::string effect) {
  std::string key = "_" + effect + "_emitterInfo";
  const std::size_t marker = key.find("@");
  if (marker != std::string::npos) {
    key.erase(marker, 1);
  }

  return key;
}

// OFFSET: 0x00B3C880
// FUNCTION: fn_18812
vector2d RandomDiscPoint(vector2d center, long long radius) {
  const double turn = rand() / 32767.0;
  const double distance = SquareRoot(static_cast<float>(rand() / 32767.0)) * static_cast<float>(radius);
  vector2d point;
  const double angle = (turn + turn) * 3.141592653589;
  point.x = static_cast<float>(center.x + ClientCos(static_cast<float>(angle)) * distance);
  point.y = static_cast<float>(center.y + ClientSin(static_cast<float>(angle)) * distance);
  return point;
}

// OFFSET: 0x00B3CBA0
// FUNCTION: fn_18813
CEZ2STRParticle::CEZ2STRParticle(vector3d position, int flags) : CParticle(position, flags) {
  this->Clear();
}

// OFFSET: 0x00B3CE90
// FUNCTION: fn_45985
CEZ2STRParticle::~CEZ2STRParticle() {
}

// OFFSET: 0x00B3CFC0
// FUNCTION: fn_18815
void CEZ2STRParticle::ReleaseResource() {
  this->m_res = nullptr;
}

// OFFSET: 0x00B3D030
// FUNCTION: fn_18816
std::string CEZ2STRParticle::ResolvePath(const std::string& name) {
  std::smatch match;
  const bool matched = std::regex_match(name, match, std::regex("^(.+\\\\)(\\w+\\.str)$"));
  if (matched && match.size() >= 3) {
    std::string path = match[1].str() + "min_" + match[2].str();
    if (ResourceMgr::Instance().Exists(path) == true) {
      return path;
    }
  }

  return name;
}

// OFFSET: 0x00B3D470
// FUNCTION: fn_45986
matrix& CEZ2STRParticle::GetScreenRotation(matrix& result) {
  result.Identity();
  if (this->m_angle > 0.0f) {
    const float angle = ToRadians(this->m_angle);
    result.AppendZRotation(angle);
  }
  if (this->m_pitch > 0.0f) {
    const float pitch = ToRadians(this->m_pitch);
    result.AppendXRotation(pitch);
  }
  if (this->m_yaw > 0.0f) {
    const float yaw = ToRadians(this->m_yaw);
    result.AppendYRotation(yaw);
  }
  return result;
}

// OFFSET: 0x00B3D540
// FUNCTION: fn_18817
void CEZ2STRParticle::Clear() {
  this->Reset();
  this->m_res = nullptr;
  this->m_data = nullptr;
  this->m_finishedClips = 0;
  this->m_frame = 0;
  this->m_loop = false;
  std::memset(this->m_cursors, 0, sizeof(this->m_cursors));
  std::memset(this->m_transforms, 0, sizeof(this->m_transforms));
  this->m_endFrame = 0;
  this->m_counting = false;
  this->m_lifeTime = 0;
  this->m_repeat = 0;
  this->m_delay = 0;
  this->m_angle = 0;
  this->m_pitch = 0;
  this->m_yaw = 0;
  this->m_scale = 1.0f;
  this->m_alpha = 1.0f;
  this->m_windowId = -1;
  this->m_attachToWindow = false;
  this->m_visible = true;
  this->m_windowOffset = vector3d{0.0f, 0.0f, 0.0f};
  this->m_shiftX = 0;
  this->m_shiftY = 0;
  this->m_lift = 0;
  this->m_followActor = false;
  this->m_flipX = false;
  this->m_flipY = false;
  this->m_hold = false;
  this->m_screenShiftY = 0;
  this->m_screenShiftX = 0;
  this->m_groundHeight = -1000.0f;
}

// OFFSET: 0x00B3D6F0
// FUNCTION: fn_18818
void CEZ2STRParticle::Restart() {
  CEZeffectRes* resource = this->m_res;
  if (!resource) {
    return;
  }

  this->m_finishedClips = 0;
  this->m_frame = 0;
  this->m_data = &resource->data;
  this->m_clipLimit = this->m_data->clipCount;
  if (this->m_data->clips[0].frameCount == 0) {
    --this->m_clipLimit;
  }

  for (int i = 0; i < this->m_data->clipCount; ++i) {
    this->m_cursors[i] = 0;
  }

  SecureZeroMemory(this->m_transforms, sizeof(this->m_transforms));
}

// OFFSET: 0x00B3D770
// FUNCTION: fn_45987
bool CEZ2STRParticle::HasScreenRotation() {
  if (this->m_angle > 0.0f) {
    return true;
  }
  return this->m_pitch > 0.0f || this->m_yaw > 0.0f;
}

// OFFSET: 0x00B3D7A0
// FUNCTION: fn_18819
void CEZ2STRParticle::Open(std::string name) {
  this->m_res = static_cast<CEZeffectRes*>(ResourceMgr::Instance().Load(name));
  this->m_name = name;

  char directory[256];
  std::memset(directory, 0, sizeof(directory) - 1);
  _splitpath(name.c_str(), nullptr, directory, nullptr, nullptr);
  this->m_texturePrefix = std::string(directory);
  this->Restart();
}

// OFFSET: 0x00B3D9D0
// FUNCTION: fn_18820
void CEZ2STRParticle::Load(const std::string& name) {
  if (g_serviceOptions.Get(TT_MIN_EFFECT_ON_OFF)) {
    this->Open(this->ResolvePath(name));
  } else {
    this->Open(name);
  }
}

// OFFSET: 0x00B3DA60
// FUNCTION: fn_18821
bool CEZ2STRParticle::Process(float x, float y, float z) {
  if (!this->m_res) {
    return false;
  }

  if (this->m_delay > 0) {
    this->m_delay -= 16;
    return true;
  }

  const int lifeTime = this->m_lifeTime;
  if (lifeTime != 0) {
    this->m_counting = true;
  }

  if (this->m_counting == true && this->m_frame - lifeTime >= 0) {
    this->life = -1.0f;
    return false;
  }

  if (this->m_finishedClips >= this->m_clipLimit) {
    if (this->m_hold) {
      this->UpdatePosition(x, y, z);
      return true;
    }

    if (!this->m_loop && this->m_frame - this->m_endFrame >= 0 && this->m_frame - lifeTime >= 0) {
      if (this->m_repeat > 0) {
        --this->m_repeat;
      } else {
        this->life = -1.0f;
        return false;
      }
    }

    this->Restart();
  }

  this->UpdatePosition(x, y, z);

  for (int i = 0; i < this->m_data->clipCount; ++i) {
    this->m_active[i] = false;
    EZeffectClip* clip = &this->m_data->clips[i];
    if (!clip || !clip->frameCount || this->m_cursors[i] == -1) {
      continue;
    }

    const EZeffectKeyFrame* key = &clip->frames[this->m_cursors[i]];
    const int elapsed = this->m_frame - key->frame;
    if (elapsed < 0) {
      continue;
    }

    EZeffectTransform& transform = this->m_transforms[i];
    bool advance = false;
    if (clip->frameCount == 1) {
      if (key->frame == this->m_frame) {
        advance = true;
      }
    } else if (this->m_cursors[i] + 1 < clip->frameCount) {
      if (elapsed != 0 && key[1].frame == this->m_frame) {
        advance = true;
      }
    } else if (key->frame == this->m_frame) {
      advance = true;
    }

    if (advance) {
      const int cursor = this->m_cursors[i] + 1;
      this->m_cursors[i] = cursor;
      if (clip->frameCount - 1 <= cursor) {
        this->m_cursors[i] = -1;
        ++this->m_finishedClips;
      } else {
        ++key;
      }
    }

    if (key->type == 0) {
      transform = key->transform;
      if (this->m_cursors[i] != -1 && clip->frameCount > 1) {
        const int next = this->m_cursors[i] + 1;
        if (next < clip->frameCount && key[1].frame == key->frame) {
          this->m_cursors[i] = next;
        }
      }
    } else {
      transform.x += key->transform.x;
      transform.y += key->transform.y;
      transform.u += key->transform.u;
      transform.v += key->transform.v;
      transform.us += key->transform.us;
      transform.vs += key->transform.vs;
      transform.u2 += key->transform.u2;
      transform.v2 += key->transform.v2;
      transform.us2 += key->transform.us2;
      transform.vs2 += key->transform.vs2;
      for (int index = 0; index < 4; ++index) {
        transform.ax[index] += key->transform.ax[index];
      }
      for (int index = 0; index < 4; ++index) {
        transform.ay[index] += key->transform.ay[index];
      }
      transform.crR += key->transform.crR;
      transform.crG += key->transform.crG;
      transform.crB += key->transform.crB;
      transform.crA += key->transform.crA;
      transform.rz += key->transform.rz;

      switch (key->transform.anitype) {
      case EZ_ANIMATION_FRAME_OFFSET:
        transform.aniframe += key->transform.aniframe;
        break;
      case EZ_ANIMATION_FORWARD_CLAMP:
        transform.aniframe += key->transform.anidelta;
        if (transform.aniframe >= static_cast<float>(clip->textureCount)) {
          transform.aniframe = static_cast<float>(clip->textureCount) - 1.0f;
        }
        break;
      case EZ_ANIMATION_PING_PONG: {
        int last = clip->textureCount - 1;
        int frame = static_cast<int>(elapsed * key->transform.anidelta + transform.aniframe);
        int bounce = frame / last;
        if (bounce & 1) {
          frame = (bounce + 1) * last - frame;
        } else {
          frame -= bounce * last;
        }
        transform.aniframe = static_cast<float>(frame);
        break;
      }
      case EZ_ANIMATION_FORWARD_LOOP: {
        const float frame = key->transform.anidelta + transform.aniframe;
        transform.aniframe = frame;
        const float count = static_cast<float>(clip->textureCount);
        if (frame >= count) {
          transform.aniframe = frame - static_cast<int>(frame / count) * count;
        }
        break;
      }
      case EZ_ANIMATION_REVERSE_LOOP: {
        float frame = transform.aniframe - key->transform.anidelta;
        transform.aniframe = frame;
        if (frame < 0.0f) {
          const float count = static_cast<float>(clip->textureCount);
          frame -= count * 0.0f;
          if (frame < 0.0f) {
            frame += count;
          }
          transform.aniframe = frame;
        }
        break;
      }
      }
    }

    this->m_active[i] = true;
  }

  ++this->m_frame;
  if (this->m_counting == true) {
    this->m_lifeTime -= 16;
  }

  return true;
}

// OFFSET: 0x00B3E010
// FUNCTION: fn_18822
__declspec(safebuffers) void CEZ2STRParticle::UpdatePosition(float x, float y, float z) {
  const float* view = g_modeMgr.GetGameMode()->camera->frame.view.values;
  RenderVertex screen = {0, 0, 0, 0, 0, 0xFF000000, 0, 0};
  g_renderer->Project(&this->position.x, view, screen);
  this->m_screenX = screen.x + x;
  this->m_screenY = screen.y + y;
  this->m_screenZ = screen.z + z;

  if (this->flags == (RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_NO_DEPTH) || this->flags == (RSF_ALPHA | RSF_CUSTOM_BLEND | RSF_SECONDARY | RSF_NO_DEPTH)) {
    this->m_screenX = static_cast<float>(g_renderer->viewport.centerX) + this->m_windowOffset.x;
    this->m_screenY =
      (static_cast<float>(g_renderer->viewport.centerY) - static_cast<float>(g_renderer->viewport.centerY) * 0.2f) + this->m_windowOffset.y;
    if (this->m_attachToWindow == true) {
      UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(this->m_windowId));
      if (window) {
        this->m_visible = true;
        this->m_screenX = static_cast<float>(window->geometry.x) + this->m_windowOffset.x;
        this->m_screenY = static_cast<float>(window->geometry.y) + this->m_windowOffset.y;
        return;
      }

      this->m_visible = false;
    }
  }
}

// OFFSET: 0x00B3E170
// FUNCTION: fn_18823
void CEZ2STRParticle::DrawBillboards(const matrix& view) {
  if (!this->m_data || !this->m_visible) {
    return;
  }

  for (int i = 1; i < this->m_data->clipCount; ++i) {
    if (this->m_active[i]) {
      this->RenderBillboard(&this->m_data->clips[i], &this->m_transforms[i], view, i);
    }
  }
}

// OFFSET: 0x00B3E1F0
// FUNCTION: fn_18824
void CEZ2STRParticle::DrawScreen(const matrix& view) {
  if (!this->m_data || !this->m_visible) {
    return;
  }

  for (int i = 1; i < this->m_data->clipCount; ++i) {
    if (this->m_active[i]) {
      this->RenderScreen(&this->m_data->clips[i], &this->m_transforms[i], view, i);
    }
  }
}

// OFFSET: 0x00B3E270
// FUNCTION: fn_18825
void CEZ2STRParticle::RenderBillboard(EZeffectClip* clip, EZeffectTransform* transform, const matrix& view, int index) {
  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  RenderVertex* vertices = primitive->vertices;
  if (transform->ax[1] > transform->ax[0]) {
    vertices[0].x = transform->ax[3];
    vertices[1].x = transform->ax[0];
    vertices[2].x = transform->ax[2];
    vertices[3].x = transform->ax[1];
    vertices[0].u = vertices[1].u = transform->u;
    vertices[2].u = vertices[3].u = transform->us + transform->u;
  } else {
    vertices[0].x = transform->ax[2];
    vertices[1].x = transform->ax[1];
    vertices[2].x = transform->ax[3];
    vertices[3].x = transform->ax[0];
    vertices[0].u = vertices[1].u = transform->us + transform->u;
    vertices[2].u = vertices[3].u = transform->u;
  }

  if (transform->ay[2] > transform->ay[1]) {
    vertices[0].y = transform->ay[3];
    vertices[1].y = transform->ay[0];
    vertices[2].y = transform->ay[2];
    vertices[3].y = transform->ay[1];
    vertices[1].v = vertices[3].v = transform->v;
    vertices[0].v = vertices[2].v = transform->vs + transform->v;
  } else {
    vertices[0].y = transform->ay[0];
    vertices[1].y = transform->ay[3];
    vertices[2].y = transform->ay[1];
    vertices[3].y = transform->ay[2];
    vertices[0].v = vertices[2].v = transform->v;
    vertices[1].v = vertices[3].v = transform->vs + transform->v;
  }

  CTexture* texture = ClipTexture(clip, *transform, *this);
  const float scaleU = static_cast<float>(texture->ImageWidth()) / static_cast<float>(texture->TextureWidth());
  const float scaleV = static_cast<float>(texture->ImageHeight()) / static_cast<float>(texture->TextureHeight());

  matrix world;
  world.MakeZRotation(ToRadians(static_cast<float>(transform->rz / 2.8444444444444)));
  vector3d point;
  point.x = transform->x - 320.0f;
  point.z = 0;
  point.y = transform->y - 240.0f;
  world.AppendTranslate(&point.x);
  const float scale = this->m_scale;
  const float scaleY = this->m_flipY ? scale * -1.0f : scale;
  const float scaleX = this->m_flipX ? scale * -1.0f : scale;
  world.AppendScale(scaleX, scaleY, 1.0f);
  world.AppendZRotation(ToRadians(this->m_angle));
  world.AppendXRotation(ToRadians(g_modeMgr.GetGameMode()->camera->camera.pitch));
  world.AppendYRotation(ToRadians(g_modeMgr.GetGameMode()->camera->camera.yaw));
  world.AppendTranslate(&this->position.x);

  matrix combined;
  combined.Compose(world, view);
  for (int i = 0; i < 4; ++i) {
    point.x = vertices[i].x;
    point.y = vertices[i].y;
    point.z = vertices[i].z;
    g_renderer->Project(&point.x, combined.values, vertices[i]);
    OffsetParticleDepth(vertices[i], this->depthOffset);
    vertices[i].z = RhwToDepth(vertices[i].rhw);
    vertices[i].u = scaleU * vertices[i].u;
    vertices[i].v = scaleV * vertices[i].v;
    vertices[i].diffuse = ClipColor(*transform, this->m_alpha);
    vertices[i].specular = 0xFFFFFFFF;
  }

  primitive->texture = texture;
  primitive->sourceBlend = transform->srcalpha;
  primitive->destinationBlend = transform->destalpha;
  primitive->textureMode = transform->mtpreset;
  this->flags |= RSF_SECONDARY;
  this->submit(primitive, this->flags);
}

// INLINED
static void MatrixMult(vector3d& result, const vector3d& v, const float* m) {
  result.x = v.x * m[0] + v.y * m[3] + v.z * m[6] + m[9];
  result.y = v.x * m[1] + v.y * m[4] + v.z * m[7] + m[10];
  result.z = v.x * m[2] + v.y * m[5] + v.z * m[8] + m[11];
}

// INLINED
static vector3d Transformed(const matrix& transform, const vector3d& point) {
  vector3d result;
  result.MatrixMult(point, transform);
  return result;
}

// OFFSET: 0x00B3E6E0
// FUNCTION: fn_18826
void CEZ2STRParticle::RenderScreen(EZeffectClip* clip, EZeffectTransform* transform, const matrix& view, int index) {
  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  RenderVertex* vertices = primitive->vertices;
  if (transform->ax[1] > transform->ax[0]) {
    vertices[0].x = transform->ax[3];
    vertices[1].x = transform->ax[0];
    vertices[2].x = transform->ax[2];
    vertices[3].x = transform->ax[1];
    vertices[0].u = vertices[1].u = transform->u;
    vertices[2].u = vertices[3].u = transform->us + transform->u;
  } else {
    vertices[0].x = transform->ax[2];
    vertices[1].x = transform->ax[1];
    vertices[2].x = transform->ax[3];
    vertices[3].x = transform->ax[0];
    vertices[0].u = vertices[1].u = transform->us + transform->u;
    vertices[2].u = vertices[3].u = transform->u;
  }

  if (transform->ay[2] > transform->ay[1]) {
    vertices[0].y = transform->ay[3];
    vertices[1].y = transform->ay[0];
    vertices[2].y = transform->ay[2];
    vertices[3].y = transform->ay[1];
    vertices[1].v = vertices[3].v = transform->v;
    vertices[0].v = vertices[2].v = transform->vs + transform->v;
  } else {
    vertices[0].y = transform->ay[0];
    vertices[1].y = transform->ay[3];
    vertices[2].y = transform->ay[1];
    vertices[3].y = transform->ay[2];
    vertices[0].v = vertices[2].v = transform->v;
    vertices[1].v = vertices[3].v = transform->vs + transform->v;
  }

  float screenY;
  float screenX;
  float rhw;
  g_renderer->ProjectViewport(&this->position.x, view.values, &screenX, &screenY, &rhw);
  const float sine = ClientSin(ToRadians(static_cast<float>(transform->rz / 2.8444444444444)));
  const float cosine = ClientCos(ToRadians(static_cast<float>(transform->rz / 2.8444444444444)));
  float scale = g_renderer->ScaleDistance(rhw);
  if (this->m_followActor == true) {
    if (CRenderObject* actor = FindRenderObject(this->m_actorId)) {
      actor->ScaleByFadePulse(scale);
    }
  }

  if (this->m_attachToWindow == true) {
    switch (this->m_windowId) {
    case WID_RUNESYSTEMWND:
    case WID_UNKNOWN_10022:
    case WID_UNKNOWN_10023:
    case WID_UNKNOWN_10026:
      scale = 1.0f;
      break;
    }
  }

  for (int i = 0; i < 4; ++i) {
    const float x = vertices[i].x;
    const float y = vertices[i].y;
    vector3d rotated;
    rotated.x = x * cosine - y * sine;
    rotated.y = x * sine + y * cosine;
    vertices[i].x = (rotated.x + (transform->x - 320.0f)) * scale + this->m_screenX;
    const bool shaking = g_session.IsScreenShakeActive();
    if (shaking) {
      vertices[i].y = (this->m_screenY - ((transform->y - 240.0f) + rotated.y) * scale) + (screenY - this->m_screenY) * 2.0f;
    } else {
      vertices[i].y = ((transform->y - 240.0f) + rotated.y) * scale + this->m_screenY;
    }
  }

  for (unsigned int i = 0; i < 4; ++i) {
    float x = (vertices[i].x - screenX) * this->m_scale;
    float y = (vertices[i].y - screenY) * this->m_scale;
    if (this->m_flipX) {
      x *= -1.0f;
    }
    if (this->m_flipY) {
      y *= -1.0f;
    }
    x += screenX;
    y += screenY;
    vertices[i].y = y;
    vertices[i].x = x;
  }

  if (this->HasScreenRotation()) {
    matrix rotationStorage;
    const matrix& rotation = this->GetScreenRotation(rotationStorage);

    for (unsigned int i = 0; i < 4; ++i) {
      vector3d point;
      point.y = vertices[i].y;
      point.x = vertices[i].x;
      point.z = 0.0f;
      point -= vector3d{screenX, screenY, 0.0f};
      vector3d rotated = Transformed(rotation, point);
      rotated += vector3d{screenX, screenY, 0.0f};
      vertices[i].x = rotated.x;
      vertices[i].y = rotated.y;
    }
  }

  for (long long i = 0; i < 4; ++i) {
    vertices[i].x = this->m_shiftX + vertices[i].x;
    vertices[i].y = this->m_shiftY + vertices[i].y;
  }

  for (long long i = 0; i < 4; ++i) {
    vertices[i].y -= static_cast<float>(this->m_lift);
  }

  for (long long i = 0; i < 4; ++i) {
    vertices[i].x += this->m_screenShiftX;
    vertices[i].y -= this->m_screenShiftY;
  }

  CTexture* texture = ClipTexture(clip, *transform, *this);
  const float scaleU = static_cast<float>(texture->ImageWidth()) / static_cast<float>(texture->TextureWidth());
  const float scaleV = static_cast<float>(texture->ImageHeight()) / static_cast<float>(texture->TextureHeight());
  const float depth = static_cast<float>(index) * 1e-05f;
  for (int i = 0; i < 4; ++i) {
    vertices[i].u = scaleU * vertices[i].u;
    vertices[i].v = scaleV * vertices[i].v;
    const std::uint32_t color = ClipColor(*transform, this->m_alpha);
    vertices[i].diffuse = color;
    vertices[i].specular = 0xFFFFFFFF;
    vertices[i].z = 3.102122e-05f;
    vertices[i].rhw = rhw - depth;
  }

  primitive->texture = texture;
  primitive->sourceBlend = transform->srcalpha;
  primitive->destinationBlend = transform->destalpha;
  primitive->textureMode = transform->mtpreset;
  this->flags |= RSF_SECONDARY;
  this->submit(primitive, this->flags);
}

// OFFSET: 0x00B3F050
// FUNCTION: fn_18827
void CEZ2STRParticle::RenderGround(EZeffectClip* clip, EZeffectTransform* transform, const matrix& view, int index) {
  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  RenderVertex* vertices = primitive->vertices;
  if (transform->ax[1] > transform->ax[0]) {
    vertices[0].x = transform->ax[3];
    vertices[1].x = transform->ax[0];
    vertices[2].x = transform->ax[2];
    vertices[3].x = transform->ax[1];
    vertices[0].u = vertices[1].u = transform->u;
    vertices[2].u = vertices[3].u = transform->us + transform->u;
  } else {
    vertices[0].x = transform->ax[2];
    vertices[1].x = transform->ax[1];
    vertices[2].x = transform->ax[3];
    vertices[3].x = transform->ax[0];
    vertices[0].u = vertices[1].u = transform->us + transform->u;
    vertices[2].u = vertices[3].u = transform->u;
  }

  if (transform->ay[2] > transform->ay[1]) {
    vertices[0].y = transform->ay[3];
    vertices[1].y = transform->ay[0];
    vertices[2].y = transform->ay[2];
    vertices[3].y = transform->ay[1];
    vertices[1].v = vertices[3].v = transform->v;
    vertices[0].v = vertices[2].v = transform->vs + transform->v;
  } else {
    vertices[0].y = transform->ay[0];
    vertices[1].y = transform->ay[3];
    vertices[2].y = transform->ay[1];
    vertices[3].y = transform->ay[2];
    vertices[0].v = vertices[2].v = transform->v;
    vertices[1].v = vertices[3].v = transform->vs + transform->v;
  }

  CTexture* texture = ClipTexture(clip, *transform, *this);
  const float scaleU = static_cast<float>(texture->ImageWidth()) / static_cast<float>(texture->TextureWidth());
  const float scaleV = static_cast<float>(texture->ImageHeight()) / static_cast<float>(texture->TextureHeight());

  matrix world;
  world.MakeZRotation(ToRadians(static_cast<float>(transform->rz / 2.8444444444444)));
  vector3d point;
  point.x = transform->x - 320.0f;
  point.z = 0;
  point.y = transform->y - 240.0f;
  world.AppendTranslate(&point.x);
  const float scale = this->m_scale;
  const float scaleY = this->m_flipY ? scale * -1.0f : scale;
  const float scaleX = this->m_flipX ? scale * -1.0f : scale;
  world.AppendScale(scaleX, scaleY, 1.0f);
  world.AppendXRotation(ToRadians(-90.0f));
  world.AppendYRotation(ToRadians(g_modeMgr.GetGameMode()->camera->camera.yaw + this->m_angle));
  world.AppendTranslate(&this->position.x);

  for (int i = 0; i < 4; ++i) {
    vector3d vertex;
    vertex.x = vertices[i].x;
    vertex.z = vertices[i].z;
    vertex.y = vertices[i].y;
    MatrixMult(point, vertex, world.values);
    CGameMode* mode = g_modeMgr.GetGameMode();
    point.y = mode->scene->terrain->PlaneHeight(point.x, point.z) - 2.0f;
    if (-1000.0f != this->m_groundHeight && point.y - this->m_groundHeight > 5.0f) {
      point.y = this->m_groundHeight;
    }
    this->m_groundHeight = point.y;

    g_renderer->Project(&point.x, view.values, vertices[i]);
    OffsetParticleDepth(vertices[i], this->depthOffset);
    vertices[i].z = RhwToDepth(vertices[i].rhw);
    vertices[i].u = scaleU * vertices[i].u;
    vertices[i].v = scaleV * vertices[i].v;
    vertices[i].diffuse = ClipColor(*transform, this->m_alpha);
    vertices[i].specular = 0xFFFFFFFF;
  }

  primitive->texture = texture;
  primitive->sourceBlend = transform->srcalpha;
  primitive->destinationBlend = transform->destalpha;
  primitive->textureMode = transform->mtpreset;
  this->flags |= RSF_SECONDARY;
  this->submit(primitive, this->flags);
}

// OFFSET: 0x00B3F550
// FUNCTION: fn_18828
void CEZ2STRParticle::DrawGround(const matrix& view) {
  if (!this->m_data || !this->m_visible) {
    return;
  }

  for (int i = 1; i < this->m_data->clipCount; ++i) {
    if (this->m_active[i]) {
      this->RenderGround(&this->m_data->clips[i], &this->m_transforms[i], view, i);
    }
  }
}

// OFFSET: 0x00B3F5D0
// FUNCTION: fn_18829
void CEZ2STRParticle::Advance(float amount) {
  if (!this->m_res) {
    return;
  }

  const int count = static_cast<int>(this->m_data->maximumFrame * amount);
  for (int i = 0; i < count; ++i) {
    this->Process(0.0f, -80.0f, 0.0f);
  }
}
