#pragma once

#include "Contents/Emblems/EmblemDataDownloadAsyncWork.h"

extern template std::string& std::string::assign(const char*, std::string::size_type);

template void std::deque<CEmblemDataDownloadAsyncWork*>::push_back(CEmblemDataDownloadAsyncWork*&&);

