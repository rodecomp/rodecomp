#pragma once

#include "Resource/ResourceMgr.h"

using AliasTree = std::map<std::string, std::string>::_Mybase;
template std::_Tree_find_result<AliasTree::_Nodeptr> AliasTree::_Find_lower_bound<std::string>(const std::string&) const;

