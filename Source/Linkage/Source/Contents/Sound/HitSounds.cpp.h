#pragma once

#include "Client/Session/Session.h"
#include "Contents/Jobs/JobInheritance.h"
#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>
#include "Contents/Jobs/JobId.h"

template <>
constexpr void std::vector<std::string>::resize(std::vector<std::string>::size_type, const std::string&);



