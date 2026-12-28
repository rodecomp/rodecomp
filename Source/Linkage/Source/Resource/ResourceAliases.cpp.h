#pragma once

#include "Resource/ResourceMgr.h"
#include "File/File.h"
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>

using AliasTree = std::map<std::string, std::string>::_Mybase;
template std::_Tree_find_result<AliasTree::_Nodeptr> AliasTree::_Find_lower_bound<std::string>(const std::string&) const;

