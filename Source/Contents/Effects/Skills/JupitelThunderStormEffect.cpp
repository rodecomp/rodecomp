#include "Contents/Effects/Skills/JupitelThunderStormEffect.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {
struct Corners {
  int values[4][2];
};
}

// INLINED
static __forceinline bool ParticleAlive(const CParticle* particle) {
  if (0.0f == particle->life) {
    return true;
  }
  return particle->life * 60.0f > static_cast<float>(particle->elapsedFrames);
}

// INLINED
static int RandomBelow(int range) {
  if (range == 0) {
    return 0;
  }
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}

// INLINED
template <typename... Args>
void LoadFormatted(CEZ2STRParticle* particle, const char* format, Args... args) {
  particle->Load(FormatOwnedString(format, args...));
}

// INLINED
static vector3d Sum(const vector3d& left, const vector3d& right) {
  return vector3d{left.x + right.x, left.y + right.y, left.z + right.z};
}

// OFFSET: 0x00705F80
// FUNCTION: fn_07040
CJupitelThunderStormEffect::CJupitelThunderStormEffect() : CEffect(EF_HN_JUPITEL_THUNDER_STORM), particle(nullptr), step({0.0f, 0.0f, 0.0f}), duration(10) {
}

// OFFSET: 0x00706030
// FUNCTION: fn_46250
CJupitelThunderStormEffect::~CJupitelThunderStormEffect() {
}

// OFFSET: 0x00706110
// FUNCTION: fn_07042
void CJupitelThunderStormEffect::Close() {
  if (this->particle) {
    FreeParticle(this->particle);
    this->particle = nullptr;
  }

  for (std::vector<CEZ2STRParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    if (*it) {
      FreeParticle(*it);
    }
  }
  this->particles.clear();
}

// OFFSET: 0x00706180
// FUNCTION: fn_07043
void CJupitelThunderStormEffect::Open() {
  const float* origin = this->position;
  const float* target = this->sourcePosition;
  const vector3d delta = {target[0] - origin[0], target[1] - origin[1], target[2] - origin[2]};
  const float distance = SquareRoot(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
  const float speed = distance / static_cast<float>(this->duration);

  this->step = vector3d{target[0] - origin[0], target[1] - origin[1], target[2] - origin[2]};
  const vector3d& direction = this->step;
  const float scale = 1.0f / SquareRoot(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
  this->step = this->step * scale * speed;

  const float angle = ScreenAngle(origin, target, g_modeMgr.GetGameMode()->camera->frame.view.values);
  this->particle = CreateEZ2STRParticle(&this->positionVector, 5);
  if (this->particle) {
    static_cast<CEZ2STRParticle*>(this->particle)->Load(std::string("HYPER_NOVICE\\HN_JUPITEL_THUNDER_STORM\\jupitel_thunder_storm_ball\\jupitel_thunder_storm_ball.str"));
    static_cast<CEZ2STRParticle*>(this->particle)->m_angle = angle;
  }

  const Corners corners = {{{-1, 1}, {1, 1}, {-1, -1}, {1, -1}}};
  const int level = this->effectLevel - 1;
  const int rings = level / 4;
  const int lastDelay = (level / 2 + 6) * 150;
  for (int index = 0, delay = 80; delay <= lastDelay; ++index, delay = (index + 1) * 80) {
    CEZ2STRParticle* bolt = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
    if (bolt) {
      const int range = (rings * 10 + 25) / 2;
      const vector2d offset((static_cast<float>(RandomBelow(range)) + 0.5f) * static_cast<float>(corners.values[index % 4][0]),
                            (static_cast<float>(RandomBelow(range)) + 0.5f) * static_cast<float>(corners.values[index % 4][1]));
      LoadFormatted(bolt, "HYPER_NOVICE\\HN_JUPITEL_THUNDER_STORM\\jupitel_thunder_storm\\jupitel_thunder_storm_%02d.str", RandomBelow(3));
      bolt->position = vector3d{offset.x + target[0], target[1] - 15.0f, offset.y + target[2]};
      bolt->m_delay = delay;
      this->particles.push_back(bolt);

      if (index % 4 == 0) {
        this->AddEvent(EFFECT_EVENT_SOUND, "effect\\HYPER_NOVICE\\hu_jupitel_thunder_storm.wav", delay / 16 + 1, 0);
      }
    }
  }
}

// OFFSET: 0x007065F0
// FUNCTION: fn_07044
bool CJupitelThunderStormEffect::IsAlive() {
  if (this->particle && ParticleAlive(this->particle) == true) {
    return true;
  }

  const auto alive = std::find_if(this->particles.begin(), this->particles.end(),
                                  [](const CParticle* particle) { return particle && ParticleAlive(particle); });
  return this->particles.end() != alive;
}

// OFFSET: 0x00706690
// FUNCTION: fn_07045
void CJupitelThunderStormEffect::OnProcess() {
  if (CParticle* particle = this->particle) {
    if (ParticleAlive(particle) != true) {
      FreeParticle(particle);
      this->particle = nullptr;
    } else {
      particle->position = this->frame < this->duration ? Sum(particle->position, this->step) : this->sourcePositionVector;
      static_cast<CEZ2STRParticle*>(this->particle)->Process(0.0f, 0.0f, 0.0f);
    }
  }

  for (std::vector<CEZ2STRParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    if (*it) {
      (*it)->Process(0.0f, 0.0f, 0.0f);
    }
  }
}

// OFFSET: 0x007067C0
// FUNCTION: fn_07046
void CJupitelThunderStormEffect::Render() {
  if (this->particle) {
    static_cast<CEZ2STRParticle*>(this->particle)->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }

  for (std::vector<CEZ2STRParticle*>::iterator it = this->particles.begin(); it != this->particles.end(); ++it) {
    if (*it) {
      (*it)->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
    }
  }
}
