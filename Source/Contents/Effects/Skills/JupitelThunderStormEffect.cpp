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

// GLOBAL: gl_26012
const float g_jupitelThunderStormHeightOffset = 15.0f;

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
__declspec(noinline) CJupitelThunderStormEffect::~CJupitelThunderStormEffect() {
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
  const float scale = 1.0f / SquareRoot(direction.x * direction.x + direction.z * direction.z + direction.y * direction.y);
  this->step = this->step * scale * speed;

  const float angle = ScreenAngle(origin, target, g_modeMgr.GetGameMode()->camera->frame.view.values);
  CEZ2STRParticle* ball = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  this->particle = ball;
  if (ball) {
    ball->Load(std::string("HYPER_NOVICE\\HN_JUPITEL_THUNDER_STORM\\jupitel_thunder_storm_ball\\jupitel_thunder_storm_ball.str"));
    static_cast<CEZ2STRParticle*>(this->particle)->m_angle = angle;
  }

  const Corners corners = {{{-1, 1}, {1, 1}, {-1, -1}, {1, -1}}};
  int index = 0;
  const int level = this->effectLevel - 1;
  const int rings = level / 4;
  const int lastDelay = (level / 2 + 6) * 150;
  int delay = 80;
  if (lastDelay >= 80) {
    int time = 80;
    do {
      CEZ2STRParticle* bolt = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
      if (bolt) {
        const int range = (rings * 10 + 25) / 2;
        const int corner = index % 4;
        __assume(corner >= 0 && corner < 4);
        int offsetX;
        float offsetZ;
        if (range == 0) {
          offsetX = 0;
          offsetZ = static_cast<float>(corners.values[corner][1]) * g_depthAverageHalf;
        } else {
          const int randomZ = rand() % range;
          const int randomX = rand() % range;
          offsetX = randomX >= 0 ? randomX : 0;
          offsetZ = (static_cast<float>(randomZ >= 0 ? randomZ : 0) + g_depthAverageHalf) * static_cast<float>(corners.values[corner][1]);
        }

        const int variant = rand() % 3;
        LoadFormatted(bolt, "HYPER_NOVICE\\HN_JUPITEL_THUNDER_STORM\\jupitel_thunder_storm\\jupitel_thunder_storm_%02d.str", variant >= 0 ? variant : 0);
        const float z = offsetZ + target[2];
        const float x = static_cast<float>(corners.values[corner][0]) * (static_cast<float>(offsetX) + g_depthAverageHalf) + target[0];
        const float y = target[1] - g_jupitelThunderStormHeightOffset;
        bolt->position.z = z;
        bolt->position.y = y;
        bolt->position.x = x;
        (void)static_cast<volatile int&>(delay);
        bolt->m_delay = delay;
        this->particles.push_back(bolt);

        if (corner == 0) {
          this->AddEvent(EFFECT_EVENT_SOUND, "effect\\HYPER_NOVICE\\hu_jupitel_thunder_storm.wav", delay / 16 + 1, 0);
        }
      }
      ++index;
      time += 80;
      delay = time;
    } while (time <= lastDelay);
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
