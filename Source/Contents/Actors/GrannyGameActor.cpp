#include "Utility/Math/ClientAngles.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/GrannyCorpse.h"
#include "Contents/Actors/GrannyGameActor.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/World/World.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Render/Primitives/LightmappedPrimitive.h"
#include "Render/Primitives/RenderPrimitive.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Bitmap/EmblemResource.h"
#include "Contents/Sound/SoundMgr.h"
#include "Resource/ResourceMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(C3dGrannyGameActor, model) == 0x414);
static_assert(offsetof(C3dGrannyGameActor, motionProgress) == 0x52C);
static_assert(offsetof(C3dGrannyGameActor, motion) == 0x544);
static_assert(offsetof(C3dGrannyGameActor, controls) == 0x658);
static_assert(offsetof(C3dGrannyGameActor, commands) == 0x41C);
static_assert(offsetof(C3dGrannyGameActor, vertices) == 0x494);
static_assert(offsetof(C3dGrannyGameActor, alpha) == 0x53C);
static_assert(offsetof(C3dGrannyGameActor, name) == 0x54C);
static_assert(offsetof(C3dGrannyGameActor, renderState) == 0x650);
static_assert(offsetof(C3dGrannyGameActor, initializeFacing) == 0x6A8);
static_assert(offsetof(C3dGrannyGameActor, texture) == 0xDB8);
static_assert(offsetof(C3dGrannyGameActor, angle) == 0x538);
static_assert(offsetof(C3dGrannyGameActor, brightness) == 0x540);
static_assert(offsetof(C3dGrannyGameActor, meshTextures) == 0x6AC);
static_assert(offsetof(C3dGrannyGameActor, meshTransforms) == 0x814);
static_assert(offsetof(C3dGrannyGameActor, litPositions) == 0xDBC);
static_assert(offsetof(CGrannyCorpse3d, tick) == 0x140);
static_assert(offsetof(CGrannyCorpse3d, alpha) == 0x148);
static_assert(offsetof(CGrannyCorpse3d, startClock) == 0x128);
static_assert(sizeof(CGrannyCorpse3d) == 0x258);
#endif

// OFFSET: 0x00CC4EA0
// FUNCTION: fn_21172
C3dGrannyGameActor::C3dGrannyGameActor(const char* name) {
  this->model = nullptr;
  this->instance = nullptr;
  this->initializeFacing = 1;
  for (int mesh = 0; mesh < 30; ++mesh) {
    this->commands[mesh] = nullptr;
    this->vertices[mesh] = nullptr;
  }
  this->motion = 0;
  this->alpha = 0xFF;
  std::strcpy(this->name, name);
  this->renderState = GRANNY_RENDER_ACTIVE;
  this->cellTexture = 0;
  for (int index = 0; index < 20; ++index) {
    this->controls[index] = nullptr;
  }
  this->emblemTexture = nullptr;
  this->texture = g_texMgr.CreateTexture(35, 35, TextureFormat::A4R4G4B4, false, false);
  this->litPositions.resize(4900);
}

// OFFSET: 0x00CC5280
// FUNCTION: fn_51102
C3dGrannyGameActor::~C3dGrannyGameActor() {
  for (int index = 0; index < 20; ++index) {
    if (this->controls[index] != nullptr) {
      GrannyFreeControl(this->controls[index]);
      this->controls[index] = nullptr;
    }
  }

  for (int mesh = 0; mesh < 30; ++mesh) {
    RenderCommand* command = this->commands[mesh];
    if (command != nullptr) {
      command->FreeVertices();
      delete command;
      this->commands[mesh] = nullptr;
    }
    if (this->vertices[mesh] != nullptr) {
      delete[] this->vertices[mesh];
      this->vertices[mesh] = nullptr;
    }
  }

  GrannyFreeModelInstance(this->instance);
  delete this->emblemTexture;
  delete this->texture;
}

