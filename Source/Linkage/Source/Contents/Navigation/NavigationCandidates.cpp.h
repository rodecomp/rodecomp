#pragma once

#include "Contents/Navigation/NavigationManager.h"

template __forceinline void std::_Destroy_range(NavigationTarget*, NavigationTarget* const, std::allocator<NavigationTarget>&) noexcept;
template void std::vector<NavigationTarget>::_Destroy(NavigationTarget*, NavigationTarget*);
