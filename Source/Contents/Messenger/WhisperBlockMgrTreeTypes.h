#ifndef RAGNAROK_SOURCE_CONTENTS_MESSENGER_WHISPERBLOCKMGRTREETYPES_H
#define RAGNAROK_SOURCE_CONTENTS_MESSENGER_WHISPERBLOCKMGRTREETYPES_H

#include <map>
#include <memory>
#include <string>
#include <utility>

using TreeNodeStringInt = std::_Tree_node<std::pair<const std::string, int>, void*>;
using AllocTreeNodeStringInt = std::allocator<TreeNodeStringInt>;

#endif