// OFFSET: 0x00CC7ED0
// FUNCTION: fn_21189
void C3dGrannyGameActor::SetSprAct(int job, int value, int) {
  this->SetActorJob(job);
  this->SetSexBit(value);
  this->model = static_cast<C3dGrannyModelRes*>(ResourceMgr::Instance().Load(this->name));
  this->instance = GrannyInstantiateModel(this->model->model);
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    RenderCommand* previous = nullptr;
    if (this->commands[mesh] != nullptr) {
      previous = this->commands[mesh];
    }
    RenderCommand* command = new ModelRenderCommand();
    this->commands[mesh] = command;
    command->AllocateTriangles(this->model->GetTriangleCount(mesh));
    if (previous != nullptr) {
      previous->FreeVertices();
      ::operator delete(previous, 0x28);
    }

    GrannyPNT332Vertex* previousVertices = nullptr;
    if (this->vertices[mesh] != nullptr) {
      previousVertices = this->vertices[mesh];
    }
    this->vertices[mesh] = new GrannyPNT332Vertex[this->model->GetTriangleCount(mesh) * 3];
    std::memset(this->vertices[mesh], 0, this->model->GetTriangleCount(mesh) * 3 * sizeof(GrannyPNT332Vertex));
    if (previousVertices != nullptr) {
      delete[] previousVertices;
    }
  }

  this->lastClock = GrannyGetSystemSeconds();
  this->motionProgress = 0.0f;
  if (job == JT_ZOMBIE_DRAGON || job == JT_HUGELING) {
    C3dGrannyModelRes* model = this->model;
    this->actorType = GRANNY_ACTOR_LARGE_MONSTER;
    model->baseHeight = 30.0f;
    model->topHeight = 30.0f;
  } else {
    this->actorType = job == JT_GUILD_FLAG ? GRANNY_ACTOR_GUILD_FLAG : GRANNY_ACTOR_DEFAULT;
  }
}

// OFFSET: 0x00CC5650
// FUNCTION: fn_21176
int C3dGrannyGameActor::GetAttackMotion() {
  return 0;
}

// OFFSET: 0x00CC5D70
// FUNCTION: fn_21181
void C3dGrannyGameActor::ProcessMotionWithDist() {
}

// OFFSET: 0x00CC5B00
// FUNCTION: fn_21179
bool CGrannyCorpse3d::OnProcess() {
  const int tick = this->tick;
  if (tick > 355) {
    this->alpha = static_cast<unsigned char>(600 - tick);
  }

  if (this->tick++ > 600) {
    return false;
  }

  return true;
}

// OFFSET: 0x00CC5B30
// FUNCTION: fn_49234
bool C3dGrannyGameActor::UpdateAnimation() {
  this->clock = GrannyGetSystemSeconds();
  const float elapsed = GrannyGetSecondsElapsed(&this->lastClock, &this->clock) * 2.0f;
  this->motionProgress += elapsed;
  this->model->Animate(this->motionProgress, this->instance);
  this->lastClock = this->clock;

  if (this->motion == 2 && this->controls[2] != nullptr && !(GrannyGetControlDurationLeft(this->controls[2]) > 0.0f)) {
    this->motion = 0;
    this->controls[this->motion] = this->model->PlayAnimation(0, this->instance, this->controls[0], 0);
  }

  return true;
}

// OFFSET: 0x00CC5C00
// FUNCTION: fn_49235
bool CGrannyCorpse3d::UpdateAnimation() {
  this->clock = GrannyGetSystemSeconds();
  const float elapsed = GrannyGetSecondsElapsed(&this->startClock, &this->clock) * 2.0f;
  this->animationTime += elapsed;
  this->model->Animate(this->animationTime, this->instance);
  this->startClock = this->clock;
  return true;
}

// OFFSET: 0x00CC7D50
// FUNCTION: fn_21188
void C3dGrannyGameActor::SetAction(int animation, int, int repeat) {
  this->render.state = ST_STAND;
  switch (animation) {
    case SPRITE_ACTION_DAMAGE:
      this->render.state = ST_DAMAGE;
      break;
    case SPRITE_ACTION_ATTACK:
    case SPRITE_ACTION_ATTACK2:
      this->render.state = ST_ATTACK;
      break;
    case SPRITE_ACTION_DEAD:
      this->render.state = ST_DEAD;
      break;
    case SPRITE_ACTION_STAND:
      this->render.state = ST_STAND;
      break;
    case SPRITE_ACTION_MOVE:
      this->render.state = ST_MOVE;
      break;
    case SPRITE_ACTION_PICKUP:
      this->render.state = ST_PICKUP;
      break;
    case SPRITE_ACTION_ATTACKWAIT:
      this->render.state = ST_ATTACKWAIT;
      break;
    case SPRITE_ACTION_THROW:
      this->render.state = ST_THROW;
      break;
  }

  this->motion = this->render.state;
  for (int i = 0; i < 20; ++i) {
    this->model->FreeControl(this->controls[i]);
    this->controls[i] = nullptr;
  }

  this->motionProgress = 0;
  if (repeat == 1) {
    this->controls[this->motion] = this->model->PlayAnimation(this->motion, this->instance, this->controls[this->motion], 1);
  } else {
    this->controls[this->motion] = this->model->PlayAnimation(this->motion, this->instance, this->controls[this->motion], 0);
  }
}

