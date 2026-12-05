// batch_411_types.hpp - layouts observed by batch gt-0412 (index 411),
// 0x140688480 .. 0x14068903d.  Pending tree: include from src_pending only.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::b411 {

using gt::enet::RawString;

// _Rb_tree node whose key is a std::string (key at +0x20, length at +0x28).
struct RbStrNode {
    std::int32_t color;            // +0x00
    std::uint8_t unknown_04[4];
    RbStrNode* parent;             // +0x08
    RbStrNode* left;               // +0x10
    RbStrNode* right;              // +0x18
    RawString key;                 // +0x20
};
static_assert(offsetof(RbStrNode, left) == 0x10);
static_assert(offsetof(RbStrNode, right) == 0x18);
static_assert(offsetof(RbStrNode, key) == 0x20);

// _Rb_tree object: compare at +0, header node at +8 (root at +0x10,
// leftmost at +0x18).
struct RbStrTree {
    std::uint8_t unknown_00[8];
    std::int32_t header_color;     // +0x08
    std::uint8_t unknown_0c[4];
    RbStrNode* root;               // +0x10
    RbStrNode* leftmost;           // +0x18
    RbStrNode* rightmost;          // +0x20
};
static_assert(offsetof(RbStrTree, header_color) == 0x08);
static_assert(offsetof(RbStrTree, root) == 0x10);
static_assert(offsetof(RbStrTree, leftmost) == 0x18);

// std::pair<_Rb_tree_node_base*, _Rb_tree_node_base*>
struct RbPosPair {
    RbStrNode* first;
    RbStrNode* second;
};
static_assert(sizeof(RbPosPair) == 0x10);

// 0x70-byte record: int + three std::string + int (destructor 0x1400ab650,
// vector stride 0x70 from the 0x124924924924924 max_size).
struct Rec70 {
    std::int32_t kind_00;          // +0x00
    std::uint8_t unknown_04[4];
    RawString s_08;                // +0x08
    RawString s_28;                // +0x28
    RawString s_48;                // +0x48
    std::int32_t value_68;         // +0x68
    std::uint8_t unknown_6c[4];
};
static_assert(offsetof(Rec70, kind_00) == 0x00);
static_assert(offsetof(Rec70, s_08) == 0x08);
static_assert(offsetof(Rec70, s_28) == 0x28);
static_assert(offsetof(Rec70, s_48) == 0x48);
static_assert(offsetof(Rec70, value_68) == 0x68);
static_assert(sizeof(Rec70) == 0x70);

struct Rec70Vec {
    Rec70* begin;
    Rec70* end;
    Rec70* cap;
};
static_assert(sizeof(Rec70Vec) == 0x18);

// std::initializer_list<Rec70> (passed by reference: pointer + count)
struct Rec70InitList {
    const Rec70* data;
    std::uint64_t count;
};
static_assert(sizeof(Rec70InitList) == 0x10);

}  // namespace gt::b411
