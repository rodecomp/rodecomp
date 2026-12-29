#pragma once

#include "Contents/Party/LoadPartyListAsyncWork.h"

template std::string& std::string::operator=(std::string&&) noexcept;
template void std::deque<CLoadPartyListAsyncWork*>::push_back(CLoadPartyListAsyncWork*&&);
template AsyncDiagnostic& AsyncDiagnostic::operator=<AsyncDiagnostic, bool, 0>(AsyncDiagnostic&&) noexcept;

