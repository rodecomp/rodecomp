#pragma once

#include "Contents/Emblems/EmblemDataDownloadAsyncWork.h"
#include "Contents/Emblems/EmblemDataMgr.h"
#include "Network/Http/CURLMgr.h"
#include "Network/Http/CURLPostHander.h"
#include "Network/TextEncoding.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <stdio.h>
#include <windows.h>
#include <timeapi.h>

#include <string>
#include <tuple>

extern template std::string& std::string::assign(const char*, std::string::size_type);

template void std::deque<CEmblemDataDownloadAsyncWork*>::push_back(CEmblemDataDownloadAsyncWork*&&);

// OFFSET: 0x005BA110
// FUNCTION: fn_52505
template std::_Tuple_val<std::string>::~_Tuple_val() noexcept;

// OFFSET: 0x005BA160
// FUNCTION: fn_52511
template std::tuple<std::string, unsigned int>::~tuple() noexcept;
