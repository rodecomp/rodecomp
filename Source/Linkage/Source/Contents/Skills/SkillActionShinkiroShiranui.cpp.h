#pragma once

#include <array>

#include "Client/Mode/CGameMode.h"

extern template std::vector<int>::~vector() noexcept;
template std::string& std::string::operator=(std::string&&) noexcept;

template std::array<std::string, 4>::~array();