// OFFSET: 0x00CC5080
// FUNCTION: fn_21173
CGrannyCorpse3d::CGrannyCorpse3d(const char* name) {
  this->position.x = 0.0f;
  this->position.y = 0.0f;
  this->position.z = 0.0f;
  this->alpha = 0xFF;
  this->instance = nullptr;
  this->control = nullptr;
  std::strcpy(this->name, name);
  this->Load();
}

// OFFSET: 0x00CC5810
// FUNCTION: fn_49481
void CGrannyCorpse3d::Load() {
  this->model = nullptr;
  for (int mesh = 0; mesh < 30; ++mesh) {
    this->commands[mesh] = nullptr;
  }

  this->model = static_cast<C3dGrannyModelRes*>(ResourceMgr::Instance().Load(this->name));
  this->instance = GrannyInstantiateModel(this->model->model);
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->commands[mesh] = new ModelRenderCommand();
    this->commands[mesh]->AllocateTriangles(this->model->GetTriangleCount(mesh));
    this->vertices[mesh] = new GrannyPNT332Vertex[this->model->GetTriangleCount(mesh) * 3];
    std::memset(this->vertices[mesh], 0, this->model->GetTriangleCount(mesh) * 3 * sizeof(GrannyPNT332Vertex));
  }

  this->startClock = GrannyGetSystemSeconds();
  this->animationTime = 0;
  this->tick = 0;
  this->control = this->model->PlayAnimation(3, this->instance, this->control, 1);
}

// OFFSET: 0x00CC5390
// FUNCTION: fn_52472
CGrannyCorpse3d::~CGrannyCorpse3d() {
  this->model->FreeControl(this->control);
  for (int mesh = 0; mesh < 30; ++mesh) {
    RenderCommand* command = this->commands[mesh];
    if (command != nullptr) {
      command->FreeVertices();
      delete command;
      this->commands[mesh] = nullptr;
      delete this->vertices[mesh];
      this->vertices[mesh] = nullptr;
    }
  }

  GrannyFreeModelInstance(this->instance);
}

// OFFSET: 0x00CC57A0
// FUNCTION: fn_49482
void CGrannyCorpse3d::Unload() {
  this->model->FreeControl(this->control);
  for (int mesh = 0; mesh < 30; ++mesh) {
    RenderCommand* command = this->commands[mesh];
    if (command != nullptr) {
      command->FreeVertices();
      delete command;
      this->commands[mesh] = nullptr;
      delete this->vertices[mesh];
      this->vertices[mesh] = nullptr;
    }
  }

  GrannyFreeModelInstance(this->instance);
}

// OFFSET: 0x00CC5C70
// FUNCTION: fn_21180
void C3dGrannyGameActor::ProcessMotion() {
  this->render.isMotionFinished = this->render.state != ST_ATTACK;
  if (this->render.state != ST_ATTACK || !(this->render.motionSpeed < 1.0f)) {
    return;
  }

  this->clock = GrannyGetSystemSeconds();
  const float elapsed = GrannyGetSecondsElapsed(&this->lastClock, &this->clock) * 2.0f;
  this->motionProgress += elapsed / this->render.motionSpeed;
  this->model->Animate(this->motionProgress, this->instance);
  this->lastClock = this->clock;

  if (this->motion != 2 || this->controls[2] == nullptr || GrannyGetControlDurationLeft(this->controls[2]) > 0.0f) {
    return;
  }

  this->motion = 0;
  this->controls[this->motion] = this->model->PlayAnimation(0, this->instance, this->controls[0], 0);
  this->render.motionSpeed = 1.0f;
}

