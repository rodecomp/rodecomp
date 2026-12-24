#include "Contents/Navigation/NavigationManager.h"

#include <cstring>

// OFFSET: 0x00B965F0
// FUNCTION: fn_52254
std::string CNavigationManager::TrimNameSuffix(std::string name) const {
  const std::string mark(name.begin() + name.length() - 2, name.begin() + name.length() - 1);
  const std::string separator("_");
  if (mark == separator) {
    std::string trimmed(name.begin(), name.begin() + name.length() - 2);
    return trimmed;
  }

  return name;
}
