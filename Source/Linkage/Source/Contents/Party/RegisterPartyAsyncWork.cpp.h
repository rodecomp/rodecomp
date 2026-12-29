#pragma once

#include "Contents/Party/RegisterPartyAsyncWork.h"

extern template std::string& std::string::operator=(std::string&&) noexcept;
template void std::deque<CRegisterPartyAsyncWork*>::push_back(CRegisterPartyAsyncWork*&&);
extern template AsyncDiagnostic& AsyncDiagnostic::operator=<AsyncDiagnostic, bool, 0>(AsyncDiagnostic&&) noexcept; 
