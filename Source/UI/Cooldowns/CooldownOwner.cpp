#include "UI/Cooldowns/CooldownOwner.h"

template <>
// OFFSET: 0x00CA5DC0
// FUNCTION: fn_49409
inline std::map<unsigned, CooldownState>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x00CA5C90
// FUNCTION: fn_45873
CooldownOwner::CooldownOwner() {
  this->m_initialized = false;
  this->m_normal.clear();
  this->m_reverse.clear();
  this->m_values.clear();
  this->m_initialized = true;
}

// OFFSET: 0x00CA5FB0
// FUNCTION: fn_45874
CooldownOwner::~CooldownOwner() {
  this->m_normal.clear();
  this->m_reverse.clear();
  this->m_values.clear();
}

// OFFSET: 0x00CA61A0
// FUNCTION: fn_20957
void CooldownOwner::Register(unsigned id, std::uint32_t duration, std::uint32_t start, std::uint32_t elapsed) {
  const auto previous = this->m_values.find(id);
  if (previous != this->m_values.end()) {
    this->m_values.erase(previous);
  }
  this->m_values.insert(std::make_pair(id, CooldownState(0, 0, 0, duration, start, elapsed, 1)));
}

// OFFSET: 0x00CA64B0
// FUNCTION: fn_20959
void CooldownOwner::ClearReverseCommands() {
  this->m_reverse.clear();
}

// INLINED
void CooldownOwner::Erase(unsigned id) {
  this->m_values.erase(id);
}

// STATIC: 0x0171DD1C
// GLOBAL: gl_24487
CooldownOwner* g_cooldownOwner = nullptr;


// OFFSET: 0x00CA64C0
// FUNCTION: fn_20960
bool CreateCooldownOwner() {
  if (g_cooldownOwner) {
    return false;
  }

  g_cooldownOwner = new (std::nothrow) CooldownOwner;
  if (!g_cooldownOwner) {
    return false;
  }

  if (!g_cooldownOwner->m_initialized) {
    delete g_cooldownOwner;
    g_cooldownOwner = nullptr;
    return false;
  }

  return true;
}
// OFFSET: 0x00CA6610
// FUNCTION: fn_20961
void DestroyCooldownOwner() {
  if (g_cooldownOwner) {
    delete g_cooldownOwner;
    g_cooldownOwner = nullptr;
  }
}
