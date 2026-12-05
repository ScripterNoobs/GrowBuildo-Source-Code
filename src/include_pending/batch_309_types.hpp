// batch_309_types.hpp - layouts used by src_pending/gt/ui/gt-0310.cpp (batch index 309).
//
// Only small helper types; the containers handled by this batch are libstdc++
// std::map / std::_Rb_tree instantiations whose nodes are addressed by
// observed offset (GB_FIELD style accessors in the .cpp):
//   _Rb_tree_node_base : +0x00 color, +0x08 parent, +0x10 left, +0x18 right
//   tree header (impl)  : +0x08 header node, +0x10 root, +0x18 leftmost,
//                         +0x20 rightmost, +0x28 node count
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::ui::b309 {

// std::pair<_Rb_tree_node_base*, _Rb_tree_node_base*> returned through a
// hidden result pointer by the _M_get_insert_*_pos clones.
struct PosPair {
    void* first;
    void* second;
};
static_assert(offsetof(PosPair, first) == 0x0);
static_assert(offsetof(PosPair, second) == 0x8);
static_assert(sizeof(PosPair) == 0x10);

}  // namespace gt::ui::b309
