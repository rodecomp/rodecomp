#pragma once

#include "Contents/Party/LoadPartyInfoAsyncWork.h"

template void std::deque<CLoadPartyInfoAsyncWork*>::push_back(CLoadPartyInfoAsyncWork*&&);