// OFFSET: 0x00CC5EE0
// FUNCTION: fn_21183
void CGrannyCorpse3d::Render(int argument) {
  const matrix& view = *reinterpret_cast<const matrix*>(argument);
  CTexture* texture = nullptr;
  std::uint16_t* indices = nullptr;
  RenderCommand* command;

  this->UpdateAnimation();

  CWorld* scene = g_modeMgr.GetGameMode()->scene;
  const float sine = ClientSine(static_cast<int>(this->angle));
  const float cosine = ClientCosine(static_cast<int>(this->angle));
  scene->terrain->Height(cosine * 0.0f - sine * -40.0f + this->position.x, sine * 0.0f - cosine * 40.0f + this->position.z);
  scene->terrain->Height(cosine * 0.0f - sine * 40.0f + this->position.x, cosine * 40.0f + sine * 0.0f + this->position.z);

  matrix transform;
  transform.Identity();
  matrix rotation;
  rotation.MakeXRotation(std::strstr(this->name, "90") != nullptr ? 1.570796f : 3.141592f);
  rotation.AppendYRotation((this->angle + 180.0f) / 180.0f * 3.141592f);
  rotation.AppendTranslate(&this->position.x);

  vector3d position{0.0f, 0.0f, 0.0f};
  g_modeMgr.GetGameMode();
  matrix inverse;
  inverse.MakeInverse(view);
  float light[3];
  light[0] = inverse.values[0] * 0.0f - inverse.values[3] * 300.0f + inverse.values[6] * 0.0f + inverse.values[9];
  light[1] = inverse.values[1] * 0.0f - inverse.values[4] * 300.0f + inverse.values[7] * 0.0f + inverse.values[10];
  light[2] = inverse.values[2] * 0.0f - inverse.values[5] * 300.0f + inverse.values[8] * 0.0f + inverse.values[11];
  const float scale = 1.0f / SquareRoot(light[1] * light[1] + light[0] * light[0] + light[2] * light[2]);
  light[0] *= scale;
  light[1] *= scale;
  light[2] *= scale;

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  int triangleCount;
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->model->deformBuffer = this->vertices[mesh];
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(
      this->model->GetMeshRenderData(mesh, &texture, &indices, &triangleCount, &transform, nullptr)
    );
    if (source == nullptr || texture == nullptr) {
      continue;
    }

    matrix local;
    local.Compose(transform, rotation);
    matrix world;
    world.Compose(local, view);

    const std::uint16_t* index = indices;
    int vertexCount = 0;
    for (int triangle = 0; triangle < triangleCount; ++triangle) {
      command = this->commands[mesh];
      for (int corner = 0; corner < 3; ++corner) {
        const GrannyPNT332Vertex& vertex = source[index[vertexCount]];
        RenderVertex& output = command->vertices[vertexCount];
        ++vertexCount;
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
        output.u = vertex.uv[0];
        output.v = vertex.uv[1];
        const float shade = light[0] * vertex.normal[0] + light[1] * vertex.normal[1] + light[2] * vertex.normal[2];
        const float clamped = 1.0f < shade ? 1.0f : shade;
        const unsigned intensity = static_cast<unsigned>((0.0f > clamped ? 0.0f : clamped) * 100.0f + 155.0f);
        this->brightness = intensity;
        output.diffuse = (this->alpha << 24) + static_cast<unsigned char>(intensity) * 0x10101;
      }
    }

    command->texture = texture;
    command->vertexCount = vertexCount;
    g_renderer->Submit(command, 0);
  }
}

// OFFSET: 0x00CC6860
// FUNCTION: fn_21184
void C3dGrannyGameActor::Unused6860(int) {
}

// GLOBAL: gl_30364
static std::uint32_t g_groundShadowPixels[35 * 35];

