#pragma once

#include "Contents/UserData/AccountLinkedUserDataLoadAsyncWork.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Network/Http/CURLMgr.h"
#include "Network/Http/CURLPostHander.h"
#include "Network/TextEncoding.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include <array>
#include <cstdio>
#include <windows.h>
#include <timeapi.h>

#include <string>


template void std::deque<CAccountLinkedUserDataLoadAsyncWork*>::push_back(CAccountLinkedUserDataLoadAsyncWork*&&);
#include <tuple>

// OFFSET: 0x005BA110
// FUNCTION: fn_52505
template std::_Tuple_val<std::string>::~_Tuple_val();

// OFFSET: 0x005BA160
// FUNCTION: fn_52511
template std::tuple<std::string, unsigned int>::~tuple();
