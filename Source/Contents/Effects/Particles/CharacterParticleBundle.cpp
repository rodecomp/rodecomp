#include "Contents/Effects/Particles/CharacterParticleBundle.h"
#include "Contents/Effects/Skills/WhirlwindEffect.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Skills/SkillActionForms.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Effects/Core/EffectTypes.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/RadialGrid.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {
  // INLINED
  int RandomInRange(int minimum, int maximum) {
    const int range = maximum + 1;
    if (range == 0) {
      return 0;
    }

    return std::ranges::max(rand() % range, minimum);
  }

  // INLINED
  int RandomSigned(int maximum) {
    const int positive = RandomInRange(0, 1);
    int value = RandomInRange(1, maximum);
    if (positive == 0) {
      value = -value;
    }
    return value;
  }
}

struct EZ2STREmitter;

template <>
template <>
// OFFSET: 0x005A2710
// FUNCTION: fn_03116
auto std::vector<EZ2STREmitter*, std::allocator<EZ2STREmitter*>>::_Emplace_reallocate<EZ2STREmitter* const&>(
  const pointer _Whereptr, EZ2STREmitter* const& _Val0
) -> pointer {
  _Alty& _Al = _Getal();
  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Whereoff = static_cast<size_type>(_Whereptr - _Myfirst);
  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);

  if (_Oldsize == max_size()) {
    _Xlength();
  }

  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);

  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;

  _TRY_BEGIN
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), _Val0);
  _Constructed_first = _Newvec + _Whereoff;

  if (_Whereptr == _Mylast) {
    _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  } else {
    _Umove(_Myfirst, _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, _Mylast, _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return _Newvec + _Whereoff;
}

// OFFSET: 0x0040BD60
// FUNCTION: fn_49172
// GLOBAL: gl_24870
std::unordered_map<int, std::vector<ScreenPoint>> g_clawMarkRings;

// OFFSET: 0x005A2E50
// FUNCTION: fn_03122
CharacterParticleBundle::CharacterParticleBundle() : CEffect(EF_NONE), startTime(0), elapsedFrames(0), particles() {
}

// OFFSET: 0x005A31F0
// FUNCTION: fn_03126
CharacterParticleBundle::~CharacterParticleBundle() {
}

// OFFSET: 0x005A3360
// FUNCTION: fn_03129
void CChopChopClawMarks::UpdateParticlePosition(CEZ2STRParticle* particle) {
  if (particle) {
    const matrix& view = g_modeMgr.GetGameMode()->camera->frame.view;
    const matrix& inverse = g_modeMgr.GetGameMode()->camera->frame.inverse;
    const vector3d position = this->positionVector;
    vector3d viewPosition;
    viewPosition.MatrixMult(position, view);
    viewPosition.x += this->offsetX;
    viewPosition.y -= this->offsetY;
    viewPosition += particle->offset;
    vector3d worldPosition;
    worldPosition.MatrixMult(viewPosition, inverse);
    particle->position = worldPosition;
  }
}

// OFFSET: 0x005A34E0
// FUNCTION: fn_03131
void CChopChopClawMarks::SpawnParticle() {
  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  if (particle) {
    const std::vector<ScreenPoint>& ring = this->GetRing(3);
    ScreenPoint point;
    std::vector<ScreenPoint>::const_iterator found;
    do {
      const int positiveX = std::ranges::max(rand() % 2, 0);
      const int x = std::max(rand() % 4, 1);
      int signedX = -x;
      if (positiveX) {
        signedX = x;
      }
      point.x = static_cast<float>(signedX);
      const int positiveY = std::ranges::max(rand() % 2, 0);
      const int y = std::max(rand() % 4, 1);
      int signedY = -y;
      if (positiveY) {
        signedY = y;
      }
      point.y = static_cast<float>(signedY);
      found = std::find_if(ring.begin(), ring.end(), [&point](const ScreenPoint& candidate) {
        return candidate.x == point.x && candidate.y == point.y;
      });
    } while (found == ring.end());

    const float x = point.x * 5.0f;
    const float y = point.y * 5.0f;
    // GLOBAL: gl_24875
    particle->Load(OBFUSCATE_KEY_TEXT("DRUID\\KR_CHOP_CHOP\\chop_chop\\chop_chop.str", 0x1D6D75EDE7CD311FULL));
    particle->offset = vector3d{x, y, 0.0f};
    particle->m_angle = static_cast<float>(std::ranges::max(rand() % 360, 0));
    this->particles.push_back(particle);
  }
}

// OFFSET: 0x005A3820
// FUNCTION: fn_03132
void CChopChopClawMarks::EmitParticles() {
  const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
  const std::chrono::nanoseconds elapsed = now.time_since_epoch() - std::chrono::nanoseconds(this->startTime);
  const std::chrono::milliseconds milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed);
  if (milliseconds >= std::chrono::milliseconds(this->lastSpawnTime + 30)) {
    this->SpawnParticle();
    this->lastSpawnTime = milliseconds.count();
  }
}

// OFFSET: 0x005A38A0
// FUNCTION: fn_03133
void CharacterParticleBundle::Close() {
  for (CEZ2STRParticle* particle : this->particles) {
    FreeParticle(particle);
  }
  this->particles.clear();
}

// OFFSET: 0x005A38E0
// FUNCTION: fn_52217
ScreenPoint CChopChopClawMarks::PickRingPoint(int radius) {
  const std::vector<ScreenPoint>& ring = this->GetRing(radius);
  while (true) {
    ScreenPoint point{static_cast<float>(RandomSigned(radius)), static_cast<float>(RandomSigned(radius))};
    const auto found = std::find_if(ring.begin(), ring.end(), [&point](const ScreenPoint& candidate) {
      return candidate.x == point.x && candidate.y == point.y;
    });
    if (found != ring.end()) {
      return ScreenPoint(point.x * 5.0f, point.y * 5.0f);
    }
  }
}

