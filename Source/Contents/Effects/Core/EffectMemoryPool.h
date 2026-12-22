#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTMEMORYPOOL_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTMEMORYPOOL_H

#include <deque>

class CParticle;
class CEZ2STRParticle;
class CMultiTexParticle;
class CSpriteParticle;

namespace {

class IEffectMemoryPool {
  public:
  // INLINED
  virtual ~IEffectMemoryPool() {
  }

  virtual CParticle* Alloc() = 0;
  virtual void Free(CParticle* particle) = 0;
};

template <class T>
class CEffectMemoryPool : public IEffectMemoryPool {
  public:
  /* 0004 */ std::deque<T*> m_free;

  // INLINED
  ~CEffectMemoryPool() override {
    for (auto it = this->m_free.begin(); it != this->m_free.end(); ++it) {
      delete *it;
    }
  }

  CParticle* Alloc() override;
  void Free(CParticle* particle) override;
};

template <>
CParticle* CEffectMemoryPool<CEZ2STRParticle>::Alloc();

template <>
CParticle* CEffectMemoryPool<CMultiTexParticle>::Alloc();

template <>
CParticle* CEffectMemoryPool<CParticle>::Alloc();

template <>
CParticle* CEffectMemoryPool<CSpriteParticle>::Alloc();

}

#endif
