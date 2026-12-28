#pragma once
#include <map>
#include "Contents/Models/ModelNode.h"

template __declspec(noinline) std::_Tree_find_result<std::map<int, ModelTextureTransform>::_Mybase::_Nodeptr>
std::map<int, ModelTextureTransform>::_Mybase::_Find_lower_bound<int>(const int&) const;
extern template std::_Tree_val<std::_Tree_simple_types<std::pair<const int, ModelTextureTransform>>>::_Nodeptr std::_Tree_val<std::_Tree_simple_types<std::pair<const int, ModelTextureTransform>>>::_Insert_node(const std::_Tree_id<std::_Tree_val<std::_Tree_simple_types<std::pair<const int, ModelTextureTransform>>>::_Nodeptr>, const std::_Tree_val<std::_Tree_simple_types<std::pair<const int, ModelTextureTransform>>>::_Nodeptr) noexcept;
