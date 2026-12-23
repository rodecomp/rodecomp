#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Core/EffectMemoryPool.h"
#include "Contents/Effects/Skills/NyanggrassEffect.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Effects/Particles/SpriteParticle.h"
#include "Utility/Math/Vector3d.h"

#include <new>
#include <vector>
#include <windows.h>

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

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CEffectMemoryMgr) == 0x14);
static_assert(offsetof(CEffectMemoryMgr, m_pools) == 0x8);
#endif

template <>
template <>
// OFFSET: 0x00B80D90
// FUNCTION: fn_19254
constexpr auto std::vector<IEffectMemoryPool *,std::allocator<IEffectMemoryPool *> >::_Emplace_reallocate<IEffectMemoryPool *>(const pointer _Whereptr, IEffectMemoryPool *&& _Val0) -> pointer {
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
  _Alty_traits::construct(_Al, std::_Unfancy(_Newvec + _Whereoff), std::forward<IEffectMemoryPool *>(_Val0));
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

// GLOBAL: gl_24796
CEffectMemoryMgr* g_effectMemoryMgr;

namespace {

// OFFSET: 0x00B81D00
// FUNCTION: fn_19267
template <>
CParticle* CEffectMemoryPool<CEZ2STRParticle>::Alloc() {
  if (!this->m_free.empty()) {
    CEZ2STRParticle* particle = this->m_free[0];
    particle->Clear();
    this->m_free.pop_front();
    return particle;
  }

  return new (std::nothrow) CEZ2STRParticle(vector3d{0.0f, 0.0f, 0.0f}, -1);
}

// OFFSET: 0x00B81DF0
// FUNCTION: fn_19268
template <>
CParticle* CEffectMemoryPool<CMultiTexParticle>::Alloc() {
  if (!this->m_free.empty()) {
    CMultiTexParticle* particle = this->m_free[0];
    particle->Reset();
    this->m_free.pop_front();
    return particle;
  }

  return new (std::nothrow) CMultiTexParticle(vector3d{0.0f, 0.0f, 0.0f}, -1);
}

// OFFSET: 0x00B81EE0
// FUNCTION: fn_19269
template <>
CParticle* CEffectMemoryPool<CParticle>::Alloc() {
  if (!this->m_free.empty()) {
    CParticle* particle = this->m_free[0];
    particle->Reset();
    this->m_free.pop_front();
    return particle;
  }

  return new (std::nothrow) CParticle(vector3d{0.0f, 0.0f, 0.0f}, -1);
}

// OFFSET: 0x00B81FD0
// FUNCTION: fn_19270
template <>
CParticle* CEffectMemoryPool<CSpriteParticle>::Alloc() {
  if (!this->m_free.empty()) {
    CSpriteParticle* particle = this->m_free[0];
    particle->Reset();
    this->m_free.pop_front();
    return particle;
  }

  return new (std::nothrow) CSpriteParticle(vector3d{0.0f, 0.0f, 0.0f}, -1);
}

}

// OFFSET: 0x00B820E0
// FUNCTION: fn_19272
bool CEffectMemoryMgr::Init() {
  if (this->m_pools.size() != 0) {
    MessageBoxA(NULL, "Input sequence is incorrect.", "CEffectMemoryMgr error", 0);
    return false;
  }

  this->m_pools.push_back(new CEffectMemoryPool<CParticle>);
  if (this->m_pools.size() != 1) {
    MessageBoxA(NULL, "Input sequence is incorrect.", "CEffectMemoryMgr error", 0);
    return false;
  }

  this->m_pools.push_back(new CEffectMemoryPool<CSpriteParticle>);
  if (this->m_pools.size() != 2) {
    MessageBoxA(NULL, "Input sequence is incorrect.", "CEffectMemoryMgr error", 0);
    return false;
  }

  this->m_pools.push_back(new CEffectMemoryPool<CEZ2STRParticle>);
  if (this->m_pools.size() != 3) {
    MessageBoxA(NULL, "Input sequence is incorrect.", "CEffectMemoryMgr error", 0);
    return false;
  }

  this->m_pools.push_back(new CEffectMemoryPool<CMultiTexParticle>);
  return true;
}

// OFFSET: 0x00B823F0
// FUNCTION: fn_19273
bool CreateEffectMemoryMgr() {
  if (g_effectMemoryMgr != NULL) {
    return false;
  }

  CEffectMemoryMgr* mgr = new (std::nothrow) CEffectMemoryMgr;

  g_effectMemoryMgr = mgr;

  if (mgr == NULL) {
    return false;
  }

  if (!mgr->m_initialized) {
    delete mgr;
    g_effectMemoryMgr = NULL;
    return false;
  }

  return true;
}

// OFFSET: 0x00B824D0
// FUNCTION: fn_51560
void CEffectMemoryMgr::Destroy() {
  for (auto it = this->m_pools.begin(); it != this->m_pools.end(); ++it) {
    delete *it;
  }
}

namespace {

// OFFSET: 0x00B826D0
// FUNCTION: fn_19278
// OFFSET: 0x00B82640
// FUNCTION: fn_19277
// OFFSET: 0x00B825B0
// FUNCTION: fn_19276
// OFFSET: 0x00B82520
// FUNCTION: fn_19275
template <class T>
void CEffectMemoryPool<T>::Free(CParticle* particle) {
  this->m_free.push_back(static_cast<T*>(particle));
}

}

// OFFSET: 0x00B820C0
// FUNCTION: fn_19271
__declspec(noinline) CParticle* CEffectMemoryMgr::Alloc(int type) {
  return this->m_pools[type]->Alloc();
}

// OFFSET: 0x00B82500
// FUNCTION: fn_19274
void DestroyEffectMemoryMgr() {
  if (g_effectMemoryMgr) {
    delete g_effectMemoryMgr;
    g_effectMemoryMgr = nullptr;
  }
}

// OFFSET: 0x00B82760
// FUNCTION: fn_19279
__declspec(noinline) void CEffectMemoryMgr::Free(int type, CParticle* particle) {
  this->m_pools[type]->Free(particle);
}

// OFFSET: 0x00B82ED0
// FUNCTION: fn_19290
CParticle* CreateEZ2STRParticle(const vector3d* position, int flags) {
  CParticle* particle = g_effectMemoryMgr->Alloc(2);
  particle->poolIndex = 2;
  particle->position = *position;
  particle->flags = flags;
  return particle;
}

// OFFSET: 0x00B82F10
// FUNCTION: fn_19291
CParticle* CreateMultiTexParticle(const vector3d* position, int flags) {
  CParticle* particle = g_effectMemoryMgr->Alloc(3);
  particle->poolIndex = 3;
  particle->position = *position;
  particle->flags = flags;
  return particle;
}

// OFFSET: 0x00B82F50
// FUNCTION: fn_19292
CParticle* CreateParticle(const vector3d* position, int flags) {
  CParticle* particle = g_effectMemoryMgr->Alloc(0);
  particle->poolIndex = 0;
  particle->position = *position;
  particle->flags = flags;
  return particle;
}

// OFFSET: 0x00B82F90
// FUNCTION: fn_19293
CParticle* CreateSpriteParticle(const vector3d* position, int flags) {
  CParticle* particle = g_effectMemoryMgr->Alloc(1);
  particle->poolIndex = 1;
  particle->position = *position;
  particle->flags = flags;
  return particle;
}

// OFFSET: 0x00B82FD0
// FUNCTION: fn_19294
void FreeParticle(CParticle* particle) {
  if (particle) {
    particle->ReleaseResource();
  }
  g_effectMemoryMgr->Free(particle->poolIndex, particle);
}
