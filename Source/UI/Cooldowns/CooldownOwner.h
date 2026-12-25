#ifndef RAGNAROK_SOURCE_UI_COOLDOWNS_COOLDOWNOWNER_H
#define RAGNAROK_SOURCE_UI_COOLDOWNS_COOLDOWNOWNER_H

#include "UI/Cooldowns/CooldownState.h"

#include <cstddef>
#include <map>
#include <vector>

class CCooltimerMgr {
public:
  CCooltimerMgr();
  ~CCooltimerMgr();
  void Register(unsigned id, std::uint32_t duration, std::uint32_t start, std::uint32_t elapsed);
  void ClearReverseCommands();

  // INLINED
  CooldownState* Find(unsigned id) {
    const auto entry = this->m_values.find(id);
    return entry == this->m_values.end() ? nullptr : &entry->second;
  }
  // INLINED
  void Remove(unsigned id) {
    const auto entry = this->m_values.find(id);
    if (entry != this->m_values.end()) {
      this->m_values.erase(entry);
    }
  }
  void Draw(
    int centerX, int centerY, int radiusX, int radiusY, CooldownState& value, int limit, int offsetX, int offsetY
  );
  void DrawNormal(CooldownState& value, int limit, int offsetX, int offsetY);
  void SubmitNormal();
  void SubmitReverse();

  /* 0000 */ bool m_initialized;
  /* 0004 */ std::vector<RenderCommand*> m_normal;
  /* 0010 */ std::vector<RenderCommand*> m_reverse;
  /* 001C */ std::map<unsigned, CooldownState> m_values;

private:
  __declspec(noinline) void DrawReverse(CooldownState& value);
};

extern CCooltimerMgr* g_cooldownOwner;

bool CreateCooldownOwner();
void DestroyCooldownOwner();

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CCooltimerMgr) == 36);
static_assert(offsetof(CCooltimerMgr, m_normal) == 0x04);
static_assert(offsetof(CCooltimerMgr, m_reverse) == 0x10);
#endif

#endif
