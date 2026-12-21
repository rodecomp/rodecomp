#pragma once

#include <functional>
#include <string>

class CEfstAction;
class CSkillAction;
class CSkillObjectAction;

template std::basic_string<char>& std::basic_string<char>::operator=(std::basic_string<char>&&) noexcept;

template <>
// OFFSET: 0x005AFCD0
// FUNCTION: fn_49432
inline std::_Func_class<CEfstAction*>::~_Func_class() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x005AFD00
// FUNCTION: fn_49433
inline std::_Func_class<CSkillAction*>::~_Func_class() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x005AFD30
// FUNCTION: fn_49434
inline std::_Func_class<CSkillObjectAction*>::~_Func_class() noexcept {
  this->_Tidy();
}
