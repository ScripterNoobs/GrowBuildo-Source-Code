// batch_416_types.hpp - layouts used by batch gt-0417 (work/batches.json
// index 416, 0x14069f820..0x1406a98e0).  Pending: the owner subsystem headers
// in include/gt/ do not contain these yet.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b416 {

// std::map<K, V> node header (GCC _Rb_tree_node_base) followed by the key.
struct RbNode {
    std::uint32_t color_00;
    std::uint8_t unknown_04[4];
    RbNode* parent_08;
    RbNode* left_10;
    RbNode* right_18;
    // key at +0x20
};
static_assert(offsetof(RbNode, parent_08) == 0x08);
static_assert(offsetof(RbNode, left_10) == 0x10);
static_assert(offsetof(RbNode, right_18) == 0x18);

// std::_Rb_tree (empty comparator) as embedded at +0 of its owner:
// +0x08 header, +0x10 root, +0x18 leftmost, +0x20 rightmost, +0x28 count.
struct RbTree {
    std::uint8_t unknown_00[8];
    RbNode header_08;  // header.parent == root (+0x10), header.left == leftmost (+0x18)
    std::uint64_t count_28;
};
static_assert(offsetof(RbTree, header_08) == 0x08);
static_assert(offsetof(RbTree, count_28) == 0x28);

// pair<_Base_ptr, _Base_ptr> returned by _M_get_insert_unique_pos (hidden result pointer).
struct InsertPos {
    RbNode* first_00;
    RbNode* second_08;
};
static_assert(offsetof(InsertPos, first_00) == 0x00);
static_assert(offsetof(InsertPos, second_08) == 0x08);
static_assert(sizeof(InsertPos) == 0x10);

// Motion integrator record reached through **a1 in 0x14069ff80.
struct MotionSlot {
    void* state_00;          // heap object (0xe8 bytes) holding the motion state
    std::uint64_t world_08;  // world/clock identity
    std::uint64_t clock_10;  // last clock (ms)
};
static_assert(offsetof(MotionSlot, state_00) == 0x00);
static_assert(offsetof(MotionSlot, world_08) == 0x08);
static_assert(offsetof(MotionSlot, clock_10) == 0x10);

}  // namespace gt::world::b416
