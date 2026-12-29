#pragma once

#include "Render/Text/FontCache.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "Resource/Bitmap/TextureNames.h"
#include <format>
extern template std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> * std::_Tree_val<std::_Tree_simple_types<std::pair<int const ,ExtendedListLine> > >::_Insert_node(std::_Tree_id<std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> *>,std::_Tree_node<std::pair<int const ,ExtendedListLine>,void *> * const) noexcept;

// OFFSET: 0x0086AFA0
// FUNCTION: fn_11000
template <>
template <>
constexpr std::pair<int const, ExtendedListLine>::pair(std::piecewise_construct_t, std::tuple<int&&> _Val1, std::tuple<> _Val2)
    : pair(_Val1, _Val2, std::index_sequence_for<int &&>{}, std::index_sequence_for<>{}) {}
