#ifndef RAGNAROK_SOURCE_RENDER_PRIMITIVES_RENDERPRIMITIVEPOOL_H
#define RAGNAROK_SOURCE_RENDER_PRIMITIVES_RENDERPRIMITIVEPOOL_H

#include "Render/Primitives/RenderPrimitive.h"

#include <deque>

class RenderPrimitivePool {
  friend class CRenderer;

public:
  // INLINED
  __forceinline RenderPrimitivePool() {
    this->m_current = this->m_commands.begin();
  }

  // INLINED
  void Init(unsigned count) {
    this->m_commands.resize(count, RenderPrimitive());
    this->m_current = this->m_commands.begin();
  }

  void Rewind();

  RenderPrimitive* Acquire();

protected:
  /* 0070 */ std::deque<RenderPrimitive> m_commands;
  /* 0084 */ std::deque<RenderPrimitive>::iterator m_current;
};

// INLINED
inline void RenderPrimitivePool::Rewind() {
  this->m_current = this->m_commands.begin();
}

// INLINED
inline RenderPrimitive* RenderPrimitivePool::Acquire() {
  if (this->m_commands.end() == this->m_current) {
    this->m_commands.emplace_back();
    this->m_current = this->m_commands.end();
    return &this->m_commands.back();
  }

  RenderPrimitive* command = &*this->m_current;
  ++this->m_current;
  new (command) RenderPrimitive;

  return command;
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RenderPrimitivePool) == 32);
#endif

#endif