// OFFSET: 0x00CC7960
// FUNCTION: fn_51132
void C3dGrannyGameActor::RenderShadow(int argument, vector3d lightDirection, bool cached) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  const float sine = ClientSine(static_cast<int>(this->angle) + 90);
  const float cosine = ClientCosine(static_cast<int>(this->angle) + 90);
  lightDirection.x = -18.0f;
  lightDirection.z = -5.0f;
  lightDirection.y = -5.0f;

  int column;
  int row;
  int subColumn;
  int subRow;
  if (!cached) {
    mode->WorldSubcell(this->placement.position.x, this->placement.position.z, column, row, subColumn, subRow);
    float centerX;
    float centerZ;
    mode->CellCenter(column, row, centerX, centerZ);
    const int offsetX = static_cast<int>(this->placement.position.x - centerX);
    const int offsetZ = static_cast<int>(this->placement.position.z - centerZ);

    std::memset(g_groundShadowPixels, 0, sizeof(g_groundShadowPixels));
    for (std::vector<ZeroVector3d>::iterator point = this->litPositions.begin(); point != this->litPositions.end(); ++point) {
      const float x = point->x * 0.35f;
      const float y = point->y * 0.35f;
      float rotatedX = x * sine;
      rotatedX += y * cosine;
      float rotatedY = x * cosine;
      rotatedY -= y * sine;
      const int pixelX = static_cast<int>(rotatedX + 17.0f) + offsetX;
      const int pixelY = static_cast<int>(rotatedY + 17.0f) + offsetZ;
      if (pixelX >= 0 && pixelX < 34 && pixelY >= 0 && pixelY < 34) {
        const int index = pixelY * 35 + pixelX;
        g_groundShadowPixels[index + 1] |= 0x2F000000;
        g_groundShadowPixels[index + 35] |= 0x2F000000;
        g_groundShadowPixels[index] = 0x5F000000;
      }
    }
    this->litPositions.clear();
    this->texture->Upload(0, 0, 35, 35, g_groundShadowPixels, 0, 0);
  }

  mode->WorldSubcell(this->placement.position.x, this->placement.position.z, column, row, subColumn, subRow);
  C3dGround15* ground = mode->scene->ground;
  column -= 2;
  row -= 2;
  const float groundSine = ClientSin(0.0f);
  const float groundCosine = ClientCos(0.0f);

  for (int i = 0; i < 5; ++i) {
    const float row0 = static_cast<float>(i) - 2.5f;
    const float row1 = static_cast<float>(i + 1) - 2.5f;
    for (int j = 0; j < 5; ++j) {
      const float column0 = static_cast<float>(j) - 2.5f;
      const float column1 = static_cast<float>(j + 1) - 2.5f;
      const float x0 = column0 * groundCosine;
      const float y0 = column0 * groundSine;
      const float row0Sine = row0 * groundSine;
      const float row0Cosine = row0 * groundCosine;
      const float x1 = column1 * groundCosine;
      const float y1 = column1 * groundSine;
      const float row1Sine = row1 * groundSine;
      const float row1Cosine = row1 * groundCosine;
      float uv[8];
      uv[0] = (row0Sine + x0 + 2.5f) / 5.0f;
      uv[1] = (row0Cosine - y0 + 2.5f) / 5.0f;
      uv[2] = (row0Sine + x1 + 2.5f) / 5.0f;
      uv[3] = (row0Cosine - y1 + 2.5f) / 5.0f;
      uv[4] = (row1Sine + x0 + 2.5f) / 5.0f;
      uv[5] = (row1Cosine - y0 + 2.5f) / 5.0f;
      uv[6] = (row1Sine + x1 + 2.5f) / 5.0f;
      uv[7] = (row1Cosine - y1 + 2.5f) / 5.0f;
      ground->DrawGridDecal(
        reinterpret_cast<const float*>(argument), column + j, row + i, 0x70FFFFFF, *this->texture, uv);
    }
  }
}

// OFFSET: 0x00CC7950
// FUNCTION: fn_21187
void C3dGrannyGameActor::Unused7950(int) {
}

// OFFSET: 0x00CC5D80
// FUNCTION: fn_21182
void C3dGrannyGameActor::Render(int argument) {
  this->litPositions.clear();
  this->UpdateAnimation();

  GrannyActorLight light;
  light.direction = g_weatherEffect.GetWindDirection();
  light.red = 200;
  light.green = 200;
  light.blue = 200;
  light.intensity = 0x80;
  switch (this->renderState) {
  case GRANNY_RENDER_UNKNOWN_1:
  case GRANNY_RENDER_UNKNOWN_2:
    return;
  }

  if (this->actorType == GRANNY_ACTOR_GUILD_FLAG) {
    this->RenderShadowed(argument);
  } else {
    this->RenderLit(argument, light);
  }
}

// OFFSET: 0x00CC6870
// FUNCTION: fn_50917
void C3dGrannyGameActor::LaunchDragonSmoke(int mesh, const GrannyPNT332Vertex* source, int, int, int) {
  if (this->job == JT_ZOMBIE_DRAGON && mesh == 28) {
    this->LaunchEffect(EF_DRAGONSMOKE, vector3d{source[64].position[0], source[64].position[1], source[64].position[2]}, -this->angle);
  }
}

