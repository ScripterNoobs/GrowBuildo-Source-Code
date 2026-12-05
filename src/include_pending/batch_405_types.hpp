// Types for batch gt-0406 (index 405). Pending; owner: this batch.
// Layouts observed in 0x140665200..0x140666363 (presentation sprites / HUD
// model / presentation bindings).  Only fields the code touches are named.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b405 {

// std::_Rb_tree node base (libstdc++): color +0, parent +8, left +0x10, right +0x18.
struct RbNode {
    std::int32_t color;     // +0x00
    std::uint8_t pad_04[4];
    RbNode* parent;         // +0x08
    RbNode* left;           // +0x10
    RbNode* right;          // +0x18
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);

// Node of a map with an unsigned 64-bit key at +0x20.
struct U64KeyNode {
    RbNode base;            // +0x00
    std::uint64_t key;      // +0x20
};
static_assert(offsetof(U64KeyNode, key) == 0x20);

// Node of a map<std::string, ...>: key string ptr +0x20, length +0x28, value at +0x40.
struct StrKeyNode {
    RbNode base;            // +0x00
    const char* keyData;    // +0x20
    std::uint64_t keyLen;   // +0x28
    std::uint8_t keyBuf[16];// +0x30
    std::uint8_t value[1];  // +0x40 (value_type::second)
};
static_assert(offsetof(StrKeyNode, keyData) == 0x20);
static_assert(offsetof(StrKeyNode, keyLen) == 0x28);
static_assert(offsetof(StrKeyNode, value) == 0x40);

// std::_Rb_tree header block: compare/empty +0, header node +8 (color +8,
// root +0x10, leftmost +0x18, rightmost +0x20), node count +0x28.
struct RbTree {
    std::uint8_t cmp[8];    // +0x00
    RbNode header;          // +0x08
    std::uint64_t count;    // +0x28
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, count) == 0x28);

// std::pair<_Base_ptr, _Base_ptr> returned by _M_get_insert_unique_pos.
struct NodePair {
    RbNode* first;
    RbNode* second;
};

}  // namespace gt::world::b405