// OFFSET: 0x005A3A10
// FUNCTION: fn_03134
const std::vector<ScreenPoint>& CChopChopClawMarks::GetRing(int radius) {
  const auto found = g_clawMarkRings.find(radius);
  if (found != g_clawMarkRings.end()) {
    return found->second;
  }

  const std::vector<ScreenPoint> outer = GenerateRadialGrid(ScreenPoint{0.0f, 0.0f}, radius);
  const std::vector<ScreenPoint> inner = GenerateRadialGrid(ScreenPoint{0.0f, 1.0f}, 1);
  std::vector<ScreenPoint> ring;
  for (const ScreenPoint& point : outer) {
    const auto match = std::find_if(inner.begin(), inner.end(), [&point](const ScreenPoint& other) {
      return point.x == other.x && point.y == other.y;
    });
    if (match == inner.end()) {
      ring.push_back(point);
    }
  }

  g_clawMarkRings[radius] = std::move(ring);
  return g_clawMarkRings[radius];
}

// OFFSET: 0x005A3C70
// FUNCTION: fn_03135
void CChopChopClawMarks::OnInit() {
  const int id = CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_KEY_TEXT("chop_chop", 0x59278F63D79F3DA1ULL));
  if (EZ2STREffectInfo* info = CEZ2STREffectMgr::GetInstance()->FindById(id)) {
    const float offsetX = info->offsetX;
    const float offsetY = info->offsetY;
    this->offsetX = offsetX;
    this->offsetY = offsetY;
  }
}

// OFFSET: 0x005A3E40
// FUNCTION: fn_03136
void CharacterParticleBundle::OnInit() {
}

// OFFSET: 0x005A3E50
// FUNCTION: fn_03137
void CharacterParticleBundle::Open() {
  this->elapsedFrames = 0;
  this->startTime = std::chrono::steady_clock::now().time_since_epoch().count();
  this->OnInit();
}

// OFFSET: 0x005A3E90
// FUNCTION: fn_03138
bool CChopChopClawMarks::IsAlive() {
  if (this->ActorExists()) {
    const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
    const std::chrono::milliseconds limit = std::chrono::seconds(this->effectLifetime);
    const std::chrono::nanoseconds elapsed = now.time_since_epoch() - std::chrono::nanoseconds(this->startTime);
    if (limit >= std::chrono::duration_cast<std::chrono::milliseconds>(elapsed)) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x005A3F10
// FUNCTION: fn_03139
void CharacterParticleBundle::OnProcess() {
  this->EmitParticles();
  std::erase_if(this->particles, [](CEZ2STRParticle* particle) {
    if (!particle) {
      return true;
    }
    if (particle->life < 0.0f) {
      FreeParticle(particle);
      return true;
    }
    return false;
  });

  for (CEZ2STRParticle*& particle : this->particles) {
    this->UpdateParticlePosition(particle);
    this->ProcessParticle(particle);
  }
  ++this->elapsedFrames;
}

// OFFSET: 0x005A4000
// FUNCTION: fn_03140
void CharacterParticleBundle::ProcessParticle(CEZ2STRParticle* particle) {
  if (particle) {
    particle->Process(0.0f, 0.0f, 0.0f);
  }
}

// OFFSET: 0x005A4030
// FUNCTION: fn_03141
void CharacterParticleBundle::Render() {
  for (CEZ2STRParticle* particle : this->particles) {
    this->RenderParticle(particle);
  }
}

// OFFSET: 0x005A4060
// FUNCTION: fn_03142
void CharacterParticleBundle::RenderParticle(CEZ2STRParticle* particle) {
  if (particle) {
    particle->DrawScreen(g_modeMgr.GetGameMode()->camera->frame.view);
  }
}


class CSkillAction_SKID_KR_CHOP_CHOP : public CSkillAction_DamageWereWolfForm {
public:
  int GetSkillAttackMotion() override;
  void OnSkillEffect(int level, CGameActor* source, CGameActor* target) override;
};

// OFFSET: 0x005B6040
// FUNCTION: fn_03400
void CSkillAction_SKID_KR_CHOP_CHOP::OnSkillEffect(int level, CGameActor* source, CGameActor* target) {
  if (!this->CanUse(source)) {
    return;
  }

  if (CEffect* effect = g_effectMgr->Spawn(source->render.accountId, EF_KR_CHOP_CHOP, 0.0f, 0.0f, 0.0f, 0, -1, 0, 0)) {
    effect->effectLifetime = 1;
  }

  CEffectMgr* effects = g_effectMgr;
  if (
    CEffect* effect = effects->Spawn(
      source->render.accountId, CEZ2STREffectMgr::GetInstance()->EffectId(OBFUSCATE_TEXT("chop_chop_sub", 0x7D750DADBDE9C3F1ULL)), vector3d{0.0f, 0.0f, 0.0f},
      0, -1, 0, 0
    )
  ) {
    effect->SetAngle(static_cast<float>(std::ranges::max(rand() % 360, 0)));
  }

  if (CRagEffect* effect = source->LaunchEffect(EF_KR_CHOP_CHOP_WHIRLWIND, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)) {
    static_cast<CWhirlwindEffect*>(effect)->SetLifetime(1000);
    static_cast<CWhirlwindEffect*>(effect)->SetDuration(500);
  }
}