// OFFSET: 0x00CC7180
// FUNCTION: fn_21186
void C3dGrannyGameActor::RenderLit(int argument, const GrannyActorLight& light) {
  const matrix& view = *reinterpret_cast<const matrix*>(argument);
  CTexture* texture = nullptr;
  std::uint16_t* indices = nullptr;
  if (this->render.accountId == INVALID_AID) {
    return;
  }

  CWorld* scene = g_modeMgr.GetGameMode()->scene;
  const float sine = ClientSine(static_cast<int>(this->angle));
  const float cosine = ClientCosine(static_cast<int>(this->angle));
  scene->terrain->Height(
    cosine * 0.0f - sine * -40.0f + this->placement.position.x, sine * 0.0f - cosine * 40.0f + this->placement.position.z
  );
  scene->terrain->Height(
    cosine * 0.0f - sine * 40.0f + this->placement.position.x, cosine * 40.0f + sine * 0.0f + this->placement.position.z
  );

  matrix transform;
  transform.Identity();
  matrix rotation;
  rotation.MakeXRotation(std::strstr(this->name, "90") != nullptr ? 1.570796f : 3.141592f);
  rotation.AppendYRotation((this->angle + 180.0f) / 180.0f * 3.141592f);
  const vector3d& renderPosition = this->placement.position;
  ZeroVector3d position;
  position.y = renderPosition.y;
  position.x = renderPosition.x - 2.0f;
  position.z = renderPosition.z - 2.0f;
  rotation.AppendTranslate(&position.x);

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  matrix inverse;
  inverse.MakeInverse(view);
  const auto transformLight = [&](const GrannyActorLight& l) {
    return vector3d{
      l.direction.x * inverse.values[0] + l.direction.y * inverse.values[3] + l.direction.z * inverse.values[6] + inverse.values[9],
      l.direction.x * inverse.values[1] + l.direction.y * inverse.values[4] + l.direction.z * inverse.values[7] + inverse.values[10],
      l.direction.x * inverse.values[2] + l.direction.y * inverse.values[5] + inverse.values[8] * l.direction.z + inverse.values[11]
    };
  };
  const vector3d direction = transformLight(light);
  const float scale = 1.0f / SquareRoot(direction.y * direction.y + direction.x * direction.x + direction.z * direction.z);
  const float lightX = scale * direction.x;
  const float lightY = scale * direction.y;
  const float lightZ = scale * direction.z;

  float bounds[5];
  bounds[0] = static_cast<float>(g_renderer->viewport.width);
  bounds[1] = static_cast<float>(g_renderer->viewport.height);
  bounds[2] = 0.0f;
  bounds[3] = 0.0f;
  bounds[4] = reciprocalDepth;

  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->model->deformBuffer = this->vertices[mesh];
    int triangleCount;
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(
      this->model->GetMeshRenderData(mesh, &texture, &indices, &triangleCount, &transform, nullptr)
    );
    if (source == nullptr || texture == nullptr) {
      continue;
    }

    matrix local;
    local.Compose(transform, rotation);
    matrix world;
    world.Compose(local, view);

    this->LaunchDragonSmoke(mesh, source, 0, 0, 0);

    RenderCommand* command;
    const std::uint16_t* index = indices;
    int vertexCount = 0;
    for (int triangle = 0; triangle < triangleCount; ++triangle) {
      command = this->commands[mesh];
      for (int corner = 0; corner < 3; ++corner) {
        RenderVertex& output = command->vertices[vertexCount];
        const int vertexIndex = index[vertexCount];
        ++vertexCount;
        const GrannyPNT332Vertex& vertex = source[vertexIndex];
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
        output.u = vertex.uv[0];
        output.v = vertex.uv[1];
        const float shade = lightX * vertex.normal[0] + lightY * vertex.normal[1] + lightZ * vertex.normal[2];
        const float clamped = 1.0f < shade ? 1.0f : shade;
        this->brightness = static_cast<unsigned>(
          (0.0f > clamped ? 0.0f : clamped) * static_cast<float>(light.intensity) + static_cast<float>(0xFF - light.intensity)
        );
        output.diffuse = (((light.green + 0x38 + this->brightness) << 8) & 0xFF00) +
                         (((light.red + 0x38 + this->brightness) << 16) & 0xFF0000) +
                         ((light.blue + 0x38 + this->brightness) & 0xFF) + (this->alpha << 24);
      }

      this->litPositions.push_back(position);
    }

    command->texture = texture;
    command->vertexCount = vertexCount;
    g_renderer->Submit(command, 0);
    this->meshTextures[mesh] = texture;
    this->meshIndices[mesh] = indices;
    this->meshTriangleCounts[mesh] = triangleCount;
    this->meshTransforms[mesh] = transform;
  }

  if (this->model->ProjectBounds(bounds, view, rotation, &g_modeMgr.GetGameMode()->camera->frame.eye.x)) {
    this->SetRenderInfo(bounds, screenX, screenY);
  } else {
    this->SetTlvert(screenX, screenY);
  }
}

// OFFSET: 0x00CC5660
// FUNCTION: fn_46520
CTexture* C3dGrannyGameActor::UpdateEmblemTexture() {
  CGuildMgr* guildMgr = g_guildMgr;
  const std::string name = guildMgr->GetEmblemFilename(this->GetGdid());
  CEmblemRes* emblem = static_cast<CEmblemRes*>(ResourceMgr::Instance().Load(name));
  if (emblem != nullptr) {
    if (this->emblemTexture == nullptr) {
      this->emblemTexture = g_texMgr.Upload(24, 24, emblem->gif.image.pixels, TextureFormat::A1R5G5B5, 0, false, false, false);
    } else {
      this->emblemTexture->Upload(0, 0, 24, 24, emblem->gif.image.pixels, 0, 0);
    }
  }

  return this->emblemTexture;
}

