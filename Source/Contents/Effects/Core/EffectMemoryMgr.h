#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTMEMORYMGR_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTMEMORYMGR_H

#include <vector>

class CParticle;

namespace {
struct IEffectMemoryPool;
}
struct vector3d;

class CEffectMemoryMgr {
  public:
  // OFFSET: 0x00B81160
  // FUNCTION: fn_47489
  CEffectMemoryMgr() {
    this->m_initialized = false;
    if (this->Init()) {
      this->m_initialized = true;
    }
  }

  // OFFSET: 0x00B818B0
  // FUNCTION: fn_52927
  virtual ~CEffectMemoryMgr() {
    this->Destroy();
  }

  bool Init();
  void Destroy();
  CParticle* Alloc(int type);
  void Free(int type, CParticle* particle);

  /* 0004 */ bool m_initialized;
  /* 0008 */ std::vector<IEffectMemoryPool*> m_pools;
};

bool CreateEffectMemoryMgr();
void DestroyEffectMemoryMgr();
CParticle* CreateParticle(const vector3d* position, int flags);
CParticle* CreateSpriteParticle(const vector3d* position, int flags);
CParticle* CreateEZ2STRParticle(const vector3d* position, int flags);
CParticle* CreateMultiTexParticle(const vector3d* position, int flags);
void FreeParticle(CParticle* particle);

#endif