// OFFSET: 0x00CC64F0
// FUNCTION: fn_51131
void C3dGrannyGameActor::RenderCached(const matrix& view) {
  if (!this->render.visible || this->render.accountId == INVALID_AID) {
    return;
  }

  this->brightness = (this->alpha << 24) + 0xFFFFFF;
  g_modeMgr.GetGameMode();
  CView* camera = g_modeMgr.GetGameMode()->camera;
  matrix rotation;
  rotation.MakeXRotation(1.570796f);
  rotation.AppendYRotation((this->angle + g_angleDivisor) / g_angleDivisor * 3.141592f);
  vector3d position;
  position = this->placement.position;
  position.x -= 2.0f;
  position.z -= 2.0f;
  rotation.AppendTranslate(&position.x);

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  float bounds[5];
  bounds[0] = static_cast<float>(g_renderer->viewport.width);
  bounds[1] = static_cast<float>(g_renderer->viewport.height);
  bounds[2] = 0.0f;
  bounds[3] = 0.0f;
  bounds[4] = reciprocalDepth;

  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(this->model->GetRigidVertices(mesh));
    if (!source) {
      source = this->vertices[mesh];
      if (!source) {
        continue;
      }
    }

    if (!this->meshTextures[mesh]) {
      continue;
    }

    matrix local;
    local.Compose(this->meshTransforms[mesh], rotation);
    matrix world;
    world.Compose(local, view);

    const std::uint16_t* indices = this->meshIndices[mesh];
    int vertexCount = 0;
    RenderCommand* command = this->commands[mesh];
    for (int triangle = 0; triangle < this->meshTriangleCounts[mesh]; ++triangle) {
      for (int corner = 0; corner < 3; ++corner) {
        RenderVertex& output = command->vertices[vertexCount];
        const int vertexIndex = indices[vertexCount++];
        const GrannyPNT332Vertex& vertex = source[vertexIndex];
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
      }
    }

    command->texture = this->meshTextures[mesh];
    command->vertexCount = this->meshTriangleCounts[mesh] * 3;
    g_renderer->Submit(command, 0);
  }

  if (this->model->ProjectBounds(bounds, view, rotation, &camera->frame.eye.x)) {
    this->SetRenderInfo(bounds, screenX, screenY);
  } else {
    this->SetTlvert(screenX, screenY);
  }
}

// OFFSET: 0x00CC68F0
// FUNCTION: fn_21185
void C3dGrannyGameActor::RenderShadowed(int argument) {
  const matrix& view = *reinterpret_cast<const matrix*>(argument);
  CTexture* texture = nullptr;
  std::uint16_t* indices = nullptr;
  if (this->render.accountId == INVALID_AID) {
    return;
  }

  this->brightness = (this->alpha << 24) + 0xFFFFFF;
  CGameMode* mode = g_modeMgr.GetGameMode();
  matrix transform;
  transform.Identity();
  matrix rotation;
  rotation.MakeXRotation(std::strstr(this->name, "90") != nullptr ? 1.570796f : 3.141592f);
  rotation.AppendYRotation((this->angle + 180.0f) / 180.0f * 3.141592f);
  rotation.AppendTranslate(&this->placement.position.x);
  matrix spin;
  spin.MakeZRotation(this->angle / 180.0f * 3.141592f);
  matrix world;
  world.Compose(rotation, view);

  ZeroVector3d position;
  auto* camera = mode->camera;
  ZeroVector3d light;
  camera->Forward(&light.x);
  const auto transformPoint = [](const matrix& transform, const vector3d& direction, vector3d& point) {
    point.x = direction.x * transform.values[0] + direction.y * transform.values[3] + direction.z * transform.values[6] + transform.values[9];
    point.y = direction.x * transform.values[1] + direction.y * transform.values[4] + direction.z * transform.values[7] + transform.values[10];
    point.z = direction.x * transform.values[2] + direction.y * transform.values[5] + direction.z * transform.values[8] + transform.values[11];
  };
  const vector3d direction = light;
  transformPoint(view, direction, light);
  const float scale = 1.0f / SquareRoot(light.y * light.y + light.x * light.x + light.z * light.z);
  light *= scale;

  float screenX;
  float screenY;
  float reciprocalDepth;
  g_renderer->ProjectViewport(&this->placement.position.x, view.values, &screenX, &screenY, &reciprocalDepth);

  float bounds[5];
  bounds[0] = static_cast<float>(g_renderer->viewport.width);
  bounds[1] = static_cast<float>(g_renderer->viewport.height);
  bounds[2] = 0.0f;
  bounds[3] = 0.0f;
  bounds[4] = reciprocalDepth;

  RenderCommand* command;
  int triangleCount;
  for (int mesh = 0; mesh < this->model->instance->meshCount; ++mesh) {
    this->model->deformBuffer = this->vertices[mesh];
    const GrannyPNT332Vertex* source = static_cast<const GrannyPNT332Vertex*>(
      this->model->GetMeshRenderData(mesh, &texture, &indices, &triangleCount, &transform, nullptr)
    );
    if (source == nullptr) {
      continue;
    }

    this->LaunchDragonSmoke(mesh, source, 0, 0, 0);

    const std::uint16_t* meshIndices = indices;
    int vertexCount = 0;
    for (int triangle = 0; triangle < triangleCount; ++triangle) {
      command = this->commands[mesh];
      for (int corner = 0; corner < 3; ++corner) {
        RenderVertex& output = command->vertices[vertexCount];
        const GrannyPNT332Vertex& vertex = source[meshIndices[vertexCount]];
        ++vertexCount;
        position.x = vertex.position[0];
        position.y = vertex.position[1];
        position.z = vertex.position[2];
        g_renderer->Project(&position.x, world.values, output);
        output.u = vertex.uv[0];
        output.v = vertex.uv[1];
        const float* normal = vertex.normal;
        const float shade = light.x * normal[0] + light.y * normal[1] + light.z * normal[2];
        const float limited = 1.0f < shade ? 1.0f : shade;
        this->brightness = static_cast<unsigned>((0.0f > limited ? 0.0f : limited) * 100.0f + 155.0f);
        output.diffuse = static_cast<unsigned char>(this->brightness) * 0x10101 + (this->alpha << 24);
      }
    }

    const vector3d corner = position;
    transformPoint(spin, corner, position);
    position.x += static_cast<float>(static_cast<int>(this->placement.position.x) % 5);
    position.z += static_cast<float>(static_cast<int>(this->placement.position.z) % 5);
    this->litPositions.push_back(position);

    if (mesh == 1) {
      command->texture = this->UpdateEmblemTexture();
    } else {
      command->texture = texture;
    }

    command->vertexCount = vertexCount;
    if (command->texture != nullptr) {
      g_renderer->Submit(command, 0);
    }
  }

  if (this->model->ProjectBounds(bounds, view, rotation, &g_modeMgr.GetGameMode()->camera->frame.eye.x)) {
    this->SetRenderInfo(bounds, screenX, screenY);
  } else {
    this->SetTlvert(screenX, screenY);
  }
}

// OFFSET: 0x00CC5750
// FUNCTION: fn_21177
void C3dGrannyGameActor::MakeCorpse() {
  g_modeMgr.GetGameMode()->SpawnGrannyCorpse(
    this->placement.position.x, this->placement.position.y, this->placement.position.z, this->angle, this->name
  );
}

// OFFSET: 0x00CC59B0
// FUNCTION: fn_21178
bool C3dGrannyGameActor::OnProcess() {
  this->ProcessMotion();
  this->UpdateStateEffects();
  this->ProcessDamageMessages();
  this->UpdateHpGauge();

  const bool result = this->ProcessState();

  float facing = this->render.angle;
  if (facing > 360.0f) {
    facing = static_cast<float>(static_cast<int>(facing) % 360);
    this->render.angle = facing;
  }

  if (this->initializeFacing == 1) {
    this->angle = 180.0f - facing;
    this->initializeFacing = 0;
  } else {
    float current = this->angle;
    const int target = static_cast<int>(180.0f - static_cast<int>(facing));
    if (current > 360.0f) {
      current = static_cast<float>(static_cast<int>(current) % 360);
      this->angle = current;
    }
    if (current < 0.0f) {
      current = current + 360.0f;
      this->angle = current;
    }

    int delta = static_cast<int>(current - target);
    if (delta > 360 || delta < -360) {
      delta += delta / -360 * 360;
    }

    const int absolute = delta < 0 ? delta + 360 : delta;
    if (absolute > 12) {
      if (absolute < 180) {
        this->angle = current - 6.0f;
      } else {
        this->angle = current + 6.0f;
      }
    }
  }

  return result;
}
